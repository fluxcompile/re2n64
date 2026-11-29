#include "common/common.h"
#include "block22/em2b.h"

short Em23_life = 240;
short Em23_life_easy = 240;

ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};

ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};

short Em2b_life = 250;
short Em2b_life_easy = 200;

DM_ESP Blood_tbl[36] = {
  {200, 600, 100, 0, 1},
  {100, 400, 0, 300, 2},
  {200, 600, 200, -100, 18},
  {200, 200, 0, 400, 19},
  {100, 700, 100, -100, 19},
  {100, 700, 100, -100, 2},
  {200, 0, 300, -200, 0},
  {200, 100, 0, 200, 18},
  {400, -200, 100, 0, 4},
  {500, -400, -100, 200, 4},
  {300, 600, 100, -400, 1},
  {300, 400, 200, 100, 18},
  {500, -100, 300, 0, 1},
  {100, 0, 100, -400, 7},
  {300, -200, 50, 400, 13},
  {300, -300, 150, -200, 4},
  {500, -200, -250, 300, 5},
  {200, 100, 0, -400, 6},
  {-200, 500, -150, 1901, 2},
  {-200, 100, 50, 2601, 2},
  {-200, 500, -200, 2000, 1},
  {-300, 300, 0, 1601, 18},
  {-200, 100, -100, 1601, 18},
  {-200, 600, 0, 2301, 19},
  {-300, 400, -300, 2001, 1},
  {-400, 100, -400, 1901, 0},
  {-300, -200, 200, 2501, 4},
  {-300, 100, -300, 1701, 5},
  {-200, 400, 100, -1499, 7},
  {-200, 500, -200, -2099, 13},
  {-200, 100, -100, -2299, 5},
  {-200, -100, 100, -1799, 5},
  {-300, -400, -400, -2399, 5},
  {-300, -400, 400, -1699, 5},
  {-200, -200, -100, -1999, 7},
  {-100, -200, -100, -2199, 13},
};

PARTS_FLY Parts_fly[15] = {
  {1, 90, 200, 0, -200, 0, 0, 0, 0, 1},
  {2, 90, 200, 0, -200, 0, 0, 0, 0, 1},
  {4, 90, 200, 0, -200, 0, 0, 0, 0, 1},
  {6, 90, 200, 0, -200, 0, 0, 0, 0, 1},
  {8, 90, 200, 0, -200, 0, 0, 0, 0, 0},
  {9, 90, 200, 0, -200, 0, 0, 0, 0, 0},
  {10, 90, 200, 0, -200, 0, 0, 0, 0, 0},
  {11, 90, 200, 0, -200, 0, 0, 0, 0, 0},
  {12, 90, 200, 0, -200, 0, 0, 0, 0, 1},
  {14, 80, 200, 0, -200, 0, 0, 0, 0, 1},
  {15, 80, 200, 0, -200, 0, 0, 0, 0, 0},
  {16, 80, 200, 0, -200, 0, 0, 0, 0, 0},
  {17, 80, 200, 0, -200, 0, 0, 0, 0, 0},
  {18, 80, 200, 0, -200, 0, 0, 0, 0, 0},
  {19, 80, 200, 0, -200, 0, 0, 0, 0, 0},
};

