#include "common/common.h"
#include "common/jpeglib.h"

/* jdapi.c: the IJG JPEG library's (release 5) decompression interface */

void jinit_memory_mgr(j_common_ptr cinfo);
void jinit_master_decompress(j_decompress_ptr cinfo);
void jinit_marker_reader(j_decompress_ptr cinfo);
void jpeg_destroy(j_common_ptr cinfo);
void jpeg_abort(j_common_ptr cinfo);

#define JWRN_ADOBE_XFORM 0x66
#define JTRC_UNKNOWN_IDS 0x63

void jpeg_create_decompress(j_decompress_ptr cinfo) {
  long i;
  struct jpeg_error_mgr *err;

  err = cinfo->err;
  jmem_fill(cinfo, 0, sizeof(struct jpeg_decompress_struct));
  cinfo->err = err;
  cinfo->is_decompressor = 1;
  jinit_memory_mgr((j_common_ptr)cinfo);
  cinfo->progress = NULL;
  cinfo->src = NULL;
  for (i = 0; i < NUM_QUANT_TBLS; i++) {
    cinfo->quant_tbl_ptrs[i] = NULL;
  }
  for (i = 0; i < NUM_HUFF_TBLS; i++) {
    cinfo->dc_huff_tbl_ptrs[i] = NULL;
    cinfo->ac_huff_tbl_ptrs[i] = NULL;
  }
  cinfo->sample_range_limit = NULL;
  cinfo->marker = NULL;
  jinit_marker_reader(cinfo);
  cinfo->global_state = DSTATE_START;
}

void jpeg_destroy_decompress(j_decompress_ptr cinfo) {
  jpeg_destroy((j_common_ptr)cinfo);
}

void jpeg_set_marker_processor(j_decompress_ptr cinfo, long marker_code, jpeg_marker_parser_method routine) {
  ulong n;

  if (marker_code == JPEG_COM) {
    cinfo->marker->process_COM = routine;
  } else if ((n = marker_code - JPEG_APP0) < 16) {
    cinfo->marker->process_APPn[n] = routine;
  } else {
    ERREXIT1(cinfo, JERR_UNKNOWN_MARKER, marker_code);
  }
}

void default_decompress_parms(j_decompress_ptr cinfo) {
  switch (cinfo->num_components) {
    case 1:
      cinfo->jpeg_color_space = JCS_GRAYSCALE;
      cinfo->out_color_space = JCS_GRAYSCALE;
      break;
    case 3:
      if (cinfo->saw_JFIF_marker) {
        cinfo->jpeg_color_space = JCS_YCbCr;
      } else if (cinfo->saw_Adobe_marker) {
        switch (cinfo->Adobe_transform) {
          case 0:
            cinfo->jpeg_color_space = JCS_RGB;
            break;
          case 1:
            cinfo->jpeg_color_space = JCS_YCbCr;
            break;
          default:
            WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
            cinfo->jpeg_color_space = JCS_YCbCr;
            break;
        }
      } else {
        long cid0 = cinfo->comp_info[0].component_id;
        long cid1 = cinfo->comp_info[1].component_id;
        long cid2 = cinfo->comp_info[2].component_id;

        if (cid0 == 1 && cid1 == 2 && cid2 == 3) {
          cinfo->jpeg_color_space = JCS_YCbCr;
        } else if (cid0 == 82 && cid1 == 71 && cid2 == 66) {
          cinfo->jpeg_color_space = JCS_RGB;
        } else {
          TRACEMS3(cinfo, 1, JTRC_UNKNOWN_IDS, cid0, cid1, cid2);
          cinfo->jpeg_color_space = JCS_YCbCr;
        }
      }
      cinfo->out_color_space = JCS_RGB;
      break;
    case 4:
      if (cinfo->saw_Adobe_marker) {
        switch (cinfo->Adobe_transform) {
          case 0:
            cinfo->jpeg_color_space = JCS_CMYK;
            break;
          case 2:
            cinfo->jpeg_color_space = JCS_YCCK;
            break;
          default:
            WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
            cinfo->jpeg_color_space = JCS_YCCK;
            break;
        }
      } else {
        cinfo->jpeg_color_space = JCS_CMYK;
      }
      cinfo->out_color_space = JCS_CMYK;
      break;
    default:
      cinfo->jpeg_color_space = JCS_UNKNOWN;
      cinfo->out_color_space = JCS_UNKNOWN;
      break;
  }
  cinfo->scale_num = 1;
  cinfo->scale_denom = 1;
  cinfo->output_gamma = 1.0;
  cinfo->raw_data_out = 0;
  cinfo->quantize_colors = 0;
  cinfo->two_pass_quantize = 1;
  cinfo->dither_mode = 2;
  cinfo->desired_number_of_colors = 256;
  cinfo->colormap = NULL;
  cinfo->dct_method = 1;
  cinfo->do_fancy_upsampling = 0;
}

long jpeg_read_header(j_decompress_ptr cinfo, long require_image) {
  long retcode;

  if (cinfo->global_state == DSTATE_START) {
    (*cinfo->err->reset_error_mgr)((j_common_ptr)cinfo);
    (*cinfo->marker->reset_marker_reader)(cinfo);
    (*cinfo->src->init_source)(cinfo);
    cinfo->global_state = DSTATE_INHEADER;
  } else if (cinfo->global_state != DSTATE_INHEADER) {
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  }
  retcode = (*cinfo->marker->read_markers)(cinfo);
  switch (retcode) {
    case JPEG_REACHED_SOS:
      default_decompress_parms(cinfo);
      cinfo->global_state = DSTATE_READY;
      break;
    case JPEG_REACHED_EOI:
      if (cinfo->marker->saw_SOF) {
        ERREXIT(cinfo, JERR_SOF_NO_SOS);
      }
      if (require_image) {
        ERREXIT(cinfo, JERR_NO_IMAGE);
      }
      cinfo->global_state = DSTATE_START;
      break;
    case JPEG_SUSPENDED:
      break;
  }
  return retcode;
}

