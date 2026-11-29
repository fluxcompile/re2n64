#include "common/common.h"

typedef struct {
  short Cx;
  short Cz;
  ulong Num;
  long Ceiling;
  ulong Dummy;
} SCA_HEAD;
extern ulong (*Sca_rtn_tbl[])(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
extern SCA_DATA *pStairs;

ushort Sca_get_pos_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd, long *pX, long *pZ);

static const SVECTOR Get_axis_Sv = {0, -32767, 0, 0};
static const SVECTOR Get_axis2_Sv = {0, 0x7fff, 0, 0};
static const SVECTOR Sca_get_pos_super_Sv = {0, -100, 0, 0};

ulong Sca_hit_curve(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_hishi(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_naname_a(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_naname_b(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_naname_c(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_naname_d(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ulong Sca_hit_slope(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong (*Sca_rtn_tbl[14])(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) = {
  Sca_hit_box, Sca_hit_naname_a, Sca_hit_naname_b, Sca_hit_naname_c, Sca_hit_naname_d, Sca_hit_hishi, Sca_hit_circle,
  Sca_hit_koban_x, Sca_hit_koban_z, Sca_hit_box, Sca_hit_box, Sca_hit_slope, Sca_hit_box, Sca_hit_curve
};
uchar Sca_no_ck_tbl[16] = {0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0};
long Ceiling = 0;
long Ground_in_flg = 0;
long Ground_in_pos = 0;
long Ceiling_in_pos = 0;
short Hit_flg_80139E30[2] BSS = {0};
SCA_DATA **pSca_data BSS = {0};
long Old_x BSS = {0};
long Old_z BSS = {0};
short Hit_flg_80139E40 BSS = {0};
short Gnd_y BSS = {0};
long In_flg BSS = {0};
uchar D_80139E48[0x8] BSS = {0};
SCA_DATA Tmp_Scd BSS = {0};

ulong Sca_get_area(long X, long Z, long Sx, long Sz) {
  ulong Fbit;

  Fbit = 1 << ((ulong)(X - Sx) >> 31);
  return Fbit << ((ulong)(Z - Sz) >> 30 & 2);
}

ulong Sca_ck_hit(VECTOR *pPos, long R, ulong Floor, ulong Flg) {
  SCA_DATA *pT_xz;
  SCA_DATA *pT_xz_end;
  ENEMY_WORK *pEm;
  ulong Att;
  ulong Area;
  long Pos_x;
  long Pos_z;
  GLOBAL *pG;
  short sc_dirY;
  long Dif;
  ushort W;
  ushort D;
  long a;

  pG = &G;
  pSca_data = pG->pSca_hit_data;
  *pSca_data = 0;
  pT_xz = pG->pRoom->pSca;
  pEm = pG->pEm;
  Att = Flg & 0xffff;
  Flg >>= 16;
  Pos_x = pPos->vx;
  Pos_z = pPos->vz;
  pT_xz_end = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
  Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
  Pos_x += R;
  Pos_z += R;
  Hit_flg_80139E30[0] = 0;
next:
  if (++pT_xz != pT_xz_end) {
  loop:
    if (!(pT_xz->Type & Area)) {
      goto next;
    }
    if (R & 1) {
      a = ratan2(pT_xz->Z + (pT_xz->D >> 1) - Pos_z, pT_xz->X + (pT_xz->W >> 1) - Pos_x) - (ushort)pEm->Cdir_y;
      Dif = a & 0xfff;
      sc_dirY = Dif;
      if ((Dif & 0xc00) == 0xc00) {
        sc_dirY = 0x1000 - Dif;
      } else if (Dif & 0x800) {
        sc_dirY = Dif - 0x800;
      } else if (Dif & 0x400) {
        sc_dirY = 0x800 - Dif;
      }
      D = pEm->Atd[0].D;
      W = pEm->Atd[0].W;
      if ((D | ((ulong)D >> 31 >> 1)) < (W | ((ulong)W >> 31 >> 1))) {
        R = D + ((W - D) * rcos(sc_dirY) >> 12);
      } else {
        R = W + ((D - W) * rsin(sc_dirY) >> 12);
      }
      Pos_x = pPos->vx + R;
      Pos_z = pPos->vz + R;
    }
    if ((ulong)(Pos_x - pT_xz->X) >= pT_xz->W + R * 2) {
      goto next;
    }
    if ((ulong)(Pos_z - pT_xz->Z) >= pT_xz->D + R * 2) {
      goto next;
    }
    if (!(pT_xz->Id & Att) || (pT_xz->Id & Flg)) {
      goto next;
    }
    if (!(pT_xz->Floor & Floor)) {
      goto next;
    }
    *pSca_data = pT_xz;
    pSca_data++;
    *pSca_data = 0;
    if (Flg) {
      Old_x = pEm->Atd[0].X;
      Old_z = pEm->Atd[0].Z;
      if ((*Sca_rtn_tbl[pT_xz->Id & 0xf])(pEm, R, pT_xz)) {
        Dif = pEm->Atd[0].X - Old_x;
        Pos_x += Dif;
        a = pEm->Pos_x;
        pEm->Pos_x = a + Dif;
        W = pEm->Base_pos_x;
        pEm->Base_pos_x = W + Dif;
        Dif = pEm->Atd[0].Z - Old_z;
        Pos_z += Dif;
        Hit_flg_80139E30[0] |= 1;
        pEm->Pos_z += Dif;
        pEm->Base_pos_z += Dif;
        if (Dif) {
          pEm->Be_flg |= BE_SCA_PUSHED;
        }
      }
      goto next;
    }
    switch (pT_xz->Id & 0xf) {
      case 0:
      case 7:
      case 8:
        Hit_flg_80139E30[0] |= 1;
        goto next;
      case 1:
        Hit_flg_80139E30[0] |= Sca_ck_naname_a((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 2:
        Hit_flg_80139E30[0] |= Sca_ck_naname_b((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 3:
        Hit_flg_80139E30[0] |= Sca_ck_naname_c((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 4:
        Hit_flg_80139E30[0] |= Sca_ck_naname_d((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 5:
        Hit_flg_80139E30[0] |= Sca_ck_hishi((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 6:
        Hit_flg_80139E30[0] |= Sca_ck_circle((VECTOR *)&pEm->Atd[0].X, R, pT_xz);
        goto next;
      case 9:
        Hit_flg_80139E30[0] |= 3;
        goto next;
      case 10:
        Hit_flg_80139E30[0] |= 4;
        goto next;
      case 11:
        Hit_flg_80139E30[0] |= 8;
        goto next;
      case 12:
        Hit_flg_80139E30[0] |= 0x10;
        pStairs = pT_xz;
      default:
        break;
    }
    if (++pT_xz != pT_xz_end) {
      goto loop;
    }
  }
  return Hit_flg_80139E30[0];
}

ulong Sca_ck_hit_om(OBJ_MODEL_WORK *pOm, ulong Att, ulong Flg) {
  OBJ_MODEL_WORK *p;
  SCA_DATA *pT_xz;
  SCA_DATA *pT_xz_end;
  long Rx;
  long Rz;
  ulong Floor;
  ushort Area;
  long Pos_x;
  long Pos_z;

  p = pOm;
  if (p->Be_flg & BE_NO_SCA) {
    return 0;
  }
  Pos_x = p->Pos_x + p->Atd[0].Atw_x;
  Pos_z = p->Pos_z + p->Atd[0].Atw_z;
  pT_xz = G.pRoom->pSca;
  pT_xz_end = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
  Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
  Rx = p->Atd[0].W;
  Rz = p->Atd[0].D;
  Pos_x += Rx;
  Pos_z += Rz;
  Rx *= 2;
  Rz *= 2;
  Floor = 1 << p->nFloor;
  Hit_flg_80139E40 = 0;
loop2:
  if (++pT_xz != pT_xz_end) {
  loop:
    if (!(pT_xz->Type & Area)) {
      goto loop2;
    }
    if ((ulong)(Pos_x - pT_xz->X) >= pT_xz->W + Rx) {
      goto loop2;
    }
    if ((ulong)(Pos_z - pT_xz->Z) >= pT_xz->D + Rz) {
      goto loop2;
    }
    Att = pT_xz->Id;
    if (!(Att & 0x4000) || (Att & Flg)) {
      goto loop2;
    }
    if (!(pT_xz->Floor & Floor)) {
      goto loop2;
    }
    if ((pT_xz->Id & 0xf) != 10) {
      if (Flg) {
        Sca_hit_box((ENEMY_WORK *)p, Rz >> 1, pT_xz);
        Pos_x = p->Pos_x + p->Atd[0].Atw_x + (Rx >> 1);
        Pos_z = p->Pos_z + p->Atd[0].Atw_z + (Rz >> 1);
      }
      Hit_flg_80139E40 |= 1;
    } else {
      Hit_flg_80139E40 |= 4;
    }
    if (++pT_xz != pT_xz_end) {
      goto loop;
    }
  }
  return Hit_flg_80139E40;
}

ulong Sca_hit_box2(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long Tmp_x;
  long Tmp_z;
  long Tmp;

  Tmp_x = pT_xz->W + pT_xz->X + pEm->Atd[0].W - pEm->Atd[0].X + 1;
  Tmp = pT_xz->X - pEm->Atd[0].W - pEm->Atd[0].X - 1;
  if (-Tmp < Tmp_x) {
    Tmp_x = Tmp;
  }
  Tmp_z = pT_xz->D + pT_xz->Z + R - pEm->Atd[0].Z + 1;
  Tmp = pT_xz->Z - R - pEm->Atd[0].Z - 1;
  if (-Tmp < Tmp_z) {
    Tmp_z = Tmp;
  }
  return Sca_hosei_box(pEm, (SVECTOR *)&pEm->Sca_old_x, Tmp_x, Tmp_z);
}

ulong Sca_hit_box(ENEMY_WORK *pEm, long R, SCA_DATA *pScd) {
  long Dx;
  long Dz;
  long Wx;
  long Wz;
  long Cx;
  long Cz;
  ulong Old_flg;
  long Dold;

  Wx = pEm->Atd[0].W * 2 + pScd->W;
  Wz = pEm->Atd[0].D * 2 + pScd->D;
  Dx = pEm->Sca_old_x + pEm->Atd[0].W - pScd->X;
  Old_flg = ((ulong)Dx >= (ulong)Wx) << 1;
  Dz = pEm->Sca_old_z + pEm->Atd[0].D - pScd->Z;
  Old_flg |= (ulong)Dz >= (ulong)Wz;
  if (Dx == -1 || Dx == Wx + 1) {
    Old_flg = 2;
  }
  if (Dz == -1 || Dz == pScd->D + pEm->Atd[0].D * 2 + 1) {
    Old_flg = 1;
  }
  if (!Old_flg) {
    return Sca_hit_box2(pEm, R, pScd);
  }
  if (Old_flg & 2) {
    Dold = pEm->Atd[0].X - pEm->Sca_old_x;
    Cx = pScd->X + (pScd->W >> 1);
    Wx = pEm->Atd[0].W + (pScd->W >> 1) + 1;
    if (Dold >= 0) {
      pEm->Atd[0].X = Cx - Wx;
    } else {
      pEm->Atd[0].X = Cx + Wx;
    }
  }
  if (Old_flg & 1) {
    Dold = pEm->Atd[0].Z - pEm->Sca_old_z;
    Cz = pScd->Z + (pScd->D >> 1);
    Wz = pEm->Atd[0].D + (pScd->D >> 1) + 1;
    if (Dold >= 0) {
      pEm->Atd[0].Z = Cz - Wz;
    } else {
      pEm->Atd[0].Z = Cz + Wz;
    }
  }
  return 1;
}

ulong Sca_hosei_box(ENEMY_WORK *pEm, SVECTOR *pOld, long X, long Z) {
  ulong Pm;

  Pm = (ulong)(X ^ (pEm->Atd[0].X - pEm->Sca_old_x)) >> 31;
  Pm |= (ulong)(Z ^ (pEm->Atd[0].Z - pEm->Sca_old_z)) >> 30 & 2;
  switch (Pm) {
    case 1:
      if (Abs(X) <= 400) {
        pEm->Atd[0].X += X;
        return 1;
      }
      goto Both;
    case 2:
      if (Abs(Z) <= 400) {
        pEm->Atd[0].Z += Z;
        return 1;
      }
    case 3:
    Both:
      if (Abs(X) < Abs(Z)) {
        if (Abs(X) > 800) {
          break;
        }
        pEm->Atd[0].X += X;
      } else {
        if (Abs(Z) > 800) {
          break;
        }
        pEm->Atd[0].Z += Z;
      }
      return 1;
    default:
      if (Abs(X) < Abs(Z)) {
        pEm->Atd[0].X += X;
      } else {
        pEm->Atd[0].Z += Z;
      }
      return 1;
  }
  pEm->Atd[0].X = pEm->Sca_old_x;
  pEm->Atd[0].Z = pEm->Sca_old_z;
  return 1;
}

ulong Sca_hit_naname_a(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long ZZ;
  long X1;
  long X0;
  long Y1;
  long Y0;
  long Tmp;
  long Pos_x;
  long Pos_z;
  long Dx;
  long Dz;

  Pos_x = pEm->Atd[0].X;
  ZZ = (-(R * 2) - pT_xz->D) * (Pos_x - (pT_xz->X - R));
  Pos_z = pEm->Atd[0].Z;
  if (ZZ / (pT_xz->W + R * 2) < Pos_z - (pT_xz->D + pT_xz->Z)) {
    X0 = pT_xz->X / 18;
    Y0 = (pT_xz->D + pT_xz->Z) / 18;
    X1 = (pT_xz->W + pT_xz->X) / 18;
    Y1 = pT_xz->Z / 18;
    if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 < 0) {
      if ((ulong)(Pos_x - pT_xz->X) < pT_xz->W + R && (ulong)(Pos_z - pT_xz->Z) < pT_xz->D + R) {
        return Sca_hit_box(pEm, R, pT_xz);
      }
    } else {
      ZZ = Pos_z - (pT_xz->D + pT_xz->Z) - ZZ / (pT_xz->W + R * 2);
      Tmp = (pT_xz->W + R) * ZZ / (pT_xz->D + R);
      Dx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
      Dz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
      if (Abs(Dx) <= 400 && Abs(Dz) <= 400) {
        pEm->Atd[0].X = Pos_x - Dx;
        pEm->Atd[0].Z -= Dz;
        if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) >= 0) {
          return 1;
        }
      }
      pEm->Atd[0].X = pEm->Sca_old_x;
      pEm->Atd[0].Z = pEm->Sca_old_z;
      return 1;
    }
    return 1;
  }
  return 0;
}

ulong Sca_ck_naname_a(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  return (pPos->vx - (pT_xz->X - R)) * (-(long)pT_xz->D - R * 2) / (pT_xz->W + R * 2)
         < pPos->vz - (pT_xz->Z + pT_xz->D + R);
}

ulong Sca_hit_naname_b(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long ZZ;
  long X1;
  long X0;
  long Y1;
  long Y0;
  long Tmp;
  long Pos_x;
  long Pos_z;
  long Dx;
  long Dz;

  Pos_x = pEm->Atd[0].X;
  ZZ = ((short)(pT_xz->D + pT_xz->Z) - (pT_xz->Z - R)) * (Pos_x - pT_xz->X);
  Pos_z = pEm->Atd[0].Z;
  if (ZZ / ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X) < Pos_z - (pT_xz->Z - R)) {
    X0 = pT_xz->X / 18;
    Y0 = pT_xz->Z / 18;
    X1 = (short)(pT_xz->W + pT_xz->X) / 18;
    Y1 = (short)(pT_xz->D + pT_xz->Z) / 18;
    if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 < 0) {
      if ((ulong)(Pos_x - (pT_xz->X - R)) < pT_xz->W + R && (ulong)(Pos_z - pT_xz->Z) < pT_xz->D + R) {
        return Sca_hit_box(pEm, R, pT_xz);
      }
    } else {
      ZZ = Pos_z - (pT_xz->Z - R) - ZZ / ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X);
      Tmp = ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X) * ZZ / ((short)(pT_xz->D + pT_xz->Z) - (pT_xz->Z - R));
      Dx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
      Dz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
      if (Abs(Dx) <= 400 && Abs(Dz) <= 400) {
        pEm->Atd[0].X = Pos_x + Dx;
        pEm->Atd[0].Z -= Dz;
        if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) >= 0) {
          return 1;
        }
      }
      pEm->Atd[0].X = pEm->Sca_old_x;
      pEm->Atd[0].Z = pEm->Sca_old_z;
      return 1;
    }
    return 1;
  }
  return 0;
}

ulong Sca_ck_naname_b(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  return (pPos->vx - (pT_xz->X + pT_xz->W + R)) * -(pT_xz->D + R * 2) / -(pT_xz->W + R * 2)
         < pPos->vz - (pT_xz->Z + pT_xz->D + R);
}

ulong Sca_hit_naname_c(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long ZZ;
  long X1;
  long X0;
  long Y1;
  long Y0;
  long Tmp;
  long Pos_x;
  long Pos_z;
  long Dx;
  long Dz;

  Pos_x = pEm->Atd[0].X;
  ZZ = ((short)(pT_xz->D + pT_xz->Z) + R - pT_xz->Z) * (Pos_x - (pT_xz->X - R));
  Pos_z = pEm->Atd[0].Z;
  if (Pos_z - pT_xz->Z < ZZ / ((short)(pT_xz->W + pT_xz->X) - (pT_xz->X - R))) {
    X0 = pT_xz->X / 18;
    Y0 = pT_xz->Z / 18;
    X1 = (short)(pT_xz->W + pT_xz->X) / 18;
    Y1 = (short)(pT_xz->D + pT_xz->Z) / 18;
    if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 > 0) {
      if ((ulong)(Pos_x - pT_xz->X) < pT_xz->W + R && (ulong)(Pos_z - (pT_xz->Z - R)) < pT_xz->D + R) {
        return Sca_hit_box(pEm, R, pT_xz);
      }
    } else {
      ZZ = Pos_z - pT_xz->Z - ZZ / ((short)(pT_xz->W + pT_xz->X) - (pT_xz->X - R));
      Tmp = ((short)(pT_xz->W + pT_xz->X) - (pT_xz->X - R)) * ZZ / ((short)(pT_xz->D + pT_xz->Z) + R - pT_xz->Z);
      Dx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
      Dz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
      if (Abs(Dx) <= 400 && Abs(Dz) <= 400) {
        pEm->Atd[0].X = Pos_x + Dx;
        pEm->Atd[0].Z -= Dz;
        if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) <= 0) {
          return 1;
        }
      }
      pEm->Atd[0].X = pEm->Sca_old_x;
      pEm->Atd[0].Z = pEm->Sca_old_z;
      return 1;
    }
    return 1;
  }
  return 0;
}

ulong Sca_ck_naname_c(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  return pPos->vz - (pT_xz->Z - R) < (pPos->vx - (pT_xz->X - R)) * (pT_xz->D + R * 2) / (pT_xz->W + R * 2);
}

ulong Sca_hit_naname_d(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long ZZ;
  long X1;
  long X0;
  long Y1;
  long Y0;
  long Tmp;
  long Pos_x;
  long Pos_z;
  long Dx;
  long Dz;
  short Zd;

  Zd = pT_xz->D + pT_xz->Z;
  Pos_x = pEm->Atd[0].X;
  ZZ = (pT_xz->Z - (Zd + R)) * (Pos_x - pT_xz->X);
  Pos_z = pEm->Atd[0].Z;
  if (Pos_z - (Zd + R) < ZZ / ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X)) {
    X0 = pT_xz->X / 18;
    Y0 = Zd / 18;
    X1 = (short)(pT_xz->W + pT_xz->X) / 18;
    Y1 = pT_xz->Z / 18;
    if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 > 0) {
      if ((ulong)(Pos_x - (pT_xz->X - R)) < pT_xz->W + R && (ulong)(Pos_z - (pT_xz->Z - R)) < pT_xz->D + R) {
        return Sca_hit_box(pEm, R, pT_xz);
      }
    } else {
      ZZ = Pos_z - (Zd + R) - ZZ / ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X);
      Tmp = ((short)(pT_xz->W + pT_xz->X) + R - pT_xz->X) * ZZ / (Zd + R - pT_xz->Z);
      Dx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
      Dz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
      if (Abs(Dx) <= 400 && Abs(Dz) <= 400) {
        pEm->Atd[0].X = Pos_x - Dx;
        pEm->Atd[0].Z -= Dz;
        if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) <= 0) {
          return 1;
        }
      }
      pEm->Atd[0].X = pEm->Sca_old_x;
      pEm->Atd[0].Z = pEm->Sca_old_z;
      return 1;
    }
    return 1;
  }
  return 0;
}