DM_ESP2 Spark_tbl[24] = {
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {600, -500, -400, 0, 5, 0},
  {0, 0, 0, 0, 0, 2},
  {100, -200, 0, 0, 13, 0},
  {0, 0, 0, 0, 0, 2},
  {100, -300, 0, 0, 2, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {-400, 0, -200, 0, 5, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 500, 0, 0, 19, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 300, 0, 6, 0},
  {0, 0, 0, 0, 0, 2},
  {-100, -100, -200, 0, 14, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {300, -300, 200, 0, 4, 0},
  {0, 0, 0, 0, 0, 2},
  {-400, -200, 100, 0, 8, 0},
  {0, 0, 0, 0, 0, 2},
};

DM_ESP Flame_tbl[14] = {
  {0, -100, 0, 12288, 5},
  {-350, -300, 0, 7297, 4},
  {390, -200, 400, 5097, 5},
  {300, -100, -70, 7197, 4},
  {100, 0, 0, 5545, 13},
  {600, -200, -250, 9661, 5},
  {-300, -200, -200, 7515, 5},
  {-300, -100, 330, 5346, 5},
  {-150, 300, 280, 5946, 6},
  {0, 300, -300, 5946, 12},
  {300, 600, 0, 6246, 13},
  {-70, 800, -200, 6346, 13},
  {0, 0, 0, 6137, 8},
  {-400, -300, 0, 6137, 8},
};

void (*Em2b_routine_0[4])() = {
  Em2b_Init, Em2b_Move, Em2b_Damage, Em2b_Die,
};

void (*Em2b_mv_br[9])() = {
  Em2b_taiki_br, Em2b_walk_br, Em2a_att_t_br, Em2a_att_w_br, Em2b_dash_br, Em2a_att_t2_br,
  Em2a_where_br, Em2a_critical_br, Em2a_opening_br,
};

void (*Em2b_mv[9])() = {
  Em2b_taiki, Em2b_walk, Em2a_att_t, Em2a_att_w, Em2b_dash, Em2a_att_t2, Em2a_where, Em2a_critical,
  Em2a_opening,
};

void (*Em2b_damage[3])() = {
  Em2b_dm_no, Em2b_dm_f, Em2b_dm_b,
};

void (*Em2b_die[1])() = {
  Em2b_dead,
};

void (*Em2b_pldm_tbl[5])() = {
  Em2b_pl_die, Em2b_pl_dm_f, Em2b_pl_dm_b, 0, 0,
};

ulong Time_80166650 = 0;

int Damage_no = 0;

int Damage_old = 0;

DM_ESP2 *pEsp2 = 0;

ulong R_old_x = 0;

ulong R_old_z = 0;

ulong L_old_x = 0;

ulong L_old_z = 0;

ulong Tmp_x = 0;

ulong Tmp_z = 0;

ulong D_80166678[2] = {0, 0};

VECTOR Vec = {0, 0, 0, 0};

ulong Buf0 = 0;

ulong Buf1 = 0;

ulong Buf2 = 0;

ulong Buf3 = 0;

short Bak_pos_x = 0;

short Bak_pos_z = 0;

short Bak_dir_y = 0;

short Bak_cut_no = 0;

void Em12b(ENEMY_WORK *pEm) {
  short Dir;

  Root_ck(pEm, &G.Player.Pos_x, 0, 0);
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (G.Player.Type == ITEM_ROCKET_LAUNCHER) {
      pEm->Damage_cnt |= DAMAGE_LOCK;
    } else {
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
    }
    if ((EM2B_FP(pEm)->Attribute & EM2B_ATTR_SHOT_KILL) && (G.Status_flg & STAT_PL_SHOT) &&
        Tama_ck_i(G.Player.Type & 0xfff)) {
      G.Status_flg &= ~STAT_PL_SHOT;
      if (!(pEm->Type & TYPE_SCE)) {
        Dir = (Direction_ck((short)G.Player.Pos_x, (short)G.Player.Pos_z, (short)pEm->Pos_x,
                            (short)pEm->Pos_z) - G.Player.Cdir_y) & 0xfff;
        if (Dir > 0x800) {
          Dir |= 0xf000;
        }
        if ((G.Key & KEY_FIRE) && abs(Dir) < 300) {
          SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
          G.Key &= ~KEY_FIRE;
        }
      }
    }
    pEm->Sce_free3 = 0;
    (*Em2b_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (!(EM2B_FP(pEm)->Attribute & EM2B_ATTR_DYING)) {
      Breast_move(pEm);
    }
    if (EM2B_FP(pEm)->Sub_move_flg) {
      Set_flame_light(pEm);
    }
    Em_seq_sound(pEm);
    if (EM2B_FP(pEm)->Dm_eff_func) {
      EM2B_FP(pEm)->Dm_eff_func(pEm);
    }
    if (EM2B_FP(pEm)->At_eff_func) {
      EM2B_FP(pEm)->At_eff_func(pEm);
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x400);
    if (pEm->Life < 20000) {
      pEm->Sce_free2 = 1;
    }
    if (pEm->Life < 10000) {
      pEm->Life = 10000;
    }
    if (EM2B_FP(pEm)->At_wait > 0) {
      EM2B_FP(pEm)->At_wait--;
    }
    EM2B_FP(pEm)->Escape_cnt++;
  }
}

void Em2b_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.pPldamage_Em[27] = Em12b_Pldm;
  SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_INTRO, 0, 0);
  SET_MOTION(pEm, EM2B_MOT_STAND, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
  pEm->Neck_no = 5;
  pEm->Be_flg |= BE_JTG_MASK;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = Em2b_life + 20000;
  } else {
    pEm->Life = Em2b_life_easy + 20000;
  }
  EM2B_FP(pEm)->Attribute = EM2B_ATTR_SHOT_KILL;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_y = -1800;
  EM2B_FP(pEm)->Breast_Rno = 0;
  EM2B_FP(pEm)->Dm_eff_rtn = 0;
  EM2B_FP(pEm)->At_eff_rtn = 0;
  EM2B_FP(pEm)->Dm_eff_func = 0;
  EM2B_FP(pEm)->At_eff_func = 0;
  EM2B_FP(pEm)->At_wait = 0;
  EM2B_FP(pEm)->Escape_cnt = 0;
  EM2B_FP(pEm)->Sub_move_flg = 0;
  pEm->Sce_free0 = 0;
  pEm->Sce_free1 = 0;
  pEm->Sce_free2 = 0;
  pEm->Sce_free3 = 0;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].W = 1000;
  pEm->Atd[0].At_w = 1000;
  pEm->Atd[0].At_h = 1800;
  pEm->Atd[0].D = 1000;
  pEm->Atd[0].At_d = 1000;
  pEm->Eff_at_r = 800;
  Set_flame(pEm);
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x2ee0226, 0, (VECTOR *)&pEm->Pos_x);
}

void Em2b_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2b_mv_br[pEm->Routine_1])(pEm);
  (*Em2b_mv[pEm->Routine_1])(pEm, Kan, Seq);
  Mot_play_init(pEm, EM2B_FP(pEm)->Rno_bak);
  EM2B_FP(pEm)->Rno_bak = *(ulong *)&pEm->Routine_0;
}

void Em2b_taiki_br(void) {
}

void Em2b_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    SET_MOTION(pEm, EM2B_MOT_STAGGER, 10, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
  }
}

void Em2b_walk_br(void) {
}

