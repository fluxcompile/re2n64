#include "common/common.h"

void Matrix_norm_xz(MATRIX *pIn, MATRIX *pOut);

ulong J_seq(ulong Kan_t_ptr, ulong Seq_t_ptr, ulong *pSeq_ptr, ulong Late_flg);

void Bomb_Parts_Sort(MODEL_GFX *pW, PARTS_W *pP);

void Parts_bomb(PARTS_W *pP_ptr);
void Parts_ryu(PARTS_W *pP_ptr);
void Light_block_set(SUB_LIGHTS *pL, long *pPos);

VECTOR J_seq_old_pos = {0, 0, 0, 0};

void Joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ulong Be_flg, long *pPos) {
  uchar i;
  VECTOR v;
  MATRIX M;

  if (Be_flg & BE_SUPER) {
    RotMatrix((SVECTOR *)&pEm->Cdir_x, &M);
    if (Be_flg & BE_SUPER_POS) {
      M.t[0] = pEm->Pos_x;
      M.t[1] = pEm->Pos_y;
      M.t[2] = pEm->Pos_z;
      CompM(pEm->pSuper, &M, (MATRIX *)pEm->M);
    } else {
      MulMatrix0(pEm->pSuper, &M, (MATRIX *)pEm->M);
    }
  } else {
    RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  }
  if (Be_flg & BE_SCALE) {
    v.vx = pEm->Size;
    v.vy = pEm->Size;
    v.vz = pEm->Size;
    ScaleMatrix((MATRIX *)pEm->M, &v);
  }
  Light_block_set(&pEm->Gw.Lights, pP_ptr->Workm.t);
  i = pEm->Parts_num;
  if (Hit_ck_point4((VECTOR *)pPos, G.Cccut) && !(Be_flg & BE_NO_DRAW)) {
  loop1:
    if (pP_ptr->Be_flg & PARTS_ON) {
      ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
    }
    pP_ptr++;
    if (--i) goto loop1;
  } else {
    do {
      if (pP_ptr->Be_flg & (PARTS_CULL | PARTS_NO_CULL)) {
        if (pP_ptr->Be_flg & PARTS_ON) {
          ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
        }
      } else if (pP_ptr->Be_flg & PARTS_ON) {
        ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
      }
      pP_ptr++;
    } while (--i);
  }
}

void ko_joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ulong be_flg, MATRIX *wm) {
  MATRIX m;
  VECTOR v;
  MATRIX *m0;
  MATRIX *m1;
  short *pd;
  short *ps;
  short *d;
  short *s;
  long i;
  long j;

  m0 = pP_ptr->pSuper;
  m1 = (MATRIX *)pP_ptr->M;
  if (pP_ptr->pOya_parts) {
    if (!(*pP_ptr->pOya_parts & PARTS_ON)) {
      if (*pP_ptr->pOya_parts & PARTS_FALL) {
        pP_ptr->Be_flg = PARTS_FALL;
        return;
      }
    }
  }
  if (!(be_flg & PARTS_DETACH)) {
    CompM(m0, m1, wm);
  }
  if (be_flg & PARTS_OYA_SCALE) {
    *(long *)&m.m[0][0] = *(long *)&pP_ptr->M[0][0];
    *(long *)&m.m[0][2] = *(long *)&pP_ptr->M[0][2];
    *(long *)&m.m[1][1] = *(long *)&pP_ptr->M[1][1];
    *(long *)&m.m[2][0] = *(long *)&pP_ptr->M[2][0];
    *(long *)&m.m[2][2] = *(long *)&pP_ptr->M[2][2];
    m.t[0] = pP_ptr->Pos_x * ((PARTS_W *)pP_ptr->pOya_parts)->Size_x >> 12;
    m.t[1] = pP_ptr->Pos_y * ((PARTS_W *)pP_ptr->pOya_parts)->Size_y >> 12;
    m.t[2] = pP_ptr->Pos_z * ((PARTS_W *)pP_ptr->pOya_parts)->Size_z >> 12;
    CompM(m0, &m, wm);
  }
  if (be_flg & PARTS_FALL) {
    Parts_down(pP_ptr, wm);
  }
  SetColorMatrix(wm, (long *)&m);
  if (be_flg & PARTS_SCALE) {
    v.vx = pP_ptr->Size_x;
    v.vy = pP_ptr->Size_y;
    v.vz = pP_ptr->Size_z;
    ScaleMatrix(&m, &v);
  }
  if (be_flg & PARTS_WSCALE) {
    v.vx = pP_ptr->Size_x;
    v.vy = pP_ptr->Size_y;
    v.vz = pP_ptr->Size_z;
    pd = m.m[0];
    i = 2;
    ps = Ident_rot[0];
    for (; i != -1; i--) {
      d = pd;
      j = 2;
      s = ps;
      for (; j != -1; j--) {
        *d++ = *s++;
      }
      pd += 3;
      ps += 3;
    }
    ScaleMatrix(&m, &v);
    MulMatrix0(&m, wm, &m);
    *(VECTOR *)m.t = *(VECTOR *)wm->t;
  }
  if (!Hit_ck_point4((VECTOR *)pP_ptr->Workm.t, G.Cccut)) {
    be_flg |= PARTS_HIDE;
  }
  if (!(be_flg & PARTS_HIDE)) {
    if (!(be_flg & (PARTS_BOMB | PARTS_RYU))) {
      SortGT3_neo(&m, (long *)pP_ptr->Mtx1);
      SortGT4_neo(pP_ptr, &pEm->Gw, (long)pEm);
      return;
    }
    if (be_flg & PARTS_BOMB) {
      Bomb_Parts_Sort(&pEm->Gw, pP_ptr);
    }
    SortGT3_neo(&m, (long *)pP_ptr->Mtx1);
    SortGT4_neo(pP_ptr, &pEm->Gw, (long)pEm);
  }
  if (be_flg & PARTS_BOMB) {
    Parts_bomb(pP_ptr);
  } else if (be_flg & PARTS_RYU) {
    Parts_ryu(pP_ptr);
  }
}

