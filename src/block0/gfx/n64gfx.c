#include "common/common.h"
#define F3DEX_GBI_2
#include "block0/n64gfx.h"

Gfx *Gfx_sprite8(Gfx *gp, SPRT_8 *p);

Gfx *Gfx_sprite(Gfx *gp, SPRT *p, ushort a, ushort b);

typedef struct {
  long unk_0;
  long Stride;
  long unk_8[3];
  uchar *pBase;
  uchar *pBase2;
} IMG_BUF;

ulong Swap16(ulong x);

typedef struct {
  uchar r;
  uchar g;
  uchar b;
  uchar code;
  ushort x0;
  ushort y0;
  ushort x1;
  ushort y1;
} GFX_TILE;

extern float Screen_scale_x;

extern float Screen_scale_y;

void guMtxIdent(Mtx *m);

Gfx *Gfx_poly_ft4_rect();

typedef struct {
  uchar r;
  uchar g;
  uchar b;
  uchar code;
  short x;
  ushort y;
  uchar u;
  uchar v;
  ushort clut;
} GFX_GT4_VTX;

typedef struct {
  long Fmt;
  ulong W;
  ulong H;
  ulong Pw;
  ulong Ph;
  ulong Base;
  ulong Tlut;
} GFX_GT4_TEX;

typedef struct {
  GFX_GT4_VTX v[4];
  GFX_GT4_TEX *pTex;
} GFX_GT4;

extern double D_800B88B8;

#define CI4_OK(p, pT) ((pT->Type == 0 || (p->code & 0x10)) && !(p->code & 0x20))
#define GT4_SYNC()                                                                                                     \
  if (!Gfx_sync_flg) {                                                                                                 \
    gDPPipeSync(gp++);                                                                                                 \
    Gfx_sync_flg = 1;                                                                                                  \
  }

typedef struct {
  long Fmt;
  ulong W;
  long u8;
  long uC;
  long u10;
  uchar *pData;
  long Clut;
} SPR_TEX;