void Em2b_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir;
  short Check_dis;
  long Abs;

  Dir = Get_dir_pl(pEm);
  if (pEm->L_pl > 2800) {
    pEm->Sce_free3 = 1;
  }
  if (G.Player.Life < 0) {
    SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_TURN_AWAY, 0, 0);
    return;
  }
  if (EM2B_FP(pEm)->Escape_cnt > 220 && abs(Dir) < 300 && pEm->L_pl > 3500) {
    SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_DASH, 0, 0);
    EM2B_FP(pEm)->Escape_cnt = 0;
  } else if (G.Player.Life >= 0 && !EM2B_FP(pEm)->At_wait) {
    Check_dis = 2300;
    if ((Rnd() & 0x3f) == 1) {
      Check_dis = 2600;
    }
    if (G.Player.Life <= 80) {
      Check_dis = 1900;
    }
    if (pEm->L_pl < Check_dis) {
      if (G.Player.Life > 40) {
        Abs = Dir;
        if (Dir < 0) {
          Abs = -Dir;
        }
        if (Abs >= 400) {
          goto Far;
        }
        if (Dir > EM2B_FP(pEm)->Old_dir && (ulong)(Rnd() & 3) < 3) {
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_SWIPE, 0, 0);
        } else if (Dir < 140 && (ulong)(Rnd() & 3) < 3) {
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_SLASH, 0, 0);
        } else {
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_SWIPE, 0, 0);
        }
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_SWIPE, 0, 0);
      }
    } else {
    Far:
      Check_dis = 6500;
      if ((Rnd() & 0x3f) == 23) {
        Check_dis = 5500;
      }
      if (pEm->L_pl > Check_dis && pEm->L_pl < 7500 && abs(Dir) < 300 && !EM2B_FP(pEm)->At_wait) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_DASH, 0, 0);
      } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
      }
    }
  }
  if (!pEm->Routine_2) {
    Mot_play_sp(pEm, EM2B_MOT_WALK, 15, 0);
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
  }
  EM2B_FP(pEm)->Old_dir = Dir;
}

void Em2a_att_t_br(void) {
}

void Em2a_att_t(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Svec = {100, 0, 200};
  VECTOR Vec;
  long Dir;

  Dir = Get_dir_pl(pEm);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Move_cnt = 0;
      pEm->Routine_2++;
    case 1:
      if (Em2b_att_ck2(pEm, 10, 14, 19, 200, G.Player.Atd[0].At_w)) {
        Rumble_pulse(8, 0);
        Rumble_ramp(13, 200, 40, 2);
        Pl_dm_set(pEm);
        Snd_se_enem(EM2B_SE_HIT, pEm);
        EM2B_FP(pEm)->At_wait = 30;
        if (!(EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED)) {
          EM2B_FP(pEm)->Escape_cnt = 0;
          Em2b_add_dm(15);
        }
      }
      pEm->Routine_2 += Mot_play_sp(pEm, EM2B_MOT_SLASH, 15, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
      if (EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED) {
        G.Stop_flg |= STOP_PAD;
        if (pEm->Timer0 && (ushort)(Dir + 0x95) < 0x1c1 && pEm->L_pl < 1800) {
          Goto00((ENEMY_WORK *)&G.Player, pEm->Pos_x, pEm->Pos_z, 0x80);
          Rot_vector(pEm->Cdir_y, &Svec, &Svec);
          Vec.vx = pEm->Pos_x + Svec.vx;
          Vec.vz = pEm->Pos_z + Svec.vz;
          Approach((VECTOR *)&G.Player.Pos_x, &Vec, 150);
        }
      }
      if (pEm->Move_cnt == 20 && pEm->Timer0 && G.Player.Life >= 0 && (ushort)(Dir + 0x95) < 0x1c1 &&
          pEm->L_pl < 1800) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_IMPALE, 0, 0);
      }
      if (pEm->Move_cnt == 20 && (EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_IMPALE, 0, 0);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      break;
  }
}

void Em2a_att_w_br(void) {
}

void Em2a_att_w(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong Tmp;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Move_cnt = 0;
      pEm->Routine_2++;
    case 1:
      EM2B_FP(pEm)->Pold_x = L_old_x;
      EM2B_FP(pEm)->Pold_z = L_old_z;
      Tmp = Em2b_att_ck2(pEm, 10, 15, 19, 170, G.Player.Atd[0].At_w * 3);
      Tmp_x = EM2B_FP(pEm)->Pold_x;
      Tmp_z = EM2B_FP(pEm)->Pold_z;
      EM2B_FP(pEm)->Pold_x = R_old_x;
      EM2B_FP(pEm)->Pold_z = R_old_z;
      Tmp |= Em2b_att_ck2(pEm, 16, 15, 19, 170, G.Player.Atd[0].At_w * 3) << 1;
      if (Tmp) {
        Rumble_pulse(5, 0);
        Rumble_ramp(18, 200, 40, 1);
        Em2b_add_dm(25);
        Snd_se_enem(EM2B_SE_HIT, pEm);
        EM2B_FP(pEm)->Escape_cnt = 0;
        EM2B_FP(pEm)->At_wait = 48;
        if (G.Player.Life < 0) {
          EM2B_FP(pEm)->Attribute |= EM2B_ATTR_PL_KILLED;
          G.System_flg |= (SYS_PL_DEAD | SYS_EM_KILL);
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_KILL, 0, 0);
          G.Stop_flg |= STOP_PAD;
          Pl_dm_set(pEm);
        } else if (Tmp & 1) {
          Pl_dm_set_push(pEm, L_old_x, L_old_z, 10);
        } else {
          Pl_dm_set_push(pEm, R_old_x, R_old_z, 16);
        }
      }
      L_old_x = Tmp_x;
      L_old_z = Tmp_z;
      R_old_x = EM2B_FP(pEm)->Pold_x;
      R_old_z = EM2B_FP(pEm)->Pold_z;
      if (G.Player.Life > 80 && pEm->Move_cnt - 10U < 3 && pEm->L_pl > 2900) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      } else if (pEm->Move_cnt == 30 && !pEm->Timer0) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      } else {
        pEm->Routine_2 += Mot_play_sp(pEm, EM2B_MOT_SWIPE, 15, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      break;
  }
}

