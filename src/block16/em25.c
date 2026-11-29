#include "common/common.h"
#include "block16/em25.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;

ushort Em25_life[16] = {109, 109, 109, 109, 129, 109, 109, 129, 109, 109, 109, 129, 109, 99, 109, 109};

ushort Em25_life_easy[16] = {79, 89, 99, 79, 49, 89, 79, 69, 89, 69, 89, 89, 99, 69, 49, 79};

ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};

ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};

ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;

AT_DATA Em25_hit_tbl[4] = {
  {0, 0, 0, 800, 800, 0, 0, -1400, 1000, 1000, 1400, 0, 0},
  {0, 0, 0, 30, 30, 0, 0, -100, 1000, 1000, 1400, 0, 0},
  {0, 0, 0, 30, 30, 0, 0, 0, 1000, 1000, 1400, 0, 0},
  {0, 0, 0, 5, 5, 0, 0, -1, 5, 5, 1, 0, 0},
};

void (*Em25_routine_0[8])() = {
  Em25_Init, Em25_Move, Em25_Damage, Em25_Die, Em25_Scenario, 0, 0, Em25_Dead,
};

void (*Em25_move_tbl[4])() = {
  Em25_Move_floor, Em25_Move_ceiling, Em25_Move_walldown, Em25_Move_wallset,
};

void (*Em25_floor_tbl[10])() = {
  Em25_mv000, Em25_mv01, Em25_mv01, Em25_mv01, Em25_mv04, Em25_mv05, Em25_mv05, Em25_mv07,
  Em25_mv08, Em25_mv09,
};

long Em25_mv01_tbl[3][3] = {{EM25_MOT_WALK, 48, 100}, {EM25_MOT_WALK_SLOW, 16, 60}, {EM25_MOT_WALK_SLOW, 16, 20}};

void (*Em25_ceiling_tbl[12])() = {
  Em25_mv001, Em25_mv011, Em25_mv011, Em25_mv011, Em25_mv04, Em25_mv05, Em25_mv05, Em25_mv071,
  Em25_mv08, Em25_mv09, Em25_mv0a, Em25_mv0b,
};

void (*move_wall_tbl[8])() = {
  Em25_Mv_wall000, Em25_Mv_wall10, Em25_Mv_wall200, Em25_Mv_wall30, Em25_Mv_wall40, Em25_Mv_wall50,
  Em25_Mv_wall60, Em25_Mv_wall70,
};

short ceil_turn_tbl[8] = {64, -64, 64, -64, 32, -64, 64, -32};

void (*move_wallset_tbl[8])() = {
  Em25_Mv_wall001, Em25_Mv_wall10, Em25_Mv_wall201, Em25_Mv_wall30, Em25_Mv_wall40, Em25_Mv_wall50,
  Em25_Mv_wall60, Em25_Mv_wall70,
};

void Em125(ENEMY_WORK *pEm) {
  long y;

  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (EM25_FP(pEm)->No_fire) {
      EM25_FP(pEm)->No_fire--;
    }
    (*Em25_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    pEm->nFloor = -pEm->Pos_y / 1800;
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x600);
    Em25_kage_move(pEm);
    Em25_spark_move(pEm);
  } else if (EM25_FP(pEm)->Float_flg) {
    y = Water_ck(pEm->Pos_x, pEm->Pos_z) + 70;
    if (y < pEm->Ground) {
      pEm->Pos_y = y;
    } else {
      pEm->Pos_y = pEm->Ground;
    }
  }
}

