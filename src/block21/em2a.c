#include "common/common.h"
#include "block21/em2a.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
short Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
short Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
DM_ESP Blood_tbl[36] = {
  {200, 400, -200, 16384, 0},
  {200, 600, 300, 16384, 0},
  {200, 900, 0, 16384, 0},
  {200, 700, -100, 16384, 0},
  {200, 1100, 500, 16384, 0},
  {200, 1100, -300, 16384, 0},
  {200, 100, 200, 16384, 8},
  {200, 200, -100, 16384, 0},
  {200, 0, 100, 16384, 8},
  {200, 0, 100, 16384, 0},
  {200, -100, 400, 16000, 8},
  {300, 200, 100, 16405, 11},
  {200, -300, 200, 16384, 8},
  {200, -300, -100, 16384, 8},
  {200, -200, -300, 16384, 8},
  {200, 0, -100, 16384, 8},
  {100, 200, 200, 16000, 13},
  {300, -58, -59, 16406, 9},
  {-300, 500, 200, 18500, 0},
  {-300, 700, -200, 18500, 0},
  {-300, 900, 0, 18500, 0},
  {-300, 1100, -400, 18500, 0},
  {-300, 600, -500, 18500, 0},
  {-300, 1100, 400, 18500, 0},
  {-300, -200, -100, 18500, 8},
  {-300, 0, 200, 18500, 8},
  {-300, 100, -100, 18500, 8},
  {-300, -100, 100, 18500, 0},
  {-300, 100, -300, 18500, 0},
  {-300, 300, 0, 18500, 0},
  {-200, -300, 200, 18300, 8},
  {-150, -200, -100, 18300, 8},
  {-200, 0, -200, 18300, 8},
  {-120, -200, 300, 18500, 8},
  {-100, 300, -100, 18500, 10},
  {-150, -100, -100, 18300, 9},
};
JH_TBL Ty_jh0_tbl[34] = {
  {0, 4096},
  {1, 4096},
  {2, 4096},
  {3, 4096},
  {4, 4096},
  {5, 4096},
  {6, 4096},
  {7, 4096},
  {8, 4096},
  {9, 4096},
  {10, 4096},
  {11, 4096},
  {12, 4096},
  {13, 4096},
  {28, 4096},
  {29, 4096},
  {36, 4096},
  {37, 4096},
  {40, 4096},
  {41, 4096},
  {46, 4096},
  {47, 4096},
  {50, 4096},
  {55, 4096},
  {84, 4096},
  {85, 4096},
  {86, 4096},
  {87, 4096},
  {88, 4096},
  {89, 4096},
  {90, 4096},
  {91, 4096},
  {24, 4096},
  {42, 4096},
};
JH_HEAD Ty_jh0_head = {0, 1, 34, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {26, -42, 335, 0}, Ty_jh0_tbl};
JH_TBL Ty_jh1_tbl[38] = {
  {21, 4096},
  {22, 4096},
  {23, 4096},
  {31, 4096},
  {34, 4096},
  {48, 4096},
  {54, 4096},
  {74, 4096},
  {75, 4096},
  {76, 4096},
  {65, 2048},
  {66, 2048},
  {67, 2048},
  {68, 2048},
  {69, 2048},
  {70, 2048},
  {71, 2048},
  {72, 0},
  {73, 0},
  {77, 0},
  {14, 0},
  {17, 0},
  {19, 0},
  {32, 0},
  {38, 0},
  {49, 0},
  {53, 0},
  {92, 0},
  {93, 0},
  {94, 0},
  {95, 0},
  {96, 0},
  {97, 0},
  {98, 0},
  {99, 0},
  {100, 0},
  {101, 0},
  {102, 0},
};
JH_HEAD Ty_jh1_head = {1, 2, 38, 0, 0, 0, 0, {26, -42, 335, 0}, 0, 0, 0, 0, {17, -994, 315, 0}, Ty_jh1_tbl};
JH_TBL Ty_jh2_tbl[38] = {
  {25, 4096},
  {26, 4096},
  {27, 4096},
  {30, 4096},
  {35, 4096},
  {45, 4096},
  {51, 4096},
  {78, 4096},
  {79, 4096},
  {80, 4096},
  {58, 2048},
  {59, 2048},
  {60, 2048},
  {61, 2048},
  {62, 2048},
  {63, 2048},
  {64, 2048},
  {16, 0},
  {18, 0},
  {20, 0},
  {33, 0},
  {39, 0},
  {44, 0},
  {52, 0},
  {81, 0},
  {82, 0},
  {83, 0},
  {103, 0},
  {104, 0},
  {105, 0},
  {106, 0},
  {107, 0},
  {108, 0},
  {109, 0},
  {110, 0},
  {111, 0},
  {112, 0},
  {113, 0},
};
JH_HEAD Ty_jh2_head = {4, 5, 38, 0, 0, 0, 0, {26, -42, -335, 0}, 0, 0, 0, 0, {17, -994, -315, 0}, Ty_jh2_tbl};
JH_TBL Ty_jh3_tbl[2] = {
  {56, 2048},
  {57, 2048},
};
JH_HEAD Ty_jh3_head = {1, 4, 2, 0, 0, 0, 0, {26, -42, 335, 0}, 0, 0, 0, 0, {26, -42, -335, 0}, Ty_jh3_tbl};
JH_TBL Ty_jh4_tbl[2] = {
  {15, 2048},
  {43, 2048},
};
JH_HEAD Ty_jh4_head = {2, 5, 2, 0, 0, 0, 0, {17, -994, 315, 0}, 0, 0, 0, 0, {17, -994, -315, 0}, Ty_jh4_tbl};
DM_ESP Flame_tbl[7] = {
  {330, 100, 200, 6834, 8},
  {290, -300, -300, 5734, 8},
  {300, 0, 0, 6476, 2},
  {-400, 0, 0, 6476, 2},
  {-300, -400, 0, 6476, 6},
  {300, -100, 0, 6476, 5},
  {100, 100, 0, 5256, 13},
};
DM_ESP2 Spark_tbl[24] = {
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {-500, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 2},
  {300, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 2},
  {-500, 100, 0, 0, 5, 0},
  {0, 0, 0, 0, 0, 2},
  {-400, -500, 100, 0, 7, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {350, -400, 100, 0, 8, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, -100, 0, 10, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {300, -200, 0, 0, 3, 0},
  {0, 0, 0, 0, 0, 2},
  {350, 500, 100, 0, 4, 0},
  {0, 0, 0, 0, 0, 2},
};
uchar Em2a_sce_rtn[8] = {
  EM2A_MV_SCE_117,  EM2A_MV_SCE_30A,  EM2A_MV_SCE_602, EM2A_MV_SCE_507,
  EM2A_MV_SCE_604L, EM2A_MV_SCE_604C, EM2A_MV_SCE_20D, EM2A_MV_SCE_612,
};
void (*Em2a_routine_0[8])() = {
  Em2a_Init, Em2a_Move, Em2a_Damage, Em2a_Die, Em2a_Scenario, 0, 0, Em2a_Dead,
};
void (*Em2a_mv_br[18])() = {
  Em2a_taiki_br, Em2a_walk_br, Em2a_walkf_br, Em2a_att_c_br, Em2a_att2_r_br, Em2a_att2_l_br,
  Em2a_att_w_br, Em2a_att_t_br, Em2a_att_cf_br, Em2a_117_br, Em2a_30a_br, Em2a_602_br, Em2a_507_br,
  Em2a_604l_br, Em2a_604c_br, Em2a_20d_br, Em2a_cri_br, Em2a_612_br,
};
void (*Em2a_mv[18])() = {
  Em2a_taiki, Em2a_walk, Em2a_walkf, Em2a_att_c, Em2a_att2_r, Em2a_att2_l, Em2a_att_w, Em2a_att_t,
  Em2a_att_cf, Em2a_117, Em2a_30a, Em2a_602, Em2a_507, Em2a_604l, Em2a_604c, Em2a_20d, Em2a_cri,
  Em2a_612,
};
void (*Em2a_damage[5])() = {
  Em2a_dm_f, Em2a_dm_b, 0, Em2a_dm_down, Em2a_dm_no,
};
void (*Em2a_pldm_tbl[4])() = {
  Em2a_pl_dm, Em2a_pl_dm_b, Em2a_pl_dm_c, 0,
};
int Damage_no = 0;
int Damage_old = 0;
DM_ESP2 *pEsp2 = 0;
ulong Buf0 = 0;
ulong Buf1 = 0;

void Em12a(ENEMY_WORK *pEm) {
  Root_ck(pEm, &G.Player.Pos_x, 0, 0);
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    (*Em2a_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (EM2A_FP(pEm)->LRpunch_wait) {
      EM2A_FP(pEm)->LRpunch_wait--;
    }
    if (EM2A_FP(pEm)->Cfpunch_wait) {
      EM2A_FP(pEm)->Cfpunch_wait--;
    }
    if (EM2A_FP(pEm)->Dm_wait) {
      EM2A_FP(pEm)->Dm_wait--;
    }
    if (EM2A_FP(pEm)->Turn_wait) {
      EM2A_FP(pEm)->Turn_wait--;
    }
    if (EM2A_FP(pEm)->Dm_eff_func) {
      EM2A_FP(pEm)->Dm_eff_func(pEm);
    }
    if (!(EM2A_FP(pEm)->Attribute & EM2A_ATTR_NO_SEQ_SOUND)) {
      Em_seq_sound(pEm);
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x400);
    EM2A_FP(pEm)->Old_dis = SquareRoot0((pEm->Pos_x - pEm->Old_x) * (pEm->Pos_x - pEm->Old_x) +
                                        (pEm->Pos_z - pEm->Old_z) * (pEm->Pos_z - pEm->Old_z));
  }
}

void Em2a_after(ENEMY_WORK *pEm) {
  Ty_Jh_move(pEm);
}

void Em2a_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts = pEm->pSin_parts_ptr;
  ulong St_room;
  ulong *Bak;
  PARTS_W *pNeck;

  if ((pEm->Type & 0xf) != EM2A_TYPE_SCE_612) {
    Bak = pEm->pSub0_kan_t_ptr;
    pEm->pSub0_kan_t_ptr = pEm->pKan_t_ptr;
    pEm->pKan_t_ptr = Bak;
    Kan = (ulong)Bak;
    Bak = pEm->pSub0_seq_t_ptr;
    pEm->pSub0_seq_t_ptr = pEm->pSeq_t_ptr;
    pEm->pSeq_t_ptr = Bak;
    Seq = (ulong)Bak;
  }
  G.pPldamage_Em[0x1a] = Em12a_Pldamage;
  EM2A_FP(pEm)->Attribute = 0;
  SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
  SET_MOTION(pEm, 255, 0, 0, 0);
  if (pEm->Type & TYPE_SCE) {
    pEm->Routine_1 = Em2a_sce_rtn[pEm->Type & 0xf];
  }
  switch ((pEm->Type & 0x300) >> 8) {
    case 0:
      pEm->Life = 20250;
      break;
    case 1:
      EM2A_FP(pEm)->Attribute |= 6;
      if (G.System_flg & SYS_EASY) {
        pEm->Life = Em2a_life_easy[0] + 20000;
      } else {
        pEm->Life = Em2a_life[0] + 20000;
      }
      break;
    case 2:
      EM2A_FP(pEm)->Attribute |= 0x4b;
      if (G.System_flg & SYS_EASY) {
        pEm->Life = Em2a_life_easy[1] + 20000;
      } else {
        pEm->Life = Em2a_life[1] + 20000;
      }
      break;
    case 3:
      EM2A_FP(pEm)->Attribute |= 0x1a;
      if (G.System_flg & SYS_EASY) {
        pEm->Life = Em2a_life_easy[2] + 20000;
      } else {
        pEm->Life = Em2a_life[2] + 20000;
      }
      break;
  }
  St_room = ((G.Stage_no + 1) << 8) + G.Room_no;
  if (St_room == 0x117) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[3] + 20000;
    } else {
      pEm->Life = Em2a_life[3] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x100;
  }
  if (St_room == 0x10d) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[4] + 20000;
    } else {
      pEm->Life = Em2a_life[4] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x100;
  }
  if (St_room == 0x507) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[5] + 20000;
    } else {
      pEm->Life = Em2a_life[5] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x100;
  }
  if (St_room == 0x109) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[6] + 20000;
    } else {
      pEm->Life = Em2a_life[6] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x100;
  }
  if (St_room == 0x20d) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[7] + 20000;
    } else {
      pEm->Life = Em2a_life[7] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x100;
  }
  if (St_room == 0x20c) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[8] + 20000;
    } else {
      pEm->Life = Em2a_life[8] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x200;
  }
  if (St_room == 0x602) {
    if (G.System_flg & SYS_EASY) {
      pEm->Life = Em2a_life_easy[9] + 20000;
    } else {
      pEm->Life = Em2a_life[9] + 20000;
    }
    pEm->Type = (pEm->Type & ~0x300) | 0x200;
  }
  pEm->Be_flg = 1;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  EM2A_FP(pEm)->Pold_x = EM2A_FP(pEm)->Pold_z = 0;
  EM2A_FP(pEm)->Dm_eff_rtn = 0;
  EM2A_FP(pEm)->Dm_eff_func = 0;
  EM2A_FP(pEm)->LRpunch_wait = 0;
  EM2A_FP(pEm)->Cfpunch_wait = 0;
  EM2A_FP(pEm)->Dm_wait = 0;
  EM2A_FP(pEm)->Turn_wait = 0;
  G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
  G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
  pEm->Neck_flg = 0;
  pEm->Neck_no = 9;
  pEm->pEnemy_neck = (ulong *)&G.Player;
  pNeck = &pEm->pSin_parts_ptr[9];

  NECK_FP(pNeck)->N_rot_y = 0;
  NECK_FP(pNeck)->N_rot_z = 0;
  NECK_FP(pNeck)->Add_dir_y = 20;
  NECK_FP(pNeck)->Add_dir_z = 20;
  NECK_FP(pNeck)->L_rot_y = 560;
  NECK_FP(pNeck)->L_rot_z = 312;
  SET_MOTION(pEm, EM2A_MOT_WALK, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pParts->Be_flg |= PARTS_HIDE;
  pEm->pTafter_func = Em2a_after;
  G.pFree_work = (uchar *)Ty_Jh_init(pEm, (ulong)G.pFree_work);
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1700;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = pEm->Atd[0].W = 700;
  pEm->Atd[0].At_h = 1700;
  pEm->Atd[0].At_d = pEm->Atd[0].D = 700;
  pEm->Eff_at_r = 800;
  pEm->Be_flg |= BE_JTG_MASK;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x2ee0226, 0, (VECTOR *)&pEm->Pos_x);
}