void ko_joint_trans3(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ulong be_flg, MATRIX *wm) {
  MATRIX *m0;
  MATRIX *m1;
  long Lc[12];

  m0 = pP_ptr->pSuper;
  m1 = (MATRIX *)pP_ptr->M;
  if (pP_ptr->pOya_parts) {
    if (!(*pP_ptr->pOya_parts & PARTS_ON)) {
      if (*pP_ptr->pOya_parts & PARTS_FALL) {
        pP_ptr->Be_flg = PARTS_FALL;
        return;
      }
    }
  }
  if (!(be_flg & PARTS_DETACH)) {
    CompM(m0, m1, wm);
  }
  SetColorMatrix(wm, Lc);
  if (be_flg & PARTS_BOMB) {
    Parts_bomb(pP_ptr);
  } else if (be_flg & PARTS_RYU) {
    Parts_ryu(pP_ptr);
  }
}

ulong PartsWork_set(ENEMY_WORK *pEm, ulong work_top) {
  long n = ((uchar *)pEm->Gw.pTmd)[7];

  pEm->pSin_parts_ptr = (PARTS_W *)work_top;
  pEm->Parts_num = n;
  return work_top + pEm->Parts_num * sizeof(PARTS_W);
}

ulong PartsWork_link(ENEMY_WORK *pEm, ulong Packet_top, ulong *pKan_t_ptr, ulong Flg) {
  ulong parts_num;
  ulong joi_num;
  ulong parts_no;
  ulong *ko_link_ptr;
  ulong *link_ptr;
  ulong i;
  long m;
  long n;
  short *pd;
  short *ps;
  short *d;
  short *s;
  ulong k;
  PARTS_W *pP_ptr;
  PARTS_W *oya;
  uchar *t_head;
  MATRIX M[8];
  VECTOR V;
  short *data_ptr;
  uchar *kodata;

  parts_no = 0;
  k = 0;
  parts_num = pEm->Parts_num;
  pP_ptr = pEm->pSin_parts_ptr;
  oya = pP_ptr;
  data_ptr = (short *)(pKan_t_ptr + 2);
  t_head = (uchar *)((ulong *)pEm->Gw.pTmd)[2];
  joi_num = (ushort)pKan_t_ptr[1];
  link_ptr = (ulong *)((uchar *)pKan_t_ptr + ((ushort)pKan_t_ptr[0] & 0xfffc));
  pP_ptr->pSuper = (MATRIX *)pEm->M;
  pP_ptr->pOya_parts = (ulong *)pEm;
  *(long *)&pEm->Super_vector.vx = 0;
  pEm->Super_vector.vz = 0;
  pEm->Super_matrix = GsIDMATRIX;
  pEm->pSuper = &pEm->Super_matrix;
  ko_link_ptr = link_ptr;
  while (--parts_num != -1) {
    pP_ptr->Workm = GsIDMATRIX;
    pd = pP_ptr->M[0];
    m = 2;
    ps = Ident_rot[0];
    for (; m != -1; m--) {
      d = pd;
      n = 2;
      s = ps;
      for (; n != -1; n--) {
        *d++ = *s++;
      }
      pd += 3;
      ps += 3;
    }
    pP_ptr->Poly_rgb = 0x808080;
    pP_ptr->Attribute = 0;
    *(long *)&pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0;
    pP_ptr->Free[5] = 0;
    pP_ptr->Be_flg = 1;
    *(short *)&pP_ptr->Workm.t[0] = 0;
    pP_ptr->Parts_no = parts_no;
    pP_ptr->pTex = pEm->Gw.pTex;
    pP_ptr->pHandle = pEm->Gw.pHandle;
    pP_ptr->pVtx = pEm->Gw.pVtx;
    pP_ptr->pTmd = pEm->Gw.pTmd;
    pP_ptr->Tex_w = pEm->Gw.Tex_w;
    pP_ptr->Tex_h = pEm->Gw.Tex_h;
    pP_ptr->Poly_rgba = pEm->Gw.Poly_rgba;
    pP_ptr->pModel = (ulong)t_head;
    pP_ptr->pTmd = 0;
    pP_ptr->pTmd2 = 0;
    pP_ptr->Old_x = pP_ptr->Pos_x = data_ptr[k ^ 1];
    pP_ptr->Old_y = pP_ptr->Pos_y = data_ptr[(k + 1) ^ 1];
    pP_ptr->Old_z = pP_ptr->Pos_z = data_ptr[(k + 2) ^ 1];
    t_head += 16;
    k += 3;
    if (joi_num) {
      kodata = (uchar *)ko_link_ptr + (*link_ptr >> 16);
      i = *link_ptr & 0xffff;
      while (--i != -1) {
        oya[*(uchar *)((ulong)kodata ^ 3)].pSuper = &pP_ptr->Workm;
        oya[*(uchar *)((ulong)kodata++ ^ 3)].pOya_parts = (ulong *)pP_ptr;
      }
      link_ptr++;
      joi_num--;
    } else {
      pP_ptr->pSuper = &GsIDMATRIX;
      pP_ptr->pOya_parts = 0;
    }
    pP_ptr++;
    parts_no++;
  }
  return Packet_top;
}

