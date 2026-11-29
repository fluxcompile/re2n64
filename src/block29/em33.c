#include "common/common.h"
#include "block29/em33.h"

typedef struct { uchar v[3]; } EM33_ME3_T;
typedef struct { uchar v[15]; } EM33_ME4_T;

static inline void Em33_blood2(ENEMY_WORK *pEm, uchar Parts, uchar Type) {
  SVECTOR Sv;

  Sv.vx = 300;
  Sv.vy = 0;
  Sv.vz = 0;
  Set_blood2(pEm, Parts, Type, &Sv);
  Sv.vx = -100;
  Set_blood2(pEm, Parts, Type, &Sv);
}

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
char Em33_me_tate = 0;
char Em33_me_yoko = 0;
short Em33_me_tate_mv = 0;
short Em33_me_yoko_mv = 0;
short Em33_me_tate_a = 0;
short Em33_me_yoko_a = 0;
char Em33_me_tate_d = 0;
char Em33_me_yoko_d = 0;
short touch_tbl[5][2] = {
  {13, 1700},
  {19, 1500},
  {6, 800},
  {9, 1200},
  {6, 1200},
};
short esc_rot_tbl[12] = {2048, 2560, 3072, 0, 1536, 1024, 3072, 3072, 1024, 1024, 3072, 0};
uchar dieblood_type_tbl[20] = {0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 0, 0, 0};
uchar blood_pos_tbl[4] = {24, 1, 3, 0};
uchar blood_rnd[12] = {23, 25, 26, 27, 2, 4, 17, 11, 2, 3, 2, 3};
uchar Mof_parts[8] = {2, 3, 6, 9, 10, 17, 18, 19};
void (*Em33_routine_0[8])() = {
  Em33_Init, Em33_Move, Em33_Damage, Em33_Die, Em33_Scenario, 0, 0, Em33_Dead,
};
void (*Em33_Move_tbl[10])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  Em33_Mv_tojo, Em33_Mv_taiki, Em33_Mv_walk, Em33_Mv_turn, Em33_Mv_atck, Em33_Mv_combo,
  Em33_Mv_critical, Em33_Mv_jump, Em33_Mv_yoro, Em33_Mv_ikaku,
};
void (*Mv_tojo_tbl[4])() = {
  Em33_Mv_tojo00, Em33_Mv_tojo10, Em33_Mv_tojo20, Em33_Mv_tojo30,
};
void (*Mv_atck_tbl[3])() = {
  Em33_Mv_atck00, Em33_Mv_atck10, Em33_Mv_atck20,
};
void (*Mv_combo_tbl[3])() = {
  Em33_Mv_combo00, Em33_Mv_combo10, Em33_Mv_combo20,
};
void (*Mv_critical_tbl[3])() = {
  Em33_Mv_critical00, Em33_Mv_critical10, Em33_Mv_critical20,
};
void (*Mv_jump_tbl[3])() = {
  Em33_Mv_jump00, Em33_Mv_jump10, Em33_Mv_jump20,
};
char down_dest_tbl[12] = {0, 2, 2, 10, 5, 5, 6, 10, 8, 8, 10, 0};
char jump_dest_tbl[2][121] = {
  {
    1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 0,
    1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0, 1,
    1, 0, 0, 1
  },
  {
    1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1,
    1, 0, 0, 1
  },
};
void (*em33_dmg_init[19])() = {
  Em33_dmg_nml, Em33_dmg_nml, Em33_dmg_nml, Em33_dmg_combo, Em33_dmg_mag, Em33_dmg_mag,
  Em33_dmg_nml, Em33_dmg_nml, Em33_dmg_fire, Em33_dmg_fire, Em33_dmg_H2SO4, Em33_dmg_nml,
  Em33_dmg_nml, Em33_dmg_spark, Em33_dmg_combo, Em33_dmg_fire, Em33_dmg_fire, Em33_dmg_combo,
  Em33_dmg_fire,
};
uchar yoro_tbl00[20] = {10, 10, 10, 10, 20, 10, 10, 10, 10, 40, 10, 10, 10, 20, 4, 4, 40, 4, 10, 10};
uchar yoro_tbl01[20] = {10, 10, 10, 10, 20, 10, 20, 40, 20, 40, 40, 10, 10, 40, 10, 20, 40, 4, 10, 10};
void (*Em33_sce_tbl[5])() = {
  Em33_sce00, Em33_sce10, Em33_sce20, Em33_sce30, Em33_sce40,
};
void (*pldamage_tbl[4])() = {
  Em33_pldmg_push, Em33_pldmg_push, Em33_pldmg_combo1, Em33_pldmg_combo1,
};
uchar catch_parts_tbl[4] = {9, 6, 21, 15};
void (*Mv_core_tbl[3])() = {
  Em33_Mv_core00, Em33_Mv_core10, Em33_Mv_core20,
};
EM20_BLOOD_TBL blood_id_tbl[10] = {
  {0, 1, 0, 6144},
  {0, 1, 0, 8192},
  {133, 4, 0, 6144},
  {133, 1, 0, 4096},
  {132, 7, 8, 4096},
  {132, 7, 8, 6144},
  {1, 6, 0, 8192},
  {134, 0, 0, 4096},
  {132, 4, 8, 6144},
  {0, 5, 0, 8192},
};

void Em133(ENEMY_WORK *pEm) {
  EM33_FREE *pFp;
  long Dx;
  long Dz;

  pFp = EM33_FP(pEm);
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (pFp->No_atck[0]) {
      pFp->No_atck[0]--;
    }
    if (pFp->No_atck[1]) {
      pFp->No_atck[1]--;
    }
    if (pFp->No_jump) {
      pFp->No_jump--;
    }
    if (pFp->No_fire) {
      pFp->No_fire--;
    }
    (*Em33_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Rot_neck_em(pEm, pEm->Cdir_y);
    if (pFp->Biri_cnt) {
      pFp->Biri_cnt--;
      Set_blood(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
      Set_blood(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
    }
    Em33_Mv_core(pEm, pFp);
    Em33_core_me_mv(pEm, &pEm->pSin_parts_ptr[11]);
    Em33_Mv_heart(pEm, pFp);
    Em33_magdmg(pEm);
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x400);
    Dx = pEm->Pos_x - pEm->Old_x;
    if (Dx < 0) {
      Dx = -Dx;
    }
    Dz = pEm->Pos_z - pEm->Old_z;
    if (Dz < 0) {
      Dz = -Dz;
    }
    if (Dx < 12 && Dz < 12 && (pEm->Sca_info & 1)) {
      EM33_FP(pEm)->Stay++;
    } else {
      EM33_FP(pEm)->Stay = 0;
    }
  }
}

void Em33_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  EM33_FREE *pFp;
  ulong i;

  SET_ROUTINE(pEm, RT_MOVE, EM33_MV_APPEAR, 0, 0);
  pFp = EM33_FP(pEm);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  for (i = 0; i < 12; i++) {
    pEm->Free[i] = 0;
  }
  pEm->Spd_x = 0;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  pEm->Life = G.System_flg & SYS_EASY ? 750 : 900;
  pFp->Dmg_stk = 40;
  pEm->Be_flg |= BE_JTG_MASK;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x6400640, 0, (VECTOR *)&pEm->Pos_x);
  pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
  pEm->Neck_flg = 0;
  pEm->Neck_no = 3;
  pP_ptr = &pEm->pSin_parts_ptr[3];
  NECK_FP(pP_ptr)->Add_dir_y = 64;
  NECK_FP(pP_ptr)->Add_dir_z = 16;
  NECK_FP(pP_ptr)->L_rot_y = 256;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->L_rot_z = 32;
  pP_ptr = pEm->pSin_parts_ptr;
  for (i = 0; i < 29; i++, pP_ptr++) {
    pP_ptr->Be_flg |= PARTS_CULL;
  }
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -2000;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 1100;
  pEm->Atd[0].At_d = 1100;
  pEm->Atd[0].At_h = 2000;
  pEm->Atd[0].W = 1200;
  pEm->Atd[0].D = 1200;
  pEm->Eff_at_r = 900;
  Em33_me_tate = 0;
  Em33_me_yoko = 0;
  Em33_me_tate_mv = 0;
  Em33_me_yoko_mv = 0;
  Em33_me_tate_a = 0;
  Em33_me_yoko_a = 0;
  Em33_me_tate_d = 0;
  Em33_me_yoko_d = 0;
  SET_MOTION(pEm, EM33_MOT_IDLE, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  G.pPldamage_Em[35] = Pldamage_Em133;
  G.pPldie_Em[35] = Pldie_Em133;
  switch (pEm->Type) {
    case EM33_TYPE_IDLE:
      pEm->Routine_1 = EM33_MV_IDLE;
      break;
    case TYPE_SCE | TYPE_NO_TARGET | EM33_TYPE_SCENE:
      SET_ROUTINE(pEm, RT_SCE, 0, 0, 0);
      break;
  }
  Set_sabun(pEm, 11, 0, 0);
}

void Em33_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp = EM33_FP(pEm);

  Em33_Move_tbl[pEm->Routine_1](pEm, Kan, Seq);
  pFp->Rno1_stk = pEm->Routine_1;
  pFp->Rno2_stk = pEm->Routine_2;
  pFp->Rno3_stk = pEm->Routine_3;
  pFp->Spdx_stk = pEm->Spd_x;
  pFp->Spdy_stk = pEm->Spd_y;
  pFp->Spdz_stk = pEm->Spd_z;
  Em33_yure_move(pEm);
}

