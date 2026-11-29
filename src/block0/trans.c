#include "common/common.h"
#include "block0/n64gfx.h"

typedef struct {
  long Rgbc;
  long Xy0;
  long Uv0;
  long Xy1;
  long Uv1;
  long Xy2;
  long Uv2;
  long Xy3;
  long Uv3;
  void *pTex;
} ESP_FT4;

void RotTransPers1(SVECTOR *v0);
void gte_stsxy(long *p);
long gte_stotz(void);
void View_dist_get(long *p);
void gte_ldv3(SVECTOR *v1, SVECTOR *v2, SVECTOR *v3);
void gte_stsxy3(long *a, long *b, long *c);
ushort Esp_trans_main(ESP_FT4 *pF, ESP_WORK *pEsp, ulong s, long n, long a4, long a5, long a6, long Idx);
void Esp_trans_3d(ESP_WORK *pEsp, long w, long n, long s, long a4, long Col, long Idx);
unsigned long (*Gfx_esp_list(unsigned long (*pDl)[2], GFX_FT4 *pStart, GFX_FT4 *pEnd))[2];

long View_dist = 0;
ulong D_8011C858[2] = {0, 0};
ushort Esp_tp_tbl[49][2] = {
  {0, 0},
  {0, 2},
  {0, 0},
  {0, 2},
  {0, 1},
  {0, 2},
  {0, 2},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 2},
  {0, 2},
  {0, 0},
  {0, 2},
  {0, 2},
  {0, 2},
  {0, 2},
  {0, 2},
  {0, 2},
  {0, 2},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 2},
  {0, 0},
  {0, 2},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 2},
  {0, 2},
  {0, 0},
  {0, 2},
  {0, 0},
  {0, 2},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0}
};
uchar Esp_ft4_buf[0x7804] = {0};
uchar Esp_tex[64][28] = {
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};
ulong D_80124828[2] = {
  0x00000000, 0x00000000
};

void Prim_trans(void) {
  SVECTOR Svec;
  GLOBAL *pG = &G;

  if (!(*(ulong *)&pG->Player & 0x80000) || (pG->System_flg & (SYS_PL_DEAD | SYS_EM_KILL)) != SYS_PL_DEAD) {
    Eff_sprt_trans();
  }
}

void Trans_pointer_set(void) {
  uchar *p = Esp_ft4_buf;

  *(uchar **)(p + 0x7800) = p;
}

