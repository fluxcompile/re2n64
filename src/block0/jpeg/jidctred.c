#include "common/common.h"
#include "common/jpeglib.h"

/* jidctred.c: the IJG JPEG library's (release 5) reduced-size inverse DCTs */

#define CENTERJSAMPLE 128
#define RANGE_MASK 0x3FF

#define DCTSIZE 8
#define CONST_BITS 13
#define PASS1_BITS 2
#define DESCALE(x, n) (((x) + (1 << ((n) - 1))) >> (n))

#define FIX_0_211164243 1730
#define FIX_0_509795579 4176
#define FIX_0_601344887 4926
#define FIX_0_720959822 5906
#define FIX_0_765366865 6270
#define FIX_0_850430095 6967
#define FIX_0_899976223 7373
#define FIX_1_061594337 8697
#define FIX_1_272758580 10426
#define FIX_1_451774981 11893
#define FIX_1_847759065 15137
#define FIX_2_172734803 17799
#define FIX_2_562915447 20995
#define FIX_3_624509785 29692

void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col) {
  long tmp0;
  long tmp2;
  long tmp10;
  long tmp12;
  long z1;
  long z2;
  long z3;
  long z4;
  short *inptr;
  long *quantptr;
  long *wsptr;
  uchar *outptr;
  uchar *range_limit = cinfo->sample_range_limit + CENTERJSAMPLE;
  long ctr;
  long workspace[DCTSIZE * 4];

  /* Pass 1: process columns from input, store into work array. */
  inptr = coef_block;
  quantptr = (long *)compptr->dct_table;
  wsptr = workspace;
  ctr = DCTSIZE;
  while (1) {
    if (!(ctr > 0)) {
      break;
    }
    /* Don't bother to process column 4, because second pass won't use it */
    if (ctr == DCTSIZE - 4) {
      goto next1;
    }
    if ((inptr[DCTSIZE * 1] | inptr[DCTSIZE * 2] | inptr[DCTSIZE * 3] | inptr[DCTSIZE * 5] | inptr[DCTSIZE * 6] |
         inptr[DCTSIZE * 7]) == 0) {
      /* AC terms all zero; we need not examine term 4 for 4x4 output */
      long dcval = (inptr[DCTSIZE * 0] * quantptr[DCTSIZE * 0]) << PASS1_BITS;

      wsptr[DCTSIZE * 0] = dcval;
      wsptr[DCTSIZE * 1] = dcval;
      wsptr[DCTSIZE * 2] = dcval;
      wsptr[DCTSIZE * 3] = dcval;
      goto next1;
    }

    /* Even part */
    tmp0 = inptr[DCTSIZE * 0] * quantptr[DCTSIZE * 0];
    tmp0 <<= (CONST_BITS + 1);

    z2 = inptr[DCTSIZE * 2] * quantptr[DCTSIZE * 2];
    z3 = inptr[DCTSIZE * 6] * quantptr[DCTSIZE * 6];

    tmp2 = z2 * FIX_1_847759065 + z3 * -FIX_0_765366865;

    tmp10 = tmp0 + tmp2;
    tmp12 = tmp0 - tmp2;

    /* Odd part */
    z1 = inptr[DCTSIZE * 7] * quantptr[DCTSIZE * 7];
    z2 = inptr[DCTSIZE * 5] * quantptr[DCTSIZE * 5];
    z3 = inptr[DCTSIZE * 3] * quantptr[DCTSIZE * 3];
    z4 = inptr[DCTSIZE * 1] * quantptr[DCTSIZE * 1];

    tmp0 = z1 * -FIX_0_211164243   /* sqrt(2) * (c3-c1) */
           + z2 * FIX_1_451774981  /* sqrt(2) * (c3+c7) */
           + z3 * -FIX_2_172734803 /* sqrt(2) * (-c1-c5) */
           + z4 * FIX_1_061594337; /* sqrt(2) * (c5+c7) */

    tmp2 = z1 * -FIX_0_509795579   /* sqrt(2) * (c7-c5) */
           + z2 * -FIX_0_601344887 /* sqrt(2) * (c5-c1) */
           + z3 * FIX_0_899976223  /* sqrt(2) * (c3-c7) */
           + z4 * FIX_2_562915447; /* sqrt(2) * (c1+c3) */

    /* Final output stage */
    wsptr[DCTSIZE * 0] = DESCALE(tmp10 + tmp2, CONST_BITS - PASS1_BITS + 1);
    wsptr[DCTSIZE * 3] = DESCALE(tmp10 - tmp2, CONST_BITS - PASS1_BITS + 1);
    wsptr[DCTSIZE * 1] = DESCALE(tmp12 + tmp0, CONST_BITS - PASS1_BITS + 1);
    wsptr[DCTSIZE * 2] = DESCALE(tmp12 - tmp0, CONST_BITS - PASS1_BITS + 1);
  next1:
    inptr++;
    quantptr++;
    wsptr++;
    ctr--;
  }

  /* Pass 2: process 4 rows from work array, store into output array. */
  wsptr = workspace;
  ctr = 0;
  while (1) {
    if (!(ctr < 4)) {
      break;
    }
    outptr = output_buf[ctr] + output_col;
    if ((wsptr[1] | wsptr[2] | wsptr[3] | wsptr[5] | wsptr[6] | wsptr[7]) == 0) {
      /* AC terms all zero */
      uchar dcval = range_limit[DESCALE(wsptr[0], PASS1_BITS + 3) & RANGE_MASK];

      outptr[0] = dcval;
      outptr[1] = dcval;
      outptr[2] = dcval;
      outptr[3] = dcval;
      wsptr += DCTSIZE; /* advance pointer to next row */
      goto next2;
    }

    /* Even part */
    tmp0 = wsptr[0] << (CONST_BITS + 1);

    tmp2 = wsptr[2] * FIX_1_847759065 + wsptr[6] * -FIX_0_765366865;

    tmp10 = tmp0 + tmp2;
    tmp12 = tmp0 - tmp2;

    /* Odd part */
    z1 = wsptr[7];
    z2 = wsptr[5];
    z3 = wsptr[3];
    z4 = wsptr[1];

    tmp0 = z1 * -FIX_0_211164243   /* sqrt(2) * (c3-c1) */
           + z2 * FIX_1_451774981  /* sqrt(2) * (c3+c7) */
           + z3 * -FIX_2_172734803 /* sqrt(2) * (-c1-c5) */
           + z4 * FIX_1_061594337; /* sqrt(2) * (c5+c7) */

    tmp2 = z1 * -FIX_0_509795579   /* sqrt(2) * (c7-c5) */
           + z2 * -FIX_0_601344887 /* sqrt(2) * (c5-c1) */
           + z3 * FIX_0_899976223  /* sqrt(2) * (c3-c7) */
           + z4 * FIX_2_562915447; /* sqrt(2) * (c1+c3) */

    /* Final output stage */
    outptr[0] = range_limit[DESCALE(tmp10 + tmp2, CONST_BITS + PASS1_BITS + 3 + 1) & RANGE_MASK];
    outptr[3] = range_limit[DESCALE(tmp10 - tmp2, CONST_BITS + PASS1_BITS + 3 + 1) & RANGE_MASK];
    outptr[1] = range_limit[DESCALE(tmp12 + tmp0, CONST_BITS + PASS1_BITS + 3 + 1) & RANGE_MASK];
    outptr[2] = range_limit[DESCALE(tmp12 - tmp0, CONST_BITS + PASS1_BITS + 3 + 1) & RANGE_MASK];
    wsptr += DCTSIZE; /* advance pointer to next row */
  next2:
    ctr++;
  }
}