void Em2a_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2a_mv_br[pEm->Routine_1])(pEm);
  (*Em2a_mv[pEm->Routine_1])(pEm, Kan, Seq);
  Mot_play_init(pEm, EM2A_FP(pEm)->Rno_bak);
  EM2A_FP(pEm)->Rno_bak = *(ulong *)&pEm->Routine_0;
}

void Em2a_brain(ENEMY_WORK *pEm) {
  short Dir;
  short Dir2;
  SVECTOR Svec;
  VECTOR Vec;
  ulong L;
  ulong Flg;

  if (G.Player.Routine_0 == RT_EM_DAMAGE) {
    if (G.Player.Routine_1 == EM2A_PL_HIT_BACK) {
      return;
    }
  }
  if (G.Player.Life < 0) {
    return;
  }
  Dir2 = Direction_ck((short)pEm->Pos_x, (short)pEm->Pos_z, (short)G.Player.Pos_x, (short)G.Player.Pos_z);
  Dir = Get_dir_pl(pEm);
  if (Abs(Dir) < 682 && pEm->L_pl < 2000) {
    if (G.Player.Life < 71) {
      Svec.vx = G.Player.Atd[0].At_w + 300;
      Svec.vz = 0;
      Rot_vector(Dir2, &Svec, &Svec);
      Vec.vx = Svec.vx + G.Player.Pos_x;
      Vec.vz = Svec.vz + G.Player.Pos_z;
      if (Sca_ck_hit(&Vec, 0, 1 << G.Player.nFloor, 0x8000)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SMASH, 0, 0);
        return;
      }
    }
  }
  if (G.Player.Life < 51 && !EM2A_FP(pEm)->Turn_wait && Abs(Dir) < 682 && pEm->L_pl < 2200) {
    SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_PUNCH, 0, 0);
    return;
  }
  if (EM2A_FP(pEm)->LRpunch_wait && !EM2A_FP(pEm)->Dm_wait) {
    if (Abs(Dir) < 682 && pEm->L_pl < 2200) {
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SMASH, 0, 0);
      return;
    }
  }
  if (G.Player.Life >= 41) {
    if (!EM2A_FP(pEm)->LRpunch_wait && (L = pEm->L_pl) < 2200) {
      Flg = 0;
      if (Abs(Dir) < 800) {
        if (Abs(Dir) >= 36 || L < 1600) {
          Flg = 1;
        }
      }
      if (Flg) {
        if ((EM2A_FP(pEm)->Attribute & EM2A_ATTR_FOLLOW_UP) && (Rnd() & 2)) {
          EM2A_FP(pEm)->Attribute &= ~EM2A_ATTR_NO_FOLLOW_UP;
        } else {
          EM2A_FP(pEm)->Attribute |= EM2A_ATTR_NO_FOLLOW_UP;
        }
        if (Dir > 0) {
          SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SWING_R, 0, 0);
          return;
        }
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SWING_L, 0, 0);
        return;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
    }
  } else if (!EM2A_FP(pEm)->LRpunch_wait && pEm->L_pl < 2000) {
    if (Abs(Dir) < 500) {
      EM2A_FP(pEm)->Attribute |= EM2A_ATTR_NO_FOLLOW_UP;
      if (Dir > 0) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SWING_R, 0, 0);
        return;
      }
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_SWING_L, 0, 0);
      return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
  }
  if (!EM2A_FP(pEm)->Cfpunch_wait && (pEm->Type & 0x300) != 0x100 && pEm->Routine_1 != EM2A_MV_WALK_FAR &&
      G.Player.Life > 80 &&
      (Rnd() & 0x1f) == 8) {
    if (pEm->L_pl > 3200 && pEm->L_pl < 3700 && Abs(Dir) < 200) {
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_CHARGE_PUNCH, 0, 0);
    }
  }
}

