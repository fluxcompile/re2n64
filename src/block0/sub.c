#include "common/common.h"
#define F3DEX_GBI_2

#define ALIGN8(p) ((uchar *)(((ulong)(p) + 7) & ~7))

extern long View_dist;
extern ulong *pBg_buf1;

void RotMatrix(SVECTOR *r, MATRIX *m);
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
void ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
void MulMatrix(MATRIX *m0, MATRIX *m1);
void ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
void MtxF_to_mtx_shift(float (*pM)[3], void *pDst, long Flg);
void *memcpy(void *pDst, const void *pSrc, ulong n);

void SetDispMask(long a, long b, long c, long d) {
  ulong *p;
  long n;

  n = (ulong)(Fb_width * Fb_height) / 2;
  p = (ulong *)pBg_buf0;
  while (n--) {
    *p++ = 0;
  }
  if (pBg_buf1) {
    n = (ulong)(Fb_width * Fb_height) / 2;
    p = pBg_buf1;
    while (n--) {
      *p++ = 0;
    }
  }
}

void Memcpy(void *p, void *q, long r) {
  ulong end_adr;

  end_adr = (ulong)p + r;
  do {
    *(uchar *)p = *(uchar *)q;
    p = (uchar *)p + 1;
    q = (uchar *)q + 1;
  } while ((ulong)p < end_adr);
}

void Memclr(void *p, long r) {
  do {
    *(ulong *)p = 0;
    --r;
    p = (ulong *)p + 1;
  } while (r != 0);
}

void Mapping_tim_dummy(void) {
}

void Mapping_tim(ulong *pTim_Adr) {
  ulong *pE;
  ulong *pP;
  ulong *pQ;
  long n;
  long i;

  if (((short *)pTim_Adr)[1] == 0) {
    pTim_Adr[2] = (ulong)pTim_Adr + pTim_Adr[2];
    if (((short *)pTim_Adr)[0] >= 0x12d) {
      pTim_Adr[3] = pTim_Adr[3] ? (ulong)pTim_Adr + pTim_Adr[3] : 0;
      pTim_Adr[4] = pTim_Adr[4] ? (ulong)pTim_Adr + pTim_Adr[4] : 0;
      n = pTim_Adr[5];
      pQ = (ulong *)pTim_Adr[4];
      if (pQ) {
        for (; n--; pQ++) {
          *pQ = (ulong)pTim_Adr + *pQ;
        }
      }
    }
    pE = (ulong *)pTim_Adr[2];
    n = pTim_Adr[1];
    while (1) {
      if (--n == -1) {
        break;
      }
      if (((short *)pTim_Adr)[0] >= 0x140) {
        pE[3] = pE[3] ? (ulong)pTim_Adr + pE[3] : 0;
      }
      pP = (ulong *)((ulong)pTim_Adr + pE[1]);
      pE[1] = (ulong)pP;
      for (i = pE[0]; i--; pP += 4) {
        pP[0] = pP[0] ? (ulong)pTim_Adr + pP[0] : 0;
        pP[1] = pP[1] ? (ulong)pTim_Adr + pP[1] : 0;
        pP[2] = pP[2] ? (ulong)pTim_Adr + pP[2] : 0;
      }
      if (pE[2] != 0) {
        pE[2] = (ulong)pTim_Adr + pE[2];
        pP = (ulong *)pE[2];
        for (i = pE[0]; i--; pP += 4) {
          pP[0] = pP[0] ? (ulong)pTim_Adr + pP[0] : 0;
          pP[1] = pP[1] ? (ulong)pTim_Adr + pP[1] : 0;
          pP[2] = pP[2] ? (ulong)pTim_Adr + pP[2] : 0;
        }
      }
      pE += 4;
    }
    ((short *)pTim_Adr)[1] = 1;
  }
}

