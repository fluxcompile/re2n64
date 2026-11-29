#include "common/common.h"
#include "block32/em37.h"

extern void (*Em37_dm[][9])();
extern void (*Em37_die[][9])();

ushort Em23_life = 240;
ushort Em23_life_easy = 240;

ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};

ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};

ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;

SVECTOR Em37_pos_xyz[4] = {
  {965, -2243, -1933, 0},
  {1615, -706, -2440, 0},
  {1409, -683, 2495, 2048},
  {957, -2426, 1958, 2048},
};

void (*Em37_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  Em37_Init, Em37_Move, Em37_Damage, Em37_Die, Em37_Scenario, 0, 0, Em37_Dead,
};

void (*Em37_Move_type[2])() = {
  Em37_Move_type00, Em37_Move_type00,
};

void (*Em37_mv_br_type00[16])() = {
  Em37_mv00_br, Em37_mv01_br, Em37_mv02_br, Em37_mv03_br, Em37_mv04_br, Em37_mv05_br, Em37_mv06_br,
  Em37_mv07_br, Em37_mv08_br, Em37_mv09_br, Em37_mv0a_br, Em37_mv0b_br, Em37_mv0c_br,
  Em37_mv0d_br, Em37_mv0e_br, Em37_mv0f_br,
};

void (*Em37_mv_type00[16])() = {
  Em37_mv00, Em37_mv01, Em37_mv02, Em37_mv03, Em37_mv04, Em37_mv05, Em37_mv06, Em37_mv07,
  Em37_mv08, Em37_mv09, Em37_mv0a, Em37_mv0b, Em37_mv0c, Em37_mv0d, Em37_mv0e,
  Em37_mv0f,
};

uchar Em37_mv03_tbl[2][4] = {
  {30, 55, 60, 70},
  {38, 50, 52, 60},
};

short Em37_mv03_dir_tbl[4] = {896, 1088, 2976, 3200};

short Em37_mv08_tbl[4][6] = {
  {768, 0, 32, 2304, 0, 128},
  {1536, 0, 32, 2816, 0, 128},
  {2560, 0, 32, 64, 0, -64},
  {3584, 0, 32, 1920, 0, 128},
};

SVECTOR Em37_mv0b_tbl[16] = {
  {1920, 0, 128, 0},
  {64, 0, -64, 0},
  {64, 0, -64, 0},
  {1536, 0, 128, 0},
  {2048, 0, 128, 0},
  {2560, 0, 128, 0},
  {896, 0, 128, 0},
  {2048, 0, 128, 0},
  {2944, 0, 128, 0},
  {3072, 0, 128, 0},
  {896, 0, 128, 0},
  {1280, 0, 128, 0},
  {2304, 0, 128, 0},
  {2816, 0, 128, 0},
  {64, 0, -64, 0},
  {1920, 0, 128, 0},
};

short Em37_mv0d_tbl[4][3] = {
  {EM37_MOT_SLAM_LOW, -128, 34},
  {EM37_MOT_SLAM, -256, 32},
  {EM37_MOT_SLAM, -256, 32},
  {EM37_MOT_SLAM_LOW, -128, 34},
};

uchar Em37_Dm_cnt[36] = {1, 2, 2, 1, 2, 1, 6, 1, 8, 2, 10, 2, 2, 1, 3, 1, 2, 2, 20, 3, 20, 3, 9, 0, 2, 1, 10, 0, 1, 0,
                         2, 0, 20, 0, 1, 0};

void (*Pldamage_Em37_tbl[5])() = {
  Em37_pldm00, Em37_pldm00, Em37_pldm01, Em37_pldm02, Em37_pldm03,
};

JH_TBL G5s_jh0_tbl[30] = {
  {1, 0x1000}, {13, 0x1000}, {25, 0x1000}, {37, 0x1000}, {49, 0x1000}, {2, 0xCE0},
  {14, 0xCE0}, {26, 0xCE0}, {38, 0xCE0}, {50, 0xCE0}, {3, 0x9C0}, {15, 0x9C0},
  {27, 0x9C0}, {39, 0x9C0}, {51, 0x9C0}, {4, 0x640}, {16, 0x640}, {28, 0x640},
  {40, 0x640}, {52, 0x640}, {5, 0x320}, {17, 0x320}, {29, 0x320}, {41, 0x320},
  {53, 0x320}, {6, 0}, {18, 0}, {30, 0}, {42, 0}, {54, 0}
};

JH_HEAD G5s_jh0_head[1] = {
  {0, 1, 30, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {-3750, 0, 0, 0}, G5s_jh0_tbl},
};

JH_TBL G5s_jh1_tbl[20] = {
  {7, 0xC00}, {19, 0xC00}, {31, 0xC00}, {43, 0xC00}, {55, 0xC00}, {8, 0x800},
  {20, 0x800}, {32, 0x800}, {44, 0x800}, {56, 0x800}, {9, 0x400}, {21, 0x400},
  {33, 0x400}, {45, 0x400}, {57, 0x400}, {10, 0}, {22, 0}, {34, 0},
  {46, 0}, {58, 0}
};

JH_HEAD G5s_jh1_head[1] = {
  {1, 2, 20, 0, 0, 0, 0, {-3750, 0, 0, 0}, 0, 0, 0, 0, {-6753, 0, 0, 0}, G5s_jh1_tbl},
};

JH_TBL G5s_jh2_tbl[16] = {
  {11, 0xC00}, {23, 0xC00}, {35, 0xC00}, {47, 0xC00}, {59, 0xC00}, {12, 0x800},
  {24, 0x800}, {36, 0x800}, {48, 0x800}, {60, 0x800}, {61, 0x400}, {62, 0x400},
  {63, 0x400}, {64, 0x400}, {65, 0x400}, {0, 0}
};

JH_HEAD G5s_jh2_head[1] = {
  {2, 3, 16, 0, 0, 0, 0, {-6753, 0, 0, 0}, 0, 0, 0, 0, {-8261, 0, 0, 0}, G5s_jh2_tbl},
};

