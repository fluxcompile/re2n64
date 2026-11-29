#include "common/common.h"
#include "block12/em21.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em21_routine_0[8])() = {Em21_Init, Em21_Move, Em21_Damage, Em21_Damage, Em21_Scenario, 0, 0, Em21_Dead};
void (*Em21_indoor_br[15])() = {
    Em21_br_wait_i,     Em21_br_go_wait_i, Em21_br_take_off_i, Em21_br_glide_i,   Em21_br_flight_i,
    Em21_br_up_i,       Em21_br_down_i,    Em21_br_landing_i,  Em21_br_quick_turn_i, Em21_br_jump_i,
    Em21_br_fall_i,     Em21_br_crash_f_i, Em21_br_crash_i,    Em21_br_peck_f_i,  Em21_br_peck_i};
void (*Em21_indoor_mv[15])() = {
    Em21_mv_wait_i,     Em21_mv_go_wait_i, Em21_mv_take_off_i, Em21_mv_glide_i,   Em21_mv_flight_i,
    Em21_mv_up_i,       Em21_mv_down_i,    Em21_mv_landing_i,  Em21_mv_quick_turn_i, Em21_mv_jump_i,
    Em21_mv_fall_i,     Em21_mv_crash_f_i, Em21_mv_crash_i,    Em21_mv_peck_f_i,  Em21_mv_peck_i};
void (*Em21_outdoor_br[15])() = {
    Em21_br_wait_i,     Em21_br_go_wait_i, Em21_br_take_off_i, Em21_br_glide_i,   Em21_br_flight_i,
    Em21_br_up_i,       Em21_br_down_i,    Em21_br_landing_i,  Em21_br_quick_turn_i, Em21_br_jump_i,
    Em21_br_fall_i,     Em21_br_crash_f_i, Em21_br_crash_i,    Em21_br_peck_f_i,  Em21_br_peck_i};
void (*Em21_outdoor_mv[15])() = {
    Em21_mv_wait_i,     Em21_mv_go_wait_i, Em21_mv_take_off_i, Em21_mv_glide_i,   Em21_mv_flight_i,
    Em21_mv_up_i,       Em21_mv_down_i,    Em21_mv_landing_i,  Em21_mv_quick_turn_i, Em21_mv_jump_i,
    Em21_mv_fall_i,     Em21_mv_crash_f_i, Em21_mv_crash_i,    Em21_mv_peck_f_i,  Em21_mv_peck_i};
void (*Em21_dm[19])() = {Em21_dm00, Em21_dm00, Em21_dm00, Em21_dm00, Em21_dm00, Em21_dm01, Em21_dm01,
                         Em21_dm03, Em21_dm03, Em21_dm01, Em21_dm01, Em21_dm01, Em21_dm02, Em21_dm00,
                         Em21_dm00, Em21_dm00, Em21_dm00, Em21_dm01, Em21_dm00};
void (*Em21_sce_mv[3])() = {Em21_sce_wait, Em21_sce_rush, Em21_sce_crash};
void (*Em21_dead_mv[4])() = {Em21_dead_normal, Em21_dead_bomb, Em21_dead_bow, Em21_dead_instant};
void (*Pldamage_Em21_tbl[6])() = {Em21_pldm00, 0, 0, 0, 0, 0};

void Em121(ENEMY_WORK *pEm) {
  VECTOR V0;
  VECTOR V1;

  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  V0.vx = pEm->Pos_x;
  V0.vy = pEm->Pos_y;
  V0.vz = pEm->Pos_z;
  V1.vx = G.Player.Pos_x;
  V1.vy = G.Player.Pos_y;
  V1.vz = G.Player.Pos_z;
  if (Sca_ck_line(&V0, &V1, 0x8400, 0)) {
    EM21_FP(pEm)->Flg &= ~EM21_FLG_PL_VISIBLE;
  } else {
    EM21_FP(pEm)->Flg |= EM21_FLG_PL_VISIBLE;
  }
  if (pEm->L_pl < 900) {
    pEm->Atd[0].Ofs_y = -350;
  } else {
    pEm->Atd[0].Ofs_y = 0;
  }
  (*Em21_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
  Em21_kage_set(pEm);
  Em21_lock_off_ck(pEm);
  Oba_ck_em(pEm);
  Sca_ck_em(pEm, 0x400);
}

void Em21_kage_set(ENEMY_WORK *pEm) {
  long d;
  ulong v;

  if (pEm->Routine_0 != RT_DEAD) {
    d = pEm->Ground - pEm->Pos_y;
    if (d - 250 > 0) {
      v = 360000 / ((d + 1550) >> 1);
      *(ulong *)&pEm->pKage_work->Half_x = v | v << 16;
    } else {
      *(ulong *)&pEm->pKage_work->Half_x = 0x1900190;
    }
  }
}

void Em21_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  SET_ROUTINE(pEm, RT_MOVE, EM21_MV_WAIT, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Spd_x = 0;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  pEm->Life = 10;
  pEm->Free[0] = 0;
  pEm->Free[1] = 0;
  pEm->Free[2] = 0;
  pEm->Free[3] = 0;
  pEm->Free[4] = 0;
  pEm->Free[5] = 0;
  pEm->Free[6] = 0;
  pEm->Free[7] = 0;
  pEm->Sce_free0 = 0;
  pEm->Sce_free1 = 0;
  pEm->Sce_free2 = 0;
  pEm->Sce_free3 = 0;
  SET_MOTION(pEm, EM21_MOT_STAND, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  pEm->Neck_no = 8;
  pEm->Neck_flg = 0;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  NECK_FP(pP_ptr)->Add_dir_y = 0x60;
  NECK_FP(pP_ptr)->Add_dir_z = 0x60;
  NECK_FP(pP_ptr)->L_rot_y = 0x200;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->L_rot_z = 0x138;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_y = -350;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_h = 530;
  Em21_atd_set(pEm, 350);
  pEm->Eff_at_r = 300;
  pEm->Ground = Sca_get_ground((VECTOR *)&pEm->Pos_x, 250, 0x400, 0);
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0xc800c8, 0, (VECTOR *)&pEm->Pos_x);
  pEm->Be_flg |= BE_JTG_MID;
  if (pEm->Type & TYPE_SCE) {
    pEm->Routine_0 = RT_SCE;
    pEm->Type &= ~TYPE_SCE;
    EM21_FP(pEm)->Flg |= EM21_FLG_FLOWN;
    pEm->Routine_1 = pEm->Type & 0xf;
    (*Em21_routine_0[pEm->Routine_0])(pEm, Kan, Seq);
  }
  if (pEm->Type & 0x40) {
    pEm->Damage_cnt = DAMAGE_LOCK;
    pEm->Be_flg |= BE_NO_SCA;
  }
  G.pPldamage_Em[17] = Pldamege_Em121;
}

void Em21_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Fly = 0;

  if (!EM21_FP(pEm)->Idly_cnt && !(Rnd() & 0x1f)) {
    EM21_FP(pEm)->Idly_cnt = Rnd() & 0x7f;
    EM21_FP(pEm)->Idly_flg = Rnd_area();
  }
  if (G.Player.Life < 0) {
    if (EM21_FP(pEm)->Pl_dead_cnt) {
      if (EM21_FP(pEm)->Idly_cnt) {
        Fly = 1;
      }
      EM21_FP(pEm)->Pl_dead_cnt--;
    }
  } else if (!(EM21_FP(pEm)->Flg & EM21_FLG_NO_WANDER) && EM21_FP(pEm)->Idly_cnt) {
    Fly = 1;
  }
  if (Fly) {
    Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, EM21_FP(pEm)->Idly_flg, 1);
    if (--EM21_FP(pEm)->Idly_cnt == 0xff) {
      EM21_FP(pEm)->Idly_flg = 0;
    }
  } else {
    Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  }
  if (pEm->Type & EM21_TYPE_OUTDOOR) {
    (*Em21_outdoor_br[pEm->Routine_1])(pEm);
    (*Em21_outdoor_mv[pEm->Routine_1])(pEm, Kan, Seq);
  } else {
    (*Em21_indoor_br[pEm->Routine_1])(pEm);
    (*Em21_indoor_mv[pEm->Routine_1])(pEm, Kan, Seq);
  }
}

