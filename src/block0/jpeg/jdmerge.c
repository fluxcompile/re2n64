#include "common/common.h"
#include "common/jpeglib.h"

#define SCALEBITS 16
#define RGB_BLUE 2
#define RGB_GREEN 1
#define RGB_PIXELSIZE 3
#define RGB_RED 0
#define RIGHT_SHIFT(x, shft) ((x) >> (shft))
#define SHIFT_TEMPS
#define ONE_HALF ((long)1 << (SCALEBITS - 1))
#define FIX(x) ((long)((x) * (1L << SCALEBITS) + 0.5))
/* jdmerge.c: the IJG JPEG library's (release 5) merged upsampler / color converter (2h1v and 2h2v
   YCC->RGB) */

typedef struct {
  struct jpeg_upsampler pub;
  void (*upmethod)();
  long *Cr_r_tab;
  long *Cb_b_tab;
  long *Cr_g_tab;
  long *Cb_g_tab;
  uchar *spare_row;
  long spare_full;
  ulong out_row_width;
  ulong rows_to_go;
} my_upsampler;
void start_pass_merged_upsample(j_decompress_ptr cinfo);
void h2v1_merged_upsample();

void h2v2_merged_upsample();

void merged_1v_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail);
void merged_2v_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail);
void jcopy_sample_rows(uchar **input_array, long source_row, uchar **output_array, long dest_row, long num_rows,
                       ulong num_cols);

long Merged_tab_built = 0;
long Merged_Cr_r_tab[256] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
long Merged_Cb_b_tab[256] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
long Merged_Cr_g_tab[256] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
long Merged_Cb_g_tab[256] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
ulong D_800EA264[3] = {
  0x00000000, 0x00000000, 0x00000000
};

void start_pass_merged_upsample(j_decompress_ptr cinfo) {
  my_upsampler *upsample = (my_upsampler *)cinfo->upsample;
  long i, x2;

  upsample->spare_full = 0;
  upsample->rows_to_go = cinfo->output_height;
  upsample->Cr_r_tab = Merged_Cr_r_tab;
  upsample->Cb_b_tab = Merged_Cb_b_tab;
  upsample->Cr_g_tab = Merged_Cr_g_tab;
  upsample->Cb_g_tab = Merged_Cb_g_tab;
  if (!Merged_tab_built) {
    for (i = 0; i <= 255; i++) {
      x2 = 2 * i - 255;
      upsample->Cr_r_tab[i] = RIGHT_SHIFT(FIX(1.40200 / 2) * x2 + ONE_HALF, SCALEBITS);
      upsample->Cb_b_tab[i] = RIGHT_SHIFT(FIX(1.77200 / 2) * x2 + ONE_HALF, SCALEBITS);
      upsample->Cr_g_tab[i] = (-FIX(0.71414 / 2)) * x2;
      upsample->Cb_g_tab[i] = (-FIX(0.34414 / 2)) * x2 + ONE_HALF;
    }
    Merged_tab_built = 1;
  }
}

void merged_2v_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail) {
  my_upsampler *upsample = (my_upsampler *)cinfo->upsample;
  uchar *work_ptrs[2];
  ulong num_rows;

  if (upsample->spare_full) {
    jcopy_sample_rows(&upsample->spare_row, 0, output_buf + *out_row_ctr, 0, 1, upsample->out_row_width);
    num_rows = 1;
    upsample->spare_full = 0;
  } else {
    num_rows = 2;
    if (num_rows > upsample->rows_to_go) {
      num_rows = upsample->rows_to_go;
    }
    out_rows_avail -= *out_row_ctr;
    if (num_rows > out_rows_avail) {
      num_rows = out_rows_avail;
    }
    work_ptrs[0] = output_buf[*out_row_ctr];
    if (num_rows > 1) {
      work_ptrs[1] = output_buf[*out_row_ctr + 1];
    } else {
      work_ptrs[1] = upsample->spare_row;
      upsample->spare_full = 1;
    }
    (*upsample->upmethod)(cinfo, input_buf, *in_row_group_ctr, work_ptrs);
  }
  *out_row_ctr += num_rows;
  upsample->rows_to_go -= num_rows;
  if (!upsample->spare_full) {
    (*in_row_group_ctr)++;
  }
}

void merged_1v_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail) {
  my_upsampler *upsample = (my_upsampler *)cinfo->upsample;

  (*upsample->upmethod)(cinfo, input_buf, *in_row_group_ctr, output_buf + *out_row_ctr);
  (*out_row_ctr)++;
  (*in_row_group_ctr)++;
}

