#include "common/common.h"
#include "common/jpeglib.h"

/* jidctfst.c: the IJG JPEG library's (release 5) fast integer inverse DCT (AA&N), without accurate rounding */

#define DCTSIZE 8
#define DCTSIZE2 64
#define CENTERJSAMPLE 128
#define MAXJSAMPLE 255
#define RANGE_MASK (MAXJSAMPLE * 4 + 3)
#define IDCT_range_limit(cinfo) ((cinfo)->sample_range_limit + CENTERJSAMPLE)
#define DCTELEM long
#define IFAST_MULT_TYPE long

#define CONST_BITS 8
#define PASS1_BITS 2

#define FIX_1_082392200 ((long)277)
#define FIX_1_414213562 ((long)362)
#define FIX_1_847759065 ((long)473)
#define FIX_2_613125930 ((long)669)

#define DESCALE(x, n) ((x) >> (n))
#define MULTIPLY(var, const) ((DCTELEM)DESCALE((var) * (const), CONST_BITS))
#define DEQUANTIZE(coef, quantval) (((IFAST_MULT_TYPE)(coef)) * (quantval))
#define IDESCALE(x, n) ((long)((x) >> (n)))

void jpeg_idct_ifast(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                     ulong output_col) {
  DCTELEM tmp0;
  DCTELEM tmp1;
  DCTELEM tmp2;
  DCTELEM tmp3;
  DCTELEM tmp4;
  DCTELEM tmp5;
  DCTELEM tmp6;
  DCTELEM tmp7;
  DCTELEM tmp10;
  DCTELEM tmp11;
  DCTELEM tmp12;
  DCTELEM tmp13;
  DCTELEM z5;
  DCTELEM z10;
  DCTELEM z11;
  DCTELEM z12;
  DCTELEM z13;
  short *inptr;
  IFAST_MULT_TYPE *quantptr;
  long *wsptr;
  uchar *outptr;
  uchar *range_limit = IDCT_range_limit(cinfo);
  long ctr;
  long workspace[DCTSIZE2];

  inptr = coef_block;
  quantptr = (IFAST_MULT_TYPE *)compptr->dct_table;
  wsptr = workspace;
  ctr = DCTSIZE;
  while (1) {
    if (!(ctr > 0)) {
      break;
    }
    if ((inptr[DCTSIZE * 1] | inptr[DCTSIZE * 2] | inptr[DCTSIZE * 3] | inptr[DCTSIZE * 4] | inptr[DCTSIZE * 5] |
         inptr[DCTSIZE * 6] | inptr[DCTSIZE * 7]) == 0) {
      long dcval = (long)DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);

      wsptr[DCTSIZE * 0] = dcval;
      wsptr[DCTSIZE * 1] = dcval;
      wsptr[DCTSIZE * 2] = dcval;
      wsptr[DCTSIZE * 3] = dcval;
      wsptr[DCTSIZE * 4] = dcval;
      wsptr[DCTSIZE * 5] = dcval;
      wsptr[DCTSIZE * 6] = dcval;
      wsptr[DCTSIZE * 7] = dcval;

      inptr++;
      quantptr++;
      wsptr++;
      goto next1;
    }

    tmp0 = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);
    tmp1 = DEQUANTIZE(inptr[DCTSIZE * 2], quantptr[DCTSIZE * 2]);
    tmp2 = DEQUANTIZE(inptr[DCTSIZE * 4], quantptr[DCTSIZE * 4]);
    tmp3 = DEQUANTIZE(inptr[DCTSIZE * 6], quantptr[DCTSIZE * 6]);

    tmp10 = tmp0 + tmp2;
    tmp11 = tmp0 - tmp2;

    tmp13 = tmp1 + tmp3;
    tmp12 = MULTIPLY(tmp1 - tmp3, FIX_1_414213562) - tmp13;

    tmp0 = tmp10 + tmp13;
    tmp3 = tmp10 - tmp13;
    tmp1 = tmp11 + tmp12;
    tmp2 = tmp11 - tmp12;

    tmp4 = DEQUANTIZE(inptr[DCTSIZE * 1], quantptr[DCTSIZE * 1]);
    tmp5 = DEQUANTIZE(inptr[DCTSIZE * 3], quantptr[DCTSIZE * 3]);
    tmp6 = DEQUANTIZE(inptr[DCTSIZE * 5], quantptr[DCTSIZE * 5]);
    tmp7 = DEQUANTIZE(inptr[DCTSIZE * 7], quantptr[DCTSIZE * 7]);

    z13 = tmp6 + tmp5;
    z10 = tmp6 - tmp5;
    z11 = tmp4 + tmp7;
    z12 = tmp4 - tmp7;

    tmp7 = z11 + z13;
    tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

    z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
    tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
    tmp12 = MULTIPLY(z10, - FIX_2_613125930) + z5;

    tmp6 = tmp12 - tmp7;
    tmp5 = tmp11 - tmp6;
    tmp4 = tmp10 + tmp5;

    wsptr[DCTSIZE * 0] = (long)(tmp0 + tmp7);
    wsptr[DCTSIZE * 7] = (long)(tmp0 - tmp7);
    wsptr[DCTSIZE * 1] = (long)(tmp1 + tmp6);
    wsptr[DCTSIZE * 6] = (long)(tmp1 - tmp6);
    wsptr[DCTSIZE * 2] = (long)(tmp2 + tmp5);
    wsptr[DCTSIZE * 5] = (long)(tmp2 - tmp5);
    wsptr[DCTSIZE * 4] = (long)(tmp3 + tmp4);
    wsptr[DCTSIZE * 3] = (long)(tmp3 - tmp4);

    inptr++;
    quantptr++;
    wsptr++;
  next1:
    ctr--;
  }

  wsptr = workspace;
  ctr = 0;
  while (1) {
    if (!(ctr < DCTSIZE)) {
      break;
    }
    outptr = output_buf[ctr] + output_col;

    if ((wsptr[1] | wsptr[2] | wsptr[3] | wsptr[4] | wsptr[5] | wsptr[6] | wsptr[7]) == 0) {
      uchar dcval = range_limit[IDESCALE(wsptr[0], PASS1_BITS + 3) & RANGE_MASK];

      outptr[0] = dcval;
      outptr[1] = dcval;
      outptr[2] = dcval;
      outptr[3] = dcval;
      outptr[4] = dcval;
      outptr[5] = dcval;
      outptr[6] = dcval;
      outptr[7] = dcval;

      wsptr += DCTSIZE;
      goto next2;
    }

    tmp10 = ((DCTELEM)wsptr[0] + (DCTELEM)wsptr[4]);
    tmp11 = ((DCTELEM)wsptr[0] - (DCTELEM)wsptr[4]);

    tmp13 = ((DCTELEM)wsptr[2] + (DCTELEM)wsptr[6]);
    tmp12 = MULTIPLY((DCTELEM)wsptr[2] - (DCTELEM)wsptr[6], FIX_1_414213562) - tmp13;

    tmp0 = tmp10 + tmp13;
    tmp3 = tmp10 - tmp13;
    tmp1 = tmp11 + tmp12;
    tmp2 = tmp11 - tmp12;

    z13 = (DCTELEM)wsptr[5] + (DCTELEM)wsptr[3];
    z10 = (DCTELEM)wsptr[5] - (DCTELEM)wsptr[3];
    z11 = (DCTELEM)wsptr[1] + (DCTELEM)wsptr[7];
    z12 = (DCTELEM)wsptr[1] - (DCTELEM)wsptr[7];

    tmp7 = z11 + z13;
    tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

    z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
    tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
    tmp12 = MULTIPLY(z10, - FIX_2_613125930) + z5;

    tmp6 = tmp12 - tmp7;
    tmp5 = tmp11 - tmp6;
    tmp4 = tmp10 + tmp5;

    outptr[0] = range_limit[IDESCALE(tmp0 + tmp7, PASS1_BITS + 3) & RANGE_MASK];
    outptr[7] = range_limit[IDESCALE(tmp0 - tmp7, PASS1_BITS + 3) & RANGE_MASK];
    outptr[1] = range_limit[IDESCALE(tmp1 + tmp6, PASS1_BITS + 3) & RANGE_MASK];
    outptr[6] = range_limit[IDESCALE(tmp1 - tmp6, PASS1_BITS + 3) & RANGE_MASK];
    outptr[2] = range_limit[IDESCALE(tmp2 + tmp5, PASS1_BITS + 3) & RANGE_MASK];
    outptr[5] = range_limit[IDESCALE(tmp2 - tmp5, PASS1_BITS + 3) & RANGE_MASK];
    outptr[4] = range_limit[IDESCALE(tmp3 + tmp4, PASS1_BITS + 3) & RANGE_MASK];
    outptr[3] = range_limit[IDESCALE(tmp3 - tmp4, PASS1_BITS + 3) & RANGE_MASK];

    wsptr += DCTSIZE;
  next2:
    ctr++;
  }
}