void Eff_sprt_trans(void) {
  ESP_FT4 *pP;
  ESP_WORK *pEff;
  SSEQUENCE *pAseq;
  VCUT *pCcut;
  ulong nSpr;
  ulong *pOt;
  long Proj;
  ulong D0;
  ulong D1;
  ulong D2;
  ulong Be_flg;
  ulong Flg;
  MATRIX m;
  MATRIX workm;
  MATRIX workm2;
  VECTOR Vec;
  MATRIX *pWs = &GsWSMATRIX;
  MATRIX *pMws = &GsMWSMATRIX;
  GLOBAL *pG = &G;
  ESP_FT4 *pEnd;
  uchar *pB;

  Gfx_sprite_reset();
  pP = (ESP_FT4 *)Esp_ft4_buf;
  pEnd = (ESP_FT4 *)(Esp_ft4_buf + 0x3c00);
  pCcut = G.Cccut;
  pEff = &Esp[96];
  Proj = G.pRoom->Cut[G.Cut_no].ViewR >> 7;
  SetRotMatrix(pWs);
  SetTransMatrix(pWs);
loop:
  pEff--;
  D0 = pEff->Pos_x;
  D1 = pEff->Pos_y;
  D2 = pEff->Pos_z;
  workm.t[0] = D0;
  workm.t[1] = D1;
  workm.t[2] = D2;
  Be_flg = pEff->Be_flg;
  if (!Be_flg) {
    goto next;
  }
  pAseq = &pEff->pAnmseq[pEff->Anm_cnt];
  nSpr = pAseq->nSpr;
  if ((Be_flg & (ESPF_ON | ESPF_DISP)) != (ESPF_ON | ESPF_DISP) || !Hit_ck_point4((VECTOR *)workm.t, pCcut) || !nSpr) {
    goto next;
  }
  D0 = 44;
  if (Be_flg & ESPF_SEMI) {
    D0 = 46;
  }
  D1 = pAseq->Twh;
  D2 = pAseq->pGp;
  if (Be_flg & ESPF_3D) {
    workm.t[0] = pEff->Hot_x + pEff->Mov_x;
    workm.t[1] = pEff->Hot_y + pEff->Mov_y;
    workm.t[2] = pEff->Hot_z + pEff->Mov_z;
    RotMatrix((SVECTOR *)&pEff->Cdir_x, &workm);
    CompM((MATRIX *)pEff->m, &workm, &workm2);
    CompM(pWs, &workm2, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (G.Status_flg & STAT_MIRROR) {
      if (pP + nSpr + nSpr >= pEnd) {
        pEff->Be_flg = 0;
        goto next;
      }
      Esp_trans_3d(pEff, D1, nSpr, Proj, (long)pOt, D0, D2);
      Vec.vx = pEff->Pos_x;
      Vec.vy = pEff->Pos_y;
      Vec.vz = pEff->Pos_z;
      if (Mirror_in_view(&pG->pRoom->pRcut[G.Cut_no], pG->Mirror_flg, &Vec.vx)) {
        CompM(pMws, &workm2, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        Esp_trans_3d(pEff, D1, nSpr, Proj, (long)pOt, D0, D2);
      }
    } else {
      if (pP + nSpr >= pEnd) {
        pEff->Be_flg = 0;
        goto next;
      }
      Esp_trans_3d(pEff, D1, nSpr, Proj, (long)pOt, D0, D2);
    }
    Flg = 1;
  } else {
    if (Flg) {
      SetRotMatrix(pWs);
      SetTransMatrix(pWs);
      Flg = 0;
    }
    if (G.Status_flg & STAT_MIRROR) {
      if (pP + nSpr + nSpr >= pEnd) {
        pEff->Be_flg = 0;
        goto next;
      }
      if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, (long)pOt, D0, D2)) {
        pP += nSpr;
      }
      Vec.vx = pEff->Pos_x;
      Vec.vy = pEff->Pos_y;
      Vec.vz = pEff->Pos_z;
      if (Mirror_in_view(&pG->pRoom->pRcut[G.Cut_no], pG->Mirror_flg, &Vec.vx)) {
        SetRotMatrix(pMws);
        SetTransMatrix(pMws);
        if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, (long)pOt, D0, D2)) {
          pP += nSpr;
        }
        Flg = 1;
      }
    } else {
      if (pP + nSpr >= pEnd) {
        pEff->Be_flg = 0;
        goto next;
      }
      if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, (long)pOt, D0, D2)) {
        pP += nSpr;
      }
    }
  }
next:
  if (pEff != Esp) {
    goto loop;
  }
  pB = Esp_ft4_buf;
  *(ESP_FT4 **)(pB + 0x7800) = pP;
  G.pOt1 = Gfx_esp_list(G.pOt1, pB, pP);
}

ushort Esp_trans_main(ESP_FT4 *pF, ESP_WORK *pEsp, ulong s, long n, long a4, long a5, long a6, long Idx) {
  long Dist;
  long Sxy;
  ulong Xs;
  ulong Tw;
  ulong Xo;
  ulong Yo;
  ulong X;
  ulong Y;
  ulong Yr;
  ulong Ye;
  uchar *pD;
  long q;
  long Type;
  long fp;
  long Id;
  long P;

  Id = pEsp->Id;
  RotTransPers1((SVECTOR *)&pEsp->Pos_x);
  Ye = pEsp->Mag;
  Tw = s << 8;
  Sxy = n;
  Idx <<= 2;
  pD = (uchar *)pEsp->pSprg + Idx;
  P = s * Ye * a4;
  fp = pEsp->Clut >> 1;
  fp -= 0x20;
  fp &= 0x60;
  if ((short)gte_stotz() < 0) {
    return 0;
  }
  View_dist_get(&Dist);
  if (Dist >> 9 == 0) {
    return 0;
  }
  if ((ulong)Dist > 0x7fff) {
    Dist = 0x7fff;
  }
  gte_stsxy(&Sxy);
  q = P / (Dist << 4);
  Xs = q * pEsp->Transx;
  X = Xs / s;
  Yr = q * pEsp->Transy;
  Xo = Sxy & 0xffff0000;
  Yo = Sxy << 16;
  Sxy = q;
  Y = Yr / s;
  if (X > 0x1ffff) {
    s--;
  }
  if (Y > 0x1ffff) {
    Tw -= 0x100;
  }
  Type = pEsp->Type;
  if (Id >= 3 && Id < 5) {
    if (Type & 1) {
      if (Type == 0x1d) {
        a4 = 0x10;
      } else {
        a4 = 2;
      }
    } else if (Type == 0x12) {
      a4 = 0x21;
    } else {
      a4 = 0x22;
      fp = 0;
    }
  } else if (Id == 2 && Type == 0xd) {
    a4 = 2;
  } else if (Id == ESP_SPLASH && Type == 9) {
    a4 = 0x10;
  } else {
    a4 = Esp_tp_tbl[Id][1];
  }
Loop:
  ((uchar *)pF)[3] = a4;
  Idx = ((char *)pD)[2];
  Ye = ((char *)pD)[3];
  Sxy = Xo + Idx * X;
  Dist = Yo + Ye * Y;
  Idx = Sxy + Xs;
  Idx &= 0xffff0000;
  Sxy &= 0xffff0000;
  Ye = Dist + Yr;
  Ye >>= 16;
  Dist = (ulong)Dist >> 16;
  pF->Xy0 = Sxy | Dist;
  pF->Xy1 = Idx | Dist;
  pF->Xy2 = Sxy | Ye;
  pF->Xy3 = Idx | Ye;
  Sxy = pD[0] << 24;
  Idx = Sxy + (s << 24);
  Dist = pD[1] << 16;
  pD += 4;
  pF->pTex = Esp_tex[Id];
  Ye = Dist + (Tw << 8);
  pF->Uv0 = Sxy | Dist | fp;
  pF->Uv1 = Sxy | Ye;
  pF->Uv2 = Idx | Dist;
  pF->Uv3 = Idx | Ye;
  ((short *)&pF->Uv3)[1] = 1;
  ((short *)&pF->Uv2)[1] = gte_stotz();
  pF++;
  if (--n != 0) {
    goto Loop;
  }
  return 1;
}