void Init_Parts_work(ENEMY_WORK *pEm) {
  ulong parts_num;
  long m;
  long n;
  short *pd;
  short *ps;
  short *d;
  short *s;
  ulong k;
  PARTS_W *pP_ptr;
  MATRIX M[8];
  VECTOR V;
  short *data_ptr;

  k = 0;
  parts_num = pEm->Parts_num;
  pP_ptr = pEm->pSin_parts_ptr;
  data_ptr = (short *)(pEm->pKan_t_ptr + 2);
  pP_ptr->pSuper = (MATRIX *)pEm->M;
  pP_ptr->pOya_parts = (ulong *)pEm;
  *(long *)&pEm->Super_vector.vx = 0;
  pEm->Super_vector.vz = 0;
  pEm->Super_matrix = GsIDMATRIX;
  pEm->pSuper = &pEm->Super_matrix;
  while (--parts_num != -1) {
    pP_ptr->Workm = GsIDMATRIX;
    pd = pP_ptr->M[0];
    m = 2;
    ps = Ident_rot[0];
    for (; m != -1; m--) {
      d = pd;
      n = 2;
      s = ps;
      for (; n != -1; n--) {
        *d++ = *s++;
      }
      pd += 3;
      ps += 3;
    }
    pP_ptr->Poly_rgb = 0x808080;
    pP_ptr->Attribute = 0;
    *(long *)&pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Be_flg = 1;
    *(short *)&pP_ptr->Workm.t[0] = 0;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0;
    pP_ptr->Free[5] = 0;
    pP_ptr->Old_x = pP_ptr->Pos_x = data_ptr[k ^ 1];
    pP_ptr->Old_y = pP_ptr->Pos_y = data_ptr[(k + 1) ^ 1];
    pP_ptr->Old_z = pP_ptr->Pos_z = data_ptr[(k + 2) ^ 1];
    k += 3;
    pP_ptr++;
  }
}

void PartsWork_relink(ENEMY_WORK *pEm, ulong *pKan_t_ptr) {
  ulong parts_num;
  ulong joi_num;
  ulong parts_no;
  ulong *ko_link_ptr;
  ulong *link_ptr;
  ulong i;
  long m;
  long n;
  short *pd;
  short *ps;
  short *d;
  short *s;
  ulong k;
  PARTS_W *pP_ptr;
  PARTS_W *oya;
  MATRIX M[8];
  VECTOR V;
  short *data_ptr;
  uchar *kodata;

  parts_no = 0;
  k = 0;
  parts_num = pEm->Parts_num;
  pP_ptr = pEm->pSin_parts_ptr;
  oya = pP_ptr;
  data_ptr = (short *)(pKan_t_ptr + 2);
  joi_num = (ushort)pKan_t_ptr[1];
  link_ptr = (ulong *)((uchar *)pKan_t_ptr + ((ushort)pKan_t_ptr[0] & 0xfffc));
  pP_ptr->pSuper = (MATRIX *)pEm->M;
  pP_ptr->pOya_parts = (ulong *)pEm;
  *(long *)&pEm->Super_vector.vx = 0;
  pEm->Super_vector.vz = 0;
  pEm->Super_matrix = GsIDMATRIX;
  pEm->pSuper = &pEm->Super_matrix;
  ko_link_ptr = link_ptr;
  while (--parts_num != -1) {
    pP_ptr->Workm = GsIDMATRIX;
    pd = pP_ptr->M[0];
    m = 2;
    ps = Ident_rot[0];
    for (; m != -1; m--) {
      d = pd;
      n = 2;
      s = ps;
      for (; n != -1; n--) {
        *d++ = *s++;
      }
      pd += 3;
      ps += 3;
    }
    pP_ptr->Poly_rgb = 0x808080;
    pP_ptr->Attribute = 0;
    *(long *)&pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0;
    pP_ptr->Free[5] = 0;
    pP_ptr->Be_flg = 1;
    *(short *)&pP_ptr->Workm.t[0] = 0;
    pP_ptr->Parts_no = parts_no;
    pP_ptr->Old_x = pP_ptr->Pos_x = data_ptr[k ^ 1];
    pP_ptr->Old_y = pP_ptr->Pos_y = data_ptr[(k + 1) ^ 1];
    pP_ptr->Old_z = pP_ptr->Pos_z = data_ptr[(k + 2) ^ 1];
    k += 3;
    if (joi_num) {
      kodata = (uchar *)ko_link_ptr + (*link_ptr >> 16);
      i = *link_ptr & 0xffff;
      while (--i != -1) {
        oya[*(uchar *)((ulong)kodata ^ 3)].pSuper = &pP_ptr->Workm;
        oya[*(uchar *)((ulong)kodata++ ^ 3)].pOya_parts = (ulong *)pP_ptr;
      }
      link_ptr++;
      joi_num--;
    } else {
      pP_ptr->pSuper = &GsIDMATRIX;
      pP_ptr->pOya_parts = 0;
    }
    pP_ptr++;
    parts_no++;
  }
}

ulong Mem_ck_Parts_work(ENEMY_WORK *pEm) {
  ulong parts_num;
  ulong Mem;
  PARTS_W *pP_ptr;

  Mem = 0;
  parts_num = pEm->Parts_num;
  pP_ptr = pEm->pSin_parts_ptr;
  while (--parts_num != -1) {
    Mem += 12;
    Mem += ((ulong *)pP_ptr->pTmd)[5] * 20;
    Mem += ((ulong *)pP_ptr->pTmd2)[5] * 26;
    pP_ptr++;
  }
  return Mem;
}