ulong Model_copy(ENEMY_WORK *pSrc, ENEMY_WORK *pDst, uchar *pBuf0) {
  MDL_GRP *pG;
  MDL_GRP *pNew;
  MDL_ENT *pE;
  MDL_SUB *pS;
  MDL_ENT *pSrcE;
  MDL_SUB *pSrcS;
  long n;
  long Cnt;
  uchar *pBuf;

  pDst->Gw.pTex = pSrc->Gw.pTex;
  pDst->Gw.pHandle = pSrc->Gw.pHandle;
  pDst->Gw.Tex_w = pSrc->Gw.Tex_w;
  pDst->Gw.Tex_h = pSrc->Gw.Tex_h;
  pDst->Gw.Poly_rgba = pSrc->Gw.Poly_rgba;
  pDst->Gw.pModel = pSrc->Gw.pModel;
  pG = (MDL_GRP *)pSrc->Gw.pTmd;
  pBuf = pBuf0;
  Cnt = 0;
  pSrcE = pG->pEnt;
  for (n = pG->Num; n--; pSrcE++) {
    if (pSrcE->unk_c) {
      Cnt++;
    }
  }
  if (!Cnt) {
    pDst->Gw.pTmd = pSrc->Gw.pTmd;
    return Model_vtx_alloc(&pDst->Gw, pBuf);
  }
  pBuf = ALIGN8(pBuf);
  pNew = (MDL_GRP *)pBuf;
  pSrcE = pG->pEnt;
  *pNew = *pG;
  pBuf += sizeof(MDL_GRP);
  pBuf = ALIGN8(pBuf);
  pE = (MDL_ENT *)pBuf;
  memcpy(pBuf, pSrcE, pG->Num * sizeof(MDL_ENT));
  n = pNew->Num;
  pBuf += pG->Num * sizeof(MDL_ENT);
  pNew->pEnt = pE;
  while (1) {
    if (--n == -1) {
      break;
    }
    if (pE->unk_c) {
      long k;
      long j;

      pBuf = ALIGN8(pBuf);
      pS = (MDL_SUB *)pBuf;
      k = pE->Num;
      pSrcS = pE->pSub;
      pE->pSub = pS;
      pBuf += k * sizeof(MDL_SUB);
      memcpy(pS, pSrcS, k * sizeof(MDL_SUB));
      for (j = k; j--; pS++) {
        pBuf = ALIGN8(pBuf);
        memcpy(pBuf, pS->pVtx, pS->Num * 16);
        pS->pVtx = (VTX16 *)pBuf;
        pBuf += pS->Num * 16;
      }
    }
    pE++;
  }
  pDst->Gw.pTmd = (ulong)pNew;
  return Model_vtx_alloc(&pDst->Gw, pBuf);
}

void func_80082894(void) {
}

void func_8008289C(void) {
}

void func_800828A4(void) {
}

