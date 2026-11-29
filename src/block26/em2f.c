#include "common/common.h"
#include "block26/em2f.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
ulong Em2f_die_cnt = 0;
void (*Em2f_routine_0[8])() = {Em2f_Init, Em2f_Move, Em2f_Damage, Em2f_Die, Em2f_Scenario, 0, 0, Em2f_Dead};
void (*Mv_move_tbl[10])() = {Em2f_move_taiki, Em2f_move_taiki, Em2f_move_taiki, Em2f_move_atck, Em2f_move_neck,
                             Em2f_move_dmg,   Em2f_move_color, Em2f_move_ivyfall, Em2f_move_gas, Em2f_move_hole};
void (*move_atck_tbl[3])() = {move_atck00, move_atck10, move_atck20};
uchar atck_wait_tbl[8] = {8, 15, 8, 4, 8, 15, 8, 4};
void (*Em2f_dmg_tbl[6])() = {Em2f_dmg_down, Em2f_dmg_fall, Em2f_dmg_omake, Em2f_dmg_oki, Em2f_dmg_H2SO4, Em2f_dmg_bom};
void (*dmg_omake_tbl[2])() = {Em2f_dmg_omake00, Em2f_dmg_omake10};
void (*em2f_die_tbl[19])() = {Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml,
                              Em2f_Die_nml,
                              Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_fire, Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml,
                              Em2f_Die_nml,
                              Em2f_Die_nml, Em2f_Die_fire, Em2f_Die_nml, Em2f_Die_nml, Em2f_Die_nml};
EM20_BLOOD_TBL blood_id_tbl[6] = {{0x00, 0x11, 0x0000, 0x1000}, {0x00, 0x11, 0x0000, 0x0800},
                                  {0x04, 0x0F, 0x0008, 0x0C00},
                                  {0x06, 0x00, 0x0000, 0x1000}, {0x05, 0x06, 0x0000, 0x1000},
                                  {0x05, 0x06, 0x0000, 0x0800}};
JH_TBL Iv_jh0_tbl[10] = {{0, 0x1000}, {1, 0x1000}, {3, 0x1000},   {5, 0x1000},   {2, 0x834},
                         {4, 0x834},  {6, 0x834},  {18, 0x2BC}, {14, 0x2BC}, {10, 0x2BC}};
JH_HEAD Iv_jh0_head[1] = {{0, 1, 10, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {0, -883, 0, 0}, Iv_jh0_tbl}};
JH_TBL Iv_jh1_tbl[13] = {{17, 0xE00}, {13, 0xE00}, {9, 0xE00},  {19, 0xA00}, {15, 0xA00}, {11, 0xA00}, {16, 0x800},
                         {12, 0x800}, {8, 0x800},  {21, 0x200}, {20, 0x200}, {22, 0x200}, {7, 0}};
JH_HEAD Iv_jh1_head[1] = {{1, 2, 13, 0, 0, 0, 0, {0, -883, 0, 0}, 0, 0, 0, 0, {0, -1766, 0, 0}, Iv_jh1_tbl}};

void Em12f(ENEMY_WORK *pEm) {
  ENEMY_WORK *pIv;
  EM2E_FREE *pIfp;

  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (EM2F_FP(pEm)->No_atck) {
      EM2F_FP(pEm)->No_atck--;
    }
    (*Em2f_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (!EM2F_FP(pEm)->Set60A) {
      pIv = pEm->pEnemy_ptr;
      pIfp = EM2E_FP(pIv);
      if (EM2F_FP(pEm)->Col_flg && pIfp->Die_cnt) {
        Pcolor_dec(pEm);
      }
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x400);
  }
}

void Em2f_after(ENEMY_WORK *pEm) {
  Iv_Jh_move(pEm);
}

