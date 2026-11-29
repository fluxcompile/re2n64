#include "common/common.h"
#include "common/jpeglib.h"

/* jdatasrc.c: the IJG JPEG library's (release 5) data source manager */

#define INPUT_BUF_SIZE 0xA000

typedef struct {
  struct jpeg_source_mgr pub;
  void *infile;
  uchar *buffer;
  long start_of_file;
} my_source_mgr;

typedef my_source_mgr *my_src_ptr;

long fill_input_buffer(j_decompress_ptr cinfo);
long jpeg_resync_to_restart(j_decompress_ptr cinfo);

void init_source(j_decompress_ptr cinfo) {
  my_src_ptr src = (my_src_ptr)cinfo->src;

  src->start_of_file = 1;
}

long fill_input_buffer(j_decompress_ptr cinfo) {
  my_src_ptr src = (my_src_ptr)cinfo->src;
  long nbytes;

  nbytes = File_read(src->infile, src->buffer, 0, "");
  if (nbytes == 0) {
    if (src->start_of_file) {
      ERREXIT(cinfo, 0x24);
    }
    WARNMS(cinfo, 0x6a);
    src->buffer[0] = 0xff;
    src->buffer[1] = 0xd9;
    nbytes = 2;
  }
  src->pub.next_input_byte = src->buffer;
  src->pub.bytes_in_buffer = nbytes;
  src->start_of_file = 0;
  return 1;
}

void skip_input_data(j_decompress_ptr cinfo, long num_bytes) {
  my_src_ptr src = (my_src_ptr)cinfo->src;

  if (num_bytes > 0) {
    while (num_bytes > (long)src->pub.bytes_in_buffer) {
      num_bytes -= (long)src->pub.bytes_in_buffer;
      fill_input_buffer(cinfo);
    }
    src->pub.next_input_byte += num_bytes;
    src->pub.bytes_in_buffer -= num_bytes;
  }
}

void term_source(j_decompress_ptr cinfo) {
}

void jpeg_stdio_src(j_decompress_ptr cinfo, void *infile) {
  my_src_ptr src;

  if (cinfo->src == NULL) {
    cinfo->src = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_PERMANENT, sizeof(my_source_mgr));
    src = (my_src_ptr)cinfo->src;
    src->buffer = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_PERMANENT, INPUT_BUF_SIZE);
  }
  src = (my_src_ptr)cinfo->src;
  src->pub.init_source = init_source;
  src->pub.fill_input_buffer = fill_input_buffer;
  src->pub.skip_input_data = skip_input_data;
  src->pub.resync_to_restart = jpeg_resync_to_restart;
  src->pub.term_source = term_source;
  src->infile = infile;
  src->pub.bytes_in_buffer = 0;
  src->pub.next_input_byte = NULL;
}