void Em21_br_wait_i(ENEMY_WORK *pEm) {
  ulong Flg;

  Flg = 0;
  if (G.Player.Life < 0 && EM21_FP(pEm)->Pl_dead_cnt <= 0 && pEm->L_pl < 1800) {
    return;
  }
  if (pEm->L_pl <= 1800) {
    Flg = 1;
  }
  if ((G.Room_player_flg & ROOM_PL_RUN) && pEm->L_pl <= 5400) {
    Flg = 1;
  }
  if (G.Room_player_flg & ROOM_PL_SHOT) {
    Flg = 1;
  }
  if (EM21_FP(pEm)->Flg & EM21_FLG_FLOWN) {
    if (--pEm->Timer0 == -1) {
      Flg = 1;
    }
  }
  if (Flg) {
    Em21_r1_set(pEm, EM21_MV_GO_WAIT);
  }
}

void Em21_mv_wait_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      EM21_FP(pEm)->Cnt = Rnd() % 100;
      pEm->Routine_2 = 7;
      break;
    case 1:
      *(ulong *)&pEm->Move_no = ((Rnd() % 5) << 16) + ((EM21_MOT_STAND << 24) + 0x700);
      EM21_FP(pEm)->Cnt = 5;
      pEm->Routine_2 = 10;
      break;
    case 2:
      SET_MOTION(pEm, EM21_MOT_HEAD_JERK, 0, 7, 0);
      pEm->Routine_2 = 8;
      break;
    case 3:
      SET_MOTION(pEm, EM21_MOT_HEAD_JERK, 0, 7, 0);
      pEm->Routine_2 = 9;
      break;
    case 4:
      SET_MOTION(pEm, EM21_MOT_HEAD_JERK, 0, 7, 0);
      pEm->Routine_2 = 11;
      break;
    case 5:
      *(ulong *)&pEm->Move_no = ((Rnd() % 7) << 16) + ((EM21_MOT_PREEN << 24) + 0x700);
      pEm->Routine_2 = 8;
      break;
    case 6:
      SET_MOTION(pEm, EM21_MOT_LAND, 0, 7, 0);
      EM21_FP(pEm)->Cnt = Rnd() % 5 + 15;
      pEm->Routine_2 = 13;
      EM21_FP(pEm)->Tmp_0 = pEm->Pos_x;
      EM21_FP(pEm)->Tmp_1 = pEm->Pos_z;
      break;
    case 7:
      if (!EM21_FP(pEm)->Cnt) {
        EM21_FP(pEm)->Tmp = Rnd() % 7;
        if (EM21_FP(pEm)->Tmp == 6) {
          if (!(Rnd() & 0xf)) {
            pEm->Routine_2 = 6;
          } else {
            pEm->Routine_2 = 0;
          }
        } else {
          pEm->Routine_2 = EM21_FP(pEm)->Tmp;
        }
      }
      EM21_FP(pEm)->Cnt--;
      break;
    case 8:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 0;
      }
      break;
    case 9:
      if (Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(8))) {
        pEm->Routine_2 = 0;
      }
      break;
    case 10:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        if (!(EM21_FP(pEm)->Flg & EM21_FLG_SILENT) && (Rnd() & 1)) {
          Snd_se_enem(EM21_SE_CAW, pEm);
        }
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 0;
      }
      break;
    case 11:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 12;
        EM21_FP(pEm)->Cnt = Rnd() % 100;
      }
      break;
    case 12:
      if (!EM21_FP(pEm)->Cnt) {
        pEm->Routine_2 = 3;
      }
      EM21_FP(pEm)->Cnt--;
      break;
    case 13:
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(8));
      Em21_foot_set(pEm);
      if (pEm->Move_cnt == EM21_FP(pEm)->Cnt) {
        *(ulong *)&pEm->Move_no = ((39 - EM21_FP(pEm)->Cnt) << 16) + ((EM21_MOT_LAND << 24) + 0x700);
        pEm->Routine_2 = 14;
      }
      break;
    case 14:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 0;
        pEm->Pos_x = EM21_FP(pEm)->Tmp_0;
        pEm->Pos_z = EM21_FP(pEm)->Tmp_1;
      } else {
        Em21_foot_set(pEm);
      }
      break;
  }
}

void Em21_br_go_wait_i(void) {
}

void Em21_mv_go_wait_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      EM21_FP(pEm)->Cnt = Rnd() & 7;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        if (pEm->Type & 0x40) {
          Em21_r1_set(pEm, EM21_MV_GLIDE);
        } else {
          Em21_r1_set(pEm, EM21_MV_TAKE_OFF);
        }
      }
      break;
  }
}

void Em21_br_take_off_i(void) {
}

void Em21_mv_take_off_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  ulong R;

  switch (pEm->Routine_2) {
    case 0:
      R = Rnd() & 7;
      if (Rnd() & 1) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      if (!(Rnd() & 7)) {
        Em_21_feather_call(pEm, 1);
      }
      *(ulong *)&pEm->Move_no = (R << 16) + ((EM21_MOT_TAKE_OFF << 24) + 0x700);
      EM21_FP(pEm)->Sca_cnt = 0;
      pEm->Spd_x = (Rnd() & 0x1f) + 100;
      pEm->Spd_y = -10;
      EM21_FP(pEm)->Cnt = 9 - R;
      EM21_FP(pEm)->Tmp = 1;
      pEm->Routine_2 = 5;
      EM21_FP(pEm)->Flg |= EM21_FLG_FLOWN;
      break;
    case 1:
      pEm->Spd_y = -80;
      EM21_FP(pEm)->Cnt = 6;
      EM21_FP(pEm)->Tmp = 2;
      pEm->Routine_2 = 5;
      break;
    case 2:
      if (Rnd() & 1) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      pEm->Spd_y = -60;
      EM21_FP(pEm)->Cnt = 4;
      EM21_FP(pEm)->Tmp = 3;
      pEm->Routine_2 = 5;
      break;
    case 3:
      pEm->Spd_y = -100;
      EM21_FP(pEm)->Cnt = 9;
      EM21_FP(pEm)->Tmp = 4;
      pEm->Routine_2 = 5;
      break;
    case 4:
      if (!(Rnd() & 7)) {
        Em_21_feather_call(pEm, 1);
      }
      pEm->Spd_y = -80;
      EM21_FP(pEm)->Cnt = 255;
      pEm->Routine_2 = 5;
      break;
    case 5:
      break;
    default:
      return;
  }
  if (!--EM21_FP(pEm)->Cnt) {
    pEm->Routine_2 = EM21_FP(pEm)->Tmp;
  }
  if (Rnd() & 1) {
    Goto00(pEm, -pEm->Pos_x + G.Player.Pos_x, -pEm->Pos_z + G.Player.Pos_z, 32);
  } else {
    Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
  }
  Add_speedXYZ(pEm, 0, 0);
  if (pEm->Spd_x < 300) {
    pEm->Spd_x++;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
}