void Joint_pos_trans(ENEMY_WORK *pEm) {
  uchar i;
  PARTS_W *pP_ptr;
  VECTOR v;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix(&pEm->Cdir_x, pEm->M);
  if (pEm->Be_flg & BE_SCALE) {
    v.vx = pEm->Size;
    v.vy = pEm->Size;
    v.vz = pEm->Size;
    ScaleMatrix(pEm->M, &v);
  }
  i = pEm->Parts_num;
  do {
    ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
    pP_ptr++;
  } while (--i);
}

void Parts_down(PARTS_W *pP_ptr, MATRIX *wm) {
  MATRIX M;
  SVECTOR Sv;
  ENEMY_WORK *pEm;
  MATRIX M0;
  MATRIX M1;
  MATRIX M2;
  long Ground;

  pEm = G.pEm;
  if (pP_ptr->Timer3 == 0) {
    Sv.vy = pP_ptr->Old_x;
    Sv.vz = 0;
    Sv.vx = 0;
    RotMatrix(&Sv, &M);
    Sv.vx = pP_ptr->Old_z;
    Sv.vy = pP_ptr->Old_y;
    ApplyMatrixSV(&M, &Sv, (SVECTOR *)&pP_ptr->Old_x);
    pP_ptr->Timer3 = 3;
    pP_ptr->Timer2 = 15;
  }
  if (pP_ptr->Timer3 > 1) {
    Ground = Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 100, 0x2000, 1);
    wm->t[0] += pP_ptr->Old_x;
    pP_ptr->Old_y += pP_ptr->Timer1;
    wm->t[1] += pP_ptr->Old_y;
    wm->t[2] += pP_ptr->Old_z;
    if (wm->t[1] > Ground) {
      pP_ptr->Timer3--;
      wm->t[1] = Ground;
      pP_ptr->Old_y = (short)(pP_ptr->Old_y * -1) >> 2;
      pP_ptr->Old_x >>= 2;
      pP_ptr->Old_z >>= 2;
      Esp_call(ESP_BIT(ESP_BLOOD, pEm->Be_flg >> 19 & 0x18, 0x7d0), Rnd() << 4, &pP_ptr->Workm, 0);
      if (pP_ptr->Be_flg & PARTS_RYU) {
        pP_ptr->Be_flg |= PARTS_WSCALE;
        pP_ptr->Size_x = 7000;
        pP_ptr->Size_z = 7000;
        pP_ptr->Size_y = 0;
        pP_ptr->Timer3 = 1;
      }
      if (pP_ptr->Timer3 == 1) {
        wm->t[1] = Ground;
        pP_ptr->Be_flg &= ~PARTS_ON;
      }
    }
    if (Sca_ck_hit((VECTOR *)pP_ptr->Workm.t, 100, 1 << pP_ptr->Workm.t[1] / -1800, 0x2000)) {
      pP_ptr->Old_x >>= 2;
      pP_ptr->Old_z >>= 2;
      pP_ptr->Old_x *= -1;
      pP_ptr->Old_z *= -1;
    }
  }
  if (pP_ptr->Timer2 >= 0) {
    Sv.vx = pP_ptr->Old_x2;
    Sv.vy = pP_ptr->Old_y2;
    Sv.vz = pP_ptr->Old_z2;
    RotMatrix(&Sv, &M0);
    HMatrix(&pP_ptr->Workm, &M0, &pP_ptr->Workm, 0x1000 - (pP_ptr->Timer2 << 8));
    pP_ptr->Timer2--;
  }
}

void Parts_bomb(PARTS_W *pP_ptr) {
  MATRIX M;
  SVECTOR Sv;
  SVECTOR Sv1;

  if ((BOMB_FP(pP_ptr)->Cnt0 & 0x7fff) >= 29) {
    pP_ptr->Be_flg = 0;
  } else {
    BOMB_FP(pP_ptr)->Cnt0++;
  }
  BOMB_FP(pP_ptr)->V0_y += BOMB_FP(pP_ptr)->G;
  pP_ptr->Workm.t[1] += BOMB_FP(pP_ptr)->V0_y;
  Sv.vy = BOMB_FP(pP_ptr)->V0_x;
  Sv.vz = 0;
  Sv.vx = 0;
  RotMatrix(&Sv, &M);
  BOMB_FP(pP_ptr)->V0_z += BOMB_FP(pP_ptr)->Gxz;
  if (BOMB_FP(pP_ptr)->V0_z < 0) {
    BOMB_FP(pP_ptr)->V0_z = 0;
  }
  Sv.vx = BOMB_FP(pP_ptr)->V0_z;
  Sv.vy = 0;
  ApplyMatrixSV(&M, &Sv, &Sv1);
  pP_ptr->Workm.t[0] += Sv1.vx;
  pP_ptr->Workm.t[2] += Sv1.vz;
}

void Parts_ryu(PARTS_W *pP_ptr) {
  if (RYU_FP(pP_ptr)->R_timer & 0x7fff) {
    RYU_FP(pP_ptr)->R_timer--;
    RYU_FP(pP_ptr)->Gt3_y += RYU_FP(pP_ptr)->Gt3_gy;
    RYU_FP(pP_ptr)->Gt4_y += RYU_FP(pP_ptr)->Gt4_gy;
    if ((ushort)RYU_FP(pP_ptr)->R_timer == 0x8000) {
      pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_FLY_OFF : 0;
      pP_ptr->Old_x = 0;
      pP_ptr->Timer3 = 0;
      pP_ptr->Old_z = 0;
      pP_ptr->Old_y = 0;
      pP_ptr->Timer1 = 30;
      pP_ptr->Old_x2 = 0;
      pP_ptr->Old_y2 = G.pEm->Cdir_y;
      pP_ptr->Old_z2 = 0x400;
    }
  }
}

