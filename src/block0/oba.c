#include "common/common.h"

ulong Hit_flg_80139B90 BSS = {0};
long nOb1 BSS = {0};
long nOb2 BSS = {0};
uchar D_80139B9C[0x4] BSS = {0};
long nOb BSS = {0};
uchar D_80139BA4[0xC] BSS = {0};
ulong Oba_y_flg_old BSS = {0};
uchar D_80139BB4[0xC] BSS = {0};

ulong Oba_ck_hit(ENEMY_WORK *pEm1, ENEMY_WORK *pEm2) {
  long x;
  long z;
  long r;
  long r2;
  long h;
  long y;
  long hosei_x;
  long hosei_z;
  AT_DATA *pAtd1;
  AT_DATA *pAtd2;
  long At1_r;

  if ((pEm1->Be_flg | pEm2->Be_flg) & BE_NO_OBA) {
    return 0;
  }
  if (pEm1->Be_flg & pEm2->Be_flg & BE_GRAB) {
    return 0;
  }
  if (pEm2->Be_flg & BE_NO_PUSH) {
    return 0;
  }
  Hit_flg_80139B90 = 0;
  pAtd1 = pEm1->Atd;
  nOb1 = pEm1->nOba;
loop1:
  if (--nOb1 >= 0) {
    pAtd2 = pEm2->Atd;
    At1_r = pAtd1->At_w;
    nOb2 = pEm2->nOba;
  loop2:
    if (--nOb2 >= 0) {
      r = At1_r + pAtd2->At_w;
      x = pAtd2->X - pAtd1->X;
      if ((ulong)(x + r) <= (ulong)(r * 2)) {
        z = pAtd2->Z - pAtd1->Z;
        if ((ulong)(z + r) <= (ulong)(r * 2)) {
          r2 = SquareRoot0(x * x + z * z);
          r -= r2;
          if (r > 0) {
            h = pAtd2->At_h + pAtd1->At_h;
            y = pAtd2->Y - pAtd1->Y;
            if (-h < y && y < h) {
              r2++;
              hosei_x = x * r / r2;
              hosei_z = z * r / r2;
              y = pEm2->Old_y + pAtd2->Ofs_y - pAtd1->Y;
              if (y <= -h || y >= h) {
                if ((pEm2->Old_x < pEm1->Pos_x && pEm1->Pos_x < pEm2->Pos_x) ||
                    (pEm1->Pos_x < pEm2->Old_x && pEm2->Pos_x < pEm1->Pos_x)) {
                  hosei_x = -(x * r) / r2;
                  if (hosei_x > 0) {
                    hosei_x = At1_r * 2 - hosei_x;
                  } else {
                    hosei_x = -(At1_r * 2) - hosei_x;
                  }
                }
                if ((pEm2->Old_z < pEm1->Pos_z && pEm1->Pos_z < pEm2->Pos_z) ||
                    (pEm1->Pos_z < pEm2->Old_z && pEm2->Pos_z < pEm1->Pos_z)) {
                  hosei_z = -(z * r) / r2;
                  if (hosei_z > 0) {
                    hosei_z = At1_r * 2 - hosei_z;
                  } else {
                    hosei_z = -(At1_r * 2) - hosei_z;
                  }
                }
              }
              if (pEm1->Be_flg & BE_OBA_SOFT) {
                if (Abs(hosei_x) > 100) {
                  if (hosei_x < 0) {
                    hosei_x = -100;
                  } else {
                    hosei_z = 100;
                  }
                }
                if (Abs(hosei_z) > 100) {
                  if (hosei_z < 0) {
                    hosei_z = -100;
                  } else {
                    hosei_z = 100;
                  }
                }
              }
              Hit_flg_80139B90 = 1;
              pEm2->Pos_x += hosei_x;
              pEm2->Pos_z += hosei_z;
              pAtd2->X += hosei_x;
              pAtd2->Z += hosei_z;
              pEm2->At_em_no = pEm1->Work_no;
            }
          }
        }
      }
      pAtd2++;
      goto loop2;
    }
    pAtd1++;
    goto loop1;
  }
  return Hit_flg_80139B90;
}

