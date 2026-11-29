#include "common/common.h"
#include "common/jpeglib.h"

/* jidctflt.c: the IJG JPEG library's (release 5) floating-point inverse DCT */

#define DCTSIZE 8
#define DCTSIZE2 64
#define CENTERJSAMPLE 128
#define MAXJSAMPLE 255
#define RANGE_MASK (MAXJSAMPLE * 4 + 3)
#define IDCT_range_limit(cinfo) ((cinfo)->sample_range_limit + CENTERJSAMPLE)
#define FAST_FLOAT float
#define FLOAT_MULT_TYPE float

#define ONE ((long)1)
#define RIGHT_SHIFT(x, shft) ((x) >> (shft))
#define DESCALE(x, n) RIGHT_SHIFT((x) + (ONE << ((n) - 1)), n)
#define DEQUANTIZE(coef, quantval) (((FAST_FLOAT)(coef)) * (quantval))

void jpeg_idct_float(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                     ulong output_col) {
  FAST_FLOAT tmp0;
  FAST_FLOAT tmp1;
  FAST_FLOAT tmp2;
  FAST_FLOAT tmp3;
  FAST_FLOAT tmp4;
  FAST_FLOAT tmp5;
  FAST_FLOAT tmp6;
  FAST_FLOAT tmp7;
  FAST_FLOAT tmp10;
  FAST_FLOAT tmp11;
  FAST_FLOAT tmp12;
  FAST_FLOAT tmp13;
  FAST_FLOAT z5;
  FAST_FLOAT z10;
  FAST_FLOAT z11;
  FAST_FLOAT z12;
  FAST_FLOAT z13;
  short *inptr;
  FLOAT_MULT_TYPE *quantptr;
  FAST_FLOAT *wsptr;
  uchar *outptr;
  uchar *range_limit = IDCT_range_limit(cinfo);
  long ctr;
  FAST_FLOAT workspace[DCTSIZE2];

  inptr = coef_block;
  quantptr = (FLOAT_MULT_TYPE *)compptr->dct_table;
  wsptr = workspace;
  ctr = DCTSIZE;
  while (1) {
    if (!(ctr > 0)) {
      break;
    }
    if ((inptr[DCTSIZE * 1] | inptr[DCTSIZE * 2] | inptr[DCTSIZE * 3] | inptr[DCTSIZE * 4] | inptr[DCTSIZE * 5] |
         inptr[DCTSIZE * 6] | inptr[DCTSIZE * 7]) == 0) {
      FAST_FLOAT dcval = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);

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
    tmp12 = (tmp1 - tmp3) * ((FAST_FLOAT)1.414213562) - tmp13;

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
    tmp11 = (z11 - z13) * ((FAST_FLOAT)1.414213562);

    z5 = (z10 + z12) * ((FAST_FLOAT)1.847759065);
    tmp10 = ((FAST_FLOAT)1.082392200) * z12 - z5;
    tmp12 = ((FAST_FLOAT) -2.613125930) * z10 + z5;

    tmp6 = tmp12 - tmp7;
    tmp5 = tmp11 - tmp6;
    tmp4 = tmp10 + tmp5;

    wsptr[DCTSIZE * 0] = tmp0 + tmp7;
    wsptr[DCTSIZE * 7] = tmp0 - tmp7;
    wsptr[DCTSIZE * 1] = tmp1 + tmp6;
    wsptr[DCTSIZE * 6] = tmp1 - tmp6;
    wsptr[DCTSIZE * 2] = tmp2 + tmp5;
    wsptr[DCTSIZE * 5] = tmp2 - tmp5;
    wsptr[DCTSIZE * 4] = tmp3 + tmp4;
    wsptr[DCTSIZE * 3] = tmp3 - tmp4;

    inptr++;
    quantptr++;
    wsptr++;
  next1:
    ctr--;
  }

  wsptr = workspace;
  for (ctr = 0; ctr < DCTSIZE; ctr++) {
    outptr = output_buf[ctr] + output_col;

    tmp10 = wsptr[0] + wsptr[4];
    tmp11 = wsptr[0] - wsptr[4];

    tmp13 = wsptr[2] + wsptr[6];
    tmp12 = (wsptr[2] - wsptr[6]) * ((FAST_FLOAT)1.414213562) - tmp13;

    tmp0 = tmp10 + tmp13;
    tmp3 = tmp10 - tmp13;
    tmp1 = tmp11 + tmp12;
    tmp2 = tmp11 - tmp12;

    z13 = wsptr[5] + wsptr[3];
    z10 = wsptr[5] - wsptr[3];
    z11 = wsptr[1] + wsptr[7];
    z12 = wsptr[1] - wsptr[7];

    tmp7 = z11 + z13;
    tmp11 = (z11 - z13) * ((FAST_FLOAT)1.414213562);

    z5 = (z10 + z12) * ((FAST_FLOAT)1.847759065);
    tmp10 = ((FAST_FLOAT)1.082392200) * z12 - z5;
    tmp12 = ((FAST_FLOAT) -2.613125930) * z10 + z5;

    tmp6 = tmp12 - tmp7;
    tmp5 = tmp11 - tmp6;
    tmp4 = tmp10 + tmp5;

    outptr[0] = range_limit[(long)DESCALE((long)(tmp0 + tmp7), 3) & RANGE_MASK];
    outptr[7] = range_limit[(long)DESCALE((long)(tmp0 - tmp7), 3) & RANGE_MASK];
    outptr[1] = range_limit[(long)DESCALE((long)(tmp1 + tmp6), 3) & RANGE_MASK];
    outptr[6] = range_limit[(long)DESCALE((long)(tmp1 - tmp6), 3) & RANGE_MASK];
    outptr[2] = range_limit[(long)DESCALE((long)(tmp2 + tmp5), 3) & RANGE_MASK];
    outptr[5] = range_limit[(long)DESCALE((long)(tmp2 - tmp5), 3) & RANGE_MASK];
    outptr[4] = range_limit[(long)DESCALE((long)(tmp3 + tmp4), 3) & RANGE_MASK];
    outptr[3] = range_limit[(long)DESCALE((long)(tmp3 - tmp4), 3) & RANGE_MASK];

    wsptr += DCTSIZE;
  }
}