void Em2a_taiki_br(void) {
}

void Em2a_taiki(void) {
}

void Em2a_walk_br(void) {
}

void Em2a_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long d;
  long Near;

  Em2a_brain(pEm);
  if ((pEm->Type & 0x300) == 0x100) {
    Near = pEm->L_pl < 6501;
  } else {
    Near = pEm->L_pl < 5501;
  }
  if (!Near) {
    SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK_FAR, 0, 0);
    return;
  }
  Get_dir_pl(pEm);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pEm->Move_cnt = 0;
      pEm->Routine_2++;
    case 1:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (pEm->pSca_hit_data) {
        d = Sca_get_dir((VECTOR *)&pEm->Pos_x, (SCA_DATA *)pEm->pSca_hit_data);
        if (!Goto01_ck(pEm, (d << 10) + 0x800, 80)) {
          pEm->Timer0++;
        } else if (pEm->Timer0 < 16) {
          pEm->Timer0 = 0;
        }
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 48);
      if (pEm->pSca_hit_data && pEm->Timer0 > 60) {
        pEm->Cdir_y += Sca_escape(pEm) * 32;
        if (pEm->Timer0 > 92) {
          pEm->Timer0 = 0;
        }
      }
  }
}

void Em2a_walkf_br(void) {
}

void Em2a_walkf(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long d;

  Em2a_brain(pEm);
  if (G.Player.Life >= 0 && pEm->L_pl < 3800) {
    SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
    return;
  }
  Get_dir_pl(pEm);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pEm->Routine_2++;
    case 1:
      Mot_play_sp(pEm, EM2A_MOT_WALK_FAST, 15, 0);
      if (pEm->pSca_hit_data) {
        d = Sca_get_dir((VECTOR *)&pEm->Pos_x, (SCA_DATA *)pEm->pSca_hit_data);
        if (!Goto01_ck(pEm, (d << 10) + 0x800, 80)) {
          pEm->Timer0++;
        } else if (pEm->Timer0 < 16) {
          pEm->Timer0 = 0;
        }
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
      if (pEm->Timer0 > 60) {
        pEm->Cdir_y += Sca_escape(pEm) * 32;
        if (pEm->Timer0 > 48) {
          pEm->Timer0 = 0;
        }
      }
  }
}