void Em2f_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  SET_ROUTINE(pEm, RT_MOVE, EM2F_MV_IDLE, 0, 0);
  pEm->Life = -1;
  pEm->Neck_flg = NECK_OFF;
  pEm->Neck_no = 0;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  EM2F_FP(pEm)->No_atck = 0;
  EM2F_FP(pEm)->Set_dirz = 0;
  EM2F_FP(pEm)->On_flg = 0;
  EM2F_FP(pEm)->Hit_flg = 0;
  EM2F_FP(pEm)->Col_flg = 0;
  EM2F_FP(pEm)->Sick_flg = 0;
  pEm->Be_flg |= (BE_NO_SHADOW | BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
  for (i = 1; i < 3; i++) {
    pP_ptr = &pEm->pSin_parts_ptr[i];
    pP_ptr->Be_flg |= PARTS_CULL;
  }
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_y = -500;
  pEm->Atd[0].At_w = 500;
  pEm->Atd[0].At_d = 500;
  pEm->Atd[0].At_h = 500;
  pEm->Atd[0].W = 500;
  pEm->Atd[0].D = 500;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Eff_at_r = 1200;
  *(ulong *)&pEm->Move_no = (Rnd() & 0xf) * 0x10000 + 0x700;
  pEm->Type |= TYPE_NO_TARGET;
  if (!(pEm->Type & 0xff)) {
    Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x320190, 0, (VECTOR *)pP_ptr->Workm.t);
    G.pFree_work = (uchar *)Iv_Jh_init(pEm, (ulong)G.pFree_work);
    Em2f_die_cnt = 0;
    pEm->Be_flg |= (BE_NO_DRAW | BE_NO_SHADOW);
    pEm->Type |= TYPE_SCE;
  } else {
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= PARTS_HIDE;
    pEm->pTafter_func = Em2f_after;
    EM2F_FP(pEm)->Set60A = 0;
    EM2F_FP(pEm)->No_jh = 0;
    if ((pEm->Type & 0xff) < 0x20) {
      pEm->Type |= TYPE_SCE;
      EM2F_FP(pEm)->Base_dir = pEm->Cdir_y = (Rnd() & 0xff) << 1;
      On_Ivyparts(pEm, 0);
    } else {
      pEm->Cdir_x = 0x400;
      pEm->Routine_1 = EM2F_MV_HOLE;
      EM2F_FP(pEm)->Set60A = 1;
      pEm->Be_flg |= (BE_JTG_HIGH | BE_JTG_MID | BE_NO_BLOOD);
      Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x320190, 0, (VECTOR *)pP_ptr->Workm.t);
      if (pEm->Type == 0x2021) {
        pEm->Life = -1;
      } else {
        pEm->Life = 1;
        pEm->Cdir_y = 0x800;
      }
    }
  }
}

void Em2f_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!(pEm->Type & 0xff)) {
    Em2f_Mv_dummy(pEm, Kan, Seq);
  } else {
    Em2f_Mv_move(pEm, Kan, Seq);
  }
}

void Em2f_Mv_dummy(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em2f_Mv_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar req;
  ENEMY_WORK *pIv;
  EM2E_FREE *pIfp;

  (*Mv_move_tbl[pEm->Routine_1])();
  if (!EM2F_FP(pEm)->Set60A) {
    pIv = pEm->pEnemy_ptr;
    pIfp = EM2E_FP(pIv);
    if (pIfp->Hand_req) {
      req = (pIfp->Hand_req & 0x7f) - 1;
      if (pEm->Routine_1 != req) {
        if (pIfp->Hand_req & EM2F_REQ_ONE_ARM) {
          if (pIfp->Req_att == EM2F_FP(pEm)->Hand_no) {
            Set_req(pEm, req);
          }
        } else if (EM2F_FP(pEm)->Att & pIfp->Req_att) {
          Set_req(pEm, req);
        }
      }
    }
  }
}

void Em2f_move_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    EM2F_FP(pEm)->Set_dirz = 0;
    EM2F_FP(pEm)->Set_dir = EM2F_FP(pEm)->Base_dir;
    *(ulong *)&pEm->Move_no = (pEm->Routine_1 << 24) + (EM2F_FP(pEm)->Hand_no << (pEm->Routine_1 + 2)) * 0x10000 +
        0x700;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  On_Ivyparts(pEm, 0);
}