void HMatrix(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, ulong Late) {
  ulong a;
  ulong a6;
  ulong b6;

  a = pM0->m[0][0] * (0x1000 - Late);
  do {
    ulong b = pM1->m[0][0];

    b *= Late;
    pM2->m[0][0] = (a + b) >> 12;
  } while (0);
  a = pM0->m[0][1] * (0x1000 - Late);
  do {
    ulong b = pM1->m[0][1];

    b *= Late;
    pM2->m[0][1] = (a + b) >> 12;
  } while (0);
  a = pM0->m[0][2] * (0x1000 - Late);
  do {
    ulong b = pM1->m[0][2];

    b *= Late;
    pM2->m[0][2] = (a + b) >> 12;
  } while (0);
  a = pM0->m[1][0] * (0x1000 - Late);
  do {
    ulong b = pM1->m[1][0];

    b *= Late;
    pM2->m[1][0] = (a + b) >> 12;
  } while (0);
  a = pM0->m[1][1] * (0x1000 - Late);
  do {
    ulong b = pM1->m[1][1];

    b *= Late;
    pM2->m[1][1] = (a + b) >> 12;
  } while (0);
  a6 = pM0->m[1][2] * (0x1000 - Late);

  do {
  } while (0);
  b6 = pM1->m[1][2];
  b6 *= Late;
  pM2->m[1][2] = (a6 + b6) >> 12;
  MatrixNormal_0(pM2, pM2);
}

ulong Joint_move(ENEMY_WORK *pEm, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg) {
  ulong *seq_ptr;
  ulong f_num;

  seq_ptr = (ulong *)Seq_t_ptr + pEm->Move_no;
  f_num = SEQ_FRAMES(*seq_ptr);
  if (Late_flg & 0xffff0000) {
    seq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*seq_ptr) + (f_num - pEm->Move_cnt - 1) * 4);
  } else {
    seq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*seq_ptr) + pEm->Move_cnt * 4);
  }
  pEm->pNow_seq = seq_ptr;
  return J_seq(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

ulong J_seq(ulong Kan_t_ptr, ulong Seq_t_ptr, ulong *pSeq_ptr, ulong Late_flg) {
  ulong *data_ptr;
  PARTS_W *pP_ptr1;
  PARTS_W *pP_ptr;
  ulong i;
  ulong j;
  ulong hokan;
  ulong ck;
  ulong ck1;
  ulong ck2;
  long Pos_y;
  long Per;
  ulong f_num;
  ENEMY_WORK *pEm;
  MATRIX M0;
  MATRIX M1;

  pEm = G.pEm;
  data_ptr = (ulong *)KAN_DATA(Kan_t_ptr);
  data_ptr += KAN_POSE_WORDS(Kan_t_ptr) * SEQ_POSE(*pSeq_ptr);
  pP_ptr1 = pEm->pSin_parts_ptr;
  f_num = SEQ_FRAMES_AT(Seq_t_ptr, pEm->Move_no);
  pP_ptr1->Pos_x = ((short *)data_ptr)[1];
  Pos_y = ((short *)data_ptr)[0];
  Pos_y *= pEm->Parts0_pos_y;
  pP_ptr1->Pos_y = Pos_y >> 12;
  pP_ptr1->Pos_z = ((short *)data_ptr)[3];
  pP_ptr = pP_ptr1;
  hokan = pEm->Hokan_flg;
  i = KAN_JOINTS(Kan_t_ptr);
  j = i;
  if (hokan) {
    Pos_y = (Late_flg & 0xffff) * hokan;
    J_seq_old_pos.vx = pP_ptr1->Old_x;
    J_seq_old_pos.vy = pP_ptr1->Old_y;
    J_seq_old_pos.vz = pP_ptr1->Old_z;
    Per = 0x1000 - Pos_y;
    pP_ptr1->Pos_x = (pP_ptr1->Pos_x * Per + J_seq_old_pos.vx * Pos_y) >> 12;
    pP_ptr1->Pos_y = (pP_ptr1->Pos_y * Per + J_seq_old_pos.vy * Pos_y) >> 12;
    pP_ptr1->Pos_z = (pP_ptr1->Pos_z * Per + J_seq_old_pos.vz * Pos_y) >> 12;
  }
  data_ptr += 3;
  pP_ptr1->Old_x = pP_ptr1->Pos_x;
  pP_ptr1->Old_y = pP_ptr1->Pos_y;
  pP_ptr1->Old_z = pP_ptr1->Pos_z;
unpack:
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr & 0xfff) << 16 | (*data_ptr & 0xfff000) >> 12;
    pP_ptr1->Rot_z = ((uchar *)data_ptr)[0] | (*++data_ptr & 0xf) << 8;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr & 0xfff0) << 12 | (*data_ptr & 0xfff0000) >> 16;
    pP_ptr1->Rot_z = *data_ptr >> 28 | ((uchar *)++data_ptr)[3] << 4;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr & 0xfff00) << 8 | *data_ptr++ >> 20;
    pP_ptr1->Rot_z = *data_ptr & 0xfff;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr & 0xfff000) << 4 | (*data_ptr >> 24 | (*++data_ptr & 0xf) << 8);
    pP_ptr1->Rot_z = (*data_ptr & 0xfff0) >> 4;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr & 0xfff0000) | (*data_ptr >> 28 | ((uchar *)++data_ptr)[3] << 4);
    pP_ptr1->Rot_z = (*data_ptr & 0xfff00) >> 8;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr >> 4 & 0xfff0000) | (*++data_ptr & 0xfff);
    pP_ptr1->Rot_z = (*data_ptr & 0xfff000) >> 12;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr >> 8 & 0xfff0000) | (*++data_ptr & 0xf) << 24 | (*data_ptr & 0xfff0) >> 4;
    pP_ptr1->Rot_z = (*data_ptr & 0xfff0000) >> 16;
    pP_ptr1++;
    if (--i == 0) {
      goto unpacked;
    }
    *(ulong *)&pP_ptr1->Rot_x = (*data_ptr >> 12 & 0xfff0000) | (*++data_ptr & 0xff) << 20 | (*data_ptr & 0xfff00) >> 8;
    pP_ptr1->Rot_z = *data_ptr++ >> 20;
    pP_ptr1++;
  if (--i) {
    goto unpack;
  }
