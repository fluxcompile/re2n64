#ifndef BLOCK0_JPEG_GLUE_H
#define BLOCK0_JPEG_GLUE_H

typedef struct {
  const char *msg;
  int : 0;
} JPEG_MESSAGE;

typedef struct {
  void (*start_output)();
  void (*put_pixel_rows)();
  void (*finish_output)();
  void *output_file;
  uchar **buffer;
  ulong buffer_height;
  void *pDst;
  void *whole_image;
  ulong data_width;
  ulong row_width;
  ulong pad_bytes;
  ulong cur_output_row;
} OUT_DEST;

#endif