void Set_view(long *pVp, long *pVr) {
  float F[4][3];
  MATRIX Mat;
  VECTOR V;

  float (*pF)[3];
  short Sx;
  short Cx;
  long F1;
  long F2;
  long Dx;
  long Dy;
  long Dz;
  MATRIX Tmp[2];

  Geom.View_p[0] = pVp[0];
  Geom.View_p[1] = pVp[1];
  Geom.View_p[2] = pVp[2];
  Geom.View_r[0] = pVr[0];
  Geom.View_r[1] = pVr[1];
  Geom.View_r[2] = pVr[2];
  GsWSMATRIX = GsIDMATRIX;
  Dx = pVr[0] - pVp[0];
  Dy = pVr[1] - pVp[1];
  Dz = pVr[2] - pVp[2];
  F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
  Sx = (Dy << 12) / F1;
  View_dist = F1;
  F2 = SquareRoot0(Dx * Dx + Dz * Dz);
  Cx = (F2 << 12) / F1;
  Mat = GsIDMATRIX;
  Mat.m[1][1] = Cx;
  Mat.m[2][2] = Cx;
  Mat.m[1][2] = -Sx;
  Mat.m[2][1] = Sx;
  pF = F;
  MulMatrix(&GsWSMATRIX, &Mat);
  if (F2) {
    Cx = (Dz << 12) / F2;
    Sx = (Dx << 12) / F2;
    Mat = GsIDMATRIX;
    Mat.m[0][0] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[0][2] = -Sx;
    Mat.m[2][0] = Sx;
    MulMatrix(&GsWSMATRIX, &Mat);
  }
  V.vx = -pVp[0];
  V.vy = -pVp[1];
  V.vz = -pVp[2];
  ApplyMatrixLV(&GsWSMATRIX, &V, (VECTOR *)GsWSMATRIX.t);
  F[0][0] = GsWSMATRIX.m[0][0] * (1.0 / 4096);
  F[0][1] = -GsWSMATRIX.m[1][0] * (1.0 / 4096);
  F[0][2] = -GsWSMATRIX.m[2][0] * (1.0 / 4096);
  F[1][0] = GsWSMATRIX.m[0][1] * (1.0 / 4096);
  F[1][1] = -GsWSMATRIX.m[1][1] * (1.0 / 4096);
  F[1][2] = -GsWSMATRIX.m[2][1] * (1.0 / 4096);
  F[2][0] = GsWSMATRIX.m[0][2] * (1.0 / 4096);
  F[2][1] = -GsWSMATRIX.m[1][2] * (1.0 / 4096);
  F[2][2] = -GsWSMATRIX.m[2][2] * (1.0 / 4096);
  F[3][0] = GsWSMATRIX.t[0];
  F[3][1] = -GsWSMATRIX.t[1];
  F[3][2] = -GsWSMATRIX.t[2];
  MtxF_to_mtx_shift(pF, Geom.Ws_mtx, 1);
}

void View_points_get(long *pVp, long *pVr) {
  pVp[0] = Geom.View_p[0];
  pVp[1] = Geom.View_p[1];
  pVp[2] = Geom.View_p[2];
  pVr[0] = Geom.View_r[0];
  pVr[1] = Geom.View_r[1];
  pVr[2] = Geom.View_r[2];
}

void Set_view_mirror(long *pVp, long *pVr) {
  float F[4][3];
  MATRIX Mat;
  VECTOR V;
  short Sx;
  short Cx;
  long F1;
  long F2;
  long Dx;
  long Dy;
  long Dz;
  MATRIX Tmp[2];

  GsMWSMATRIX = GsIDMATRIX;
  Dx = pVr[0] - pVp[0];
  Dy = pVr[1] - pVp[1];
  Dz = pVr[2] - pVp[2];
  F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
  Sx = (Dy << 12) / F1;
  View_dist = F1;
  F2 = SquareRoot0(Dx * Dx + Dz * Dz);
  Cx = (F2 << 12) / F1;
  Mat = GsIDMATRIX;
  Mat.m[1][1] = Cx;
  Mat.m[2][2] = Cx;
  Mat.m[1][2] = -Sx;
  Mat.m[2][1] = Sx;
  MulMatrix(&GsMWSMATRIX, &Mat);
  if (F2) {
    Cx = (Dz << 12) / F2;
    Sx = (Dx << 12) / F2;
    Mat = GsIDMATRIX;
    Mat.m[0][0] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[0][2] = -Sx;
    Mat.m[2][0] = Sx;
    MulMatrix(&GsMWSMATRIX, &Mat);
  }
  V.vx = -pVp[0];
  V.vy = -pVp[1];
  V.vz = -pVp[2];
  ApplyMatrixLV(&GsMWSMATRIX, &V, (VECTOR *)GsMWSMATRIX.t);
  if (G.Mirror_flg != 2) {
    GsMWSMATRIX.m[0][0] *= -1;
    GsMWSMATRIX.m[0][1] *= -1;
    GsMWSMATRIX.m[0][2] *= -1;
    GsMWSMATRIX.t[0] *= -1;
  } else {
    GsMWSMATRIX.m[1][0] *= -1;
    GsMWSMATRIX.m[1][1] *= -1;
    GsMWSMATRIX.m[1][2] *= -1;
    GsMWSMATRIX.t[1] *= -1;
  }
  F[0][0] = GsMWSMATRIX.m[0][0] * (1.0 / 4096);
  F[0][1] = -GsMWSMATRIX.m[1][0] * (1.0 / 4096);
  F[0][2] = -GsMWSMATRIX.m[2][0] * (1.0 / 4096);
  F[1][0] = GsMWSMATRIX.m[0][1] * (1.0 / 4096);
  F[1][1] = -GsMWSMATRIX.m[1][1] * (1.0 / 4096);
  F[1][2] = -GsMWSMATRIX.m[2][1] * (1.0 / 4096);
  F[2][0] = GsMWSMATRIX.m[0][2] * (1.0 / 4096);
  F[2][1] = -GsMWSMATRIX.m[1][2] * (1.0 / 4096);
  F[2][2] = -GsMWSMATRIX.m[2][2] * (1.0 / 4096);
  F[3][0] = GsMWSMATRIX.t[0];
  F[3][1] = -GsMWSMATRIX.t[1];
  F[3][2] = -GsMWSMATRIX.t[2];
  MtxF_to_mtx_shift(F, Geom.Mws_mtx, 1);
}