void Em33_Mv_tojo(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Mv_tojo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em33_Mv_tojo00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    pEm->Sce_free1 = 0;
    SET_MOTION(pEm, EM33_MOT_APPEAR_WALK, 0, 15, 0);
    pEm->Neck_flg |= NECK_OFF;
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
    EM33_FP(pEm)->Heart_stop = 1;
    pEm->Be_flg |= BE_SCALE;
    pEm->Size = 3480;
    for (i = 0; i < 8; i++) {
      Set_sabun(pEm, Mof_parts[i], 0, 4095);
    }
    for (i = 20; i < 23; i++) {
      pP_ptr = &pEm->pSin_parts_ptr[i];
      pP_ptr->Be_flg |= PARTS_SCALE;
      pP_ptr->Size_x = 4096;
      pP_ptr->Size_y = 0;
      pP_ptr->Size_z = 4096;
    }
    Set_sabun(pEm, 11, 0, 4095);
    pEm->Damage_cnt |= DAMAGE_LOCK;
  }
  if (pEm->Sce_free0 == EM33_CUE_APPEAR_WALK) {
    SET_ROUTINE_2_3(pEm, 1, 0);
  }
}

void Em33_Mv_tojo10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spd_get(pEm, Kan, Seq, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Add_speedXZ(pEm, 0);
  if (pEm->Sce_free0 == EM33_CUE_APPEAR_STOP) {
    SET_ROUTINE_2_3(pEm, 2, 0);
  }
  Em_seq_sound(pEm);
}

ulong Mv_tojo20_0(ENEMY_WORK *pEm, ulong Kan, ulong Seq, short Rate) {
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pEm->Timer0 -= Rate;
  if (pEm->Timer0 < 0) {
    pEm->Timer0 = 0;
  }
  return ((ushort *)pEm->pNow_seq)[0];
}

void Mv_tojo20_1(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Timer0 -= 0x200;
  if (pEm->Timer0 < 0) {
    pEm->Timer0 = 0;
  }
  Set_sabun(pEm, 9, 0, pEm->Timer0);
  Set_sabun(pEm, 6, 0, pEm->Timer0);
}

void Em33_Mv_tojo20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong chr_type;

  switch (pEm->Routine_3) {
    case 0:
      if (pEm->Sce_free0 == EM33_CUE_APPEAR_MUTATE) {
        pEm->Routine_3 = 1;
      }
      break;
    case 1:
      pEm->Routine_3 = 2;
      SET_MOTION(pEm, EM33_MOT_MUTATE, 0, 15, 0);
      EM33_FP(pEm)->Core_rno0 = 1;
      EM33_FP(pEm)->Core_rno1 = 1;
      pEm->Timer0 = 31;
      pEm->Timer2 = 0;
    case 2:
      if (++pEm->Timer2 & 1) {
        Set_sabun(pEm, 10, 0, 4095);
        Set_sabun(pEm, 17, 0, 4095);
      } else {
        Set_sabun(pEm, 10, 0, 3840);
        Set_sabun(pEm, 17, 0, 3840);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Move_cnt = 0;
      if (!--pEm->Timer0) {
        pEm->Routine_3 = 3;
      }
      break;
    case 3:
      if (++pEm->Timer2 & 1) {
        Set_sabun(pEm, 10, 0, 4095);
        Set_sabun(pEm, 17, 0, 4095);
      } else {
        Set_sabun(pEm, 10, 0, 3840);
        Set_sabun(pEm, 17, 0, 3840);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (*pEm->pNow_seq & EM33_SEQ_NEXT) {
        pEm->Routine_3 = 4;
        pEm->Timer0 = 4095;
      }
      break;
    case 4:
      chr_type = Mv_tojo20_0(pEm, Kan, Seq, 384);
      Set_sabun(pEm, 17, 0, pEm->Timer0);
      if (++pEm->Timer2 & 1) {
        Set_sabun(pEm, 10, 0, 4095);
      } else {
        Set_sabun(pEm, 10, 0, 3584);
      }
      if (chr_type == 2) {
        pEm->Routine_3 = 5;
        pEm->Timer0 = 4095;
      }
      break;
    case 5:
      chr_type = Mv_tojo20_0(pEm, Kan, Seq, 256);
      Set_sabun(pEm, 10, 0, pEm->Timer0);
      if (chr_type == 3) {
        pEm->Routine_3 = 6;
        pEm->Timer0 = 4095;
        pEm->Timer1 = 4095;
      }
      break;
    case 6:
      if (++pEm->Timer2 & 1) {
        Set_sabun(pEm, 9, 0, 4095);
        Set_sabun(pEm, 6, 0, 4095);
        Set_sabun(pEm, 2, 0, 4095);
        Set_sabun(pEm, 3, 0, 4095);
        Set_sabun(pEm, 18, 0, 4095);
        Set_sabun(pEm, 19, 0, 4095);
      } else {
        Set_sabun(pEm, 9, 0, 3328);
        Set_sabun(pEm, 6, 0, 3328);
        Set_sabun(pEm, 2, 0, 3328);
        Set_sabun(pEm, 3, 0, 3328);
        Set_sabun(pEm, 18, 0, 3328);
        Set_sabun(pEm, 19, 0, 3328);
      }
      pEm->Timer1 -= 256;
      if (pEm->Timer1 < 0) {
        pEm->Routine_3 = 7;
        pEm->Timer1 = 4095;
        pEm->Timer0 = 4095;
        pEm->Timer3 = 4;
        Set_sabun(pEm, 11, 0, 0);
        break;
      }
      Set_sabun(pEm, 11, 0, pEm->Timer1);
      break;
    case 7:
      pEm->Size += ++pEm->Timer2 & 1 ? 30 : -30;
      pEm->Timer1 -= 1024;
      if (pEm->Timer1 < 0) {
        pEm->Timer1 = 0;
      }
      Set_sabun(pEm, 2, 0, pEm->Timer1);
      Set_sabun(pEm, 3, 0, pEm->Timer1);
      Set_sabun(pEm, 18, 0, pEm->Timer1);
      Set_sabun(pEm, 19, 0, pEm->Timer1);
      Mv_tojo20_1(pEm, Kan, Seq);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (!--pEm->Timer3) {
        pEm->Routine_3 = 8;
      }
      break;
    case 8:
      pEm->Size += ++pEm->Timer2 & 1 ? 30 : -30;
      Mv_tojo20_1(pEm, Kan, Seq);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_GROW) {
        pEm->Routine_3 = 9;
      }
      break;
    case 9:
      pEm->Size += 500;
      if (pEm->Size >= 4480) {
        pEm->Size = 4607;
        pEm->Routine_3 = 10;
      }
      Mv_tojo20_1(pEm, Kan, Seq);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 10:
      pEm->Size -= 5;
      if (pEm->Size < 4095) {
        pEm->Size = 4095;
      }
      Mv_tojo20_1(pEm, Kan, Seq);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_3 = 11;
        EM33_FP(pEm)->Heart_stop = 0;
        SET_MOTION(pEm, EM33_MOT_ROAR, 0, 15, 0);
        Snd_se_enem(EM33_SE_ROAR, pEm);
      }
      break;
    case 11:
      for (i = 20; i < 23; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Size_y += 256;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Size_y = 4095;
        }
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_3 = 12;
        pEm->Timer0 = 30;
      }
      break;
    case 12:
      if (!--pEm->Timer0) {
        pEm->Sce_free1 = EM33_SCE_DONE;
        SET_ROUTINE_2_3(pEm, 3, 0);
      }
      break;
  }
  Em_seq_sound(pEm);
}

void Em33_Mv_tojo30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    return;
  }
  pEm->Type &= 0xff;
  pEm->Be_flg &= ~BE_SCALE;
  pEm->Neck_flg &= ~NECK_OFF;
  for (i = 0; i < 8; i++) {
    Set_sabun(pEm, Mof_parts[i], 0, 0);
  }
  for (i = 20; i < 23; i++) {
    pP_ptr = &pEm->pSin_parts_ptr[i];
    pP_ptr->Be_flg &= ~PARTS_SCALE;
  }
  EM33_FP(pEm)->Core_rno0 = 0;
  EM33_FP(pEm)->Core_rno1 = 1;
  pEm->Routine_1 = EM33_MV_IDLE;
  SET_ROUTINE_2_3(pEm, 0, 0);
  pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
}

void Em33_Mv_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM33_MOT_IDLE, 0, 15, 0);
    pEm->Timer0 = 60;
    Snd_se_enem(EM33_SE_GROWL, pEm);
    pEm->Neck_flg &= ~NECK_OFF;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  if (!--pEm->Timer0) {
    pEm->Routine_1 = EM33_MV_WALK;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}

void Em33_Mv_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  short rot;
  ulong Flg;

  pTg = &G.Player;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = ((EM33_FP(pEm)->Status + EM33_MOT_WALK) << 24) + 0xf00;
      pEm->Neck_flg &= ~NECK_OFF;
      pEm->Spd_x = pEm->Spd_z = pEm->Spd_y = 0;
      EM33_FP(pEm)->Turn_on = 0;
      EM33_FP(pEm)->Stay = 0;
    case 1:
      Root_ck(pEm, &pTg->Pos_x, 0, 0);
      rot = pEm->L_pl > 5000 ? 32 : 24;
      if (pTg->Life >= 0) {
        pEm->Cdir_y += Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, rot);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (EM33_FP(pEm)->Stay > 20) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      EM33_FP(pEm)->Em_keep = esc_rot_tbl[(uchar)Guide_check(pEm->Pos_x, pEm->Pos_z)];
      pEm->Timer0 = 45;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      Flg = Die_move_rot(pEm, 16) || !--pEm->Timer0;
      if (Flg) {
        pEm->Routine_2 = 1;
        EM33_FP(pEm)->Stay = 0;
      }
      break;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Add_speedXZ(pEm, 0);
  Em_seq_sound(pEm);
  if (Mv_atck_ck(pEm) == -1) {
    Snd_se_enem(EM33_SE_GROWL, pEm);
  }
  Mv_turn_ck(pEm);
  Mv_jump_ck(pEm);
}

