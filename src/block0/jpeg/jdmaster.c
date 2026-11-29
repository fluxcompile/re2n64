#include "common/common.h"
#include "common/jpeglib.h"

/* jdmaster.c: the IJG JPEG library's (release 5) master control for decompression */

#define MAXJSAMPLE 255
#define CENTERJSAMPLE 128
#define DCTSIZE 0x8
#define JERR_BAD_MCU_SIZE 0xA
#define JERR_COMPONENT_COUNT 0x13
#define MAX_BLOCKS_IN_MCU 0xA
#define MAX_COMPS_IN_SCAN 0x4
#define JERR_ARITH_NOTIMPL 0x1

typedef struct {
  struct jpeg_decomp_master pub;
  long using_merged_upsample;
  long pass_type;
  long pass_number;
  long total_passes;
  long need_post_pass;
} my_decomp_master;

typedef struct {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
} jpeg_d_controller; /* the coefficient, main and post controllers' start_pass */

typedef struct {
  void (*start_pass)(j_decompress_ptr cinfo);
} jpeg_d_module; /* the color converter's and entropy decoder's */

typedef struct {
  void (*start_input_pass)(j_decompress_ptr cinfo);
  void (*start_output_pass)(j_decompress_ptr cinfo);
} jpeg_d_idct;

void *memcpy(void *dst, const void *src, ulong n);
void master_selection(j_decompress_ptr cinfo);
void per_scan_setup(j_decompress_ptr cinfo);
void initial_setup(j_decompress_ptr cinfo);
void prepare_range_limit_table(j_decompress_ptr cinfo);
long use_merged_upsample(j_decompress_ptr cinfo);
void jinit_merged_upsampler(j_decompress_ptr cinfo);
void jinit_color_deconverter(j_decompress_ptr cinfo);
void jinit_upsampler(j_decompress_ptr cinfo);
void jinit_d_post_controller(j_decompress_ptr cinfo, long need_full_buffer);
void jinit_inverse_dct(j_decompress_ptr cinfo);
void jinit_huff_decoder(j_decompress_ptr cinfo);
void jinit_d_coef_controller(j_decompress_ptr cinfo, long need_full_buffer);
void jinit_d_main_controller(j_decompress_ptr cinfo, long need_full_buffer);

#define JERR_BAD_SAMPLING 0xD
#define MAX_SAMP_FACTOR 4
#define MAX(a, b) ((a) > (b) ? (a) : (b))

long use_merged_upsample(j_decompress_ptr cinfo) {
  if (cinfo->do_fancy_upsampling || cinfo->CCIR601_sampling) {
    return 0;
  }
  if (cinfo->jpeg_color_space != JCS_YCbCr || cinfo->num_components != 3 || cinfo->out_color_space != JCS_RGB ||
      cinfo->out_color_components != 3) {
    return 0;
  }
  if (cinfo->comp_info[0].h_samp_factor != 2 || cinfo->comp_info[1].h_samp_factor != 1 ||
      cinfo->comp_info[2].h_samp_factor != 1 || cinfo->comp_info[0].v_samp_factor > 2 ||
      cinfo->comp_info[1].v_samp_factor != 1 || cinfo->comp_info[2].v_samp_factor != 1) {
    return 0;
  }
  if (cinfo->comp_info[0].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
      cinfo->comp_info[1].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
      cinfo->comp_info[2].DCT_scaled_size != cinfo->min_DCT_scaled_size) {
    return 0;
  }
  return 1;
}