void Em21_br_glide_i(void) {
}

void Em21_mv_glide_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Type &= ~0x40;
      if (Rnd() & 1) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + ((EM21_MOT_GLIDE << 24) + 0x700);
      EM21_FP(pEm)->Sca_cnt = 0;
      pEm->Spd_x = (Rnd() & 7) + 60;
      EM21_FP(pEm)->Cnt = 12;
      pEm->Spd_y = 0;
      EM21_FP(pEm)->Cnt2 = 0;
      EM21_FP(pEm)->Tmp = 1;
      pEm->Routine_2 = 2;
      EM21_FP(pEm)->Flg |= EM21_FLG_FLOWN;
      goto glide;
    case 1:
      pEm->Be_flg &= ~BE_NO_SCA;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Spd_x = (Rnd() & 7) + 80;
      pEm->Spd_y = 80;
      EM21_FP(pEm)->Cnt = 255;
      EM21_FP(pEm)->Cnt2 = 32;
      pEm->Routine_2 = 2;
    case 2:
    glide:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, EM21_FP(pEm)->Cnt2);
      Add_speedXYZ(pEm, 0, 0);
      if (pEm->Spd_x < 300) {
        pEm->Spd_x++;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 3;
      }
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = EM21_FP(pEm)->Tmp;
      }
      break;
    case 3:
      Em21_r1_set(pEm, EM21_MV_FLIGHT);
      break;
  }
}

void Em21_br_flight_i(ENEMY_WORK *pEm) {
  if (pEm->L_pl > 7200) {
    if (Rnd() & 1) {
      Em21_r1_set(pEm, EM21_MV_LANDING);
    } else {
      Em21_r1_set(pEm, EM21_MV_QUICK_TURN);
    }
  }
  if (!(Rnd() & 0xf)) {
    pEm->Timer0 = Rnd() & 0x3f;
    if (pEm->Pos_y > G.Player.Ground - 3600) {
      Em21_r1_set(pEm, EM21_MV_UP);
    } else {
      Em21_r1_set(pEm, EM21_MV_DOWN);
    }
  }
  Em21_sca_avoid_ck(pEm);
  if (G.Player.Life < 0 && EM21_FP(pEm)->Pl_dead_cnt <= 0) {
    Em21_pl_dead_ck(pEm);
  } else {
    Em21_attack_ck(pEm);
    Em21_run_away_ck(pEm);
  }
}

void Em21_mv_flight_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;

  switch (pEm->Routine_2) {
    case 0:
      if (Rnd() & 1) {
        SET_MOTION(pEm, EM21_MOT_FLAP_SLOW, 0, 7, 0);
        EM21_FP(pEm)->Tmp = 2;
      } else {
        SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
        if (!(Rnd() & 7)) {
          Em_21_feather_call(pEm, 1);
        }
        EM21_FP(pEm)->Tmp = 3;
      }
      EM21_FP(pEm)->Cnt = Rnd() & 0x1f;
      pEm->Spd_y = 0;
      pEm->Routine_2 = 1;
    case 1:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
      Add_speedXYZ(pEm, 0, 0);
      if (pEm->Spd_x < 300) {
        pEm->Spd_x += EM21_FP(pEm)->Tmp;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = 0;
      }
      break;
  }
}

void Em21_br_up_i(ENEMY_WORK *pEm) {
  if (pEm->Pos_y < G.Player.Ground - 4800) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  if (--pEm->Timer0 == -1) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  Em21_sca_avoid_ck(pEm);
  if (G.Player.Life < 0 && EM21_FP(pEm)->Pl_dead_cnt <= 0) {
    Em21_pl_dead_ck(pEm);
  } else {
    Em21_attack_ck(pEm);
    Em21_run_away_ck(pEm);
  }
}

void Em21_mv_up_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
      pEm->Spd_y = -40;
      EM21_FP(pEm)->Cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        EM21_FP(pEm)->Cnt = 9;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
      Add_speedXYZ(pEm, 0, 0);
      if (pEm->Spd_x < 300) {
        pEm->Spd_x += 2;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
  }
}

void Em21_br_down_i(ENEMY_WORK *pEm) {
  if (pEm->Pos_y > G.Player.Ground - 1800) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  if (--pEm->Timer0 == -1) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  Em21_sca_avoid_ck(pEm);
  if (G.Player.Life < 0 && EM21_FP(pEm)->Pl_dead_cnt <= 0) {
    Em21_pl_dead_ck(pEm);
  } else {
    Em21_attack_ck(pEm);
    Em21_run_away_ck(pEm);
  }
}

void Em21_mv_down_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_FLAP_SLOW, 0, 7, 0);
      pEm->Spd_y = 40;
      EM21_FP(pEm)->Cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        EM21_FP(pEm)->Cnt = 15;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
      Add_speedXYZ(pEm, 0, 0);
      if (pEm->Spd_x < 300) {
        pEm->Spd_x += 1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
  }
}

void Em21_br_landing_i(void) {
}

void Em21_mv_landing_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_FLAP_SLOW, 0, 7, 0);
      pEm->Spd_x = 50;
      pEm->Spd_y = 120;
      EM21_FP(pEm)->Sca_cnt = 0;
      EM21_FP(pEm)->Cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        if (Rnd() & 1) {
          Snd_se_enem(EM21_SE_WING_FLAP, pEm);
        }
        EM21_FP(pEm)->Cnt = 15;
      }
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      Add_speedXYZ(pEm, 0, 0);
      Y = pEm->Ground - 250;
      if (pEm->Pos_y - Y > -300) {
        pEm->Routine_2 = 2;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      SET_MOTION(pEm, EM21_MOT_LAND, 0, 7, 0);
      if (Rnd() & 1) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      pEm->Spd_x = 50;
      pEm->Spd_y = 15;
      EM21_FP(pEm)->Cnt = 15;
      EM21_FP(pEm)->Tmp = 3;
      pEm->Routine_2 = 5;
      goto glide;
    case 3:
      if (Rnd() & 1) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      EM21_FP(pEm)->Cnt = 5;
      EM21_FP(pEm)->Tmp = 4;
      pEm->Routine_2 = 5;
      goto glide;
    case 4:
      pEm->Spd_x = 10;
      EM21_FP(pEm)->Cnt = 255;
      pEm->Spd_y = 0;
      pEm->Routine_2 = 5;
      pEm->Pos_y = pEm->Ground - 250;
    case 5:
    glide:
      if (!--EM21_FP(pEm)->Cnt) {
        pEm->Routine_2 = EM21_FP(pEm)->Tmp;
      }
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      Add_speedXYZ(pEm, 0, 0);
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        pEm->Pos_y = Y;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Spd_x = 10;
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, EM21_MOT_HOP, 0, 7, 0);
      }
      break;
    case 6:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 96);
      Add_speedXYZ(pEm, 0, 0);
      pEm->Pos_y = pEm->Ground - 250;
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        if (G.Player.Life < 0 && EM21_FP(pEm)->Pl_dead_cnt <= 0) {
          Em21_r1_set(pEm, EM21_MV_WAIT);
        } else {
          pEm->Timer0 = Rnd() << 1;
          Em21_r1_set(pEm, EM21_MV_TAKE_OFF);
        }
      }
      break;
  }
}