void Em2f_move_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  PLAYER_WORK *pTg;

  (*move_atck_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  pIv = pEm->pEnemy_ptr;
  pTg = EM2E_FP(pIv)->Target_pl ? (PLAYER_WORK *)G.pEnemy[1] : &G.Player;
  if (pTg->Damage_cnt & DAMAGE_LOCK) {
    EM2F_FP(pEm)->Hit_flg = 1;
  }
  On_Ivyparts(pEm, 0);
}

void move_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Routine_2++;
  pEm->Timer0 = EM2F_FP(pEm)->Hand_no * 2 + (short)((Rnd() & 3) + 1);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
}

void move_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  PLAYER_WORK *pTg;
  short Dir;

  if (!--pEm->Timer0) {
    SET_MOTION(pEm, EM2F_MOT_LASH, 0, 7, 0);
    EM2F_FP(pEm)->Hit_flg = 0;
    pEm->Routine_2++;
    pIv = pEm->pEnemy_ptr;
    pTg = EM2E_FP(pIv)->Target_pl ? (PLAYER_WORK *)G.pEnemy[1] : &G.Player;
    Dir = pIv->Cdir_y;
    pEm->Timer1 = Dir;
    if (EM2F_FP(pEm)->Att == 3) {
      pEm->Timer1 += 0x400 + (Rnd() & 1) * 0x800;
    } else {
      pEm->Timer1 = Dir + (EM2F_FP(pEm)->Att & 2 ? 0x400 : -0x400);
    }
    pEm->Timer1 += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
}

void move_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  ulong chr_type;
  ulong eos;
  long Dirz;

  pIv = pEm->pEnemy_ptr;
  EM2F_FP(pEm)->Set_dir = pEm->Timer1 - pIv->Cdir_y;
  eos = Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  Em_seq_sound(pEm);
  chr_type = *pEm->pNow_seq;
  if (chr_type & EM2F_SEQ_HIT && !EM2F_FP(pEm)->Hit_flg) {
    EM2F_FP(pEm)->Hit_flg = Atck_hit_ck(pEm, 5);
  }
  if (!(chr_type & EM2F_SEQ_SWING_BACK)) {
    Dirz = EM2F_FP(pEm)->Set_dirz;
    EM2F_FP(pEm)->Set_dirz = EM2F_FP(pEm)->Att & 1 ? Dirz - 20 : Dirz + 20;
  } else {
    Dirz = EM2F_FP(pEm)->Set_dirz;
    EM2F_FP(pEm)->Set_dirz = EM2F_FP(pEm)->Att & 1 ? Dirz + 20 : Dirz - 20;
  }
  if (eos) {
    move_atck20_0(pEm);
  }
}

void move_atck20_0(ENEMY_WORK *pEm) {
  if (pEm->Routine_0 == RT_MOVE) {
    pEm->Routine_1 = EM2F_MV_READY;
    SET_ROUTINE_2_3(pEm, 0, 0);
    EM2F_FP(pEm)->Act_type &= 0x7f;
  }
}

void move_atck30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em2f_move_neck(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  EM2E_FREE *pIvf;
  PLAYER_WORK *pTg;

  pIv = pEm->pEnemy_ptr;
  pIvf = EM2E_FP(pIv);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM2F_MOT_THRASH) << 24) + (Rnd() & 7) * 0x10000 + 0x700;
      pTg = pIvf->Target_pl ? (PLAYER_WORK *)G.pEnemy[1] : &G.Player;
      pEm->Timer0 = Direction_ck((short)pEm->Pos_x, (short)pEm->Pos_z, (short)pTg->Pos_x, (short)pTg->Pos_z);
    case 1:
      EM2F_FP(pEm)->Set_dir = pEm->Timer0 - pIv->Cdir_y;
      EM2F_FP(pEm)->Set_dirz -= (Rnd() & 0x1f) | 0x100;
      if (EM2F_FP(pEm)->Set_dirz < -0x3ff) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      if (pIvf->Req_att) {
        pEm->Routine_2 = 3;
        *(ulong *)&pEm->Move_no = EM2F_FP(pEm)->Hand_no * 0x80000 + (EM2F_MOT_SWAY_WIDE << 24) + 0x700;
      }
      break;
    case 3:
      EM2F_FP(pEm)->Set_dir = pEm->Timer0 - pIv->Cdir_y;
      EM2F_FP(pEm)->Set_dirz += (Rnd() & 0x1f) | 0x100;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (EM2F_FP(pEm)->Set_dirz >= 0) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      break;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  On_Ivyparts(pEm, 0);
}

