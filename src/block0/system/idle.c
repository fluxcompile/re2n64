#include "common/common.h"
#include "common/ultra.h"

extern ulong osMemSize;
extern uchar Cfb_area[];
void Heap_init(void);
void Dma_init(void);
void Sys_init(void);
void Idle_loop(void);
extern ulong Idle_thread_stack[];

long Pad_ring = 0;
ulong D_8010B6D4[3] = {0, 0, 0};
ulong pFrame_buf = 0;
ulong pFrame_buf2 = 0;
ulong pBg_buf0 = 0;
ulong pBg_buf1 = 0;
ulong Heap_top = 0;
ulong Heap_bottom = 0;
ulong pZbuf = 0;
ulong Cfb_draw = 0;
OSThread Idle_os_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
ulong D_8010B8B0[84] = {
  0x14104630, 0x14104630, 0x3C303230, 0x3C304130,
  0x3C304130, 0x1E100000, 0x00000000, 0x00003230,
  0x4B304630, 0x4B304630, 0x4B304630, 0x4B304630,
  0x4B304630, 0x4B304630, 0x4B304B30, 0x46303230,
  0x19103730, 0x19103730, 0x37302330, 0x37303730,
  0x37303730, 0x19100000, 0x00000000, 0x00002330,
  0x46304130, 0x46304130, 0x46304130, 0x46304130,
  0x46304130, 0x46304130, 0x46304630, 0x37302330,
  0x00200058, 0x00200058, 0x00580050, 0x00580058,
  0x00580058, 0x00200000, 0x00000000, 0x00000050,
  0x00600060, 0x00600060, 0x00600060, 0x00600060,
  0x00600060, 0x00600060, 0x00600060, 0x00580050,
  0x0A082D30, 0x0A082D30, 0x28301E28, 0x28302828,
  0x28282828, 0x0A080000, 0x00000000, 0x00001E28,
  0x28302D30, 0x28302D30, 0x28302D30, 0x28302D30,
  0x28302D30, 0x28302D30, 0x28302830, 0x2D301E28,
  0x1E1EDC48, 0x1E1EDC48, 0xBE487840, 0xBE48AA48,
  0xA03CAA48, 0x1E1E0000, 0x00000000, 0x00007840,
  0xC848D248, 0xC848D248, 0xC848D248, 0xC848D248,
  0xC848D248, 0xC848D248, 0xC848C848, 0xDC487840,
  0x08110C12, 0x0D0F0E13, 0x09140A15, 0x0B160000
};

void Idle_thread(void *Arg) {
  ulong Size;

  if (osMemSize > 0x400000) {
    Fb_width = 640;
    Fb_height = 480;
    pFrame_buf = 0x8076A000;
    pZbuf = 0x806D4000;
    pFrame_buf2 = 0x8063E000;
    Heap_top = 0x8063E000;
    Cfb_draw = (ulong)Cfb_area;
    if (Cfb_draw & 0x3f) {
      Cfb_draw = (Cfb_draw + 0x3f) & ~0x3f;
    }
    pBg_buf0 = Cfb_draw + 0x96000;
    pBg_buf1 = pBg_buf0 + 0x96000;
    Heap_bottom = pBg_buf1 + 0x96000;
  } else {
    Size = 0x25800;
    Fb_width = 320;
    Fb_height = 240;
    pFrame_buf = 0x803DA800;
    pZbuf = 0x803B5000;
    pFrame_buf2 = 0x8038F800;
    Heap_top = 0x8038F800;
    Cfb_draw = (ulong)Cfb_area;
    if (Cfb_draw & 0x3f) {
      Cfb_draw = (Cfb_draw + 0x3f) & ~0x3f;
    }
    pBg_buf1 = 0;
    pBg_buf0 = Cfb_draw + Size;
    Heap_bottom = pBg_buf0 + Size;
  }
  Heap_init();
  Dma_init();
  Sys_init();
  Idle_loop();
}

ulong Idle_take_arg(void) {
  ulong r;
  u64 z;

  z = 0;
  r = Idle_os_thread.context.a0;
  Idle_os_thread.context.a0 = z;
  return r;
}

void Idle_start(void) {
  osCreateThread(&Idle_os_thread, 7, Idle_thread, NULL, Idle_thread_stack + 128, 0);
  osStartThread(&Idle_os_thread);
}