void Em21_br_quick_turn_i(ENEMY_WORK *pEm) {
  Em21_run_away_ck(pEm);
}

void Em21_mv_quick_turn_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long End;

  switch (pEm->Routine_2) {
    case 0:
      if (!(Rnd() & 7)) {
        Em_21_feather_call(pEm, 1);
      }
      SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
      EM21_FP(pEm)->Cnt = Rnd() & 0x3f;
      EM21_FP(pEm)->Cnt2 = 0;
      EM21_FP(pEm)->Sca_cnt = 0;
      pEm->Spd_y = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt2 == 0xff) {
        EM21_FP(pEm)->Cnt2 = 14;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 96);
      End = 0;
      pEm->Cdir_y += (char)EM21_FP(pEm)->Tmp;
      Add_speedXYZ(pEm, End, End);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 96) || --EM21_FP(pEm)->Cnt == 0xff) {
        End = 1;
      }
      if (End) {
        Em21_r1_set(pEm, EM21_MV_FLIGHT);
      }
  }
}

void Em21_br_jump_i(void) {
}

void Em21_mv_jump_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_HOP, 0, 7, 0);
      pEm->Routine_2 = 1;
    case 1:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 96);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Timer0 = Rnd() & 0xf;
        Em21_r1_set(pEm, EM21_MV_WAIT);
      }
      break;
  }
}

void Em21_br_fall_i(void) {
}

void Em21_mv_fall_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      Snd_se_enem(EM21_SE_HURT, pEm);
      SET_MOTION(pEm, EM21_MOT_HIT, 0, 7, 0);
      pEm->Spd_y = 0;
      pEm->Spd_x = 0;
      EM21_FP(pEm)->Tmp_0 = 0;
      EM21_FP(pEm)->Sca_cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
    case 2:
      EM21_FP(pEm)->Tmp_0 += 20;
      pEm->Pos_y += EM21_FP(pEm)->Tmp_0;
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        pEm->Pos_y = Y;
        SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
        EM21_FP(pEm)->Cnt = Rnd() & 0xf;
        pEm->Cdir_z = 0;
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = 4;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pEm->Move_cnt--;
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        Em21_r0_set(pEm, 1, EM21_MV_JUMP);
      }
      break;
  }
}

void Em21_br_crash_f_i(ENEMY_WORK *pEm) {
  if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 96) || !(EM21_FP(pEm)->Flg & EM21_FLG_PL_VISIBLE)) {
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  Em21_run_away_ck(pEm);
}

void Em21_mv_crash_f_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Y;
  long Dy;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
      Y = G.Player.Ground - 2700;
      EM21_FP(pEm)->Tmp_0 = Y;
      Dy = Y - pEm->Pos_y;
      if (Dy < 0) {
        EM21_FP(pEm)->Tmp = 0;
      } else {
        EM21_FP(pEm)->Tmp = 1;
      }
      pEm->Spd_y = 0;
      EM21_FP(pEm)->Cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
        EM21_FP(pEm)->Cnt2 = 14;
      }
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 96);
      if (pEm->Spd_x < 300) {
        pEm->Spd_x += 5;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!EM21_FP(pEm)->Tmp) {
        if (EM21_FP(pEm)->Tmp_0 < pEm->Pos_y) {
          pEm->Pos_y -= 40;
        }
      } else if (pEm->Pos_y < EM21_FP(pEm)->Tmp_0) {
        pEm->Pos_y += 40;
      }
      if (!pEm->At_em_no) {
        Dy = EM21_FP(pEm)->Tmp_0 - pEm->Pos_y;
        if (Dy >= -359 && Dy < 360) {
          if (pEm->Spd_x > 230) {
            Em21_r1_set(pEm, EM21_MV_CRASH);
          } else {
            EM21_FP(pEm)->Idly_cnt = Rnd() & 0x7f;
            EM21_FP(pEm)->Idly_flg = Rnd_area();
            Em21_r1_set(pEm, EM21_MV_QUICK_TURN);
          }
        }
      } else {
        Add_speedXYZ(pEm, 0, 0);
      }
      break;
  }
}

void Em21_br_crash_i(ENEMY_WORK *pEm) {
  Em21_run_away_ck(pEm);
}

void Em21_mv_crash_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pPl;
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      pPl = (ENEMY_WORK *)&G.Player;
      if (Cdir_ck(pEm, pPl)) {
        Em21_r0_set(pPl, 2, 1);
      } else {
        Em21_r0_set(pPl, 2, 0);
      }
      Rumble_pulse(4, 0);
      Rumble_set(10, 150, 0);
      Snd_se_enem(EM21_SE_CRASH, pEm);
      SET_MOTION(pEm, EM21_MOT_HIT, 0, 7, 0);
      pEm->Spd_y = 0;
      pEm->Spd_x = 0;
      EM21_FP(pEm)->Obj_cnt = 0;
      EM21_FP(pEm)->Tmp_0 = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
    case 2:
      EM21_FP(pEm)->Tmp_0 += 20;
      pEm->Pos_y += EM21_FP(pEm)->Tmp_0;
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        pEm->Pos_y = Y;
        SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
        EM21_FP(pEm)->Cnt = Rnd() & 0xf;
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = 4;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pEm->Move_cnt--;
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        if (!Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x400)) {
          Em21_r1_set(pEm, EM21_MV_JUMP);
        } else {
          pEm->Timer0 = Rnd() & 0xf;
          Em21_r1_set(pEm, EM21_MV_WAIT);
        }
      }
      break;
  }
}

void Em21_br_peck_f_i(ENEMY_WORK *pEm) {
  if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 192) || !(EM21_FP(pEm)->Flg & EM21_FLG_PL_VISIBLE)) {
    Em21_atd_set(pEm, 350);
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
  }
  Em21_run_away_ck(pEm);
}

void Em21_mv_peck_f_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Y;
  long Dy;
  long Dy2;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
      Y = G.Player.Ground - (!(G.Status_flg & STAT_CLAIRE) ? 2880 : 2700);
      EM21_FP(pEm)->Tmp_0 = Y;
      Dy = Y - pEm->Pos_y;
      if (Dy < 0) {
        EM21_FP(pEm)->Tmp = 0;
      } else {
        EM21_FP(pEm)->Tmp = 1;
      }
      pEm->Spd_x = 0;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Cdir_x = 0;
      pEm->Cdir_z = 0;
      EM21_FP(pEm)->Cnt = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
        EM21_FP(pEm)->Cnt2 = 14;
      }
      if (EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x60);
        if (pEm->Spd_x < 300) {
          pEm->Spd_x += 4;
        }
      } else {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x180);
        if (pEm->Spd_x < 300) {
          pEm->Spd_x += 12;
        }
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Dy2 = EM21_FP(pEm)->Tmp_0 - pEm->Pos_y;
      if (Dy2 < -60 || Dy2 > 60) {
        if (Dy2 < -60) {
          pEm->Pos_y -= 60;
        } else if (Dy2 > 60) {
          pEm->Pos_y += 60;
        }
      }
      if (pEm->L_pl < 900) {
        Em21_atd_set(pEm, 100);
      }
      if (pEm->L_pl < 650) {
        Dy = EM21_FP(pEm)->Tmp_0 - pEm->Pos_y;
        if (Dy >= -99 && Dy < 100) {
          Em21_r1_set(pEm, EM21_MV_PECK);
        }
      } else {
        Add_speedXYZ(pEm, 0, 0);
      }
      break;
  }
}