ulong Em_hit_ck_cylinder(SVECTOR *pV, ulong R, ulong H) {
  ENEMY_WORK **ppEm;
  ENEMY_WORK *pEm;
  AT_DATA *pAtd;
  long x;
  long z;
  long r;
  long y;
  long h;
  GLOBAL *pG;

  pG = &G;
  for (ppEm = pG->pEnemy; ppEm != pG->ppEnemy_end; ppEm++) {
    pEm = *ppEm;
    if (!(pEm->Be_flg & BE_ACTIVE)) {
      continue;
    }
    if (pEm->Be_flg & BE_NO_OBA) {
      continue;
    }
    pAtd = pEm->Atd;
    nOb = pEm->nOba;
  loop:
    if (--nOb >= 0) {
      r = R + pAtd->At_w;
      x = pAtd->X - pV->vx;
      if ((ulong)(x + r) <= (ulong)(r * 2)) {
        z = pAtd->Z - pV->vz;
        if ((ulong)(z + r) <= (ulong)(r * 2)) {
          r -= SquareRoot0(x * x + z * z);
          if (r > 0) {
            h = pAtd->At_h + H;
            y = pAtd->Y - pV->vy;
            if (-h < y && y < h) {
              return 1;
            }
          }
        }
      }
      pAtd++;
      goto loop;
    }
  }
  return 0;
}

ulong Oba_ck_only(VECTOR *pV, ENEMY_WORK *pEm1, ENEMY_WORK *pEm2) {
  long x;
  long z;
  long r;
  long h;
  long y;
  AT_DATA *pA1;
  AT_DATA *pA2;

  if ((pEm1->Be_flg | pEm2->Be_flg) & BE_NO_OBA) {
    return 0;
  }
  if (pEm1->Be_flg & pEm2->Be_flg & BE_GRAB) {
    return 0;
  }
  pA1 = &pEm1->Atd[0];
  pA2 = &pEm2->Atd[0];
  r = pA1->At_w + pA2->At_w;
  x = pA2->X - (pV->vx + pA1->Atw_x);
  z = pA2->Z - (pV->vz + pA1->Atw_z);
  if ((ulong)(x + r) > (ulong)(r * 2)) {
    return 0;
  }
  if ((ulong)(z + r) > (ulong)(r * 2)) {
    return 0;
  }
  if (r - SquareRoot0(x * x + z * z) <= 0) {
    return 0;
  }
  h = pA2->At_h + pA1->At_h;
  y = pA2->Y - (pV->vy + pA1->Ofs_y);
  if (y <= -h || h <= y) {
    return 0;
  }
  return 1;
}

void Oba_set_ofs(ENEMY_WORK *pEm, VECTOR *pPos) {
  ulong nOba;
  AT_DATA *pAtd;
  SVECTOR ATsvec;
  VECTOR ATvec;
  MATRIX ATmp_m;

  nOba = pEm->nOba;
  pAtd = pEm->Atd;
  while (nOba) {
    ATsvec.vy = pEm->Cdir_y;
    ATsvec.vz = 0;
    ATsvec.vx = 0;
    RotMatrix(&ATsvec, &ATmp_m);
    if (pEm->Be_flg & BE_SUPER) {
      MulMatrix2(pEm->pSuper, &ATmp_m);
    }
    ATsvec.vx = pAtd->Ofs_x;
    ATsvec.vy = pAtd->Ofs_y;
    ATsvec.vz = pAtd->Ofs_z;
    ApplyMatrix(&ATmp_m, &ATsvec, &ATvec);
    pAtd->Atw_x = ATvec.vx;
    pAtd->Atw_z = ATvec.vz;
    pAtd->X = pPos->vx + ATvec.vx;
    pAtd->Y = pPos->vy + ATvec.vy;
    pAtd->Z = pPos->vz + ATvec.vz;
    pAtd++;
    nOba--;
  }
}

void Oba_ck_em(ENEMY_WORK *pEm) {
  ENEMY_WORK *pEm2;
  ENEMY_WORK **ppEm;

  Oba_set_ofs(pEm, (VECTOR *)&pEm->Pos_x);
  pEm->At_em_no = 0xff;
  for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
    pEm2 = *ppEm;
    if (pEm != pEm2 && pEm2->Be_flg & BE_ACTIVE) {
      Oba_ck_hit(pEm2, pEm);
    }
  }
}

