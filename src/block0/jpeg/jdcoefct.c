#include "common/common.h"
#include "common/jpeglib.h"

/* jdcoefct.c: the IJG JPEG library's (release 5) coefficient buffer controller */

#define D_MAX_BLOCKS_IN_MCU 10

typedef struct {
  struct jpeg_d_coef_controller pub;
  ulong MCU_col_num;
  ulong MCU_row_num;
  JBLOCK *MCU_buffer[D_MAX_BLOCKS_IN_MCU];
  void *whole_image;
  uchar unk_3c[0x24];
} my_coef_controller;

typedef void (*inverse_DCT_method_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block,
                                       uchar **output_buf, ulong output_col);
typedef struct {
  void (*start_input_pass)(j_decompress_ptr cinfo);
  void (*start_output_pass)(j_decompress_ptr cinfo);
  inverse_DCT_method_ptr inverse_DCT[10];
} jpeg_idct_mgr;
void jzero_far(void *target, ulong bytestozero);
long decompress_onepass(j_decompress_ptr cinfo, uchar ***output_buf);

void start_pass_coef(j_decompress_ptr cinfo, long pass_mode) {
  my_coef_controller *coef = (my_coef_controller *)cinfo->coef;

  coef->MCU_col_num = 0;
  coef->MCU_row_num = 0;
  switch (pass_mode) {
    case 0:
      if (coef->whole_image != NULL) {
        ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
      }
      coef->pub.decompress_data = decompress_onepass;
      break;
    default:
      ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
      break;
  }
}

long decompress_onepass(j_decompress_ptr cinfo, uchar ***output_buf) {
  my_coef_controller *coef = (my_coef_controller *)cinfo->coef;
  ulong MCU_col_num;
  ulong last_MCU_col = cinfo->MCUs_per_row - 1;
  ulong last_MCU_row = cinfo->MCU_rows_in_scan - 1;
  long blkn, ci, xindex, yindex, useful_width;
  uchar **output_ptr;
  ulong start_col, output_col;
  jpeg_component_info *compptr;
  inverse_DCT_method_ptr inverse_DCT;

  for (MCU_col_num = coef->MCU_col_num; MCU_col_num <= last_MCU_col; MCU_col_num++) {
    jzero_far(coef->MCU_buffer[0], cinfo->blocks_in_MCU * sizeof(JBLOCK));
    if (!(*cinfo->entropy->decode_mcu)(cinfo, coef->MCU_buffer)) {
      coef->MCU_col_num = MCU_col_num;
      return 0;
    }
    blkn = 0;
    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
      compptr = cinfo->cur_comp_info[ci];
      if (!compptr->component_needed) {
        blkn += compptr->MCU_blocks;
        continue;
      }
      inverse_DCT = ((jpeg_idct_mgr *)cinfo->idct)->inverse_DCT[compptr->component_index];
      useful_width = (MCU_col_num < last_MCU_col) ? compptr->MCU_width : compptr->last_col_width;
      output_ptr = output_buf[ci];
      start_col = MCU_col_num * compptr->MCU_sample_width;
      for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
        if (coef->MCU_row_num < last_MCU_row || yindex < compptr->last_row_height) {
          output_col = start_col;
          for (xindex = 0; xindex < useful_width; xindex++) {
            (*inverse_DCT)(cinfo, compptr, (short *)coef->MCU_buffer[blkn + xindex], output_ptr, output_col);
            output_col += compptr->DCT_scaled_size;
          }
        }
        blkn += compptr->MCU_width;
        output_ptr += compptr->DCT_scaled_size;
      }
    }
  }
  coef->MCU_col_num = 0;
  coef->MCU_row_num++;
  return 1;
}

void jinit_d_coef_controller(j_decompress_ptr cinfo, long need_full_buffer) {
  my_coef_controller *coef;
  long i;
  JBLOCK *buffer;

  coef = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_coef_controller));
  cinfo->coef = coef;
  coef->pub.start_pass = start_pass_coef;
  if (need_full_buffer) {
    ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
  } else {
    buffer = (*cinfo->mem->alloc_large)((j_common_ptr)cinfo, JPOOL_IMAGE, D_MAX_BLOCKS_IN_MCU * sizeof(JBLOCK));
    for (i = 0; i < D_MAX_BLOCKS_IN_MCU; i++) {
      coef->MCU_buffer[i] = buffer + i;
    }
    coef->whole_image = NULL;
  }
}
