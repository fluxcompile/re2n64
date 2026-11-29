#include "common/common.h"

typedef struct {
  uchar *pRec;
  ulong unk_04[2];
  short Ofs;
  short n;
} OM_TBL_ITEM;

typedef struct {
  long n;
  OM_TBL_ITEM *pCur;
  OM_TBL_ITEM *pItem;
  long unk_0C;
} OM_TBL_GROUP;

typedef struct {
  long unk_00;
  long nGroup;
  OM_TBL_GROUP *pGroup;
} OM_TBL_HEAD;

typedef struct {
  short Key;
  short Om_no;
  long Val;
} OM_ROOM_TBL;

extern long Ground_in_pos;
static const char Str_FixedList_SubMenuFxn_800B8B00[] = "cFixedList_ tSubMenuFxn add failed.\n";
static const char Str_FixedList_Vptr_800B8B28[] = "cFixedList_ tVptr add failed.\n";
static const char Str_FixedList_Cptr_800B8B48[] = "cFixedList_ tCptr add failed.\n";
static const char Str_DevMenuUI_Working_800B8B68[] = "cDevMenuUI_State_Working";
static const char Str_DevMenuUI_Selecting_800B8B84[] = "cDevMenuUI_State_Selecting";
static const SVECTOR Oma_pull_Sv = {200, 0, 0, 0};

OBJ_MODEL_WORK *Oma_get_on_om(ENEMY_WORK *pEm, AT_DATA *pEat);
OBJ_MODEL_WORK *Oma_on_check(ENEMY_WORK *pEm);
ulong Omd_in_check(VECTOR *pVec, OBJ_MODEL_WORK *pOm, long R, ulong Flg);
ulong Oma_obj_ck_all(VECTOR *pPos, ENEMY_WORK *pEm);
void *memcpy(void *pDst, const void *pSrc, ulong n);

ushort Up_add_tbl[20] = {
  0x374, 0x4E3, 0x245, 0x3CB, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320,
  0x320, 0x320, 0x258
};
ushort Down_add_tbl[20] = {
  0x374, 0x28D, 0x356, 0x245, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8,
  0x3E8, 0x3E8, 0x258
};
short Box_sub_tbl[20] = {
  -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -180
};
ushort Up_add_Spl_tbl[32] = {
  0x320, 0x320, 0x320, 0x320, 0x320, 0x258, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x258, 0x320,
  0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x258
};
ushort Down_add_Spl_tbl[32] = {
  0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x258, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0, 0, 0x258, 0x3E8, 0x3E8,
  0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x258
};
ulong D_8010BAF8[2] = {
  0x00000000, 0x00000000
};
OM_ROOM_TBL Om_room_tbl[37] = {
  {0x3020, 0, 0},
  {0x3020, 1, 0},
  {0x3020, 2, 0},
  {0x3040, 0, 0xC0001},
  {0x3060, 3, 0},
  {0x3060, 4, 0},
  {0x3060, 5, 0},
  {0x30A0, 0, 0xC0001},
  {0x30A0, 1, 0xC0001},
  {0x4000, 0, 0xC0001},
  {0x4000, 1, 0xC0001},
  {0x4020, 0, 0xC0001},
  {0x4050, 1, 0xC0001},
  {0x4050, 0, 0xC0003},
  {0x4070, 0, 0xC0003},
  {0x4080, 0, 0},
  {0x4090, 0, 0},
  {0x4090, 1, 0},
  {0x40A0, 0, 0},
  {0x40C0, 21, 0},
  {0x4100, 0, 0},
  {0x60A0, 0, 0x7E80007},
  {0x60A0, 1, 0x7E80007},
  {0x60A0, 2, 0x7E80007},
  {0x60A0, 3, 0x7E80007},
  {0x6120, 0, 0x960003},
  {0x6120, 1, 0x460003},
  {0x6120, 2, 0x3C0003},
  {0x6120, 3, 0x780003},
  {0x6120, 4, 0x5A0003},
  {0x6120, 5, 0xC80003},
  {0x6120, 6, 0x20000000},
  {0x6120, 7, 0x20000000},
  {0x6120, 8, 0x20000000},
  {0x6120, 9, 0x20000000},
  {0x6120, 10, 0x20000000},
  {-1, 0, 0}
};