void Em2f_move_dmg(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    *(ulong *)&pEm->Move_no = (Rnd() & 7) * 0x10000 + (EM2F_MOT_THRASH << 24) + 0x700;
    EM2F_FP(pEm)->Set_dirz = 0;
    EM2F_FP(pEm)->Set_dir = EM2F_FP(pEm)->Base_dir;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    pEm->Routine_1 = EM2F_MV_READY;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
  On_Ivyparts(pEm, 0);
}

void Em2f_move_color(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM2F_FP(pEm)->Col_flg = 1;
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  EM2F_FP(pEm)->Act_type &= 0x7f;
  if (!EM2F_FP(pEm)->Sick_flg) {
    pEm->Routine_1 = EM2F_MV_READY;
  } else {
    pEm->Routine_1 = EM2F_MV_GAS;
  }
  SET_ROUTINE_2_3(pEm, 0, 0);
}

void Em2f_move_ivyfall(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM2F_FREE *pFp = EM2F_FP(pEm);

  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  pFp->Set_dirz = 0x400;
  On_Ivyparts(pEm, 0);
}

void Em2f_move_gas(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    EM2F_FP(pEm)->Sick_flg = 1;
    EM2F_FP(pEm)->Set_dirz = 0x400;
    *(ulong *)&pEm->Move_no = (Rnd() & 7) << 16;
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
    if (EM2F_FP(pEm)->Act_type == 1 && !EM2F_FP(pEm)->Col_flg) {
      SET_ROUTINE(pEm, RT_DAMAGE, 2, 0, 0);
      EM2F_FP(pEm)->No_atck = 0;
      pEm->Timer2 = 1;
    }
  }
  On_Ivyparts(pEm, 0);
}

void Em2f_move_hole(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    Em2f_move_hole00(pEm, Kan, Seq);
  } else {
    Em2f_move_hole10(pEm, Kan, Seq);
  }
  EM2F_FP(pEm)->Rno2_stk = pEm->Routine_2;
  EM2F_FP(pEm)->Rno3_stk = pEm->Routine_3;
  if (pEm->Sce_free0 == EM2F_CUE_DIE || (G.Room_enemy_flg & 0x10)) {
    pEm->Life = -1;
    SET_ROUTINE(pEm, RT_DIE, 10, 0, 0);
  }
}

void Em2f_move_hole00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM2F_MOT_SWAY_WIDE) << 24) + (Rnd() & 0xf) * 0x10000 + 0x700;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM2F_MOT_SWAY_WIDE) << 24) + 0x700;
  }
  if (pEm->Type != 0x2021 && !EM2F_FP(pEm)->No_atck && pEm->L_pl < 2000) {
    SET_ROUTINE_2_3(pEm, 1, 0);
  }
}

void Em2f_move_hole10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    SET_MOTION(pEm, EM2F_MOT_LASH, 0, 7, 0);
    pEm->Cdir_y = 0x400;
    EM2F_FP(pEm)->Hit_flg = 0;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, 0, 0);
    EM2F_FP(pEm)->No_atck = (Rnd() & 0xf) + 30;
    pEm->Cdir_y = 0x800;
  }
  Em_seq_sound(pEm);
  if (*pEm->pNow_seq & EM2F_SEQ_HIT && !EM2F_FP(pEm)->Hit_flg) {
    EM2F_FP(pEm)->Hit_flg = Atck_hit_ck(pEm, 1);
  }
}

void Em2f_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2f_dmg_tbl[pEm->Routine_1])();
}