void initial_setup(j_decompress_ptr cinfo) {
  long ci;
  jpeg_component_info *compptr;

  cinfo->max_h_samp_factor = 1;
  cinfo->max_v_samp_factor = 1;
  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    if (compptr->h_samp_factor <= 0 || compptr->h_samp_factor > MAX_SAMP_FACTOR || compptr->v_samp_factor <= 0 ||
        compptr->v_samp_factor > MAX_SAMP_FACTOR) {
      ERREXIT(cinfo, JERR_BAD_SAMPLING);
    }
    cinfo->max_h_samp_factor = MAX(cinfo->max_h_samp_factor, compptr->h_samp_factor);
    cinfo->max_v_samp_factor = MAX(cinfo->max_v_samp_factor, compptr->v_samp_factor);
  }
  if (cinfo->scale_num * 8 <= cinfo->scale_denom) {
    cinfo->output_width = (ulong)jdiv_round_up((long)cinfo->image_width, 8);
    cinfo->output_height = (ulong)jdiv_round_up((long)cinfo->image_height, 8);
    cinfo->min_DCT_scaled_size = 1;
  } else if (cinfo->scale_num * 4 <= cinfo->scale_denom) {
    cinfo->output_width = (ulong)jdiv_round_up((long)cinfo->image_width, 4);
    cinfo->output_height = (ulong)jdiv_round_up((long)cinfo->image_height, 4);
    cinfo->min_DCT_scaled_size = 2;
  } else if (cinfo->scale_num * 2 <= cinfo->scale_denom) {
    cinfo->output_width = (ulong)jdiv_round_up((long)cinfo->image_width, 2);
    cinfo->output_height = (ulong)jdiv_round_up((long)cinfo->image_height, 2);
    cinfo->min_DCT_scaled_size = 4;
  } else {
    cinfo->output_width = cinfo->image_width;
    cinfo->output_height = cinfo->image_height;
    cinfo->min_DCT_scaled_size = DCTSIZE;
  }
  for (ci = 0, compptr = cinfo->comp_info;; ci++, compptr++) {
    long ssize;

    if (ci >= cinfo->num_components) {
      break;
    }
    ssize = cinfo->min_DCT_scaled_size;
    while (ssize < DCTSIZE && compptr->h_samp_factor * ssize * 2 <=
           cinfo->max_h_samp_factor * cinfo->min_DCT_scaled_size &&
           compptr->v_samp_factor * ssize * 2 <= cinfo->max_v_samp_factor * cinfo->min_DCT_scaled_size) {
      ssize = ssize * 2;
    }
    compptr->DCT_scaled_size = ssize;
  }
  switch (cinfo->out_color_space) {
    case JCS_GRAYSCALE:
      cinfo->out_color_components = 1;
      break;
    case JCS_RGB:
    case JCS_YCbCr:
      cinfo->out_color_components = 3;
      break;
    case JCS_CMYK:
    case JCS_YCCK:
      cinfo->out_color_components = 4;
      break;
    default:
      cinfo->out_color_components = cinfo->num_components;
      break;
  }
  cinfo->output_components = cinfo->quantize_colors ? 1 : cinfo->out_color_components;
  if (use_merged_upsample(cinfo)) {
    cinfo->rec_outbuf_height = cinfo->max_v_samp_factor;
  } else {
    cinfo->rec_outbuf_height = 1;
  }
  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    compptr->width_in_blocks = (ulong)jdiv_round_up((long)cinfo->image_width * (long)compptr->h_samp_factor,
                                                    (long)(cinfo->max_h_samp_factor * DCTSIZE));
    compptr->height_in_blocks = (ulong)jdiv_round_up((long)cinfo->image_height * (long)compptr->v_samp_factor,
                                                     (long)(cinfo->max_v_samp_factor * DCTSIZE));
    compptr->downsampled_width =
        (ulong)jdiv_round_up((long)cinfo->image_width * (long)(compptr->h_samp_factor * compptr->DCT_scaled_size),
                             (long)(cinfo->max_h_samp_factor * DCTSIZE));
    compptr->downsampled_height =
        (ulong)jdiv_round_up((long)cinfo->image_height * (long)(compptr->v_samp_factor * compptr->DCT_scaled_size),
                             (long)(cinfo->max_v_samp_factor * DCTSIZE));
    compptr->component_needed = 1;
  }
  cinfo->total_iMCU_rows = (ulong)jdiv_round_up((long)cinfo->image_height, (long)(cinfo->max_v_samp_factor * DCTSIZE));
}