long Mv_atck_ck(ENEMY_WORK *pEm) {
  PLAYER_WORK *pTg;
  EM33_FREE *pFp;
  short dir;
  short range;
  short cnt;

  pTg = &G.Player;
  pFp = EM33_FP(pEm);
  dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 768);
  if (pTg->Life < 0) {
    return 0;
  }
  if (pTg->Life < 20 && !Cdir_ck(pEm, pTg)) {
    if (!pFp->No_atck[0] && !dir && pEm->L_pl < 3500) {
      pEm->Routine_1 = EM33_MV_CRITICAL;
      SET_ROUTINE_2_3(pEm, 0, 0);
      return 1;
    }
    return 0;
  }
  if (!pFp->Status) {
    if (pFp->No_atck[0] && pFp->No_atck[1]) {
      pFp->No_atck[Rnd() & 1] = 0;
      return -1;
    }
    if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 1) >= 0) {
      range = 4000;
      cnt = pFp->No_atck[0];
    } else {
      range = 3000;
      cnt = pFp->No_atck[1];
    }
    if (!cnt && !dir && pEm->L_pl < range) {
      pEm->Routine_1 = EM33_MV_ATTACK;
      SET_ROUTINE_2_3(pEm, 0, 0);
      return 1;
    }
  } else {
    if (pFp->No_atck[0]) {
      return 0;
    }
    if (!dir && pEm->L_pl < 3000) {
      pEm->Routine_1 = EM33_MV_COMBO;
      SET_ROUTINE_2_3(pEm, 0, 0);
      return 1;
    }
  }
  return 0;
}

void Em33_Mv_turn(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  EM33_FREE *pFp;
  short dir;

  pTg = &G.Player;
  pFp = EM33_FP(pEm);
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    *(ulong *)&pEm->Move_no = ((pFp->Status + EM33_MOT_WALK) << 24) + 0xf00;
    pFp->Em_keep = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 64);
    dir = pFp->Em_keep > 0 ? 1 : -1;
    if (pFp->Turn_keep == dir) {
      if (++pFp->Turn_rev >= 3) {
        pFp->Em_keep = -pFp->Em_keep;
        pFp->Turn_rev = 0;
      }
    }
    pFp->Turn_keep = dir;
    pEm->Timer0 = 32;
    pFp->Turn_on = 0;
    pEm->Neck_flg &= ~NECK_OFF;
  }
  pEm->Cdir_y += pFp->Em_keep;
  dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 64);
  if (!--pEm->Timer0 || !dir || !EM33_FP(pEm)->Em_keep) {
    pEm->Routine_1 = EM33_MV_WALK;
    SET_ROUTINE_2_3(pEm, 0, 0);
    Mv_atck_ck(pEm);
    Mv_jump_ck(pEm);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Em_seq_sound(pEm);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Em_seq_sound(pEm);
}

void Mv_turn_ck(ENEMY_WORK *pEm) {
  if (pEm->L_pl < 4500 && G.Player.Life >= 0) {
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400)) {
      if (5464 >> (Rnd() & 0xf) & 1 || EM33_FP(pEm)->Turn_on) {
        pEm->Routine_1 = EM33_MV_TURN;
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
    }
  }
}

void Em33_Mv_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong d0;

  (*Mv_atck_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  d0 = touch_tbl[EM33_FP(pEm)->Em_keep][0] + 1;
  if (pEm->Timer3) {
    Set_blood(pEm, d0, 1);
    Set_blood(pEm, d0 + 2, 1);
    pEm->Timer3--;
  }
}

void Em33_Mv_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;

  pFp = EM33_FP(pEm);
  pEm->Routine_2 = 1;
  if (!pEm->Routine_3) {
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1) >= 0) {
      pFp->Em_keep = 0;
    } else {
      pFp->Em_keep = 1;
    }
    pEm->Timer1 = 1 << (Rnd() & 0xf) & 0x5a0;
  }
  *(ulong *)&pEm->Move_no = ((pFp->Em_keep + EM33_MOT_SWING_R) << 24) + 0xf00;
  Spd_get(pEm, Kan, Seq, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pEm->Timer2 = 0;
  pEm->Timer3 = 0;
  pEm->Neck_flg |= NECK_OFF;
  pFp->Turn_rev = 0;
}

void Em33_Mv_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;
  PLAYER_WORK *pTg;
  ulong chr_type;
  ulong d0;
  ulong Flg;

  pFp = EM33_FP(pEm);
  pTg = &G.Player;
  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    chr_type = *pEm->pNow_seq;
    pEm->Routine_1 = EM33_MV_WALK;
    SET_ROUTINE_2_3(pEm, 0, 0);
    if (!pFp->Turn_on) {
      pFp->No_atck[pFp->Em_keep] = pEm->Timer2 + 10 + (Rnd() & 7);
    }
    Mv_turn_ck(pEm);
    Mv_kill_ck(pEm);
    pFp->Turn_on = 0;
    pFp->No_jump = (pEm->Timer2 << 2) + 60;
  } else {
    chr_type = *pEm->pNow_seq;
    if (!pEm->Routine_3 && pEm->Timer1 && (chr_type & EM33_SEQ_RETARGET)) {
      Flg = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 1088) && !(1440 >> (Rnd() & 0xf) & 1);
      if (Flg) {
        pEm->Routine_3 = 1;
        pFp->Turn_on = 1;
      } else {
        Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 64);
        SET_ROUTINE_2_3(pEm, 0, 1);
        pFp->Em_keep ^= 1;
      }
    }
  }
  Add_speedXZ(pEm, 0);
  Em_seq_sound(pEm);
  if (chr_type & EM33_SEQ_STRIKE && !pEm->Timer2 && Arm_atck_ck(pEm, pFp->Em_keep)) {
    Snd_se_enem(EM33_SE_HIT, pEm);
    pEm->Timer2 = 15;
    pEm->Timer3 = 3;
    Set_blood((ENEMY_WORK *)&G.Player, 8, 0);
  }
  d0 = touch_tbl[pFp->Em_keep][0] + 1;
  Arm_spark_ck(pEm, d0);
}

long Arm_spark_ck(ENEMY_WORK *pEm, uchar no) {
  PARTS_W *pP_ptr;
  short X;
  short Z;

  if (*pEm->pNow_seq & EM33_SEQ_ARM_SCRAPE) {
    if (Ck_schit(pEm, no, 100)) {
      pP_ptr = &pEm->pSin_parts_ptr[no];
      X = pP_ptr->Workm.t[0];
      Z = pP_ptr->Workm.t[2];
      if (X > -3700 && X < 15400 && Z > -22000 && Z < -11000) {
        Snd_se_enem(EM33_SE_SPARK, pEm);
        Set_blood(pEm, no - 1, 6);
        Set_blood(pEm, no, 6);
        Set_blood(pEm, no + 1, 6);
        return 1;
      }
    }
  }
  return 0;
}

void Em33_Mv_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;
  ulong d0;

  pFp = EM33_FP(pEm);
  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    d0 = pFp->Em_keep;
    if (!d0) {
      SET_MOTION(pEm, EM33_MOT_SWING_R, 46, 15, 0);
    } else {
      SET_MOTION(pEm, EM33_MOT_SWING_L, 38, 15, 0);
    }
    d0 = touch_tbl[d0][0] + 1;
    Set_blood(pEm, d0, 6);
    Set_blood(pEm, d0 + 1, 6);
    Set_blood(pEm, d0 + 2, 6);
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    pEm->Routine_1 = EM33_MV_WALK;
    SET_ROUTINE_2_3(pEm, 0, 0);
    pFp->No_atck[pFp->Em_keep] = 30;
    Mv_turn_ck(pEm);
    pFp->Turn_on = 0;
  }
}

void Mv_kill_ck(ENEMY_WORK *pEm) {
  if (G.Player.Life < 0) {
    pEm->Routine_1 = EM33_MV_IDLE;
    SET_ROUTINE_2_3(pEm, 0, 0);
    pEm->Be_flg |= (BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
  }
}

void Em33_Mv_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Mv_combo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em33_Mv_combo00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_COMBO, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      EM33_FP(pEm)->Em_keep = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      EM33_FP(pEm)->Turn_rev = 0;
      pEm->Neck_flg |= NECK_OFF;
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      pEm->Cdir_y += EM33_FP(pEm)->Em_keep;
      if (*pEm->pNow_seq & EM33_SEQ_HIT_NO) {
        if (Combo_atck_ck(pEm, 3)) {
          Snd_se_enem(EM33_SE_IMPALE, pEm);
          SET_ROUTINE_2_3(pEm, 1, 0);
          break;
        }
      }
      if (*pEm->pNow_seq & EM33_SEQ_RECOVER) {
        pEm->Routine_3 = 2;
        SET_MOTION(pEm, EM33_MOT_RECOVER, 0, 15, 0);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      }
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_1 = EM33_MV_WALK;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM33_FP(pEm)->Status = 0;
        EM33_FP(pEm)->No_atck[0] = 30;
        Snd_se_enem(EM33_SE_GROWL, pEm);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
  Em_seq_sound(pEm);
}