ulong Sca_ck_naname_d(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  return pPos->vz - (pT_xz->Z - R) <
      (pPos->vx - (pT_xz->X + pT_xz->W + R)) * (-(long)pT_xz->D - R * 2) / (pT_xz->W + R * 2);
}

ulong Sca_hit_hishi(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long ZZ;
  long XX;
  long Tmp_x;
  long Tmp_z;
  long X1;
  long X0;
  long Y1;
  long Y0;
  short Xw;
  short Zd;
  short Cx;
  short Cz;
  long Tmp;

  Xw = pT_xz->W + pT_xz->X;
  Zd = pT_xz->D + pT_xz->Z;
  Cx = pT_xz->X + (pT_xz->W >> 1);
  Cz = pT_xz->Z + (pT_xz->D >> 1);
  Tmp = (ulong)(pEm->Atd[0].Z - Cz) >> 30 & 2 | (ulong)(pEm->Atd[0].X - Cx) >> 31;
  switch (Tmp) {
    case 0:
      ZZ = (Cz - (Zd + R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);
      ZZ /= Xw + R - Cx;
      if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Zd + R) >= ZZ) {
        goto Ret0;
      }
      ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Zd + R) - ZZ;
      XX = (Xw + R - Cx) * ZZ / (Zd + R - Cz);
      Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
      Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
      if (Abs(Tmp_x) <= 400 && Abs(Tmp_z) <= 400) {
        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;
        X0 = (short)(Cx / 18);
        Y0 = (short)(Zd / 18);
        X1 = (short)(Xw / 18);
        Y1 = (short)(Cz / 18);
        if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
            ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) <= 0) {
          return 1;
        }
      }
      break;
    case 1:
      ZZ = (Zd + R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));
      ZZ /= Cx - (pT_xz->X - R);
      if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz >= ZZ) {
        goto Ret0;
      }
      ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
      XX = (Cx - (pT_xz->X - R)) * ZZ / (Zd + R - Cz);
      Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
      Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
      if (Abs(Tmp_x) <= 400 && Abs(Tmp_z) <= 400) {
        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;
        X0 = (short)(pT_xz->X / 18);
        Y0 = (short)(Cz / 18);
        X1 = (short)(Cx / 18);
        Y1 = (short)(Zd / 18);
        if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
            ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) <= 0) {
          return 1;
        }
      }
      break;
    case 2:
      ZZ = (Cz - (pT_xz->Z - R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);
      ZZ /= Xw + R - Cx;
      if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R)) {
        goto Ret0;
      }
      ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R) - ZZ;
      XX = (Xw + R - Cx) * ZZ / (Cz - (pT_xz->Z - R));
      Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
      Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
      if (Abs(Tmp_x) <= 400 && Abs(Tmp_z) <= 400) {
        pEm->Atd[0].X += Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;
        X0 = (short)(Cx / 18);
        Y0 = (short)(pT_xz->Z / 18);
        X1 = (short)(Xw / 18);
        Y1 = (short)(Cz / 18);
        if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
            ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) >= 0) {
          return 1;
        }
      }
      break;
    case 3:
      ZZ = (pT_xz->Z - R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));
      ZZ /= Cx - (pT_xz->X - R);
      if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz) {
        goto Ret0;
      }
      ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
      XX = (Cx - (pT_xz->X - R)) * ZZ / (Cz - (pT_xz->Z - R));
      Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
      Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
      if (Abs(Tmp_x) <= 400 && Abs(Tmp_z) <= 400) {
        pEm->Atd[0].X -= Tmp_x;
        pEm->Atd[0].Z -= Tmp_z;
        X0 = (short)(pT_xz->X / 18);
        Y0 = (short)(Cz / 18);
        X1 = (short)(Cx / 18);
        Y1 = (short)(pT_xz->Z / 18);
        if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) -
            ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) >= 0) {
          return 1;
        }
      }
      break;
  }
  pEm->Atd[0].X = pEm->Sca_old_x;
  pEm->Atd[0].Z = pEm->Sca_old_z;
  return 1;