void Em25_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;
  ulong i;
  PARTS_W *pO_ptr;

  pEm->Be_flg |= BE_BLOOD_MASK;
  SET_ROUTINE(pEm, RT_MOVE, 0, 0, 0);
  pEm->Life = (G.System_flg & SYS_EASY ? Em25_life_easy[Rnd() & 0xf] : Em25_life[Rnd() & 0xf]) + (Rnd() & 3);
  pEm->D_life_u = 6;
  pEm->D_life_c = 6;
  pEm->D_life_d = 6;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  for (i = 0; i < 12; i++) {
    pEm->Free[i] = 0;
  }
  SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pO_ptr = &pEm->pSin_parts_ptr[8];
  pEm->Neck_flg = 0;
  pEm->Neck_no = 8;
  NECK_FP(pO_ptr)->N_rot_y = 0;
  NECK_FP(pO_ptr)->N_rot_z = 0;
  NECK_FP(pO_ptr)->Add_dir_y = 96;
  NECK_FP(pO_ptr)->Add_dir_z = 96;
  NECK_FP(pO_ptr)->L_rot_y = 512;
  NECK_FP(pO_ptr)->L_rot_z = 312;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x3200320, 0, (VECTOR *)&pEm->Pos_x);
  pFp = EM25_FP(pEm);
  pFp->Foot_cnt = 8;
  pEm->nOba = 1;
  pEm->Atd[0] = Em25_hit_tbl[0];
  pEm->Eff_at_r = 800;
  if (!Ck_em_id(pEm, &pFp->pPartner, 37, 1)) {
    pFp->pPartner = 0;
  }
  switch (pEm->Type & 0xf) {
    case 0:
      pFp->Place = 0;
      pFp->Flip = 0;
      pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
      break;
    case 2:
    case 3:
      pFp->Place = 1;
      pFp->Flip = 2048;
      pEm->Cdir_z = 2048;
      pEm->Atd[0].Ofs_y = 0;
      pEm->Be_flg |= BE_JTG_HIGH;
      pFp->Down_point = pEm->Pos_y + 1250;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
      pFp->Place = 3;
      pFp->Flip = 2048;
      pFp->Wall_pos = ((uchar)pEm->Type - 4) >> 1;
      pEm->Cdir_y = pFp->Wall_pos << 10;
      pEm->Atd[0] = Em25_hit_tbl[2];
      Sca_ck_hit((VECTOR *)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x400);
      Ck_lock_wall(pEm);
      if (!(pEm->Type & 0xf0)) {
        pFp->Down_point = -3960;
      } else {
        pFp->Down_point = ((pEm->Type & 0xf0) >> 4) * -1800 + 1250;
      }
      pFp->Kage_routine = 1;
      break;
  }
}

void Em25_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  Get_target_pl(pEm);
  (*Em25_move_tbl[EM25_FP(pEm)->Place])(pEm, Kan, Seq);
  Set_gunrange(pEm);
  if (pFp->at_cnt) {
    pFp->at_cnt--;
  }
  if (pFp->Nowall_cnt) {
    pFp->Nowall_cnt--;
  }
  if (pFp->sch_flg) {
    pFp->sc_timer++;
  } else {
    pFp->sc_timer = 0;
    pFp->Rno1_bak = pEm->Routine_1;
    pFp->Rno2_bak = pEm->Routine_2;
    pFp->Rno3_bak = pEm->Routine_3;
  }
}

void Em25_Move_floor(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em25_floor_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em25_mv_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = (Rnd() + 10) & 0x1f;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_WALK, 0, 0);
        if (Rnd() & 1) {
          SET_ROUTINE(pEm, RT_MOVE, EM25_MV_TURN, 0, 0);
        }
      }
      break;
  }
}

void Em25_mv000(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir0;
  ushort LL;
  short Dir1;

  Em25_mv_taiki(pEm, Kan, Seq);
  if (EM25_FP(pEm)->Target_pl) {
    LL = pEm->L_spl;
  } else {
    LL = pEm->L_pl;
  }
  Dir0 = Em25_goto00(pEm, 128);
  Em25_goto00(pEm, 256);
  Dir1 = Em25_goto00(pEm, 1024);
  if (Dir1 && LL < 8000) {
    SET_ROUTINE(pEm, RT_MOVE, EM25_MV_FACE, 0, 0);
  }
  if (G.Room_player_flg & ROOM_PL_SHOT) {
    SET_ROUTINE(pEm, RT_MOVE, EM25_MV_DODGE, 0, 0);
    if (Rnd() & 1) {
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_FACE, 0, 0);
    }
  }
  if (!EM25_FP(pEm)->at_cnt) {
    if (LL < 7500 && !Dir0 && LL > 3000) {
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_ATTACK, 0, 0);
    }
    if (LL < 6000 && !Dir0 && LL > 1000) {
      if (832 >> (Rnd() & 0xf) & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_SPIT, 0, 0);
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_ATTACK, 0, 0);
      }
    }
  }
}