void Em137(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pS;
  SVECTOR Sv;
  short y;

  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Type == EM37_TYPE_HITBOX) {
    Em37_ob_at1(pEm);
    pEm->Be_flg &= ~BE_ACTIVE;
    return;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  if (pEm->Routine_0) {
    switch (EM37_FP(pEm)->Nemoto_no) {
      case 0:
        pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[2];
        Sv = Em37_pos_xyz[EM37_FP(pEm)->No];
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
        pEm->Pos_x = pP_ptr->Workm.t[0] + Sv.vx;
        pEm->Pos_y = pP_ptr->Workm.t[1] + Sv.vy;
        pEm->Pos_z = pP_ptr->Workm.t[2] + Sv.vz;
        break;
      case 1:
        break;
      case 2:
        pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[2];
        Sv = Em37_pos_xyz[EM37_FP(pEm)->No];
        Sv.vz /= 2;
        y = Sv.vy / 2;
        Sv.vy = y - 0x514;
        if (EM37_FP(pEm)->No == 1 || EM37_FP(pEm)->No == 2) {
          Sv.vy = y - 0x5dc;
        }
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
        pEm->Pos_x = pP_ptr->Workm.t[0] + Sv.vx;
        pEm->Pos_y = pP_ptr->Workm.t[1] + Sv.vy;
        pEm->Pos_z = pP_ptr->Workm.t[2] + Sv.vz;
        break;
    }
  }
  Em37_routine_0[pEm->Routine_0](pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
  Em37_hari_quake(pEm);
  if (!(EM37_FP(pEm)->etc_flg & 1)) {
    pS = pEm->pSin_parts_ptr;
    pS[1].Size_x = pS[0].Size_x;
    pS[2].Size_x = pS[0].Size_x;
    pS[3].Size_x = pS[0].Size_x;
  }
  Em_seq_sound(pEm);
  Em37_ob_at(pEm);
  G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg |= BE_ACTIVE;
  G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg &= ~BE_OBA_SOFT;
  if (pEm->Be_flg & BE_OBA_SOFT) {
    G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg |= BE_OBA_SOFT;
  }
}

void Em37_after(ENEMY_WORK *pEm) {
  if (pEm->pSin_parts_ptr->Be_flg & PARTS_ON) {
    G5s_Jh_move(pEm);
  }
}

void Em37_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pWk;
  PARTS_W *pP_ptr;
  long i;
  SVECTOR Sv;
  MATRIX M;
  GLOBAL *pG;

  pG = &G;
  SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
  pEm->Life = -1;
  pEm->D_life_u = -126;
  pEm->D_life_c = -126;
  pEm->D_life_d = -126;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Neck_flg = 0;
  pEm->Neck_no = 3;
  EM37_FP(pEm)->Nemoto_no = 0;
  EM37_FP(pEm)->etc_flg = 0;
  EM37_FP(pEm)->Q_timer = 0;
  EM37_FP(pEm)->Ex_timer = 0;
  EM37_FP(pEm)->Ex_rtn = 0;
  pEm->nOba = 0;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 500;
  pEm->Atd[0].At_h = 500;
  pEm->Atd[0].At_d = 500;
  pEm->Atd[0].W = 500;
  pEm->Atd[0].D = 500;
  pEm->Atd[1].Ofs_x = 0;
  pEm->Atd[1].Ofs_y = -500;
  pEm->Atd[1].Ofs_z = 0;
  pEm->Atd[1].At_w = 1200;
  pEm->Atd[1].At_h = 500;
  pEm->Atd[1].At_d = 1200;
  pEm->Be_flg |= BE_NO_SCA;
  pEm->Atd[1].W = 1200;
  pEm->Atd[1].D = 1200;
  pEm->Atd[2].At_w = 600;
  pEm->Atd[2].At_d = 600;
  pEm->Atd[2].W = 600;
  pEm->Atd[2].D = 600;
  pEm->Atd[3].At_w = 700;
  pEm->Atd[3].At_d = 700;
  pEm->Atd[3].W = 700;
  pEm->Atd[3].D = 700;
  pEm->Atd[2].Ofs_x = 0;
  pEm->Atd[2].Ofs_y = -500;
  pEm->Atd[2].Ofs_z = 0;
  pEm->Atd[2].At_h = 500;
  pEm->Atd[3].Ofs_x = 0;
  pEm->Atd[3].Ofs_y = -500;
  pEm->Atd[3].Ofs_z = 0;
  pEm->Atd[3].At_h = 500;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  for (i = 3; pEm != pG->pEnemy[i]; i++) {
  }
  EM37_FP(pEm)->No = i - 3;
  if (pEm->Type == EM37_TYPE_HITBOX) {
    pEm->nOba = 4;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_d = 800;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;
    pEm->Atd[1].At_w = 600;
    pEm->Atd[1].At_d = 600;
    pEm->Atd[1].W = 600;
    pEm->Atd[1].D = 600;
    pEm->Atd[2].At_w = 600;
    pEm->Atd[2].At_d = 600;
    pEm->Atd[2].W = 600;
    pEm->Atd[2].D = 600;
    pEm->Atd[3].At_w = 600;
    pEm->Atd[3].At_d = 600;
    pEm->Atd[3].W = 600;
    pEm->Atd[3].D = 600;
    return;
  }
  pEm->Eff_at_r = 800;
  SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em137;
  G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em137;
  pEm->Be_flg |= (BE_NO_SCA | BE_NO_PUSH);
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr[0].Poly_rgba = 0x808080ff;
  pP_ptr[0].Be_flg |= (PARTS_HIDE | PARTS_SCALE);
  pP_ptr[0].Size_x = 0;
  pP_ptr[0].Size_y = 0x1000;
  pP_ptr[0].Size_z = 0x1000;
  pP_ptr[1].Be_flg |= (PARTS_HIDE | PARTS_OYA_SCALE);
  pP_ptr[1].Size_x = 0;
  pP_ptr[1].Size_y = 0x1000;
  pP_ptr[1].Size_z = 0x1000;
  pP_ptr[2].Be_flg |= (PARTS_HIDE | PARTS_OYA_SCALE);
  pP_ptr[2].Size_x = 0;
  pP_ptr[2].Size_y = 0x1000;
  pP_ptr[2].Size_z = 0x1000;
  pP_ptr[3].Be_flg |= (PARTS_HIDE | PARTS_OYA_SCALE);
  pP_ptr[3].Size_x = 0;
  pP_ptr[3].Size_y = 0x1000;
  pP_ptr[3].Size_z = 0x1000;
  if (!pEm->Pos_y) {
    G.pFree_work = (uchar *)G5s_Jh_init(pEm, (ulong)G.pFree_work);
  }
  pEm->pTafter_func = Em37_after;
  if (!(pEm->Type & 0xfff)) {
    Sv = (Em37_pos_xyz - 3)[i];
    RotMatrix((SVECTOR *)&pG->pEnemy[2]->Cdir_x, &M);
    ApplyMatrixSV(&M, &Sv, &Sv);
    pEm->Pos_x = pG->pEnemy[2]->Pos_x + Sv.vx;
    pEm->Pos_y = pG->pEnemy[2]->Pos_y + Sv.vy;
    pEm->Pos_z = pG->pEnemy[2]->Pos_z + Sv.vz;
  }
  pEm->Routine_1 = EM37_MV_APPEAR;
  pWk = EM37_Set_enemy_work(0x34, pEm);
  pWk->Be_flg = 0;
  pWk->Type = EM37_TYPE_HITBOX;
  Em37_Init(pWk, Kan, Seq);
  if ((pEm->Type & 0xfff) == EM37_TYPE_SCENE_WAIT) {
    pEm->Routine_1 = EM37_MV_SCENE_WAIT;
    EM37_FP(pEm)->Nemoto_no = 1;
  }
}

void Em37_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em37_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em37_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em37_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em37_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em37_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em37_mv_br_type01[pEm->Routine_1])(pEm);
  (*Em37_mv_type01[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em37_mv00_br(ENEMY_WORK *pEm) {
}

void Em37_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  if (!pEm->Routine_2) {
    SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
    pEm->Routine_2 = 1;
    pEm->Neck_flg &= ~NECK_NO_YAW;
    pEm->Timer0 = (Rnd() & 0x3f) + 60;
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg &= ~PARTS_ON;
  }
}

void Em37_mv01_br(ENEMY_WORK *pEm) {
}

void Em37_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pTa;
  long X;
  long Z;
  long L;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_SWAY, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pP_ptr->Be_flg |= PARTS_ON;
      pTa = G.Player.pSin_parts_ptr;
      X = pTa->Workm.t[1] - pEm->Pos_y;
      Z = pTa->Workm.t[2] - pEm->Pos_z;
      X = SquareRoot0(X * X + Z * Z);
      L = pTa->Workm.t[0] - pEm->Pos_x;
      pEm->Cdir_z = catan((X << 12) / L);
      pTa = G.Player.pSin_parts_ptr;
      pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 256;
      if (pP_ptr->Size_x > 0x800) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 15, 0);
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pP_ptr->Size_x += 256;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0xf) + 10;
      }
      break;
    case 3:
      if (--pEm->Timer0 != -1) {
        break;
      }
      pEm->Routine_2 = 4;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 15, 0);
      break;
    case 4:
      Joint_move(pEm, Kan, Seq, 125);
      pP_ptr->Size_x -= 512;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
      }
  }
}

void Em37_mv02_br(ENEMY_WORK *pEm) {
}