void Light_block_set(SUB_LIGHTS *pL, long *pPos) {
  LIGHT_CUT_DATA *pD;
  long v[3];
  uchar c[4];
  long i;
  long j;
  long h;
  long n;
  long a;
  long r;
  float fx;
  float fy;
  float fz;
  float k;
  float Max;
  float One;

  pD = G.pRoom->pLight + G.Cut_no;
  One = 1.0f;
  Max = 120.0f;
  n = 0;
  i = 0;
  while (1) {
    if (i >= 3) {
      break;
    }
    if (pD->Mode[i] == 0) {
      v[0] = (pPos[0] - pD->Pos[i][0]) >> 4;
      v[1] = (pPos[1] - pD->Pos[i][1]) >> 4;
      v[2] = (pPos[2] - pD->Pos[i][2]) >> 4;
      a = SquareRoot0(v[0] * v[0] + v[2] * v[2]);
      r = pD->L[i] >> 4;
      a = r - a;
      if (a < 0) {
        a = 0;
      }
      if (r != 0) {
        c[0] = pD->Col[i][0] * a / r;
        c[1] = pD->Col[i][1] * a / (pD->L[i] >> 4);
        c[2] = pD->Col[i][2] * a / (pD->L[i] >> 4);
        for (j = 0; j < 3; j++) {
          pL->L[n].Col[j] = pD->Col[i][j] * a / (pD->L[i] >> 4);
          pL->L[n].Colc[j] = pD->Col[i][j] * a / (pD->L[i] >> 4);
        }
        pL->L[n].Dir[0] = -v[0] >> 4;
        pL->L[n].Dir[1] = -v[1] >> 4;
        pL->L[n].Dir[2] = -v[2] >> 4;
        fx = -v[0];
        fy = -v[1];
        fz = -v[2];
        k = sqrtf(fx * fx + fy * fy + fz * fz);
        if (k > One) {
          k = Max / k;
        } else {
          k = 0.0f;
        }
        pL->L[n].Dir[0] = (long)(k * fx);
        pL->L[n].Dir[1] = (long)(k * fy);
        pL->L[n].Dir[2] = (long)(k * fz);
        n++;
      } else {
        *(long *)c = 0;
      }
    } else {
      for (j = 0; j < 3; j++) {
        pL->L[n].Col[j] = pD->Col[i][j];
        pL->L[n].Colc[j] = pD->Col[i][j];
      }
      fx = -pD->Pos[i][0];
      fy = -pD->Pos[i][1];
      fz = -pD->Pos[i][2];
      k = sqrtf(fx * fx + fy * fy + fz * fz);
      if (k > One) {
        k = Max / k;
      } else {
        k = 0.0f;
      }
      pL->L[n].Dir[0] = (long)(k * fx);
      pL->L[n].Dir[1] = (long)(k * fy);
      pL->L[n].Dir[2] = (long)(k * fz);
      n++;
    }
    i++;
  }
  for (h = 0; h < 3; h++) {
    pL->Col[h] = pD->Ambient[h];
    pL->Colc[h] = pD->Ambient[h];
  }
  if (n == 0) {
    for (j = 0; j < 3; j++) {
      pL->L[n].Col[j] = 0;
      pL->L[n].Colc[j] = 0;
    }
    pL->L[n].Dir[0] = 0;
    pL->L[n].Dir[1] = 0;
    pL->L[n].Dir[2] = 0;
    n++;
  }
  pL->Num = n;
}