void Em2b_dash_br(void) {
}

void Em2b_dash(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Svec;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Move_cnt = 0;
      EM2B_FP(pEm)->Attribute |= EM2B_ATTR_DASHING;
      pEm->Routine_2++;
    case 1:
      if (pEm->Move_cnt < 27 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 700)) {
        pEm->Move_cnt = 27;
        pEm->Hokan_flg = 0;
        EM2B_FP(pEm)->Attribute &= ~EM2B_ATTR_DASHING;
        Spd_get(pEm, Kan, Seq, 0);
      }
      if (pEm->Move_cnt >= 22 && pEm->Move_cnt <= 25) {
        Svec.vx = 0;
        Svec.vy = 0;
        Svec.vz = 0;
        Set_esp_w(pEm, 1, 6, 0x800, pEm->Cdir_y, 9, &Svec);
        Set_esp_w(pEm, 1, 6, 0x800, pEm->Cdir_y, 10, &Svec);
        Set_esp_w(pEm, 1, 6, 0x800, pEm->Cdir_y, 11, &Svec);
      }
      if (Mot_play_sp(pEm, EM2B_MOT_DASH, 15, 0)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
        EM2B_FP(pEm)->Attribute &= ~EM2B_ATTR_DASHING;
      }
      if (Em2b_att_ck2(pEm, 10, 27, 33, 400, G.Player.Atd[0].At_w * 2)) {
        Pl_dm_set_push(pEm, EM2B_FP(pEm)->Pold_x, EM2B_FP(pEm)->Pold_z, 10);
        Snd_se_enem(EM2B_SE_HIT, pEm);
        EM2B_FP(pEm)->Escape_cnt = 0;
        Rumble_pulse(4, 0);
        Rumble_ramp(18, 220, 40, 1);
        Em2b_add_dm(30);
      }
      if (pEm->Move_cnt < 20) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40);
      } else {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
      }
      break;
  }
}

void Em2a_att_t2_br(void) {
}

void Em2a_att_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Svec = {900, 0, -180};
  PLAYER_WORK *pPl;

  pPl = &G.Player;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      Rot_vector(pEm->Cdir_y, &Svec, &Svec);
      Vec.vx = pEm->Pos_x + Svec.vx;
      Vec.vz = pEm->Pos_z + Svec.vz;
      pEm->Routine_2++;
    case 1:
      if (Em2b_att_ck2(pEm, 10, 6, 10, 200, pPl->Atd[0].At_w)) {
        Pl_dm_set(pEm);
        Rumble_pulse(3, 0);
        Rumble_ramp(12, 180, 40, 0);
        Snd_se_enem(EM2B_SE_HIT, pEm);
        if (!(EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED)) {
          Em2b_add_dm(10);
        }
      }
      if (pEm->Move_cnt == 15 && !(EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
        EM2B_FP(pEm)->At_wait = 30;
      }
      Mot_play_sp(pEm, EM2B_MOT_THRUST, 3, 0);
      Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 0x20);
      if (EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED) {
        Approach((VECTOR *)&pPl->Pos_x, &Vec, 200);
      }
      SquareRoot0((pEm->Pos_x - Vec.vx) * (pEm->Pos_x - Vec.vx) +
                  (pEm->Pos_z - Vec.vz) * (pEm->Pos_z - Vec.vz));
      if (pEm->Move_cnt == 41 && (EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED)) {
        pEm->Move_cnt = 10;
        pEm->Routine_2++;
      }
      break;
    case 2:
      if (pEm->Move_cnt == 11) {
        Rumble_pulse(6, 2);
        Rumble_ramp(30, 240, 120, 1);
        Rumble_set(50, 120, 30);
        Rumble_ramp(20, 255, 100, 0x60);
        Rumble_ramp(17, 180, 50, 0x74);
        pPl->pEnemy_ptr = pEm;
        pPl->Cdir_y = pEm->Cdir_y + 0x800;
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        SET_ROUTINE(pPl, RT_EM_DAMAGE, EM2B_PL_DIE, 0, 0);
        Set_base_pos((ENEMY_WORK *)pPl, Kan, Seq, 0);
        Color_chg(pEm, 8, 0xd0, 80, 80);
        Color_chg(pEm, 9, 0xd0, 80, 80);
        Color_chg(pEm, 10, 0xd0, 80, 80);
        Color_chg(pEm, 11, 0xd0, 80, 80);
      }
      pEm->Move_no = EM2B_MOT_LIFT_THROW;
      if (Mot_play(pEm, EM2B_MOT_LIFT_THROW, 3, 0)) {
        if (EM2B_FP(pEm)->Attribute & EM2B_ATTR_PL_KILLED) {
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_TURN_AWAY, 0, 0);
        } else {
          SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
        }
      }
      if (pEm->Move_cnt >= 12) {
        Null_pos_set(pEm, Kan, Seq, 0);
      } else {
        Foot_set(pEm, 0);
      }
      break;
  }
}

void Em2a_where_br(void) {
}