void Em25_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Em25_mv01_tbl[pEm->Routine_1 - 1][0]) << 24) + 0x300;
      pEm->Routine_2 = 1;
      pEm->Spd_z = 0;
      pEm->Timer0 = Rnd() & 0x2e;
    case 1:
      pEm->Cdir_y += Em25_goto00(pEm, Em25_mv01_tbl[pEm->Routine_1 - 1][1]);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Set_foot_se(pEm);
      Em25_foot_set(pEm, 1);
      pEm->Timer1 = pEm->Spd_x;
      pEm->Spd_x += Em25_mv01_tbl[pEm->Routine_1 - 1][2];
      if (--pEm->Timer0 == -1 || (!EM25_FP(pEm)->Place &&
                                  (EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 1500)) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      }
      break;
  }
  Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
}

void Em25_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_WALK_SLOW, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = (Rnd() + 10) & 0x3f;
      pEm->Timer1 = 24;
      if (Rnd() & 1) {
        pEm->Timer1 = -24;
      }
      if (EM25_FP(pEm)->Place) {
        pEm->Timer1 = -pEm->Timer1;
      }
    case 1:
      pEm->Cdir_y += pEm->Timer1;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Set_foot_se(pEm);
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      }
      break;
  }
}

void Em25_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Add_dir;
  long Em25_mv03_tbl[2][2] = {{EM25_MOT_WALK, 128}, {EM25_MOT_WALK_SLOW, 32}};

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em25_mv03_tbl[pEm->Routine_1 - 5][0] << 24) + 0x300;
      pEm->Routine_2 = 1;
      pEm->Timer1 = (Rnd() & 0x1f) + 60;
    case 1:
      Add_dir = Em25_goto00(pEm, Em25_mv03_tbl[pEm->Routine_1 - 5][1]);
      pEm->Cdir_y += Add_dir;
      if (--pEm->Timer1 == -1 || !Add_dir) {
        pEm->Routine_2 = 2;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Set_foot_se(pEm);
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      break;
  }
}

void Em25_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  short Dir;
  ulong Flg;

  pTg = EM25_FP(pEm)->Target_pl ? (PLAYER_WORK *)G.pEnemy[1] : &G.Player;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_REAR_UP, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_z = 0;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Spd_x = 100;
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      SET_MOTION(pEm, EM25_MOT_REARED, 0, 3, 0);
      pEm->Timer0 = (Rnd() & 0x1f) + 20;
      pEm->Routine_2 = 3;
    case 3:
      Dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 64);
      pEm->Cdir_y += Dir;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (!Dir) {
        pEm->Routine_2 = 4;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
      }
      break;
    case 4:
      SET_MOTION(pEm, EM25_MOT_REARED, 0, 3, 0);
      pEm->Routine_2 = 5;
      pEm->Timer0 = (Rnd() & 0x1f) + 10;
      pEm->Spd_x = 300;
    case 5:
      Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 16);
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Flg = --pEm->Timer0 == -1 || pEm->At_em_no != 255 || (pEm->Sca_info & 1) ||
          Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 512);
      if (Flg) {
        pEm->Routine_2 = 6;
      }
      if (Em25_atck_ck(pEm, 1500, 4300)) {
        pEm->Routine_2 = 6;
      }
      break;
    case 6:
      SET_MOTION(pEm, EM25_MOT_REAR_DOWN, 0, 3, 0);
      pEm->Spd_x = 100;
      pEm->Routine_2 = 7;
    case 7:
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 8:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      EM25_FP(pEm)->at_cnt = 15;
      break;
  }
  Set_foot_se(pEm);
}

void Em25_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Off_sv;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_SPIT, 0, 3, 0);
      pEm->Routine_2 = 1;
      Set_poison(pEm, EM25_FP(pEm)->Place + 8, pEm->Cdir_y + EM25_FP(pEm)->Flip);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      EM25_FP(pEm)->at_cnt = 15;
      break;
    case 3:
      if (Em25_mv08sp(pEm, Kan, Seq)) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
        EM25_FP(pEm)->at_cnt = 15;
      }
      break;
  }
  Set_foot_se(pEm);
  Em_seq_sound(pEm);
}