ulong Oma_ck_front(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm) {
  SVECTOR Svec;
  long X;
  long Z;
  long W;
  long D;

  Svec.vx = pEm->Atd[0].At_w * 120 / 100 + 128;
  Svec.vz = 0;
  Rot_vector(pEm->Cdir_y, &Svec, &Svec);
  Svec.vx += pEm->Pos_x;
  Svec.vz += pEm->Pos_z;
  W = pOm->Atd[0].W - 128;
  D = pOm->Atd[0].D - 128;
  X = pOm->Pos_x - pEm->Pos_x;
  Z = pOm->Pos_z - pEm->Pos_z;
  if ((ulong)(X + W) > (ulong)(W * 2) && (ulong)(Z + D) > (ulong)(D * 2)) {
    return 0;
  }
  if (Abs(X) > Abs(Z)) {
    X = Svec.vx - pOm->Atd[0].X;
    Z = pEm->Pos_z - pOm->Atd[0].Z;
    D += pEm->Atd[0].W;
  } else {
    X = pEm->Pos_x - pOm->Atd[0].X;
    Z = Svec.vz - pOm->Atd[0].Z;
    W += pEm->Atd[0].W;
  }
  if ((ulong)(X + W) > (ulong)(W * 2)) {
    return 0;
  }
  return (ulong)(Z + D) <= (ulong)(D * 2);
}

ulong Oma_pl_updown_ck(ulong Id) {
  SVECTOR Sv;
  VECTOR Add_pos;
  short Cdir_y;
  OBJ_MODEL_WORK *pOm;
  OBJ_MODEL_WORK *pOn_om;
  ENEMY_WORK *pEm;
  ushort Hit;
  short Y;

  pEm = (ENEMY_WORK *)&G.Player;
  Cdir_y = (pEm->Cdir_y + 0x200) & 0xfc00;
  if (pEm->nFloor < 31) {
    Sv.vx = Up_add_tbl[Id];
    Sv.vz = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.vx = Sv.vx + pEm->Pos_x;
    Add_pos.vy = pEm->Pos_y - 1800;
    Add_pos.vz = Sv.vz + pEm->Pos_z;
    Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x8000);
    pOn_om = Oma_on_check(pEm);
    if ((Hit & 2) || pOn_om) {
      if ((short)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, 0x8000, 0) <= Add_pos.vy &&
          !(Ground_in_flg & 1) && !Oma_obj_ck_all(&Add_pos, pEm)) {
        if (pOn_om) {
          pEm->pOn_om = pOn_om;
        } else {
          pEm->pOn_om = 0;
        }
        pEm->Routine_1 = PL_MV_UPDOWN;
        pEm->Routine_3 = 0;
        pEm->Routine_2 = 0;
        return 1;
      }
    }
  }
  Sv.vx = Down_add_tbl[Id];
  Sv.vz = 0;
  Rot_vector(Cdir_y, &Sv, &Sv);
  Add_pos.vx = Sv.vx + pEm->Pos_x;
  Add_pos.vz = Sv.vz + pEm->Pos_z;
  Add_pos.vy = pEm->Pos_y;
  Add_pos.vy = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0);
  if (Ground_in_pos < Add_pos.vy) {
    Add_pos.vy = Ground_in_pos;
  }
  Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, pEm->Sc_id << 8);
  if (Add_pos.vy <= pEm->Pos_y) {
    goto Ret0;
  }
  if (!(Hit & 4) && !pEm->pOn_om) {
    goto Ret0;
  }
  for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
    if (!(pOm->Be_flg & BE_ACTIVE)) {
      continue;
    }
    if (pOm->Be_flg & BE_NO_OBA) {
      continue;
    }
    if (pOm != pEm->pOn_om) {
      if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1)) {
        goto Ret0;
      }
      Y = Add_pos.vy;
      Add_pos.vy = pEm->Pos_y;
      if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1)) {
        goto Ret0;
      }
      Add_pos.vy = Y;
    }
  }
  if (Oma_obj_ck_all(&Add_pos, pEm)) {
    goto Ret0;
  }
  if (pEm->pOn_om) {
    pEm->pOn_om = 0;
  }
  pEm->Routine_1 = PL_MV_UPDOWN;
  pEm->Routine_2 = 2;
  pEm->Routine_3 = 0;
  return 1;