unpacked:
  i = j;
  pP_ptr1 = pP_ptr;
  if (!hokan) {
  copy:
      *(ulong *)&pP_ptr->Cdir_x = *(ulong *)&pP_ptr->Rot_x;
      pP_ptr->Cdir_z = pP_ptr->Rot_z;
      pP_ptr++;
    if (--j) {
      goto copy;
    }
  } else {
    pEm->Hokan_flg--;
  blend:
      *(ulong *)&pP_ptr->Cdir_x &= 0xfff0fff;
      pP_ptr->Cdir_z &= 0xfff;
      ck = pP_ptr->Rot_x - pP_ptr->Cdir_x + 0x800;
      ck1 = pP_ptr->Rot_y - pP_ptr->Cdir_y + 0x800;
      ck2 = pP_ptr->Rot_z - pP_ptr->Cdir_z + 0x800;
      if (ck > 0x1000) {
        pP_ptr->Rot_x += (ck & 0x8000) ? 0x1000 : -0x1000;
      }
      if (ck1 > 0x1000) {
        pP_ptr->Rot_y += (ck1 & 0x8000) ? 0x1000 : -0x1000;
      }
      if (ck2 > 0x1000) {
        pP_ptr->Rot_z += (ck2 & 0x8000) ? 0x1000 : -0x1000;
      }
      pP_ptr->Cdir_x = (pP_ptr->Cdir_x * Pos_y + pP_ptr->Rot_x * (0x1000 - Pos_y)) >> 12;
      pP_ptr->Cdir_y = (pP_ptr->Cdir_y * Pos_y + pP_ptr->Rot_y * (0x1000 - Pos_y)) >> 12;
      pP_ptr->Cdir_z = (pP_ptr->Cdir_z * Pos_y + pP_ptr->Rot_z * (0x1000 - Pos_y)) >> 12;
      pP_ptr++;
    if (--j) {
      goto blend;
    }
  }
  do {
    if (!(pP_ptr1->Be_flg & PARTS_NOROT)) {
      RotMatrix(&pP_ptr1->Cdir_x, pP_ptr1->M);
    }
    pP_ptr1++;
  } while (--i);
  if (++pEm->Move_cnt >= f_num) {
    pEm->Move_cnt = 0;
    return 1;
  }
  return 0;
}