void Esp_trans_3d(ESP_WORK *pEsp, long w, long n, long s, long a4, long Col, long Idx) {
  ESP_FT4 Ft4;
  SVECTOR V[4];
  long X;
  long Y;
  ulong Xw;
  ulong Yw;
  ushort Tp;
  ESP_FT4 *p;
  uchar *pD;
  long x;
  long y;
  long x2;
  long y2;
  long fp;
  long Sz;

  p = &Ft4;
  s >>= 4;
  pD = (uchar *)pEsp->pSprg + Idx * 4;
  y = pEsp->Mag * s;
  Tp = Esp_tp_tbl[pEsp->Id][1];
  X = y * pEsp->Transx >> 12;
  fp = pEsp->Clut >> 1;
  fp -= 0x20;
  fp &= 0x60;
  Y = y * pEsp->Transy >> 12;
  V[0].vz = 0;
  V[1].vz = 0;
  V[2].vz = 0;
  V[3].vz = 0;
  Xw = (ulong)(w * X) >> 12;
  Yw = (ulong)(w * Y) >> 12;
  w--;
Loop:
  x = ((char *)pD)[2] * X >> 12;
  y = ((char *)pD)[3] * Y >> 12;
  x2 = x + Xw;
  y2 = y + Yw;
  V[0].vx = x;
  V[0].vy = y;
  V[1].vx = x2;
  V[1].vy = y;
  V[2].vx = x;
  V[2].vy = y2;
  V[3].vx = x2;
  V[3].vy = y2;
  x = pD[0] << 24;
  y = pD[1] << 16;
  x2 = x + (w << 24);
  y2 = y + (w << 16);
  RotTransPers1(&V[0]);
  gte_stsxy(&p->Xy0);
  Sz = (short)gte_stotz();
  if ((short)gte_stotz() < 0) {
    return;
  }
  gte_ldv3(&V[1], &V[2], &V[3]);
  if ((ulong)Sz >> 9 == 0 || (ulong)Sz > 0x7fff) {
    return;
  }
  p->Uv0 = x | y | fp;
  p->Uv1 = x2 | y;
  p->Uv2 = x | y2;
  p->Uv3 = x2 | y2;
  p->Rgbc = Col | 0xffffff00;
  ((short *)&p->Uv2)[1] = Sz;
  gte_stsxy3(&p->Xy1, &p->Xy2, &p->Xy3);
  p->pTex = Esp_tex[pEsp->Id];
  ((short *)&p->Uv3)[1] = 1;
  ((uchar *)p)[3] = Tp;
  G.pOt1 = Gfx_poly_ft4(G.pOt1, p, 0);
  pD += 4;
  if (--n != 0) {
    goto Loop;
  }
}

void Trans_work_init(void) {
  uchar *p;
  ulong n;

  p = Esp_ft4_buf;
  for (n = 0x300; n != 0; n--) {
    *(short *)(p + 0x22) = 0;
    p += 0x28;
  }
  Trans_pointer_set();
}