Ret0:
  return 0;
}

ulong Oma_Spl_updown_ck(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  VECTOR Add_pos;
  short Cdir_y;
  short Keep;
  ushort Type;
  OBJ_MODEL_WORK *pOm;

  Cdir_y = (pEm->Cdir_y + 512) & 0xfc00;
  if (pEm->Id < 16) {
    Sv.vx = Up_add_Spl_tbl[pEm->Id + 16];
  } else {
    Sv.vx = Up_add_Spl_tbl[pEm->Id - 64];
  }
  Sv.vz = 0;
  Rot_vector(Cdir_y, &Sv, &Sv);
  Add_pos.vx = Sv.vx + pEm->Pos_x;
  Add_pos.vy = pEm->Pos_y - 1800;
  Add_pos.vz = Sv.vz + pEm->Pos_z;
  if (pEm->Id == PL_SHERRY || pEm->Id == SPL_SHERRY || pEm->Id == SPL_SHERRY2) {
    Type = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 2048);
  } else {
    Type = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 4096);
  }
  if ((Type & 2) && pEm->nFloor < 31
      && (short)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0) <= Add_pos.vy
      && !(Ground_in_flg & 1) && !Oma_obj_ck_all(&Add_pos, pEm)) {
    if ((G.Status_flg & STAT_SUB_PLAYER) && pEm == G.pEnemy[1]) {
      pEm->Routine_1 = AIDA_MV_UPDOWN;
    } else if (pEm->Routine_1 == SPL_SCE_WALK_TO) {
      pEm->Routine_1 = SPL_SCE_WALK_UPDOWN;
    } else {
      pEm->Routine_1 = SPL_SCE_RUN_UPDOWN;
    }
    pEm->Routine_2 = 0;
    goto Ret1;
  }
  if (pEm->Id < 16) {
    Sv.vx = Down_add_Spl_tbl[pEm->Id + 16];
  } else {
    Sv.vx = Down_add_Spl_tbl[pEm->Id - 64];
  }
  Sv.vz = 0;
  Rot_vector(Cdir_y, &Sv, &Sv);
  Add_pos.vx = Sv.vx + pEm->Pos_x;
  Add_pos.vz = Sv.vz + pEm->Pos_z;
  Add_pos.vy = pEm->Pos_y;
  Add_pos.vy = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0);
  if (pEm->Id == PL_SHERRY || pEm->Id == SPL_SHERRY || pEm->Id == SPL_SHERRY2) {
    Type = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 2048);
  } else {
    Type = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 4096);
  }
  if (Add_pos.vy <= pEm->Pos_y) {
    goto Ret0;
  }
  if (!(Type & 4)) {
    goto Ret0;
  }
  for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
    if (pOm->Be_flg & BE_ACTIVE) {
      if (!(pOm->Be_flg & BE_NO_OBA) && pOm != pEm->pOn_om) {
        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1)) {
          goto Ret0;
        }
        Keep = Add_pos.vy;
        Add_pos.vy = pEm->Pos_y;
        if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1)) {
          goto Ret0;
        }
        Add_pos.vy = Keep;
      }
    }
  }
  if (Oma_obj_ck_all(&Add_pos, pEm)) {
    goto Ret0;
  }
  if ((G.Status_flg & STAT_SUB_PLAYER) && pEm == G.pEnemy[1]) {
    pEm->Routine_1 = AIDA_MV_UPDOWN;
  } else if (pEm->Routine_1 == SPL_SCE_WALK_TO) {
    pEm->Routine_1 = SPL_SCE_WALK_JUMP_DOWN;
  } else {
    pEm->Routine_1 = SPL_SCE_RUN_JUMP_DOWN;
  }
  pEm->Routine_2 = 2;