void Em2a_where(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir;

  Dir = Direction_ck((short)G.Player.Pos_x, (short)G.Player.Pos_z, (short)pEm->Pos_x, (short)pEm->Pos_z);
  if (!pEm->Routine_2) {
    if (G.Cbuf_id) {
      Mot_play_sp(pEm, EM2B_MOT_WALK, 3, 0);
    }
    Goto01(pEm, Dir, 8);
  }
}

void Em2a_critical_br(void) {
}

void Em2a_critical(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Svec = {2000, 0, 0};
  VECTOR Vec;

  Rot_vector(pEm->Cdir_y, &Svec, &Svec);
  Vec.vx = pEm->Pos_x + Svec.vx;
  Vec.vz = pEm->Pos_z + Svec.vz;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      G.Player.Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      pEm->Routine_2++;
    case 1:
      if (++pEm->Timer0 == 7) {
        pEm->Timer0 = 0;
        pEm->Routine_2++;
      }
      if (pEm->Timer1 == 0) {
        pEm->Timer1 = Approach((VECTOR *)&G.Player.Pos_x, &Vec, 400);
      }
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
      Goto00((ENEMY_WORK *)&G.Player, pEm->Pos_x, pEm->Pos_z, 0x100);
      pEm->Move_cnt = 0;
      Mot_play(pEm, EM2B_MOT_SLASH, 15, 0);
      break;
    case 2:
      if (++pEm->Timer0 == 15) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_SLASH, 0, 0);
      }
      pEm->Move_cnt = 0;
      Mot_play(pEm, EM2B_MOT_SLASH, 15, 0);
      break;
  }
}

void Em2a_opening_br(void) {
}

void Em2a_opening(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_cnt = 0;
      pEm->Type |= TYPE_SCE;
      Mot_play_sp(pEm, EM2B_MOT_INTRO, 0, 0);
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 1:
      if (pEm->Sce_free0 == EM2B_CUE_INTRO_START) {
        pEm->Move_cnt = 1;
        EM2B_FP(pEm)->Sub_move_flg = 1;
        pEm->Type &= ~TYPE_SCE;
        pEm->Routine_2++;
      }
      break;
    case 2:
      pEm->Move_no = EM2B_MOT_INTRO;
      if (pEm->Move_cnt < 16) {
        Mot_play_sp(pEm, EM2B_MOT_INTRO, 0, 0);
      } else if (pEm->Sce_free0 == EM2B_CUE_INTRO_RESUME) {
        pEm->Routine_2++;
      }
      break;
    case 3:
      pEm->Move_no = EM2B_MOT_INTRO;
      pEm->Routine_2 += Mot_play_sp(pEm, EM2B_MOT_INTRO, 0, 0);
      if (pEm->Sce_free0 == EM2B_CUE_INTRO_START_WALK) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      }
      break;
    case 4:
      if (++pEm->Timer0 >= 6) {
        pEm->Routine_2++;
      }
      if (pEm->Sce_free0 == EM2B_CUE_INTRO_START_WALK) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      }
      break;
    case 5:
      Mot_play(pEm, EM2B_MOT_INTRO, 3, 1);
      if (pEm->Sce_free0 == EM2B_CUE_INTRO_START_WALK) {
        SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em2b_damage_ck(ENEMY_WORK *pEm) {
  ulong Rnd_adv;

  Rnd_adv = 0;
  EM2B_FP(pEm)->Escape_cnt = 0;
  EM2B_FP(pEm)->Dm_eff_rtn = 0;
  switch (EM2B_FP(pEm)->Dm_wep) {
    case 2:
    case 3:
    case 4:
      Dm_eff_blood(pEm, 1, 0, 6, 0x2000, 3);
      Rnd_adv = 1;
      break;
    case 12:
      Rnd_adv = 1;
      break;
    case 7:
      Dm_eff_blood(pEm, 4, 0, 6, 0x2400, 3);
      Dm_eff_blood(pEm, 2, 0, 6, 0x2300, 2);
      Rnd_adv = 2;
      break;
    case 8:
      Dm_eff_blood(pEm, 4, 0, 6, 0x2600, 3);
      Dm_eff_blood(pEm, 4, 0, 6, 0x2500, 2);
      Rnd_adv = 2;
      break;
    case 9:
      Dm_eff_blood(pEm, 3, 4, 6, 0x1100, 7);
      Rnd_adv = 2;
      break;
    case 10:
      Dm_eff_blood(pEm, 5, 4, 6, 0x1100, 7);
      Rnd_adv = 1;
      pEm->Damage_no = 0;
      break;
    case 16:
      pEm->Damage_no = 0;
      break;
    case 11:
      Dm_eff_blood(pEm, 3, 4, 9, 0x1100, 7);
      Rnd_adv = 2;
      break;
    case 5:
    case 6:
    case 13:
      Dm_eff_blood(pEm, 1, 0, 6, 0x2000, 3);
      break;
    case 14:
      Dm_eff_spark(pEm);
      Rnd_adv = 2;
      break;
    case 15:
      Dm_eff_0f(pEm);
      Rnd_adv = 1;
      break;
    case 18:
      Dm_eff_0f(pEm);
      break;
    case 1:
    case 17:
    case 19:
      break;
  }
  if (EM2B_FP(pEm)->Attribute & EM2B_ATTR_DASHING) {
    pEm->Damage_no = 0;
    return;
  }
  switch (Rnd_adv) {
    case 1:
      pEm->Damage_no = 0;
      break;
    case 0:
      if (S_rnd(4, &Buf0, &Buf1)) {
        if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
          pEm->Damage_no = 2;
        } else {
          pEm->Damage_no = 1;
        }
      } else {
        pEm->Damage_no = 0;
      }
      break;
    case 2:
      if (S_rnd(3, &Buf2, &Buf3)) {
        if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
          pEm->Damage_no = 2;
        } else {
          pEm->Damage_no = 1;
        }
      } else {
        pEm->Damage_no = 0;
      }
      break;
    default:
      pEm->Damage_no = 0;
      break;
  }
}