void Em2a_att_c_br(void) {
}

void Em2a_att_c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  ENEMY_WORK *pPl;
  SVECTOR Bpos;
  short Dir;

  pPl = (ENEMY_WORK *)&G.Player;
  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
    case 1:
      Dir = Get_dir_pl(pEm);
      if (pEm->Move_cnt && pEm->Move_cnt < 52 && (abs(Dir) > 850 || pEm->L_pl > 4200)) {
        pEm->Routine_2 = 3;
        EM2A_FP(pEm)->Turn_wait = 30;
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
        break;
      }
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_PUNCH, 15, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
      Svec.vx = EM2A_FP(pEm)->Pold_x;
      Svec.vz = EM2A_FP(pEm)->Pold_z;
      if (Em2a_Att_ck(pEm, 12, 56, 59, 850)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Rumble_pulse(3, 0);
        Rumble_set(8, 255, 0);
        Rumble_ramp(4, 255, 40, 8);
        Pl_dm_set(pEm, &Svec, 12);
        Bpos.vx = pParts[12].Workm.t[0];
        Bpos.vy = pParts[12].Workm.t[1];
        Bpos.vz = pParts[12].Workm.t[2];
        if (Bpos.vy < pEm->Ground - 3000) {
          Bpos.vy = pEm->Ground - 3000;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Em2a_add_dm(50);
        if (G.Player.Life < 0) {
          G.Player.Life = -1;
          G.System_flg |= (SYS_PL_DEAD | SYS_EM_KILL);
          SET_ROUTINE(pPl, RT_EM_DAMAGE, EM2A_PL_KILL, 0, 0);
          SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_KILL, 0, 0);
        }
      }
      break;
    case 3:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
      pEm->Move_cnt = 0;
      Mot_play(pEm, EM2A_MOT_PUNCH, 15, 0);
      if (--pEm->Timer0) {
        break;
      }
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      break;
  }
}

void Em2a_att2_r_br(void) {
}

void Em2a_att2_r(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  ENEMY_WORK *pPl;
  SVECTOR Bpos;

  pPl = (ENEMY_WORK *)&G.Player;
  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 1:
      if (Mot_play_sp(pEm, EM2A_MOT_SWING_R, 3, 0)) {
        EM2A_FP(pEm)->LRpunch_wait = 35;
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      }
      Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);
      Svec.vx = EM2A_FP(pEm)->Pold_x;
      Svec.vz = EM2A_FP(pEm)->Pold_z;
      if (Att_ck2(pEm, 12, 5, 14, 600, pPl->Atd[0].At_w * 2)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Rumble_pulse(3, 0);
        Rumble_set(5, 220, 0);
        Rumble_ramp(4, 220, 40, 5);
        Pl_dm_set(pEm, &Svec, 12);
        Bpos.vx = pParts[12].Workm.t[0];
        Bpos.vy = pParts[12].Workm.t[1];
        Bpos.vz = pParts[12].Workm.t[2];
        if (Bpos.vy < pEm->Ground - 3000) {
          Bpos.vy = pEm->Ground - 3000;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Em2a_add_dm(20);
      }
      pEm->Spd_z = 100;
      break;
  }
}