Ret1:
  ((volatile ENEMY_WORK *)pEm)->Routine_3 = 0;
  *(short *)&pEm->Cdir_y_keep = ((volatile ENEMY_WORK *)pEm)->Cdir_y;
  return 1;
Ret0:
  return 0;
}

ulong Oma_front_ck(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm) {
  SVECTOR Svec;
  long X;
  long Z;
  long W;
  long D;

  Svec.vx = pEm->Atd[0].At_w * 135 / 100 + 128;
  Svec.vz = 0;
  Rot_vector(pEm->Cdir_y, &Svec, &Svec);
  Svec.vx += pEm->Pos_x;
  Svec.vz += pEm->Pos_z;
  X = pOm->Pos_x - pEm->Pos_x;
  Z = pOm->Pos_z - pEm->Pos_z;
  W = pOm->Atd[0].W - 128;
  D = pOm->Atd[0].D - 128;
  if ((ulong)(X + W) > (ulong)(W * 2) && (ulong)(Z + D) > (ulong)(D * 2)) {
    return 0;
  }
  if (Abs(X) > Abs(Z)) {
    X = Svec.vx - pOm->Atd[0].X;
    Z = pEm->Pos_z - pOm->Atd[0].Z;
  } else {
    X = pEm->Pos_x - pOm->Atd[0].X;
    Z = Svec.vz - pOm->Atd[0].Z;
  }
  if ((ulong)(X + W) > (ulong)(W * 2)) {
    return 0;
  }
  return (ulong)(Z + D) <= (ulong)(D * 2);
}

OBJ_MODEL_WORK *Oma_on_check(ENEMY_WORK *pEm) {
  OBJ_MODEL_WORK *pOm;

  for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
    if ((pOm->Be_flg & (BE_CLIMBABLE | BE_ACTIVE)) == (BE_CLIMBABLE | BE_ACTIVE) && pEm->nFloor == pOm->nFloor &&
        pEm->pOn_om != pOm && Oma_front_ck(pEm, pOm)) {
      return pOm;
    }
  }
  return 0;
}

