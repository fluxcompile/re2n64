#include "common/common.h"
#include "common/jpeglib.h"

/* jddctmgr.c: the IJG JPEG library's (release 5) inverse DCT manager */

#define MAX_COMPONENTS 10
#define DCTSIZE 8
#define DCTSIZE2 64
#define JDCT_ISLOW 0
#define JDCT_IFAST 1
#define JDCT_FLOAT 2

typedef void (*inverse_DCT_method_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block,
                                       uchar **output_buf, ulong output_col);

typedef struct {
  void (*start_input_pass)(j_decompress_ptr cinfo);
  void (*start_output_pass)(j_decompress_ptr cinfo);
  inverse_DCT_method_ptr inverse_DCT[MAX_COMPONENTS];
  long real_method[MAX_COMPONENTS];
} my_idct_controller;

typedef my_idct_controller *my_idct_ptr;

static const short aanscales[DCTSIZE2] = {
  16384, 22725, 21407, 19266, 16384, 12873, 8867, 4520,
  22725, 31521, 29692, 26722, 22725, 17855, 12299, 6270,
  21407, 29692, 27969, 25172, 21407, 16819, 11585, 5906,
  19266, 26722, 25172, 22654, 19266, 15137, 10426, 5315,
  16384, 22725, 21407, 19266, 16384, 12873, 8867, 4520,
  12873, 17855, 16819, 15137, 12873, 10114, 6967, 3552,
  8867, 12299, 11585, 10426, 8867, 6967, 4799, 2446,
  4520, 6270, 5906, 5315, 4520, 3552, 2446, 1247,
};

static const double aanscalefactor[DCTSIZE] = {1.0, 1.387039845, 1.306562965, 1.175875602,
                                        1.0, 0.785694958, 0.541196100, 0.275899379};

static const long jpeg_zigzag_order[DCTSIZE2] = {
  0, 1, 5, 6, 14, 15, 27, 28,
  2, 4, 7, 13, 16, 26, 29, 42,
  3, 8, 12, 17, 25, 30, 41, 43,
  9, 11, 18, 24, 31, 40, 44, 53,
  10, 19, 23, 32, 39, 45, 52, 54,
  20, 22, 33, 38, 46, 51, 55, 60,
  21, 34, 37, 47, 50, 56, 59, 61,
  35, 36, 48, 49, 57, 58, 62, 63,
};

void start_input_pass(j_decompress_ptr cinfo);

void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col);
void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col);
void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col);
void jpeg_idct_ifast(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                     ulong output_col);
void jpeg_idct_float(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                     ulong output_col);

void start_input_pass(j_decompress_ptr cinfo) {
  my_idct_ptr idct = (my_idct_ptr)cinfo->idct;
  long ci;
  long qtblno;
  long i;
  jpeg_component_info *compptr;
  JQUANT_TBL *qtbl;

  ci = 0;
  while (1) {
    if (!(ci < cinfo->comps_in_scan)) {
      break;
    }
    compptr = cinfo->cur_comp_info[ci];
    qtblno = compptr->quant_tbl_no;
    if (qtblno < 0 || qtblno >= NUM_QUANT_TBLS || cinfo->quant_tbl_ptrs[qtblno] == NULL) {
      ERREXIT1(cinfo, JERR_NO_QUANT_TABLE, qtblno);
    }
    qtbl = cinfo->quant_tbl_ptrs[qtblno];
    if (compptr->dct_table != NULL) {
      goto next1;
    }
    switch (idct->real_method[compptr->component_index]) {
      case JDCT_ISLOW: {
        long *ismtbl;

        ismtbl = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, DCTSIZE2 * sizeof(long));
        compptr->dct_table = ismtbl;
        for (i = 0; i < DCTSIZE2; i++) {
          ismtbl[i] = qtbl->quantval[jpeg_zigzag_order[i]];
        }
      } break;
      case JDCT_IFAST: {
        long *ifmtbl;

        ifmtbl = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, DCTSIZE2 * sizeof(long));
        compptr->dct_table = ifmtbl;
        for (i = 0; i < DCTSIZE2; i++) {
          ifmtbl[i] = ((long)qtbl->quantval[jpeg_zigzag_order[i]] * aanscales[i] + (1 << 11)) >> 12;
        }
      } break;
      case JDCT_FLOAT: {
        float *fmtbl;
        long row;
        long col;

        compptr->dct_table = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, DCTSIZE2 * sizeof(float));
        fmtbl = (float *)compptr->dct_table;
        i = 0;
        for (row = 0; row < DCTSIZE; row++) {
          for (col = 0; col < DCTSIZE; col++) {
            fmtbl[i] = (double)qtbl->quantval[jpeg_zigzag_order[i]] * aanscalefactor[row] * aanscalefactor[col];
            i++;
          }
        }
      } break;
      default:
        ERREXIT(cinfo, JERR_NOT_COMPILED);
        break;
    }
  next1:
    ci++;
  }
}

void start_output_pass(j_decompress_ptr cinfo) {
  jpeg_component_info *compptr;
  long ci;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    if (!compptr->component_needed) {
      continue;
    }
    if (compptr->dct_table == NULL) {
      ERREXIT1(cinfo, JERR_NO_QUANT_TABLE, compptr->quant_tbl_no);
    }
  }
}

void jinit_inverse_dct(j_decompress_ptr cinfo) {
  my_idct_ptr idct;
  long ci;
  jpeg_component_info *compptr;

  idct = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_idct_controller));
  cinfo->idct = idct;
  idct->start_input_pass = start_input_pass;
  idct->start_output_pass = start_output_pass;
  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    compptr->dct_table = NULL;
    switch (compptr->DCT_scaled_size) {
      case 1:
        idct->inverse_DCT[ci] = jpeg_idct_1x1;
        idct->real_method[ci] = JDCT_ISLOW;
        break;
      case 2:
        idct->inverse_DCT[ci] = jpeg_idct_2x2;
        idct->real_method[ci] = JDCT_ISLOW;
        break;
      case 4:
        idct->inverse_DCT[ci] = jpeg_idct_4x4;
        idct->real_method[ci] = JDCT_ISLOW;
        break;
      case DCTSIZE:
        switch (cinfo->dct_method) {
          case JDCT_IFAST:
            idct->inverse_DCT[ci] = jpeg_idct_ifast;
            idct->real_method[ci] = JDCT_IFAST;
            break;
          case JDCT_FLOAT:
            idct->inverse_DCT[ci] = jpeg_idct_float;
            idct->real_method[ci] = JDCT_FLOAT;
            break;
          default:
            ERREXIT(cinfo, JERR_NOT_COMPILED);
            break;
        }
        break;
      default:
        ERREXIT1(cinfo, JERR_BAD_DCTSIZE, compptr->DCT_scaled_size);
        break;
    }
  }
}