void Em2f_dmg_down(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  long d;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = Rnd() & 1 ? 24 : -24;
      EM2F_FP(pEm)->Set_dir = EM2F_FP(pEm)->Base_dir;
      *(ulong *)&pEm->Move_no = EM2F_FP(pEm)->Hand_no * 0x80000 + (EM2F_MOT_SWAY_WIDE << 24) + 0xf00;
    case 1:
      d = EM2F_FP(pEm)->Set_dirz += pEm->Timer0;
      EM2F_FP(pEm)->Set_dir += 24;
      if (d < 0) {
        d = -d;
      }
      if (d > 0x3ff) {
        pEm->Routine_2 = 2;
        pEm->Timer0 = pEm->Timer0 > 0 ? 8 : -8;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      EM2F_FP(pEm)->Set_dir -= 8;
      EM2F_FP(pEm)->Set_dirz -= pEm->Timer0;
      pIv = pEm->pEnemy_ptr;
      if (pIv->Ground <= pEm->pSin_parts_ptr[2].Workm.t[1]) {
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 7) + 15;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 4;
        *(ulong *)&pEm->Move_no = EM2F_FP(pEm)->Hand_no * 0x10000 + 0x3000f00;
      }
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        if (EM2F_FP(pEm)->Act_type == 1 && !EM2F_FP(pEm)->Col_flg) {
          pEm->Routine_1 = EM2F_DM_LIE;
          SET_ROUTINE_2_3(pEm, 0, 0);
          EM2F_FP(pEm)->No_atck = 0;
          EM2F_FP(pEm)->Em_keep = 2;
        } else {
          pEm->Routine_2 = 5;
        }
      }
      break;
    case 5:
      break;
  }
  On_Ivyparts(pEm, 0);
}

void Em2f_dmg_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      EM2F_FP(pEm)->Set_dir = EM2F_FP(pEm)->Base_dir + 0x400;
      EM2F_FP(pEm)->Set_dirz = Rnd() & 1 ? 0x400 : -0x400;
      pEm->Spd_y = 40;
      *(ulong *)&pEm->Move_no = (Rnd() & 7) * 0x10000 + (EM2F_MOT_THRASH << 24) + 0x700;
      Set_blood(pEm, 0, 1);
    case 1:
      pEm->Pos_y += pEm->Spd_y;
      pEm->Spd_y += 40;
      if (pEm->Pos_y >= pEm->Ground) {
        pEm->Routine_2 = 2;
        pEm->Pos_y = pEm->Ground;
        *(ulong *)&pEm->Move_no = (Rnd() & 0x1f) * 0x10000 + (EM2F_MOT_SWAY_WIDE_SLOW << 24) + 0x700;
      }
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
}

void Em2f_dmg_omake(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pIv;
  EM2E_FREE *pIfp;

  pIv = pEm->pEnemy_ptr;
  pIfp = EM2E_FP(pIv);
  if (pEm->Routine_2 < 2) {
    (*dmg_omake_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  }
  if (EM2F_FP(pEm)->Sick_flg) {
    if (pIfp->Hand_req == EM2F_MV_COLOR + 1) {
      Em2f_move_color(pEm, Kan, Seq);
      pEm->Routine_0 = RT_MOVE;
      return;
    }
    if (pIfp->Hand_req == (EM2F_REQ_DAMAGE | (EM2F_DM_ACID + 1))) {
      Em2f_move_color(pEm, Kan, Seq);
      pEm->Routine_1 = EM2F_DM_ACID;
      SET_ROUTINE_2_3(pEm, 0, 0);
    }
  }
  On_Ivyparts(pEm, 0);
}

void Em2f_dmg_omake00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM2E_FREE *pIvf;

  pIvf = EM2E_FP(pEm->pEnemy_ptr);
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Timer0 = (Rnd() & 0x1f) + 30;
    case 1:
      if (pEm->Timer0-- == 1) {
        pEm->Routine_3 = 2;
        SET_MOTION(pEm, 3, 60, 7, 0);
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_3 = 0;
      }
      break;
  }
  if (pIvf->Target_pl ? (pEm->L_spl & 0x3fffffff) < 1000 : pEm->L_pl < 1000) {
    if (!EM2F_FP(pEm)->No_atck) {
      SET_ROUTINE_2_3(pEm, 1, 0);
    }
  }
}