void Em21_br_peck_i(ENEMY_WORK *pEm) {
  Em21_run_away_ck(pEm);
}

void Em21_mv_peck_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  int Ret;

  if (G.Player.Life <= 0) {
    EM21_FP(pEm)->Tmp = 0;
  } else {
    EM21_FP(pEm)->Tmp = 1;
  }
  switch (pEm->Routine_2) {
    case 0:
      if (G.Player.Life < 0) {
        break;
      }
      pEm->Spd_x = 0;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Cdir_x = 0;
      pEm->Cdir_z = 0;
      if (EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER) {
        Em21_set_flg_all(EM21_FLG_PL_GRABBED);
        Em21_set_flg_all(EM21_FLG_NO_WANDER);
        Em21_r0_set((ENEMY_WORK *)&G.Player, 5, 0);
        G.Player.pEnemy_ptr = pEm;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      }
      pEm->Pos_y = EM21_FP(pEm)->Tmp_0;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 2048);
      SET_MOTION(pEm, EM21_MOT_PECK, 0, 7, 0);
      EM21_FP(pEm)->Cnt = 100;
      pEm->Spd_x = 300;
      EM21_FP(pEm)->Cnt2 = 0;
      pEm->Routine_2 = 1;
    case 1:
      if (EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER) {
        Rumble_pulse(6, 0);
        Rumble_set(4, 150, 1);
        Sv.vx = pEm->Pos_x;
        Sv.vy = pEm->Pos_y + 500;
        Sv.vz = pEm->Pos_z;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x1000), pEm->Cdir_y, &GsIDMATRIX, &Sv);
        if (!(Rnd() & 3)) {
          Em_21_feather_call(pEm, 1);
        }
        Snd_se_enem(EM21_SE_PECK, pEm);
        Ret = Pl_life_down(5, EM21_FP(pEm)->Tmp);
        if (Ret == 1) {
          break;
        }
        if (Ret == 2) {
          Em21_set_flg_all(EM21_FLG_PL_KILLED);
          break;
        }
      } else if (!(Rnd() & 7)) {
        Em_21_feather_call(pEm, 1);
      }
      EM21_FP(pEm)->Cnt3 = 4;
      pEm->Routine_2 = 2;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      EM21_FP(pEm)->Cnt = (uchar)(EM21_FP(pEm)->Cnt - 1) - Gacha_ch() * 3;
      if ((char)EM21_FP(pEm)->Cnt < 0) {
        break;
      }
      if (--EM21_FP(pEm)->Cnt3 == 0xff) {
        EM21_FP(pEm)->Tmp_0 = 150;
        EM21_FP(pEm)->Cnt3 = EM21_FP(pEm)->Cnt2 = (Rnd() & 7) + 2;
        pEm->Routine_2 = 3;
      }
      return;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      EM21_FP(pEm)->Cnt = (uchar)(EM21_FP(pEm)->Cnt - 1) - Gacha_ch() * 3;
      if ((char)EM21_FP(pEm)->Cnt < 0) {
        break;
      }
      pEm->Pos_y -= EM21_FP(pEm)->Tmp_0;
      EM21_FP(pEm)->Tmp_0 -= 15;
      if (--EM21_FP(pEm)->Cnt2 == 0xff) {
        pEm->Routine_2 = 4;
      }
      return;
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      EM21_FP(pEm)->Cnt = (uchar)(EM21_FP(pEm)->Cnt - 1) - Gacha_ch() * 3;
      if ((char)EM21_FP(pEm)->Cnt < 0) {
        break;
      }
      EM21_FP(pEm)->Tmp_0 += 15;
      pEm->Pos_y += EM21_FP(pEm)->Tmp_0;
      if (--EM21_FP(pEm)->Cnt3 == 0xff) {
        SET_MOTION(pEm, EM21_MOT_PECK, 0, 7, 0);
        pEm->Routine_2 = 1;
        EM21_FP(pEm)->Cnt2 = 7;
      }
      return;
    case 5:
      break;
    default:
      return;
  }
  EM21_FP(pEm)->Idly_cnt = Rnd() & 0x7f;
  EM21_FP(pEm)->Idly_flg = Rnd_area();
  Em21_r1_set(pEm, EM21_MV_FLIGHT);
  if (EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER) {
    Em21_atd_set(pEm, 350);
    Em21_set_flg_all(EM21_FLG_RUN_AWAY);
    G.Player.Routine_2 = 3;
  }
}

void Em21_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  (*Em21_dm[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em21_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      Snd_se_enem(EM21_SE_HURT, pEm);
      SET_MOTION(pEm, EM21_MOT_HIT, 0, 7, 0);
      pEm->Spd_y = 0;
      pEm->Spd_x = 0;
      EM21_FP(pEm)->Sca_cnt = 0;
      EM21_FP(pEm)->Tmp_0 = 0;
      Y = (short)Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);
      EM21_FP(pEm)->Tmp_1 = Y - pEm->Cdir_y;
      G.pEm->Spd_x = 100;
      if (Rnd() & 1) {
        EM21_FP(pEm)->Tmp_2 = 200;
      } else {
        EM21_FP(pEm)->Tmp_2 = -200;
      }
      Em_21_blood_call(pEm);
      Em_21_feather_call(pEm, (Rnd() & 1) | 2);
      EM21_FP(pEm)->Cnt = 3;
      EM21_FP(pEm)->Cnt2 = 3;
      pEm->Routine_2 = 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
    case 2:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Em_21_feather_call(pEm, 1);
      }
      if (--EM21_FP(pEm)->Cnt2 == 0xff) {
        Em_21_feather_call(pEm, 1);
      }
      EM21_FP(pEm)->Tmp_0 += 20;
      pEm->Pos_y += EM21_FP(pEm)->Tmp_0;
      Add_speedXZ(G.pEm, EM21_FP(pEm)->Tmp_1);
      if (EM21_FP(pEm)->Tmp_2 < 0) {
        if (pEm->Cdir_z > -2048) {
          pEm->Cdir_z += EM21_FP(pEm)->Tmp_2;
        }
      } else if (pEm->Cdir_z < 2048) {
        pEm->Cdir_z += EM21_FP(pEm)->Tmp_2;
      }
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        pEm->Pos_y = Y;
        SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
        EM21_FP(pEm)->Cnt = Rnd() & 0xf;
        pEm->Cdir_z = 0;
        if (pEm->Life < 0) {
          EM21_FP(pEm)->Cnt = 11;
          Em_dead_flg_on(pEm);
          pEm->Routine_2 = 5;
        } else {
          pEm->Routine_2 = 3;
        }
      }
      break;
    case 3:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = 4;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pEm->Move_cnt--;
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 1024)) {
          Em21_r0_set(pEm, 1, EM21_MV_JUMP);
        } else {
          pEm->Timer0 = Rnd() & 0xf;
          Em21_r0_set(pEm, 1, EM21_MV_WAIT);
        }
      }
      break;
    case 5:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Em21_r0_set(pEm, 7, 0);
      }
      break;
  }
}