void jpeg_start_decompress(j_decompress_ptr cinfo) {
  ulong chunk_ctr;
  ulong last_chunk_ctr;
  struct jpeg_progress_mgr *progress;

  if (cinfo->global_state != DSTATE_READY) {
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  }
  jinit_master_decompress(cinfo);
  for (;;) {
    (*cinfo->master->prepare_for_pass)(cinfo);
    if (cinfo->master->is_last_pass) {
      break;
    }
    chunk_ctr = 0;
    while (chunk_ctr < ((struct jpeg_d_main_controller *)cinfo->main)->num_chunks) {
      if (cinfo->progress != NULL) {
        ((struct jpeg_progress_mgr *)cinfo->progress)->pass_counter = chunk_ctr;
        ((struct jpeg_progress_mgr *)cinfo->progress)->pass_limit =
            ((struct jpeg_d_main_controller *)cinfo->main)->num_chunks;
        (*((struct jpeg_progress_mgr *)cinfo->progress)->progress_monitor)((j_common_ptr)cinfo);
      }
      last_chunk_ctr = chunk_ctr;
      (*((struct jpeg_d_main_controller *)cinfo->main)->process_data)(cinfo, NULL, &chunk_ctr, 0);
      if (chunk_ctr == last_chunk_ctr) {
        ERREXIT(cinfo, JERR_EMPTY_IMAGE);
      }
    }
    (*cinfo->master->finish_pass)(cinfo);
  }
  cinfo->output_scanline = 0;
  cinfo->global_state = cinfo->raw_data_out ? DSTATE_RAW_OK : DSTATE_SCANNING;
}

ulong jpeg_read_scanlines(j_decompress_ptr cinfo, uchar **scanlines, ulong max_lines) {
  ulong row_ctr;

  if (cinfo->global_state != DSTATE_SCANNING) {
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  }
  if (cinfo->output_scanline >= cinfo->output_height) {
    WARNMS(cinfo, JWRN_TOO_MUCH_DATA);
  }
  if (cinfo->progress != NULL) {
    ((struct jpeg_progress_mgr *)cinfo->progress)->pass_counter = cinfo->output_scanline;
    ((struct jpeg_progress_mgr *)cinfo->progress)->pass_limit = cinfo->output_height;
    (*((struct jpeg_progress_mgr *)cinfo->progress)->progress_monitor)((j_common_ptr)cinfo);
  }
  row_ctr = 0;
  (*((struct jpeg_d_main_controller *)cinfo->main)->process_data)(cinfo, scanlines, &row_ctr, max_lines);
  cinfo->output_scanline += row_ctr;
  return row_ctr;
}

ulong jpeg_read_raw_data(j_decompress_ptr cinfo, uchar ***data, ulong max_lines) {
  ulong lines_per_MCU_row;

  if (cinfo->global_state != DSTATE_RAW_OK) {
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  }
  if (cinfo->output_scanline >= cinfo->output_height) {
    WARNMS(cinfo, JWRN_TOO_MUCH_DATA);
    return 0;
  }
  if (cinfo->progress != NULL) {
    ((struct jpeg_progress_mgr *)cinfo->progress)->pass_counter = cinfo->output_scanline;
    ((struct jpeg_progress_mgr *)cinfo->progress)->pass_limit = cinfo->output_height;
    (*((struct jpeg_progress_mgr *)cinfo->progress)->progress_monitor)((j_common_ptr)cinfo);
  }
  lines_per_MCU_row = cinfo->max_v_samp_factor * cinfo->min_DCT_scaled_size;
  if (max_lines < lines_per_MCU_row) {
    ERREXIT(cinfo, JERR_BUFFER_SIZE);
  }
  if (!(*((struct jpeg_d_coef_controller *)cinfo->coef)->decompress_data)(cinfo, data)) {
    return 0;
  }
  cinfo->output_scanline += lines_per_MCU_row;
  return lines_per_MCU_row;
}

long jpeg_finish_decompress(j_decompress_ptr cinfo) {
  if (cinfo->global_state == DSTATE_SCANNING || cinfo->global_state == DSTATE_RAW_OK) {
    if (cinfo->output_scanline < cinfo->output_height) {
      ERREXIT(cinfo, JERR_TOO_LITTLE_DATA);
    }
    (*cinfo->master->finish_pass)(cinfo);
    cinfo->global_state = DSTATE_STOPPING;
  } else if (cinfo->global_state != DSTATE_STOPPING) {
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  }
  if (!cinfo->master->eoi_processed) {
    switch ((*cinfo->marker->read_markers)(cinfo)) {
      case JPEG_REACHED_EOI:
        break;
      case JPEG_REACHED_SOS:
        ERREXIT(cinfo, JERR_EOI_EXPECTED);
        break;
      case JPEG_SUSPENDED:
        return 0;
    }
  }
  (*cinfo->src->term_source)(cinfo);
  jpeg_abort((j_common_ptr)cinfo);
  return 1;
}

void jpeg_abort_decompress(j_decompress_ptr cinfo) {
  jpeg_abort((j_common_ptr)cinfo);
}