void Em2f_dmg_omake10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong chr_type;
  short dir;
  long d;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM2F_MOT_LASH, 0, 7, 0);
      pEm->Timer0 = EM2F_FP(pEm)->Set_dir;
      pEm->Timer1 = EM2F_FP(pEm)->Set_dirz;
      pEm->Timer2 = 0;
      pEm->Timer3 = 0;
      EM2F_FP(pEm)->Set_dirz &= 0xfff;
      EM2F_FP(pEm)->Hit_flg = 0;
    case 1:
      dir = 0x800 - EM2F_FP(pEm)->Set_dirz;
      d = dir;
      if (dir < 0) {
        d = -dir;
      }
      if (d > 0x100) {
        dir = EM2F_FP(pEm)->Set_dirz + (dir > 0 ? 0x100 : -0x100);
        EM2F_FP(pEm)->Set_dirz = dir;
        pEm->Timer2++;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Em_seq_sound(pEm);
      chr_type = *pEm->pNow_seq;
      if (chr_type & EM2F_SEQ_HIT && !EM2F_FP(pEm)->Hit_flg) {
        EM2F_FP(pEm)->Hit_flg = Atck_hit_ck(pEm, 5);
      }
      if (chr_type & EM2F_SEQ_NEXT) {
        pEm->Routine_3 = 2;
      }
      break;
    case 2:
      if (!pEm->Timer3 && Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Timer3 = 1;
      }
      if (pEm->Timer2) {
        EM2F_FP(pEm)->Set_dirz += pEm->Timer1 > 0 ? -0x100 : 0x100;
        pEm->Timer2--;
      } else {
        pEm->Routine_3 = 3;
        EM2F_FP(pEm)->Set_dirz = pEm->Timer1;
        SET_MOTION(pEm, 3, 60, 7, 0);
      }
      break;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!pEm->Hokan_flg) {
        EM2F_FP(pEm)->Em_keep = EM2F_FP(pEm)->Hit_flg ? 0 : EM2F_FP(pEm)->Em_keep - 1;
        if (EM2F_FP(pEm)->Em_keep) {
          SET_ROUTINE_2_3(pEm, 0, 0);
          EM2F_FP(pEm)->No_atck = 60;
        } else {
          SET_ROUTINE_2_3(pEm, 2, 0);
        }
      }
      break;
  }
}

void Em2f_dmg_oki(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM2F_FREE *pFp;

  pFp = EM2F_FP(pEm);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pFp->Set_dirz = 0x400;
      *(ulong *)&pEm->Move_no = pFp->Hand_no * 0x80000 + 0xf00;
    case 1:
      pFp->Set_dirz -= 0x20;
      if (pFp->Set_dirz < 0) {
        pFp->Set_dirz = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM2F_MV_IDLE, 0, 0);
      }
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  On_Ivyparts(pEm, 0);
}

void Em2f_dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Size = 0x1000;
      pEm->Be_flg |= BE_SCALE;
      for (i = 0; i < 3; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb = 0x3f2f5f;
      }
      Set_blood(pEm, 0, 2);
      if (!EM2F_FP(pEm)->Sick_flg) {
        *(ulong *)&pEm->Move_no = (Rnd() & 7) * 0x10000 + (EM2F_MOT_THRASH << 24) + 0x700;
      }
    case 1:
      pEm->Size -= 0x20;
      if (pEm->Size < 0xa00) {
        pEm->Routine_2 = 2;
        pEm->Size = 0xa00;
        for (i = 0; i < 3; i++) {
          pP_ptr = &pEm->pSin_parts_ptr[i];
          RYU_FP(pP_ptr)->Gt3_y = 0;
          RYU_FP(pP_ptr)->Gt4_y = 0;
          RYU_FP(pP_ptr)->R_timer = 30;
          RYU_FP(pP_ptr)->Gt3_gy = 20;
          RYU_FP(pP_ptr)->Gt4_gy = 20;
          pP_ptr->Be_flg |= PARTS_RYU;
        }
      }
      if (!EM2F_FP(pEm)->Sick_flg) {
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      }
      break;
    case 2:
      break;
  }
  On_Ivyparts(pEm, 0);
}

