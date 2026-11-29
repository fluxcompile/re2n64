#ifndef BLOCK0_N64GFX_H
#define BLOCK0_N64GFX_H

#include <PR/mbi.h>

#define SCR_W 320
#define SCR_H 240

typedef struct {
  ulong tag;
  uchar r, g, b, a;
  short x;
  ushort y;
  ushort w;
  ushort h;
} N64_BOX;

typedef struct TEX_HDR {
  ulong Type;
  ulong W;
  ulong H;
  ulong Pw;
  ulong Ph;
  uchar *pImg;
  uchar *pClut;
} TEX_HDR;

Gfx *Gfx_fill_box(Gfx *gp, N64_BOX *p);
Gfx *Gfx_poly_ft4(Gfx *gp, GFX_FT4 *p, uchar Flg);
Gfx *Gfx_3d_start(Gfx *g);
uchar *Tex_load_buf(TEX_HDR *pD, TEX_HDR *pH, ushort Id, long a3);

#endif