void Em37_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pTa;
  long X;
  SVECTOR Sv0;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pP_ptr->Be_flg |= PARTS_ON;
      pTa = G.Player.pSin_parts_ptr;
      Goto00(pEm, pTa->Workm.t[0], pTa->Workm.t[2], 0x800);
      pEm->Cdir_z = -64;
      pEm->Timer1 = 40;
      pEm->Timer2 = 0;
      pEm->Timer0 = 0;
      pEm->Cdir_x = 0;
      pEm->Timer3 = 0;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += pEm->Timer0;
      pEm->Timer0 += 2;
      if (pP_ptr->Size_x > 3548) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_HOOK_DOWN, 0, 63, 0);
      }
      if (pP_ptr->Size_x > 0x800 && !pEm->Timer3) {
        SET_MOTION(pEm, EM37_MOT_SWAY, 0, 63, 0);
        pEm->Timer3 = 1;
      }
      if (!pEm->Timer2) {
        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 1;
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += pEm->Timer0;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0xf) + 10;
      }
      if (!pEm->Timer2) {
        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 8;
      }
      Em37_trans(pEm, pEm->pSin_parts_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Sv0.vx = 1500;
      Sv0.vy = 0;
      Sv0.vz = 0;
      ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
      Sv0.vy += pP_ptr->Workm.t[1];
      Sv0.vz += pP_ptr->Workm.t[2];
      if (Sv0.vy > -400 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
        pEm->Timer0 = (Rnd() & 0xf) + 30;
        pEm->Timer2 = 1;
        pEm->Timer1 = 64;
      }
      if (EM37_FP(pEm)->etc_flg & 2 && !G.Player.Damage_cnt) {
        SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
        G.Player.pEnemy_ptr = pEm;
        Rumble_pulse(3, 0);
        Rumble_set(10, 250, 0);
      }
      if (Sv0.vz < -27000) {
        pEm->Cdir_y -= 32;
      }
      if (Sv0.vz > -19800) {
        pEm->Cdir_y += 32;
      }
      break;
    case 3:
      if (!pEm->Timer2) {
        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 8;
      }
      Em37_trans(pEm, pEm->pSin_parts_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Sv0.vx = 1500;
      Sv0.vy = 0;
      Sv0.vz = 0;
      ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
      Sv0.vy += pP_ptr->Workm.t[1];
      Sv0.vz += pP_ptr->Workm.t[2];
      if (Sv0.vz < -27000) {
        pEm->Cdir_y -= 32;
      }
      if (Sv0.vz > -19800) {
        pEm->Cdir_y += 32;
      }
      if (Sv0.vy > -400 && !pEm->Timer2) {
        pEm->Timer2 = 1;
        pEm->Timer1 = 64;
        pEm->Timer0 = (Rnd() & 0xf) + 20;
        pEm->Routine_2 = 4;
      }
      if (EM37_FP(pEm)->etc_flg & 2 && !G.Player.Damage_cnt) {
        SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
        G.Player.pEnemy_ptr = pEm;
        Rumble_pulse(3, 0);
        Rumble_set(10, 250, 0);
      }
      break;
    case 4:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 5;
        SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
        pEm->Timer0 = 8;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr[0].Cdir_z += pEm->Timer1;
      pP_ptr[1].Cdir_z -= pEm->Timer1;
      pP_ptr[2].Cdir_z -= pEm->Timer1;
      pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
      pEm->Timer1 -= pEm->Timer2 * 2;
      Em37_move(pEm, pEm->pSin_parts_ptr);
      pP_ptr = pEm->pSin_parts_ptr;
      X = pEm->Cdir_z + pP_ptr[0].Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;
      X &= 0xfff;
      if (X > 0x800 && X < 0x1000) {
        pP_ptr[0].Cdir_z -= pEm->Timer1;
        pP_ptr[1].Cdir_z += pEm->Timer1;
        pP_ptr[2].Cdir_z += pEm->Timer1;
        pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = 5;
      }
      break;
    case 5:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x -= pEm->Timer0;
      pEm->Timer0 += 8;
      pEm->Cdir_z += 4;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
      }
  }
}

void Em37_mv03_br(ENEMY_WORK *pEm) {
}

void Em37_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_z = -576;
      pEm->Cdir_y = 0;
      pEm->Cdir_x = Em37_mv03_dir_tbl[EM37_FP(pEm)->No];
      EM36_FP(G.pEnemy[2])->Syoku_flg |= 1 << (EM37_FP(pEm)->No + 4);
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0xc00) {
        pEm->Routine_2 = 2;
        pEm->Timer3 = Rnd() & 1;
        *(ulong *)&pEm->Move_no = ((pEm->Timer3 + EM37_MOT_WHIP) << 24) + 0x1f00;
      }
      if (pP_ptr->Size_x > 0x7e8) {
        pEm->Cdir_z += 32;
        if (pEm->Cdir_z > 32) {
          pEm->Cdir_z = 32;
        }
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0xf) + 10;
      }
      if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1]) {
        pEm->Cdir_z += 8;
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 4;
        SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 31, 0);
      }
      if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1]) {
        pEm->Cdir_z += 8;
      }
      if (Em37_mv03_tbl[pEm->Timer3][2] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][3]) {
        pEm->Cdir_z += 4;
        if (EM37_FP(pEm)->etc_flg & 4 && !G.Player.Damage_cnt && G.pEnemy[2]->Life >= 0) {
          if (Pl_life_down(15, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
            SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
          } else {
            *(ulong *)&G.Player.Routine_0 = ((~Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) & 1) << 16) + 0x5000000;
            if (pEm->L_pl > 6000) {
              SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM37_PL_THROWN, 0, 0);
              G.Player.Cdir_y = 0xd80;
              if (EM37_FP(pEm)->No < 2) {
                G.Player.Cdir_y = 0x280;
              }
            }
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          Snd_se_enem(EM37_SE_HIT, pEm);
          Rumble_pulse(3, 0);
          Rumble_set(10, 250, 0);
        }
      }
      break;
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x -= 64;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
        EM36_FP(G.pEnemy[2])->Syoku_flg &= ~(1 << (EM37_FP(pEm)->No + 4));
      }
  }
}

void Em37_mv04_br(ENEMY_WORK *pEm) {
}

void Em37_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pTa;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (((Rnd() & 3) + EM37_MOT_SWAY) << 24) + (((uchar)Rnd() % 90) << 16) + 0x3f00;
      pEm->Routine_2 = 1;
      pEm->Timer1 = (Rnd() & 0xf) + 60;
      pEm->Timer2 = 3;
    case 1:
      pTa = G.Player.pSin_parts_ptr;
      Goto00_x(pEm, pTa->Workm.t[1], pTa->Workm.t[2], 8);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (--pEm->Timer1 == -1) {
        *(ulong *)&pEm->Move_no = ((((uchar)Rnd() % 3) + EM37_MOT_SWAY) << 24) + (((uchar)Rnd() % 90) << 16) + 0x3f00;
        pEm->Timer0 = (Rnd() & 0xf) + 60;
      }
  }
}

void Em37_mv05_br(ENEMY_WORK *pEm) {
}

void Em37_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pTa;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_z = -32;
      pEm->Cdir_y = 0;
      pTa = G.Player.pSin_parts_ptr;
      pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x800) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_SWAY, 0, 31, 0);
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_SWAY, 0, 0);
      }
  }
}

void Em37_mv06_br(ENEMY_WORK *pEm) {
}

void Em37_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 31, 0);
      pEm->Routine_2 = 1;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x -= 64;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
      }
  }
}

void Em37_mv07_br(ENEMY_WORK *pEm) {
}

void Em37_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pTa;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM37_MOT_WHIP, 0, 31, 0);
    case 1:
      pTa = G.Player.pSin_parts_ptr;
      Goto00_x(pEm, pTa->Workm.t[1] - 500, pTa->Workm.t[2], 64);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_SWAY, 0, 0);
      }
  }
}

void Em37_mv08_br(ENEMY_WORK *pEm) {
}