void Em2a_att2_l_br(void) {
}

void Em2a_att2_l(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  ENEMY_WORK *pPl;
  SVECTOR Bpos;

  pPl = (ENEMY_WORK *)&G.Player;
  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 1:
      if (Mot_play_sp(pEm, EM2A_MOT_SWING_L, 3, 0)) {
        EM2A_FP(pEm)->LRpunch_wait = 35;
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      }
      Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);
      Svec.vx = EM2A_FP(pEm)->Pold_x;
      Svec.vz = EM2A_FP(pEm)->Pold_z;
      if (Att_ck2(pEm, 15, 5, 14, 600, pPl->Atd[0].At_w * 2)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Rumble_pulse(3, 0);
        Rumble_set(5, 220, 0);
        Rumble_ramp(4, 220, 40, 5);
        Pl_dm_set(pEm, &Svec, 15);
        Bpos.vx = pParts[15].Workm.t[0];
        Bpos.vy = pParts[15].Workm.t[1];
        Bpos.vz = pParts[15].Workm.t[2];
        if (Bpos.vy < pEm->Ground - 3000) {
          Bpos.vy = pEm->Ground - 3000;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Em2a_add_dm(20);
      }
      break;
  }
}

void Em2a_att_w_br(void) {
}

void Em2a_att_w(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Bpos;

  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Routine_2++;
      pEm->Be_flg |= BE_NO_PUSH;
    case 1:
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_SMASH, 15, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      if (Em2a_Att_ck(pEm, 12, 47, 50, 550)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
        G.Player.Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        Bpos.vx = pParts[12].Workm.t[0];
        Bpos.vy = pParts[12].Workm.t[1];
        Bpos.vz = pParts[12].Workm.t[2];
        if (Bpos.vy < pEm->Ground - 3000) {
          Bpos.vy = pEm->Ground - 3000;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Bpos.vy += 100;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2b00), 0, &GsIDMATRIX, &Bpos);
        Rumble_pulse(3, 0);
        Rumble_set(8, 255, 0);
        Rumble_ramp(4, 255, 40, 8);
        Em2a_add_dm(40);
      }
      break;
    case 2:
      EM2A_FP(pEm)->Dm_wait = 50;
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      pEm->Be_flg &= ~BE_NO_PUSH;
      break;
  }
}

void Em2a_att_t_br(void) {
}

void Em2a_att_t(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  ENEMY_WORK *pPl;
  SVECTOR Bpos;

  pPl = (ENEMY_WORK *)&G.Player;
  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 1:
      if (Mot_play_sp(pEm, EM2A_MOT_OVERHEAD_L, 15, 0)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      }
      Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);
      Svec.vx = EM2A_FP(pEm)->Pold_x;
      Svec.vz = EM2A_FP(pEm)->Pold_z;
      if (Em2a_Att_ck(pEm, 15, 14, 19, 950)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Goto00(pPl, pEm->Pos_x, pEm->Pos_z, 0x100);
        SET_ROUTINE(pPl, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
        Bpos.vx = pParts[15].Workm.t[0];
        Bpos.vy = pParts[15].Workm.t[1];
        Bpos.vz = pParts[15].Workm.t[2];
        if (Bpos.vy < pEm->Ground - 3000) {
          Bpos.vy = pEm->Ground - 3000;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Rumble_pulse(3, 0);
        Rumble_set(8, 220, 0);
        Rumble_ramp(6, 220, 40, 8);
        Em2a_add_dm(10);
        EM2A_FP(pEm)->Attribute |= EM2A_ATTR_NO_FOLLOW_UP;
      }
      break;
    case 2:
      pEm->Move_no = EM2A_MOT_OVERHEAD_L;
      if (Mot_play_sp(pEm, EM2A_MOT_OVERHEAD_L, 0, 1)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      }
      Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);
      if (pEm->Move_cnt == 22) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Goto00(pPl, pEm->Pos_x, pEm->Pos_z, 0x100);
        Pl_dm_set_normal(pEm);
        Bpos.vx = pParts[15].Workm.t[0];
        Bpos.vy = pParts[15].Workm.t[1];
        Bpos.vz = pParts[15].Workm.t[2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Rumble_pulse(3, 0);
        Rumble_ramp(12, 160, 40, 0);
        Em2a_add_dm(10);
      }
      break;
  }
}

void Em2a_att_cf_br(void) {
}

void Em2a_att_cf(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  SVECTOR Bpos;

  pParts = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      EM2A_FP(pEm)->Cfpunch_wait = 200;
      pEm->Timer0 = 0;
    case 1:
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_PUNCH_QUICK, 15, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 24);
      Svec.vx = EM2A_FP(pEm)->Pold_x;
      Svec.vz = EM2A_FP(pEm)->Pold_z;
      if (Em2a_Att_ck(pEm, 12, 21, 25, 750)) {
        Snd_se_enem(EM2A_SE_HIT, pEm);
        Rumble_pulse(3, 0);
        Rumble_set(8, 220, 0);
        Rumble_ramp(4, 220, 40, 8);
        Pl_dm_set(pEm, &Svec, 12);
        Bpos.vx = pParts[12].Workm.t[0];
        Bpos.vy = pParts[12].Workm.t[1];
        Bpos.vz = pParts[12].Workm.t[2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Em2a_add_dm(30);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      break;
  }
}

void Em2a_117_br(void) {
}

void Em2a_117(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 10;
      pEm->Sce_free0 = 0;
      pEm->Routine_2++;
      pEm->Be_flg |= (BE_NO_SHADOW | BE_NO_SCA);
    case 1:
      if (!pEm->Sce_free0) {
        break;
      }
      G.Status_flg |= STAT_CUT_LOCK;
      pEm->Pos_x = -23867;
      pEm->Pos_y = -11400;
      pEm->Pos_z = 504;
      pEm->Cdir_y = 0x800;
      pEm->Routine_2++;
      break;
    case 2:
      if (Mot_play_sp(pEm, EM2A_MOT_JUMP, 0, 0)) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
        pEm->Be_flg &= ~(BE_NO_SHADOW | BE_NO_SCA);
      }
      if (pEm->Move_cnt == 51) {
        if (pEm->Timer0) {
          pEm->Timer0--;
          pEm->Pos_y -= 1000;
          if (!pEm->Timer0) {
            pEm->Sce_free1 = EM2A_SCE_117_JUMPED_UP;
          }
          pEm->Move_cnt = 50;
        } else {
          pEm->Pos_x = -25650;
          pEm->Pos_y = -14401;
          pEm->Pos_z = -4200;
          pEm->Cdir_y = 3104;
          pEm->Type &= ~TYPE_SCE;
        }
      }
      break;
  }
}