long Em25_mv08sp(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong type;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, EM25_MOT_SPIT_HIGH, 0, 3, 0);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (*pEm->pNow_seq & EM25_SEQ_SPIT) {
        pEm->Routine_3 = 2;
        Snd_se_enem(EM25_SE_SPIT, pEm);
        if (EM25_FP(pEm)->Place < 2) {
          Set_poison(pEm, EM25_FP(pEm)->Place + 8, pEm->Cdir_y + EM25_FP(pEm)->Flip);
          return 0;
        }
        if ((EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 3000) {
          type = 137;
        } else {
          type = 136;
        }
        Set_poison(pEm, type, Get_wallshot(pEm));
        return 0;
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_3 = 3;
      }
      break;
    case 3:
      return 1;
  }
  return 0;
}

void Em25_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  MATRIX Tm;
  SVECTOR Tsv;
  ENEMY_WORK *pTg;

  pTg = EM25_FP(pEm)->Target_pl ? G.pEnemy[1] : (ENEMY_WORK *)&G.Player;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_HOP, 0, 3, 0);
      pEm->Routine_2 = 1;
      Tsv.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);
      Tsv.vx = 0;
      Tsv.vy += Rnd() + 896 + (Rnd() & 1) * 0x800;
      Tsv.vz = 0;
      pEm->Timer0 = Tsv.vy;
      RotMatrix(&Tsv, &Tm);
      Tsv.vx = (Rnd() & 0x3f) + 400;
      Tsv.vy = 0;
      Tsv.vz = 0;
      ApplyMatrixSV(&Tm, &Tsv, (SVECTOR *)&pEm->Spd_x);
    case 1:
      pEm->Cdir_y += Em25_goto00(pEm, 96);
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip + pEm->Timer0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      EM25_FP(pEm)->sc_timer = 0;
      break;
  }
}

void Em25_Move_ceiling(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em25_ceiling_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em25_mv001(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir0;
  ushort LL;

  Em25_mv_taiki(pEm, Kan, Seq);
  if (EM25_FP(pEm)->Target_pl) {
    LL = pEm->L_spl;
  } else {
    LL = pEm->L_pl;
  }
  Dir0 = Em25_goto00(pEm, 128);
  Em25_goto00(pEm, 256);
  Em25_goto00(pEm, 1024);
  if (G.Room_player_flg & ROOM_PL_SHOT) {
    SET_ROUTINE(pEm, RT_MOVE, EM25_MV_DODGE, 0, 0);
    if (Rnd() & 1) {
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_FACE, 0, 0);
    }
  }
  if (!EM25_FP(pEm)->at_cnt) {
    if (LL > 3000 && LL < 7500) {
      if (!Dir0 && 832 >> (Rnd() & 0xf) & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_ATTACK, 0, 0);
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_WALK, 0, 0);
      }
    }
    if (LL < 3000 && !Dir0) {
      if (832 >> (Rnd() & 0xf) & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_SPIT, 0, 0);
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_ATTACK, 0, 0);
      }
    }
  }
}

