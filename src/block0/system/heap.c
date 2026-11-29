#include "common/common.h"

extern ulong Heap_top;

extern ulong Heap_bottom;

void Heap_release(void *p);

long Heap_align = 1;
ulong Heap_ptr = 0;
ulong D_8012BD88[2] = {
  0x00000000, 0x00000000
};

void Heap_set_align(long Mode) {
  Heap_align = Mode;
}

long Heap_get_align(void) {
  return Heap_align;
}

void Heap_init(void) {
  Heap_ptr = Heap_top;
}

void *Heap_alloc(ulong Size) {
  long Mask;
  void *p;

  Mask = __osDisableInt();
  Heap_ptr -= Size;
  switch ((ulong)Heap_align) {
    case 1:
      Heap_ptr &= ~3;
      break;
    case 2:
      Heap_ptr &= ~7;
      break;
    case 3:
      Heap_ptr &= ~0xe;
      break;
  }
  p = (void *)Heap_ptr;
  __osRestoreInt(Mask);
  return p;
}

ulong Heap_remain(void) {
  return Heap_ptr - Heap_bottom;
}

void Heap_release(void *p) {
}

void *Heap_alloc_lock(ulong Size) {
  ulong Mask;
  void *p;

  Mask = osSetIntMask(1);
  if (!Size) {
    Size = 1;
  }
  p = Heap_alloc(Size);
  osSetIntMask(Mask);
  return p;
}

void *func_8008B09C(void *a, void *b) {
  return b;
}

void Heap_free_lock(void *p) {
  ulong Mask;

  Mask = osSetIntMask(1);
  if (p) {
    Heap_release(p);
  }
  osSetIntMask(Mask);
}

void *malloc(ulong Size) {
  return Heap_alloc_lock(Size);
}

void free(void *p) {
  Heap_free_lock(p);
}

void func_8008B124(void) {
}
