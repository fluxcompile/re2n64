#include "common/common.h"
#include "block21/em2a.h"

ulong Ty_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, &Ty_jh0_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, &Ty_jh1_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, &Ty_jh2_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, &Ty_jh3_head, Mem_top);
  return Jh_set(pEm, pEm->pSin_parts_ptr, &Ty_jh4_head, Mem_top);
}

void Ty_Jh_move(ENEMY_WORK *pEm) {
  MulJh(pEm, pEm->pSin_parts_ptr, &Ty_jh0_head);
  MulJh(pEm, pEm->pSin_parts_ptr, &Ty_jh1_head);
  MulJh(pEm, pEm->pSin_parts_ptr, &Ty_jh2_head);
  MulJh(pEm, pEm->pSin_parts_ptr, &Ty_jh3_head);
  MulJh(pEm, pEm->pSin_parts_ptr, &Ty_jh4_head);
  Jh_sort(pEm, pEm->pSin_parts_ptr);
}

long Em2a_Att_ck(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis) {
  PARTS_W *pP_ptr;
  VECTOR *pPos = (VECTOR *)&G.Player.Pos_x;
  ulong L;

  pP_ptr = (PARTS_W *)(Parts_no * sizeof(PARTS_W) + (ulong)pEm->pSin_parts_ptr);
  L = SquareRoot0((pPos->vx - pP_ptr->Workm.t[0]) * (pPos->vx - pP_ptr->Workm.t[0]) +
                  (pPos->vz - pP_ptr->Workm.t[2]) * (pPos->vz - pP_ptr->Workm.t[2]));
  EM2A_FP(pEm)->Pold_x = pP_ptr->Workm.t[0];
  EM2A_FP(pEm)->Pold_z = pP_ptr->Workm.t[2];
  if (pEm->Move_cnt >= Start && pEm->Move_cnt <= End && !pEm->Timer0 && L <= At_dis) {
    pEm->Timer0 = 1;
    return 1;
  }
  return 0;
}

long Att_ck2(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis, ulong At_w) {
  PARTS_W *pP_ptr;
  ENEMY_WORK *pPl;
  short Old_x;
  short Old_z;
  ulong L;
  long Dir0;
  long Dir1;
  long Tmp;
  long W;

  pP_ptr = pEm->pSin_parts_ptr;
  Old_x = EM2A_FP(pEm)->Pold_x;
  Old_z = EM2A_FP(pEm)->Pold_z;
  EM2A_FP(pEm)->Pold_x = pP_ptr[Parts_no].Workm.t[0];
  EM2A_FP(pEm)->Pold_z = pP_ptr[Parts_no].Workm.t[2];
  pPl = (ENEMY_WORK *)&G.Player;
  if (pEm->Move_cnt < Start || pEm->Move_cnt > End) {
    return 0;
  }
  L = SquareRoot0((pEm->Pos_x - pP_ptr[Parts_no].Workm.t[0]) * (pEm->Pos_x - pP_ptr[Parts_no].Workm.t[0]) +
                  (pEm->Pos_z - pP_ptr[Parts_no].Workm.t[2]) * (pEm->Pos_z - pP_ptr[Parts_no].Workm.t[2]));
  Dir0 = SquareRoot0((pEm->Pos_x - Old_x) * (pEm->Pos_x - Old_x) + (pEm->Pos_z - Old_z) * (pEm->Pos_z - Old_z));
  W = At_w + 500;
  L += Dir0 + W;
  L >>= 1;
  if (pEm->Timer0 || pEm->L_pl >= L) {
    return 0;
  }
  Dir0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, Old_x, Old_z);
  Dir1 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pP_ptr[Parts_no].Workm.t[0], pP_ptr[Parts_no].Workm.t[2]);
  if (Dir1 < Dir0) {
    Tmp = Dir0;
    Dir0 = Dir1;
    Dir1 = Tmp;
  }
  Dir1 = (Dir1 - Dir0) & 0xfff;
  if (Dir1 >= 0x800) {
    Dir0 = Dir1 + Dir0 - 0x1000;
    Dir1 = 0x1000 - Dir1;
  }
  Dir0 -= At_dis;
  Dir1 += At_dis * 2;
  Tmp = (Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z) - Dir0) & 0xfff;
  if (Tmp > 0 && Tmp < Dir1) {
    pEm->Timer0 = 1;
    return 1;
  }
  return 0;
}

void Em2a_add_dm(ulong Att) {
  if (Pl_life_down(Att, LIFE_DOWN_CAN_KILL) & LIFE_DEAD) {
    SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
  }
}