ulong Joint_move_p(JOINT_P *pJp, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg) {
  ulong *data_ptr;
  PARTS_W *pP_ptr1;
  ulong i;
  ulong j;
  ulong hokan;
  long Pos_y;
  ulong ck;
  ulong ck1;
  ulong ck2;
  ulong f_num;
  ENEMY_WORK *pEm;
  ulong *pSeq_ptr;
  ulong k;
  ulong Jp_flg;
  PARTS_W *pP_ptr;

  pSeq_ptr = (ulong *)Seq_t_ptr + pJp->Move_no;
  f_num = SEQ_FRAMES(*pSeq_ptr);
  if (Late_flg & 0xffff0000) {
    pSeq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*pSeq_ptr) + (f_num - pJp->Move_cnt - 1) * 4);
  } else {
    pSeq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*pSeq_ptr) + pJp->Move_cnt * 4);
  }
  pEm = G.pEm;
  data_ptr = (ulong *)KAN_DATA(Kan_t_ptr);
  data_ptr += KAN_POSE_WORDS(Kan_t_ptr) * SEQ_POSE(*pSeq_ptr);
  Pos_y = ((short *)data_ptr)[0];
  Pos_y *= pEm->Parts0_pos_y;
  data_ptr += 3;
  hokan = pJp->Hokan_flg;
  k = pJp->P0_parts_no;
  Jp_flg = pJp->On_parts_flg;
  pP_ptr1 = pEm->pSin_parts_ptr;
  f_num = SEQ_FRAMES_AT(Seq_t_ptr, pJp->Move_no);
  pJp->P0_m.t[1] = Pos_y >> 12;
  j = KAN_JOINTS(Kan_t_ptr);
  Pos_y = Late_flg & 0xffff;
  i = j;
  pP_ptr = pP_ptr1;
  do {
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff) << 16 | (*data_ptr & 0xfff000) >> 12;
      pP_ptr->Rot_z = ((uchar *)data_ptr)[0] | (data_ptr[1] & 0xf) << 8;
    }
    if (k == 0) {
      *(ulong *)&pJp->P0_sv.vx = (*data_ptr & 0xfff) << 16 | (*data_ptr & 0xfff000) >> 12;
      pJp->P0_sv.vz = ((uchar *)data_ptr)[0] | (data_ptr[1] & 0xf) << 8;
      k = -1;
      RotMatrix(&pJp->P0_sv, &pJp->P0_m);
    }
    Jp_flg >>= 1;
    pP_ptr++;
    data_ptr++;
    if (--i == 0) {
      break;
    }
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff0) << 12 | (*data_ptr & 0xfff0000) >> 16;
      pP_ptr->Rot_z = *data_ptr >> 28 | ((uchar *)data_ptr)[7] << 4;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff00) << 8 | *data_ptr >> 20;
      pP_ptr->Rot_z = data_ptr[1] & 0xfff;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff000) << 4 | (*data_ptr >> 24 | (data_ptr[1] & 0xf) << 8);
      pP_ptr->Rot_z = (data_ptr[1] & 0xfff0) >> 4;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff0000) | (*data_ptr >> 28 | ((uchar *)data_ptr)[7] << 4);
      pP_ptr->Rot_z = (data_ptr[1] & 0xfff00) >> 8;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (*data_ptr >> 4 & 0xfff0000) | (data_ptr[1] & 0xfff);
      pP_ptr->Rot_z = (data_ptr[1] & 0xfff000) >> 12;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    data_ptr++;
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (data_ptr[-1] >> 8 & 0xfff0000) | (*data_ptr & 0xf) << 24 | (*data_ptr & 0xfff0) >> 4;
      pP_ptr->Rot_z = (*data_ptr & 0xfff0000) >> 16;
    }
    Jp_flg >>= 1;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    data_ptr++;
    if (Jp_flg & 1) {
      *(ulong *)&pP_ptr->Rot_x = (data_ptr[-1] >> 12 & 0xf0000) | (*data_ptr & 0xff) << 20 | (*data_ptr & 0xfff00) >> 8;
      pP_ptr->Rot_z = *data_ptr >> 20;
    }
    Jp_flg >>= 1;
    data_ptr++;
    pP_ptr++;
  } while (--i);
  Jp_flg = pJp->On_parts_flg;
  if (!hokan) {
    do {
      if (Jp_flg & 1) {
        *(ulong *)&pP_ptr1->Cdir_x = *(ulong *)&pP_ptr1->Rot_x;
        pP_ptr1->Cdir_z = pP_ptr1->Rot_z;
        RotMatrix(&pP_ptr1->Rot_x, pP_ptr1->M);
      }
      Jp_flg >>= 1;
      pP_ptr1++;
    } while (--j);
  } else {
    do {
      if (Jp_flg & 1) {
        *(ulong *)&pP_ptr1->Cdir_x &= 0xfff0fff;
        pP_ptr1->Cdir_z &= 0xfff;
        ck = pP_ptr1->Rot_x - pP_ptr1->Cdir_x + 0x800;
        ck1 = pP_ptr1->Rot_y - pP_ptr1->Cdir_y + 0x800;
        ck2 = pP_ptr1->Rot_z - pP_ptr1->Cdir_z + 0x800;
        if (ck > 0x1000) {
          pP_ptr1->Rot_x += (ck & 0x8000) ? 0x1000 : -0x1000;
        }
        if (ck1 > 0x1000) {
          pP_ptr1->Rot_y += (ck1 & 0x8000) ? 0x1000 : -0x1000;
        }
        if (ck2 > 0x1000) {
          pP_ptr1->Rot_z += (ck2 & 0x8000) ? 0x1000 : -0x1000;
        }
        pP_ptr1->Cdir_x = (pP_ptr1->Cdir_x * Pos_y + pP_ptr1->Rot_x * (0x1000 - Pos_y)) >> 12;
        pP_ptr1->Cdir_y = (pP_ptr1->Cdir_y * Pos_y + pP_ptr1->Rot_y * (0x1000 - Pos_y)) >> 12;
        pP_ptr1->Cdir_z = (pP_ptr1->Cdir_z * Pos_y + pP_ptr1->Rot_z * (0x1000 - Pos_y)) >> 12;
        RotMatrix(&pP_ptr1->Cdir_x, pP_ptr1->M);
      }
      Jp_flg >>= 1;
      pP_ptr1++;
      pJp->Hokan_flg--;
    } while (--j);
  }
  if (++pJp->Move_cnt >= f_num) {
    pJp->Move_cnt = 0;
    return 1;
  }
  return 0;
}