void per_scan_setup(j_decompress_ptr cinfo) {
  long ci;
  long mcublks;
  long tmp;
  jpeg_component_info *compptr;

  if (cinfo->comps_in_scan == 1) {
    compptr = cinfo->cur_comp_info[0];

    cinfo->MCUs_per_row = compptr->width_in_blocks;
    cinfo->MCU_rows_in_scan = compptr->height_in_blocks;

    compptr->MCU_width = 1;
    compptr->MCU_height = 1;
    compptr->MCU_blocks = 1;
    compptr->MCU_sample_width = compptr->DCT_scaled_size;
    compptr->last_col_width = 1;
    compptr->last_row_height = 1;

    cinfo->blocks_in_MCU = 1;
    cinfo->MCU_membership[0] = 0;
  } else {
    if (cinfo->comps_in_scan <= 0 || cinfo->comps_in_scan > MAX_COMPS_IN_SCAN) {
      ERREXIT2(cinfo, JERR_COMPONENT_COUNT, cinfo->comps_in_scan, MAX_COMPS_IN_SCAN);
    }

    cinfo->MCUs_per_row = (ulong) jdiv_round_up((long)cinfo->image_width, (long)(cinfo->max_h_samp_factor * DCTSIZE));
    cinfo->MCU_rows_in_scan = (ulong) jdiv_round_up((long)cinfo->image_height,
                                                    (long)(cinfo->max_v_samp_factor * DCTSIZE));

    cinfo->blocks_in_MCU = 0;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
      compptr = cinfo->cur_comp_info[ci];

      compptr->MCU_width = compptr->h_samp_factor;
      compptr->MCU_height = compptr->v_samp_factor;
      compptr->MCU_blocks = compptr->MCU_width * compptr->MCU_height;
      compptr->MCU_sample_width = compptr->MCU_width * compptr->DCT_scaled_size;

      tmp = (long)(compptr->width_in_blocks % compptr->MCU_width);
      if (tmp == 0) {
        tmp = compptr->MCU_width;
      }
      compptr->last_col_width = tmp;
      tmp = (long)(compptr->height_in_blocks % compptr->MCU_height);
      if (tmp == 0) {
        tmp = compptr->MCU_height;
      }
      compptr->last_row_height = tmp;

      mcublks = compptr->MCU_blocks;
      if (cinfo->blocks_in_MCU + mcublks > MAX_BLOCKS_IN_MCU) {
        ERREXIT(cinfo, JERR_BAD_MCU_SIZE);
      }
      while (mcublks-- > 0) {
        cinfo->MCU_membership[cinfo->blocks_in_MCU++] = ci;
      }
    }
  }
}

void prepare_range_limit_table(j_decompress_ptr cinfo) {
  uchar *table;
  long i;

  table = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, 5 * (MAXJSAMPLE + 1) + CENTERJSAMPLE);
  table += MAXJSAMPLE + 1;
  cinfo->sample_range_limit = table;
  jmem_fill(table - (MAXJSAMPLE + 1), 0, MAXJSAMPLE + 1);
  for (i = 0; i <= MAXJSAMPLE; i++) {
    table[i] = i;
  }
  table += CENTERJSAMPLE;
  for (i = CENTERJSAMPLE; i < 2 * (MAXJSAMPLE + 1); i++) {
    table[i] = MAXJSAMPLE;
  }
  jmem_fill(table + 2 * (MAXJSAMPLE + 1), 0, 2 * (MAXJSAMPLE + 1) - CENTERJSAMPLE);
  __builtin_memcpy(table + 4 * (MAXJSAMPLE + 1) - CENTERJSAMPLE, cinfo->sample_range_limit, CENTERJSAMPLE);
}