void Em21_dm01(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  ulong Dir;
  ulong R;

  pEm->Spd_y = 0;
  Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);
  R = Rnd();
  Em21_parts_bobm_set(&pEm->pSin_parts_ptr[0], Dir);
  if (R & 1) {
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[1], Dir);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[2], Dir);
  } else {
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[1], Dir);
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[2], Dir);
  }
  if (R & 2) {
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[3], Dir);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[4], Dir);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[5], Dir);
  } else {
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[3], Dir);
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[4], Dir);
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[5], Dir);
  }
  if (R & 4) {
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[6], Dir);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[7], Dir);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[8], Dir);
  } else {
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[6], Dir);
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[7], Dir);
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[8], Dir);
  }
  Em21_parts_bobm_set(&pEm->pSin_parts_ptr[9], Dir);
  Em21_parts_bobm_set(&pEm->pSin_parts_ptr[10], Dir);
  if (R & 8) {
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[11], Dir);
  } else {
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[11], Dir);
  }
  if (R & 0x10) {
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[12], Dir);
  } else {
    Em21_parts_fall_set(&pEm->pSin_parts_ptr[12], Dir);
  }
  Em_21_blood_call(pEm);
  Em_21_blood_call(pEm);
  Em_21_blood_call(pEm);
  Em_21_feather_call(pEm, (Rnd() & 3) | 8);
  Em_dead_flg_on(pEm);
  Em21_r0_set(pEm, 7, 1);
}

void Em21_parts_bobm_set(PARTS_W *pP, short Dir) {
  if (G.Option_flg & OPT_VIOLENCE_HIGH) {
    pP->Be_flg |= PARTS_BURST;
  } else {
    pP->Be_flg = 0;
  }
  BOMB_FP(pP)->V0_z = 800;
  BOMB_FP(pP)->G = 10;
  BOMB_FP(pP)->V0_x = Dir;
  BOMB_FP(pP)->Cnt0 = 0;
  BOMB_FP(pP)->V0_y = 0;
  BOMB_FP(pP)->Gxz = -100;
  pP->Poly_rgb = 0x101040;
}

void Em21_parts_fall_set(PARTS_W *pP, short Dir) {
  if (G.Option_flg & OPT_VIOLENCE_HIGH) {
    pP->Be_flg |= PARTS_FLY_OFF;
  } else {
    pP->Be_flg = 0;
  }
  pP->Old_x = Dir + Rnd() * 4;
  pP->Timer3 = 0;
  pP->Old_z = (Rnd() & 0x7f) + 100;
  pP->Old_y = 0;
  pP->Timer1 = 20;
  pP->Old_x2 = 0;
  pP->Old_y2 = Rnd() << 4;
  pP->Old_z2 = 0;
}

void Em21_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      Em_dead_flg_on(pEm);
      Snd_se_enem(EM21_SE_HURT, pEm);
      Em21_atd_set(pEm, 100);
      pEm->Life = -1;
      Em_21_blood_call(pEm);
      Em_21_feather_call(pEm, (Rnd() & 3) + 3);
      SET_MOTION(pEm, EM21_MOT_HIT, 0, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
    case 2:
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_y += pEm->Spd_y;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Spd_y += 20;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        EM21_FP(pEm)->Cnt = 8;
        pEm->Pos_y = Y;
        pEm->Cdir_z = 0;
        pEm->Routine_2 = 3;
      }
      if (pEm->Sca_info & 1) {
        if (pEm->Be_flg & BE_SCA_PUSHED) {
          pEm->Cdir_x = (Rnd() & 1) * 0x800 + 0x400;
          pEm->Cdir_y = Rnd() << 4;
          pEm->Cdir_z = 0;
        } else {
          pEm->Cdir_z = (Rnd() & 1) * 0x800 + 0x400;
          pEm->Cdir_x = Rnd() << 4;
          pEm->Cdir_y = 0;
        }
        SET_MOTION(pEm, EM21_MOT_FLAP, 0, 0, 0);
        pEm->Move_cnt = 3;
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
        Em21_r0_set(pEm, 7, 2);
      }
      break;
    case 3:
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
        EM21_FP(pEm)->Cnt = 11;
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Em21_r0_set(pEm, 7, 0);
      }
      break;
    case 5:
      break;
  }
}

void Em21_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      Em_dead_flg_on(pEm);
      Snd_se_enem(EM21_SE_HURT, pEm);
      Em21_atd_set(pEm, 10);
      pEm->Life = -1;
      Em_21_blood_call(pEm);
      Em_21_feather_call(pEm, (Rnd() & 3) + 5);
      pEm->Cdir_y = G.Player.Cdir_y;
      pEm->Spd_x = 600;
      SET_MOTION(pEm, EM21_MOT_HIT, 0, 7, 0);
      pEm->Routine_2 = 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
    case 2:
      Add_speedXZ(pEm, 0);
      pEm->Pos_y += pEm->Spd_y;
      pEm->Spd_y += 20;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        EM21_FP(pEm)->Cnt = 16;
        pEm->Pos_y = Y;
        pEm->Spd_y = 0;
        pEm->Routine_2 = 3;
      }
      if (pEm->Sca_info & 1) {
        Snd_se_enem(EM21_SE_HURT, pEm);
        Em_21_blood_call(pEm);
        pEm->Spd_x = 20;
        pEm->Spd_y = 0;
        pEm->Routine_2 = 4;
        pEm->Cdir_y += 0x800;
      }
      break;
    case 3:
      Add_speedXZ(pEm, 0);
      pEm->Spd_x >>= 1;
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Em21_r0_set(pEm, 7, 3);
      }
      break;
    case 4:
      pEm->Pos_y += pEm->Spd_y;
      pEm->Spd_y += 20;
      Add_speedXZ(pEm, 0);
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Em21_atd_set(pEm, 350);
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        pEm->Pos_y = Y;
        pEm->Spd_y = 0;
        Em21_r0_set(pEm, 7, 3);
      }
      break;
  }
}

void Em21_Die(void) {
}

void Em21_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  (*Em21_sce_mv[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em21_sce_wait(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em21_mv_wait_i(pEm, Kan, Seq);
  switch (pEm->Routine_3) {
    case 0:
      EM21_FP(pEm)->Flg |= EM21_FLG_SILENT;
      pEm->Routine_3++;
    case 1:
      if (pEm->Sce_free0 & EM21_CUE_TAKE_OFF) {
        pEm->Sce_free0 = 0;
        Em21_r0_set(pEm, 1, EM21_MV_GO_WAIT);
      }
      break;
    case 2:
      EM21_FP(pEm)->Flg &= ~EM21_FLG_SILENT;
      pEm->Routine_3++;
    case 3:
      if ((pEm->Sce_free0 & EM21_CUE_TAKE_OFF) || (G.Room_player_flg & ROOM_PL_SHOT)) {
        pEm->Sce_free0 = 0;
        Em21_r0_set(pEm, 1, EM21_MV_GO_WAIT);
      }
      break;
  }
}

void Em21_sce_rush(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Sce_free0 & EM21_CUE_RUSH) {
        pEm->Sce_free0 = 0;
        Em21_atd_set(pEm, 50);
        SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
        pEm->Spd_x = 300;
        pEm->Spd_y = -20;
        EM21_FP(pEm)->Cnt = 3;
        pEm->Routine_2 = 1;
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
      }
      break;
    case 1:
      Goto00(pEm, -12500, -12852, 96);
      Add_speedXYZ(pEm, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        Snd_se_enem(EM21_SE_WING_FLAP, pEm);
        EM21_FP(pEm)->Cnt = 60;
        EM21_FP(pEm)->Cnt2 = 5;
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      Goto00(pEm, -3919, -12288, 96);
      Add_speedXYZ(pEm, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        EM21_FP(pEm)->Idly_cnt = 255;
        EM21_FP(pEm)->Idly_flg = 0;
        Em21_atd_set(pEm, 350);
        Em21_r0_set(pEm, 1, EM21_MV_FLIGHT);
      }
      break;
  }
}

void Em21_sce_crash(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Be_flg |= (BE_NO_DRAW | BE_NO_SCA);
      pEm->Type |= TYPE_SCE;
    case 1:
      if (pEm->Sce_free0 & EM21_CUE_CRASH_IN) {
        SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
        pEm->Spd_x = 300;
        EM21_FP(pEm)->Cnt = 6;
        pEm->Routine_2 = 2;
        pEm->Sce_free0 = 0;
        pEm->Spd_y = 0;
        pEm->Be_flg &= ~BE_NO_DRAW;
        pEm->Type &= ~TYPE_SCE;
      }
      break;
    case 2:
      Add_speedXYZ(pEm, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pEm->Spd_x -= 10;
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Be_flg &= ~BE_NO_SCA;
        Em21_r0_set(pEm, 1, EM21_MV_FLIGHT);
      }
      break;
  }
}