void Em2a_30a_br(void) {
}

void Em2a_30a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Neck_flg |= NECK_LOOK_POINT;
      pEm->Routine_2++;
      pEm->Be_flg |= BE_NO_SCA;
    case 1:
      if (!(pEm->Sce_free0 & EM2A_CUE_SCE30A_START_WALK)) {
        break;
      }
      pEm->Routine_2++;
    case 2:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 0, 0);
      if (pEm->Sce_free0 & EM2A_CUE_SCE30A_ROOM_MOT_0) {
        SET_MOTION(pEm, 0, 0, 31, 0);
        pEm->Routine_2++;
      }
      break;
    case 3:
      pEm->Move_no = 0;
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(32));
      if (pEm->Sce_free0 & EM2A_CUE_SCE30A_RESUME_WALK) {
        pEm->Routine_2++;
      }
      break;
    case 4:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 31, 0);
      break;
  }
}

void Em2a_602_br(void) {
}

void Em2a_602(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Sce_free1 = 0;
      pEm->Routine_2++;
    case 1:
      if (!pEm->Sce_free0) {
        break;
      }
      pEm->Pos_y = -4000;
      SET_MOTION(pEm, EM2A_MOT_JUMP, 51, 0, 0);
      pEm->Type &= ~TYPE_SCE;
      pEm->Routine_2++;
    case 2:
      pEm->Move_no = EM2A_MOT_JUMP;
      pEm->Move_cnt = 51;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      pEm->Pos_y += 1000;
      if (pEm->Pos_y == 0) {
        pEm->Routine_2++;
      }
      break;
    case 3:
      pEm->Move_no = EM2A_MOT_JUMP;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 4:
      if (pEm->Sce_free1) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em2a_507_br(void) {
}

void Em2a_507(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Routine_2++;
    case 1:
      if (pEm->Sce_free0 & EM2A_CUE_SCE507_RELEASE) {
        pEm->Routine_2 = 5;
        break;
      }
      if (!pEm->Sce_free0) {
        break;
      }
      pEm->Routine_2++;
    case 2:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (!(pEm->Sce_free0 & EM2A_CUE_SCE507_SMASH_POSE)) {
        break;
      }
      pEm->Routine_2++;
    case 3:
      Mot_play(pEm, EM2A_MOT_SMASH, 31, 0);
      pEm->Move_cnt = 1;
      if (!(pEm->Sce_free0 & EM2A_CUE_SCE507_SMASH)) {
        break;
      }
      pEm->Move_cnt = 0;
      pEm->Routine_2++;
    case 4:
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_SMASH, 15, 0);
      break;
    case 5:
      if (pEm->Sce_free0 & EM2A_CUE_SCE507_RELEASE) {
        SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
        pEm->Type &= ~TYPE_SCE;
      }
      break;
  }
}

void Em2a_604l_br(void) {
}

void Em2a_604l(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Timer0 = 0;
      pEm->Pos_y = -25000;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      pEm->Routine_2++;
    case 1:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_DROP_IN) {
        break;
      }
      pEm->Pos_y = -24000;
      pEm->Routine_2++;
      SET_MOTION(pEm, EM2A_MOT_JUMP, 51, 0, 0);
    case 2:
      pEm->Move_no = EM2A_MOT_JUMP;
      pEm->Move_cnt = 51;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      pEm->Pos_y += 1000;
      if (pEm->Pos_y == -18000) {
        pEm->Routine_2++;
      }
      break;
    case 3:
      pEm->Move_no = EM2A_MOT_JUMP;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 4:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_WALK) {
        break;
      }
      pEm->Routine_2++;
    case 5:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (pEm->Sce_free0 == EM2A_CUE_SCE604L_STAGGER) {
        pEm->Routine_2++;
      }
      break;
    case 6:
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_STAGGER, 15, 0);
      break;
    case 7:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_ROOM_MOT_1) {
        break;
      }
      SET_MOTION(pEm, 1, 0, 15, 0);
      pEm->Routine_2++;
    case 8:
      pEm->Move_no = 1;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
    case 9:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_TURN_WALK_FAST) {
        break;
      }
      pEm->Cdir_y += 0x800;
      pEm->Routine_2++;
      SET_MOTION(pEm, 1, 0, 0, 0);
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1));
      break;
    case 10:
      Mot_play_sp(pEm, EM2A_MOT_WALK_FAST, 3, 0);
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_ROOM_MOT_2) {
        break;
      }
      SET_MOTION(pEm, 2, 0, 3, 0);
      pEm->Routine_2++;
    case 11:
      pEm->Move_no = 2;
      if (pEm->Sce_free0 == EM2A_CUE_SCE604L_ROOM_MOT_3) {
        pEm->Routine_2++;
        SET_MOTION(pEm, 3, 0, 3, 0);
      }
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Move_cnt = 25;
      }
      break;
    case 12:
      pEm->Move_no = 3;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Routine_2++;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 13:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604L_TURN_AROUND) {
        break;
      }
      pEm->Cdir_y += 0x800;
      SET_MOTION(pEm, 4, 0, 0, 0);
      pEm->Routine_2++;
    case 14:
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1));
      if (pEm->Sce_free0 == EM2A_CUE_SCE604L_TURN_AROUND) {
        pEm->Routine_2++;
        SET_MOTION(pEm, 4, 0, 0, 0);
      }
      break;
    case 15:
      pEm->Routine_2++;
      break;
    case 16:
      pEm->Move_no = 4;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1))) {
        SET_MOTION(pEm, 0, 0, 3, 0);
        pEm->Routine_2++;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 17:
      pEm->Move_no = 0;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(4));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em2a_604c_br(void) {
}