void Oba_ck_em2(ENEMY_WORK *pEm) {
  ENEMY_WORK *pEm2;
  ENEMY_WORK **ppEm;
  ulong Set_bit;
  ulong Ck_bit;

  Oba_set_ofs(pEm, (VECTOR *)&pEm->Pos_x);
  Set_bit = 0x8000;
  pEm->At_em_no = 0xff;
  Ck_bit = 0;
  for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
    pEm2 = *ppEm;
    if (pEm != pEm2 && pEm2->Be_flg & BE_ACTIVE && Oba_ck_hit(pEm2, pEm)) {
      Ck_bit |= Set_bit;
    }
    Set_bit >>= 1;
  }
  pEm->At_em_flg = Ck_bit;
}

void Sca_ck_em(ENEMY_WORK *pEm, ulong Sc_id) {
  pEm->Sca_info = 0;
  if (!(pEm->Be_flg & BE_NO_SCA) && pEm->pOn_om == 0) {
    pEm->Be_flg &= ~BE_SCA_PUSHED;
    pEm->Sca_info = Sca_ck_hit((VECTOR *)pEm->Atd, pEm->Atd[0].W, 1 << pEm->nFloor, Sc_id | 0x1000000);
    pEm->pSca_hit_data = G.pSca_hit_data[0];
  }
  pEm->Sca_old_x = pEm->Atd[0].X;
  pEm->Sca_old_z = pEm->Atd[0].Z;
}