void Em25_mv011(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pTg;
  long Dist;
  ulong Flg;

  Em25_mv01(pEm, Kan, Seq);
  pTg = EM25_FP(pEm)->pPartner;
  Dist = 9999;
  if (pTg && pTg->Routine_0 != RT_DEAD) {
    Dist = SquareRoot0((pEm->Pos_x - pTg->Pos_x) * (pEm->Pos_x - pTg->Pos_x) +
                       (pEm->Pos_z - pTg->Pos_z) * (pEm->Pos_z - pTg->Pos_z));
    if (EM25_FP(pTg)->Place < 2) {
      Dist = 9999;
    }
  }
  if (!Sca_ck_hit((VECTOR *)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x200) &&
      Sca_ck_hit((VECTOR *)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x400)) {
    if (Dist < 2500) {
      pEm->Routine_1 = pTg ? EM25_MV_AVOID : EM25_MV_TURN;
      SET_ROUTINE_2_3(pEm, 0, 0);
    } else if (!EM25_FP(pEm)->Nowall_cnt && !(G.Room_enemy_flg & 0x20)) {
      if ((EM25_FP(pEm)->Wall_pos = Ck_lock_wall(pEm))) {
        EM25_FP(pEm)->Wall_pos--;
        Flg = !Ck_wall_edge(pEm, 1024) && !Ck_wall_edge(pEm, -1024);
        if (Flg && Ck_near_wall(pEm, EM25_FP(pEm)->pWall, EM25_FP(pEm)->Wall_pos)) {
          pEm->Routine_1 = EM25_MV_TO_WALL;
          SET_ROUTINE_2_3(pEm, 0, 0);
          EM25_FP(pEm)->Cont_flg = 1;
          G.Room_enemy_flg |= 0x20;
        }
      }
    } else {
      pEm->Routine_1 = EM25_MV_TURN;
      SET_ROUTINE_2_3(pEm, 0, 0);
    }
  }
}

void Em25_mv071(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Add_dir;
  ulong Flg;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM25_MOT_REAR_UP, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_z = 0;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Spd_x = 100;
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      break;
    case 2:
      SET_MOTION(pEm, EM25_MOT_REARED, 0, 3, 0);
      pEm->Timer0 = (Rnd() & 0x1f) + 45;
      pEm->Routine_2 = 3;
    case 3:
      Add_dir = Em25_goto00(pEm, 64);
      pEm->Cdir_y += Add_dir;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (!Add_dir) {
        pEm->Routine_2 = 4;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
      }
      break;
    case 4:
      SET_MOTION(pEm, EM25_MOT_REARED, 0, 3, 0);
      pEm->Routine_2 = 5;
      pEm->Timer0 = (Rnd() & 0x1f) + 10;
      pEm->Timer2 = 1;
      pEm->Spd_x = 300;
    case 5:
      pEm->Cdir_y += Em25_goto00(pEm, 16);
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (!--pEm->Timer2) {
        Snd_se_enem(EM25_SE_SPIT, pEm);
        Set_poison(pEm, 138, pEm->Cdir_y);
        pEm->Timer2 = 12;
      }
      Flg = --pEm->Timer0 == -1 || (short)Em25_goto00(pEm, 512);
      if (Flg || (pEm->Sca_info & 1) || pEm->At_em_no != 255) {
        pEm->Routine_2 = 6;
      }
      break;
    case 6:
      SET_MOTION(pEm, EM25_MOT_REAR_DOWN, 0, 3, 0);
      pEm->Spd_x = 100;
      pEm->Routine_2 = 7;
    case 7:
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 8:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
      EM25_FP(pEm)->at_cnt = 60;
      break;
  }
  Set_foot_se(pEm);
}

void Em25_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Cdir_y &= 0xfff;
      pEm->Timer0 = (EM25_FP(pEm)->Sc_dir - pEm->Cdir_y) & 0xfff;
      pEm->Timer1 = 24;
      if (pEm->Timer0 & 0x800) {
        pEm->Timer0 = (pEm->Cdir_y - EM25_FP(pEm)->Sc_dir) & 0xfff;
        pEm->Timer1 = -pEm->Timer1;
      }
      SET_MOTION(pEm, EM25_MOT_WALK_SLOW, 0, 3, 0);
    case 1:
      if (pEm->Timer0 > 0) {
        pEm->Cdir_y += pEm->Timer1;
        pEm->Timer0 -= 24;
      } else {
        pEm->Routine_2 = 2;
        pEm->Cdir_y = EM25_FP(pEm)->Sc_dir;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      pEm->Routine_2 = 3;
      pEm->Spd_x = 25;
      pEm->Spd_z = 0;
      pEm->Atd[0] = Em25_hit_tbl[1];
      SET_MOTION(pEm, EM25_MOT_LEAP, 0, 3, 0);
    case 3:
      Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_WALL_INIT, 0, 0);
        EM25_FP(pEm)->Place = 2;
        pEm->Spd_x = 450;
        Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
        pEm->Pos_y += 1250;
        EM25_FP(pEm)->Down_point = pEm->Pos_y;
        EM25_FP(pEm)->Cont_flg = 0;
        G.Room_enemy_flg &= ~0x20;
        Em25_Mv_wall000(pEm, Kan, Seq);
      }
      break;
  }
  Set_foot_se(pEm);
}