void Em2b_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 != DMG_HANDLED) {
    EM2B_FP(pEm)->Dm_wep = pEm->Routine_1;
    pEm->Routine_1 = DMG_HANDLED;
    Em2b_damage_ck(pEm);
  }
  (*Em2b_damage[pEm->Damage_no])(pEm, Kan, Seq);
}

void Em2b_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
  if (pEm->Routine_0 == RT_MOVE) {
    (*Em2b_mv[pEm->Routine_1])();
  } else {
    SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
  }
}

void Em2b_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Timer0 = Rnd() & 1;
    case 1:
      pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 6, 3, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      break;
  }
}

void Em2b_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 += Mot_play_sp(pEm, EM2B_MOT_STAGGER, 15, 0);
      break;
    case 1:
      SET_ROUTINE(pEm, RT_MOVE, EM2B_MV_WALK, 0, 0);
      break;
  }
}

void Em2b_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2b_die[0])();
}

void Em2b_dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Rstart;
  PARTS_W *pEm_Parts;
  PARTS_W *pParts;

  pParts = G.Player.pSin_parts_ptr;
  pEm_Parts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      pEm->Damage_cnt |= DAMAGE_LOCK;
      EM2B_FP(pEm)->Bak_x = pEm->Pos_x;
      EM2B_FP(pEm)->Bak_z = pEm->Pos_z;
      pEm->Pos_x = -14547;
      pEm->Pos_z = -14636;
      pEm->Cdir_y = 0x598;
      pEm->Timer1 = 0;
      pEm->Timer2 = 0;
      EM2B_FP(pEm)->Attribute |= EM2B_ATTR_DYING;
      SET_MOTION(pEm, EM2B_MOT_STAGGER, 10, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      Rumble_reset_flg = 1;
      G.Stop_flg |= STOP_PLAYER;
      G.Stop_flg |= STOP_PAD;
      G.Status_flg |= STAT_EVENT;
      Bak_pos_x = G.Player.Pos_x;
      Bak_pos_z = G.Player.Pos_z;
      Bak_dir_y = G.Player.Cdir_y;
      Bak_cut_no = G.Cut_no;
      G.Player.Pos_x = -19025;
      G.Player.Pos_y = 200;
      G.Player.Pos_z = -20861;
      G.Player.Cdir_y = 0x1151;
      G.Status_flg |= STAT_CUT_LOCK;
      Cut_change(11);
      Main.Bg_chg_flg = 1;
      pEm->Sce_free1 = EM2B_SCE_DEAD_EVENT_START;
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 1:
      if (pEm->Timer1) {
        G.Key |= KEY_AIM;
      } else {
        G.Key |= (KEY_FIRE | KEY_AIM);
        pEm->Timer2 = 1;
      }
      if (pEm->Timer2 == 8) {
        Esp_kill(ESP_SHELL, 13, 0);
      }
      if (pEm->Timer2 > 0) {
        pEm->Timer2++;
      }
      if (pEm->Sce_free1 == EM2B_CUE_DEAD_FREE_PLAYER) {
        pEm->Timer1 = 1;
        G.Stop_flg &= ~STOP_PLAYER;
      }
      if (pEm->Sce_free1 != EM2B_CUE_DEAD_FIRE_LAUNCHER) {
        break;
      }
      G.Stop_flg |= STOP_PLAYER;
      Cut_change(8);
      Main.Bg_chg_flg = 1;
      G.Player.Be_flg |= (BE_NO_DRAW | BE_NO_SHADOW);
      Pl_launcher_set(pEm, 10000);
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 2:
      Rstart.vx = 600;
      Rstart.vz = 400;
      Rstart.vy = 0;
      if (pEm->Timer0 == 1) {
        Esp_call2(ESP_BIT(ESP_SHELL, 0xd, 0x1000), 0x80, &pParts[11].Workm, &Rstart);
        Snd_se_stad(SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&G.Player.Pos_x);
      }
      if (pEm->Timer0 == 15) {
        G.Stop_flg |= STOP_ESP;
      }
      if (++pEm->Timer0 == 40) {
        pEm->Routine_2++;
      }
      break;
    case 3:
      G.Stop_flg &= ~STOP_ESP;
      Esp_kill(ESP_SMOKE, 10, 0);
      Esp_kill2(0x80);
      Cut_change(9);
      Main.Bg_chg_flg = 1;
      Pl_launcher_set(pEm, 5000);
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 4:
      Rstart.vx = 600;
      Rstart.vz = 400;
      Rstart.vy = 0;
      if (pEm->Timer0 == 1) {
        Esp_call2(ESP_BIT(ESP_SHELL, 0xd, 0x1000), 0x81, &pParts[11].Workm, &Rstart);
        Snd_se_stad(SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&G.Player.Pos_x);
      }
      if (pEm->Timer0 == 7) {
        G.Stop_flg |= STOP_ESP;
      }
      if (++pEm->Timer0 == 32) {
        pEm->Routine_2++;
      }
      break;
    case 5:
      G.Stop_flg &= ~STOP_ESP;
      Esp_kill(ESP_SMOKE, 10, 0);
      Esp_kill2(0x81);
      Cut_change(10);
      Main.Bg_chg_flg = 1;
      Pl_launcher_set(pEm, 3000);
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 6:
      Rstart.vx = 600;
      Rstart.vz = 400;
      Rstart.vy = 0;
      if (pEm->Timer0 == 1) {
        Esp_call2(ESP_BIT(ESP_SHELL2, 0xa, 0x1000), 0x82, &pParts[11].Workm, &Rstart);
        Snd_se_stad(SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&G.Player.Pos_x);
      }
      if (++pEm->Timer0 == 10) {
        pEm->Routine_2++;
        Esp_kill2(0x82);
        Rumble_pulse(6, 3);
        Rumble_ramp(60, 250, 0, 0);
      }
      break;
    case 7:
      Esp_kill2(0x82);
      Main.Vloop = 5;
      G.Status_flg |= STAT_QUAKE2;
      pEm->Be_flg |= BE_NO_SHADOW;
      Rstart.vx = pEm->Pos_x;
      Rstart.vy = -1800;
      Rstart.vz = pEm->Pos_z;
      Esp_call(ESP_BIT(ESP_SMOKE, 0x1f, 0x5000), 0, &GsIDMATRIX, &Rstart);
      Snd_se_stad(SE_BIT(SE_ARMS, 10, SE_3D), (VECTOR *)&pEm->Pos_x);
      Snd_se_stad(SE_BIT(SE_ROOM, 15, SE_3D), (VECTOR *)&pEm->Pos_x);
      Esp_kill2(0x90);
      Esp_kill2(0x91);
      Esp_kill2(0x92);
      Esp_kill2(0x93);
      Esp_kill2(0x94);
      Esp_kill2(0x95);
      Esp_kill2(0x96);
      Esp_kill2(0x97);
      Esp_kill2(0x98);
      Esp_kill2(0x99);
      Esp_kill2(0x9a);
      Esp_kill2(0x9b);
      Esp_kill2(0x9c);
      Esp_kill2(0x9d);
      Esp_kill2(0x9e);
      Xa_play(0, 3);
      G.Status_flg |= STAT_XA_PLAY;
      Em2b_parts_fly_init(pEm);
      Em_explosion_set(pEm, 0);
      Em_explosion_set(pEm, 3);
      Em_explosion_set(pEm, 5);
      Em_explosion_set(pEm, 7);
      Em_explosion_set(pEm, 13);
      Em_explosion_set(pEm, 20);
      pEm->Timer0 = 0;
      pEm->Type |= TYPE_SCE;
      pEm->Routine_2++;
    case 8:
      Em2b_parts_fly_move(pEm);
      if (pEm->Timer0++ < 14) {
        Rstart.vx = pEm->Pos_x + (char)Rnd() * 20;
        Rstart.vy = (char)Rnd() * 20 - 2500;
        Rstart.vz = pEm->Pos_z + (char)Rnd() * 20;
        Esp_call(ESP_BIT(ESP_SMOKE, 0x1f, 0x5000), 0, &GsIDMATRIX, &Rstart);
      }
      if (pEm->Timer0 == 16) {
        G.Status_flg &= ~STAT_QUAKE2;
        pEm_Parts[0].Be_flg = 0;
        pEm_Parts[3].Be_flg = 0;
        pEm_Parts[5].Be_flg = 0;
        pEm_Parts[7].Be_flg = 0;
        pEm_Parts[13].Be_flg = 0;
        pEm_Parts[20].Be_flg = 0;
        Em2b_parts_smoke(pEm);
      }
      if (!(G.Status_flg & STAT_XA_PLAY)) {
        Em_dead_flg_on(pEm);
        G.Player.Pos_x = Bak_pos_x;
        G.Player.Pos_z = Bak_pos_z;
        G.Player.Pos_y = 0;
        G.Player.Cdir_y = Bak_dir_y;
        EM2B_FP(pEm)->Sub_move_flg = 0;
        pEm->Routine_2++;
      }
      break;
    case 9:
      if (pEm->Sce_free1 == EM2B_CUE_DEAD_END_EVENT) {
        Main.Vloop = 2;
        Em2b_parts_fly_end(pEm, EM2B_FP(pEm)->Bak_x, EM2B_FP(pEm)->Bak_z);
        pEm->Pos_x = EM2B_FP(pEm)->Bak_x;
        pEm->Pos_z = EM2B_FP(pEm)->Bak_z;
        Cut_change(Bak_cut_no);
        Main.Bg_chg_flg = 1;
        G.Stop_flg &= ~STOP_PLAYER;
        G.Stop_flg &= ~STOP_PAD;
        G.Player.Be_flg &= ~(BE_NO_DRAW | BE_NO_SHADOW);
        pEm->Routine_2++;
      }
      break;
  }
}