void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col) {
  long tmp0;
  long tmp10;
  long z1;
  short *inptr;
  long *quantptr;
  long *wsptr;
  uchar *outptr;
  uchar *range_limit = cinfo->sample_range_limit + CENTERJSAMPLE;
  long ctr;
  long workspace[DCTSIZE * 2];

  /* Pass 1: process columns from input, store into work array. */
  inptr = coef_block;
  quantptr = (long *)compptr->dct_table;
  wsptr = workspace;
  ctr = DCTSIZE;
  while (1) {
    if (!(ctr > 0)) {
      break;
    }
    /* Don't bother to process columns 2,4,6 */
    if (ctr == DCTSIZE - 2 || ctr == DCTSIZE - 4 || ctr == DCTSIZE - 6) {
      goto next1;
    }
    if ((inptr[DCTSIZE * 1] | inptr[DCTSIZE * 3] | inptr[DCTSIZE * 5] | inptr[DCTSIZE * 7]) == 0) {
      /* AC terms all zero; we need not examine terms 2,4,6 for 2x2 output */
      long dcval = (inptr[DCTSIZE * 0] * quantptr[DCTSIZE * 0]) << PASS1_BITS;

      wsptr[DCTSIZE * 0] = dcval;
      wsptr[DCTSIZE * 1] = dcval;
      goto next1;
    }

    /* Even part */
    z1 = inptr[DCTSIZE * 0] * quantptr[DCTSIZE * 0];
    tmp10 = z1 << (CONST_BITS + 2);

    /* Odd part */
    z1 = inptr[DCTSIZE * 7] * quantptr[DCTSIZE * 7];
    tmp0 = z1 * -FIX_0_720959822; /* sqrt(2) * (c7-c5+c3-c1) */
    z1 = inptr[DCTSIZE * 5] * quantptr[DCTSIZE * 5];
    tmp0 += z1 * FIX_0_850430095; /* sqrt(2) * (-c1+c3+c5+c7) */
    z1 = inptr[DCTSIZE * 3] * quantptr[DCTSIZE * 3];
    tmp0 += z1 * -FIX_1_272758580; /* sqrt(2) * (-c1+c3-c5-c7) */
    z1 = inptr[DCTSIZE * 1] * quantptr[DCTSIZE * 1];
    tmp0 += z1 * FIX_3_624509785; /* sqrt(2) * (c1+c3+c5+c7) */

    /* Final output stage */
    wsptr[DCTSIZE * 0] = DESCALE(tmp10 + tmp0, CONST_BITS - PASS1_BITS + 2);
    wsptr[DCTSIZE * 1] = DESCALE(tmp10 - tmp0, CONST_BITS - PASS1_BITS + 2);
  next1:
    inptr++;
    quantptr++;
    wsptr++;
    ctr--;
  }

  /* Pass 2: process 2 rows from work array, store into output array. */
  wsptr = workspace;
  ctr = 0;
  while (1) {
    if (!(ctr < 2)) {
      break;
    }
    outptr = output_buf[ctr] + output_col;
    if ((wsptr[1] | wsptr[3] | wsptr[5] | wsptr[7]) == 0) {
      /* AC terms all zero */
      uchar dcval = range_limit[DESCALE(wsptr[0], PASS1_BITS + 3) & RANGE_MASK];

      outptr[0] = dcval;
      outptr[1] = dcval;
      wsptr += DCTSIZE; /* advance pointer to next row */
      goto next2;
    }

    /* Even part */
    tmp10 = wsptr[0] << (CONST_BITS + 2);

    /* Odd part */
    tmp0 = wsptr[7] * -FIX_0_720959822   /* sqrt(2) * (c7-c5+c3-c1) */
           + wsptr[5] * FIX_0_850430095  /* sqrt(2) * (-c1+c3+c5+c7) */
           + wsptr[3] * -FIX_1_272758580 /* sqrt(2) * (-c1+c3-c5-c7) */
           + wsptr[1] * FIX_3_624509785; /* sqrt(2) * (c1+c3+c5+c7) */

    /* Final output stage */
    outptr[0] = range_limit[DESCALE(tmp10 + tmp0, CONST_BITS + PASS1_BITS + 3 + 2) & RANGE_MASK];
    outptr[1] = range_limit[DESCALE(tmp10 - tmp0, CONST_BITS + PASS1_BITS + 3 + 2) & RANGE_MASK];
    wsptr += DCTSIZE; /* advance pointer to next row */
  next2:
    ctr++;
  }
}

void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, short *coef_block, uchar **output_buf,
                   ulong output_col) {
  long dcval;
  long *quantptr;
  uchar *range_limit = cinfo->sample_range_limit + CENTERJSAMPLE;

  quantptr = (long *)compptr->dct_table;
  dcval = coef_block[0] * quantptr[0];
  dcval = (dcval + (1 << 2)) >> 3;
  output_buf[0][output_col] = range_limit[dcval & RANGE_MASK];
}