void Em33_Mv_combo10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong d0;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    pEm->Timer2 = 4;
    pEm->Timer3 = 4;
  }
  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    SET_ROUTINE_2_3(pEm, 2, 0);
  }
  Add_speedXZ(pEm, 0);
  Em_seq_sound(pEm);
  d0 = ((ushort *)pEm->pNow_seq)[0] & 7;
  if (d0 && pEm->Timer2 != d0 && Combo_atck_ck(pEm, d0 - 1)) {
    Snd_se_enem(d0 < 3 ? EM33_SE_HIT : EM33_SE_IMPALE, pEm);
    pEm->Timer2 = d0;
    pEm->Timer3 = 4;
  }
  if (pEm->Timer3) {
    d0 = touch_tbl[pEm->Timer2 - 1][0];
    if (pEm->Timer2 < 3) {
      Set_blood(pEm, d0 + 1, 1);
      Set_blood(pEm, d0 + 3, 1);
    } else {
      Set_blood(pEm, d0, 1);
    }
    pEm->Timer3--;
  }
  Arm_spark_ck(pEm, touch_tbl[pEm->Timer2][0] + 1);
}

void Em33_Mv_combo20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_ROAR, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Snd_se_enem(EM33_SE_ROAR, pEm);
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_3 = 2;
        pEm->Timer0 = 31;
        SET_MOTION(pEm, EM33_MOT_IDLE, 0, 63, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (!--pEm->Timer0) {
        pEm->Routine_1 = EM33_MV_WALK;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM33_FP(pEm)->Status = 0;
        EM33_FP(pEm)->No_atck[0] = 60;
        Mv_kill_ck(pEm);
      }
      break;
  }
}

void Em33_Mv_critical(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Mv_critical_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em33_Mv_critical00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;

  pTg = &G.Player;
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_ROAR, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      pEm->Neck_flg |= NECK_OFF;
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM33_SEQ_NEXT) {
        pEm->Routine_3 = 2;
        EM33_FP(pEm)->Em_keep = 0;
        if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 64)) {
          EM33_FP(pEm)->Em_keep = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 16);
        }
      }
      break;
    case 2:
      pEm->Routine_3 = 3;
      SET_MOTION(pEm, EM33_MOT_IMPALE, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 3:
      pEm->Cdir_y += EM33_FP(pEm)->Em_keep;
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM33_SEQ_STRIKE && Arm_touch_ck(pEm, 4)) {
        if (pTg->Life < 20 && !Cdir_ck(pEm, pTg)) {
          SET_ROUTINE_2_3(pEm, 1, 0);
          Snd_se_enem(EM33_SE_KILL, pEm);
          break;
        }
        if (Pl_life_down(10, LIFE_DOWN_CAN_KILL) != LIFE_DEAD) {
          Em33_Pl_to_dmg(Cdir_ck(pEm, &G.Player));
          Snd_se_enem(EM33_SE_IMPALE, pEm);
        } else {
          Em33_Pl_to_die();
          Snd_se_enem(EM33_SE_IMPALE, pEm);
        }
        Set_blood(pEm, 6, 1);
      }
      if (*pEm->pNow_seq & EM33_SEQ_STRIKE_END) {
        pEm->Routine_3 = 4;
      }
      break;
    case 4:
      pEm->Routine_3 = 5;
      SET_MOTION(pEm, EM33_MOT_RECOVER, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 5:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_1 = EM33_MV_WALK;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM33_FP(pEm)->Status = 0;
        EM33_FP(pEm)->No_atck[0] = 60;
        Snd_se_enem(EM33_SE_GROWL, pEm);
        Mv_kill_ck(pEm);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em33_Mv_critical10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PLAYER_WORK *pTg;
  ulong chr_type;
  ulong i;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    pTg = &G.Player;
    pEm->Be_flg |= BE_NO_OBA;
    pEm->Damage_cnt |= DAMAGE_LOCK;
    pTg->pEnemy_ptr = pEm;
    SET_ROUTINE(pTg, RT_EM_DIE, 0, 0, 0);
    pTg->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pTg->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pTg->Damage_cnt |= DAMAGE_LOCK;
    Set_base_pos((ENEMY_WORK *)pTg, Kan, Seq, 0);
    pTg->Cdir_y = pEm->Cdir_y + 2048;
    pTg->Be_flg |= (BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
    EM33_FP(pEm)->Core_rno0 = 1;
    EM33_FP(pEm)->Core_rno1 = 1;
    pP_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->Poly_rgb = 0xf0f3f;
    G.System_flg |= (SYS_PL_DEAD | SYS_EM_KILL);
  }
  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    SET_ROUTINE_2_3(pEm, 2, 0);
  }
  Add_speedXZ(pEm, 0);
  Em_seq_sound(pEm);
  chr_type = *pEm->pNow_seq;
  if (chr_type & EM33_SEQ_BLEED) {
    if (24570 >> (Rnd() & 0xf) & 1) {
      Set_blood(pEm, 6, Rnd() & 1);
    }
    if (6116 >> (Rnd() & 0xf) & 1) {
      Set_blood(pEm, 6, 9);
    }
  }
  if (chr_type & EM33_SEQ_DARKEN) {
    for (i = 14; i < 17; i++) {
      pP_ptr = &pEm->pSin_parts_ptr[i];
      pP_ptr->Poly_rgb = 0xf0f3f;
    }
    for (i = 20; i < 23; i++) {
      pP_ptr = &pEm->pSin_parts_ptr[i];
      pP_ptr->Poly_rgb = 0xf0f3f;
    }
  }
  if (chr_type & EM33_SEQ_BLEED_HEAVY) {
    Set_blood(pEm, 15, 1);
    Set_blood(pEm, 21, 1);
    if (6116 >> (Rnd() & 0xf) & 1) {
      Set_blood(pEm, 14, 0);
      Set_blood(pEm, 16, 0);
      Set_blood(pEm, 20, 0);
      Set_blood(pEm, 22, 0);
    }
  }
}

void Em33_Mv_critical20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_ROAR, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Snd_se_enem(EM33_SE_GROWL, pEm);
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_3 = 2;
        SET_MOTION(pEm, EM33_MOT_IDLE, 0, 255, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, 15);
      break;
  }
}

void Em33_Mv_jump(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Mv_jump_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em33_Mv_jump00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_JUMP, 0, 15, 0);
      pEm->Spd_x = SquareRoot0((5000 - pEm->Pos_x) * (5000 - pEm->Pos_x) +
                               (-16600 - pEm->Pos_z) * (-16600 - pEm->Pos_z)) / 17;
      pEm->Spd_y = -1354;
      pEm->Spd_z = 0;
      EM33_FP(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, 5000, -16600);
      EM33_FP(pEm)->Turn_rev = 0;
      pEm->Neck_flg |= NECK_OFF;
    case 1:
      Die_move_rot(pEm, 128);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_TAKEOFF) {
        pEm->Routine_3 = 2;
        pEm->Timer3 = 0;
        pEm->Be_flg |= BE_NO_SCA;
        EM33_FP(pEm)->Jump_flg = 1;
        pEm->Damage_cnt |= DAMAGE_LOCK;
        Snd_se_enem(EM33_SE_JUMP, pEm);
        Rumble_set(8, 100, 0);
      }
      break;
    case 2:
      Add_speedXYZ(pEm, 0, 0);
      if (!pEm->Timer3) {
        if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
          pEm->Timer3 = 1;
          pEm->Be_flg |= BE_NO_SHADOW;
        }
      }
      pEm->Spd_y += 80;
      if (pEm->Spd_y >= 0 && pEm->Pos_y >= -6000) {
        SET_ROUTINE_2_3(pEm, 1, 0);
        pEm->Pos_x = 5000;
        pEm->Pos_y = -6000;
        pEm->Pos_z = -16600;
        Snd_se_enem(EM33_SE_LAND_A, pEm);
        EM33_FP(pEm)->Yure_type = 28;
        EM33_FP(pEm)->Yure_time = 7;
        Rumble_set(8, 100, 0);
      }
      break;
  }
  pEm->nFloor = pEm->Pos_y / 1800;
}

void Em33_Mv_jump10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Abs;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    SET_MOTION(pEm, EM33_MOT_WALK, 0, 15, 0);
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
    pEm->Timer0 = SquareRoot0((5000 - G.Player.Pos_x) * (5000 - G.Player.Pos_x) +
                              (-16600 - G.Player.Pos_z) * (-16600 - G.Player.Pos_z)) >> 4;
    pEm->Type |= 0x4400;
  }
  Spd_get(pEm, Kan, Seq, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Abs = pEm->Spd_x;
  if (Abs < 0) {
    Abs = -Abs;
  }
  pEm->Timer0 -= Abs;
  if (pEm->Timer0 < 0) {
    SET_ROUTINE_2_3(pEm, 2, 0);
  }
}

