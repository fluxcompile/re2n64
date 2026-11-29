#include "common/common.h"
#include "common/jpeglib.h"
#include "block0/jpeg_glue.h"

extern long Screen_w;

void Jpeg_scale_task(uchar *pSrc, void *pDst, ulong w, ulong h, long a, long b, long c);

/* djpeg's progress monitor (cdjpeg.h) */
typedef struct {
  struct jpeg_progress_mgr pub;
  long completed_extra_passes;
  long total_extra_passes;
} *cd_progress_ptr;

void initial_setup(j_decompress_ptr cinfo);

long Bmp_scale_on = 1;
ulong D_800EA284[3] = {
  0x00000000, 0x00000000, 0x00000000
};

void put_pixel_rows(j_decompress_ptr cinfo, OUT_DEST *dest) {
  uchar **image_ptr;
  uchar *inptr;
  uchar *outptr;
  ulong col;
  long pad;

  image_ptr = ((uchar **(*)(j_common_ptr, void *, ulong, long))cinfo->mem->access_virt_sarray)(
      (j_common_ptr)cinfo, dest->whole_image, dest->cur_output_row, 1);
  dest->cur_output_row++;
  inptr = dest->buffer[0];
  outptr = image_ptr[0];
  for (col = cinfo->output_width; col > 0; col--) {
    outptr[2] = *inptr++;
    outptr[1] = *inptr++;
    outptr[0] = *inptr++;
    outptr += 3;
  }
  pad = dest->pad_bytes;
  while (--pad >= 0) {
    *outptr++ = 0;
  }
}

void start_output_bmp(void) {
}

void finish_output_bmp(j_decompress_ptr cinfo, OUT_DEST *dest) {
  uchar **image_ptr;
  void *pFile;
  ulong w;
  ulong h;

  pFile = dest->output_file;
  w = cinfo->output_width;
  h = cinfo->output_height;
  image_ptr = ((uchar **(*)(j_common_ptr, void *, ulong, long))cinfo->mem->access_virt_sarray)(
      (j_common_ptr)cinfo, dest->whole_image, 0, 0);
  if (Bmp_scale_on) {
    Jpeg_scale_task(image_ptr[0], pFile, w, h, Screen_w, Screen_h, Screen_w);
  }
}

/* libjpeg's jinit_write_bmp: the output module, its whole-image array and a one-row buffer */
OUT_DEST *Output_setup(j_decompress_ptr cinfo, void *pDst) {
  OUT_DEST *dest;
  ulong row_width;

  dest = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(OUT_DEST));
  dest->start_output = start_output_bmp;
  dest->finish_output = finish_output_bmp;
  dest->pDst = pDst;
  dest->put_pixel_rows = put_pixel_rows;
  initial_setup(cinfo);
  row_width = cinfo->output_width * cinfo->output_components;
  dest->data_width = row_width;
  while ((row_width & 3) != 0) {
    row_width++;
  }
  dest->row_width = row_width;
  dest->pad_bytes = row_width - dest->data_width;
  dest->whole_image = ((void *(*)(j_common_ptr, long, ulong, ulong, ulong))cinfo->mem->request_virt_sarray)(
      (j_common_ptr)cinfo, JPOOL_IMAGE, row_width, cinfo->output_height, 1);
  dest->cur_output_row = 0;
  if (cinfo->progress != NULL) {
    ((cd_progress_ptr)cinfo->progress)->total_extra_passes++;
  }
  dest->buffer = ((uchar **(*)(j_common_ptr, long, ulong, ulong))cinfo->mem->alloc_sarray)((j_common_ptr)cinfo,
                                                                                         JPOOL_IMAGE, row_width, 1);
  dest->buffer_height = 1;
  return dest;
}