void Em25_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pTg;

  pTg = EM25_FP(pEm)->pPartner;
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM25_MOT_WALK, 0, 3, 0);
    pEm->Timer0 = 60;
    pEm->Timer1 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
  }
  pEm->Cdir_y += pEm->Timer1;
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  Set_foot_se(pEm);
  Em25_foot_set(pEm, 1);
  pEm->Spd_x += Em25_mv01_tbl[0][2];
  if (--pEm->Timer0 == 0) {
    SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
  }
  if (!(pEm->Sca_info & 1)) {
    Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
  }
}

void Em25_Move_walldown(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*move_wall_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em25_wall_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (EM25_FP(pEm)->Wall_pos & 1) {
    pEm->Cdir_x = pEm->Cdir_y;
    pEm->Cdir_z = 0;
  } else {
    pEm->Cdir_x = 0;
    pEm->Cdir_z = 1024;
  }
  pEm->Atd[0] = Em25_hit_tbl[2];
  EM25_FP(pEm)->Sc_dir = 0;
  EM25_FP(pEm)->Kage_routine = 1;
  SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
}

void Em25_Mv_wall000(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long dist;
  long water;
  ENEMY_WORK *pTg;

  Em25_wall_init(pEm, Kan, Seq);
  pTg = EM25_FP(pEm)->Target_pl ? G.pEnemy[1] : (ENEMY_WORK *)&G.Player;
  dist = pTg->Pos_y - pEm->Pos_y;
  if (dist > 3500) {
    water = Water_ck(pEm->Pos_x, pEm->Pos_z);
    if (water >= pEm->Ground) {
      pEm->Timer0 = (dist - 3500) / 100;
    } else {
      pEm->Timer0 = (water - 2200 - pEm->Pos_y) / 100;
      if (pEm->Timer0 < 0) {
        pEm->Timer0 = 0;
      }
    }
    if (pEm->Timer0) {
      pEm->Timer0 += Rnd() & 3;
      pEm->Routine_1 = EM25_WALL_CRAWL;
      SET_ROUTINE_2_3(pEm, 0, 0);
      EM25_FP(pEm)->Em_next = 2;
      return;
    }
  }
  pEm->Routine_1 = EM25_WALL_WAIT;
  SET_ROUTINE_2_3(pEm, 1, 0);
  pEm->Timer0 = (Rnd() & 0xf) + 30;
}

void Em25_Mv_wall10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    pEm->Spd_x = 100;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;
    SET_MOTION(pEm, EM25_MOT_WALK, 0, 3, 0);
  }
  if (pEm->Timer0 != 0) {
    Em25_add_speed(pEm, 0, 0, 0);
    pEm->Timer0--;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  Set_foot_se(pEm);
  if (pEm->Timer0 == 0) {
    SET_ROUTINE_2_3(pEm, 0, 0);
    pEm->Routine_1 = EM25_FP(pEm)->Em_next;
    pEm->Timer0 = (Rnd() & 0xf) + 0xf;
  }
}