void Set_light(VECTOR *pV) {
}

void Set_Light_data(void) {
}

void Flg_on(ulong *p, ulong x) {
  p[x >> 5] |= 0x80000000U >> (x & 0x1f);
}

void Flg_off(ulong *p, ulong x) {
  p[x >> 5] &= ~(0x80000000U >> (x & 0x1f));
}

ulong Flg_ck(ulong *p, ulong x) {
  return p[x >> 5] & 0x80000000U >> (x & 0x1f);
}

void Rot_vector(short dir, SVECTOR *p, SVECTOR *q) {
  SVECTOR Rot;
  MATRIX Mat;

  memset(&Rot, 0, 8);
  Rot.vy = dir;
  RotMatrix(&Rot, &Mat);
  ApplyMatrixSV(&Mat, p, q);
}

void Rot_vector_super(short dir, MATRIX *pM, SVECTOR *p, SVECTOR *q) {
  SVECTOR Rot;
  MATRIX Mat;

  memset(&Rot, 0, 8);
  Rot.vy = dir;
  RotMatrix(&Rot, &Mat);
  MulMatrix2(pM, &Mat);
  ApplyMatrixSV(&Mat, p, q);
}

void Rot_add_matrix(long *pPos, short *pDir, MATRIX *pM, SVECTOR *Add_dir) {
  MATRIX Mat;
  MATRIX Mat2;
  SVECTOR Svec;
  VECTOR Vec;
  long sv_y;

  Mat.t[0] = pPos[0];
  Mat.t[1] = pPos[1];
  Mat.t[2] = pPos[2];
  RotMatrix(Add_dir, &Mat);
  MulMatrix2(&Mat, pM);
  MatrixNormal(pM, pM);
  sv_y = pM->m[0][2] * pM->m[0][2];
  sv_y += pM->m[1][2] * pM->m[1][2];
  sv_y += pM->m[2][2] * pM->m[2][2];
  sv_y = (pM->m[0][2] << 12) / (sv_y / 4096);
  pDir[0] = ratan2(-pM->m[1][2], pM->m[2][2]);
  pDir[1] = ratan2(sv_y, SquareRoot12(4096 - sv_y * sv_y / 4096));
  pDir[2] = 0;
  Mat.t[0] = 0;
  Mat.t[1] = 0;
  Mat.t[2] = 0;
  RotMatrix((SVECTOR *)pDir, &Mat);
  TransposeMatrix(&Mat, &Mat2);
  Svec.vx = pM->m[0][0];
  Svec.vy = pM->m[1][0];
  Svec.vz = pM->m[2][0];
  ApplyMatrix(&Mat2, &Svec, &Vec);
  pDir[2] = ratan2(Vec.vy, Vec.vx);
}

void Set_front_pos(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  Sv.vx = (pEm->Atd[0].W * 179) >> 7;
  Sv.vz = 0;
  Rot_vector(pEm->Cdir_y, &Sv, &Sv);
  pEm->Fpos_x = pEm->Pos_x + Sv.vx;
  pEm->Fpos_z = pEm->Pos_z + Sv.vz;
}

void SetSpadStack(void) {
}

void ResetSpadStack(void) {
}

void SetSpadStack2(void) {
}

void ResetSpadStack2(void) {
}

void func_80083AE4(void) {
}

void func_80083AEC(void) {
}

void func_80083AF4(void) {
}
