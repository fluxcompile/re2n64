#include "common/common.h"

/* jutils.c: the IJG JPEG library's (release 5) utility routines */

long jdiv_round_up(long a, long b) {
  return (a + b - 1) / b;
}

long jround_up(long a, long b) {
  a += b - 1;
  return a - (a % b);
}

void jcopy_sample_rows(uchar **input_array, long source_row, uchar **output_array, long dest_row, long num_rows,
                       ulong num_cols) {
  uchar *inptr;
  uchar *outptr;
  ulong count;
  long row;

  input_array += source_row;
  output_array += dest_row;
  for (row = num_rows; row > 0; row--) {
    inptr = *input_array++;
    outptr = *output_array++;
    for (count = num_cols; count > 0; count--) {
      *outptr++ = *inptr++;
    }
  }
}

void jcopy_block_row(short *input_row, short *output_row, ulong num_blocks) {
  short *inptr;
  short *outptr;
  long count;

  inptr = input_row;
  outptr = output_row;
  for (count = (long)num_blocks * 64; count > 0; count--) {
    *outptr++ = *inptr++;
  }
}

void jzero_far(void *target, ulong bytestozero) {
  char *ptr;
  ulong count;

  ptr = target;
  for (count = bytestozero; count > 0; count--) {
    *ptr++ = 0;
  }
}