void Em37_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  uchar Mot_tbl[4] = {EM37_MOT_SWEEP_LEFT, EM37_MOT_SWEEP_LEFT, EM37_MOT_SWEEP_RIGHT_HIGH, EM37_MOT_SWEEP_RIGHT_LOW};

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = Mot_tbl[EM37_FP(pEm)->No] << 24;
      pP_ptr->Be_flg |= PARTS_ON;
      if (EM37_FP(pEm)->No == 1) {
        pP_ptr->Be_flg |= PARTS_HIDE;
        EM37_FP(pEm)->Nemoto_no = 2;
      }
      pEm->Cdir_x = 0;
      pEm->Cdir_y = 0;
      pEm->Cdir_z = 0;
      pP_ptr->Size_x = 0;
      break;
    case 1:
      pEm->Routine_2 = 2;
      EM37_FP(pEm)->Nemoto_no = 1;
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
    case 2:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pP_ptr->Size_x += 256;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
      }
      break;
    case 3:
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 7, 0);
      pEm->Timer0 = 0;
      pEm->Routine_2 = 4;
      Snd_se_enem(EM37_SE_STRIKE, pEm);
      EM37_FP(pEm)->Q_timer = 7;
    case 4:
      if (pEm->Timer0 < 5) {
        pEm->Pos_x -= pEm->Timer0 * 10;
      }
      if (pEm->Timer0 > 5 && pEm->Timer0 < 35) {
        pEm->Pos_x += 10;
      }
      if (pEm->Timer0 == 36) {
        pEm->Routine_2 = 5;
      }
      pEm->Timer0++;
      break;
    case 5:
      pEm->Timer0 = 0;
      break;
    case 6:
      if (pEm->Timer0 < 20) {
        pEm->Pos_x -= pEm->Timer0;
      }
      if (pEm->Timer0 >= 16 && pEm->Timer0 < 180) {
        pEm->Pos_x += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_y += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_z += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
      }
      if (pEm->Timer0 > 160) {
        pEm->Pos_x += 5;
      }
      if (pEm->Timer0 == 180) {
        pEm->Routine_2 = 7;
      }
      pEm->Timer0++;
      break;
    case 8:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pP_ptr->Size_x -= 64;
      if (EM37_FP(pEm)->No >= 2) {
        pEm->Cdir_y += 16;
      } else {
        pEm->Cdir_y -= 16;
      }
      if (pP_ptr->Size_x < 0x800) {
        pP_ptr->Size_x = 0;
        pEm->Routine_2 = 9;
        Snd_se_enem(EM37_SE_TENTACLE, pEm);
      }
      break;
    case 9:
      break;
  }
}

void Em37_mv09_br(ENEMY_WORK *pEm) {
}

void Em37_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  long X;
  SVECTOR Sv0;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Cdir_x = Em37_mv08_tbl[EM37_FP(pEm)->No][3];
      pEm->Cdir_y = Em37_mv08_tbl[EM37_FP(pEm)->No][4];
      pEm->Cdir_z = Em37_mv08_tbl[EM37_FP(pEm)->No][5];
      pEm->Timer1 = 64;
      EM37_FP(pEm)->Nemoto_no = 2;
      pEm->Timer2 = 0;
      pEm->Timer0 = 0;
      pEm->Routine_2 = 1;
      pP_ptr->Size_x = 0;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->nOba = 4;
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += pEm->Timer0;
      pEm->Timer0 += 8;
      if (pP_ptr->Size_x > 0xc00) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_BEND_DOWN, 0, 31, 0);
      }
      pEm->Cdir_z -= pEm->Timer1;
      pEm->Timer1 -= 4;
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += pEm->Timer0;
      pEm->Timer0 += 16;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        Snd_se_enem(EM37_SE_STRETCH, pEm);
      }
    case 3:
      pEm->Cdir_z -= pEm->Timer1;
      if (pEm->Routine_2 == 3) {
        pEm->Timer1 -= 4;
      }
      Em37_trans(pEm, pEm->pSin_parts_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Sv0.vx = 1500;
      Sv0.vy = 0;
      Sv0.vz = 0;
      ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
      Sv0.vy += pP_ptr->Workm.t[1];
      Sv0.vz += pP_ptr->Workm.t[2];
      if (Sv0.vy > 0 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vy < -5000 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vz < -27000 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vz > -19800 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      pEm->Timer1 = 64;
      pEm->Timer0 = 60;
      pEm->Routine_2 = 5;
      pEm->Timer2 = 1;
      EM37_FP(pEm)->Nemoto_no = 1;
      Snd_se_enem(EM37_SE_STRIKE, pEm);
      EM37_FP(pEm)->Q_timer = 7;
    case 5:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
        pEm->Timer0 = 8;
        EM37_FP(pEm)->Pos_x = pP_ptr[3].Workm.t[0] - pP_ptr->Workm.t[0];
        EM37_FP(pEm)->Size_x = pP_ptr->Size_x;
        EM37_FP(pEm)->Px = pP_ptr->Workm.t[0];
      }
      pP_ptr[0].Cdir_z += pEm->Timer1;
      pP_ptr[1].Cdir_z -= pEm->Timer1;
      pP_ptr[2].Cdir_z -= pEm->Timer1;
      pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
      pEm->Timer1 -= pEm->Timer2 * 2;
      if (!pEm->Timer1) {
        pEm->Timer0 = 0;
      }
      Em37_move(pEm, pEm->pSin_parts_ptr);
      pP_ptr = pEm->pSin_parts_ptr;
      X = pEm->Cdir_z + pP_ptr[0].Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;
      X &= 0xfff;
      if (X > 0x800 && X < 0x1000) {
        pP_ptr[0].Cdir_z -= pEm->Timer1;
        pP_ptr[1].Cdir_z += pEm->Timer1;
        pP_ptr[2].Cdir_z += pEm->Timer1;
        pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
      }
      break;
    case 6:
      pEm->Timer0 = 0;
      break;
    case 7:
      if (pEm->Timer0 < 10) {
        pP_ptr[0].Cdir_z -= pEm->Timer0 * 2;
        pP_ptr[1].Cdir_z += pEm->Timer0 * 2;
        pP_ptr[2].Cdir_z += pEm->Timer0 * 2;
        pP_ptr[3].Cdir_z += pEm->Timer0;
        Em37_move(pEm, pEm->pSin_parts_ptr);
      }
      if (pEm->Timer0 >= 8 && pEm->Timer0 < 175) {
        pEm->Pos_x += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_y += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_z += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
      }
      if (pEm->Timer0 > 165) {
        pP_ptr[0].Cdir_z += 4;
        pP_ptr[1].Cdir_z -= 4;
        pP_ptr[2].Cdir_z -= 4;
        pP_ptr[3].Cdir_z -= 2;
        Em37_move(pEm, pEm->pSin_parts_ptr);
      }
      if (pEm->Timer0 == 180) {
        pEm->Routine_2 = 8;
      }
      pEm->Timer0++;
      break;
    case 9:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x -= pEm->Timer0;
      pEm->Timer0 += 4;
      pEm->Cdir_z += 8;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        pEm->Routine_2 = 10;
        Snd_se_enem(EM37_SE_TENTACLE, pEm);
      }
  }
}

void Em37_mv0a_br(ENEMY_WORK *pEm) {
}

void Em37_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_x = Em37_mv08_tbl[EM37_FP(pEm)->No][0];
      pEm->Cdir_y = Em37_mv08_tbl[EM37_FP(pEm)->No][1];
      pEm->Cdir_z = Em37_mv08_tbl[EM37_FP(pEm)->No][2];
      EM37_FP(pEm)->Nemoto_no = 0;
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x800) {
        pEm->Routine_2 = 2;
        *(ulong *)&pEm->Move_no = ((EM37_FP(pEm)->No % 3 + EM37_MOT_SWAY) << 24) + 0x1f00;
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0xf) + 30;
      }
      break;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (--pEm->Timer0 == -1) {
        *(ulong *)&pEm->Move_no = ((((uchar)Rnd() % 3) + EM37_MOT_SWAY) << 24) + (((uchar)Rnd() % 90) << 16) + 0x3f00;
        pEm->Timer0 = (Rnd() & 0xf) + 60;
      }
      break;
    case 4:
      pEm->Routine_2 = 5;
      *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM37_MOT_WHIP) << 24) + 0x1f00;
    case 5:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 3;
        *(ulong *)&pEm->Move_no = (((uchar)Rnd() % 3 + EM37_MOT_SWAY) << 24) + 0x3f00;
        pEm->Timer0 = (Rnd() & 0xf) + 30;
      }
      break;
  }
}