void Em2a_604c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      pEm->Routine_2++;
    case 1:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_WALK) {
        break;
      }
      pEm->Routine_2++;
    case 2:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_PUNCH) {
        break;
      }
      pEm->Routine_2++;
    case 3:
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_PUNCH, 15, 0);
      break;
    case 4:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_RESUME_WALK) {
        break;
      }
      pEm->Routine_2++;
    case 5:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_ROOM_MOT_1) {
        break;
      }
      SET_MOTION(pEm, 1, 0, 7, 0);
      pEm->Routine_2++;
      break;
    case 6:
      pEm->Move_no = 1;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8));
      Add_speedXZ(pEm, 0);
    case 7:
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_TURN_AROUND) {
        break;
      }
      SET_MOTION(pEm, 1, 0, 0, 0);
      pEm->Cdir_y += 0x800;
      pEm->Routine_2++;
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1));
      break;
    case 8:
      Mot_play_sp(pEm, EM2A_MOT_WALK, 15, 0);
      if (pEm->Sce_free0 != EM2A_CUE_SCE604C_ROOM_MOT_4) {
        break;
      }
      SET_MOTION(pEm, 4, 0, 0, 0);
      pEm->Routine_2++;
    case 9:
      pEm->Move_no = 4;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1))) {
        SET_MOTION(pEm, 0, 10, 0, 0);
        Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
        pEm->Routine_2++;
        break;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 10:
      pEm->Cdir_y += 0x400;
      pEm->Routine_2++;
    case 11:
      pEm->Move_no = 0;
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(1));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em2a_20d_br(void) {
}

void Em2a_20d(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Move_cnt = 0;
      pEm->Be_flg |= BE_NO_SCA;
      pEm->Routine_2++;
    case 1:
      if (pEm->Sce_free0 != EM2A_CUE_SCE20D_LUNGE) {
        break;
      }
      pEm->Move_cnt = 26;
      pEm->Move_no = EM2A_MOT_LUNGE;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2++;
    case 2:
      pEm->Move_no = EM2A_MOT_LUNGE;
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_LUNGE, 7, 0);
      break;
    case 3:
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      pEm->Be_flg &= ~BE_NO_SCA;
      pEm->Type &= ~TYPE_SCE;
      break;
  }
}

void Em2a_cri_br(void) {
}

void Em2a_cri(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Svec;
  SVECTOR Bpos;
  VECTOR Vec;
  short Dir;

  pParts = pEm->pSin_parts_ptr;
  Dir = Direction_ck((short)pEm->Pos_x, (short)pEm->Pos_z, (short)G.Player.Pos_x, (short)G.Player.Pos_z);
  if (Cdir_ck((ENEMY_WORK *)&G.Player, pEm)) {
    Svec.vx = 1600;
    Svec.vz = 300;
  } else {
    Svec.vx = 2000;
    Svec.vz = 270;
    Approach_one(&pEm->Pos_y, G.Player.Pos_y + 130, 1);
  }
  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      pEm->Routine_2++;
    case 1:
      pEm->Move_no = EM2A_MOT_PUNCH;
      pEm->Routine_2 += Mot_play_sp(pEm, EM2A_MOT_PUNCH, 3, 0);
      Rot_vector(pEm->Cdir_y, &Svec, &Svec);
      Vec.vx = pEm->Pos_x + Svec.vx;
      Vec.vz = pEm->Pos_z + Svec.vz;
      Approach((VECTOR *)&G.Player.Pos_x, &Vec, 300);
      Goto01(pEm, (short)(Dir + 96), 48);
      if (++pEm->Timer0 >= 7) {
        pEm->Move_cnt = 9;
        pEm->Routine_2++;
      }
      break;
    case 2:
      pEm->Move_no = EM2A_MOT_SMASH;
      pEm->Routine_2 += Mot_play(pEm, EM2A_MOT_SMASH, 3, 0);
      if (pEm->Move_cnt == 63) {
        pEm->Routine_2++;
      }
      Rot_vector(pEm->Cdir_y, &Svec, &Svec);
      Vec.vx = pEm->Pos_x + Svec.vx;
      Vec.vz = pEm->Pos_z + Svec.vz;
      Approach((VECTOR *)&G.Player.Pos_x, &Vec, 250);
      if (pEm->Move_cnt == 50) {
        Bpos.vx = pParts[12].Workm.t[0];
        Bpos.vy = pParts[12].Workm.t[1];
        Bpos.vz = pParts[12].Workm.t[2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2800), 0, &GsIDMATRIX, &Bpos);
      }
      if (pEm->Move_cnt == 45) {
        Rumble_pulse(4, 0);
        Rumble_set(10, 255, 0);
        Rumble_ramp(8, 255, 40, 10);
        Rumble_pulse(3, 46);
        Rumble_ramp(16, 200, 90, 46);
        Rumble_ramp(40, 100, 40, 62);
      }
      break;
    case 3:
      Goto01(pEm, (short)(Dir + 96), 48);
      pEm->Routine_2 += Mot_play(pEm, 13, 3, 0);
      if (pEm->Move_cnt == 149) {
        pEm->Move_cnt = 116;
      }
      break;
  }
}

void Em2a_612_br(void) {
}

void Em2a_612(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Sce_free0 = 0;
      pEm->Attribute |= 0x80;
      pEm->Routine_2++;
      Mot_play_sp(pEm, EM2A_MAIN_MOT_WALK, 0, 0);
      pEm->Be_flg |= BE_NO_SCA;
    case 1:
      if (!pEm->Sce_free0) {
        break;
      }
      pEm->Routine_2++;
    case 2:
      Mot_play_sp(pEm, EM2A_MAIN_MOT_WALK, 0, 0);
      if (pEm->Sce_free0 == EM2A_CUE_SCE612_STOP) {
        pEm->Routine_2++;
      }
      break;
  }
}