void Em21_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em21_dead_mv[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em21_dead_normal(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  int Flg;
  int Bit;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Damage_cnt = DAMAGE_LOCK;
      SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
      pEm->Be_flg |= BE_NO_OBA;
      EM21_FP(pEm)->Cnt = (Rnd() & 0x1f) + 25;
      pEm->Timer0 = EM21_FP(pEm)->Cnt;
      Kage_work9_color_set(pEm->pKage_work, G.Kage_rgb);
      pEm->pKage_work->Half_x = 400;
      pEm->pKage_work->Half_z = 400;
      pEm->Timer1 = 60;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        if (pEm->Timer0 > 90) {
          pEm->Move_cnt = 11;
          EM21_FP(pEm)->Cnt = 6;
        } else if (Rnd() & 1) {
          pEm->Move_cnt = 0;
          EM21_FP(pEm)->Cnt = 12;
        } else {
          pEm->Move_cnt = 11;
          EM21_FP(pEm)->Cnt = 7;
        }
        pEm->Routine_2 = 2;
      }
      if (pEm->Timer1) {
        pEm->Timer1--;
        pEm->pKage_work->Half_x += 10;
        pEm->pKage_work->Half_z += 10;
      }
      break;
    case 2:
      Flg = 1;
      if (pEm->Timer0 > 90) {
        Bit = ++EM21_FP(pEm)->Cnt2 & 1;
        Flg = Bit == 0;
      }
      if (Flg) {
        if (!pEm->Move_cnt && (Rnd() & 1) && pEm->Timer0 < 90) {
          Snd_se_enem(EM21_SE_HURT, pEm);
        }
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
        EM21_FP(pEm)->Cnt--;
      }
      if (!EM21_FP(pEm)->Cnt) {
        pEm->Timer0 += 10 + (Rnd() & 0xf);
        if (pEm->Timer0 > 150) {
          pEm->Routine_2 = 3;
        } else {
          EM21_FP(pEm)->Cnt = pEm->Timer0;
          pEm->Routine_2 = 1;
        }
      }
      break;
  }
}

void Em21_dead_bomb(ENEMY_WORK *pEm) {
  if (!pEm->Routine_2) {
    pEm->Damage_cnt = DAMAGE_LOCK;
    pEm->Be_flg |= BE_NO_OBA;
    pEm->pKage_work->Be_flg = 0;
    pEm->Routine_2 = 1;
  }
}

void Em21_dead_bow(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Y;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Damage_cnt = DAMAGE_LOCK;
      pEm->Routine_2 = 1;
      pEm->Be_flg |= BE_NO_OBA;
      EM21_FP(pEm)->Cnt = (Rnd() & 0x1f) + 25;
      pEm->Timer0 = EM21_FP(pEm)->Cnt;
      pEm->pKage_work->Be_flg = 0;
      pEm->Timer1 = 60;
      pEm->Routine_2 = 1;
    case 1:
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        SET_MOTION(pEm, EM21_MOT_FLAP, 0, 7, 0);
        if (pEm->Timer0 > 120) {
          EM21_FP(pEm)->Cnt = (Rnd() & 1) * 5 + 10;
        } else {
          EM21_FP(pEm)->Cnt = (Rnd() & 7) * 5 + 5;
        }
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      Y = 1;
      if (pEm->Timer0 > 100) {
        Y = (++EM21_FP(pEm)->Cnt2 & Y) < (ulong)Y;
      }
      if (Y) {
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
        if (pEm->Timer0 < 100) {
          pEm->Move_cnt++;
        }
        EM21_FP(pEm)->Cnt--;
      }
      if (EM21_FP(pEm)->Cnt == 0) {
        pEm->Timer0 += (Rnd() & 0xf) + 10;
        if (pEm->Timer0 > 150) {
          pEm->Spd_y = 0;
          pEm->Routine_2 = 3;
        } else {
          pEm->Routine_2 = 1;
          EM21_FP(pEm)->Cnt = pEm->Timer0;
        }
      }
      break;
    case 3:
      pEm->Pos_y += pEm->Spd_y;
      pEm->Spd_y += 20;
      Y = pEm->Ground - 250;
      if (Y < pEm->Pos_y) {
        Em21_atd_set(pEm, 350);
        Snd_se_enem(EM21_SE_HIT_GROUND, pEm);
        SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
        EM21_FP(pEm)->Cnt = 11;
        pEm->Cdir_z = 0;
        pEm->Cdir_x = 0;
        pEm->Pos_y = Y;
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--EM21_FP(pEm)->Cnt == 0xff) {
        pEm->Routine_2 = 5;
      }
      break;
    case 5:
      break;
  }
}

void Em21_dead_instant(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Damage_cnt = DAMAGE_LOCK;
      SET_MOTION(pEm, EM21_MOT_GET_UP, 0, 7, 0);
      pEm->Be_flg |= BE_NO_OBA;
      Kage_work9_color_set(pEm->pKage_work, G.Kage_rgb);
      pEm->pKage_work->Half_x = 400;
      pEm->pKage_work->Half_z = 400;
      pEm->Timer1 = 60;
      EM21_FP(pEm)->Cnt = 11;
      pEm->Routine_2 = 1;
    case 1:
      if (EM21_FP(pEm)->Cnt) {
        EM21_FP(pEm)->Cnt--;
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      }
      if (pEm->Timer1) {
        pEm->Timer1--;
        pEm->pKage_work->Half_x += 10;
        pEm->pKage_work->Half_z += 10;
      } else {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      break;
  }
}

void Em21_foot_set(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  MATRIX Tm;

  pP = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP->M, &Tm);
  CompM(&Tm, (MATRIX *)pP[11].M, &Tm);
  pEm->Pos_x -= Tm.t[0] - pP[11].Workm.t[0];
  pEm->Pos_z -= Tm.t[2] - pP[11].Workm.t[2];
}

void Em21_r0_set(ENEMY_WORK *pEm, uchar R0, uchar R1) {
  pEm->Routine_0 = R0;
  pEm->Routine_1 = R1;
  SET_ROUTINE_2_3(pEm, 0, 0);
}

void Em21_r1_set(ENEMY_WORK *pEm, uchar R1) {
  pEm->Routine_1 = R1;
  SET_ROUTINE_2_3(pEm, 0, 0);
}