Ret0:
  return 0;
}

ulong Sca_ck_hishi(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  long ZZ;
  short Xw;
  short Zd;
  short Cx;
  short Cz;
  long Id;

  Xw = pT_xz->W + pT_xz->X;
  Zd = pT_xz->D + pT_xz->Z;
  Cx = pT_xz->X + (pT_xz->W >> 1);
  Cz = pT_xz->Z + (pT_xz->D >> 1);
  Id = (ulong)(pPos->vz - Cz) >> 30 & 2 | (ulong)(pPos->vx - Cx) >> 31;
  switch (Id) {
    case 0:
      ZZ = (Cz - (Zd + R)) * (pPos->vx - Cx);
      ZZ /= Xw + R - Cx;
      if (pPos->vz - (Zd + R) < ZZ) {
        return 1;
      }
      break;
    case 1:
      ZZ = (Zd + R - Cz) * (pPos->vx - (pT_xz->X - R));
      ZZ /= Cx - (pT_xz->X - R);
      if (pPos->vz - Cz < ZZ) {
        return 1;
      }
      break;
    case 2:
      ZZ = (Cz - (pT_xz->Z - R)) * (pPos->vx - Cx);
      ZZ /= Xw + R - Cx;
      if (ZZ < pPos->vz - (pT_xz->Z - R)) {
        return 1;
      }
      break;
    case 3:
      ZZ = (pT_xz->Z - R - Cz) * (pPos->vx - (pT_xz->X - R));
      ZZ /= Cx - (pT_xz->X - R);
      if (ZZ < pPos->vz - Cz) {
        return 1;
      }
      break;
  }
  return 0;
}