Gfx Rdp_init_2d_dl[13] = {
  gsDPPipeSync(),
  gsDPPipelineMode(G_PM_1PRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_NONE),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureFilter(G_TF_BILERP),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
  gsDPSetCombineKey(G_CK_NONE),
  gsDPSetAlphaCompare(G_AC_NONE),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
Gfx Rdp_init_3d_dl[13] = {
  gsDPPipeSync(),
  gsDPPipelineMode(G_PM_1PRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_NONE),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetTexturePersp(G_TP_PERSP),
  gsDPSetTextureFilter(G_TF_BILERP),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
  gsDPSetCombineKey(G_CK_NONE),
  gsDPSetAlphaCompare(G_AC_NONE),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
Gfx Rdp_fill_dl[12] = {
  gsDPPipeSync(),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_NONE),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetAlphaCompare(G_AC_THRESHOLD),
  gsDPSetBlendColor(0, 0, 0, 1),
  gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
  gsDPSetCycleType(G_CYC_FILL),
  gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
  gsSPEndDisplayList(),
  {{0, 0}},
};
ushort Gfx_sync_flg = 0;
ushort D_800EFD92 = 0x0000;
long Gfx_last_rgbc = -1;
long Gfx_last_fmt = -1;
long Gfx_last_tex = 0;
long Gfx_last_tlut = 0;
long Gfx_tex_on = 0;
Vtx Gfx_quad_vtx[4] = {
  {{{0, 0, 0}, 0, {0, 0}, {255, 255, 255, 255}}},
  {{{0, 0, 0}, 0, {0, 0}, {255, 255, 255, 255}}},
  {{{0, 0, 0}, 0, {0, 0}, {255, 255, 255, 255}}},
  {{{0, 0, 0}, 0, {0, 0}, {255, 255, 255, 255}}}
};
Gfx Gfx_empty_dl[1] = {gsSPEndDisplayList()};
Gfx Gfx_2d_init_dl[15] = {
  gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD |
                        G_SHADING_SMOOTH),
  gsSPSetGeometryMode(G_ZBUFFER),
  gsDPSetCycleType(G_CYC_1CYCLE),
  gsDPPipelineMode(G_PM_NPRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_RGBA16),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetDepthSource(G_ZS_PRIM),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureFilter(G_TF_BILERP),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetCombineKey(G_CK_NONE),
  gsDPSetAlphaCompare(G_AC_NONE),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
Gfx Gfx_2d_mode_dl[12] = {
  gsSPSetGeometryMode(G_ZBUFFER),
  gsDPSetCycleType(G_CYC_1CYCLE),
  gsDPPipelineMode(G_PM_NPRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_RGBA16),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetDepthSource(G_ZS_PRIM),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureFilter(G_TF_BILERP),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
Gfx Gfx_2d_init_pt_dl[15] = {
  gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD |
                        G_SHADING_SMOOTH),
  gsSPSetGeometryMode(G_ZBUFFER),
  gsDPSetCycleType(G_CYC_1CYCLE),
  gsDPPipelineMode(G_PM_NPRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_RGBA16),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetDepthSource(G_ZS_PRIM),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureFilter(G_TF_POINT),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetCombineKey(G_CK_NONE),
  gsDPSetAlphaCompare(G_AC_THRESHOLD),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
Gfx Gfx_2d_mode_pt_dl[12] = {
  gsSPSetGeometryMode(G_ZBUFFER),
  gsDPSetCycleType(G_CYC_1CYCLE),
  gsDPPipelineMode(G_PM_NPRIMITIVE),
  gsDPSetTextureLOD(G_TL_TILE),
  gsDPSetTextureLUT(G_TT_RGBA16),
  gsDPSetTextureDetail(G_TD_CLAMP),
  gsDPSetDepthSource(G_ZS_PRIM),
  gsDPSetTexturePersp(G_TP_NONE),
  gsDPSetTextureFilter(G_TF_POINT),
  gsDPSetTextureConvert(G_TC_FILT),
  gsDPSetColorDither(G_CD_DISABLE),
  gsSPEndDisplayList(),
};
short D_800EFFA0 = 1;
ushort D_800EFFA2 = 0x0000;
ulong D_800EFFA4[23] = {
  0x00000000, 0x00000000, 0xFFFFFC18, 0x00000000,
  0x00000000, 0x000003E8, 0x00000000, 0xFF9CFF9C,
  0x00000000, 0x1FEB03AF, 0xBBCAA6FF, 0xFF9C0064,
  0x00000000, 0x17D301DC, 0xA5ABF2FF, 0x00640064,
  0x00000000, 0x18DA0949, 0x87E8EAFF, 0x0064FF9C,
  0x00000000, 0x05E703AF, 0xBBCA5BFF
};
Mtx Gfx_2d_mtx BSS = {0};
uchar D_80139AE0[0x40] BSS = {0};

void Gfx_sprite_reset(void) {
  Gfx_last_rgbc = -1;
  Gfx_last_tlut = 0;
  Gfx_last_tex = 0;
  Gfx_tex_on = -1;
}

Gfx *Gfx_esp_list(Gfx *gp, GFX_FT4 *pStart, GFX_FT4 *pEnd) {
  GFX_FT4 *q;
  ulong Tex;
  GFX_FT4 *pTop;

  pTop = pStart;
  Gfx_last_rgbc = -1;
  Gfx_last_tlut = 0;
  Gfx_last_tex = 0;
  for (q = pStart; pStart != pEnd; q = ++pStart) {
    if (pStart->pTex == NULL || pStart->pad2 == 0 || pStart->code == 2) {
      continue;
    }
    Tex = (ulong)pStart->pTex->pImg + (pStart->u0 >> 1) + (pStart->pTex->W >> 1) * pStart->v0;
    for (; q != pEnd; q++) {
      if (q->pTex != NULL &&
          (ulong)q->pTex->pImg + (q->u0 >> 1) + (q->pTex->W >> 1) * q->v0 == Tex) {
        gp = Gfx_poly_ft4_rect(gp, q);
      }
    }
  }
  Gfx_last_rgbc = -1;
  Gfx_last_tlut = 0;
  Gfx_last_tex = 0;
  for (q = pStart = pTop; pStart != pEnd; q = ++pStart) {
    if (pStart->pTex == NULL || pStart->pad2 == 0) {
      continue;
    }
    Tex = (ulong)pStart->pTex->pImg + (pStart->u0 >> 1) + (pStart->pTex->W >> 1) * pStart->v0;
    for (; q != pEnd; q++) {
      if (q->pTex != NULL &&
          (ulong)q->pTex->pImg + (q->u0 >> 1) + (q->pTex->W >> 1) * q->v0 == Tex) {
        gp = Gfx_poly_ft4_rect(gp, q);
      }
    }
  }
  return gp;
}

Gfx *Gfx_sprite_list(Gfx *gp, SPRT *p, SPRT *end) {
  Gfx_last_rgbc = -1;
  Gfx_last_tlut = 0;
  Gfx_last_tex = 0;
  for (; p != end; p++) {
    gp = Gfx_sprite(gp, p, 0, 0);
  }
  return gp;
}

Gfx *Gfx_sprite8_list(Gfx *gp, SPRT_8 *p, SPRT_8 *end) {
  Gfx_last_rgbc = -1;
  Gfx_last_tex = 0;
  for (; p != end; p++) {
    gp = Gfx_sprite8(gp, p);
  }
  return gp;
}

Gfx *Gfx_sprite8(Gfx *gp, SPRT_8 *p) {
  SPRT s;

  s = *(SPRT *)p;
  s.h = 8;
  s.w = 8;
  return Gfx_sprite(gp, &s, 0, 0);
}

Gfx *Gfx_sprite(Gfx *gp, SPRT *p, ushort Dw, ushort Dh) {
  SPR_TEX *pT;
  ushort w;
  ushort h;
  ushort X1;
  ushort Xo;
  ushort y;
  ushort y0;
  ushort Tw;
  ushort Frac;
  ushort Sh;
  ushort Sv;
  uchar U;
  uchar v;
  float Fx;
  float Fy;
  ushort Lx;
  ushort Rx;
  ushort Ty;
  ushort By;
  ulong a;
  ulong k;
  ushort y1;

  y = 0;
  Gfx_sync_flg = 0;
  v = p->v0;
  w = Dw;
  if (w == 0) {
    w = p->w;
  }
  h = Dh;
  if (h == 0) {
    h = p->h;
  }
  if (w == 0 || h == 0) {
    return gp;
  }
  Xo = p->x0;
  y0 = p->y0;
  if (Dw) {
    Fx = (float)Dw / (float)(ushort)p->w;
  } else {
    Fx = 1.0f;
  }
  if (Dh) {
    Fy = (float)Dh / (float)(ushort)p->h;
  } else {
    Fy = 1.0f;
  }
  pT = p->pImg;
  if ((short)Xo < 0) {
    if (w <= -(short)Xo) {
      return gp;
    }
    w += Xo;
    U = p->u0 - Xo;
    Xo = 0;
  } else {
    U = p->u0;
  }
  if (pT->Fmt == 1) {
    Frac = U & 7;
    Tw = (Frac + w + 7) & 0xfff8;
    U &= 0xf8;
    if (Tw * h > 0x800) {
      Sh = 0x800 / Tw;
      Sv = (ulong)(Sh / Fy);
    } else {
      Sh = Sv = h;
    }
  } else if (pT->Fmt == 0 || (pT->Fmt & 0xff) == 0xff) {
    Frac = U & 0xf;
    Tw = (Frac + w + 0xf) & ~0xf;
    U &= 0xf0;
    if (Tw * h > 0x1000) {
      Sh = (0x1000 / Tw) & ~0xf;
      Sv = (ulong)(Sh / Fy);
    } else {
      Sh = Sv = h;
    }
  }
  X1 = Xo + p->w;
  if (Gfx_last_rgbc == -1 || Gfx_tex_on != 1) {
    if (Gfx_sync_flg == 0) {
      gDPPipeSync(gp++);
      Gfx_sync_flg = 1;
    }
    gSPDisplayList(gp++, Gfx_2d_init_dl);
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    Gfx_tex_on = 1;
  } else {
    if (Gfx_sync_flg == 0) {
      gDPPipeSync(gp++);
      Gfx_sync_flg = 1;
    }
    gSPDisplayList(gp++, Gfx_2d_mode_dl);
  }
  if (Gfx_last_rgbc != *(long *)p || Gfx_last_fmt != pT->Fmt) {
    switch (p->code) {
      case 3:
        gDPSetRenderMode(gp++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
        gDPSetPrimColor(gp++, 0, 0, p->r0 * 2 - 1, p->g0 * 2 - 1, p->b0 * 2 - 1, 0);
        gDPSetCombineMode(gp++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
        break;
      case 0:
        gDPSetRenderMode(gp++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, p->r0 * 2 - 1, p->g0 * 2 - 1, p->b0 * 2 - 1, 0);
        gDPSetCombineMode(gp++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
        break;
      case 1:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, 0x3e, 0x3e, 0x3e, 0x5c);
        gDPSetCombineLERP(gp++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                          PRIMITIVE, 0);
        break;
      case 2:
      default:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        a = p->r0 + (p->r0 >> 1);
        gDPSetPrimColor(gp++, 0, 0, 0xbc, 0xbc, 0xbc, a < 0xff ? (a & 0xff) : 0xff);
        gDPSetCombineLERP(gp++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        break;
    }
    Gfx_last_rgbc = *(long *)p;
    Gfx_last_fmt = pT->Fmt;
  }
  while (1) {
    if (!(y < h)) {
      break;
    }
    if ((long)(y + Sh) < (long)h) {
      y += Sh;
    } else {
      Sh = h - y;
      Sv = (ulong)(Sh / Fy);
      y += Sh;
    }
    y1 = y0 + Sv;
    if (pT->Fmt == 1) {
      k = (ulong)pT->pData + U + pT->W * v;
      if (Gfx_last_tex != (long)(k | (Tw << 16))) {
        gDPLoadTextureTile(gp++, k, G_IM_FMT_CI, G_IM_SIZ_8b, pT->W, 0, 0, 0, Tw - 1, Sh - 1, 0,
                           G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
      }
      if (Gfx_last_tlut != (long)(pT->Clut + p->clut)) {
        gDPLoadTLUT_pal256(gp++, pT->Clut + p->clut);
        Gfx_last_tlut = pT->Clut + p->clut;
      }
    } else if (pT->Fmt == 0) {
      k = (ulong)pT->pData + (U >> 1) + (pT->W >> 1) * v;
      if (Gfx_last_tex != (long)(k | (Tw << 16))) {
        gDPLoadTextureTile_4b(gp++, k, G_IM_FMT_CI, pT->W, 0, 0, 0, Tw - 1, Sh - 1, 15,
                              G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
      }
      if (Gfx_last_tlut != (long)(pT->Clut + p->clut)) {
        gDPLoadTLUT_pal16(gp++, 15, pT->Clut + p->clut);
        Gfx_last_tlut = pT->Clut + p->clut;
      }
    }
    Lx = (ulong)(Xo * Screen_scale_x);
    Rx = (ulong)(X1 * Screen_scale_x);
    Ty = (ulong)(y0 * Screen_scale_y);
    By = (ulong)(y1 * Screen_scale_y);
    if (*(ushort *)&p->w && *(ushort *)&p->h && Ty != By) {
      gSPTextureRectangle(gp++, Lx << 2, Ty << 2, Rx << 2, By << 2, 0, Frac << 5, 0,
                          (ulong)((double)Fx * 1024.0 / (double)Screen_scale_x),
                          (ulong)((double)((float)Sh / (float)(By - Ty)) * 1024.0));
    }
    v += Sh;
    y0 += Sv;
  }
  return gp;
}

Gfx *Gfx_poly_ft4_rect(Gfx *gp, GFX_FT4 *p) {
  TEX_HDR *pT;
  ushort L;
  ushort R;
  ushort T;
  ushort B;
  ushort W;
  ushort H;
  ushort Uw;
  ushort Vh;
  long Tw;
  ushort n;
  ulong Frac;
  long U;
  long Vz;
  ushort V;
  float Fl;
  float Fr;
  float Ft;
  float Fb;
  float Sc;
  long Wl;
  long Ul;
  long d;
  long d2;
  ulong c;
  ulong a;
  ulong c2;
  ulong a2;
  ulong k;
  ulong Tex;
  ulong t0;
  ulong t2;
  ulong t4;
  ulong Uh;
  ulong Ts;
  ulong Ts1;
  ulong Sync;
  ulong *pw;
  long Wz;
  long Hz;
  double One;
  ulong Lt;
  uchar *Lim;
  uchar *pPal;

  if ((uchar *)gp > (uchar *)&G.Ot1[6300]) {
    return gp;
  }
  pT = p->pTex;
  Gfx_sync_flg = 0;
  p->pad2 = 0;
  n = 1;
  if (p->x0 > p->x3) {
    R = p->x0;
    L = p->x3;
  } else {
    L = p->x0;
    R = p->x3;
  }
  if (p->y0 > p->y3) {
    B = p->y0;
    T = p->y3;
  } else {
    T = p->y0;
    B = p->y3;
  }
  if ((short)R < 0 || (short)B < 0 || (short)L >= SCR_W || (short)T >= SCR_H) {
    return gp;
  }
  U = p->u0;
  V = p->v0;
  Uw = p->u3 - U;
  Vh = p->v3 - V;
  Fl = (short)L * Screen_scale_x;
  Fr = (short)R * Screen_scale_x;
  Ft = (short)T * Screen_scale_y;
  Fb = (short)B * Screen_scale_y;
  L = (long)Fl;
  R = (long)Fr;
  T = (long)Ft;
  B = (long)Fb;
  W = R - L;
  H = B - T;
  Wl = W;
  Ul = Uw;
  Sc = (float)Ul / (float)Wl;
  if ((short)L < 0) {
    d = (long)((short)L * Sc);
    if (-(short)d >= Uw) {
      return gp;
    }
    U -= d;
    L = 0;
  }
  if ((short)T < 0) {
    d2 = -(long)((short)T * Sc);
    if ((short)d2 >= Vh) {
      return gp;
    }
    V += d2;
    T = 0;
  }
  Frac = U & 0xf;
  Tw = Uw;
  Tw = (Tw + Frac + 0xf) & 0xfff0;
  U &= 0xfff0;
  if ((long)(Tw * Vh) > 0x1000) {
    Vh >>= 1;
    H >>= 1;
    B = T + H;
    n = 2;
  }
  if (Gfx_last_rgbc == -1 || Gfx_tex_on != 1) {
    if (Gfx_sync_flg == 0) {
      gDPPipeSync(gp++);
      Gfx_sync_flg = 1;
    }
    gSPDisplayList(gp++, Gfx_2d_init_dl);
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    Gfx_tex_on = 1;
  } else {
    if (Gfx_sync_flg == 0) {
      gDPPipeSync(gp++);
      Gfx_sync_flg = 1;
    }
    gSPDisplayList(gp++, Gfx_2d_mode_dl);
  }
  if (Gfx_last_rgbc != *(long *)p || Gfx_last_fmt != pT->Type) {
    if (Gfx_sync_flg == 0) {
      gDPPipeSync(gp++);
      Gfx_sync_flg = 1;
    }
    switch (p->code & 0xf) {
      case 0:
        if (CI4_OK(p, pT)) {
          gDPSetRenderMode(gp++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
          gDPSetCombineMode(gp++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
          gDPSetRenderMode(gp++, Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_CLAMP | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
              G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
          pPal = pT->pClut + p->clut;
          c = *(ushort *)(pPal + ((uchar *)pT)[0] * 2);
          a = ((uchar *)pT)[1];
          p->r0 = (c & 0xf800) >> 8;
          p->g0 = (c & 0x7c0) >> 3;
          p->b0 = (c & 0x3e) << 2;
          gDPSetPrimColor(gp++, 0, 0, p->r0, p->g0, p->b0, a);
          gDPSetCombineMode(gp++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        }
        break;
      case 1:
        if (CI4_OK(p, pT)) {
          gDPSetRenderMode(gp++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
          gDPSetPrimColor(gp++, 0, 0, 0x3e, 0x3e, 0x3e, 0x5c);
          gDPSetCombineLERP(gp++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                            PRIMITIVE, 0);
        } else {
          gDPSetRenderMode(gp++, Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_CLAMP | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
              G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
          p->b0 = 0;
          p->g0 = 0;
          p->r0 = 0;
          gDPSetPrimColor(gp++, 0, 0, p->r0, p->g0, p->b0, 0x9e);
          gDPSetCombineMode(gp++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        }
        break;
      case 2:
      default:
        gDPSetRenderMode(gp++, Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_CLAMP | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
            G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
        if (CI4_OK(p, pT)) {
          gDPSetPrimColor(gp++, 0, 0, 0x80, 0x80, 0x80, 0x58);
          gDPSetCombineLERP(gp++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
          pPal = pT->pClut + p->clut;
          c2 = *(ushort *)(pPal + ((uchar *)pT)[0] * 2);
          a2 = ((uchar *)pT)[1];
          p->r0 = (c2 & 0xf800) >> 8;
          p->g0 = (c2 & 0x7c0) >> 3;
          p->b0 = (c2 & 0x3e) << 2;
          gDPSetPrimColor(gp++, 0, 0, p->r0, p->g0, p->b0, a2);
          gDPSetCombineMode(gp++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        }
        break;
    }
    Gfx_last_rgbc = *(long *)p;
    Gfx_last_fmt = pT->Type;
  }
  if (CI4_OK(p, pT)) {
    k = (ulong)(pT->pClut + p->clut);
    if (Gfx_last_tlut != k) {
      Gfx_last_tlut = k;
      gDPLoadTLUT_pal16(gp++, 0, k);
    }
  } else {
    Gfx_last_tlut = -1;
    gDPSetTextureLUT(gp++, G_TT_NONE);
  }
  Uh = (ushort)U >> 1;
  t0 = (((Tw >> 1) + 7) >> 3 & 0x1ff) << 9;
  Ts = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_CI, 21, 3) | _SHIFTL(G_IM_SIZ_8b, 19, 2) | t0;
  Ts1 = _SHIFTL(G_TX_LOADTILE, 24, 3) | _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);
  Sync = _SHIFTL(G_RDPLOADSYNC, 24, 8);
  Lt = _SHIFTL(G_LOADTILE, 24, 8);
  Lim = (uchar *)&G.Ot1[6300];
  t4 = (((Tw - 1) << 1) & 0xfff) << 12 | _SHIFTL(G_TX_LOADTILE, 24, 3) | ((((Vz = Vh) - 1) << 2) & 0xfff);
  t2 = (((Tw - 1) << 2) & 0xfff) << 12 | (((Vh - 1) << 2) & 0xfff);
  Hz = H;
  pw = (ulong *)gp - 1;
  Wz = W;
  One = 1024.0;
  for (;;) {
    if (n && (uchar *)gp <= Lim) {
      Tex = (ulong)pT->pImg + Uh + (pT->W >> 1) * V;
      if (pT->Type == 0 && !(p->code & 0x20)) {
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_CI, 21, 3) | _SHIFTL(G_IM_SIZ_8b, 19,
            2) | (((pT->W >> 1) - 1) & 0xfff);
        pw[0] = Tex;
        pw += 2;
        pw[-1] = Ts;
        pw[0] = Ts1;
        pw += 2;
        pw[-1] = Sync;
        pw[0] = 0;
        pw += 2;
        pw[-1] = Lt;
        pw[0] = t4;
        pw += 2;
        pw[-1] = _SHIFTL(G_RDPPIPESYNC, 24, 8);
        pw[0] = 0;
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_CI, 21, 3) | _SHIFTL(G_IM_SIZ_4b, 19, 2) | t0;
        pw[0] = _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTILESIZE, 24, 8);
        pw[0] = t2;
        gp += 7;
      } else {
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_I, 21, 3) | _SHIFTL(G_IM_SIZ_8b, 19,
            2) | (((pT->W >> 1) - 1) & 0xfff);
        pw[0] = Tex;
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_I, 21, 3) | _SHIFTL(G_IM_SIZ_8b, 19, 2) | t0;
        pw[0] = Ts1;
        pw += 2;
        pw[-1] = Sync;
        pw[0] = 0;
        pw += 2;
        pw[-1] = Lt;
        pw[0] = t4;
        pw += 2;
        pw[-1] = _SHIFTL(G_RDPPIPESYNC, 24, 8);
        pw[0] = 0;
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTILE, 24, 8) | _SHIFTL(G_IM_FMT_I, 21, 3) | _SHIFTL(G_IM_SIZ_4b, 19, 2) | t0;
        pw[0] = _SHIFTL(G_TX_CLAMP, 18, 2) | _SHIFTL(G_TX_CLAMP, 8, 2);
        pw += 2;
        pw[-1] = _SHIFTL(G_SETTILESIZE, 24, 8);
        pw[0] = t2;
        gp += 7;
      }
      Gfx_last_tex = Tex;
      if (Wz && Hz) {
        pw += 2;
        pw[-1] = _SHIFTL(G_SETPRIMDEPTH, 24, 8);
        pw[0] = p->z << 16 | 1;
        pw += 2;
        pw[-1] = _SHIFTL(G_TEXRECT, 24, 8) | ((R << 2) & 0xffc) << 12 | ((B << 2) & 0xffc);
        pw[0] = ((L << 2) & 0xffc) << 12 | ((T << 2) & 0xffc);
        gp += 4;
        pw += 2;
        pw[-1] = _SHIFTL(G_RDPHALF_1, 24, 8);
        pw[0] = Frac << 21;
        pw += 2;
        pw[-1] = _SHIFTL(G_RDPHALF_2, 24, 8);
        pw[0] = (long)(Uw * One / Wz) << 16 | ((long)(Vz * One / Hz) & 0xffff);
      }
      n--;
      T += H;
      B += H;
      V += Vh;
    } else {
      return gp;
    }
  }
}

Gfx *Gfx_poly_ft4(Gfx *gp, GFX_FT4 *p, uchar Flg) {
  TEX_HDR *pT;
  ushort x0, x1, x2, x3;
  ushort y0, y1, y2, y3;
  long u3;
  long v3;
  short d;
  short e;
  short U;
  short V;
  short Uw;
  short Vh;

  short Fr;
  ushort Tw;
  short Strip;
  float Sc;
  ushort Sx0, Sx1, Sx2, Sx3;
  ushort Sy0, Sy1, Sy2, Sy3;
  ushort Yd, Ya, Yb, Yc;
  short Row;
  ushort Acc;
  ushort Acc2;
  ulong k;
  ulong t;
  ulong s;
  ulong c;
  ulong a;
  long Fmt;

  if ((uchar *)gp > (uchar *)&G.Ot1[6300]) {
    return gp;
  }
  y0 = p->y0;
  x0 = p->x0;
  x1 = p->x1;
  x2 = p->x2;
  x3 = p->x3;
  y1 = p->y1;
  y2 = p->y2;
  y3 = p->y3;
  Gfx_sync_flg = 0;
  if (p->x0 >= SCR_W && (short)x1 >= SCR_W && (short)x2 >= SCR_W && (short)x3 >= SCR_W) {
    return gp;
  }
  if ((short)y0 >= SCR_H && (short)y1 >= SCR_H && (short)y2 >= SCR_H && (short)y3 >= SCR_H) {
    return gp;
  }
  if ((short)x0 < 0 && (short)x1 < 0 && (short)x2 < 0 && (short)x3 < 0) {
    return gp;
  }
  if ((short)y0 < 0 && (short)y1 < 0 && (short)y2 < 0 && (short)y3 < 0) {
    return gp;
  }
  U = p->u0;
  u3 = p->u3;
  V = p->v0;
  v3 = p->v3;
  pT = p->pTex;
  if (U < u3) {
    Uw = u3 - U;
  } else {
    Uw = U - u3;
  }
  if (!Uw) {
    return gp;
  }
  if (V < v3) {
    Vh = v3 - V;
  } else {
    Vh = V - v3;
  }
  if (!Vh) {
    return gp;
  }
  if ((short)x3 > (short)x0) {
    e = x3 - x0;
  } else {
    e = x0 - x3;
  }
  if (!e) {
    x0 = x3 + 1;
  }
  if (x0 >> 16) {
    return gp;
  }
  if ((short)y3 > (short)y0) {
    d = y3 - y0;
  } else {
    d = y0 - y3;
  }
  if (!d) {
    d = 1;
    y0 = y3 + 1;
  }
  Sc = Screen_scale_y * d / Vh;
  if (pT->Type == 1) {
    Fr = U & 7;
    U &= ~7;
    Tw = ((short)(Fr + 15) + Uw) & ~7;
    if ((ushort)Tw * Vh > 0x800) {
      Strip = 0x800 / (ushort)Tw;
    } else {
      Strip = Vh;
    }
  } else if (pT->Type == 0 || (pT->Type & 0xff) == 0xff) {
    Fr = U & 15;
    U &= ~15;
    Tw = ((short)(Fr + 15) + Uw) & ~15;
    if ((ushort)Tw * Vh > 0x1000) {
      Strip = 0x1000 / (ushort)Tw;
    } else {
      Strip = Vh;
    }
  }
  Sy0 = (short)y0 * Screen_scale_y;
  Sy1 = (short)y1 * Screen_scale_y;
  Sy2 = (short)y2 * Screen_scale_y;
  Sy3 = (short)y3 * Screen_scale_y;
  Sx0 = (short)x0 * Screen_scale_x;
  Sx1 = (short)x1 * Screen_scale_x;
  Sx2 = (short)x2 * Screen_scale_x;
  Sx3 = (short)x3 * Screen_scale_x;
  Row = 0;
  Acc = 0;
  Acc2 = Strip;
  if (Gfx_sync_flg == 0) {
    gDPPipeSync(gp++);
    Gfx_sync_flg = 1;
  }
  if (Gfx_last_rgbc == -1 || Gfx_tex_on != 1) {
    if (Flg) {
      gSPDisplayList(gp++, Gfx_2d_init_pt_dl);
    } else {
      gSPDisplayList(gp++, Gfx_2d_init_dl);
    }
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    Gfx_tex_on = 1;
  } else {
    if (Flg) {
      gSPDisplayList(gp++, Gfx_2d_mode_pt_dl);
    } else {
      gSPDisplayList(gp++, Gfx_2d_mode_dl);
    }
  }
  if (Gfx_last_rgbc != *(long *)p || Gfx_last_fmt != pT->Type) {
    gDPPipeSync(gp++);
    switch (p->code) {
      case 0:
        if (p->z) {
          if (Flg) {
            gDPSetRenderMode(gp++, Z_CMP | Z_UPD | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
                G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
          } else {
            gDPSetRenderMode(gp++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
          }
        } else {
          gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        }
        gDPSetPrimColor(gp++, 0, 0, p->r0 * 2 - 1, p->g0 * 2 - 1, p->b0 * 2 - 1, 0);
        gDPSetCombineMode(gp++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
        break;
      case 1:
        if (p->z) {
          gDPSetRenderMode(gp++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        } else {
          gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        }
        gDPSetPrimColor(gp++, 0, 0, 0xff, 0xff, 0xff, 0x5c);
        gDPSetCombineLERP(gp++, 1, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 1, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                          PRIMITIVE, 0);
        break;
      case 4:
        if (p->z) {
          gDPSetRenderMode(gp++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        } else {
          gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        }
        gDPSetPrimColor(gp++, 0, 0, 0, 0, 0, p->b0);
        gDPSetCombineLERP(gp++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        break;
      case 2:
      default:
        if (Flg) {
          gDPSetRenderMode(gp++, Z_CMP | Z_UPD | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
              G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
        } else {
          gDPSetRenderMode(gp++, Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_CLAMP | ZMODE_XLU | FORCE_BL | GBL_c1(G_BL_CLR_IN,
              G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA), GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
        }
        s = pT->Type;
        if ((uchar)s == 0xff) {
          t = (ulong)pT->pClut + p->clut;
          c = *(ushort *)(t + (s >> 24) * 2);
          a = (s >> 16) & 0xff;
          p->r0 = ((c & 0xf800) >> 8) + 1;
          p->g0 = ((c & 0x7c0) >> 3) + 1;
          p->b0 = ((c & 0x3e) << 2) + 1;
          gDPSetPrimColor(gp++, 0, 0, p->r0, p->g0, p->b0, a);
        } else {
          gDPSetPrimColor(gp++, 0, 0, p->r0 * 2 - 1, p->g0 * 2 - 1, p->b0 * 2 - 1, 0x8a);
        }
        gDPSetCombineMode(gp++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        break;
    }
    Gfx_last_rgbc = *(long *)p;
    Gfx_last_fmt = pT->Type;
  }
  for (;;) {
    {
      short r = Row;

      if (r >= Vh) {
        break;
      }
    }
    {
      ushort Lo;

      if ((uchar *)gp > (uchar *)&G.Ot1[6300]) {
        return gp;
      }
      if (Acc) {
        Ya = Yb = Sy0 + (ulong)(Acc * Sc);
      } else {
        Ya = Sy0;
        Yb = Sy1;
      }
      if (Row + Strip < Vh) {
        Row += Strip;
        Yc = Yd = Sy0 + (ulong)(Acc2 * Sc);
      } else {
        Strip = Vh - Row;
        Yc = Sy2;
        Yd = Sy3;
        Row += Strip;
      }
      Fmt = pT->Type;
      if (Fmt == 1) {
        k = (ulong)pT->pImg + U + pT->W * V;
        Lo = (Fr + k) & 7;
        k &= ~7;
        if (Gfx_last_tex != (k | Tw << 16)) {
          gDPSetTextureImage(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, pT->W, k);
          Gfx_last_tex = k | Tw << 16;
          gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, (Tw + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP,
                     0, 0);
          gDPLoadSync(gp++);
          gDPLoadTile(gp++, G_TX_LOADTILE, 0, 0, (Tw - 1) << 2, (Strip - 1) << 2);
          gDPPipeSync(gp++);
          gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, (Tw + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP,
                     0, 0);
          gDPSetTileSize(gp++, G_TX_RENDERTILE, 0, 0, (Tw - 1) << 2, (Strip - 1) << 2);
        }
        if (Gfx_last_tlut != (ulong)(pT->pClut + p->clut)) {
          gDPLoadTLUT_pal256(gp++, pT->pClut + p->clut);
          Gfx_last_tlut = (ulong)(pT->pClut + p->clut);
        }
      } else if (Fmt == 0) {
        k = (ulong)pT->pImg + (U >> 1) + (pT->W >> 1) * V;
        Lo = Fr + (k & 7) * 2;
        k &= ~7;
        if (Gfx_last_tex != (k | Tw << 16)) {
          gDPSetTextureImage(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, pT->W >> 1, k);
          Gfx_last_tex = k | Tw << 16;
          gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, ((Tw >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0,
                     G_TX_CLAMP, 0, 0);
          gDPLoadSync(gp++);
          gDPLoadTile(gp++, G_TX_LOADTILE, 0, 0, (Tw - 1) << 1, (Strip - 1) << 2);
          gDPPipeSync(gp++);
          gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_4b, ((Tw >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 15, G_TX_CLAMP, 0, 0,
                     G_TX_CLAMP, 0, 0);
          gDPSetTileSize(gp++, G_TX_RENDERTILE, 0, 0, (Tw - 1) << 2, (Strip - 1) << 2);
        }
        if (Gfx_last_tlut != (ulong)(pT->pClut + p->clut)) {
          gDPLoadTLUT_pal16(gp++, 15, pT->pClut + p->clut);
          Gfx_last_tlut = (ulong)(pT->pClut + p->clut);
        }
      } else if ((uchar)Fmt == 0xff) {
        k = (ulong)pT->pImg + (U >> 1) + (pT->W >> 1) * V;
        gDPSetTextureLUT(gp++, G_TT_NONE);
        Gfx_last_tlut = -1;
        Lo = Fr + (k & 7) * 2;
        k &= ~7;
        if (Gfx_last_tex != (k | Tw << 16)) {
          gDPSetTextureImage(gp++, G_IM_FMT_I, G_IM_SIZ_8b, pT->W >> 1, k);
          Gfx_last_tex = k | Tw << 16;
          gDPSetTile(gp++, G_IM_FMT_I, G_IM_SIZ_8b, ((Tw >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0,
                     G_TX_CLAMP, 0, 0);
          gDPLoadSync(gp++);
          gDPLoadTile(gp++, G_TX_LOADTILE, 0, 0, (Tw - 1) << 1, (Strip - 1) << 2);
          gDPPipeSync(gp++);
          gDPSetTile(gp++, G_IM_FMT_I, G_IM_SIZ_4b, ((Tw >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 15, G_TX_CLAMP, 0, 0,
                     G_TX_CLAMP, 0, 0);
          gDPSetTileSize(gp++, G_TX_RENDERTILE, 0, 0, (Tw - 1) << 2, (Strip - 1) << 2);
        }
      }
      gSPVertex(gp++, Gfx_quad_vtx, 4, 0);
      Ya <<= 2;
      Yb <<= 2;
      Yc <<= 2;
      Yd <<= 2;
      gSPModifyVertex(gp++, 0, G_MWO_POINT_XYSCREEN, Sx0 << 18 | Ya);
      gSPModifyVertex(gp++, 1, G_MWO_POINT_XYSCREEN, Sx1 << 18 | Yb);
      gSPModifyVertex(gp++, 2, G_MWO_POINT_XYSCREEN, Sx2 << 18 | Yc);
      gSPModifyVertex(gp++, 3, G_MWO_POINT_XYSCREEN, Sx3 << 18 | Yd);
      gDPSetPrimDepth(gp++, p->z, 1);
      gSPModifyVertex(gp++, 0, G_MWO_POINT_ST, Lo << 22);
      gSPModifyVertex(gp++, 1, G_MWO_POINT_ST, (Lo + Uw) << 22);
      gSPModifyVertex(gp++, 2, G_MWO_POINT_ST, Lo << 22 | Strip << 6);
      gSPModifyVertex(gp++, 3, G_MWO_POINT_ST, (Lo + Uw) << 22 | Strip << 6);
      gSP1Quadrangle(gp++, 0, 2, 3, 1, 0);
      V += Strip;
      Acc += Strip;
      Acc2 += Strip;
    }
  }
  gDPPipeSync(gp++);
  if (Flg) {
    gDPSetTextureFilter(gp++, G_TF_BILERP);
    gDPSetColorDither(gp++, G_CD_DISABLE);
  }
  return gp;
}

Gfx *Gfx_poly_gt4(Gfx *gp, GFX_GT4 *p) {
  GFX_GT4_TEX *pTex;
  ushort W;
  ushort H;
  ushort Tw;
  ushort U0;
  ushort Tw3;
  ushort X0;
  ushort X1;
  ushort X2;
  ushort X3;
  ushort Y0;
  ushort Y1;
  ushort Y2;
  ushort Y3;
  ushort Rw;
  ushort Hh;
  long Sz;
  ulong Base;
  long a;
  long b;
  ushort Z;

  Gfx_sync_flg = 0;
  Z = 0;
  W = p->v[3].u - p->v[0].u;
  if (p->v[3].v > p->v[0].v) {
    H = p->v[3].v - p->v[0].v;
  } else {
    H = p->v[0].v - p->v[3].v;
  }
  pTex = p->pTex;
  if (p->v[0].x < 0) {
    if (W <= -p->v[0].x) {
      return gp;
    }
    W += p->v[0].x;
    U0 = p->v[0].u - p->v[0].x;
  } else {
    U0 = p->v[0].u;
  }
  Sz = ((W + 7) & 0xfff8) * H;
  if (Sz > 0x800) {
    Tw = (0x800 / H) & 0xff8;
  } else {
    Tw = (W + 7) & 0xfff8;
  }
  Hh = H;
  X0 = 0;
  if (p->v[0].x > 0) {
    X0 = p->v[0].x;
  }
  X0 = X0 * Screen_scale_x;
  X1 = 0;
  if (p->v[1].x > 0) {
    X1 = p->v[1].x;
  }
  X1 = X1 * Screen_scale_x;
  X2 = 0;
  if (p->v[2].x > 0) {
    X2 = p->v[2].x;
  }
  X2 = X2 * Screen_scale_x;
  X3 = 0;
  if (p->v[3].x > 0) {
    X3 = p->v[3].x;
  }
  X3 = X3 * Screen_scale_x;
  Y0 = p->v[0].y * Screen_scale_y;
  Y1 = p->v[1].y * Screen_scale_y;
  Y2 = p->v[2].y * Screen_scale_y;
  Y3 = p->v[3].y * Screen_scale_y;
  if (X0 == X1 || X0 == X3 || X2 == X1 || X2 == X3) {
    return gp;
  }
  a = Tw;
  b = W;
  if (a >= b) {
    do {
      if (Z >> 16) {
        return gp;
      }
    } while (0);
    Tw = W;
  }
  Tw3 = (Tw + 3) & 0xfffc;
  if (Gfx_last_rgbc == -1 || Gfx_tex_on != 1) {
    GT4_SYNC();
    gSPDisplayList(gp++, Gfx_2d_init_dl);
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    Gfx_tex_on = 1;
    gSPClearGeometryMode(gp++, G_ZBUFFER);
  }
  if (*(long *)p != Gfx_last_rgbc) {
    GT4_SYNC();
    switch (p->v[0].code) {
      case 0:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, p->v[0].r * 2 - 1, p->v[0].g * 2 - 1, p->v[0].b * 2 - 1, 0);
        gDPSetCombineMode(gp++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        break;
      case 1:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, 0x3e, 0x3e, 0x3e, 0x5c);
        gDPSetCombineLERP(gp++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                          PRIMITIVE, 0);
        break;
      case 2:
      default:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, 0xbc, 0xbc, 0xbc, p->v[0].r);
        gDPSetCombineLERP(gp++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        break;
    }
    Gfx_last_rgbc = *(long *)p;
  }
  if (pTex->Fmt == 1) {
    Base = pTex->Base + (U0 & 0xf8) + pTex->W * p->v[0].v;
    Rw = (Tw3 + (U0 & 7) + 3) & 0xfffc;
    if (Gfx_last_tex != (Base | Rw << 16)) {
      GT4_SYNC();
      Gfx_last_tex = Base | Rw << 16;
      gDPSetTextureImage(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, pTex->W, Base);
      gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, (Rw + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0,
                 0);
      gDPLoadSync(gp++);
      gDPLoadTile(gp++, G_TX_LOADTILE, 0, 0, (Rw - 1) << 2, (Hh - 1) << 2);
      gDPPipeSync(gp++);
      gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, (Rw + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0,
                 0);
      gDPSetTileSize(gp++, G_TX_RENDERTILE, 0, 0, (Rw - 1) << 2, (Hh - 1) << 2);
    }
    if (Gfx_last_tlut != pTex->Tlut + p->v[0].clut) {
      GT4_SYNC();
      gDPSetTextureImage(gp++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, pTex->Tlut + p->v[0].clut);
      gDPTileSync(gp++);
      gDPSetTile(gp++, 0, 0, 0, 0x100, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
      gDPLoadSync(gp++);
      gDPLoadTLUTCmd(gp++, G_TX_LOADTILE, 255);
      gDPPipeSync(gp++);
      Gfx_last_tlut = pTex->Tlut + p->v[0].clut;
    }
  } else if (pTex->Fmt == 0) {
    Base = pTex->Base + ((U0 & 0xf0) >> 1) + (pTex->W >> 1) * p->v[0].v;
    Rw = (Tw3 + (U0 & 0xf) + 3) & 0xfffc;
    if (Gfx_last_tex != (Base | Rw << 16)) {
      GT4_SYNC();
      Gfx_last_tex = Base | Rw << 16;
      gDPSetTextureImage(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, pTex->W >> 1, Base);
      gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_8b, ((Rw >> 1) + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0,
                 G_TX_CLAMP, 0, 0);
      gDPLoadSync(gp++);
      gDPLoadTile(gp++, G_TX_LOADTILE, 0, 0, (Rw - 1) << 1, (Hh - 1) << 2);
      gDPPipeSync(gp++);
      gDPSetTile(gp++, G_IM_FMT_CI, G_IM_SIZ_4b, ((Rw >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 15, G_TX_CLAMP, 0, 0,
                 G_TX_CLAMP, 0, 0);
      gDPSetTileSize(gp++, G_TX_RENDERTILE, 0, 0, (Rw - 1) << 2, (Hh - 1) << 2);
    }
    if (Gfx_last_tlut != pTex->Tlut + p->v[0].clut) {
      GT4_SYNC();
      gDPSetTextureImage(gp++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, pTex->Tlut + p->v[0].clut);
      gDPTileSync(gp++);
      gDPSetTile(gp++, 0, 0, 0, 0x1f0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
      gDPLoadSync(gp++);
      gDPLoadTLUTCmd(gp++, G_TX_LOADTILE, 15);
      gDPPipeSync(gp++);
      Gfx_last_tlut = pTex->Tlut + p->v[0].clut;
    }
  }
  gSPVertex(gp++, Gfx_quad_vtx, 4, 0);
  gSPModifyVertex(gp++, 0, G_MWO_POINT_XYSCREEN, X0 << 18 | Y0 << 2);
  gSPModifyVertex(gp++, 1, G_MWO_POINT_XYSCREEN, X1 << 18 | Y1 << 2);
  gSPModifyVertex(gp++, 2, G_MWO_POINT_XYSCREEN, X2 << 18 | Y2 << 2);
  gSPModifyVertex(gp++, 3, G_MWO_POINT_XYSCREEN, X3 << 18 | Y3 << 2);
  gSPModifyVertex(gp++, 0, G_MWO_POINT_ST, 0);
  gSPModifyVertex(gp++, 1, G_MWO_POINT_ST, (p->v[3].u - p->v[0].u) << 22);
  gSPModifyVertex(gp++, 2, G_MWO_POINT_ST, (p->v[3].v - p->v[0].v) << 6);
  gSPModifyVertex(gp++, 3, G_MWO_POINT_ST, (p->v[3].u - p->v[0].u) << 22 | (p->v[3].v - p->v[0].v) << 6);
  gSP1Quadrangle(gp++, 0, 2, 3, 1, 0);
  gDPPipeSync(gp++);
  return gp;
}

Gfx *Gfx_2d_start(Gfx *gp) {
  guMtxIdent(&Gfx_2d_mtx);
  gSPDisplayList(gp++, Gfx_2d_init_dl);
  gDPSetRenderMode(gp++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
  gDPSetPrimColor(gp++, 0, 0, 0xff, 0xff, 0xff, 0x00);
  gDPSetCombineMode(gp++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
  gSPDisplayList(gp++, Gfx_2d_mode_dl);
  gSPGeometryMode(gp++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR |
                  G_LOD | G_SHADING_SMOOTH, 0);
  D_800EFFA0 = 100;
  return gp;
}

Gfx *Gfx_fill_box(Gfx *gp, N64_BOX *p) {
  ushort x0, y0, x1, y1;
  ushort w;

  x0 = p->x;
  y0 = p->y;
  w = p->w;
  if (p->x < 0) {
    if (-p->x >= w) {
      return gp;
    }
    x0 = 0;
  }

  x1 = p->x + p->w;
  y1 = p->y + p->h;
  gDPPipeSync(gp++);
  if (Gfx_last_rgbc == -1 || Gfx_tex_on) {
    gSPDisplayList(gp++, Gfx_2d_init_dl);
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
    Gfx_tex_on = 0;
  } else {
    gSPDisplayList(gp++, Gfx_2d_mode_dl);
  }
  gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
  gDPSetPrimColor(gp++, 0, 0, p->r, p->g, p->b, p->a);
  gDPSetCombineMode(gp++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);

  x0 = x0 * Screen_scale_x;
  x1 = x1 * Screen_scale_x;
  y0 = y0 * Screen_scale_y;
  y1 = y1 * Screen_scale_y;
  if (p->w && p->h) {
    gDPFillRectangle(gp++, x0, y0, x1, y1);
  }
  return gp;
}

Gfx *Gfx_tile(Gfx *gp, GFX_TILE *p) {
  ulong x0;
  ulong y0;
  ulong x1;
  ulong y1;
  ulong x2;
  ulong y2;
  ulong x3;
  ulong y3;
  ulong a;
  ulong t;
  short c;
  ulong v;
  ulong w;
  Gfx *_g;

  t = (ulong)(p->x0 * Screen_scale_x);
  x0 = t + 1;
  t = (ulong)(p->y0 * Screen_scale_y);
  y0 = t;
  t = (ulong)(p->x1 * Screen_scale_x);
  x1 = t + 1;
  t = (ulong)(p->y1 * Screen_scale_y);
  y1 = t + 1;
  t = (ulong)(p->x0 * Screen_scale_x);
  x2 = t;
  t = (ulong)(p->y0 * Screen_scale_y);
  y2 = t + 1;
  t = (ulong)(p->x1 * Screen_scale_x);
  x3 = t;
  t = (ulong)(p->y1 * Screen_scale_y);
  y3 = t;
  gDPPipeSync(gp++);
  if (Gfx_tex_on) {
    gSPClearGeometryMode(gp++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR |
                         G_LOD | G_SHADING_SMOOTH);
    gSPTexture(gp++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
    Gfx_tex_on = 0;
  }
  gSPDisplayList(gp++, Gfx_2d_mode_dl);
  if (*(long *)p != Gfx_last_rgbc) {
    switch (p->code) {
      case 0:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetPrimColor(gp++, 0, 0, p->r, p->g, p->b, 0xff);
        gDPSetCombineMode(gp++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        break;
      case 4:
        gDPSetRenderMode(gp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        a = p->b + (p->r + p->g);
        if (a <= 0x1fe) {
          c = a >> 1;
        } else {
          c = 0x1ff;
        }
        _g = (Gfx *)(gp++);

        _g->words.w0 = 0xfa000000;
        w = (p->r << 24) | (p->g << 16) | (p->b << 8);
        v = c;
        if (v < 0x30) {
        } else {
          w |= v & 0xff;
        }
        _g->words.w1 = w;
        gDPSetCombineMode(gp++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        break;
    }
    Gfx_last_rgbc = *(long *)p;
  }
  gSPVertex(gp++, Gfx_quad_vtx, 4, 0);
  gSPModifyVertex(gp++, 0, G_MWO_POINT_XYSCREEN, (x0 << 18) | ((y0 & 0xffff) << 2));
  gSPModifyVertex(gp++, 1, G_MWO_POINT_XYSCREEN, (x1 << 18) | ((y1 & 0xffff) << 2));
  gSPModifyVertex(gp++, 2, G_MWO_POINT_XYSCREEN, (x2 << 18) | ((y2 & 0xffff) << 2));
  gSPModifyVertex(gp++, 3, G_MWO_POINT_XYSCREEN, (x3 << 18) | ((y3 & 0xffff) << 2));
  gSP2Triangles(gp++, 0, 1, 2, 0, 2, 3, 0, 0);
  return gp;
}

void setUVWH(uchar *p, long u, long v, long w, long h) {
  ulong hh = (ushort)h;

  p[0x10] = u;
  p[0x8] = u;
  u += w;
  p[0x20] = u;
  p[0x18] = u;
  p[0x19] = v;
  p[0x9] = v;
  v += hh;
  p[0x21] = v;
  p[0x11] = v;
}

void setUVWH_sprt(SPRT *p, long u, long v, long w, long h) {
  p->u0 = u;
  p->v0 = v;
  p->w = w;
  p->h = h;
}

void setRGB0(uchar *p, long r, long g, long b) {
  p[0] = r;
  p[1] = g;
  p[2] = b;
}

void setRGB0_ft4(uchar *p, long r, long g, long b) {
  p[0] = r;
  p[1] = g;
  p[2] = b;
}

void setRGB0_line(uchar *p, long r, long g, long b) {
  p[0] = r;
  p[1] = g;
  p[2] = b;
}

void setRGB1(uchar *p, long r, long g, long b) {
  p[4] = r;
  p[5] = g;
  p[6] = b;
}

void setUV0(SPRT *p, ushort u, ushort v) {
  p->u0 = u;
  p->v0 = v;
}

void setXY0(SPRT *p, ushort x, ushort y) {
  p->x0 = x;
  p->y0 = y;
}

void setXYWH(short *p, long x, long y, long w, long h) {
  p[2] = x;
  p[3] = y;
  p[4] = w;
  p[5] = h;
}

void setXY4(short *p, long x0, long y0, long x1, long y1, long x2, long y2, long x3, long y3) {
  p[2] = x0;
  p[3] = y0;
  p[6] = x1;
  p[7] = y1;
  p[10] = x2;
  p[11] = y2;
  p[14] = x3;
  p[15] = y3;
}

void setUV4(uchar *p, long u0, long v0, long u1, ushort v1, ushort u2, ushort v2, ushort u3,
                   ushort v3) {
  p[0x8] = u0;
  p[0x9] = v0;
  p[0x14] = u1;
  p[0x15] = v1;
  p[0x20] = u2;
  p[0x21] = v2;
  p[0x2c] = u3;
  p[0x2d] = v3;
}

void setUV4_8(uchar *p, long u0, long v0, long u1, ushort v1, ushort u2, ushort v2, ushort u3,
                   ushort v3) {
  p[0x8] = u0;
  p[0x9] = v0;
  p[0x10] = u1;
  p[0x11] = v1;
  p[0x18] = u2;
  p[0x19] = v2;
  p[0x20] = u3;
  p[0x21] = v3;
}

void setUV4_packed(uchar *p, long a, long b, long c, ushort d, ushort e, ushort f, ushort g, ushort h) {
  p[0x48] = a;
  p[0x49] = b;
  p[0x4a] = c;
  p[0x4b] = d;
  p[0x4c] = e;
  p[0x4d] = f;
  p[0x4e] = g;
  p[0x4f] = h;
}

void setWH(SPRT *p, ushort w, ushort h) {
  p->w = w;
  p->h = h;
}

uchar *Tex_load_buf(TEX_HDR *pD, TEX_HDR *pH, ushort Id, long a3) {
  ulong a, b, c, d, n, m, t;

  File_read(Id, pD, 0, "TIM");
  do { a = (ulong)pD + 0x14; } while (0);
  *pH = *pD;
  n = pH->W * pH->H;
  t = pH->Type;
  do {
    if (t == 0) {
      do { n >>= 1; } while (0);
    } else if ((t & 0xff) == 0xff) {
      do { n >>= 1; } while (0);
    }
  } while (0);
  m = pH->Pw * pH->Ph * 2;
  b = (a + 7) & ~7;
  pH->pImg = (uchar *)b;
  if (a != b) {
    c = n + m;
    if (c) {
    L1:
      c--;
      ((uchar *)b)[c] = ((uchar *)a)[c];
      if (c) goto L1;
    }
  }
  do {
    d = (ulong)pH->pImg + n;
    b = (d + 7) & ~7;
    pH->pClut = (uchar *)b;
    if (d != b) {
      a = m;
      while (a) {
        a--;
        ((uchar *)b)[a] = ((uchar *)d)[a];
      }
    }
  } while (0);
  return pH->pClut + m;
}

void setSemiTrans(void *p, ushort On) {
  if (On) {
    ((uchar *)p)[3] = 2;
  } else {
    ((uchar *)p)[3] = 0;
  }
}

void SetSemiTrans(void *p, ushort On) {
  if (On) {
    ((uchar *)p)[7] = 2;
  } else {
    ((uchar *)p)[7] = 0;
  }
}

void setSemiTrans_ft4(void *p, ushort On) {
  if (On) {
    ((uchar *)p)[3] = 2;
  } else {
    ((uchar *)p)[3] = 0;
  }
}

void setSemiTrans_line(uchar *p, ushort On) {
  if (On) {
    p[3] = 2;
  } else {
    p[3] = 0;
  }
}

void LoadImage(IMG_BUF *p, RECT *r, ushort *pS) {
  ushort *pD;
  long i;
  long j;

  pD = (ushort *)(p->pBase + p->Stride * r->y + r->x);
  for (i = 0; i < r->h; i++) {
    for (j = 0; j < r->w; j += 2) {
      *pD++ = *pS++;
    }
    pD = (ushort *)((uchar *)pD + (p->Stride - r->w));
  }
}

void LoadImage_swap(IMG_BUF *p, RECT *r, short *pS) {
  ushort *pD;
  long i;
  long j;

  pD = (ushort *)(p->pBase2 + p->Stride * r->y * 2 + r->x);
  for (i = 0; i < r->h; i++) {
    for (j = 0; j < r->w; j += 2) {
      *pD++ = Swap16(*pS++);
    }
    pD = (ushort *)((uchar *)pD + (p->Stride - r->w));
  }
}

void MoveImage(IMG_BUF *p, RECT *r, ushort x, ushort y) {
  ushort *pD;
  ushort *pS;
  long i;
  long j;

  pD = (ushort *)(p->pBase + p->Stride * y + x);
  pS = (ushort *)(p->pBase + p->Stride * r->y + r->x);
  for (i = 0; i < r->h; i++) {
    for (j = 0; j < r->w; j += 2) {
      *pD++ = *pS++;
    }
    pD = (ushort *)((uchar *)pD + (p->Stride - r->w));
    pS = (ushort *)((uchar *)pS + (p->Stride - r->w));
  }
}