void Em37_mv0b_br(ENEMY_WORK *pEm) {
}

void Em37_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  long X;
  long Ck;
  SVECTOR Sv0;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      X = (Rnd() & 3) * 4;
      pEm->Cdir_x = Em37_mv0b_tbl[EM37_FP(pEm)->No + X].vx;
      pEm->Cdir_y = Em37_mv0b_tbl[EM37_FP(pEm)->No + X].vy;
      pEm->Cdir_z = Em37_mv0b_tbl[EM37_FP(pEm)->No + X].vz;
      pEm->Timer1 = 64;
      pEm->Timer2 = 0;
      pEm->Timer0 = 0;
      EM37_FP(pEm)->Nemoto_no = 0;
      pEm->Routine_2 = 1;
      pP_ptr->Size_x = 0;
      pP_ptr->Be_flg |= PARTS_ON;
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
      EM36_FP(G.pEnemy[2])->Syoku_flg &= ~(1 << (EM37_FP(pEm)->No + 4));
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += pEm->Timer0;
      pEm->Timer0 += 8;
      if (pP_ptr->Size_x > 0xc00) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_BEND_DOWN, 0, 31, 0);
      }
      pEm->Cdir_z -= pEm->Timer1;
      pEm->Timer1 -= 4;
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += pEm->Timer0;
      pEm->Timer0 += 16;
      if (pP_ptr->Size_x > 0x1000) {
        pP_ptr->Size_x = 0x1000;
        pEm->Routine_2 = 3;
        Snd_se_enem(EM37_SE_STRETCH, pEm);
      }
    case 3:
      pEm->Cdir_z -= pEm->Timer1;
      if (pEm->Routine_2 == 3) {
        pEm->Timer1 -= 4;
      }
      Em37_trans(pEm, pEm->pSin_parts_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Sv0.vx = 1500;
      Sv0.vy = 0;
      Sv0.vz = 0;
      ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
      Sv0.vy += pP_ptr->Workm.t[1];
      Sv0.vz += pP_ptr->Workm.t[2];
      if (Sv0.vy > 0 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vy < -5000 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vz < -27000 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (Sv0.vz > -19800 && !pEm->Timer2) {
        pEm->Routine_2 = 4;
      }
      if (EM37_FP(pEm)->etc_flg & 2 && !G.Player.Damage_cnt) {
        Pl_life_down(15, LIFE_DOWN_NO_KILL);
        Ck = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
        G.Player.pEnemy_ptr = pEm;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        *(ulong *)&G.Player.Routine_0 = ((~Ck & 1) << 16) + 0x5000000;
        Rumble_pulse(3, 0);
        Rumble_set(5, 250, 0);
      }
      break;
    case 4:
      pEm->Timer1 = 64;
      pEm->Timer0 = 60;
      pEm->Routine_2 = 5;
      pEm->Timer2 = 1;
      Snd_se_enem(EM37_SE_STRIKE, pEm);
      EM37_FP(pEm)->Q_timer = 7;
      EM37_FP(pEm)->Ex_rtn = 1;
    case 5:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
        pEm->Timer0 = 8;
        EM37_FP(pEm)->Pos_x = pEm->Pos_x + 0x2000;
        EM37_FP(pEm)->Size_x = pP_ptr->Size_x;
      }
      pP_ptr[0].Cdir_z += pEm->Timer1;
      pP_ptr[1].Cdir_z -= pEm->Timer1;
      pP_ptr[2].Cdir_z -= pEm->Timer1;
      pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
      pEm->Timer1 -= pEm->Timer2 * 2;
      if (!pEm->Timer1) {
        pEm->Timer0 = 0;
      }
      Em37_move(pEm, pEm->pSin_parts_ptr);
      pP_ptr = pEm->pSin_parts_ptr;
      Ck = pEm->Cdir_z + pP_ptr[0].Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;
      Ck &= 0xfff;
      if (Ck > 0x800 && Ck < 0x1000) {
        pP_ptr[0].Cdir_z -= pEm->Timer1;
        pP_ptr[1].Cdir_z += pEm->Timer1;
        pP_ptr[2].Cdir_z += pEm->Timer1;
        pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
      }
      break;
    case 6:
      EM37_FP(pEm)->etc_flg |= 1;
      pP_ptr->Be_flg &= ~PARTS_SCALE;
      pP_ptr->Be_flg |= PARTS_WSCALE;
      pP_ptr[1].Be_flg &= ~PARTS_OYA_SCALE;
      Ck = EM37_FP(pEm)->Pos_x - pEm->Pos_x;
      pP_ptr->Size_x = ((Ck << 8) / 8192 * EM37_FP(pEm)->Size_x) >> 8;
      pEm->Timer0 = 0;
      break;
    case 7:
      if (pEm->Timer0 < 10) {
        pP_ptr[0].Cdir_z -= pEm->Timer0 * 2;
        pP_ptr[1].Cdir_z += pEm->Timer0 * 2;
        pP_ptr[2].Cdir_z += pEm->Timer0 * 2;
        pP_ptr[3].Cdir_z += pEm->Timer0;
        Em37_move(pEm, pEm->pSin_parts_ptr);
      }
      if (pEm->Timer0 >= 6 && pEm->Timer0 < 80) {
        pEm->Pos_x += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_y += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
        pEm->Pos_z += (Rnd() & 0xf) * (1 - (pEm->Timer0 & 1) * 2);
      }
      if (pEm->Timer0 > 80) {
        pP_ptr[0].Cdir_z += 4;
        pP_ptr[1].Cdir_z -= 4;
        pP_ptr[2].Cdir_z -= 4;
        pP_ptr[3].Cdir_z -= 2;
        Em37_move(pEm, pEm->pSin_parts_ptr);
      }
      if (pEm->Timer0 == 90) {
        pEm->Routine_2 = 8;
      }
      Ck = EM37_FP(pEm)->Pos_x - pEm->Pos_x;
      pP_ptr->Size_x = ((Ck << 8) / 8192 * EM37_FP(pEm)->Size_x) >> 8;
      pEm->Timer0++;
    case 8:
      pEm->Timer2 = 0;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
      Ck = EM37_FP(pEm)->Pos_x - pEm->Pos_x;
      pP_ptr->Size_x = ((Ck << 8) / 8192 * EM37_FP(pEm)->Size_x) >> 8;
      break;
    case 9:
      pEm->Cdir_z -= 1;
      pP_ptr->Size_x += 128;
      if (pP_ptr->Size_x > EM37_FP(pEm)->Size_x) {
        pP_ptr->Size_x = EM37_FP(pEm)->Size_x;
        pP_ptr->Be_flg |= PARTS_SCALE;
        pP_ptr->Be_flg &= ~PARTS_WSCALE;
        pP_ptr[1].Be_flg |= PARTS_OYA_SCALE;
        pEm->Routine_2 = 10;
        EM37_FP(pEm)->etc_flg &= ~1;
        Snd_se_enem(EM37_SE_TENTACLE, pEm);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      break;
    case 10:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x -= pEm->Timer0;
      pEm->Timer0 += 1;
      pEm->Cdir_z -= 1;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
      }
  }
}

void Em37_mv0c_br(ENEMY_WORK *pEm) {
}

void Em37_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_z = 64;
      pEm->Cdir_y = 0;
      pEm->Cdir_x = Em37_mv03_dir_tbl[EM37_FP(pEm)->No] - 0x400;
      EM36_FP(G.pEnemy[2])->Syoku_flg |= 1 << (EM37_FP(pEm)->No + 4);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x1000) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM37_MOT_CURL_DOWN, 0, 31, 0);
        pP_ptr->Size_x = 0x1000;
      }
      break;
    case 2:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pEm->Cdir_z += 8;
      break;
    case 3:
      pEm->Routine_2 = 4;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x -= 128;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
        EM36_FP(G.pEnemy[2])->Syoku_flg &= ~(1 << (EM37_FP(pEm)->No + 4));
      }
      pEm->Cdir_z -= 4;
  }
}