void Em25_Mv_wall200(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  if (!--pEm->Timer0) {
    if ((EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 3000 && 832 >> (Rnd() & 0xf) & 1) {
      pEm->Routine_1 = EM25_WALL_SPIT;
    } else {
      pEm->Routine_1 = EM25_WALL_TURN;
    }
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}

void Em25_Mv_wall30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer1 = Ck_wall_to_pl(pEm, 32);
      if (!pEm->Timer1) {
        pEm->Routine_1 = EM25_WALL_SPIT;
        SET_ROUTINE_2_3(pEm, 0, 0);
        break;
      }
      pEm->Timer0 = pEm->Timer1 > 0 ? 1024 : -1024;
      if (!EM25_FP(pEm)->Wall_pos) {
        pEm->Timer0 = -pEm->Timer0;
      }
    case 1:
      pEm->Routine_2 = 2;
      pEm->Timer2 = (Rnd() & 0xf) + 15;
      SET_MOTION(pEm, EM25_MOT_WALK, 0, 3, 0);
    case 2:
      Em25_wall_rot(pEm, pEm->Timer1);
      if ((EM25_FP(pEm)->Sc_dir & 0xfff) == (pEm->Timer0 & 0xfff)) {
        pEm->Routine_1 = EM25_WALL_ATTACK;
        SET_ROUTINE_2_3(pEm, 0, 0);
        break;
      }
      if (!--pEm->Timer2) {
        pEm->Routine_2 = 3;
        pEm->Timer2 = (Rnd() & 0xf) + 1;
        SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
      }
      break;
    case 3:
      if (!--pEm->Timer2) {
        pEm->Routine_2 = 1;
      }
      break;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  Set_foot_se(pEm);
}

void Em25_Mv_wall40(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ushort dd;
  long a;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer1 = EM25_FP(pEm)->Em_next ? 64 : ceil_turn_tbl[Rnd() & 7];
      EM25_FP(pEm)->Cont_flg = 1;
    case 1:
      pEm->Routine_2 = 2;
      if (!EM25_FP(pEm)->Em_next) {
        pEm->Timer2 = (Rnd() & 0xf) + 15;
      } else {
        pEm->Timer2 = -1;
      }
      a = pEm->Timer1;
      if (a < 0) {
        a = -a;
      }
      if (a == 32) {
        SET_MOTION(pEm, EM25_MOT_WALK, 0, 3, 0);
      } else {
        SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 3, 0);
      }
    case 2:
      Em25_wall_rot(pEm, pEm->Timer1);
      a = pEm->Timer1;
      if (a < 0) {
        a = -a;
      }
      dd = a;
      if (((EM25_FP(pEm)->Sc_dir & 0xfff) - 2048 + dd & 0xfff) <= dd * 2) {
        if (G.Room_enemy_flg & 0x20) {
          pEm->Routine_2 = 4;
          SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
        } else {
          pEm->Routine_2 = 5;
        }
      }
      if (!--pEm->Timer2) {
        pEm->Routine_2 = 3;
        pEm->Timer2 = (Rnd() & 0xf) + 15;
        SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
      }
      break;
    case 3:
      if (!--pEm->Timer2) {
        pEm->Routine_2 = 1;
      }
      break;
    case 4:
      if (G.Room_enemy_flg & 0x20) {
        break;
      }
    case 5:
      pEm->Routine_2 = 6;
      EM25_FP(pEm)->Sc_dir = 2048;
      EM25_FP(pEm)->Cont_flg = 1;
      G.Room_enemy_flg |= 0x20;
      pEm->Spd_x = 100;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      SET_MOTION(pEm, EM25_MOT_WALK, 0, 3, 0);
      break;
    case 6:
      Em25_add_speed(pEm, 0, 0, 0);
      if (pEm->Pos_y <= EM25_FP(pEm)->Down_point) {
        pEm->Pos_y = EM25_FP(pEm)->Down_point;
        pEm->Routine_1 = EM25_WALL_TO_CEIL;
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
      break;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  Set_foot_se(pEm);
}

void Em25_Mv_wall50(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pTg;
  long Dist;

  Dist = 9999;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      if (EM25_FP(pEm)->Wall_pos & 1) {
        pEm->Spd_x = 0;
        pEm->Spd_y = 25;
      } else {
        pEm->Spd_x = 25;
        pEm->Spd_y = 0;
      }
      pEm->Spd_z = 0;
      pEm->Atd[0] = Em25_hit_tbl[1];
      SET_MOTION(pEm, EM25_MOT_IDLE, 0, 3, 0);
    case 1:
      pTg = EM25_FP(pEm)->pPartner;
      if (pTg && pTg->Routine_0 != RT_DEAD) {
        Dist = SquareRoot0((pEm->Pos_x - pTg->Pos_x) * (pEm->Pos_x - pTg->Pos_x) +
                           (pEm->Pos_z - pTg->Pos_z) * (pEm->Pos_z - pTg->Pos_z));
        if (EM25_FP(pTg)->Place != 1) {
          Dist = 9999;
        }
      }
      if (Dist > 2500) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM25_MOT_LEAP, 0, 3, 0);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      Add_speedXYZ(pEm, 0, EM25_FP(pEm)->Sc_dir);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        EM25_FP(pEm)->Place = 1;
        EM25_FP(pEm)->Flip = 2048;
        if (EM25_FP(pEm)->Wall_pos & 1) {
          pEm->Cdir_y = pEm->Cdir_x + 2048;
        } else {
          pEm->Cdir_y += 2048;
        }
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 2048;
        EM25_FP(pEm)->Nowall_cnt = 150;
        pEm->Pos_y -= 475;
        pEm->Spd_x = 1225;
        Add_speedXZ(pEm, EM25_FP(pEm)->Flip);
        pEm->Atd[0] = Em25_hit_tbl[0];
        pEm->Atd[0].Ofs_y = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
        EM25_FP(pEm)->Cont_flg = 0;
        G.Room_enemy_flg &= ~0x20;
        EM25_FP(pEm)->Kage_routine = 0;
      }
      break;
  }
  Set_foot_se(pEm);
}