void Em2f_dmg_bom(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP;
  ulong i;

  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    EM2F_FP(pEm)->No_jh = 1;
    for (i = 0; i < 3; i++) {
      pP = &pEm->pSin_parts_ptr[i];
      pP->Poly_rgb = 0x104010;
      Set_blood(pEm, i, 0);
    }
  }
}

void Em2f_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (EM2F_FP(pEm)->Set60A) {
    em2f_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
  }
}

void Em2f_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong W;
  ulong H;

  if (Em2f_die_cnt < 4) {
    Em2f_die_cnt++;
  } else {
    Flg_on(G.Room_flg, 20);
  }
  pEm->Life = 1;
  H = EM2F_FP(pEm)->Rno2_stk << 8;
  W = EM2F_FP(pEm)->Rno3_stk + 0x90000;
  *(ulong *)&pEm->Routine_0 = H + W + 0x1000000;
  Em2f_move_hole(pEm, Kan, Seq);
}

void Em2f_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;

  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    pEm->Size = 0x1000;
    pEm->Be_flg |= BE_SCALE;
    *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM2F_MOT_THRASH) << 24) + (Rnd() & 7) * 0x10000 + 0x700;
    pEm->Timer0 = 1;
    pEm->Cdir_y = 0x800;
    Em_dead_flg_on(pEm);
    if (!(G.Room_enemy_flg & 0x10)) {
      Snd_se_enem(EM2F_SE_BURN, pEm);
    }
    G.Room_enemy_flg |= 0x10;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  if (--pEm->Timer0 == 0) {
    pEm->Be_flg &= ~BE_SCALE;
    for (i = 0; i < 3; i++) {
      Set_blood(pEm, i, pEm->Size > 0x800 ? 4 : 5);
    }
    pEm->Timer0 = 12;
    pEm->Be_flg |= BE_SCALE;
  }
  Pcolor_dec(pEm);
  pEm->Size -= 0x20;
  if (pEm->Size < 0) {
    pEm->Size = 0;
    pEm->Type |= TYPE_SCE;
    SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
  }
}

void Em2f_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em2f_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Type |= 0x4400;
}

PARTS_W *Get_parts_pos(ENEMY_WORK *pTg, SVECTOR *pSv, ulong no) {
  PARTS_W *pP_ptr;

  pP_ptr = &pTg->pSin_parts_ptr[no];
  pSv->vx = pP_ptr->Workm.t[0];
  pSv->vy = pP_ptr->Workm.t[1];
  pSv->vz = pP_ptr->Workm.t[2];
  return pP_ptr;
}

void On_Ivyparts(ENEMY_WORK *pEm, ulong mode) {
  PARTS_W *pP_ptr;
  ENEMY_WORK *pTg;
  SVECTOR sv;
  SVECTOR sv2;
  MATRIX M;

  pTg = pEm->pEnemy_ptr;
  pP_ptr = Get_parts_pos(pTg, &sv, (pEm->Type & 0xff) - 1);
  pEm->Pos_x = sv.vx;
  pEm->Pos_y = sv.vy;
  pEm->Pos_z = sv.vz;
  sv.vx = pTg->Cdir_x + pP_ptr->Cdir_x;
  sv.vy = pTg->Cdir_y + pP_ptr->Cdir_y;
  sv.vz = pTg->Cdir_z + pP_ptr->Cdir_z;
  RotMatrix(&sv, &M);
  sv2.vx = EM2F_FP(pEm)->Set_fx;
  sv2.vy = EM2F_FP(pEm)->Set_fy;
  sv2.vz = EM2F_FP(pEm)->Set_fz;
  ApplyMatrixSV(&M, &sv2, &sv);
  pEm->Cdir_x = pTg->Cdir_x;
  pEm->Cdir_y = pTg->Cdir_y + EM2F_FP(pEm)->Set_dir;
  pEm->Cdir_z = pTg->Cdir_z + EM2F_FP(pEm)->Set_dirz;
  if (mode) {
    pEm->Cdir_x += pP_ptr->Cdir_x;
    pEm->Cdir_y += pP_ptr->Cdir_y;
    pEm->Cdir_z += pP_ptr->Cdir_z;
  }
}

