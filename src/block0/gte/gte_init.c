#include "common/common.h"
#define F3DEX_GBI_2
#include <PR/mbi.h>

extern long Screen_w;

void Model_draw_flush(void);

void guMtxIdent(void *pM);

void Viewport_init(void);

void Model_draw_clear(void);

extern short Proj_h_x;

extern short Proj_h_y;

extern float Persp_z_scale;

extern float Persp_z_ofs;

void guPerspective(void *m, ushort *perspNorm, float fovy, float aspect, float near, float far, float scale);

static const char Str_TM_RT_800B8830[] = "TM_RT: Warning: %x vs %x\n";

ulong Mtx_scale_shift = 0x00000002;
float Persp_scale = 1.0f;
float Persp_aspect_w = 545.0f;
float Persp_half_h = 113.0f;

void SetGeomScreen(long h) {
  GEOM *p = &Geom;
  float a;

  p->Z = h << 7;
  Persp_z_scale = (p->Z + 512.0) / (512.0 - p->Z);
  Proj_h_x = h;
  Proj_h_y = h * 240 / 224;
  Persp_z_ofs = p->Z * 1024.0 / (512.0 - p->Z);
  a = Fm_atan2_tab(Persp_half_h / h, 1.0f);
  p->Far = p->Z * 0.25f;
  p->Aspect = Persp_aspect_w / 384.0f;
  p->Near = 128.0f;
  p->Fovy = a * 114.59155f;
  guPerspective(p->Persp, &p->Norm, p->Fovy, p->Aspect, p->Near, p->Far, Persp_scale);
}

void InitGeom(void) {
  GEOM *p = &Geom;

  Viewport_init();
  guMtxIdent(p->Model);
  p->unk_1c4 = 0;
  p->unk_1c8 = 0;
  p->unk_1cc = 0;
  p->unk_1d4 = 0;
  p->unk_1d8 = 0;
  p->Alt = 0;
  p->unk_1e4 = 0;
  p->Zbuf = 1;
  p->unk_1d0 = 1.0f;
  p->unk_1dc = -300.0f;
}

void Viewport_init(void) {
  Geom.Vscale[2] = 0x1ff;
  Geom.Vtrans[2] = 0x1ff;
  Geom.Vscale[3] = 0;
  Geom.Vtrans[3] = 0;
  Geom.Vscale[0] = (short)Screen_w << 1;
  Geom.Vscale[1] = (short)Screen_h << 1;
  Geom.Vtrans[0] = (short)Screen_w << 1;
  Geom.Vtrans[1] = (short)Screen_h << 1;
}

void Model_flush(void) {
  Model_draw_flush();
}

Gfx *Gfx_3d_start(Gfx *g) {
  Gfx *pStart;
  GEOM *p;

  pStart = NULL;
  p = &Geom;
  if (g == NULL) {
    g = (Gfx *)G.pOt0;
    pStart = g;
  }
  gDPPipeSync(g++);
  gSPViewport(g++, (Vp *)p->Vscale);
  guPerspective(p->Persp, &p->Norm, p->Fovy, p->Aspect, p->Near, p->Far, Persp_scale);
  gSPMatrix(g++, p->Persp, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
  gSPPerspNormalize(g++, p->Norm);
  gSPMatrix(g++, p->Model, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
  gDPSetCombineMode(g++, G_CC_SHADE, G_CC_SHADE);
  gSPMatrix(g++, p->Ws_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
  gSPTexture(g++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
  gDPSetTexturePersp(g++, G_TP_PERSP);
  gSPClearGeometryMode(g++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
  if (p->Zbuf) {
    gSPSetGeometryMode(g++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
    gDPSetRenderMode(g++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
  } else {
    gSPSetGeometryMode(g++, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
    gDPSetRenderMode(g++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
  }
  gDPSetDepthSource(g++, G_ZS_PIXEL);
  gDPSetCycleType(g++, G_CYC_1CYCLE);
  if (pStart) {
    G.pOt0 = (void *)g;
    Model_draw_clear();
  }
  return g;
}