void Em12b_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2b_pldm_tbl[pEm->Routine_1])();
}

void Em2b_pl_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Svec;
  PARTS_W *pParts;

  pParts = pEm->pSin_parts_ptr;
  Svec.vy = -300;
  Svec.vz = 0;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      Svec.vx = 250;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2300), 0, &pParts->Workm, &Svec);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2300), 0, &pParts->Workm, &Svec);
      Svec.vx = 250;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2300), 0x800, &pParts->Workm, &Svec);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2300), 0x800, &pParts->Workm, &Svec);
      pEm->Routine_2++;
    case 1:
      SET_MOTION(pEm, EM2B_PLMOT_IMPALED, 0, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      pEm->Cdir_y += 0x800;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= 0x800;
      pEm->Routine_2++;
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      if (pEm->Move_cnt == 108) {
        pEm->Routine_2++;
      }
      if (++pEm->Timer1 == 2) {
        if (pEm->Timer0) {
          Svec.vx = 250;
        } else {
          Svec.vx = -250;
        }
        pEm->Timer1 = 0;
        pEm->Timer0 ^= 1;
      }
      if (pEm->Move_cnt < 80) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x3, 0x2000), 0, &pParts->Workm, &Svec);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2000), 0, &pParts->Workm, &Svec);
      }
      pEm->Cdir_y += 0x800;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= 0x800;
      break;
  }
}