ulong Oma_ck_oba(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm, ulong Flg) {
  long Dx;
  long Dy;
  long Dz;
  long Wx;
  long Wy;
  long Wz;
  long Y_flg;
  long Y_flg_old;
  long Dold;
  long Bak;
  if (pEm->Be_flg & BE_NO_OMA) {
    return 0;
  }
  if (pOm->Be_flg & BE_NO_OBA) {
    return 0;
  }
  Wz = pEm->Atd[0].At_w;
  Wx = Wz + pOm->Atd[0].W;
  Wz += pOm->Atd[0].D;
  Dx = pOm->Atd[0].X - pEm->Atd[0].X;
  Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
  if ((ulong)(Dx + Wx) > (ulong)(Wx * 2)) {
    return 0;
  }
  if ((ulong)(Dz + Wz) > (ulong)(Wz * 2)) {
    return 0;
  }
  Dy = pOm->Atd[0].Y - pEm->Atd[0].Y;
  Wy = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
  Y_flg = (ulong)(Dy + Wy) < (ulong)(Wy * 2);
  if (!Y_flg) {
    return 0;
  }
  if (Flg == 2) {
    return 1;
  }
  pEm->At_obj_no = pOm - G.Ob_model;
  pOm->At_em_no = pEm->Work_no;
  Y_flg_old = pOm->Old_y2 - pEm->Old_y2;
  Oba_y_flg_old = (ulong)(Y_flg_old + Wy) < (ulong)(Wy * 2);
  if ((Oba_y_flg_old ^ Y_flg) & Y_flg) {
    if (Flg) {
      Bak = pEm->Atd[0].Y - pOm->Atd[0].Ofs_y + (Dy < 0 ? -Wy : Wy);
      pOm->Pos_y = Bak;
      pOm->Atd[0].Y = Bak + pOm->Atd[0].Ofs_y;
    } else {
      Bak = pOm->Atd[0].Y - pEm->Atd[0].Ofs_y + (Dy < 0 ? Wy + 1 : -Wy);
      pEm->Pos_y = Bak;
      pEm->Atd[0].Y = Bak + pEm->Atd[0].Ofs_y;
    }
    goto Ret;
  }
  Dy = pEm->Old_x2;
  Bak = pOm->Atd[0].X;
  Dold = Bak - Dy;
  if ((ulong)(Dold + Wx) > (ulong)(Wx * 2)) {
    Wx++;
    Dold = pEm->Atd[0].X - pEm->Old_x2;
    if (Flg) {
      Dold = pEm->Atd[0].X + (Dold < 0 ? -Wx : Wx) - Bak;
      Bak = Dold;
      pOm->Atd[0].X += Bak;
      pOm->Pos_x += Bak;
    } else {
      Dold = pOm->Atd[0].X + (Dold < 0 ? Wx : -Wx) - pEm->Atd[0].X;
      Bak = Dold;
      pEm->Atd[0].X += Bak;
      pEm->Pos_x += Bak;
    }
    return 1;
  }
  Dold = pOm->Atd[0].Z - pEm->Old_z2;
  if ((ulong)(Dold + Wz) > (ulong)(Wz * 2)) {
    Wz++;
    Dold = pEm->Atd[0].Z - pEm->Old_z2;
    if (Flg) {
      Dold = pEm->Atd[0].Z + (Dold < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
      Bak = Dold;
      pOm->Atd[0].Z += Bak;
      pOm->Pos_z += Bak;
    } else {
      Dold = pOm->Atd[0].Z + (Dold < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
      Bak = Dold;
      pEm->Atd[0].Z += Bak;
      pEm->Pos_z += Bak;
    }
    return 1;
  }
  if (Abs(Dx * Wz) > Abs(Dz * Wx)) {
    Wx++;
    if (Flg) {
      Dold = pEm->Atd[0].X + (Dx < 0 ? -Wx : Wx) - Bak;
      Bak = Dold;
      pOm->Atd[0].X += Bak;
      pOm->Pos_x += Bak;
    } else {
      Dold = pOm->Atd[0].X + (Dx < 0 ? Wx : -Wx) - pEm->Atd[0].X;
      Bak = Dold;
      pEm->Atd[0].X += Bak;
      pEm->Pos_x += Bak;
    }
  } else {
    Wz++;
    if (Flg) {
      Dold = pEm->Atd[0].Z + (Dz < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
      Bak = Dold;
      pOm->Atd[0].Z += Bak;
      pOm->Pos_z += Bak;
    } else {
      Dold = pOm->Atd[0].Z + (Dz < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
      Bak = Dold;
      pEm->Atd[0].Z += Bak;
      pEm->Pos_z += Bak;
    }
  }
Ret:
  return 1;
}

ulong Oma_ck_om(OBJ_MODEL_WORK *pOm, OBJ_MODEL_WORK *pOm2) {
  long o;
  long a;
  long b;
  long c;
  long d;
  long e;
  long f;
  long e2;
  long Flg;
  long Flg_old;
  long Bak;
  long q[2];

  if ((pOm->Be_flg | pOm2->Be_flg) & BE_NO_OMA) {
    return 0;
  }
  if (pOm->Be_flg & pOm2->Be_flg & BE_OM_GROUP) {
    return 0;
  }
  a = pOm2->Atd[0].X - pOm->Atd[0].X;
  b = pOm2->Atd[0].Z - pOm->Atd[0].Z;
  c = pOm->Atd[0].W + pOm2->Atd[0].W;
  d = pOm->Atd[0].D + pOm2->Atd[0].D;
  if ((ulong)(a + c) > (ulong)(c * 2)) {
    return 0;
  }
  if ((ulong)(b + d) > (ulong)(d * 2)) {
    return 0;
  }
  e = pOm2->Atd[0].Y - pOm->Atd[0].Y;
  f = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
  Flg = (ulong)(e + f) <= (ulong)(f * 2);
  if (!Flg) {
    return 0;
  }
  e2 = pOm2->Old_y + pOm2->Atd[0].Ofs_y - (pOm->Old_y + (o = pOm->Atd[0].Ofs_y));
  Flg_old = (ulong)(e2 + f) <= (ulong)(f * 2);
  if ((Flg_old ^ Flg) & Flg) {
    Flg_old = pOm->Pos_y + o - pOm2->Atd[0].Ofs_y;
    if (e < 0) {
      Flg_old--;
      Flg_old -= f;
    } else {
      Flg_old++;
      Flg_old += f;
    }
    pOm2->Pos_y = Flg_old;
  } else if (Abs(a * d) > Abs(b * c)) {
    Bak = pOm2->Pos_x;
    Flg_old = pOm->Pos_x;
    if (a < 0) {
      Flg_old--;
      e2 = Flg_old - c;
    } else {
      Flg_old++;
      e2 = Flg_old + c;
    }
    pOm2->Pos_x = e2;
    pOm2->Atd[0].X += e2 - Bak;
  } else {
    Bak = pOm2->Pos_z;
    Flg_old = pOm->Pos_z;
    if (b < 0) {
      Flg_old--;
      e2 = Flg_old - d;
    } else {
      Flg_old++;
      e2 = Flg_old + d;
    }
    pOm2->Pos_z = e2;
    pOm2->Atd[0].Z += e2 - Bak;
  }
  return 1;
}