void Em25_Mv_wall60(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = (Rnd() & 0xf) + 30;
      pEm->Spd_x = 300;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      SET_MOTION(pEm, EM25_MOT_REAR_UP, 0, 3, 0);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM25_MOT_REARED, 0, 3, 0);
      }
      break;
    case 2:
      Em25_add_speed(pEm, 0, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (Ck_wall_edge(pEm, EM25_FP(pEm)->Sc_dir) || pEm->At_em_no != 255 || (pEm->Sca_info & 1)) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM25_MOT_REAR_DOWN, 0, 3, 0);
      }
      if (Em25_atck_ck(pEm, 2000, 4300)) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM25_MOT_REAR_DOWN, 0, 3, 0);
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_1 = EM25_WALL_CLIMB;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM25_FP(pEm)->Em_next = 0;
      }
      break;
  }
  Set_foot_se(pEm);
}

void Em25_Mv_wall70(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short type;
  short ptype;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = 16;
      SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 3, 0);
    case 1:
      type = Ck_wall_to_pl(pEm, 64);
      Em25_wall_rot(pEm, type);
      if (!type || !--pEm->Timer0) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM25_MOT_SPIT, 0, 3, 0);
        ptype = (EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 3000 ? 137 : 136;
        Set_poison(pEm, ptype, Get_wallshot(pEm));
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_1 = EM25_WALL_CLIMB;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM25_FP(pEm)->Em_next = 0;
      }
      break;
    case 3:
      if (Em25_mv08sp(pEm, Kan, Seq)) {
        pEm->Routine_1 = EM25_WALL_CLIMB;
        SET_ROUTINE_2_3(pEm, 0, 0);
        EM25_FP(pEm)->Em_next = 0;
      }
      break;
  }
  Em_seq_sound(pEm);
}

short Get_wallshot(ENEMY_WORK *pEm) {
  short dir;
  long base;
  long d;

  dir = EM25_FP(pEm)->Sc_dir;
  if (EM25_FP(pEm)->Wall_pos == 0) {
    dir = -dir;
  }
  base = EM25_FP(pEm)->Wall_pos * 0x400;
  d = dir;
  return (base + (d - (d >> 2))) & 0xfff;
}

void Em25_Move_wallset(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*move_wallset_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em25_Mv_wall001(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em25_wall_init(pEm, Kan, Seq);
  pEm->Routine_1 = EM25_WALL_WAIT;
  SET_ROUTINE_2_3(pEm, 0, 0);
}

void Em25_Mv_wall201(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  if ((EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 7200 ||
      Ck_near_wall(pEm, EM25_FP(pEm)->pWall, EM25_FP(pEm)->Wall_pos)) {
    if ((EM25_FP(pEm)->Target_pl ? pEm->L_spl & 0x3fffffff : pEm->L_pl) < 3000) {
      pEm->Routine_1 = EM25_WALL_SPIT;
    } else {
      pEm->Routine_1 = EM25_WALL_TURN;
    }
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}