void Em37_mv0d_br(void) {
}

void Em37_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_z = Em37_mv0d_tbl[EM37_FP(pEm)->No][1];
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      pEm->Cdir_x = 0;
      EM36_FP(G.pEnemy[2])->Syoku_flg |= 1 << (EM37_FP(pEm)->No + 4);
      Snd_se_enem(EM37_SE_TENTACLE, pEm);
      pEm->Be_flg |= BE_OBA_SOFT;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0xdf4) {
        pEm->Routine_2 = 2;
        *(ulong *)&pEm->Move_no = (Em37_mv0d_tbl[EM37_FP(pEm)->No][0] << 24) + 0x1f00;
        pEm->Timer1 = 0;
      }
      pEm->Cdir_z -= 8;
      break;
    case 2:
      pP_ptr->Size_x += 64;
      if (pP_ptr->Size_x > 0x1000) {
        pEm->Routine_2 = 3;
        pP_ptr->Size_x = 0x1000;
      }
      pEm->Timer3 = 0;
    case 3:
      if (pEm->Move_cnt > 20) {
        pEm->Cdir_z += pEm->Timer1;
        pEm->Timer1 += 8;
        if (pEm->Cdir_z > 0) {
          pEm->Cdir_z = 0;
        }
      }
      if (pEm->Move_cnt > 25 && pEm->Move_cnt < 33 && (EM37_FP(pEm)->etc_flg & 4)) {
        if (!G.Player.Damage_cnt) {
          Pl_life_down(15, LIFE_DOWN_NO_KILL);
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM37_PL_KNOCKDOWN, 0, 0);
          Snd_se_enem(EM37_SE_HIT, pEm);
          pEm->Timer3 = 1;
          Rumble_pulse(3, 0);
          Rumble_set(10, 250, 0);
        }
        if (EM37_FP(pEm)->etc_flg & 4 && G.Player.Damage_cnt && !pEm->Timer3 && G.Player.Life >= 0) {
          Pl_life_down(10, LIFE_DOWN_NO_KILL);
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM37_PL_KNOCKDOWN_AGAIN, 0, 0);
          Snd_se_enem(EM37_SE_HIT, pEm);
          pEm->Timer3 = 1;
          Rumble_pulse(3, 0);
          Rumble_set(10, 250, 0);
        }
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      break;
    case 4:
      pEm->Routine_2 = 5;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 63, 0);
    case 5:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x -= 128;
      if (pP_ptr->Size_x < 0) {
        pP_ptr->Size_x = 0;
        SET_ROUTINE(pEm, RT_MOVE, EM37_MV_HIDDEN, 0, 0);
        EM36_FP(G.pEnemy[2])->Syoku_flg &= ~(1 << (EM37_FP(pEm)->No + 4));
        pEm->Be_flg &= ~BE_OBA_SOFT;
      }
  }
}

void Em37_mv0e_br(void) {
}

void Em37_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long T;

  pP_ptr = pEm->pSin_parts_ptr;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM37_MOT_STRAIGHT, 0, 0, 0);
      pEm->Routine_2 = 1;
      pP_ptr->Be_flg |= PARTS_ON;
      pEm->Cdir_z = 0;
      pEm->Cdir_y = 0;
      pEm->Cdir_x = 0;
      EM36_FP(G.pEnemy[2])->Syoku_flg |= 1 << (EM37_FP(pEm)->No + 4);
      pEm->Be_flg |= BE_NO_OBA;
      G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg |= BE_NO_OBA;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pP_ptr->Size_x += 256;
      if (pP_ptr->Size_x > 0x800) {
        pEm->Routine_2 = 2;
        *(ulong *)&pEm->Move_no = (((Rnd() & 3) + EM37_MOT_THRASH) << 24) + 0x1f00;
      }
      if (!(pEm->Move_cnt & 1)) {
        Sv.vx = 0x80 - (Rnd() & 0xff);
        Sv.vy = 0x80 - (Rnd() & 0xff);
        Sv.vz = 0x80 - (Rnd() & 0xff);
        Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) + 0x10, (Rnd() & 0xff) * 8 + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      break;
    case 2:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr->Size_x += 256;
      if (pP_ptr->Size_x > 0x1000) {
        pEm->Routine_2 = 3;
        *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM37_MOT_THRASH) << 24) + 0x1f00;
        EM37_FP(pEm)->Nemoto_no = 1;
        pEm->Timer0 = (Rnd() & 0x1f) + 100;
        pEm->Timer1 = 0;
        pEm->Timer2 = 3;
      }
      if (!(pEm->Move_cnt & 3)) {
        Sv.vx = 0x80 - (Rnd() & 0xff);
        Sv.vy = 0x80 - (Rnd() & 0xff);
        Sv.vz = 0x80 - (Rnd() & 0xff);
        Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) + 0x10, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM37_MOT_THRASH) << 24) + 0x1f00;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
        *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM37_MOT_THRASH_ON_GROUND) << 24) + 0x3f00;
        pEm->Timer2 = 3;
      }
      if (!(pEm->Move_cnt & 7)) {
        Sv.vx = 0x80 - (Rnd() & 0xff);
        Sv.vy = 0x80 - (Rnd() & 0xff);
        Sv.vz = 0x80 - (Rnd() & 0xff);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      break;
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      pEm->Pos_y += pEm->Timer0;
      pEm->Timer0 += 2;
      if (pEm->Timer0 > 60) {
        pEm->Timer0 += 30;
      } else {
        if (!(pEm->Move_cnt & 1)) {
          Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        if (!(pEm->Move_cnt & 7)) {
          Sv.vx = 0x80 - (Rnd() & 0xff);
          Sv.vy = 0x80 - (Rnd() & 0xff);
          Sv.vz = 0x80 - (Rnd() & 0xff);
          Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) + 0x10, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm,
                   &Sv);
        }
      }
      if (pEm->Pos_y >= -49) {
        pEm->Pos_y -= pEm->Timer0;
        T = pEm->Timer0;
        pEm->Timer0 = (short)-T >> 4;
        if (--pEm->Timer2 == -1) {
          pEm->Routine_2 = 5;
          pEm->Timer0 = 150;
        }
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr[1].Workm, 0);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
        Snd_se_enem(EM37_SE_LAND, pEm);
        Rumble_pulse(3, 0);
        Rumble_set(10, 250, 0);
      }
      break;
    case 5:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        *(ulong *)&pEm->Move_no = (((Rnd() & 1) + EM37_MOT_THRASH_ON_GROUND) << 24) + 0x3f00;
      }
      if (--pEm->Timer0 == -1) {
        *(ulong *)&pEm->Move_no = ((((Rnd() & 0xff) + (Rnd() & 0xff)) % 3 + EM37_MOT_SWAY) << 24) + 0x7f00;
        pEm->Routine_2 = 6;
      }
      if (!(pEm->Timer0 & 3)) {
        pP_ptr->Poly_rgb += 0xfffefeff;
        pP_ptr->Poly_rgba = Swap32(pP_ptr->Poly_rgb) | 0xff;
      }
      if (!(pEm->Move_cnt & 1)) {
        Sv.vx = 0x80 - (Rnd() & 0xff);
        Sv.vy = 0x80 - (Rnd() & 0xff);
        Sv.vz = 0x80 - (Rnd() & 0xff);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      break;
    case 6:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(128));
      pP_ptr->Size_x -= 6;
      pP_ptr->Size_y -= 32;
      pP_ptr->Size_z += 16;
      if ((pP_ptr->Poly_rgb & 0xff) != 0x20) {
        pP_ptr->Poly_rgb -= 1;
      }
      if (pP_ptr->Poly_rgb & 0xff00) {
        pP_ptr->Poly_rgb -= 0x100;
      }
      if ((pP_ptr->Poly_rgb & 0xff0000) != 0x300000) {
        pP_ptr->Poly_rgb -= 0x10000;
      }
      pP_ptr->Poly_rgba = Swap32(pP_ptr->Poly_rgb) | 0xff;
      if (pEm->Hokan_flg == 64) {
        pEm->Routine_2 = 7;
      }
      break;
    case 7:
      break;
  }
}