void Em33_Mv_jump20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  ulong area;
  short *pBlk;

  pTg = &G.Player;
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM33_MOT_JUMP, 0, 15, 0);
      area = down_dest_tbl[(uchar)Guide_check(pTg->Pos_x, pTg->Pos_z)];
      pBlk = &G.pRoom->pBlock[area * 6] + 2;
      pEm->Dest_x = (pBlk[0] + pBlk[2]) >> 1;
      pEm->Dest_z = (pBlk[1] + pBlk[3]) >> 1;
      pEm->Spd_x = SquareRoot0((pEm->Dest_x - pEm->Pos_x) * (pEm->Dest_x - pEm->Pos_x) +
                               (pEm->Dest_z - pEm->Pos_z) * (pEm->Dest_z - pEm->Pos_z)) / 22;
      pEm->Spd_y = -852;
      pEm->Spd_z = 0;
      EM33_FP(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, pEm->Dest_x, pEm->Dest_z);
      pEm->Cdir_y = EM33_FP(pEm)->Em_keep;
      pEm->Be_flg |= BE_NO_PUSH;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_TAKEOFF) {
        pEm->Routine_3 = 2;
        pEm->Timer3 = 0;
        Snd_se_enem(EM33_SE_JUMP, pEm);
      }
      break;
    case 2:
      Add_speedXYZ(pEm, EM33_FP(pEm)->Em_keep - pEm->Cdir_y, 0);
      if (!pEm->Timer3) {
        if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
          pEm->Timer3 = 1;
        }
      }
      pEm->nFloor = pEm->Pos_y / 1800;
      pEm->Spd_y += 80;
      if (pEm->Spd_y >= 852 && pEm->Spd_x) {
        pEm->Be_flg &= ~(BE_NO_SHADOW | BE_NO_SCA | BE_NO_PUSH);
        pEm->Spd_x = 0;
        pEm->Cdir_y = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);
        pEm->Type &= ~0x4400;
      }
      if (pEm->Pos_y + 200 >= pEm->Ground) {
        pEm->Routine_3 = 3;
        SET_MOTION(pEm, EM33_MOT_LAND, 0, 3, 0);
        pEm->Timer2 = 1;
        EM33_FP(pEm)->Jump_flg = 0;
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
        pEm->Pos_x = pEm->Dest_x;
        pEm->Pos_y = pEm->Ground;
        pEm->Pos_z = pEm->Dest_z;
        pEm->nFloor = 0;
        pEm->Timer3 = 0;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Type &= ~0x4400;
        Rumble_set(8, 140, 0);
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        EM33_FP(pEm)->Jump_flg = 0;
        pEm->Routine_1 = EM33_MV_WALK;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM33_FP(pEm)->No_jump = 60;
        if (22506 >> (Rnd() & 0xf) & 1) {
          EM33_FP(pEm)->No_jump += 60;
        }
        Mv_kill_ck(pEm);
      }
      Em_seq_sound(pEm);
      if (*pEm->pNow_seq & EM33_SEQ_STRIKE && !pEm->Timer2 && Arm_atck_ck(pEm, 0)) {
        pEm->Timer2 = 1;
        pEm->Timer3 = 3;
        Snd_se_enem(EM33_SE_HIT, pEm);
        Set_blood((ENEMY_WORK *)&G.Player, 8, 0);
      }
      if (*pEm->pNow_seq & SEQF_EM_SE) {
        EM33_FP(pEm)->Yure_type = 29;
        EM33_FP(pEm)->Yure_time = 7;
      }
      Arm_spark_ck(pEm, 14);
      if (pEm->Timer3) {
        Set_blood(pEm, 14, 1);
        Set_blood(pEm, 16, 1);
        pEm->Timer3--;
      }
      break;
  }
}

long jump_ck_main(ENEMY_WORK *pEm, long Type) {
  ulong Pa;
  ulong Ea;
  char *pTbl;

  Pa = (uchar)Guide_check(G.Player.Pos_x, G.Player.Pos_z);
  Ea = (uchar)Guide_check(pEm->Pos_x, pEm->Pos_z);
  if (!Type) {
    pTbl = jump_dest_tbl[0];
  } else {
    pTbl = jump_dest_tbl[1];
  }
  return *(pTbl + Ea * 11 + Pa);
}

void Mv_jump_ck(ENEMY_WORK *pEm) {
  ulong Lim;

  if (G.Player.Life >= 0) {
    Lim = 450;
    if (G.System_flg & SYS_EASY) {
      Lim = 375;
    }
    if (!EM33_FP(pEm)->No_jump && !jump_ck_main(pEm, pEm->Life < Lim) && 416 >> (Rnd() & 0xf) & 1) {
      pEm->Routine_1 = EM33_MV_JUMP;
      SET_ROUTINE_2_3(pEm, 0, 0);
    }
  }
}

void Em33_Mv_yoro(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;

  pFp = EM33_FP(pEm);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM33_MOT_STAGGER, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Snd_se_enem(EM33_SE_GROWL, pEm);
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_NEXT) {
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        if (!jump_ck_main(pEm, 1)) {
          pFp->No_yoro = 0;
          SET_ROUTINE(pEm, RT_MOVE, EM33_MV_JUMP, 0, 0);
        } else {
          SET_ROUTINE_2_3(pEm, 2, 0);
        }
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM33_MV_WALK, 0, 0);
        pFp->No_yoro = 0;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em33_Mv_ikaku(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;

  pFp = EM33_FP(pEm);
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    pFp->Status = 2;
    SET_MOTION(pEm, EM33_MOT_ROAR, 0, 15, 0);
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
    Snd_se_enem(EM33_SE_ROAR, pEm);
    return;
  }
  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
    SET_ROUTINE(pEm, RT_MOVE, EM33_MV_WALK, 0, 0);
    pFp->No_yoro = 0;
  }
  Add_speedXZ(pEm, 0);
}

void Em33_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    Em33_dmg_nml00(pEm, Kan, Seq);
  } else {
    Em33_dmg_nml10(pEm, Kan, Seq);
  }
  Em33_yure_move(pEm);
}

void Em33_dmg_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp;
  short Lim;

  pFp = EM33_FP(pEm);
  (*em33_dmg_init[pEm->Routine_1 - 1])(pEm, Kan, Seq);
  pFp->Core_rno0 = 2;
  pFp->Core_rno1 = 0;
  if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
    Snd_se_enem(EM33_SE_HURT, pEm);
  }
  if (pEm->Routine_1 != ITEM_KNIFE) {
    Em33_blood2(pEm, blood_pos_tbl[DMG_ZONE(pEm->Damage_no)], dieblood_type_tbl[pEm->Routine_1 - 1]);
  }
  if (G.Player.Life < 20 || pFp->Jump_flg || pFp->No_yoro) {
    *(ulong *)&pEm->Routine_0 = ((pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk) + 0x1000000;
    Em33_Move(pEm, Kan, Seq);
    return;
  }
  Lim = G.System_flg & SYS_EASY ? 500 : 600;
  if (pEm->Life >= Lim) {
    pFp->Dmg_stk -= yoro_tbl00[pEm->Routine_1 - 1];
    if (pFp->Dmg_stk <= 0) {
      EM33_FP(pEm)->Turn_on = 0;
      pFp->Dmg_stk = 40;
      pFp->No_yoro = 1;
      SET_ROUTINE(pEm, RT_MOVE, EM33_MV_STAGGER, 0, 0);
      pEm->Spd_x = pFp->Spdx_stk;
      pEm->Spd_y = pFp->Spdy_stk;
      pEm->Spd_z = pFp->Spdz_stk;
      pFp->Rno1_stk = pEm->Routine_1;
      pFp->Rno2_stk = pEm->Routine_2;
      pFp->Rno3_stk = pEm->Routine_3;
      return;
    }
    *(ulong *)&pEm->Routine_0 = ((pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk) + 0x1000000;
    Em33_Move(pEm, Kan, Seq);
    return;
  }
  pFp->Dmg_stk -= yoro_tbl01[pEm->Routine_1 - 1];
  if (pFp->Dmg_stk <= 0) {
    EM33_FP(pEm)->Turn_on = 0;
    pFp->Dmg_stk = 40;
    if (!EM33_FP(pEm)->Status) {
      pFp->No_yoro = 1;
      SET_ROUTINE(pEm, RT_MOVE, EM33_MV_INTIMIDATE, 0, 0);
      pEm->Spd_x = pFp->Spdx_stk;
      pEm->Spd_y = pFp->Spdy_stk;
      pEm->Spd_z = pFp->Spdz_stk;
      pFp->Rno1_stk = pEm->Routine_1;
      pFp->Rno2_stk = pEm->Routine_2;
      pFp->Rno3_stk = pEm->Routine_3;
      return;
    }
    *(ulong *)&pEm->Routine_0 = ((pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk) + 0x1000000;
    Em33_Move(pEm, Kan, Seq);
    return;
  }
  *(ulong *)&pEm->Routine_0 = ((pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk) + 0x1000000;
  Em33_Move(pEm, Kan, Seq);
}

void Em33_dmg_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM33_FREE *pFp = EM33_FP(pEm);

  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
    SET_ROUTINE(pEm, RT_MOVE, EM33_MV_WALK, 0, 0);
    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
  }
  Add_speedXZ(pEm, 0);
}

void Em33_dmg_nml(void) {
}

void Em33_dmg_mag(ENEMY_WORK *pEm) {
  EM33_FP(pEm)->Mg_r0 = 1;
}

void Em33_dmg_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Set_blood(pEm, blood_rnd[DMG_ZONE(pEm->Damage_no) * 4 + (Rnd() & 3)], dieblood_type_tbl[pEm->Routine_1 - 1]);
}

void Em33_dmg_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;
  ulong max;
  long add;
  ulong Rno;

  Rno = pEm->Routine_1;
  if (Rno == 16) {
    if (EM33_FP(pEm)->No_fire) {
      return;
    }
    EM33_FP(pEm)->No_fire = 30;
  }
  add = DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW ? 4 : 0;
  max = Rno == 10 || Rno == 16 ? 6 : 3;
  for (i = 0; i < max; i++) {
    Set_blood(pEm, blood_rnd[(add + Rnd()) & 7], 2);
  }
}

void Em33_dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;
  ulong add;

  add = DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW ? 4 : 0;
  if (pEm->Routine_0 == RT_DAMAGE) {
    for (i = 0; i < 3; i++) {
      Set_blood(pEm, blood_rnd[add + (Rnd() & 7)], 4);
    }
  } else {
    for (i = 0; i < 4; i++) {
      Set_blood(pEm, blood_rnd[add + (Rnd() & 7)], 5);
    }
  }
}