long hit_ck_main(ENEMY_WORK *pEm, long pl, short dmg) {
  PARTS_W *pPt;
  PLAYER_WORK *pTg;
  long ck;
  long i;

  if (pl) {
    pTg = (PLAYER_WORK *)G.pEnemy[1];
  } else {
    pTg = &G.Player;
  }
  for (i = 1; i < 3; i++) {
    pPt = &pEm->pSin_parts_ptr[i];
    if (pTg->Life >= 0 && L_pos_ckXZ(&pTg->Pos_x, pPt->Workm.t, 700) && pEm->nFloor == pTg->nFloor) {
      if (pTg->Damage_cnt & DAMAGE_LOCK) {
        return -1;
      }
      if (!pl) {
        ck = Pl_life_down(dmg, LIFE_DOWN_NO_KILL);
      } else {
        ck = Spl_life_down(pEm, dmg, LIFE_DOWN_NO_KILL);
      }
      switch (ck) {
        case 1:
          G.Room_enemy_flg |= 0x20;
        case 0:
          Em2f_Pl_to_dmg(pTg, Cdir_ck(pEm, pTg));
          break;
        case 2:
          Em2f_Pl_to_die(pTg);
          break;
      }
      Snd_se_enem(EM2F_SE_HIT, pEm);
      return 1;
    }
  }
  return 0;
}

long Atck_hit_ck(ENEMY_WORK *pEm, short dmg) {
  long rep;

  if ((rep = hit_ck_main(pEm, 0, dmg))) {
    return rep;
  }
  if ((G.Status_flg & STAT_SUB_PLAYER) && (rep = hit_ck_main(pEm, 1, dmg))) {
    return rep;
  }
  return 0;
}

void Em2f_Pl_to_dmg(PLAYER_WORK *pPl, uchar dir) {
  pPl->Routine_0 = RT_DAMAGE;
  pPl->Routine_1 = dir;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
  pPl->Damage_cnt |= DAMAGE_LOCK;
  Rumble_pulse(3, 0);
  Rumble_set(4, 200, 3);
}

void Em2f_Pl_to_die(PLAYER_WORK *pPl) {
  pPl->Routine_0 = RT_DIE;
  pPl->Routine_1 = 0;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
}

void Set_req(ENEMY_WORK *pEm, uchar req) {
  if (!(req & EM2F_REQ_DAMAGE)) {
    pEm->Routine_1 = req;
    SET_ROUTINE_2_3(pEm, 0, 0);
  } else {
    *(ulong *)&pEm->Routine_0 = ((req & 0xf) << 16) + 0x2000000;
  }
}

void Pcolor_dec(ENEMY_WORK *pEm) {
  ulong p0;
  ulong p1;
  ulong p2;
  ulong i;
  PARTS_W *pP_ptr;

  for (i = 0; i < 3; i++) {
    pP_ptr = &pEm->pSin_parts_ptr[i];
    p0 = pP_ptr->Poly_rgb & 0xff;
    if (p0) {
      p0--;
    }
    p1 = pP_ptr->Poly_rgb & 0xff00;
    if (p1) {
      p1 -= 0x100;
    }
    p2 = pP_ptr->Poly_rgb & 0xff0000;
    if (p2 & 0xff0000) {
      p2 -= 0x10000;
    }
    pP_ptr->Poly_rgb = p2 | p1 | p0;
  }
}

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long dir;
  EM20_BLOOD_TBL *tbl;

  dir = pEm->Cdir_y;
  tbl = &blood_id_tbl[type];
  pP_ptr = &pEm->pSin_parts_ptr[parts];
  Sv.vx = 0;
  Sv.vy = 0;
  Sv.vz = 0;
  Esp_call(ESP_BIT(tbl->Id, tbl->Type, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
}

ulong Iv_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh0_head, Mem_top);
  return Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh1_head, Mem_top);
}

void Iv_Jh_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  if (!EM2F_FP(pEm)->No_jh) {
    pP_ptr = pEm->pSin_parts_ptr;
    MulJh(pEm, pP_ptr, Iv_jh0_head);
    MulJh(pEm, pP_ptr, Iv_jh1_head);
    Aida_Jh_sort(pEm);
  }
}