void Em37_mv0f_br(void) {
}

void Em37_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP = pEm->pSin_parts_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_MOT_HANG_WRITHE, 0, 0, 0);
      pEm->Be_flg |= BE_NO_OBA;
      pEm->Cdir_z = 0;
      pEm->Cdir_y = 0;
      pEm->Cdir_x = 0;
      G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg |= BE_NO_OBA;
      pP->Size_x = 0x1000;
      if (pEm->Sce_free0 & EM37_CUE_APPEAR) {
        pEm->Routine_2 = 1;
      }
      break;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM37_MV_APPEAR, 0, 0);
      EM37_FP(pEm)->Nemoto_no = 0;
      pP->Size_x = 0;
      pEm->Be_flg &= ~BE_NO_OBA;
      G.pEnemy[EM37_FP(pEm)->No + 7]->Be_flg &= ~BE_NO_OBA;
      break;
  }
}

void Em37_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em37_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em37_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em37_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em37_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em37_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em37_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em37_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em37_sce[pEm->Routine_1])();
}

void Em37_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em37_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Pldamege_Em137(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em37_tbl[pEm->Routine_1])();
}

void Em37_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  MATRIX M;
  SVECTOR Sv0;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(((pEm->Routine_1 & 1) + 1) << 16 | 0x4000001, &pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      Sv0.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z);
      Sv0.vx = 0;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = 800;
      Sv0.vy = 0;
      ApplyMatrixSV(&M, &Sv0, (SVECTOR *)&pEm->Spd_x);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(8));
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
  }
}

void Em37_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_PLMOT_KNOCK_BACK, 6, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 800;
      pEm->Spd_z = 0;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Be_flg |= BE_NO_OBA;
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), &pEm->Pos_x);
      pEm->Timer2 = 5;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
    case 2:
      pEm->Pos_x -= 100;
      if (pEm->Timer2) {
        pEm->Timer2--;
      }
      if (pEm->Sca_info & 1 && !pEm->Timer2) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM37_PLMOT_FALL_FORWARD, 0, 3, 0);
        pEm->Spd_x = 0;
        Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
        Snd_se_stad(SE_BIT(SE_ROOM, 41, SE_3D), &pEm->Pos_x);
        Rumble_pulse(3, 0);
        Rumble_set(6, 0xfa, 0);
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, EM37_PLMOT_PUSH_UP, 0, 3, 0);
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, 6, 0, 7, 0);
        pEm->Routine_2 = 5;
        pEm->Neck_flg = 0;
        pEm->Be_flg &= ~BE_NO_OBA;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        G.Status_flg &= ~STAT_STATUS_LOCK;
      }
      break;
    case 5:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
  }
  Add_speedXZ(pEm, 0x800);
}

void Em37_pldm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  MATRIX M;
  SVECTOR Sv0;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_PLMOT_KNOCKED_DOWN_FORWARD, 7, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      Sv0.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z);
      Sv0.vx = 0;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = 600;
      Sv0.vy = 0;
      ApplyMatrixSV(&M, &Sv0, (SVECTOR *)&pEm->Spd_x);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_MOTION(pEm, EM37_PLMOT_LIE_FACE_DOWN, 0, 3, 0);
        pEm->Routine_2 = 2;
        pEm->Timer0 = 15;
      }
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (--pEm->Timer0 == -1) {
        SET_MOTION(pEm, EM37_PLMOT_PUSH_UP, 0, 3, 0);
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, 6, 0, 7, 0);
        pEm->Routine_2 = 4;
        pEm->Neck_flg = 0;
        pEm->Be_flg &= ~BE_NO_OBA;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        G.Status_flg &= ~STAT_STATUS_LOCK;
      }
      break;
    case 4:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
  }
}

void Em37_pldm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  MATRIX M;
  SVECTOR Sv0;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM37_PLMOT_HIT_ON_GROUND, 0, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      Sv0.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z);
      Sv0.vx = 0;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = 600;
      Sv0.vy = 0;
      ApplyMatrixSV(&M, &Sv0, (SVECTOR *)&pEm->Spd_x);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_MOTION(pEm, EM37_PLMOT_LIE_FACE_DOWN, 0, 3, 0);
        pEm->Routine_2 = 2;
        pEm->Timer0 = 15;
      }
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
      if (pEm->Move_cnt == 3 || pEm->Move_cnt == 11) {
        Snd_se_walk(2, 0, pEm);
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (--pEm->Timer0 == -1) {
        SET_MOTION(pEm, EM37_PLMOT_PUSH_UP, 0, 3, 0);
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, 6, 0, 7, 0);
        pEm->Routine_2 = 4;
        pEm->Neck_flg = 0;
        pEm->Be_flg &= ~BE_NO_OBA;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        G.Status_flg &= ~STAT_STATUS_LOCK;
      }
      break;
    case 4:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
  }
}

void Pldie_Em137(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldie_Em37_tbl[pEm->Routine_1])();
}

void Em37_trans(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[1].M, &pP_ptr[1].Workm);
  CompM(&pP_ptr[1].Workm, (MATRIX *)pP_ptr[2].M, &pP_ptr[2].Workm);
  CompM(&pP_ptr[2].Workm, (MATRIX *)pP_ptr[3].M, &pP_ptr[3].Workm);
}

void Em37_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  RotMatrix((SVECTOR *)&pP_ptr[1].Cdir_x, (MATRIX *)pP_ptr[1].M);
  RotMatrix((SVECTOR *)&pP_ptr[2].Cdir_x, (MATRIX *)pP_ptr[2].M);
  RotMatrix((SVECTOR *)&pP_ptr[3].Cdir_x, (MATRIX *)pP_ptr[3].M);
}

ulong G5s_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh0_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh1_head, Mem_top);
  return Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh2_head, Mem_top);
}

void G5s_Jh_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  long i, n;

  pP_ptr = pEm->pSin_parts_ptr;
  MulJh(pEm, pP_ptr, G5s_jh0_head);
  MulJh(pEm, pP_ptr, G5s_jh1_head);
  MulJh(pEm, pP_ptr, G5s_jh2_head);
  if (Geom.unk_1e4) {
    if (++Geom.unk_1e4 == 8) {
      Geom.unk_1e4 = 0;
    }
    n = ((short *)((ulong *)pP_ptr->pModel)[1])[7];
    for (i = 0; i < n; i++) {
    }
  }
  Jh_sort(pEm, pP_ptr);
}

void Goto00_x(ENEMY_WORK *pEm, long Vec_y, long Vec_z, short Add_dir) {
  short Dir;
  ushort Sa;

  Dir = Direction_ck((short)pEm->Pos_y, (short)-pEm->Pos_z, (short)Vec_y, (short)-Vec_z);
  Sa = (Add_dir + (Dir - pEm->Cdir_x)) & 0xfff;
  if (Sa < Add_dir * 2) {
    pEm->Cdir_x = Dir;
  } else {
    pEm->Cdir_x -= Add_dir;
    if (Sa <= 0x800) {
      pEm->Cdir_x += Add_dir << 1;
    }
  }
}