void Em2b_pl_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong Tmp;
  short Dir;
  ENEMY_WORK *pEnemy;
  SVECTOR Sv;
  long Sub;

  pEnemy = pEm->pEnemy_ptr;
  Dir = pEnemy->Cdir_y;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM2B_PLMOT_KNOCK_BACK, 0, 3, 0);
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), &pEm->Pos_x);
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Routine_2 = 1;
      pEm->Timer0 = 5;
      pEm->Timer2 = 1;
      pEm->Neck_flg |= NECK_FORWARD;
      pEm->Spd_x = 700;
      pEm->Timer1 = 0;
      pEm->Spd_z = 0;
    case 1:
      Add_spdXZ(pEm, Dir);
      if (!pEm->Timer1) {
        pEm->Timer1 = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
        if (!pEm->Timer1) {
          pEm->Timer1 = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
        }
      }
      if (--pEm->Timer0 == 0) {
        pEm->Routine_2++;
      }
      pEm->Spd_x -= 100;
      if (pEm->Sca_info & 1) {
        pEm->Routine_2 = 5;
        pEm->Timer2 = 0;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM2B_PLMOT_RECOVER, 0, 3, 0);
      pEm->Timer0 = 0;
      pEm->Timer2 = 0;
      Snd_se_stad(SE_BIT(SE_ROOM, 42, SE_3D), &pEm->Pos_x);
      pEm->Routine_2 = 3;
    case 3:
      Add_spdXZ(pEm, Dir);
      Tmp = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      Tmp += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      pEm->Routine_2 += Tmp;
      Sv.vz = 0;
      Sv.vx = 0;
      Sv.vy = 100;
      pEm->Timer0++;
      if (pEm->Timer0 >= 6 && pEm->Timer0 <= 13) {
        Set_esp_w(pEm, 4, 0x55, 0x448, 0, 4, &Sv);
        Set_esp_w(pEm, 4, 0x55, 0x448, 0, 7, &Sv);
      }
      pEm->Spd_x -= 10;
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 4:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
      break;
    case 5:
      SET_MOTION(pEm, EM2B_PLMOT_FALL_FORWARD, 0, 3, 0);
      pEm->Routine_2++;
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      Snd_se_stad(SE_BIT(SE_ROOM, 41, SE_3D), &pEm->Pos_x);
    case 6:
      Tmp = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      Tmp += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (Tmp) {
        pEm->Routine_2++;
      }
      break;
    case 7:
      SET_MOTION(pEm, EM2B_PLMOT_LIE_FACE_DOWN, 0, 3, 0);
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 8:
      Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4));
      Sub = Gacha_ch() * 5 + 1;
      pEm->Timer0 -= Sub;
      if (pEm->Timer0 < 0) {
        pEm->Routine_2 = 9;
      }
      break;
    case 9:
      SET_MOTION(pEm, EM2B_PLMOT_PUSH_UP, 0, 3, 0);
      pEm->Damage_cnt = 0;
      pEm->Routine_2++;
    case 10:
      if (Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Routine_2 = 11;
        SET_MOTION(pEm, 6, 0, 3, 0);
      }
      break;
    case 11:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4)) ||
          Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4))) {
        pEm->Routine_2 = 4;
      }
      break;
  }
  if (pEm->Timer2) {
    Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 0x20);
  }
}

void Em2b_pl_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong Tmp;
  short Dir;
  ENEMY_WORK *pEnemy;

  pEnemy = pEm->pEnemy_ptr;
  Dir = pEnemy->Cdir_y;
  switch (pEm->Routine_2) {
    case 0:
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      SET_MOTION(pEm, EM2B_PLMOT_KNOCKED_DOWN_FORWARD, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Timer1 = 10;
      pEm->Spd_x = 300;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Timer2 = 1;
      pEm->Spd_z = 0;
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      Add_spdXZ(pEm, Dir);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (--pEm->Timer1 > 0) {
        pEm->Spd_x -= 15;
      } else {
        pEm->Spd_x -= 25;
      }
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM2B_PLMOT_PUSH_UP, 0, 3, 0);
      pEm->Timer2 = 0;
      pEm->Damage_cnt = 0;
      pEm->Routine_2++;
    case 3:
      Tmp = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      Tmp += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (Tmp) {
        SET_MOTION(pEm, 6, 0, 3, 0);
        pEm->Routine_2++;
      }
      break;
    case 4:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4)) ||
          Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~NECK_FORWARD;
      }
      break;
  }
  if (pEm->Timer2) {
    Goto01(pEm, Dir, 0x20);
  }
}

void Em2b_Scenario(void) {
}
