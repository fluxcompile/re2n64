#include "common/common.h"
#include "common/jpeglib.h"

/* jmemnobs.c: the IJG JPEG library's (release 5) system-dependent memory routines */

extern uchar Fb_cur;
extern ulong pZbuf;
extern ulong pFrame_buf2;

ulong Jmem_used = 0;
ulong D_800EA274[3] = {
  0x00000000, 0x00000000, 0x00000000
};

void jmem_fill(uchar *p, long v, long n) {
  while (n--) {
    p[n] = v;
  }
}

void *jmem_alloc_work(ulong sizeofobject) {
  uchar *p;

  if (Fb_cur) {
    p = (uchar *)(Jmem_used + pZbuf);
  } else {
    p = (uchar *)(Jmem_used + pFrame_buf2);
  }
  Jmem_used += sizeofobject;
  return p;
}

void *jpeg_get_small(j_common_ptr cinfo, ulong sizeofobject) {
  return jmem_alloc_work(sizeofobject);
}

void jpeg_free_small(j_common_ptr cinfo, void *object, ulong sizeofobject) {
}

void *jpeg_get_large(j_common_ptr cinfo, ulong sizeofobject) {
  return jmem_alloc_work(sizeofobject);
}

void jpeg_free_large(j_common_ptr cinfo, void *object, ulong sizeofobject) {
}

long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated) {
  return cinfo->mem->max_memory_to_use - already_allocated;
}

void jpeg_open_backing_store(j_common_ptr cinfo, void *info, long total_bytes_needed) {
}

long jpeg_mem_init(j_common_ptr cinfo) {
  Jmem_used = 0;
  return 1000000;
}

void jpeg_mem_term(j_common_ptr cinfo) {
}