ulong Sca_hit_circle(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long x;
  long z;
  long r;
  long r1;
  long r2;

  r1 = pT_xz->W >> 1;
  x = pEm->Atd[0].X - (pT_xz->X + r1);
  z = pEm->Atd[0].Z - (pT_xz->Z + r1);
  r = r1 + R;
  r2 = SquareRoot0(x * x + z * z);
  r -= r2;
  if (r <= 0) {
    return 0;
  }
  pEm->Atd[0].X += (x + 8) * r / r2;
  pEm->Atd[0].Z += (z + 8) * r / r2;
  return 1;
}

ulong Sca_ck_circle(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  long x;
  long z;
  long r;
  long r1;

  r = pT_xz->W >> 1;
  x = pPos->vx - (pT_xz->X + r);
  z = pPos->vz - (pT_xz->Z + r);
  r1 = r + R;
  return r1 - SquareRoot0(x * x + z * z) > 0;
}

ulong Sca_hit_koban_x(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  ulong Id;

  Id = (ulong)(pEm->Atd[0].X - (short)(pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30 & 2;
  Id |= (ulong)(pEm->Atd[0].X - (short)(pT_xz->X + (pT_xz->D >> 1))) >> 31;
  switch (Id) {
    case 0:
      Tmp_Scd.W = pT_xz->D;
      Tmp_Scd.X = pT_xz->W + pT_xz->X - pT_xz->D;
      Tmp_Scd.D = pT_xz->D;
      Tmp_Scd.Z = pT_xz->Z;
      Sca_hit_circle(pEm, R, &Tmp_Scd);
      break;
    case 2:
      Sca_hit_box(pEm, R, pT_xz);
      break;
    case 3:
      Tmp_Scd.W = pT_xz->D;
      Tmp_Scd.X = pT_xz->X;
      Tmp_Scd.D = pT_xz->D;
      Tmp_Scd.Z = pT_xz->Z;
      Sca_hit_circle(pEm, R, &Tmp_Scd);
      break;
  }
}

ulong Sca_ck_koban_x(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  ulong Id;

  Id = (ulong)(pPos->vx - (short)(pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30 & 2;
  Id |= (ulong)(pPos->vx - (short)(pT_xz->X + (pT_xz->D >> 1))) >> 31;
  switch (Id) {
    case 0:
      Tmp_Scd.W = pT_xz->D;
      Tmp_Scd.X = pT_xz->W + pT_xz->X - pT_xz->D;
      Tmp_Scd.D = pT_xz->D;
      Tmp_Scd.Z = pT_xz->Z;
      return Sca_ck_circle(pPos, R, &Tmp_Scd);
    case 2:
      return 1;
    case 3:
      Tmp_Scd.W = pT_xz->D;
      Tmp_Scd.X = pT_xz->X;
      Tmp_Scd.D = pT_xz->D;
      Tmp_Scd.Z = pT_xz->Z;
      return Sca_ck_circle(pPos, R, &Tmp_Scd);
  }
}

ulong Sca_hit_koban_z(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  ulong Id;

  Id = (ulong)(pEm->Atd[0].Z - (short)(pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30 & 2;
  Id |= (ulong)(pEm->Atd[0].Z - (short)(pT_xz->Z + (pT_xz->W >> 1))) >> 31;
  switch (Id) {
    case 0:
      Tmp_Scd.D = pT_xz->W;
      Tmp_Scd.Z = pT_xz->D + pT_xz->Z - pT_xz->W;
      Tmp_Scd.W = pT_xz->W;
      Tmp_Scd.X = pT_xz->X;
      Sca_hit_circle(pEm, R, &Tmp_Scd);
      break;
    case 2:
      Sca_hit_box(pEm, R, pT_xz);
      break;
    case 3:
      Tmp_Scd.D = pT_xz->W;
      Tmp_Scd.Z = pT_xz->Z;
      Tmp_Scd.W = pT_xz->W;
      Tmp_Scd.X = pT_xz->X;
      Sca_hit_circle(pEm, R, &Tmp_Scd);
      break;
  }
}

ulong Sca_ck_koban_z(VECTOR *pPos, long R, SCA_DATA *pT_xz) {
  ulong Id;

  Id = (ulong)(pPos->vz - (short)(pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30 & 2;
  Id |= (ulong)(pPos->vz - (short)(pT_xz->Z + (pT_xz->W >> 1))) >> 31;
  switch (Id) {
    case 0:
      Tmp_Scd.D = pT_xz->W;
      Tmp_Scd.Z = pT_xz->D + pT_xz->Z - pT_xz->W;
      Tmp_Scd.W = pT_xz->W;
      Tmp_Scd.X = pT_xz->X;
      return Sca_ck_circle(pPos, R, &Tmp_Scd);
    case 2:
      return 1;
    case 3:
      Tmp_Scd.D = pT_xz->W;
      Tmp_Scd.Z = pT_xz->Z;
      Tmp_Scd.W = pT_xz->W;
      Tmp_Scd.X = pT_xz->X;
      return Sca_ck_circle(pPos, R, &Tmp_Scd);
  }
}

ulong Sca_hit_slope(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long Pos_y;

  Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);
  Pos_y = pEm->Pos_y;
  if (pT_xz->Type & 0x20) {
    if (pEm->Sca_old_x < pT_xz->X - R || pT_xz->X + pT_xz->W + R < pEm->Sca_old_x) {
      return Sca_hit_box(pEm, R, pT_xz);
    }
    if (pEm->Atd[0].Z < pT_xz->Z || pT_xz->Z + pT_xz->D < pEm->Atd[0].Z) {
      pEm->nFloor = (Pos_y - 900) / -1800;
      pEm->Pos_y = pEm->nFloor * -1800;
      return 1;
    }
  } else {
    if (pEm->Sca_old_z + pEm->Atd[0].Atw_z < pT_xz->Z - R ||
        pT_xz->Z + pT_xz->D + R < pEm->Sca_old_z + pEm->Atd[0].Atw_z) {
      return Sca_hit_box(pEm, R, pT_xz);
    }
    if (pEm->Atd[0].X < pT_xz->X || pT_xz->X + pT_xz->W < pEm->Atd[0].X) {
      pEm->nFloor = (Pos_y - 900) / -1800;
      pEm->Pos_y = pEm->nFloor * -1800;
      return 1;
    }
  }
  pEm->Pos_y = Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - ((pT_xz->Type >> 6) & 0x1f) * 1800;
  pEm->nFloor = pEm->Pos_y / -1800;
  return 1;
}

ulong Sca_hit_stairs(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  ulong Diff_floor;
  ulong Stairs;

  Stairs = pT_xz->Type >> 4;
  if (Stairs & 2) {
    if ((ulong)(-(pT_xz->X + 250) + pEm->Atd[0].X) > pT_xz->W - 500) {
      return 0;
    }
    if ((ulong)(-(pT_xz->Z + -650) + pEm->Atd[0].Z) > pT_xz->D + 1300) {
      return 0;
    }
  } else {
    if ((ulong)(-(pT_xz->Z + 250) + pEm->Atd[0].Z) > pT_xz->D - 500) {
      return 0;
    }
    if ((ulong)(-(pT_xz->X + -650) + pEm->Atd[0].X) > pT_xz->W + 1300) {
      return 0;
    }
  }
  Diff_floor = (Sca_get_high(pT_xz) - Sca_get_low(pT_xz)) / -1800;
  pEm->Routine_1 = PL_MV_STAIRS;
  if (pEm->Routine_0 == RT_SCE) {
    pEm->Routine_1 = SPL_SCE_STAIRS;
  }
  pEm->Timer1 = Diff_floor - 1;
  pEm->Routine_2 = 0;
  pEm->Timer2 = 0;
  if (Stairs & 2) {
    if (pEm->Atd[0].Z - pT_xz->Z < (pT_xz->D >> 1)) {
      pEm->Timer0 = 3072;
      if (Stairs & 1) {
        pEm->Timer2 = 1;
      }
      pEm->Atd[0].Z = pT_xz->Z - R;
    } else {
      pEm->Timer0 = 1024;
      if (!(Stairs & 1)) {
        pEm->Timer2 = 1;
      }
      pEm->Atd[0].Z = pT_xz->Z + pT_xz->D + R;
    }
  } else {
    if (pEm->Atd[0].X - pT_xz->X < (pT_xz->W >> 1)) {
      pEm->Timer0 = 0;
      if (Stairs & 1) {
        pEm->Timer2 = 1;
      }
      pEm->Atd[0].X = pT_xz->X - R;
    } else {
      pEm->Timer0 = 2048;
      if (!(Stairs & 1)) {
        pEm->Timer2 = 1;
      }
      pEm->Atd[0].X = pT_xz->X + pT_xz->W + R;
    }
  }
  pEm->Be_flg |= BE_NO_SCA;
  G.Status_flg |= STAT_STATUS_LOCK;
  return 1;
}

ulong Sca_hit_curve(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz) {
  long z;
  long y;
  long r;
  long r2;
  long Z;

  r = pT_xz->D >> 1;
  Z = Abs(pT_xz->Z + r - pEm->Atd[0].Z);
  if (Z > r / 2) {
    pEm->Pos_y += (Z * 2 - r) * 160 / r;
  }
  z = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z + r);
  y = pEm->Pos_y - (Sca_get_low(pT_xz) - r);
  r2 = SquareRoot0(z * z + y * y);
  r -= r2;
  if (Abs(r) > 10) {
    r2++;
    pEm->Atd[0].Z += z * r / r2;
    pEm->Pos_y += y * r / r2;
  }
  return 1;
}

long Sca_get_slope_high(long Pos_x, long Pos_z, long R, SCA_DATA *pT_xz) {
  long Pos_y;

  switch ((pT_xz->Type & 0x30) >> 4) {
    case 0:
      Pos_y = -((Pos_x - (pT_xz->X + pT_xz->W)) * 1800) / pT_xz->W;
      break;
    case 1:
      Pos_y = -((pT_xz->X - Pos_x) * 1800) / pT_xz->W;
      break;
    case 2:
      Pos_y = -((Pos_z - (pT_xz->Z + pT_xz->D)) * 1800) / pT_xz->D;
      break;
    case 3:
      Pos_y = -((pT_xz->Z - Pos_z) * 1800) / pT_xz->D;
      break;
  }
  if (Pos_y > 1800) {
    Pos_y = 1800;
  }
  if (Pos_y < 0) {
    Pos_y = 0;
  }
  return Pos_y;
}

long Sca_get_stairs_high(VECTOR *pPos, long Low_y, long High_y, SCA_DATA *pT_xz) {
  long Pos_y;

  switch ((pT_xz->Type & 0x30) >> 4) {
    case 0:
      Pos_y = (pT_xz->X + pT_xz->W - pPos->vx) / 540 * 450;
      break;
    case 1:
      Pos_y = (pPos->vx - pT_xz->X) / 540 * 450;
      break;
    case 2:
      Pos_y = (pT_xz->Z + pT_xz->D - pPos->vz) / 540 * 450;
      break;
    case 3:
      Pos_y = (pPos->vz - pT_xz->Z) / 540 * 450;
      break;
  }
  if (Pos_y > Low_y - High_y) {
    Pos_y = Low_y - High_y;
  }
  if (Pos_y < 0) {
    Pos_y = 0;
  }
  return Pos_y;
}

long Sca_get_curve_high(VECTOR *pPos, long Low_y, long High_y, SCA_DATA *pT_xz) {
  long Z;
  ulong R;

  R = pT_xz->D >> 1;
  Z = pT_xz->Z + R - pPos->vz;
  Z = SquareRoot0(R * R - Z * Z);
  return Low_y - R + Z;
}

long Sca_get_ground(VECTOR *pPos, long R, ulong Att, ulong Flg) {
  SCA_DATA *pT_xz;
  SCA_DATA *pT_xz_end;
  ulong Area;
  long Pos_x;
  long Pos_z;
  long High_y;
  long Low_y;
  long Tmp_floor;
  OBJ_MODEL_WORK *pOm;

  Pos_x = pPos->vx;
  Pos_z = pPos->vz;
  pT_xz = G.pRoom->pSca;
  pT_xz_end = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
  Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
  Pos_x += R;
  Pos_z += R;
  Ceiling = ((SCA_HEAD *)pT_xz)->Ceiling;
  Ceiling_in_pos = Ceiling;
  Ground_in_flg = 0;
  Gnd_y = 0;
  Ground_in_pos = 0;
  if (pPos->vy > 0) {
    Ground_in_flg = 1;
  }
  if (!Flg) {
    pOm = G.Ob_model;
    while (pOm != G.pObj_work_end) {
      if (!(pOm->Be_flg & BE_ACTIVE) || pPos == (VECTOR *)&pOm->Pos_x) {
        goto next_om;
      }
      Oma_set_ofs(pOm);
      if (!Omd_in_check(pPos, pOm, R, 0)) {
        goto next_om;
      }
      if (pOm->Atd[0].Y - pOm->Atd[0].At_h >= pPos->vy) {
        Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
      } else {
        if (pOm->Atd[0].Y + pOm->Atd[0].At_h < pPos->vy) {
          goto next_om;
        }
        Ground_in_flg |= 1;
        Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
        if (Tmp_floor < Ground_in_pos) {
          Ground_in_pos = Tmp_floor;
        }
        Tmp_floor = pPos->vy - 1;
      }
      if (Tmp_floor < Gnd_y) {
        Gnd_y = Tmp_floor;
      }
    next_om:
      pOm++;
    }
  }
  if (++pT_xz != pT_xz_end) {
loop:
    if (!(pT_xz->Type & Area)) {
      goto next;
    }
    if ((ulong)(Pos_x - pT_xz->X) >= pT_xz->W + R * 2) {
      goto next;
    }
    if ((ulong)(Pos_z - pT_xz->Z) >= pT_xz->D + R * 2) {
      goto next;
    }
    if (!(pT_xz->Id & Att) || (pT_xz->Id & 0xf) == 10) {
      goto next;
    }
    Low_y = 0;
    for (Tmp_floor = pT_xz->Floor; !(Tmp_floor & 1); Tmp_floor >>= 1) {
      Low_y -= 1800;
    }
    High_y = ((pT_xz->Type >> 6) & 0x1f) * -1800;
    switch (pT_xz->Id & 0xf) {
      case 0:
      case 9:
        break;
      case 1:
        if (Sca_ck_naname_a(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 2:
        if (Sca_ck_naname_b(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 3:
        if (Sca_ck_naname_c(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 4:
        if (Sca_ck_naname_d(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 5:
        if (Sca_ck_hishi(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 6:
        if (Sca_ck_circle(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 7:
        if (Sca_ck_koban_x(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 8:
        if (Sca_ck_koban_z(pPos, R, pT_xz)) {
          break;
        }
        goto next;
      case 10:
        goto next;
      case 11:
        High_y += Sca_get_slope_high(pPos->vx, pPos->vz, R, pT_xz);
        goto ck;
      case 12:
        High_y += Sca_get_stairs_high(pPos, Low_y, High_y, pT_xz);
        goto ck;
      case 13:
        High_y = Sca_get_curve_high(pPos, Low_y, High_y, pT_xz);
        goto ck;
    }
    High_y -= (pT_xz->Type >> 11) * 100;
  ck:
    if (Low_y >= pPos->vy) {
      if (High_y < pPos->vy) {
        Ground_in_flg |= 1;
        if (High_y < Ground_in_pos) {
          Ground_in_pos = High_y;
        }
      } else {
        if (High_y < Gnd_y) {
          Gnd_y = High_y;
        }
        if (pPos->vy < High_y) {
          goto next;
        }
      }
    }
    if (pPos->vy < Low_y) {
      Ground_in_flg |= 2;
      if (Ceiling_in_pos < Low_y) {
        Ceiling_in_pos = Low_y;
      }
    } else if (Ceiling < Low_y) {
      Ceiling = Low_y;
    }
  next:
    if (++pT_xz != pT_xz_end) {
      goto loop;
    }
  }
  return Gnd_y;
}

ushort Sca_get_dir(VECTOR *pPos, SCA_DATA *pT_xz) {
  ulong Flg;

  Flg = 0;
  if (pT_xz->D * (pPos->vx - pT_xz->X) / pT_xz->W < pPos->vz - pT_xz->Z) {
    Flg = 2;
    if (-(pT_xz->D * (pPos->vx - pT_xz->X) / pT_xz->W) < pPos->vz - (pT_xz->Z + pT_xz->D)) {
      Flg = 3;
    }
  } else if (-(pT_xz->D * (pPos->vx - pT_xz->X) / pT_xz->W) > pPos->vz - (pT_xz->Z + pT_xz->D)) {
    Flg = 1;
  }
  return Flg;
}

long Sca_get_dir_super(VECTOR *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, ulong Flg) {
  long X;
  long Y;
  long Z;
  long W;
  long H;
  long D;

  X = pSca_dat->X;
  Y = Sca_get_high(pSca_dat);
  Z = pSca_dat->Z;
  W = pSca_dat->W;
  H = Sca_get_low(pSca_dat) - Y;
  D = pSca_dat->D;
  if (Flg) {
    switch (Get_axis2(pSuper)) {
      case 0:
        return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, X, Z, W, D);
      case 1:
        return -Sca_get_dir_super_tmp(pPos->vx, pPos->vz, X, Z, W, D) & 3;
      case 2:
        return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Z, Y, D, H);
      case 3:
        return -Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Z, Y, D, H) & 3;
      case 4:
        return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Y, X, H, W);
      case 5:
        return -Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Y, X, H, W) & 3;
    }
  } else {
    switch (Get_axis(pSuper)) {
      case 0:
        return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, X, Z, W, D);
      case 1:
        return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Z, Y, D, H);
      case 2:
        return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Y, X, H, W);
    }
  }
}

ushort Sca_get_dir_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd) {
  long Dir;

  Dir = 0;
  if (Sd * (X - Sx) / Sw < Z - Sz) {
    Dir = 2;
    if (-(Sd * (X - Sx) / Sw) < Z - (Sz + Sd)) {
      Dir = 3;
    }
  } else if (-(Sd * (X - Sx) / Sw) > Z - (Sz + Sd)) {
    Dir = 1;
  }
  return Dir;
}

ulong Get_axis(MATRIX *pM) {
  ulong Axis;
  SVECTOR Sv = Get_axis_Sv;

  Axis = 0;
  Rot_vector_super(0, pM, &Sv, &Sv);
  if (Abs(Sv.vx) > 0x4000) {
    Axis = 1;
  }
  if (Abs(Sv.vz) > 0x4000) {
    Axis = 2;
  }
  return Axis;
}

ulong Get_axis2(MATRIX *pM) {
  ulong Axis;
  SVECTOR Sv = Get_axis2_Sv;

  Rot_vector_super(0, pM, &Sv, &Sv);
  Axis = 0;
  if (Sv.vy < -0x4000) {
    Axis = 1;
  }
  if (Sv.vx > 0x4000) {
    Axis = 2;
  }
  if (Sv.vx < -0x4000) {
    Axis = 3;
  }
  if (Sv.vz > 0x4000) {
    Axis = 4;
  }
  if (Sv.vz < -0x4000) {
    Axis = 5;
  }
  return Axis;
}

long Sca_get_pos(long Dir, SCA_DATA *pSca_dat) {
  switch (Dir) {
    case 0:
      return pSca_dat->X + pSca_dat->W;
    case 1:
      return pSca_dat->Z;
    case 2:
      return pSca_dat->X;
    case 3:
      return pSca_dat->Z + pSca_dat->D;
  }
}

void Sca_get_pos_super(VECTOR *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, VECTOR *pVec) {
  long X;
  long Y;
  long Z;
  long W;
  long H;
  long D;
  SVECTOR Sv = Sca_get_pos_super_Sv;
  ulong Axis;

  X = pSca_dat->X;
  Y = Sca_get_high(pSca_dat);
  Z = pSca_dat->Z;
  W = pSca_dat->W;
  H = Sca_get_low(pSca_dat) - Y;
  D = pSca_dat->D;
  Axis = Get_axis(pSuper);
  switch (Axis) {
    case 0:
      Sca_get_pos_super_tmp(pPos->vx, pPos->vz, X, Z, W, D, &pVec->vx, &pVec->vz);
      break;
    case 1:
      Sca_get_pos_super_tmp(pPos->vy, pPos->vz, Y, Z, H, D, &pVec->vy, &pVec->vz);
      break;
    case 2:
      Sca_get_pos_super_tmp(pPos->vx, pPos->vy, X, Y, W, H, &pVec->vx, &pVec->vy);
      break;
  }
}

ushort Sca_get_pos_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd, long *pX, long *pZ) {
  long Dir;

  Dir = 0;
  if (Sd * (X - Sx) / Sw < Z - Sz) {
    Dir = 2;
    if (-(Sd * (X - Sx) / Sw) < Z - (Sz + Sd)) {
      Dir = 3;
    }
  } else if (-(Sd * (X - Sx) / Sw) > Z - (Sz + Sd)) {
    Dir = 1;
  }
  switch (Dir) {
    case 0:
      *pX = Sx + Sw;
      break;
    case 1:
      *pZ = Sz;
      break;
    case 2:
      *pX = Sx;
      break;
    case 3:
      *pZ = Sz + Sd;
      break;
  }
}

ulong Sca_ck_line(VECTOR *pV1, VECTOR *pV2, ulong Att, ulong Flg) {
  SCA_DATA *pSca_dat;
  SCA_DATA *pSca_dat_end;
  long X;
  long Z;
  long X2;
  long Z2;
  long Ck_work;
  long Low_y;
  long High_y;
  long Tmp_floor;

  pSca_dat = G.pRoom->pSca;
  pSca_dat_end = pSca_dat + ((SCA_HEAD *)pSca_dat)->Num;
loop:
  pSca_dat++;
test:
  if (pSca_dat == pSca_dat_end) {
    return 0;
  }
  if (!(pSca_dat->Id & Att)) {
    goto loop;
  }
  if (Sca_no_ck_tbl[pSca_dat->Id & 0xf]) {
    goto loop;
  }
  In_flg = 3;
  if ((ulong)(pV1->vx - pSca_dat->X) < pSca_dat->W && (ulong)(pV1->vz - pSca_dat->Z) < pSca_dat->D) {
    In_flg = 2;
    goto xz_hit;
  }
  if ((ulong)(pV2->vx - pSca_dat->X) < pSca_dat->W && (ulong)(pV2->vz - pSca_dat->Z) < pSca_dat->D) {
    In_flg ^= 1;
    goto xz_hit;
  }
  X = pV1->vx - pSca_dat->X;
  Z = pV1->vz - pSca_dat->Z;
  X2 = pV2->vx - pSca_dat->X;
  Z2 = pV2->vz - pSca_dat->Z;
  Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * Z2 - pSca_dat->D * X2);
  X = pSca_dat->X - pV1->vx;
  Z = pSca_dat->Z - pV1->vz;
  X2 = (pSca_dat->X + pSca_dat->W) - pV1->vx;
  Z2 = (pSca_dat->Z + pSca_dat->D) - pV1->vz;
  Ck_work &= (Z = (pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^
      (Z2 = (pV1->vx - pV2->vx) * Z2 - (pV1->vz - pV2->vz) * X2);
  if (Ck_work < 0) {
    goto xz_hit;
  }
  X = (pV1->vx | ((ulong)pV1->vx >> 31 >> 1)) - (pSca_dat->X | ((ulong)pSca_dat->X >> 31 >> 1));
  Z = (pSca_dat->Z + pSca_dat->D) - pV1->vz;
  X2 = pV2->vx - pSca_dat->X;
  Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^
      (pSca_dat->W * (Z = (pSca_dat->Z + pSca_dat->D) - pV2->vz) - pSca_dat->D * X2);
  X = pSca_dat->X - pV1->vx;
  Z = (pSca_dat->Z + pSca_dat->D) - pV1->vz;
  Z2 = (pSca_dat->X + pSca_dat->W) - pV1->vx;
  X2 = pSca_dat->Z - pV1->vz;
  Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^
  ((pV1->vx - pV2->vx) * X2 - (pV1->vz - pV2->vz) * Z2);
  if (Ck_work >= 0) {
    goto loop;
  }
xz_hit:
  if (!Flg) {
    goto Ret;
  }
  Low_y = 0;
  for (Tmp_floor = pSca_dat->Floor; !(Tmp_floor & 1); Tmp_floor >>= 1) {
    Low_y -= 1800;
  }
  High_y = ((pSca_dat->Type >> 6) & 0x1f) * -1800 + (pSca_dat->Type >> 11) * -100;
  if ((ulong)(pV1->vy - High_y) < (ulong)(Low_y - High_y) && (ulong)(pV1->vz - pSca_dat->Z) < pSca_dat->D) {
    In_flg ^= 2;
    goto yz_hit;
  }
  if ((ulong)(pV2->vy - High_y) < (ulong)(Low_y - High_y) && (ulong)(pV2->vz - pSca_dat->Z) < pSca_dat->D) {
    In_flg ^= 2;
    goto yz_hit;
  }
  X = pV1->vz - pSca_dat->Z;
  Z = pV1->vy - High_y;
  X2 = pV2->vz - pSca_dat->Z;
  Z2 = pV2->vy - High_y;
  Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * Z2 - (Low_y - High_y) * X2);
  X = pSca_dat->Z - pV1->vz;
  Z = High_y - pV1->vy;
  X2 = (pSca_dat->Z + pSca_dat->D) - pV1->vz;
  Z2 = Low_y - pV1->vy;
  Ck_work &= (Z = (pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^
      (Z2 = (pV1->vz - pV2->vz) * Z2 - (pV1->vy - pV2->vy) * X2);
  if (Ck_work < 0) {
    goto yz_hit;
  }
  X = pV1->vz - pSca_dat->Z;
  Z = Low_y - pV1->vy;
  X2 = pV2->vz - pSca_dat->Z;
  Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * (Z = Low_y - pV2->vy) - (Low_y - High_y) * X2);
  X = pSca_dat->Z - pV1->vz;
  Z = Low_y - pV1->vy;
  Z2 = (pSca_dat->Z + pSca_dat->D) - pV1->vz;
  X2 = High_y - pV1->vy;
  Ck_work &= ((pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^
  ((pV1->vz - pV2->vz) * X2 - (pV1->vy - pV2->vy) * Z2);
  if (Ck_work >= 0) {
    goto loop;
  }
yz_hit:
  if ((ulong)(pV1->vy - High_y) < (ulong)(Low_y - High_y) && (ulong)(pV1->vx - pSca_dat->X) < pSca_dat->W) {
    if (!In_flg) {
      goto loop;
    }
    goto xy_hit;
  }
  if ((ulong)(pV2->vy - High_y) < (ulong)(Low_y - High_y) && (ulong)(pV2->vx - pSca_dat->X) < pSca_dat->W) {
    if (!In_flg) {
      goto loop;
    }
    goto xy_hit;
  }
  X = pV1->vx - pSca_dat->X;
  Z = pV1->vy - High_y;
  X2 = pV2->vx - pSca_dat->X;
  Z2 = pV2->vy - High_y;
  Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * Z2 - (Low_y - High_y) * X2);
  X = pSca_dat->X - pV1->vx;
  Z = High_y - pV1->vy;
  X2 = (pSca_dat->X + pSca_dat->W) - pV1->vx;
  Z2 = Low_y - pV1->vy;
  Ck_work &= (Z = (pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^
      (Z2 = (pV1->vx - pV2->vx) * Z2 - (pV1->vy - pV2->vy) * X2);
  if (Ck_work < 0) {
    goto Ret;
  }
  X = pV1->vx - pSca_dat->X;
  Z = Low_y - pV1->vy;
  X2 = pV2->vx - pSca_dat->X;
  Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * (Z = Low_y - pV2->vy) - (Low_y - High_y) * X2);
  X = pSca_dat->X - pV1->vx;
  Z = Low_y - pV1->vy;
  Z2 = (pSca_dat->X + pSca_dat->W) - pV1->vx;
  X2 = High_y - pV1->vy;
  Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^
  ((pV1->vx - pV2->vx) * X2 - (pV1->vy - pV2->vy) * Z2);
  do {
  } while (0);
  pSca_dat++;
  if (Ck_work >= 0) {
    goto test;
  }
xy_hit:
Ret:
  return 1;
}

long Sca_get_high(SCA_DATA *pSca_dat) {
  return ((pSca_dat->Type >> 6) & 0x1f) * -1800 + (pSca_dat->Type >> 11) * -100;
}

long Sca_get_low(SCA_DATA *pSca_dat) {
  long Low;
  long Floor;

  Low = 0;
  for (Floor = pSca_dat->Floor; !(Floor & 1); Floor >>= 1) {
    Low -= 1800;
  }
  return Low;
}

void Sca_search(ulong Area, ulong Att, ulong Floor) {
  SCA_DATA **pSca_data;
  SCA_DATA *pT_xz;
  SCA_DATA *pT_xz_end;
  ulong Hit_num;
  GLOBAL *pG;

  pG = &G;
  pSca_data = pG->pSca_hit_data;
  *pSca_data = 0;
  Hit_num = 0;
  pT_xz = G.pRoom->pSca;
  pT_xz_end = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
  goto next;
  do {
    if ((pT_xz->Type & Area) && (pT_xz->Id & Att) && (pT_xz->Floor & Floor)) {
      *pSca_data++ = pT_xz;
      Hit_num++;
      *pSca_data = 0;
      if (Hit_num == 32) {
        return;
      }
    }
  next:
    ;
  } while (++pT_xz != pT_xz_end);
}