void Oma_pull(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm) {
  long X;
  long Z;
  long W;
  long D;
  long X2;
  long Z2;
  long Now_at;
  long Old_at;
  AT_DATA *pOat;
  AT_DATA *pOat2;
  AT_DATA *pEat;
  OBJ_MODEL_WORK *pOm2;
  long Bak;
  long New;
  SVECTOR Sv;
  VECTOR Jump_pos;

  Sv = Oma_pull_Sv;
  Sv.vx += pEm->Atd[0].At_w;
  if (pEm->Be_flg & BE_NO_OMA) {
    return;
  }
  if (pOm->Be_flg & BE_NO_OBA) {
    return;
  }
  pEat = pEm->Atd;
  pEm->pOn_om = Oma_get_on_om(pEm, pEat);
  if (pEm->pOn_om != pOm) {
    return;
  }
  pOat = pOm->Atd;
  X2 = pOat->X - pEat->X;
  Z2 = pOat->Z - pEat->Z;
  W = D = -(pEat->W >> 1);
  W += pOat->W;
  D += pOat->D;
  Now_at = (ulong)(X2 + W) > (ulong)(W * 2);
  if ((ulong)(Z2 + D) > (ulong)(D * 2)) {
    Now_at |= 2;
  }
  X = pOat->X - (pEm->Old_x2 + pEat->Ofs_x);
  Z = pOat->Z - (pEm->Old_z2 + pEat->Ofs_z);
  Old_at = (ulong)(X + W) > (ulong)(W * 2);
  if ((ulong)(Z + D) > (ulong)(D * 2)) {
    Old_at |= 2;
  }
  if (Now_at & 1) {
    pOm2 = G.Ob_model;
    if (pOm2 < G.pObj_work_end) {
      do {
        long WW;
        long DD1;
        long DD2;
        long Flg;

        if (pOm2 == pOm) {
          continue;
        }
        if ((pOm2->Be_flg & (BE_CLIMBABLE | BE_ACTIVE)) != (BE_CLIMBABLE | BE_ACTIVE)) {
          continue;
        }
        if (pOm2->Be_flg & BE_NO_OBA) {
          continue;
        }
        pOat2 = pOm2->Atd;
        if (pOat->Y - pOat->At_h != pOat2->Y - pOat2->At_h) {
          continue;
        }
        DD1 = pOat->D + pOat2->D - pEat->W;
        if ((ulong)(pOat2->Z - pOat->Z + DD1) >= (ulong)(DD1 * 2)) {
          continue;
        }
        DD1 = pOat2->D;
        if ((ulong)(pOat2->Z - pEat->Z + DD1) > (ulong)(DD1 * 2)) {
          continue;
        }
        Flg = (pOat->X - pOat2->X) ^ X2;
        WW = pOat->W + pOat2->W + 200;
        if ((ulong)(pOat2->X - pOat->X + WW) > (ulong)(WW * 2)) {
          continue;
        }
        if (Flg <= 0) {
          continue;
        }
        DD1 = DD2 = -(pEat->D >> 1);
        DD1 += pOat->D;
        DD2 += pOat2->D;
        Flg = (ulong)(pOat->Z - pEat->Z + DD1) < (ulong)(DD1 * 2);
        if ((ulong)(pOat2->Z - pEat->Z + DD2) < (ulong)(DD2 * 2)) {
          Flg |= 2;
        }
        if (Flg == 3) {
          Z = pEm->Old_z2 + pEat->Ofs_z;
          Flg = (ulong)(pOat->Z - Z + DD1) > (ulong)(DD1 * 2);
          if ((ulong)(pOat2->Z - Z + DD2) > (ulong)(DD2 * 2)) {
            Flg |= 2;
          }
          if (Flg == 0) {
            return;
          }
          Oma_pull_hosei_x(pEm, pOat, X2, W);
          return;
        }
        if (Old_at == 0 && (Flg & 1)) {
          Oma_pull_hosei_x(pEm, pOat, X2, W);
          return;
        }
        Now_at = 2;
        if (Flg == 1) {
          pOat = pOat2;
          Z2 = pOat->Z - pEat->Z;
          Oma_pull_hosei_z(pEm, pOat, Z2, D);
          return;
        }
        Z = pEm->Old_z2 + pEat->Ofs_z;
        if ((ulong)(pOat->Z - Z + DD1) < (ulong)(DD1 * 2) && (ulong)(pOat2->Z - Z + DD2) < (ulong)(DD2 * 2)) {
          Oma_pull_hosei_z(pEm, pOat, Z2, D);
          return;
        }
        if ((Z2 ^ (pOat->Z - pOat2->Z)) < 0) {
          Oma_pull_hosei_x(pEm, pOat, X2, W);
        }
      } while (++pOm2 < G.pObj_work_end);
    }
  }
  if (Now_at & 2) {
    pOm2 = G.Ob_model;
    if (pOm2 < G.pObj_work_end) {
      do {
        long DD;
        long WW1;
        long WW2;
        long Flg;

        if (pOm2 == pOm) {
          continue;
        }
        if ((pOm2->Be_flg & (BE_CLIMBABLE | BE_ACTIVE)) != (BE_CLIMBABLE | BE_ACTIVE)) {
          continue;
        }
        if (pOm2->Be_flg & BE_NO_OBA) {
          continue;
        }
        pOat2 = pOm2->Atd;
        if (pOat->Y - pOat->At_h != pOat2->Y - pOat2->At_h) {
          continue;
        }
        WW1 = pOat->W + pOat2->W - pEat->W;
        if ((ulong)(pOat2->X - pOat->X + WW1) >= (ulong)(WW1 * 2)) {
          continue;
        }
        WW1 = pOat2->W;
        if ((ulong)(pOat2->X - pEat->X + WW1) > (ulong)(WW1 * 2)) {
          continue;
        }
        Flg = (pOat->Z - pOat2->Z) ^ Z2;
        DD = pOat->D + pOat2->D + 200;
        if ((ulong)(pOat2->Z - pOat->Z + DD) > (ulong)(DD * 2)) {
          continue;
        }
        if (Flg <= 0) {
          continue;
        }
        WW1 = WW2 = -(pEat->W >> 1);
        WW1 += pOat->W;
        WW2 += pOat2->W;
        Flg = (ulong)(pOat->X - pEat->X + WW1) < (ulong)(WW1 * 2);
        if ((ulong)(pOat2->X - pEat->X + WW2) < (ulong)(WW2 * 2)) {
          Flg |= 2;
        }
        if (Flg == 3) {
          X = pEm->Old_x2 + pEat->Ofs_x;
          Flg = (ulong)(pOat->X - X + WW1) < (ulong)(WW1 * 2);
          if ((ulong)(pOat2->X - X + WW2) < (ulong)(WW2 * 2)) {
            Flg |= 2;
          }
          if (Flg == 3) {
            return;
          }
          Oma_pull_hosei_z(pEm, pOat, Z2, D);
          return;
        }
        if (Old_at == 0 && (Flg & 1)) {
          Oma_pull_hosei_z(pEm, pOat, Z2, D);
          return;
        }
        Now_at = 1;
        if (Flg == 1) {
          Oma_pull_hosei_x(pEm, pOat2, pOat2->X - pEat->X, W);
          return;
        }
        X = pEm->Old_x2 + pEat->Ofs_x;
        if ((ulong)(pOat->X - X + WW1) < (ulong)(WW1 * 2) && (ulong)(pOat2->X - X + WW2) < (ulong)(WW2 * 2)) {
          Oma_pull_hosei_x(pEm, pOat, X2, W);
          return;
        }
        if ((X2 ^ (pOat->X - pOat2->X)) < 0) {
          Oma_pull_hosei_z(pEm, pOat, Z2, D);
        }
      } while (++pOm2 < G.pObj_work_end);
    }
  }
  Now_at &= Old_at ^ Now_at;
  if (Now_at & 1) {
    Bak = pEm->Pos_x;
    New = pOat->X - pEat->Ofs_x + (X2 < 0 ? W : -W);
    pEm->Pos_x = New;
    pEat->X += New - Bak;
  }
  if (Now_at & 2) {
    Bak = pEm->Pos_z;
    New = pOat->Z - pEat->Ofs_z + (Z2 < 0 ? D : -D);
    pEm->Pos_z = New;
    pEat->Z += New - Bak;
  }
  pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

void Oma_pull_hosei_x(ENEMY_WORK *pEm, AT_DATA *pOat, long X2, long W) {
  long Bak;
  long Pos;
  AT_DATA *pEat;

  pEat = pEm->Atd;
  Bak = pEm->Pos_x;
  Pos = pOat->X - pEat->Ofs_x + (X2 < 0 ? W : -W);
  pEm->Pos_x = Pos;
  pEat->X += Pos - Bak;
  pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

void Oma_pull_hosei_z(ENEMY_WORK *pEm, AT_DATA *pOat, long Z2, long D) {
  long Bak;
  long Pos;
  AT_DATA *pEat;

  pEat = pEm->Atd;
  Bak = pEm->Pos_z;
  Pos = pOat->Z - pEat->Ofs_z + (Z2 < 0 ? D : -D);
  pEm->Pos_z = Pos;
  pEat->Z += Pos - Bak;
  pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

OBJ_MODEL_WORK *Oma_get_on_om(ENEMY_WORK *pEm, AT_DATA *pEat) {
  OBJ_MODEL_WORK *pOm2;
  long W;
  long D;
  long Flg;

  for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++) {
    if ((pOm2->Be_flg & (BE_CLIMBABLE | BE_ACTIVE)) != (BE_CLIMBABLE | BE_ACTIVE)) {
      continue;
    }
    if (pOm2->Be_flg & BE_NO_OBA) {
      continue;
    }
    if (pEm->Pos_y != pOm2->Atd[0].Y - pOm2->Atd[0].At_h) {
      continue;
    }
    D = -(pEat->W >> 1);
    W = D + pOm2->Atd[0].W;
    D = D + pOm2->Atd[0].D;
    Flg = (ulong)(pOm2->Atd[0].X - pEat->X + W) > (ulong)(W * 2);
    if ((ulong)(pOm2->Atd[0].Z - pEat->Z + D) > (ulong)(D * 2)) {
      Flg |= 2;
    }
    if (!Flg) {
      return pOm2;
    }
  }
  return pEm->pOn_om;
}

void Oma_ob_pull2(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm, ulong Id, ulong Spd) {
  long X;
  long Z;
  long W;
  long D;
  long Flg;
  long Spd_x;

  if ((pEm->Be_flg & BE_NO_OMA) || (pOm->Be_flg & BE_NO_OBA)) {
    return;
  }
  X = pOm->Atd[0].X - pEm->Atd[0].X;
  Z = pOm->Atd[0].Z - pEm->Atd[0].Z;
  D = -(pEm->Atd[0].W >> 1);
  W = D + pOm->Atd[0].W;
  D = D + pOm->Atd[0].D;
  Flg = (ulong)(X + W) > (ulong)(W * 2);
  if ((ulong)(Z + D) > (ulong)(D * 2)) {
    Flg |= 2;
  }
  if (!Flg) {
    return;
  }
  if (Flg & 1) {
    Spd_x = Spd;
    if ((ulong)(Abs(X) - W) < Spd) {
      Spd_x = Abs(X) - W;
    }
    X = X < 0 ? Spd_x : -Spd_x;
    pEm->Pos_x -= X;
    pEm->Atd[0].X -= X;
  }
  if (Flg & 2) {
    if ((ulong)(Abs(Z) - D) < Spd) {
      Spd = Abs(Z) - D;
    }
    Z = Z < 0 ? Spd : -Spd;
    pEm->Pos_z -= Z;
    pEm->Atd[0].Z -= Z;
  }
}

ulong Omd_in_check(VECTOR *pVec, OBJ_MODEL_WORK *pOm, long R, ulong Flg) {
  long a;
  long b;
  long c;
  long d;
  long e;
  long f;

  a = pVec->vx - pOm->Atd[0].X;
  b = pVec->vz - pOm->Atd[0].Z;
  c = pOm->Atd[0].W + R;
  d = pOm->Atd[0].D + R;
  if ((ulong)(a + c) > (ulong)(c * 2) || (ulong)(b + d) > (ulong)(d * 2)) {
    return 0;
  }
  if (Flg) {
    e = pVec->vy - pOm->Atd[0].Y;
    f = pOm->Atd[0].At_h - 1;
    if (f < 0) {
      return 0;
    }
    if ((ulong)(e + f) > (ulong)(f * 2 + 1)) {
      return 0;
    }
  }
  return 1;
}

ulong Oma_obj_ck_all(VECTOR *pPos, ENEMY_WORK *pEm) {
  ENEMY_WORK *pEm2;
  ENEMY_WORK **ppEm;

  if (pEm->Be_flg & BE_NO_OBA) {
    return 0;
  }
  for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
    pEm2 = *ppEm;
    if (pEm != pEm2 && (pEm2->Be_flg & BE_ACTIVE) && Oba_ck_only(pPos, pEm, pEm2)) {
      return 1;
    }
  }
  return 0;
}

OBJ_MODEL_WORK *Oma_hit_ck_all(VECTOR *pV, ENEMY_WORK *pEm) {
  OBJ_MODEL_WORK *pOm;
  AT_DATA *pEat;
  long X;
  long Y;
  long Z;
  long W;
  long H;
  long D;
  long R;

  if (pEm->Be_flg & BE_NO_OMA) {
    return 0;
  }
  pEat = pEm->Atd;
  R = pEat->W;
  for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
    if (pOm->Be_flg & BE_NO_OBA) {
      continue;
    }
    Y = pOm->Atd[0].X - pV->vy;
    H = pEat->At_h + pOm->Atd[0].At_h;
    if ((ulong)(Y + H) >= (ulong)(H * 2)) {
      continue;
    }
    X = pOm->Atd[0].X - pV->vx;
    Z = pOm->Atd[0].Z - pV->vz;
    W = R + pOm->Atd[0].W;
    D = R + pOm->Atd[0].D;
    if ((ulong)(X + W) < (ulong)(W * 2) && (ulong)(Z + D) < (ulong)(D * 2)) {
      return pOm;
    }
  }
  return 0;
}