void Em21_sca_avoid_ck(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  ulong Dir;
  ulong d;

  Dir = pEm->Cdir_y & 0xfff;
  if (pEm->Sca_info & 1) {
    if (EM21_FP(pEm)->Sca_cnt == 0 && pEm->Spd_x > 230) {
      Sv.vx = pEm->Pos_x;
      Sv.vy = pEm->Pos_y;
      Sv.vz = pEm->Pos_z;
      d = Sca_get_dir((VECTOR *)&Sv, pEm->pSca_hit_data);
      if (d == 2) {
        if (Dir < 128 || Dir > 3968) {
          Em21_r1_set(pEm, EM21_MV_FALL);
        }
      } else if ((((d << 10) + 1920) & 0xfff) < Dir && Dir < (((d << 10) + 2176) & 0xfff)) {
        Em21_r1_set(pEm, EM21_MV_FALL);
      }
    }
    if (EM21_FP(pEm)->Sca_cnt > 10) {
      if (!(Rnd() & 0x7f)) {
        Em21_r1_set(pEm, EM21_MV_LANDING);
      } else {
        Em21_r1_set(pEm, EM21_MV_QUICK_TURN);
      }
    }
    if (pEm->Spd_x > 100) {
      pEm->Spd_x -= 4;
    }
    EM21_FP(pEm)->Sca_cnt++;
  } else {
    EM21_FP(pEm)->Sca_cnt = 0;
  }
}

void Em21_attack_ck(ENEMY_WORK *pEm) {
  if (G.Player.Life < 0) {
    return;
  }
  if ((pEm->Free[4] & 0xa) == 0xa) {
    Em21_r1_set(pEm, EM21_MV_PECK_APPROACH);
    EM21_FP(pEm)->Na_cnt = 0;
    EM21_FP(pEm)->Flg &= ~(EM21_FLG_PL_GRABBED | EM21_FLG_NO_WANDER);
  } else if (EM21_FP(pEm)->Na_cnt) {
    EM21_FP(pEm)->Na_cnt--;
  } else if (pEm->L_pl > 900 && pEm->L_pl < 7200 && !(G.Room_enemy_flg & 1) &&
             (EM21_FP(pEm)->Flg & EM21_FLG_PL_VISIBLE) && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256)) {
    G.Room_enemy_flg |= 1;
    EM21_FP(pEm)->Flg |= EM21_FLG_ATTACKER;
    if (!(Rnd() & 0xf)) {
      Em21_r1_set(pEm, EM21_MV_CRASH_APPROACH);
    } else {
      Em21_r1_set(pEm, EM21_MV_PECK_APPROACH);
    }
  } else if (!pEm->At_em_no) {
    if (EM21_FP(pEm)->Obj_cnt == 0 && pEm->Spd_x > 230 && !(G.Room_enemy_flg & 1) &&
        !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256)) {
      Em21_r1_set(pEm, EM21_MV_CRASH);
    }
    if (EM21_FP(pEm)->Obj_cnt > 10) {
      Em21_r1_set(pEm, EM21_MV_QUICK_TURN);
      EM21_FP(pEm)->Idly_cnt = Rnd() & 0x7f;
      EM21_FP(pEm)->Idly_flg = Rnd_area();
    }
    if (pEm->Spd_x > 100) {
      pEm->Spd_x -= 4;
    }
    EM21_FP(pEm)->Obj_cnt++;
  } else {
    EM21_FP(pEm)->Obj_cnt = 0;
  }
}

void Em21_run_away_ck(ENEMY_WORK *pEm) {
  if (EM21_FP(pEm)->Flg & EM21_FLG_RUN_AWAY) {
    Em21_atd_set(pEm, 350);
    EM21_FP(pEm)->Idly_cnt = Rnd() & 0x9d;
    EM21_FP(pEm)->Idly_flg = Rnd_area();
    EM21_FP(pEm)->Na_cnt = 30;
    Em21_r1_set(pEm, EM21_MV_FLIGHT);
    EM21_FP(pEm)->Flg &= ~(EM21_FLG_PL_GRABBED | EM21_FLG_RUN_AWAY | EM21_FLG_NO_WANDER);
  }
}

void Em21_pl_dead_ck(ENEMY_WORK *pEm) {
  if (pEm->L_pl < 1800) {
    Em21_r1_set(pEm, EM21_MV_LANDING);
  }
}

void Em21_lock_off_ck(ENEMY_WORK *pEm) {
  if ((EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER) &&
      (pEm->Routine_1 < EM21_MV_CRASH_APPROACH || pEm->Routine_1 > EM21_MV_PECK)) {
    G.Room_enemy_flg &= ~1;
    EM21_FP(pEm)->Flg &= ~EM21_FLG_ATTACKER;
  }
  if (EM21_FP(pEm)->Flg & EM21_FLG_PL_KILLED) {
    EM21_FP(pEm)->Flg &= ~EM21_FLG_PL_KILLED;
    EM21_FP(pEm)->Pl_dead_cnt = 120;
  }
}

void Em21_set_flg_all(ulong Flg) {
  ENEMY_WORK **ppEm;
  ENEMY_WORK *pEm;

  for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++) {
    pEm = *ppEm;
    if (pEm->Id == EM_CROW && !(EM21_FP(pEm)->Flg & EM21_FLG_ATTACKER)) {
      EM21_FP(pEm)->Flg |= Flg;
      EM21_FP(pEm)->Idly_cnt = 0;
      EM21_FP(pEm)->Idly_flg = 0;
    }
  }
}

void Em_21_blood_call(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  Sv.vx = pEm->Pos_x + (char)Rnd();
  Sv.vy = pEm->Pos_y + (char)Rnd();
  Sv.vz = pEm->Pos_z + (char)Rnd();
  Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x2800), Rnd() << 4, &GsIDMATRIX, &Sv);
}

void Em_21_blood_call2(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  Sv.vx = pEm->Pos_x;
  Sv.vy = pEm->Pos_y;
  Sv.vz = pEm->Pos_z;
  Esp_call(ESP_BIT(ESP_BLOOD, 0x5, 0xc00), pEm->Cdir_y, &GsIDMATRIX, &Sv);
}

void Em_21_feather_call(ENEMY_WORK *pEm, ulong Num) {
  SVECTOR Sv;
  long n = Num;

  while (n--) {
    Sv.vx = pEm->Pos_x + (char)Rnd() * 4;
    Sv.vy = pEm->Pos_y + (char)Rnd() * 4;
    Sv.vz = pEm->Pos_z + (char)Rnd() * 4;
    Esp_call(ESP_BIT(ESP_FEATHER, 0x0, 0x800), Rnd() << 4, &GsIDMATRIX, &Sv);
  }
}

void Em21_atd_set(ENEMY_WORK *pEm, short R) {
  pEm->Atd[0].At_w = R;
  pEm->Atd[0].At_d = R;
  pEm->Atd[0].W = R;
  pEm->Atd[0].D = R;
}

void Pldamege_Em121(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em21_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em21_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM21_PLMOT_HUNCH, 0, 7, 0);
      pEm->Routine_2 = 1;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, EM21_PLMOT_STRUGGLE, 0, 7, 0);
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 3:
      if (G.Player.Life < 0) {
        G.Player.Routine_0 = RT_DIE;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Routine_3 = 0;
        break;
      }
      SET_MOTION(pEm, EM21_PLMOT_RECOVER, 0, 7, 0);
      pEm->Routine_2 = 4;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, 1, 0, 7, 0);
        Em21_r0_set((ENEMY_WORK *)&G.Player, 1, 0);
      }
      break;
    case 5:
      break;
  }
}

void Em21_dummy_br(void) {
}

void Em21_dummy(void) {
}
