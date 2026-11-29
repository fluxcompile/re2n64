#include "common/common.h"

ulong Movie_mem_page[1] = {0};
ulong Movie_mem_ofs = 0;
ulong Movie_mem_page_no = 0;

void *Movie_alloc(ulong Size) {
  ulong p;

  if (Size & 0x3f) {
    Size = (Size + 0x40) & -0xc0;
  }
  if (0x25800 < Size + Movie_mem_ofs) {
    Movie_mem_ofs = 0;
    Movie_mem_page_no++;
  }
  p = Movie_mem_page[Movie_mem_page_no] + Movie_mem_ofs;
  Movie_mem_ofs += Size;
  return (void *)p;
}

void func_801800E8(void) {
}

void Movie_alloc_init(void) {
  ulong i;
  ulong x;
  ulong y;

  Movie_mem_ofs = 0;
  Movie_mem_page_no = 0;
  Movie_mem_page[0] = Cfb_draw;
  for (i = 0; i < 1; i++) {
    x = Movie_mem_page[i];
    if ((y = x & 0x3f)) {
      x += 0x40 - y;
    }
    Movie_mem_page[i] = x;
  }
}