void Om_Jump_ck(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  VECTOR Jump_pos;

  Sv = Oma_pull_Sv;
  return;
  ApplyMatrix(&pEm->Workm, &Sv, &Jump_pos);
}

void Om_init(ulong Om_no, struct MODEL_GFX *pTmd_adr) {
  OBJ_MODEL_WORK *pOm;
  short *pT;
  OM_TBL_ITEM *pI;
  OM_TBL_GROUP *pG;
  short Key;
  long n;
  uchar *p;

  pOm = &G.Ob_model[Om_no];
  pOm->Gw.pTex = pTmd_adr->pTex;
  pOm->Gw.pHandle = pTmd_adr->pHandle;
  pOm->Gw.pVtx = pTmd_adr->pVtx;
  pOm->Gw.pTmd = pTmd_adr->pTmd;
  pOm->Gw.Tex_w = pTmd_adr->Tex_w;
  pOm->Gw.Tex_h = pTmd_adr->Tex_h;
  pOm->Gw.Poly_rgba = pTmd_adr->Poly_rgba;
  pOm->Gw.pModel = pTmd_adr->pModel;
  pOm->Parts.pTex = pTmd_adr->pTex;
  pOm->Parts.pHandle = pTmd_adr->pHandle;
  pOm->Parts.pVtx = pTmd_adr->pVtx;
  pOm->Parts.pTmd = pTmd_adr->pTmd;
  pOm->Parts.Tex_w = pTmd_adr->Tex_w;
  pOm->Parts.Tex_h = pTmd_adr->Tex_h;
  pOm->Parts.Poly_rgba = pTmd_adr->Poly_rgba;
  pOm->Parts.pModel = pTmd_adr->pModel;
  if (pOm->Gw.pTmd) {
    pOm->Parts.pModel = (ulong)((OM_TBL_HEAD *)pOm->Gw.pTmd)->pGroup;
    G.pFree_work = Model_vtx_alloc(&pOm->Gw, G.pFree_work);
  } else {
    pOm->Parts.pModel = 0;
  }
  pT = (short *)Om_room_tbl;
  pOm->Parts.pTex = pTmd_adr->pTex;
  pOm->Parts.pHandle = pTmd_adr->pHandle;
  SET_ROUTINE(pOm, 0, 0, 0, 0);
  pOm->Poly_rgb = 0x808080;
  pOm->Gw.Poly_rgba = -1;
  Key = ((G.Stage_no + 1) << 12) + (G.Room_no << 4);
  ((OM_ROOM_TBL *)pOm->Work)->Val = 0;
  for (; pT[0] != -1; pT += 4) {
    if (pT[0] == Key && Om_no == pT[1]) {
      *(long **)&pOm->Work[4] = (long *)(pT + 2);
      pOm->Id = OM_ID_SCROLL;
      break;
    }
  }
  if (pOm->Id == OM_ID_SCROLL) {
    pG = ((OM_TBL_HEAD *)pOm->Gw.pTmd)->pGroup;
    pI = pG->pItem;
    pG->pCur = pI;
    if (pOm->Gw.pVtx) {
      memcpy((void *)pOm->Gw.pVtx, pI->pRec, pI->n << 4);
    }
    n = pI->n;
    p = pI->pRec;
    while (--n != -1) {
      p[12] = 0xff;
      p[13] = 0xff;
      p[14] = 0xff;
      p[15] = 0xff;
      p += 16;
    }
  }
}