void Em33_dmg_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_0 == RT_DAMAGE) {
    EM33_FP(pEm)->Biri_cnt = 15;
    Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
    Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
  } else {
    EM33_FP(pEm)->Biri_cnt = 45;
    Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
    Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
    Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 8);
  }
}

void Em33_magdmg(ENEMY_WORK *pEm) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  SVECTOR Sv2;
  MATRIX M;
  short Dir;
  PARTS_W *pP_ptr;

  switch (EM33_FP(pEm)->Mg_r0) {
    case 0:
      break;
    case 1:
      EM33_FP(pEm)->Mg_r0 = 2;
      EM33_FP(pEm)->Mg_t0 = 0;
      EM33_FP(pEm)->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    case 2:
      Sv0.vx = 0;
      Sv0.vy = Dir = EM33_FP(pEm)->Mg_dir;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = -(EM33_FP(pEm)->Mg_t0 * 100);
      Sv0.vy = 200;
      ApplyMatrixSV(&M, &Sv0, &Sv1);
      Sv0.vx = -100;
      Sv0.vy = -500;
      Sv0.vz = 0;
      if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
        Sv0.vy = 500;
      }
      ApplyMatrixSV(&M, &Sv0, &Sv2);
      pP_ptr = pEm->pSin_parts_ptr;
      Sv0.vx = pEm->Pos_x + Sv1.vx;
      Sv0.vy = pP_ptr[9].Workm.t[1] + Sv1.vy;
      Sv0.vz = pEm->Pos_z + Sv1.vz;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx + 128 - Rnd();
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz + 128 - Rnd();
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      if (EM33_FP(pEm)->Mg_t0 == 1) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x17d0), Dir + 2048, &GsIDMATRIX, &Sv0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0xc18), Dir + 2048, &GsIDMATRIX, &Sv0);
      }
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 1);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 1);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 3 + 128 - Rnd();
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 3 + 128 - Rnd();
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 2);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 2);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 5 + 128 - Rnd();
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 5 + 128 - Rnd();
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 6;
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 6;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM33_FP(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM33_FP(pEm)->Mg_t0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 7 + 128 - Rnd();
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 7 + 128 - Rnd();
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM33_FP(pEm)->Mg_t0 * 30 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      if (EM33_FP(pEm)->Mg_t0++ > 16) {
        EM33_FP(pEm)->Mg_r0 = 0;
      }
  }
}

long Die_move_rot(ENEMY_WORK *pEm, short rot) {
  short d0;

  d0 = EM33_FP(pEm)->Em_keep - (pEm->Cdir_y & 0xfff);
  if (Abs(d0) >= rot) {
    if (Abs(d0) >= 2048) {
      d0 = -d0;
    }
    pEm->Cdir_y += d0 > 0 ? rot : -rot;
    return 0;
  }
  return 1;
}

void Em33_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long d0;
  long d1;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM33_MOT_STAGGER, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      EM33_FP(pEm)->Em_keep = esc_rot_tbl[(uchar)Guide_check(pEm->Pos_x, pEm->Pos_z)];
      pEm->Timer2 = (EM33_FP(pEm)->Em_keep & 0x3ff) != 0;
      pEm->Timer0 = 45;
      pEm->Timer3 = 2;
      em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
      EM33_FP(pEm)->Jump_flg = 0;
      Snd_se_enem(EM33_SE_GROWL, pEm);
      pEm->Neck_flg |= NECK_OFF;
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM33_MOT_WALK_SLOW, 0, 15, 0);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
        pEm->Be_flg |= BE_NO_PUSH;
        break;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Die_move_rot(pEm, 16);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      d0 = EM33_FP(pEm)->Em_keep - (pEm->Cdir_y & 0xfff);
      if (pEm->Sca_info & 1) {
        d1 = d0;
        if (d0 < 0) {
          d1 = -d0;
        }
        if (d1 < 1024) {
          pEm->Routine_2 = 3;
          SET_MOTION(pEm, EM33_MOT_CROUCH, 0, 15, 0);
          Spd_get(pEm, Kan, Seq, 0);
          Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
          Snd_se_enem(EM33_SE_CROUCH, pEm);
          break;
        }
      }
      Em_seq_sound(pEm);
      Add_speedXZ(pEm, 0);
      break;
    case 3:
      Die_move_rot(pEm, 24);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM33_SEQ_NEXT) {
        pEm->Routine_2 = 4;
        SET_MOTION(pEm, EM33_MOT_CROUCH_IDLE, 0, 15, 0);
      }
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Hokan_flg = 15;
      }
      if (*pEm->pNow_seq & EM33_SEQ_NEXT && !--pEm->Timer3) {
        pEm->Routine_2 = 5;
        SET_MOTION(pEm, EM33_MOT_LEAP, 0, 15, 0);
        pEm->Be_flg |= (BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
      }
      break;
    case 5:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_TAKEOFF) {
        pEm->Routine_2 = 6;
        pEm->Timer3 = 0;
        pEm->Spd_x = 220;
        pEm->Spd_y = -1000;
        EM33_FP(pEm)->Jump_flg = 1;
        pEm->Be_flg |= BE_NO_SHADOW;
      }
      break;
    case 6:
      if (!pEm->Timer3) {
        if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
          pEm->Timer3 = 1;
        }
      }
      Add_speedXYZ(pEm, 0, 0);
      pEm->Spd_y += 160;
      d0 = pEm->Timer2 ? -1500 : -1600;
      if (pEm->Spd_y > 0 && pEm->Pos_y > d0) {
        pEm->Routine_2 = 7;
        pEm->Pos_y = d0;
        SET_MOTION(pEm, EM33_MOT_LAND_CROUCH, 0, 1, 0);
        Snd_se_enem(pEm->Timer2 ? EM33_SE_LAND_C : EM33_SE_LAND_B, pEm);
      }
      break;
    case 7:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(2))) {
        pEm->Routine_2 = 8;
        pEm->Spd_y = -900;
        SET_MOTION(pEm, EM33_MOT_LEAP_UP, 0, 3, 0);
        Snd_se_enem(EM33_SE_JUMP, pEm);
        Em_dead_flg_on(pEm);
      }
      break;
    case 8:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Add_speedXYZ(pEm, 0, 0);
      pEm->Spd_y += 160;
      if (pEm->Spd_y >= 0) {
        pEm->Routine_2 = 9;
        Snd_se_enem(14, pEm);
      }
      break;
    case 9:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_2 = 10;
      }
      break;
    case 10:
      pEm->Pos_y -= 180;
      if (pEm->Pos_y < -13000) {
        pEm->Routine_2 = 11;
      }
      break;
    case 11:
      pEm->Routine_2 = 12;
      break;
  }
  if (pEm->Routine_2 < 12) {
    if (!EM33_FP(pEm)->Jump_flg) {
      if (0x8000 >> (Rnd() & 0xf) & 1) {
        Set_blood(pEm, blood_pos_tbl[DMG_ZONE(pEm->Damage_no)], 0);
      }
    } else if (pEm->Pos_y >= -9999) {
      if (6116 >> (Rnd() & 0xf) & 1) {
        Set_blood(pEm, 1, 9);
        if (6116 >> (Rnd() & 0xf) & 1) {
          Set_blood(pEm, 2, 9);
        }
      }
    }
  }
  Em33_yure_move(pEm);
}

void Em33_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em33_sce_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em33_sce00(ENEMY_WORK *pEm) {
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    pEm->Sce_free1 = 0;
    SET_MOTION(pEm, EM33_MOT_JUMP_DOWN, 19, 15, 0);
    EM33_FP(pEm)->Core_rno0 = 1;
    EM33_FP(pEm)->Core_rno1 = 1;
    pEm->Be_flg |= BE_NO_SHADOW;
    pEm->Neck_flg |= NECK_OFF;
  }
  if (pEm->Sce_free0 == EM33_CUE_SCE_DROP_IN) {
    pEm->Routine_1 = 1;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}

void Em33_sce10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Spd_x = pEm->Spd_z = 0;
      pEm->Spd_y = 750;
      pEm->Timer3 = 0;
      pEm->Be_flg &= ~BE_NO_SHADOW;
    case 1:
      Add_speedXYZ(pEm, 0, 0);
      if (pEm->Pos_y + 950 >= pEm->Ground && !pEm->Timer3) {
        Snd_se_enem(EM33_SE_LAND_B, pEm);
        pEm->Timer3 = 1;
        EM33_FP(pEm)->Yure_type = 29;
        EM33_FP(pEm)->Yure_time = 10;
      }
      if (pEm->Pos_y + 200 >= pEm->Ground) {
        pEm->Routine_2 = 2;
        pEm->Pos_y = pEm->Ground;
        SET_MOTION(pEm, EM33_MOT_LAND, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM33_MOT_IDLE, 0, 15, 0);
      }
      break;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Sce_free0 == EM33_CUE_SCE_SWING) {
        pEm->Routine_1 = 2;
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
      break;
  }
  Em33_yure_move(pEm);
}

void Em33_sce20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong d0;

  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM33_MOT_SWING_R, 0, 15, 0);
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
    pEm->Timer3 = 0;
    return;
  }
  Spd_get(pEm, Kan, Seq, 0);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
    pEm->Routine_1 = 3;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
  Add_speedXZ(pEm, 0);
  Em_seq_sound(pEm);
  if (*pEm->pNow_seq & EM33_SEQ_STRIKE && !pEm->Routine_3) {
    pEm->Routine_3 = 1;
    Snd_se_enem(EM33_SE_HIT, pEm);
    pEm->Timer3 = 15;
  }
  d0 = touch_tbl[0][0] + 1;
  if (pEm->Timer3) {
    Set_blood(pEm, d0, 1);
    Set_blood(pEm, d0 + 2, 1);
    pEm->Timer3--;
  }
  Em33_yure_move(pEm);
}