void master_selection(j_decompress_ptr cinfo) {
  my_decomp_master *master = (my_decomp_master *)cinfo->master;

  initial_setup(cinfo);
  prepare_range_limit_table(cinfo);
  master->pub.eoi_processed = 0;
  master->pass_number = 0;
  master->need_post_pass = 0;
  if (cinfo->comps_in_scan == cinfo->num_components) {
    master->pass_type = 0;
    master->total_passes = 1;
  } else {
    ERREXIT(cinfo, JERR_NOT_COMPILED);
  }
  master->using_merged_upsample = use_merged_upsample(cinfo);
  if (cinfo->quantize_colors) {
    if (cinfo->raw_data_out) {
      ERREXIT(cinfo, JERR_NOTIMPL);
    }
    cinfo->two_pass_quantize = 0;
    ERREXIT(cinfo, JERR_NOT_COMPILED);
  }
  if (!cinfo->raw_data_out) {
    if (master->using_merged_upsample) {
      jinit_merged_upsampler(cinfo);
    } else {
      jinit_color_deconverter(cinfo);
      jinit_upsampler(cinfo);
    }
    jinit_d_post_controller(cinfo, master->need_post_pass);
  }
  jinit_inverse_dct(cinfo);
  if (cinfo->arith_code) {
    ERREXIT(cinfo, JERR_ARITH_NOTIMPL);
  } else {
    jinit_huff_decoder(cinfo);
  }
  jinit_d_coef_controller(cinfo, master->pass_type == 1);
  jinit_d_main_controller(cinfo, 0);
  (*(void (*)(j_common_ptr))cinfo->mem->realize_virt_arrays)((j_common_ptr)cinfo);
}

void prepare_for_pass(j_decompress_ptr cinfo) {
  my_decomp_master *master = (my_decomp_master *)cinfo->master;

  switch (master->pass_type) {
    case 0:
      per_scan_setup(cinfo);
      master->pub.is_last_pass = master->need_post_pass == 0;
      if (!cinfo->raw_data_out) {
        if (!master->using_merged_upsample) {
          (*((jpeg_d_module *)cinfo->cconvert)->start_pass)(cinfo);
        }
        (*cinfo->upsample->start_pass)(cinfo);
        if (cinfo->quantize_colors) {
          (*cinfo->cquantize->start_pass)(cinfo, master->need_post_pass);
        }
        (*((jpeg_d_controller *)cinfo->post)->start_pass)(cinfo, master->need_post_pass ? 4 : 0);
      }
      (*((jpeg_d_idct *)cinfo->idct)->start_input_pass)(cinfo);
      (*((jpeg_d_idct *)cinfo->idct)->start_output_pass)(cinfo);
      (*((jpeg_d_module *)cinfo->entropy)->start_pass)(cinfo);
      (*((jpeg_d_controller *)cinfo->coef)->start_pass)(cinfo, 0);
      (*((jpeg_d_controller *)cinfo->main)->start_pass)(cinfo, 0);
      break;
    default:
      ERREXIT(cinfo, JERR_NOT_COMPILED);
      break;
  }
  if (cinfo->progress != NULL) {
    ((struct jpeg_progress_mgr *)cinfo->progress)->completed_passes = master->pass_number;
    ((struct jpeg_progress_mgr *)cinfo->progress)->total_passes = master->total_passes;
  }
}

void finish_pass_master(j_decompress_ptr cinfo) {
  my_decomp_master *master = (my_decomp_master *)cinfo->master;

  switch (master->pass_type) {
    case 0:
    case 2:
      if (cinfo->quantize_colors) {
        (*cinfo->cquantize->finish_pass)(cinfo);
      }
      master->pass_number++;
      master->pass_type = 3;
      break;
    default:
      ERREXIT(cinfo, JERR_NOT_COMPILED);
      break;
  }
}

void jinit_master_decompress(j_decompress_ptr cinfo) {
  my_decomp_master *master;

  master = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_decomp_master));
  cinfo->master = &master->pub;
  master->pub.prepare_for_pass = prepare_for_pass;
  master->pub.finish_pass = finish_pass_master;
  master_selection(cinfo);
}