void Em2a_pl_dm_c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pEnemy;
  short Dir;

  pEnemy = pEm->pEnemy_ptr;
  Dir = Cdir_ck(pEm, pEnemy);
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      *(ulong *)&pEm->Move_no = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      Snd_se_stad((Dir + 1) << 16 | 0x4000001, &pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      if (Dir) {
        Goto00_r(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 64);
      } else {
        Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 64);
      }
      if (pEm->Move_cnt < 6 || G.Cbuf_id) {
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      }
      if (pEm->Move_cnt == 26) {
        pEm->Routine_2++;
      }
      break;
    case 2:
      Snd_se_stad((Dir + 1) << 16 | 0x4000001, &pEm->Pos_x);
      SET_MOTION(pEm, EM2A_PLMOT_FALL_FORWARD, 16, 3, 0);
      pEm->Routine_2++;
    case 3:
      if (Dir) {
        Goto00_r(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 16);
      } else {
        Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 16);
      }
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      break;
    case 4:
      if (++pEm->Timer0 >= 36) {
        pEm->Routine_2++;
      }
      break;
    case 5:
      Snd_se_stad((Dir + 1) << 16 | 0x4000001, &pEm->Pos_x);
      SET_MOTION(pEm, EM2A_PLMOT_HIT_ON_GROUND, 0, 3, 0);
      pEm->Routine_2++;
    case 6:
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (pEm->Move_cnt == 12) {
        pEm->Routine_2++;
      }
      break;
  }
}

void Em2a_damage_ck(ENEMY_WORK *pEm) {
  if (pEm->Life < 20000) {
    pEm->Damage_no = 3;
  } else if (S_rnd(4, &Buf0, &Buf1)) {
    if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
      pEm->Damage_no = 1;
    } else {
      pEm->Damage_no = 0;
    }
  } else {
    pEm->Damage_no = 4;
  }
}

void Em2a_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 != DMG_HANDLED) {
    EM2A_FP(pEm)->Dm_wep = pEm->Routine_1;
    Dm_eff(pEm);
    pEm->Routine_1 = DMG_HANDLED;
    Em2a_damage_ck(pEm);
  }
  (*Em2a_damage[pEm->Damage_no])(pEm, Kan, Seq);
}

void Em2a_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Timer0 = Rnd() & 1;
    case 1:
      pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 4, 15, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      break;
  }
}

void Em2a_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 += Mot_play_sp(pEm, EM2A_MOT_STAGGER, 15, 0);
      break;
    case 1:
      SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
      break;
  }
}

void Em2a_dm_down(ENEMY_WORK *pEm) {
  switch (pEm->Routine_3) {
    case 0:
      Em_dead_flg_on(pEm);
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Sce_free0 = 0;
      pEm->Type |= TYPE_SCE;
      pEm->Routine_3++;
    case 1:
      pEm->Routine_3 += Mot_play_sp(pEm, EM2A_MOT_COLLAPSE_FACE_DOWN, 15, 0);
      break;
    case 2:
      pEm->Be_flg |= BE_NO_OBA;
      if (pEm->Sce_free0) {
        pEm->Sce_free0 = 0;
        pEm->Routine_3 = 3;
      }
      break;
    case 3:
      pEm->Move_cnt = 0;
      Mot_play(pEm, EM2A_MOT_GET_UP_FACE_DOWN, 0, 0);
      if (pEm->Sce_free0) {
        pEm->Routine_3++;
      }
      break;
    case 4:
      pEm->Routine_3 += Mot_play(pEm, EM2A_MOT_GET_UP_FACE_DOWN, 0, 0);
      break;
    case 5:
      break;
  }
}

void Em2a_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
  if (pEm->Routine_0 == RT_MOVE) {
    (*Em2a_mv[pEm->Routine_1])();
  } else {
    SET_ROUTINE(pEm, RT_MOVE, EM2A_MV_WALK, 0, 0);
  }
}

void Em2a_die_ck(ENEMY_WORK *pEm) {
  pEm->Damage_no = 0;
}

void Em2a_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 != DMG_HANDLED) {
    pEm->Routine_1 = DMG_HANDLED;
    Em2a_die_ck(pEm);
  }
  (*Em2a_die[pEm->Damage_no])(pEm, Kan, Seq);
}

void Em12a_Pldamage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em2a_pldm_tbl[pEm->Routine_1])();
}

void Em2a_pl_dm(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong End;

  switch (pEm->Routine_2) {
    case 0:
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), &pEm->Pos_x);
      SET_MOTION(pEm, EM2A_PLMOT_KNOCK_BACK, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = -600;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      if (!pEm->Hokan_flg) {
        pEm->Routine_2 = 2;
      }
      Add_speedXZ(pEm, 0);
      Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      pEm->Spd_x += 112;
      break;
    case 2:
      SET_MOTION(pEm, EM2A_PLMOT_RECOVER, 0, 3, 0);
      pEm->Routine_2 = 3;
    case 3:
      Add_speedXZ(pEm, 0);
      End = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      End += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      pEm->Routine_2 += End;
      pEm->Spd_x += 15;
      if (pEm->Spd_x > 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 4:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
      break;
  }
}

void Em2a_pl_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong End;

  switch (pEm->Routine_2) {
    case 0:
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      SET_MOTION(pEm, EM2A_PLMOT_KNOCKED_DOWN_FORWARD, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 500;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      Add_speedXZ(pEm, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (pEm->Hokan_flg) {
        pEm->Spd_x -= 30;
      } else {
        pEm->Spd_x -= 60;
      }
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 2:
    case 4:
      SET_MOTION(pEm, EM2A_PLMOT_PUSH_UP, 0, 3, 0);
      pEm->Routine_2 = 5;
      pEm->Damage_cnt = 0;
    case 5:
      End = Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      End += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (End) {
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, 6, 0, 3, 0);
      }
      break;
    case 3:
      break;
    case 6:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~NECK_FORWARD;
      }
      break;
  }
}

void Em2a_Scenario(void) {
}

void Em2a_Dead(void) {
}