void Em33_sce30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM33_MOT_IDLE, 0, 15, 0);
      pEm->Spd_y = -750;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Sce_free0 == EM33_CUE_SCE_JUMP_AWAY) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM33_MOT_JUMP, 0, 15, 0);
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (*pEm->pNow_seq & EM33_SEQ_TAKEOFF) {
        pEm->Routine_2 = 3;
        pEm->Timer3 = 0;
        EM33_FP(pEm)->Jump_flg = 1;
        Snd_se_enem(EM33_SE_JUMP, pEm);
      }
      break;
    case 3:
      Add_speedXYZ(pEm, 0, 0);
      if (!pEm->Timer3) {
        if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
          pEm->Timer3 = 1;
          pEm->Be_flg |= BE_NO_SHADOW;
        }
      }
      if (pEm->Pos_y < -9000) {
        pEm->Routine_1 = 4;
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
      break;
  }
  Em33_yure_move(pEm);
}

void Em33_sce40(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM33_MOT_IDLE, 0, 15, 0);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pEm->Sce_free1 = EM33_SCE_DONE;
}

void Pldamage_Em133(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*pldamage_tbl[pEm->Routine_1])(pEm, Seq, Kan);
}

void Em33_pldmg_push(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong dir;

  Kan = (ulong)pEm->pKan_t_ptr;
  Seq = (ulong)pEm->pSeq_t_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      dir = pEm->Routine_1;
      pEm->Neck_flg |= NECK_OFF;
      *(ulong *)&pEm->Move_no = ((dir + 3) << 24) + 0xf00;
      pEm->Spd_x = 600;
      pEm->Spd_y = pEm->Spd_z = 0;
      pEm->Timer0 = dir ? 0 : 2048;
      Snd_se_stad(((dir & 1) + 1) << 16 | 0x4000001, (VECTOR *)&pEm->Pos_x);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Neck_flg &= ~NECK_OFF;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
      Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y);
      pEm->Spd_x -= 90;
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
  }
}

void Em33_pldmg_combo1(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pE;
  PARTS_W *pP_ptr;
  ulong No;
  ulong *pKan;
  ulong *pSeq;

  pKan = pEm->pKan_t_ptr;
  pSeq = pEm->pSeq_t_ptr;
  if (pEm->Routine_2) {
    if (Joint_move(pEm, (ulong)pKan, (ulong)pSeq, JOINT_BLEND(16))) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Neck_flg &= ~NECK_OFF;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      return;
    }
  } else {
    pEm->Routine_2 = 1;
    pEm->Neck_flg |= NECK_OFF;
    *(ulong *)&pEm->Move_no = ((pEm->Routine_1 + 1) << 24) + 0xf00;
    Joint_move(pEm, (ulong)pKan, (ulong)pSeq, JOINT_BLEND(16));
    Snd_se_stad(SE_BIT(SE_CORE, pEm->Timer0 + 1, SE_3D), &pEm->Pos_x);
  }
  pE = pEm->pEnemy_ptr;
  No = EM33_SEQ_HOLD_PART(*pE->pNow_seq);
  if (No) {
    pP_ptr = &pE->pSin_parts_ptr[catch_parts_tbl[No - 1]];
    pEm->Pos_x = pP_ptr->Workm.t[0];
    pEm->Pos_z = pP_ptr->Workm.t[2];
  }
}

void Pldie_Em133(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ENEMY_WORK *pTg;
  ulong chr_type;
  ulong i;

  pTg = pEm->pEnemy_ptr;
  switch (pEm->Routine_1) {
    case 0:
      pEm->Routine_1 = 1;
      pEm->Neck_flg |= NECK_OFF;
      pEm->Life = -1;
      *(ulong *)&pEm->Move_no = ((pTg->Move_cnt - 1) << 16) + (EM33_PLMOT_IMPALED << 24) + 0xf00;
      Rumble_pulse(8, 0);
      Rumble_set(20, 250, 4);
      Rumble_ramp(35, 250, 60, 24);
      Rumble_pulse(3, 30);
      Rumble_pulse(2, 40);
      Rumble_pulse(3, 60);
      Rumble_set(8, 250, 60);
      Rumble_set(35, 80, 68);
      Rumble_pulse(2, 68);
      Rumble_pulse(2, 75);
      Rumble_pulse(3, 80);
      Rumble_pulse(3, 100);
      Rumble_set(6, 250, 100);
      Rumble_pulse(2, 106);
      Rumble_set(8, 250, 110);
      Rumble_ramp(60, 250, 0, 118);
    case 1:
      pEm->Cdir_y += 2048;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= 2048;
      pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  }
  chr_type = *pEm->pNow_seq;
  if (chr_type & EM33_SEQ_DECAPITATE) {
    Set_blood(pEm, 8, 0);
    pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_ON;
    if (pEm->Id & 1) {
      for (i = 15; i < 19; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg &= ~PARTS_ON;
      }
    }
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= PARTS_COLOR_CH;
    COLOR_CH_FP(pP_ptr)->Color1 = 64;
    COLOR_CH_FP(pP_ptr)->Color2 = 0x101020;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Be_flg |= PARTS_COLOR_CH;
    COLOR_CH_FP(pP_ptr)->Color1 = 64;
    COLOR_CH_FP(pP_ptr)->Color2 = 0x101020;
    pP_ptr = &pEm->pSin_parts_ptr[13];
    pP_ptr->Be_flg |= PARTS_COLOR_CH;
    COLOR_CH_FP(pP_ptr)->Color1 = 64;
    COLOR_CH_FP(pP_ptr)->Color2 = 0x101020;
  }
}

void Em33_Dead(void) {
}

void Em33_Mv_core(ENEMY_WORK *pEm, EM33_FREE *pFp) {
  (*Mv_core_tbl[pFp->Core_rno0])(pEm, pFp);
}

void Em33_Mv_core00(ENEMY_WORK *pEm, EM33_FREE *pFp) {
  switch (pFp->Core_rno1) {
    case 0:
      pFp->Core_rno1 = 1;
      Em33_me_tate_d = -7;
    case 1:
      if (Ck_core_tate(Rnd() & 3) > 0) {
        pFp->Core_rno1 = 2;
      }
      break;
    case 2:
      if (Ck_core_tate(-(Rnd() & 3)) < 0) {
        pFp->Core_rno1 = 3;
        pFp->Core_free = (Rnd() & 3) * 30 + 1;
      }
      break;
    case 3:
      if (!--pFp->Core_free) {
        pFp->Core_rno1 = 1;
      }
      break;
  }
  Ck_core_yoko(Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1) > 0 ? 2 : -2);
}

void Em33_Mv_core10(ENEMY_WORK *pEm, EM33_FREE *pFp) {
  short d;
  ushort r;

  if (!pFp->Core_free) {
    d = (Rnd() & 7) - 3;
    r = Rnd() & 3;
    if (r & 1) {
      Ck_core_tate(d);
    }
    if (r & 2) {
      Ck_core_yoko(d);
    }
    pFp->Core_free = (Rnd() & 7) * pFp->Core_rno1;
  } else {
    pFp->Core_free--;
  }
}

void Em33_Mv_core20(ENEMY_WORK *pEm, EM33_FREE *pFp) {
  PARTS_W *pP_ptr;

  switch (pFp->Core_rno1) {
    case 0:
      pFp->Core_rno1 = 1;
      pFp->Core_free = 0;
    case 1:
      if (++pFp->Core_free >= 9) {
        pFp->Core_rno1 = 2;
        pFp->Core_free = 8;
      }
      break;
    case 2:
      if (!--pFp->Core_free) {
        pFp->Core_rno0 = 0;
        pFp->Core_rno1 = 0;
        pFp->Core_free = 0;
      }
      break;
  }
  pP_ptr = &pEm->pSin_parts_ptr[11];
  KUCHI_SA(pP_ptr, 3) = pFp->Core_free << 9;
  Sa_parts_allmv(pEm, pP_ptr);
}

long Ck_core_tate(short Add) {
  Em33_me_tate_d += Add;
  if (Em33_me_tate_d >= 9) {
    Em33_me_tate_d = 8;
    return 1;
  }
  if (Em33_me_tate_d < -8) {
    Em33_me_tate_d = -8;
    return -1;
  }
  return 0;
}

long Ck_core_yoko(short Add) {
  Em33_me_yoko_d += Add;
  if (Em33_me_yoko_d >= 9) {
    Em33_me_yoko_d = 8;
    return 1;
  }
  if (Em33_me_yoko_d < -8) {
    Em33_me_yoko_d = -8;
    return -1;
  }
  return 0;
}