void h2v1_merged_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong in_row_group_ctr, uchar **output_buf) {
  my_upsampler *upsample = (my_upsampler *)cinfo->upsample;
  long y;
  long cred;
  long cgreen;
  long cblue;
  long cb;
  long cr;
  uchar *outptr;
  uchar *inptr0;
  uchar *inptr1;
  uchar *inptr2;
  ulong col;

  uchar *range_limit = cinfo->sample_range_limit;
  long *Crrtab = upsample->Cr_r_tab;
  long *Cbbtab = upsample->Cb_b_tab;
  long *Crgtab = upsample->Cr_g_tab;
  long *Cbgtab = upsample->Cb_g_tab;
  SHIFT_TEMPS inptr0 = input_buf[0][in_row_group_ctr];
  inptr1 = input_buf[1][in_row_group_ctr];
  inptr2 = input_buf[2][in_row_group_ctr];
  outptr = output_buf[0];

  for (col = cinfo->output_width >> 1; col > 0; col--) {
    cb = (*inptr1++);
    cr = (*inptr2++);
    cred = Crrtab[cr];
    cgreen = (long)RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr], SCALEBITS);
    cblue = Cbbtab[cb];

    y = (*inptr0++);
    outptr[RGB_RED] = range_limit[y + cred];
    outptr[RGB_GREEN] = range_limit[y + cgreen];
    outptr[RGB_BLUE] = range_limit[y + cblue];
    outptr += RGB_PIXELSIZE;
    y = (*inptr0++);
    outptr[RGB_RED] = range_limit[y + cred];
    outptr[RGB_GREEN] = range_limit[y + cgreen];
    outptr[RGB_BLUE] = range_limit[y + cblue];
    outptr += RGB_PIXELSIZE;
  }

  if (cinfo->output_width & 1) {
    cb = (*inptr1);
    cr = (*inptr2);
    cred = Crrtab[cr];
    cgreen = (long)RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr], SCALEBITS);
    cblue = Cbbtab[cb];
    y = (*inptr0);
    outptr[RGB_RED] = range_limit[y + cred];
    outptr[RGB_GREEN] = range_limit[y + cgreen];
    outptr[RGB_BLUE] = range_limit[y + cblue];
  }
}

void h2v2_merged_upsample(j_decompress_ptr cinfo, uchar ***input_buf, ulong in_row_group_ctr, uchar **output_buf) {
  my_upsampler *upsample = (my_upsampler *)cinfo->upsample;
  long y;
  long cred;
  long cgreen;
  long cblue;
  long cb;
  long cr;
  uchar *outptr0;
  uchar *outptr1;
  uchar *inptr00;
  uchar *inptr01;
  uchar *inptr1;
  uchar *inptr2;
  ulong col;

  uchar *range_limit = cinfo->sample_range_limit;
  long *Crrtab = upsample->Cr_r_tab;
  long *Cbbtab = upsample->Cb_b_tab;
  long *Crgtab = upsample->Cr_g_tab;
  long *Cbgtab = upsample->Cb_g_tab;
  SHIFT_TEMPS inptr00 = input_buf[0][in_row_group_ctr * 2];
  inptr01 = input_buf[0][in_row_group_ctr * 2 + 1];
  inptr1 = input_buf[1][in_row_group_ctr];
  inptr2 = input_buf[2][in_row_group_ctr];
  outptr0 = output_buf[0];
  outptr1 = output_buf[1];

  for (col = cinfo->output_width >> 1; col > 0; col--) {
    cb = (*inptr1++);
    cr = (*inptr2++);
    cred = Crrtab[cr];
    cgreen = (long)RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr], SCALEBITS);
    cblue = Cbbtab[cb];

    y = (*inptr00++);
    outptr0[RGB_RED] = range_limit[y + cred];
    outptr0[RGB_GREEN] = range_limit[y + cgreen];
    outptr0[RGB_BLUE] = range_limit[y + cblue];
    outptr0 += RGB_PIXELSIZE;
    y = (*inptr00++);
    outptr0[RGB_RED] = range_limit[y + cred];
    outptr0[RGB_GREEN] = range_limit[y + cgreen];
    outptr0[RGB_BLUE] = range_limit[y + cblue];
    outptr0 += RGB_PIXELSIZE;
    y = (*inptr01++);
    outptr1[RGB_RED] = range_limit[y + cred];
    outptr1[RGB_GREEN] = range_limit[y + cgreen];
    outptr1[RGB_BLUE] = range_limit[y + cblue];
    outptr1 += RGB_PIXELSIZE;
    y = (*inptr01++);
    outptr1[RGB_RED] = range_limit[y + cred];
    outptr1[RGB_GREEN] = range_limit[y + cgreen];
    outptr1[RGB_BLUE] = range_limit[y + cblue];
    outptr1 += RGB_PIXELSIZE;
  }

  if (cinfo->output_width & 1) {
    cb = (*inptr1);
    cr = (*inptr2);
    cred = Crrtab[cr];
    cgreen = (long)RIGHT_SHIFT(Cbgtab[cb] + Crgtab[cr], SCALEBITS);
    cblue = Cbbtab[cb];
    y = (*inptr00);
    outptr0[RGB_RED] = range_limit[y + cred];
    outptr0[RGB_GREEN] = range_limit[y + cgreen];
    outptr0[RGB_BLUE] = range_limit[y + cblue];
    y = (*inptr01);
    outptr1[RGB_RED] = range_limit[y + cred];
    outptr1[RGB_GREEN] = range_limit[y + cgreen];
    outptr1[RGB_BLUE] = range_limit[y + cblue];
  }
}

void jinit_merged_upsampler(j_decompress_ptr cinfo) {
  my_upsampler *upsample;

  upsample = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_upsampler));
  cinfo->upsample = &upsample->pub;
  upsample->pub.start_pass = start_pass_merged_upsample;
  upsample->pub.need_context_rows = 0;
  upsample->out_row_width = cinfo->output_width * cinfo->out_color_components;
  if (cinfo->max_v_samp_factor == 2) {
    upsample->pub.upsample = merged_2v_upsample;
    upsample->upmethod = h2v2_merged_upsample;
    upsample->spare_row = (*cinfo->mem->alloc_large)((j_common_ptr)cinfo, JPOOL_IMAGE, upsample->out_row_width);
  } else {
    upsample->pub.upsample = merged_1v_upsample;
    upsample->upmethod = h2v1_merged_upsample;
    upsample->spare_row = NULL;
  }
}