ulong S_rnd(uchar N, ulong *pBuf, ulong *pBuf2) {
  long Ck;

  if (*pBuf > 32 || --*pBuf == 0) {
    *pBuf = N;
    *pBuf2 = 0x80000000 >> (Rnd() & 0xff) % (ulong)N;
  }
  Ck = *pBuf2;
  *pBuf2 <<= 1;
  return (ulong)Ck >> 31;
}

long Get_dir_pl(ENEMY_WORK *pEm) {
  short Dir;
  PLAYER_WORK *pPl = &G.Player;

  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);
  Dir = (Dir - pEm->Cdir_y) & 0xfff;
  if (Dir > 0x800) {
    Dir |= 0xf000;
  }
  return Dir;
}

void Pl_dm_set_normal(ENEMY_WORK *pEm) {
  ENEMY_WORK *pPl;

  pPl = (ENEMY_WORK *)&G.Player;
  SET_ROUTINE(pPl, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
  pPl->Routine_1 += Cdir_ck(pPl, pEm);
  pPl->pEnemy_ptr = pEm;
}

void Pl_dm_set(ENEMY_WORK *pEm, SVECTOR *pSv, ulong Parts_no) {
  ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
  PARTS_W *pP_ptr;

  SET_ROUTINE(pPl, RT_EM_DAMAGE, EM2A_PL_HIT_FRONT, 0, 0);
  pP_ptr = &pEm->pSin_parts_ptr[Parts_no];
  if (((Direction_ck(pSv->vx, pSv->vz, pPl->Old_x, pPl->Old_z) - pPl->Cdir_y + 0x400) & 0xfff) < 0x800) {
    Goto01(pPl, pEm->Cdir_y, 0x200);
    pSv->vx = pPl->Pos_x + (pP_ptr->Workm.t[0] - pSv->vx);
    pSv->vz = pPl->Pos_z + (pP_ptr->Workm.t[2] - pSv->vz);
    pPl->Routine_1++;
  } else {
    Goto01(pPl, pEm->Cdir_y - 0x800, 0x200);
    pSv->vx = pPl->Pos_x - (pP_ptr->Workm.t[0] - pSv->vx);
    pSv->vz = pPl->Pos_z - (pP_ptr->Workm.t[2] - pSv->vz);
  }
  pPl->pEnemy_ptr = pEm;
  pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
  pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

void Dm_eff(ENEMY_WORK *pEm) {
  EM2A_FP(pEm)->Dm_eff_rtn = 0;
  switch (EM2A_FP(pEm)->Dm_wep) {
    case 1:
      break;
    case 2:
    case 3:
    case 4:
      Dm_eff_blood(pEm, 1, 0, 6, 0x1000, 3);
      break;
    case 5:
    case 6:
      Dm_eff_blood(pEm, 1, 0, 6, 0x1600, 3);
      break;
    case 7:
      Dm_eff_blood(pEm, 4, 0, 6, 0x1500, 3);
      Dm_eff_blood(pEm, 2, 0, 6, 0x1400, 2);
      break;
    case 8:
      Dm_eff_blood(pEm, 4, 0, 6, 0x1500, 3);
      Dm_eff_blood(pEm, 4, 0, 6, 0x1400, 2);
      break;
    case 9:
      Dm_eff_blood(pEm, 5, 5, 4, 0x1000, 3);
      break;
    case 10:
      Dm_eff_flame(pEm);
      break;
    case 11:
      Dm_eff_blood(pEm, 5, 4, 9, 0x1500, 3);
      break;
    case 12:
      break;
    case 13:
      Dm_eff_blood(pEm, 1, 0, 6, 0x1000, 3);
      break;
    case 14:
      Dm_eff_spark(pEm);
      break;
    case 16:
      Dm_eff_blood(pEm, 5, 5, 4, 0x1600, 3);
      break;
    case 15:
    case 18:
      Dm_eff_0f(pEm);
      break;
    case 17:
    case 19:
      break;
  }
}

void Dm_eff_blood(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, ulong Atr) {
  DM_ESP *pEsp;
  SVECTOR Svec;
  PARTS_W *pParts;
  ulong Ofs;
  ulong Mask;
  ulong i;

  Ofs = 0;
  pParts = pEm->pSin_parts_ptr;
  Mask = 36;
  if (Atr & 2) {
    Ofs = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) ? 18 : 0;
    Mask = 18;
  }
  if (Atr & 1) {
    Mask = 6;
    Ofs += (uchar)DMG_ZONE(pEm->Damage_no) * 6;
  }
  while (No--) {
    i = Ofs + (Rnd() & 0xff) % Mask;
    pEsp = &Blood_tbl[i];
    Esp_call(ESP_BIT(Id, Type, Zoom), pEm->Cdir_y + pEsp->Dir_y, &pParts[pEsp->Parts].Workm, (SVECTOR *)pEsp);
  }
}

void Dm_eff_0f(ENEMY_WORK *pEm) {
  switch (EM2A_FP(pEm)->Dm_eff_rtn) {
    case 0:
      Damage_no = pEm->Damage_no;
      Dm_eff_blood(pEm, 1, 0, 6, 0x1000, 3);
      EM2A_FP(pEm)->Dm_eff_func = Dm_eff_0f;
      EM2A_FP(pEm)->Dm_eff_rtn++;
      break;
    case 4:
    case 7:
    case 10:
      Damage_old = pEm->Damage_no;
      pEm->Damage_no = Damage_no;
      if (G.Key & KEY_FIRE) {
        Dm_eff_blood(pEm, 1, 0, 6, 0x1000, 3);
      }
      pEm->Damage_no = Damage_old;
      if (EM2A_FP(pEm)->Dm_eff_rtn == 10) {
        EM2A_FP(pEm)->Dm_eff_func = 0;
      }
    default:
      EM2A_FP(pEm)->Dm_eff_rtn++;
      break;
  }
}

void Dm_eff_disp(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, DM_ESP *pEsp) {
  PARTS_W *pParts;
  MATRIX *pMat;

  pParts = pEm->pSin_parts_ptr;
  while (No--) {
    pMat = &pParts[pEsp->Parts].Workm;
    Esp_call(ESP_BIT(Id, Type, Zoom + (Rnd() & 0xff) * 2), pEm->Cdir_y + pEsp->Dir_y, pMat, (SVECTOR *)pEsp);
    pEsp++;
  }
}

void Dm_eff_flame(ENEMY_WORK *pEm) {
  DM_ESP *pEsp;
  PARTS_W *pParts;
  ulong No;
  MATRIX *pMat;

  pParts = pEm->pSin_parts_ptr;
  pEsp = Flame_tbl;
  for (No = 0; No < 7; No++) {
    pMat = &pParts[pEsp->Parts].Workm;
    Esp_call(ESP_BIT(ESP_FIRE, 0x4, pEsp->Dir_y), pEm->Cdir_y, pMat, (SVECTOR *)pEsp);
    pEsp++;
  }
}

void Dm_eff_spark(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  MATRIX *pMat;

  pParts = pEm->pSin_parts_ptr;
  if (!EM2A_FP(pEm)->Dm_eff_rtn) {
    pEsp2 = Spark_tbl;
    EM2A_FP(pEm)->Dm_eff_func = Dm_eff_spark;
    EM2A_FP(pEm)->Dm_eff_rtn++;
  } else {
    do {
      if (!(pEsp2->Next_flg & 2)) {
        pMat = &pParts[pEsp2->Parts].Workm;
        Esp_call(ESP_BIT(ESP_SPARK, 0x0, ((Rnd() & 0xff) << 1) + 0x1000), 0, pMat, (SVECTOR *)pEsp2);
      }
    } while (pEsp2++->Next_flg & 1);
    if (EM2A_FP(pEm)->Dm_eff_rtn == 24) {
      EM2A_FP(pEm)->Dm_eff_func = 0;
    }
    EM2A_FP(pEm)->Dm_eff_rtn++;
  }
}

void Goto00_r(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir) {
  short Dir;
  ushort Sa;

  Dir = (Direction_ck(pEm->Pos_x, pEm->Pos_z, Vec_x, Vec_z) + 0x800) & 0xfff;
  if (Add_dir & 0x8000) {
    Add_dir *= -1;
    Dir = (Dir + 0x800) & 0xfff;
  }
  Sa = (Add_dir + (Dir - pEm->Cdir_y)) & 0xfff;
  if (Sa < Add_dir * 2) {
    pEm->Cdir_y = Dir;
  } else {
    pEm->Cdir_y -= Add_dir;
    if (Sa <= 0x800) {
      pEm->Cdir_y += Add_dir << 1;
    }
  }
}

long Sca_escape(ENEMY_WORK *pEm) {
  short Dir;
  SCA_DATA *pSca;

  pSca = pEm->pSca_hit_data;
  if (!pSca) {
    return 1;
  }
  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pSca->X + (pSca->W >> 1),
                     pSca->Z + (pSca->D >> 1));
  Dir = (Dir - pEm->Cdir_y) & 0xfff;
  if (Dir > 0x800) {
    Dir |= 0xf000;
  }
  if (Dir > 0) {
    return -1;
  }
  return 1;
}