void Em33_Mv_heart(ENEMY_WORK *pEm, EM33_FREE *pFp) {
  PARTS_W *pP_ptr;

  if (pFp->Heart_stop) {
    return;
  }
  switch (pFp->Heart_rno0) {
    case 0:
      pFp->Heart_rno0 = 1;
      pFp->Heart_size = 0;
      break;
    case 1:
      pFp->Heart_size += 512;
      if (pFp->Heart_size > 10240) {
        pFp->Heart_size = 10240;
        pFp->Heart_rno0 = 2;
      }
      break;
    case 2:
      pFp->Heart_size -= 2048;
      if (pFp->Heart_size < 0) {
        pFp->Heart_size = 0;
        pFp->Heart_rno0 = 1;
      }
      break;
  }
  pP_ptr = &pEm->pSin_parts_ptr[2];
  if (pFp->Heart_size < 4096) {
    KUCHI_SA(pP_ptr, 4) = 0;
    KUCHI_SA(pP_ptr, 5) = 4096 - pFp->Heart_size;
  } else {
    KUCHI_SA(pP_ptr, 4) = pFp->Heart_size - 4096;
    KUCHI_SA(pP_ptr, 5) = 0;
  }
  Sa_parts_allmv(pEm, pP_ptr);
}

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long dir;
  long Id;
  EM20_BLOOD_TBL *tbl;

  tbl = &blood_id_tbl[type];
  dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, ((ENEMY_WORK *)&G.Player)->Pos_x, ((ENEMY_WORK *)&G.Player)->Pos_z);
  pP_ptr = &pEm->pSin_parts_ptr[parts];
  Id = tbl->Id & 0x7f;
  if (!(tbl->Id & 0x80)) {
    Sv.vx = pP_ptr->Workm.t[0];
    Sv.vy = pP_ptr->Workm.t[1];
    Sv.vz = pP_ptr->Workm.t[2];
    Esp_call(ESP_BIT(Id, tbl->Type + tbl->Dir, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
  } else {
    Sv.vy = Sv.vz = 0;
    Sv.vx = 300;
    Esp_call(ESP_BIT(Id, tbl->Type + tbl->Dir, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
  }
}

void Set_blood2(ENEMY_WORK *pEm, uchar parts, uchar type, SVECTOR *pSv) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long dir;
  long Id;
  EM20_BLOOD_TBL *tbl;
  PLAYER_WORK *pPl;

  tbl = &blood_id_tbl[type];
  pPl = &G.Player;
  dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);
  pP_ptr = &pEm->pSin_parts_ptr[parts];
  Id = tbl->Id & 0x7f;
  if (!(tbl->Id & 0x80)) {
    Sv.vx = pP_ptr->Workm.t[0] + pSv->vx;
    Sv.vy = pP_ptr->Workm.t[1] + pSv->vy;
    Sv.vz = pP_ptr->Workm.t[2] + pSv->vz;
    Esp_call(ESP_BIT(Id, tbl->Type + tbl->Dir, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
  } else {
    Esp_call(ESP_BIT(Id, tbl->Type + tbl->Dir, tbl->Zoom), dir, &pP_ptr->Workm, pSv);
  }
}

void Em33_Pl_to_dmg(uchar dir) {
  PLAYER_WORK *pPl = &G.Player;

  pPl->Routine_0 = RT_DAMAGE;
  pPl->Routine_1 = dir + PL_DM_STAGGER;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
}

void Em33_Pl_to_dmg2(ENEMY_WORK *pEm, uchar Type, uchar Dir) {
  PLAYER_WORK *pPl = &G.Player;

  pPl->pEnemy_ptr = pEm;
  pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
  SET_ROUTINE(pPl, RT_EM_DAMAGE, 0, 0, 0);
  pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
  pPl->Routine_1 = Type + Dir;
}

void Em33_Pl_to_die(void) {
  PLAYER_WORK *pPl = &G.Player;

  pPl->Routine_0 = RT_DIE;
  pPl->Routine_1 = 0;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
}

long Arm_touch_ck(ENEMY_WORK *pEm, ulong Type) {
  PARTS_W *pPt;
  PLAYER_WORK *pTg;
  long i;
  long d;

  pTg = &G.Player;
  i = Type * 2;
  pPt = &pEm->pSin_parts_ptr[touch_tbl[0][i]];
  if (!(pTg->Damage_cnt & DAMAGE_LOCK) && pTg->Life >= 0) {
    if (L_pos_ckXZ((VECTOR *)&pTg->Pos_x, (VECTOR *)pPt->Workm.t, touch_tbl[0][i + 1])) {
      d = pEm->Pos_y - pPt->Workm.t[1];
      if (d < 0) {
        d = -d;
      }
      if (d < 3300) {
        return 1;
      }
    }
  }
  return 0;
}

long Arm_atck_ck(ENEMY_WORK *pEm, ulong Type) {
  PLAYER_WORK *pPl;
  PARTS_W *pPt;

  if (Arm_touch_ck(pEm, Type)) {
    if (Pl_life_down(20, LIFE_DOWN_CAN_KILL) != LIFE_DEAD) {
      pPl = &G.Player;
      pPt = &pEm->pSin_parts_ptr[3];
      pPl->Timer0 = Direction_ck(pPt->Workm.t[0], pPt->Workm.t[2], pPl->Pos_x, pPl->Pos_z);
      if (!EM33_FP(pEm)->Jump_flg) {
        Em33_Pl_to_dmg2(pEm, EM33_PL_PUSH, Cdir_ck(pEm, pPl));
      } else {
        Em33_Pl_to_dmg(Cdir_ck(pEm, pPl));
      }
      Rumble_pulse(8, 0);
      Rumble_set(8, 250, 4);
      return 1;
    }
    Em33_Pl_to_die();
    return -1;
  }
  return 0;
}

long Combo_atck_ck(ENEMY_WORK *pEm, ulong Type) {
  ENEMY_WORK *pPl;

  if (Arm_touch_ck(pEm, Type)) {
    if (Pl_life_down(Type & 2 ? 10 : 20, LIFE_DOWN_CAN_KILL) != LIFE_DEAD) {
      pPl = (ENEMY_WORK *)&G.Player;
      if (Type) {
        Em33_Pl_to_dmg2(pEm, EM33_PL_COMBO, Cdir_ck(pEm, pPl));
      } else {
        Em33_Pl_to_dmg(Cdir_ck(pEm, pPl) + (PL_DM_KNOCKDOWN - PL_DM_STAGGER));
      }
      Rumble_pulse(8, 0);
      Rumble_set(8, 250, 4);
      pPl->Timer0 = Type & 1;
      return 1;
    }
    Em33_Pl_to_die();
    return -1;
  }
  return 0;
}

ulong Ck_schit(ENEMY_WORK *pEm, ulong no, long r) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[no];
  return Sca_ck_hit((VECTOR *)pP_ptr->Workm.t, r, 1 << pEm->nFloor, 0x400);
}

static const EM33_ME3_T Em33_me3_init = {{2, 46, 54}};
static const EM33_ME4_T Em33_me4_init = {{14, 26, 29, 31, 32, 33, 34, 35, 44, 45, 46, 47, 48, 49, 52}};

void Em33_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  EM33_ME3_T Me3 = Em33_me3_init;
  EM33_ME4_T Me4 = Em33_me4_init;
  short Tmp_t;
  short Tmp_y;

  Tmp_t = Em33_me_tate_a;
  Tmp_y = Em33_me_yoko_a;
  if (Em33_me_tate > Em33_me_tate_d) {
    Em33_me_tate_a = -1;
  }
  if (Em33_me_tate < Em33_me_tate_d) {
    Em33_me_tate_a = 1;
  }
  if (Em33_me_yoko > Em33_me_yoko_d) {
    Em33_me_yoko_a = -1;
  }
  if (Em33_me_yoko < Em33_me_yoko_d) {
    Em33_me_yoko_a = 1;
  }
  if (-Em33_me_tate_a == Tmp_t) {
    Em33_me_tate_mv = Em33_me_tate_mv * 2 / 3;
  }
  if (-Em33_me_yoko_a == Tmp_y) {
    Em33_me_yoko_mv = Em33_me_yoko_mv * 2 / 3;
  }
  if (Em33_me_tate == Em33_me_tate_d && Abs(Em33_me_tate_mv) < 3) {
    Em33_me_tate = Em33_me_tate_d;
    Em33_me_tate_a = 0;
    Em33_me_tate_mv = 0;
  }
  if (Em33_me_yoko == Em33_me_yoko_d && Abs(Em33_me_yoko_mv) < 3) {
    Em33_me_yoko = Em33_me_yoko_d;
    Em33_me_yoko_a = 0;
    Em33_me_yoko_mv = 0;
  }
  Em33_me_tate_mv += Em33_me_tate_a;
  Em33_me_yoko_mv += Em33_me_yoko_a;
  Tmp_t = Em33_me_tate;
  Tmp_y = Em33_me_yoko;
  Em33_me_tate += Em33_me_tate_mv;
  Em33_me_yoko += Em33_me_yoko_mv;
  if (Em33_me_tate > 8) {
    Em33_me_tate = 8;
  }
  if (Em33_me_tate < -8) {
    Em33_me_tate = -8;
  }
  if (Em33_me_yoko > 8) {
    Em33_me_yoko = 8;
  }
  if (Em33_me_yoko < -8) {
    Em33_me_yoko = -8;
  }
  Tmp_t = Em33_me_tate - Tmp_t;
  Tmp_y = Em33_me_yoko - Tmp_y;
  Texture_Move_uv(pP_ptr, Tmp_y, Tmp_t, Me_tex_no);
}

void Set_sabun(ENEMY_WORK *pEm, long Parts_no, long Axis, short Rot) {
  PARTS_W *pParts;

  pParts = &pEm->pSin_parts_ptr[Parts_no];
  KUCHI_SA(pParts, Axis + 3) = Rot;
  Sa_parts_allmv(pEm, pParts);
}

void Em33_yure_move(ENEMY_WORK *pEm) {
  EM33_FREE *pFp = EM33_FP(pEm);

  if (pFp->Yure_time) {
    G.Status_flg |= STAT_CLAIRE >> pFp->Yure_type;
    if (--pFp->Yure_time == 0) {
      G.Status_flg &= ~STAT_QUAKE1;
      G.Status_flg &= ~STAT_QUAKE2;
    }
  }
}