void Em37_ob_at(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  PARTS_W *pP, *pP1;

  pP = pEm->pSin_parts_ptr;
  pP1 = &pP[1];
  pEm->Atd[0].X = pP1->Workm.t[0];
  pEm->Atd[0].Y = pP1->Workm.t[1];
  pEm->Atd[0].Z = pP1->Workm.t[2];
  pEm->Atd[1].X = pP->Workm.t[0];
  pEm->Atd[1].Y = pP->Workm.t[1];
  pEm->Atd[1].Z = pP->Workm.t[2];
  Sv.vx = pEm->Atd[1].X - pEm->Atd[0].X;
  Sv.vy = pEm->Atd[1].Y - pEm->Atd[0].Y;
  Sv.vz = pEm->Atd[1].Z - pEm->Atd[0].Z;
  pEm->Atd[2].X = pEm->Atd[0].X + (Sv.vx >> 2);
  pEm->Atd[2].Y = pEm->Atd[0].Y + (Sv.vy >> 2);
  pEm->Atd[2].Z = pEm->Atd[0].Z + (Sv.vz >> 2);
  pEm->Atd[3].X = pEm->Atd[0].X + (Sv.vx >> 1);
  pEm->Atd[3].Y = pEm->Atd[0].Y + (Sv.vy >> 1);
  pEm->Atd[3].Z = pEm->Atd[0].Z + (Sv.vz >> 1);
  pEm->At_em_no = 255;
  EM37_FP(pEm)->etc_flg &= ~6;
  EM37_FP(pEm)->etc_flg |= Oba_ck_hit((ENEMY_WORK *)&G.Player, pEm) << 1;
}

void Em37_ob_at1(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  ENEMY_WORK *pO;

  PARTS_W *pP, *pT;
  long i;

  i = EM37_FP(pEm)->No - 1;
  pO = G.pEnemy[i];
  pP = pO->pSin_parts_ptr;
  pT = &pP[3];
  pEm->Atd[0].X = pT->Workm.t[0];
  pEm->Atd[0].Y = pT->Workm.t[1];
  pEm->Atd[0].Z = pT->Workm.t[2];
  pT = &pP[2];
  pEm->Atd[1].X = pT->Workm.t[0];
  pEm->Atd[1].Y = pT->Workm.t[1];
  pEm->Atd[1].Z = pT->Workm.t[2];
  pT = &pP[1];
  pEm->Atd[2].X = pT->Workm.t[0];
  pEm->Atd[2].Y = pT->Workm.t[1];
  pEm->Atd[2].Z = pT->Workm.t[2];
  Sv.vx = pEm->Atd[1].X - pEm->Atd[2].X;
  Sv.vy = pEm->Atd[1].Y - pEm->Atd[2].Y;
  Sv.vz = pEm->Atd[1].Z - pEm->Atd[2].Z;
  pEm->Atd[3].X = pEm->Atd[2].X + (Sv.vx >> 1);
  pEm->Atd[3].Y = pEm->Atd[2].Y + (Sv.vy >> 1);
  pEm->Atd[3].Z = pEm->Atd[2].Z + (Sv.vz >> 1);
  pEm->At_em_no = 255;
  EM37_FP(pO)->etc_flg &= ~6;
  EM37_FP(pO)->etc_flg |= Oba_ck_hit(pEm, (ENEMY_WORK *)&G.Player) * 6;
}

ENEMY_WORK *EM37_Set_enemy_work(ulong Id, ENEMY_WORK *pMoto) {
  long i;
  ENEMY_WORK *pEm;
  ENEMY_WORK **ppEm;
  GLOBAL *pG;
  ulong Mem_top;
  short *pd;
  short *ps;
  short *d;
  short *s;
  long m;
  long n;

  pG = &G;
  i = 32;
  ppEm = &pG->pEnemy[2];
  while ((*ppEm)->Be_flg & BE_ACTIVE) {
    ppEm++;
    if (--i == 0) {
      break;
    }
  }
  if (ppEm >= pG->ppEnemy_end) {
    pG->ppEnemy_end = ppEm + 1;
  }
  Mem_top = (ulong)pG->pFree_work;
  *ppEm = (ENEMY_WORK *)Mem_top;
  pG->Enemy_num++;
  pEm = (ENEMY_WORK *)Mem_top;
  pEm->pSa_dat = pMoto->pSa_dat;
  pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
  pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
  pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
  pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
  pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
  pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
  pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
  pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
  pEm->Gw.pTmd = pMoto->Gw.pTmd;
  pEm->Poly_rgb = 0x808080;
  pEm->Gw.Poly_rgba = 0x808080ff;
  pEm->Model_type = pMoto->Model_type;
  pEm->Clut = pMoto->Clut;
  pEm->Tpage = pMoto->Tpage;
  pEm->Gw.pTmd2 = pEm->Gw.pTmd + 0x1c;
  pEm->Id = pMoto->Id;
  pEm->Type = pMoto->Type;
  pEm->nFloor = pMoto->nFloor;
  pEm->Ground = pMoto->Ground;
  pEm->pTbefore_func = pMoto->pTbefore_func;
  pEm->pTafter_func = pMoto->pTafter_func;
  pEm->Sc_id = pMoto->Sc_id;
  pEm->Atd[0] = pMoto->Atd[0];
  pEm->Atd[1] = pMoto->Atd[1];
  pEm->Atd[2] = pMoto->Atd[2];
  pEm->Super_matrix = pMoto->Super_matrix;
  pEm->Super_vector = pMoto->Super_vector;
  pEm->pSuper = pMoto->pSuper;
  pEm->Old_x = pMoto->Old_x;
  pEm->Old_y = pMoto->Old_y;
  pEm->Old_z = pMoto->Old_z;
  pEm->Size = pMoto->Size;
  pEm->Em_set_flg = pMoto->Em_set_flg;
  pEm->nOba = pMoto->nOba;
  Mem_top = Model_copy(pMoto, pEm, Mem_top + 0x300);
  pEm->Pos_x = pMoto->Pos_x;
  pEm->Pos_y = pMoto->Pos_y;
  pEm->Pos_z = pMoto->Pos_z;
  pEm->Cdir_x = 0;
  pEm->Cdir_y = 0;
  pEm->Cdir_z = 0;
  pd = pEm->M[0];
  m = 2;
  ps = Ident_rot[0];
  for (; m != -1; m--) {
    d = pd;
    n = 2;
    s = ps;
    for (; n != -1; n--) {
      *d++ = *s++;
    }
    pd += 3;
    ps += 3;
  }
  pEm->Be_flg = 1;
  pEm->Work_no = i;
  SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Damage_cnt = 0;
  pEm->Status_flg = 0;
  pEm->In_screen = 0;
  pEm->Sce_flg = 0;
  pEm->Spl_flg = 0;
  pEm->Parts0_pos_y = 0x1000;
  pEm->Sce_free0 = 0;
  pEm->Sce_free1 = 0;
  pEm->Sce_free2 = 0;
  pEm->Sce_free3 = 0;
  pEm->Timer0 = 0;
  pEm->Timer1 = 0;
  pEm->Root_ck_cnt = pG->Enemy_num & 7;
  pEm->pTbefore_func = 0;
  pEm->pTafter_func = 0;
  pEm->pOn_om = 0;
  pG->pFree_work = (uchar *)PartsWork_set(pEm, Mem_top);
  return pEm;
}

void Em37_hari_quake(ENEMY_WORK *pEm) {
  EM36_FP(G.pEnemy[2])->Q0_t &= ~(2 << EM37_FP(pEm)->No);
  if (EM37_FP(pEm)->Q_timer) {
    EM37_FP(pEm)->Q_timer--;
    EM36_FP(G.pEnemy[2])->Q0_t |= 2 << EM37_FP(pEm)->No;
    Rumble_set(3, 0x82, 0);
    Rumble_ramp(25, 0x82, 0, 3);
  }
}

void Em37_ex_move(ENEMY_WORK *pEm) {
  switch (EM37_FP(pEm)->Ex_rtn) {
    case 0:
      break;
    case 1:
      pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg & ~PARTS_HIDE) | 0x40;
      EM37_FP(pEm)->Ex_rtn = 2;
      EM37_FP(pEm)->Ex_timer = 150;
    case 2:
      if (--EM37_FP(pEm)->Ex_timer == 0xffff) {
        EM37_FP(pEm)->Ex_rtn = 3;
      }
      break;
    case 3:
      pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg | PARTS_HIDE) & ~0x40;
      EM37_FP(pEm)->Ex_rtn = 0;
      break;
  }
}