ulong Joint_move2(ENEMY_WORK *pEm, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg) {
  ulong *seq_ptr;
  ulong f_num;

  seq_ptr = (ulong *)Seq_t_ptr + pEm->Move_no;
  f_num = SEQ_FRAMES(*seq_ptr);
  if (Late_flg & 0xffff0000) {
    seq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*seq_ptr) + (f_num - pEm->Move_cnt - 1) * 4);
  } else {
    seq_ptr = (ulong *)(Seq_t_ptr + SEQ_OFS(*seq_ptr) + pEm->Move_cnt * 4);
  }
  pEm->pNow_seq = seq_ptr;
  return J_seq2(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

ulong J_seq2(ulong Kan_t_ptr, ulong Seq_t_ptr, ulong *pSeq_ptr, ulong Late_flg) {
  ulong *data_ptr;
  PARTS_W *pP_ptr1;
  PARTS_W *pP_ptr;
  ulong i;
  ulong j;
  ulong hokan;
  long Pos_y;
  long Per;
  ulong f_num;
  ENEMY_WORK *pEm;
  MATRIX M0;
  MATRIX M1;
  MATRIX M2[4];

  pEm = G.pEm;
  data_ptr = (ulong *)KAN_DATA(Kan_t_ptr);
  data_ptr += KAN_POSE_WORDS(Kan_t_ptr) * SEQ_POSE(*pSeq_ptr);
  Pos_y = ((short *)data_ptr)[0];
  Pos_y *= pEm->Parts0_pos_y;
  pP_ptr1 = pEm->pSin_parts_ptr;
  f_num = SEQ_FRAMES_AT(Seq_t_ptr, pEm->Move_no);
  pP_ptr1->Pos_x = ((short *)data_ptr)[1];
  pP_ptr1->Pos_y = Pos_y >> 12;
  pP_ptr1->Pos_z = ((short *)data_ptr)[3];
  hokan = pEm->Hokan_flg;
  j = KAN_JOINTS(Kan_t_ptr);
  if (hokan) {
    Pos_y = (Late_flg & 0xffff) * hokan;
    J_seq_old_pos.vx = pP_ptr1->Old_x;
    J_seq_old_pos.vy = pP_ptr1->Old_y;
    J_seq_old_pos.vz = pP_ptr1->Old_z;
    Per = 0x1000 - Pos_y;
    pP_ptr1->Pos_x = (pP_ptr1->Pos_x * Per + J_seq_old_pos.vx * Pos_y) >> 12;
    pP_ptr1->Pos_y = (pP_ptr1->Pos_y * Per + J_seq_old_pos.vy * Pos_y) >> 12;
    pP_ptr1->Pos_z = (pP_ptr1->Pos_z * Per + J_seq_old_pos.vz * Pos_y) >> 12;
  }
  data_ptr += 3;
  pP_ptr1->Old_x = pP_ptr1->Pos_x;
  pP_ptr1->Old_y = pP_ptr1->Pos_y;
  pP_ptr1->Old_z = pP_ptr1->Pos_z;
  i = j;
  pP_ptr = pP_ptr1;
  do {
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff) << 16 | (*data_ptr & 0xfff000) >> 12;
    pP_ptr->Rot_z = ((uchar *)data_ptr)[0] | (*++data_ptr & 0xf) << 8;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff0) << 12 | (*data_ptr & 0xfff0000) >> 16;
    pP_ptr->Rot_z = *data_ptr >> 28 | ((uchar *)++data_ptr)[3] << 4;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff00) << 8 | *data_ptr++ >> 20;
    pP_ptr->Rot_z = *data_ptr & 0xfff;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff000) << 4 | (*data_ptr >> 24 | (*++data_ptr & 0xf) << 8);
    pP_ptr->Rot_z = (*data_ptr & 0xfff0) >> 4;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr & 0xfff0000) | (*data_ptr >> 28 | ((uchar *)++data_ptr)[3] << 4);
    pP_ptr->Rot_z = (*data_ptr & 0xfff00) >> 8;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr >> 4 & 0xfff0000) | (*++data_ptr & 0xfff);
    pP_ptr->Rot_z = (*data_ptr & 0xfff000) >> 12;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr >> 8 & 0xfff0000) | (*++data_ptr & 0xf) << 24 | (*data_ptr & 0xfff0) >> 4;
    pP_ptr->Rot_z = (*data_ptr & 0xfff0000) >> 16;
    pP_ptr++;
    if (--i == 0) {
      break;
    }
    *(ulong *)&pP_ptr->Rot_x = (*data_ptr >> 12 & 0xfff0000) | (*++data_ptr & 0xff) << 20 | (*data_ptr & 0xfff00) >> 8;
    pP_ptr->Rot_z = *data_ptr++ >> 20;
    pP_ptr++;
  } while (--i);
  if (!hokan) {
    do {
      RotMatrix(&pP_ptr1->Rot_x, pP_ptr1->M);
      Matrix_norm_xz((MATRIX *)pP_ptr1->M, (MATRIX *)pP_ptr1->M);
      pP_ptr1++;
    } while (--j);
  } else {
    pEm->Hokan_flg--;
    do {
      *(long *)&M0.m[0][0] = *(long *)&pP_ptr1->M[0][0];
      *(long *)&M0.m[0][2] = *(long *)&pP_ptr1->M[0][2];
      *(long *)&M0.m[1][1] = *(long *)&pP_ptr1->M[1][1];
      *(long *)&M0.m[2][0] = *(long *)&pP_ptr1->M[2][0];
      *(long *)&M0.m[2][2] = *(long *)&pP_ptr1->M[2][2];
      RotMatrix(&pP_ptr1->Rot_x, &M1);
      HMatrix(&M0, &M1, (MATRIX *)pP_ptr1->M, 0xfff - Pos_y);
      pP_ptr1++;
    } while (--j);
  }
  if (++pEm->Move_cnt >= f_num) {
    pEm->Move_cnt = 0;
    return 1;
  }
  return 0;
}

long Joint_seq_step(ENEMY_WORK *pEm, ulong *pTbl) {
  ulong *p;
  ulong e;

  p = pTbl + pEm->Move_no;
  e = *p;
  p = (ulong *)((uchar *)pTbl + SEQ_OFS(e)) + pEm->Move_cnt;
  pEm->pNow_seq = p;
  if (SEQ_FRAMES(e) <= ++pEm->Move_cnt) {
    pEm->Move_cnt = 0;
    return 1;
  }
  return 0;
}
