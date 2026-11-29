#include "common/common.h"
#include "block31/em36.h"
#include "block32/em37.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em36_routine_0[8])() = {
  Em36_Init, Em36_Move, Em36_Damage, Em36_Die, Em36_Scenario, 0, 0, Em36_Dead,
};
uchar Em36_Me3_0[12] = {9, 3, 4, 122, 123, 133, 150, 194, 201, 205, 0, 0};
uchar Em36_Me4_0[4] = {2, 218, 219, 0};
uchar Em36_Me3_1[12] = {8, 0, 1, 2, 59, 60, 97, 189, 190, 0, 0, 0};
uchar Em36_Me4_1[8] = {4, 39, 53, 91, 92, 0, 0, 0};
MEDAMA Em36_Me[2] = {
  {0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_0, Em36_Me4_0, 2, 8, -8, 8, -8},
  {0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_1, Em36_Me4_1, 2, 8, -8, 8, -8},
};
void (*Em36_Move_type[1])() = {
  Em36_Move_type00,
};
void (*Em36_mv_br_type00[5])() = {
  Em36_mv00_br, Em36_mv01_br, Em36_mv02_br, Em36_mv03_br, Em36_mv04_br,
};
void (*Em36_mv_type00[5])() = {
  Em36_mv00, Em36_mv01, Em36_mv02, Em36_mv03, Em36_mv04,
};
ulong Em36_em37_rtn_tbl[8][2] = {
  {0x00000301, 0x00000301},
  {0x00000D01, 0x00000D01},
  {0x00000301, 0x00000301},
  {0x00000D01, 0x00000301},
  {0x00000D01, 0x00000301},
  {0x00000D01, 0x00000D01},
  {0x00000D01, 0x00000D01},
  {0x00000301, 0x00000D01},
};
uchar Em36_Dm_cnt[20] = {5, 5, 5, 5, 14, 20, 14, 20, 14, 14, 14, 5, 5, 20, 1, 1, 20, 1, 0, 0};
SVECTOR Em36_die00_pos[4] = {
  {1903, -1046, -2310, 0},
  {1703, -2646, -750, 0},
  {2393, -546, 1410, 0},
  {1443, -2266, 1410, 0},
};
void (*Pldamage_Em36_tbl[1])() = {
  Em36_pldm00,
};
void (*Pldie_Em36_tbl[1])() = {
  Em36_pldie00,
};
JH_TBL G5a_jh0_tbl[186] = {
  {43, 4096},
  {44, 4096},
  {161, 4096},
  {183, 4096},
  {157, 4096},
  {158, 4096},
  {159, 4096},
  {180, 4096},
  {178, 4096},
  {179, 4096},
  {177, 4096},
  {176, 4096},
  {175, 4096},
  {122, 4096},
  {123, 4096},
  {124, 4096},
  {181, 4096},
  {125, 4096},
  {182, 4096},
  {142, 4096},
  {141, 4096},
  {140, 4096},
  {191, 4096},
  {187, 4096},
  {186, 4096},
  {189, 4096},
  {190, 4096},
  {188, 4096},
  {184, 4096},
  {185, 4096},
  {121, 3414},
  {156, 3414},
  {42, 3414},
  {174, 3414},
  {139, 3414},
  {120, 2730},
  {155, 2730},
  {41, 2730},
  {173, 2730},
  {138, 2730},
  {85, 2048},
  {119, 2048},
  {154, 2048},
  {40, 2048},
  {172, 2048},
  {137, 2048},
  {103, 2048},
  {84, 1366},
  {118, 1366},
  {153, 1366},
  {39, 1366},
  {171, 1366},
  {136, 1366},
  {102, 1366},
  {196, 1026},
  {195, 1026},
  {194, 1026},
  {83, 682},
  {117, 682},
  {152, 682},
  {38, 682},
  {170, 682},
  {135, 682},
  {101, 682},
  {0, 0},
  {1, 0},
  {2, 0},
  {3, 0},
  {4, 0},
  {5, 0},
  {6, 0},
  {7, 0},
  {8, 0},
  {9, 0},
  {10, 0},
  {11, 0},
  {12, 0},
  {13, 0},
  {14, 0},
  {15, 0},
  {16, 0},
  {17, 0},
  {18, 0},
  {19, 0},
  {20, 0},
  {21, 0},
  {22, 0},
  {23, 0},
  {24, 0},
  {25, 0},
  {26, 0},
  {27, 0},
  {28, 0},
  {29, 0},
  {30, 0},
  {31, 0},
  {32, 0},
  {33, 0},
  {34, 0},
  {35, 0},
  {36, 0},
  {37, 0},
  {45, 0},
  {46, 0},
  {47, 0},
  {48, 0},
  {49, 0},
  {50, 0},
  {51, 0},
  {52, 0},
  {53, 0},
  {54, 0},
  {55, 0},
  {56, 0},
  {57, 0},
  {58, 0},
  {59, 0},
  {60, 0},
  {61, 0},
  {62, 0},
  {63, 0},
  {64, 0},
  {65, 0},
  {66, 0},
  {67, 0},
  {68, 0},
  {69, 0},
  {70, 0},
  {71, 0},
  {72, 0},
  {73, 0},
  {74, 0},
  {75, 0},
  {76, 0},
  {77, 0},
  {78, 0},
  {79, 0},
  {80, 0},
  {81, 0},
  {82, 0},
  {92, 0},
  {93, 0},
  {94, 0},
  {95, 0},
  {96, 0},
  {97, 0},
  {98, 0},
  {99, 0},
  {100, 0},
  {109, 0},
  {110, 0},
  {111, 0},
  {112, 0},
  {113, 0},
  {114, 0},
  {115, 0},
  {116, 0},
  {126, 0},
  {127, 0},
  {128, 0},
  {129, 0},
  {130, 0},
  {131, 0},
  {132, 0},
  {133, 0},
  {134, 0},
  {143, 0},
  {144, 0},
  {145, 0},
  {146, 0},
  {147, 0},
  {148, 0},
  {149, 0},
  {150, 0},
  {151, 0},
  {160, 0},
  {162, 0},
  {163, 0},
  {164, 0},
  {165, 0},
  {166, 0},
  {167, 0},
  {168, 0},
  {169, 0},
  {197, 0},
  {198, 0},
};
JH_HEAD G5a_jh0_head[1] = {
  {1, 0, 186, 0, 0, 0, 0, {-2146, -807, 0, 0}, 0, 0, 0, 0, {0, 0, 0, 0}, G5a_jh0_tbl},
};
JH_TBL G5a_jh1_tbl[13] = {
  {86, 0},
  {87, 0},
  {88, 0},
  {89, 0},
  {90, 0},
  {91, 0},
  {104, 0},
  {105, 0},
  {106, 0},
  {107, 0},
  {108, 0},
  {193, 0},
  {192, 0},
};
JH_HEAD G5a_jh1_head[1] = {
  {1, 3, 13, 0, 0, 0, 0, {-2146, -807, 0, 0}, 0, 0, 0, 0, {-800, -500, 0, 0}, G5a_jh1_tbl},
};
char Em36_iki[64] = {
  12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96, 97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85,
  83, 80, 78, 75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7, 0, -6, -15, -11, -26, -30, -32, -34, -35,
  -35, -34, -31, -25, -20, -10, 0
};
void (*Em37_K_tbl[6])(ENEMY_WORK *pEm, PARTS_W *pP_ptr) = {
  Em37_K_mv00, Em37_K_mv01, Em37_K_mv02, Em37_K_mv03, Em37_K_mv04, Em37_K_mv05,
};
short Em37_K_mv03_tbl[116] = {
  -15, -30, -50, -70, -60, -30, 0, 31, 64, 99, 136, 175, 215, 257, 301, 341, 384, 414, 440, 460, 467, 473, 478, 482,
  478, 490, 483, 497, 488, 503, 492, 506, 493, 508, 493, 509, 494, 511, 496, 512, 497, 511, 497, 511, 496, 510, 495,
  510, 495, 509, 494, 508, 493, 507, 492, 506, 491, 505, 490, 504, 489, 503, 488, 502, 487, 500, 485, 473, 461, 449,
  437, 425, 410, 400, 390, 380, 370, 358, 344, 330, 315, 300, 285, 270, 256, 240, 222, 202, 183, 168, 150, 135, 110, 95,
  80, 65, 50, 38, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
short Em36_pos_y = 0;

void Em136(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  short Neck;
  PARTS_W *pP_ptr;
  ENEMY_WORK *pPl;

  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (EM36_FP(pEm)->Etc_flg & EM36_ETC_DM_DECAY && --EM36_FP(pEm)->Dm_timer0 == 0xff) {
      if (EM36_FP(pEm)->Dm_cnt) {
        EM36_FP(pEm)->Dm_cnt--;
      }
      EM36_FP(pEm)->Dm_timer0 = 15;
      if (!EM36_FP(pEm)->Dm_cnt) {
        EM36_FP(pEm)->Etc_flg &= ~EM36_ETC_DM_DECAY;
      }
    }
    (*Em36_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (EM36_FP(pEm)->Kuchi_at_timer) {
      EM36_FP(pEm)->Kuchi_at_timer--;
    }
    if (!(EM36_FP(pEm)->Etc_flg & EM36_ETC_EYES_STILL)) {
      if (!(pEm->Move_cnt & 0xf)) {
        Em36_core_set_dest(0, 7 - (uchar)(Rnd() % 15), 7 - (uchar)(Rnd() % 15));
      }
      if ((pEm->Move_cnt & 0xf) == 7) {
        Em36_core_set_dest(1, 7 - (uchar)(Rnd() % 15), 7 - (uchar)(Rnd() % 15));
      }
    }
    Em36_core_me_mv(pEm, 0);
    Em36_core_me_mv(pEm, 1);
    Em36_mv_quake(pEm);
    Em36_die_wait(pEm);
    Em_seq_sound(pEm);
    Em37_K(pEm, &pEm->pSin_parts_ptr[2]);
    pPl = (ENEMY_WORK *)&G.Player;
    Neck = 0;
    pEm->pEnemy_ptr = (ENEMY_WORK *)pPl;
    Rot_neck_em_n(pEm, pEm->Cdir_y, &Neck);
    Neck &= 0xfff;
    if (Neck > 0x800) {
      Neck -= 0xfff;
    }
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->Cdir_y += Neck;
    RotMatrix(&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= Neck;
    Oba_set_ofs(pEm, (VECTOR *)&pEm->Pos_x);
    pEm->At_em_no = 0xff;
    Oba_ck_hit((ENEMY_WORK *)pPl->Free[1], pEm);
  }
}

void Em36_after(ENEMY_WORK *pEm) {
  G5a_Jh_move(pEm);
}

void Em36_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pS;
  ulong Rgb;
  SVECTOR Sv;
  MATRIX M;

  SET_ROUTINE(pEm, RT_MOVE, EM36_MV_IDLE, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = 600;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = 400;
  }
  pEm->D_life_u = -126;
  pEm->D_life_c = -126;
  pEm->D_life_d = -126;
  pEm->Cdir_y = 0;
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pEm->Neck_flg = NECK_OFF;
  pEm->Neck_no = 1;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->Add_dir_y = 8;
  NECK_FP(pP_ptr)->Add_dir_z = 8;
  NECK_FP(pP_ptr)->L_rot_y = 212;
  NECK_FP(pP_ptr)->L_rot_z = 212;
  pEm->L_pl = 30000;
  EM36_FP(pEm)->R0 = 0;
  EM36_FP(pEm)->R1 = 0;
  EM36_FP(pEm)->R2 = 0;
  EM36_FP(pEm)->T0 = 0;
  EM36_FP(pEm)->T1 = 0;
  EM36_FP(pEm)->Q0_t = 0;
  EM36_FP(pEm)->Q1_t = 0;
  EM36_FP(pEm)->Q_timer = 0;
  EM36_FP(pEm)->Syoku_flg = 0;
  EM36_FP(pEm)->Kuchi_at_timer = 0;
  Em36_Me[0].Tate = 0;
  Em36_Me[0].Yoko = 0;
  Em36_Me[0].Tate_d = 0;
  Em36_Me[0].Yoko_d = 0;
  Em36_Me[0].Tate_mv = 0;
  Em36_Me[0].Yoko_mv = 0;
  Em36_Me[0].Tate_a = 0;
  Em36_Me[0].Yoko_a = 0;
  Em36_Me[1].Tate = 0;
  Em36_Me[1].Yoko = 0;
  Em36_Me[1].Tate_d = 0;
  Em36_Me[1].Yoko_d = 0;
  Em36_Me[1].Tate_mv = 0;
  Em36_Me[1].Yoko_mv = 0;
  Em36_Me[1].Tate_a = 0;
  Em36_Me[1].Yoko_a = 0;
  pEm->Be_flg |= BE_NO_SCA;
  pEm->nOba = 2;
  pEm->Atd[0].Ofs_x = -2000;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 6000;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 6000;
  pEm->Atd[0].W = 6000;
  pEm->Atd[0].D = 6000;
  pEm->Atd[1].Ofs_x = 2200;
  pEm->Atd[1].Ofs_y = -1500;
  pEm->Atd[1].Ofs_z = 0;
  pEm->Atd[1].At_w = 1300;
  pEm->Atd[1].At_h = 1500;
  pEm->Atd[1].At_d = 1300;
  pEm->Atd[1].W = 1300;
  pEm->Atd[1].D = 1300;
  pEm->Be_flg |= BE_NO_OBA;
  pEm->Eff_at_r = 5700;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  SET_MOTION(pEm, EM36_MOT_IDLE, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em136;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em136;
  pEm->Be_flg |= BE_NO_PUSH;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0xfa00fa0, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  pEm->pSin_parts_ptr->Be_flg |= PARTS_HIDE;
  if (!G.pEnemy[3]->Pos_y) {
    G.pFree_work = (uchar *)G5a_Jh_init(pEm, (ulong)G.pFree_work);
  }
  Rgb = 0x808080ff;
  pEm->pTafter_func = Em36_after;
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr->Poly_rgba = Rgb;
  pEm->pSin_parts_ptr[1].Poly_rgba = Rgb;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->Poly_rgba = Rgb;
  pS = pEm->pSin_parts_ptr;
  pP_ptr->Be_flg = 1;
  pP_ptr->Pos_x = 1800;
  pP_ptr->Pos_y = 4500;
  pP_ptr->Pos_z = 0;
  pP_ptr->pSuper = &pS->Workm;
  pP_ptr->pOya_parts = (ulong *)pS;
  pP_ptr = &pEm->pSin_parts_ptr[3];
  pP_ptr->Poly_rgba = Rgb;
  pS = pEm->pSin_parts_ptr;
  pP_ptr->Be_flg = 1;
  pP_ptr->Pos_x = 800;
  pP_ptr->Pos_y = 500;
  pP_ptr->Pos_z = 0;
  pP_ptr->pSuper = &pS->Workm;
  pP_ptr->pOya_parts = (ulong *)pS;
  pP_ptr = &pEm->pSin_parts_ptr[4];
  pP_ptr->Poly_rgba = Rgb;
  pS = &pEm->pSin_parts_ptr[2];
  pP_ptr->Be_flg = 1;
  pP_ptr->Pos_x = 1698;
  pP_ptr->Pos_y = -1398;
  pP_ptr->Pos_z = 0;
  pP_ptr->pSuper = &pS->Workm;
  pP_ptr->pOya_parts = (ulong *)pS;
  pP_ptr = &pEm->pSin_parts_ptr[5];
  pP_ptr->Poly_rgba = Rgb;
  pP_ptr->Be_flg = 1;
  pP_ptr->Pos_x = 1432;
  pP_ptr->Pos_y = -2691;
  pP_ptr->pSuper = &pS->Workm;
  pP_ptr->pOya_parts = (ulong *)pS;
  pP_ptr->Pos_z = 1023;
  pP_ptr = &pEm->pSin_parts_ptr[6];
  pP_ptr->Poly_rgba = Rgb;
  pP_ptr->Be_flg = 1;
  pP_ptr->Pos_x = 1430;
  pP_ptr->Pos_y = -2284;
  pP_ptr->pSuper = &pS->Workm;
  pP_ptr->pOya_parts = (ulong *)pS;
  pP_ptr->Pos_z = -2078;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  KUCHI_SA(pP_ptr, 3) = 0;
  KUCHI_SA(pP_ptr, 4) = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pEm->Routine_1 = EM36_MV_APPEAR;
}

void Em36_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em36_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em36_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if ((EM36_FP(pEm)->Etc_flg & (EM36_ETC_BUSY | EM36_ETC_DIE_PENDING)) == EM36_ETC_DIE_PENDING) {
    SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
    return;
  }
  (*Em36_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em36_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em36_mv00_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Ck;

  LL = pEm->L_pl;
  Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
  if (pEm->Pos_x > 9000 && LL < 6000 && !Ck && !G.Player.Damage_cnt && G.Player.Life <= 0 &&
      !(EM36_FP(pEm)->Etc_flg & EM36_ETC_DIE_PENDING)) {
    SET_ROUTINE(pEm, RT_MOVE, EM36_MV_KILL, 0, 0);
    Pl_life_down(500, LIFE_DOWN_CAN_KILL);
    G.Player.Damage_cnt |= DAMAGE_LOCK;
    EM36_FP(pEm)->R0 = 4;
    EM36_FP(pEm)->R1 = 0;
    G.System_flg |= SYS_EM_KILL;
  }
}

void Em36_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;
  ulong j;
  uchar Ok_no[4];
  uchar Ok_num;
  ulong No;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_IDLE, 0, 31, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = (Rnd() & 0x1f) + 120;
      pEm->Timer3 = 0;
      if (pEm->Pos_x < 8000 || pEm->L_pl > 11000) {
        for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
          if (!(EM36_FP(pEm)->Syoku_flg >> j & 1) && !(EM36_FP(pEm)->Syoku_flg >> (j + 4) & 1)) {
            Ok_no[Ok_num] = j;
            Ok_num++;
          }
        }
        if (Ok_num == 4) {
          SET_ROUTINE(pEm, RT_MOVE, EM36_MV_ADVANCE, 0, 0);
          break;
        }
        pEm->Timer3 = 1;
        pEm->Timer0 = 10;
      }
      pEm->Timer2 = (Rnd() & 0xff) >> (Rnd() & 3) & 7;
      if (pEm->L_pl < 7000) {
        pEm->Timer2 = 0;
      }
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        if (Rnd() & 3) {
          Snd_se_enem(EM36_SE_GROWL_A, pEm);
        }
      }
      if (!(pEm->Timer0 & 0xf) && !(pEm->Timer3 & 1)) {
        for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
          if (!(EM36_FP(pEm)->Syoku_flg >> j & 1) && !(EM36_FP(pEm)->Syoku_flg >> (j + 4) & 1)) {
            Ok_no[Ok_num] = j;
            Ok_num++;
          }
        }
        if (Ok_num) {
          if (pEm->L_pl < 7000) {
            pEm->Timer2 = 0;
          }
          No = Ok_no[(uchar)Rnd() % Ok_num];
          Em36_set_em37_1set(No, Em36_em37_rtn_tbl[pEm->Timer2][(Rnd() & 0xff) >> (Rnd() & 3) & 1]);
        }
      }
      if (pEm->Timer0) {
        pEm->Timer0--;
        if (pEm->Timer0) {
          break;
        }
      }
      pEm->Timer3 |= 1;
      for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
        if (!(EM36_FP(pEm)->Syoku_flg >> j & 1) && (EM36_FP(pEm)->Syoku_flg >> (j + 4) & 1)) {
          Ok_num++;
        }
      }
      if (!Ok_num) {
        SET_ROUTINE(pEm, RT_MOVE, EM36_MV_RETREAT, 0, 0);
        if ((Rnd() & 3) && pEm->Pos_x < 10000) {
          SET_ROUTINE(pEm, RT_MOVE, EM36_MV_ADVANCE, 0, 0);
        }
        if (pEm->L_pl > 10000) {
          SET_ROUTINE(pEm, RT_MOVE, EM36_MV_ADVANCE, 0, 0);
        }
        if (pEm->Pos_x > 9000 && !(Rnd() & 1)) {
          SET_ROUTINE(pEm, RT_MOVE, EM36_MV_RETREAT, 0, 0);
        }
        if (pEm->Pos_x < 7000 && !(Rnd() & 1)) {
          SET_ROUTINE(pEm, RT_MOVE, EM36_MV_ADVANCE, 0, 0);
        }
      }
      break;
  }
}

void Em36_mv01_br(void) {
}

void Em36_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em36_mv01[4][4] = {{0, 2, 1, 3}, {1, 2, 3, 0}, {3, 0, 2, 1}, {3, 1, 2, 0}};

  EM36_FP(pEm)->Etc_flg |= EM36_ETC_BUSY;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_ADVANCE, 0, 31, 0);
      pEm->Routine_2 = 1;
      Em36_set_em37_all(0xb01);
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
      pEm->Timer3 = (Rnd() & 0xff) >> (Rnd() & 3) & 3;
    case 1:
      if (pEm->Move_cnt == 0) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0xb01);
      }
      if (pEm->Move_cnt == 7) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0xb01);
      }
      if (pEm->Move_cnt == 10) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0xb01);
      }
      if (pEm->Move_cnt == 15) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0xb01);
      }
      if (pEm->Move_cnt == 55) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0x70b01);
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0x70b01);
        Snd_se_enem(EM36_SE_GROWL_A, pEm);
      }
      if (pEm->Move_cnt == 61) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0x70b01);
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0x70b01);
      }
      if (pEm->Move_cnt == 90) {
        Snd_se_enem(EM36_SE_GROWL_C, pEm);
      }
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Spd_x += pEm->Spd_x >> 1;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Pos_x < 12000) {
        Add_speedXZ(pEm, 0);
      }
      break;
    case 2:
      SET_MOTION(pEm, EM36_MOT_IDLE_SLOW, 0, 31, 0);
      pEm->Routine_2 = 3;
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Move_cnt == 85) {
        SET_ROUTINE(pEm, RT_MOVE, EM36_MV_IDLE, 0, 0);
        EM36_FP(pEm)->Etc_flg &= ~EM36_ETC_BUSY;
      }
      if (pEm->Move_cnt == 25) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], 0x90b01);
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], 0x90b01);
        Snd_se_enem(EM36_SE_GROWL_A, pEm);
      }
      if (pEm->Move_cnt == 15) {
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], 0x90b01);
        Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], 0x90b01);
      }
      break;
  }
}

void Em36_mv02_br(void) {
}

void Em36_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ENEMY_WORK *pKem;
  GLOBAL *pG;
  long Ck;

  pG = &G;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_ADVANCE_DIP, 0, 31, 0);
      pP_ptr = &pEm->pSin_parts_ptr[2];
      pEm->Neck_flg &= ~NECK_NO_YAW;
      KUCHI_SA(pP_ptr, 3) = 0;
      KUCHI_SA(pP_ptr, 4) = 0;
      KUCHI_SA(pP_ptr, 5) = 0;
      KUCHI_SA(pP_ptr, 6) = 0;
      if (!(pEm->Sce_free0 & EM36_CUE_APPEAR)) {
        break;
      }
      pEm->Routine_2 = 1;
      pEm->Pos_x = -9000;
      pEm->Pos_z = -23400;
      pEm->Timer0 = 0;
      pEm->Be_flg &= ~BE_NO_OBA;
      pP_ptr = pEm->pSin_parts_ptr;
      Em36_pos_y = pP_ptr->Pos_y;
      EM36_FP(pEm)->R0 = 3;
      EM36_FP(pEm)->R1 = 0;
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
      break;
    case 1:
      if (++pEm->Timer0 == 10) {
        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 1;
        pP_ptr = pKem->pSin_parts_ptr;
        pP_ptr->Size_x = 0;
      }
      if (pEm->Timer0 == 30) {
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 1;
        pP_ptr = pKem->pSin_parts_ptr;
        pP_ptr->Size_x = 0;
      }
      if (pEm->Timer0 == 40) {
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 1;
        pP_ptr = pKem->pSin_parts_ptr;
        pP_ptr->Size_x = 0;
        Snd_se_enem(EM36_SE_GROWL_A, pEm);
      }
      if (pEm->Timer0 == 90) {
        pEm->Routine_2 = 2;
        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 6;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = 6;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 6;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 6;
        Snd_se_enem(EM36_SE_GROWL_C, pEm);
        Snd_se_enem(EM36_SE_GROWL_B, pEm);
      }
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      pP_ptr = pEm->pSin_parts_ptr;
      Ck = pP_ptr->Pos_y - Em36_pos_y;
      Ck = (ulong)(Ck * 0x113f) >> 11;
      KUCHI_SA(&pP_ptr[2], 4) = Ck;
      break;
    case 3:
      pEm->Timer0 = 0;
      pEm->Routine_2 = 4;
      SET_MOTION(pEm, EM36_MOT_IDLE_LOW, 0, 31, 0);
      Snd_se_enem(EM36_SE_GROWL_A, pEm);
    case 4:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Timer0 == 30) {
        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 8;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = 8;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 8;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 8;
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (++pEm->Timer0 == 90) {
        pEm->Routine_2 = 5;
        pEm->Timer0 = 0;
        Snd_se_enem(EM36_SE_GROWL_B, pEm);
      }
      break;
    case 5:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Timer0 == 20) {
        pKem = pG->pEnemy[3];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWING, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 40) {
        pKem = pG->pEnemy[4];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWING, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 45) {
        pKem = pG->pEnemy[5];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWING, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 56) {
        pKem = pG->pEnemy[6];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWING, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (++pEm->Timer0 == 110) {
        pEm->Routine_2 = 6;
        pEm->Timer0 = 0;
        SET_MOTION(pEm, EM36_MOT_ADVANCE_RISE, 0, 31, 0);
        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 7;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = 7;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 7;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 7;
        Snd_se_enem(EM36_SE_GROWL_C, pEm);
      }
      break;
    case 6:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      pP_ptr = pEm->pSin_parts_ptr;
      Ck = pP_ptr->Pos_y - Em36_pos_y;
      if (Ck) {
        Ck = Ck * 0x227e >> 12;
      }
      KUCHI_SA(&pP_ptr[2], 4) = Ck;
      break;
    case 7:
      pP_ptr = &pEm->pSin_parts_ptr[2];
      KUCHI_SA(pP_ptr, 4) = 0;
      SET_MOTION(pEm, EM36_MOT_IDLE_SLOW, 0, 31, 0);
      pEm->Routine_2 = 8;
      pKem = pG->pEnemy[3];
      pKem->Routine_2 = 9;
      pKem = pG->pEnemy[4];
      pKem->Routine_2 = 9;
      pKem = pG->pEnemy[5];
      pKem->Routine_2 = 9;
      pKem = pG->pEnemy[6];
      pKem->Routine_2 = 9;
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
    case 8:
    case 12:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      break;
    case 9:
      SET_MOTION(pEm, EM36_MOT_IDLE, 0, 31, 0);
      pEm->Routine_2 = 10;
      pEm->Timer0 = 0;
      Snd_se_enem(EM36_SE_GROWL_A, pEm);
    case 10:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Timer0 == 20) {
        pKem = pG->pEnemy[3];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 35) {
        pKem = pG->pEnemy[5];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 40) {
        pKem = pG->pEnemy[4];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (pEm->Timer0 == 50) {
        pKem = pG->pEnemy[6];
        SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 0, 0);
        Snd_se_enem(EM36_SE_TENTACLE, pEm);
      }
      if (++pEm->Timer0 == 110) {
        pEm->Routine_2 = 11;
      }
      break;
    case 11:
      SET_MOTION(pEm, EM36_MOT_IDLE_SLOW, 0, 31, 0);
      pEm->Routine_2 = 12;
      pKem = pG->pEnemy[3];
      SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 4, 0);
      pKem = pG->pEnemy[5];
      SET_ROUTINE(pKem, RT_MOVE, EM37_MV_APPEAR_SWAY, 4, 0);
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      break;
    case 13:
      SET_MOTION(pEm, EM36_MOT_IDLE, 0, 31, 0);
      pEm->Routine_2 = 14;
      EM36_FP(pEm)->R0 = 0;
      EM36_FP(pEm)->R1 = 0;
      pEm->Timer0 = 60;
      Snd_se_enem(EM36_SE_GROWL_A, pEm);
      Em36_set_em37_all(0x601);
    case 14:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM36_MV_ADVANCE, 0, 0);
        pEm->Neck_flg = 0;
        Snd_se_enem(EM36_SE_GROWL_B, pEm);
        Snd_se_enem(EM36_SE_GROWL_A, pEm);
      }
      break;
  }
}

void Em36_mv03_br(void) {
}

void Em36_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;
  ulong j;
  uchar Ok_no[4];
  uchar Ok_num;
  ulong No;

  EM36_FP(pEm)->Etc_flg |= EM36_ETC_BUSY;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_IDLE_SLOW, 0, 31, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pEm->Timer2 = 0;
      Snd_se_enem(EM36_SE_GROWL_C, pEm);
      pEm->Timer1 = 0;
      pEm->Timer3 = (Rnd() & 0xff) >> (Rnd() & 3) & 7;
    case 1:
      if (!pEm->Timer2 && ++pEm->Timer0 == 50) {
        pEm->Timer2 |= 1;
        Snd_se_enem(EM36_SE_GROWL_C, pEm);
      }
      if (pEm->Timer2 == 1 && !--pEm->Timer0) {
        pEm->Timer2 = 2;
        Snd_se_enem(EM36_SE_GROWL_B, pEm);
      }
      pEm->Spd_x = pEm->Timer0;
      if (pEm->Pos_x > 4000) {
        pEm->Pos_x -= pEm->Timer0;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM36_MV_IDLE, 0, 0);
        EM36_FP(pEm)->Etc_flg &= ~EM36_ETC_BUSY;
      }
      if (!(pEm->Timer1 & 0x1f)) {
        for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
          if (!(EM36_FP(pEm)->Syoku_flg >> j & 1) && !(EM36_FP(pEm)->Syoku_flg >> (j + 4) & 1)) {
            Ok_no[Ok_num] = j;
            Ok_num++;
          }
        }
        if (Ok_num) {
          if (pEm->L_pl < 7000) {
            pEm->Timer3 = 0;
          }
          No = Ok_no[(uchar)Rnd() % Ok_num];
          Em36_set_em37_1set(No, Em36_em37_rtn_tbl[pEm->Timer3][(Rnd() & 0xff) >> (Rnd() & 3) & 1]);
        }
      }
      pEm->Timer1++;
      break;
  }
}

void Em36_mv04_br(void) {
}

void Em36_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  PARTS_W *pP_ptr;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_DEVOUR, 0, 7, 0);
      pEm->Routine_2 = 1;
      G.Player.pEnemy_ptr = pEm;
      Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
      G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
      SET_ROUTINE(&G.Player, RT_EM_DIE, EM36_PLDIE_KILL, 0, 0);
      G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      G.Player.Damage_cnt |= DAMAGE_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Be_flg |= BE_GRAB;
      G.Player.Be_flg |= (BE_GRAB | BE_NO_OBA);
      G.Player.Timer1 = pEm->Cdir_y + 0x800;
      Snd_se_enem(EM36_SE_LASH_A, pEm);
    case 1:
      if (pEm->Move_cnt == 10) {
        Snd_se_enem(EM36_SE_DEVOUR, pEm);
      }
      if (pEm->Move_cnt >= 16 && pEm->Move_cnt < 30) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 0x100 - (Rnd() & 0xff) * 2;
        Sv0.vy = 0x100 - (Rnd() & 0xff) * 2;
        Sv0.vz = 0x100 - (Rnd() & 0xff) * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x17d0), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv0);
      }
      Null_pos_set(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM36_MOT_IDLE_SLOW, 0, 7, 0);
      pEm->Routine_2 = 3;
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
      pEm->Timer1 = 150;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Timer1) {
        pEm->Timer1--;
      }
      pP = &pEm->pSin_parts_ptr[2];
      if (!pEm->Timer1 && KUCHI_SA(pP, 3) < 6000) {
        EM36_FP(pEm)->R0 = 0;
        EM36_FP(pEm)->R1 = 0;
      }
      break;
  }
}

void Em36_mv05_br(void) {
}

void Em36_mv05(void) {
}

void Em36_mv06_br(void) {
}

void Em36_mv06(void) {
}

void Em36_mv07_br(void) {
}

void Em36_mv07(void) {
}

void Em36_mv08_br(void) {
}

void Em36_mv08(void) {
}

void Em36_mv09_br(void) {
}

void Em36_mv09(void) {
}

void Em36_firedm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
  Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
  Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Esp_call((Rnd() & 0xff) * 4 | 0x40f1000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vx += 800;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vx -= 800;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz -= 0x32c;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz -= 0x19c;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 4000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz += 0x7f4;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz += 0x19c;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 4000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

void Em36_ryudm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
  Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
  Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vx += 800;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 10000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vx -= 800;
  Sv0.vz -= 0x264;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz += 0x4c8;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz += (Rnd() & 0xff) * 2 - 0x364;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Sv0.vz += 0x100 - (Rnd() & 0xff) * 2;
  Sv0.vy += 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

void Em36_bomdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
  Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
  Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
  Esp_call((Rnd() & 0xff) * 4 | 0x40f1000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

void Em36_spdm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 0x1091 - (Rnd() & 0xff) * 2;
  Sv.vy = 0x934 - (Rnd() & 0xff) * 2;
  Sv.vz = 0x100 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() & 0xff) * 4 + 0x2838), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Sv.vx = 0x1091 - (Rnd() & 0xff) * 2;
  Sv.vy = 0xeac - (Rnd() & 0xff) * 2;
  Sv.vz = 0x510 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() & 0xff) * 4 + 0x2838), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Sv.vx = 0xd71 - (Rnd() & 0xff) * 2;
  Sv.vy = 0xb28 - (Rnd() & 0xff) * 2;
  Sv.vz = -0x450 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() & 0xff) * 4 + 0x2838), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Sv.vx = 0x6cd - (Rnd() & 0xff) * 2;
  Sv.vy = 0x2f4 - (Rnd() & 0xff) * 2;
  Sv.vz = 0xc4 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() & 0xff) * 4 + 0x2838), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = &pEm->pSin_parts_ptr[1];
  Sv.vx = 0x6b8 - (Rnd() & 0xff) * 2;
  Sv.vy = 0x2f4 - (Rnd() & 0xff) * 2;
  Sv.vz = 0xc4 - (Rnd() & 0xff) * 2;
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() & 0xff) * 4 + 0x1a28), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 4000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

void Em36_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  SVECTOR Sv0;
  MATRIX M;
  short Ck;
  ulong Flg;
  long X;

  if (pEm->Routine_2 == 0) {
    Sv.vx = 0;
    Sv.vy = G.Player.Cdir_y;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    Sv.vx = 0x1000;
    Sv.vy = 0;
    ApplyMatrixSV(&M, &Sv, &Sv);
    Flg = 0;
    if (Sv.vx < -64 && pEm->Routine_1 != ITEM_FLAMETHROWER &&
        (pEm->Routine_1 < ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 > ITEM_BOWGUN)) {
      X = G.Player.Pos_x - 3183;
      Sv0.vz = Sv.vz * (pEm->Pos_x - X) / Sv.vx;
      Sv0.vx = pEm->Pos_x + 3183;
      Sv0.vy = -1400;
      if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
        Sv.vy = -700;
      }
      if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_HIGH) {
        Sv.vy = -2000;
      }
      Sv0.vz += G.Player.Pos_z;
      if (Sv0.vz > -20500) {
        Sv0.vz = -20500;
      }
      if (Sv0.vz < -26000) {
        Sv0.vz = -26000;
      }
      if (pEm->Routine_1 == ITEM_KNIFE) {
        Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
      }
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), 0, &GsIDMATRIX, &Sv0);
      Sv0.vx += 500;
      Sv0.vz -= (Rnd() & 0xff) - 0x80;
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), 0, &GsIDMATRIX, &Sv0);
      if (Sv0.vz < -22500) {
        if (Sv0.vz >= -23999) {
          Flg = 1;
        }
      }
    }
    Ck = Direction_ck((short)pEm->Pos_x, (short)pEm->Pos_z, (short)G.Player.Pos_x, (short)G.Player.Pos_z);
    if (Flg == 1) {
      Sv0.vx = pEm->Atd[1].X + 500;
      Sv0.vy = pEm->Atd[1].Y;
      Sv0.vz = pEm->Atd[1].Z;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() & 0xff) * 8 + 0x1fa0), Ck, &GsIDMATRIX, &Sv0);
      Sv.vx += 500;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() & 0xff) * 8 + 0x1fa0), Ck, &GsIDMATRIX, &Sv0);
      if (pEm->Routine_1 != ITEM_KNIFE) {
        Snd_se_enem(EM36_SE_HURT, pEm);
      }
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
      Em36_bomdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
      Em36_firedm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
      Em36_ryudm(pEm);
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em36_spdm(pEm);
    }
    if (Em36_Dm_cnt[pEm->Routine_1 - 1] > 10) {
      EM36_FP(pEm)->Q_timer = 7;
    }
    if (EM36_FP(pEm)->Etc_flg & EM36_ETC_BUSY) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      if (pEm->Routine_0 == RT_MOVE) {
        Em36_Move(pEm, Kan, Seq);
        return;
      }
    } else {
      EM36_FP(pEm)->Dm_cnt += Em36_Dm_cnt[pEm->Routine_1 - 1];
      if (!(EM36_FP(pEm)->Etc_flg & EM36_ETC_DM_DECAY)) {
        EM36_FP(pEm)->Etc_flg |= EM36_ETC_DM_DECAY;
        EM36_FP(pEm)->Dm_timer0 = 15;
      }
      if (EM36_FP(pEm)->Dm_cnt < 15) {
        *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
        Em36_Move(pEm, Kan, Seq);
        return;
      }
      EM36_FP(pEm)->Dm_cnt = 0;
      EM36_FP(pEm)->Dm_timer0 = 0;
      EM36_FP(pEm)->Etc_flg &= ~EM36_ETC_DM_DECAY;
    }
  }
  Em36_dm00(pEm, Kan, Seq);
}

void Em36_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM36_FP(pEm)->Etc_flg |= EM36_ETC_BUSY;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_MOT_FLINCH, 0, 31, 0);
      pEm->Routine_2 = 1;
      Snd_se_enem(EM36_SE_FLINCH, pEm);
    case 1:
      if (pEm->Move_cnt == 15) {
        Snd_se_enem(EM36_SE_GROWL_A, pEm);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM36_MV_IDLE, 0, 0);
        EM36_FP(pEm)->Etc_flg &= ~EM36_ETC_BUSY;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em36_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em36_die00(pEm, Kan, Seq);
}

void Em36_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv;
  short Ck;
  MATRIX M;
  ulong i;
  ulong j;
  uchar Ok_no[4];
  uchar Ok_num;
  ulong Flg;
  long X;
  long n;

  switch (pEm->Routine_2) {
    case 0:
      Sv.vx = 0;
      Sv.vy = G.Player.Cdir_y;
      Sv.vz = 0;
      RotMatrix(&Sv, &M);
      Sv.vx = 0x1000;
      Sv.vy = 0;
      ApplyMatrixSV(&M, &Sv, &Sv);
      Flg = 0;
      if (Sv.vx < -64 && pEm->Routine_1 != ITEM_FLAMETHROWER &&
          (pEm->Routine_1 < ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 > ITEM_BOWGUN)) {
        X = G.Player.Pos_x - 3183;
        Sv0.vz = Sv.vz * (pEm->Pos_x - X) / Sv.vx;
        Sv0.vx = pEm->Pos_x + 3183;
        Sv0.vy = -1400;
        if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
          Sv.vy = -700;
        }
        if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_HIGH) {
          Sv.vy = -2000;
        }
        Sv0.vz += G.Player.Pos_z;
        if (Sv0.vz > -20500) {
          Sv0.vz = -20500;
        }
        if (Sv0.vz < -26000) {
          Sv0.vz = -26000;
        }
        if (pEm->Routine_1 == ITEM_KNIFE) {
          Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
        }
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), 0, &GsIDMATRIX, &Sv0);
        Sv0.vx += 500;
        Sv0.vz -= (Rnd() & 0xff) - 0x80;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), 0, &GsIDMATRIX, &Sv0);
        if (Sv0.vz < -22500) {
          if (Sv0.vz >= -23999) {
            Flg = 1;
          }
        }
      }
      Ck = Direction_ck((short)pEm->Pos_x, (short)pEm->Pos_z, (short)G.Player.Pos_x, (short)G.Player.Pos_z);
      if (Flg == 1) {
        Sv0.vx = pEm->Atd[1].X + 500;
        Sv0.vy = pEm->Atd[1].Y;
        Sv0.vz = pEm->Atd[1].Z;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() & 0xff) * 8 + 0x1fa0), Ck, &GsIDMATRIX, &Sv0);
        Sv.vx += 500;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() & 0xff) * 8 + 0x1fa0), Ck, &GsIDMATRIX, &Sv0);
        if (pEm->Routine_1 != ITEM_KNIFE) {
          Snd_se_enem(EM36_SE_HURT, pEm);
        }
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em36_bomdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
        Em36_firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em36_ryudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em36_spdm(pEm);
      }
      EM36_FP(pEm)->Q_timer = 240;
      if (EM36_FP(pEm)->Etc_flg & EM36_ETC_BUSY) {
        *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
        EM36_FP(pEm)->Etc_flg |= EM36_ETC_DIE_PENDING;
        pEm->Life = 0;
        if (pEm->Routine_0 == RT_MOVE) {
          Em36_Move(pEm, Kan, Seq);
          return;
        }
        Em36_dm00(pEm, Kan, Seq);
        return;
      }
      pEm->Life = -1;
      pEm->Sce_free0 |= EM36_SCE_DYING;
      SET_MOTION(pEm, EM36_MOT_DYING, 0, 31, 0);
      pEm->Routine_2 = 1;
      Snd_se_enem(EM36_SE_GROWL_B, pEm);
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 7; i != 0; i--) {
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 8096), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr++;
      }
      EM36_FP(pEm)->R0 = 5;
      EM36_FP(pEm)->R1 = 0;
      pEm->Timer3 = 0;
      pEm->Neck_flg |= NECK_NO_YAW;
      Snd_se_enem(EM36_SE_DIE, pEm);
      Rumble_set(250, 180, 0);
      Rumble_ramp(150, 180, 0, 250);
      Rumble_ramp(10, 180, 220, 20);
      Rumble_ramp(10, 220, 180, 30);
      Rumble_ramp(10, 180, 220, 40);
      Rumble_ramp(10, 220, 180, 50);
      Rumble_ramp(10, 180, 220, 65);
      Rumble_ramp(10, 220, 180, 75);
      Rumble_ramp(10, 180, 220, 230);
      Rumble_ramp(10, 220, 180, 240);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM36_MOT_DYING_SHORT, 0, 31, 0);
        pEm->Timer0 = 250;
      }
      n = pEm->Timer3 >> 4;
      if (n < 3) {
        Sv0.vx = Em36_die00_pos[n].vx;
        Sv0.vy = Em36_die00_pos[n].vy;
        Sv0.vz = Em36_die00_pos[n].vz;
        Sv.vx = Em36_die00_pos[n + 1].vx - Em36_die00_pos[n].vx;
        Sv.vy = Em36_die00_pos[n + 1].vy - Em36_die00_pos[n].vy;
        Sv.vz = Em36_die00_pos[n + 1].vz - Em36_die00_pos[n].vz;
        Sv.vx = (Sv.vx / 16) * (pEm->Timer3 & 0xf);
        Sv.vy = (Sv.vy / 16) * (pEm->Timer3 & 0xf);
        Sv.vz = (Sv.vz / 16) * (pEm->Timer3 & 0xf);
        Sv0.vx += Sv.vx;
        Sv0.vy += Sv.vy;
        Sv0.vz += Sv.vz;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 8 + 0x1fa0), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv0);
        pEm->Timer3++;
      }
      if (pEm->Move_cnt == 60) {
        pEm->Timer3 = 0;
      }
      if (!(pEm->Move_cnt & 3)) {
        for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
          if (!((EM36_FP(pEm)->Syoku_flg >> j) & 1)
              && !((EM36_FP(pEm)->Syoku_flg >> (j + 4)) & 1)) {
            Ok_no[Ok_num] = j;
            Ok_num++;
          }
        }
        if (Ok_num) {
          Em36_set_em37_1set(Ok_no[(uchar)Rnd() % Ok_num], 3585);
          Rumble_pulse(3, 0);
          Rumble_set(15, 250, 0);
        }
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_MOTION(pEm, EM36_MOT_DYING, 0, 31, 0);
        if (!(Rnd() & 3)) {
          SET_MOTION(pEm, EM36_MOT_FLINCH, 0, 31, 0);
        }
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
        EM36_FP(pEm)->Etc_flg |= EM36_ETC_EYES_STILL;
        Em36_core_set_dest(0, 0, 0);
        Em36_core_set_dest(1, 0, 0);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->Be_flg |= PARTS_SCALE;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0x1000;
        SET_MOTION(pEm, EM36_MOT_DIE, 0, 31, 0);
        Rumble_set(5, 200, 0);
        Rumble_ramp(200, 200, 0, 5);
        Rumble_pulse(3, 0);
        Rumble_pulse(3, 5);
        Rumble_pulse(2, 15);
        Rumble_pulse(3, 60);
        Rumble_pulse(3, 65);
        Rumble_pulse(2, 75);
        Rumble_pulse(3, 90);
        Rumble_pulse(3, 95);
        Rumble_pulse(2, 105);
        Rumble_pulse(2, 110);
        Rumble_pulse(2, 115);
        Rumble_pulse(1, 120);
      }
      if (!(pEm->Move_cnt & 3)) {
        for (i = 4, j = 0, Ok_num = 0; i; i--, j++) {
          if (!((EM36_FP(pEm)->Syoku_flg >> j) & 1)
              && !((EM36_FP(pEm)->Syoku_flg >> (j + 4)) & 1)) {
            Ok_no[Ok_num] = j;
            Ok_num++;
          }
        }
        if (Ok_num) {
          Em36_set_em37_1set(Ok_no[(uchar)Rnd() % Ok_num], 3585);
          Rumble_pulse(3, 0);
          Rumble_set(15, 250, 0);
        }
      }
      break;
    case 3:
      if (!(pEm->Timer0 & 1)) {
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      }
    case 4:
      if (++pEm->Timer0 & 1) {
        pP_ptr = pEm->pSin_parts_ptr;
        if ((pP_ptr->Poly_rgb & 0xff) != 0x30) {
          pP_ptr->Poly_rgb -= 1;
        }
        if ((pP_ptr->Poly_rgb & 0xff00) != 0x3000) {
          pP_ptr->Poly_rgb -= 0x100;
        }
        if ((pP_ptr->Poly_rgb & 0xff0000) != 0x400000) {
          pP_ptr->Poly_rgb -= 0x10000;
        }
        pP_ptr->Poly_rgba = Swap32(pP_ptr->Poly_rgb) | 0xff;
        pP_ptr = &pEm->pSin_parts_ptr[2];
        if ((pP_ptr->Poly_rgb & 0xff) != 0x30) {
          pP_ptr->Poly_rgb -= 1;
        }
        if ((pP_ptr->Poly_rgb & 0xff00) != 0x3000) {
          pP_ptr->Poly_rgb -= 0x100;
        }
        if ((pP_ptr->Poly_rgb & 0xff0000) != 0x400000) {
          pP_ptr->Poly_rgb -= 0x10000;
        }
        pP_ptr->Poly_rgba = Swap32(pP_ptr->Poly_rgb) | 0xff;
      }
      pP_ptr = &pEm->pSin_parts_ptr[2];
      Ck = 16;
      if (KUCHI_SA(pP_ptr, 5) > 0xc00) {
        Ck = 4;
      } else if (KUCHI_SA(pP_ptr, 5) > 0x800) {
        Ck = 8;
      } else if (KUCHI_SA(pP_ptr, 5) > 0x400) {
        Ck = 12;
      }
      KUCHI_SA(pP_ptr, 5) += Ck;
      if (KUCHI_SA(pP_ptr, 5) > 0x1000) {
        pEm->Routine_2 = 5;
      }
      pP_ptr->Pos_y = 4500 - KUCHI_SA(pP_ptr, 5) * 2950 / 4096;
      pEm->Pos_y = 4500 - pP_ptr->Pos_y;
      break;
    case 5:
      break;
  }
}

void Em36_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em36_sce[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em36_sce00(void) {
}

void Em36_Dead(void) {
}

void Pldamege_Em136(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em36_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em36_pldm00(void) {
}

void Em36_pldm01(void) {
}

void Pldie_Em136(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldie_Em36_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em36_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM36_PLMOT_DRAGGED_IN, 0, 7, 0);
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
    case 1:
      pEm->Pos_x += (pEm->Base_pos_x - pEm->Pos_x) >> 1;
      pEm->Pos_z += (pEm->Base_pos_z - pEm->Pos_z) >> 1;
      Goto01(pEm, pEm->Timer1, 0x100);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Move_cnt == 8) {
        pEm->Routine_2 = 2;
        pEm->Cdir_y = pEm->Timer1;
        Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
      break;
    case 2:
      G.Player.Cdir_y += 0x800;
      Null_pos_set(pEm, Kan, Seq, 0);
      G.Player.Cdir_y -= 0x800;
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 3;
      }
      break;
  }
}

ulong G5a_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh0_head, Mem_top);
  return Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh1_head, Mem_top);
}

void G5a_Jh_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[1].M, &pP_ptr[1].Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[2].M, &pP_ptr[2].Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[3].M, &pP_ptr[3].Workm);
  MulJh(pEm, pP_ptr, G5a_jh0_head);
  MulJh(pEm, pP_ptr, G5a_jh1_head);
  Jh_sort(pEm, pP_ptr);
}

void Em37_K(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  Em37_K_tbl[EM36_FP(pEm)->R0](pEm, pP_ptr);
  Sa_parts_vtx_morph(pEm, pP_ptr, pP_ptr->pTmd, pP_ptr->pSa_dat_head);
}

void Em37_K_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = (Rnd() & 0x1f) + 180;
      EM36_FP(pEm)->T2 = 6;
      EM36_FP(pEm)->T1 = 0;
    case 1:
      if (KUCHI_SA(pP_ptr, 6)) {
        KUCHI_SA(pP_ptr, 6) >>= 1;
      }
      KUCHI_SA(pP_ptr, 3) += EM36_FP(pEm)->T2;
      if (EM36_FP(pEm)->T2 < 162 && !EM36_FP(pEm)->T1) {
        EM36_FP(pEm)->T2 += 6;
        if (EM36_FP(pEm)->T2 > 161) {
          EM36_FP(pEm)->T1 = 1;
          EM36_FP(pEm)->T2 = 162;
        }
      }
      if (KUCHI_SA(pP_ptr, 3) > 8000) {
        EM36_FP(pEm)->T2 -= 6;
        if (EM36_FP(pEm)->T2 < 0) {
          EM36_FP(pEm)->R1 = 2;
          EM36_FP(pEm)->T2 = 8;
          EM36_FP(pEm)->T1 = 0;
        }
      }
      break;
    case 2:
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T2;
      if (EM36_FP(pEm)->T2 < 192 && !EM36_FP(pEm)->T1) {
        EM36_FP(pEm)->T2 += 8;
        if (EM36_FP(pEm)->T2 > 191) {
          EM36_FP(pEm)->T1 = 1;
          EM36_FP(pEm)->T2 = 192;
        }
      }
      if (KUCHI_SA(pP_ptr, 3) < -0x224) {
        EM36_FP(pEm)->T2 -= 8;
        if (EM36_FP(pEm)->T2 < 0) {
          EM36_FP(pEm)->R1 = 1;
          EM36_FP(pEm)->T2 = 6;
          EM36_FP(pEm)->T1 = 0;
        }
      }
      break;
    default:
      return;
  }
  if (pEm->L_pl < 6000 && !EM36_FP(pEm)->Kuchi_at_timer &&
      !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80) && !G.Player.Damage_cnt &&
      !(EM36_FP(pEm)->Etc_flg & EM36_ETC_DIE_PENDING)) {
    EM36_FP(pEm)->R0 = 1;
    EM36_FP(pEm)->R1 = 0;
    if (G.Player.Life <= 0 && pEm->Life >= 0) {
      SET_ROUTINE(pEm, RT_MOVE, EM36_MV_KILL, 0, 0);
      Pl_life_down(500, LIFE_DOWN_CAN_KILL);
      G.Player.Damage_cnt |= DAMAGE_LOCK;
      EM36_FP(pEm)->R0 = 4;
      EM36_FP(pEm)->R1 = 0;
      G.System_flg |= SYS_EM_KILL;
    }
  }
}

void Em37_K_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  SVECTOR Sv;

  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = 0;
      EM36_FP(pEm)->T2 = 0;
      EM36_FP(pEm)->T1 = 0;
    case 1:
      if (KUCHI_SA(pP_ptr, 6)) {
        KUCHI_SA(pP_ptr, 6) >>= 1;
      }
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) < -0xfd0) {
        EM36_FP(pEm)->R1 = 2;
      }
      KUCHI_SA(pP_ptr, 6) += EM36_FP(pEm)->T0 >> 1;
      EM36_FP(pEm)->T0 += 0x20;
      break;
    case 2:
      KUCHI_SA(pP_ptr, 3) += EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) > 0) {
        KUCHI_SA(pP_ptr, 3) = 0;
      }
      KUCHI_SA(pP_ptr, 6) += EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 6) > 0x15c4) {
        EM36_FP(pEm)->R1 = 3;
        EM36_FP(pEm)->T2 = 15;
        Snd_se_enem(EM36_SE_LASH_A, pEm);
      }
      pEm->Pos_x += EM36_FP(pEm)->T0 >> 3;
      if (pEm->Pos_x > 12000) {
        pEm->Pos_x -= EM36_FP(pEm)->T0 >> 3;
      }
      if (EM36_FP(pEm)->T0 >> 3 > 10) {
        EM36_FP(pEm)->Q_timer = 4;
      }
      pEm->Atd[1].Ofs_x += 500;
      if (pEm->Atd[1].Ofs_x > 0xe74) {
        pEm->Atd[1].Ofs_x = 0xe74;
      }
      pEm->Atd[1].X += 900;
      if (L_pos_ckXZ((VECTOR *)&pEm->Atd[1], (VECTOR *)&G.Player.Pos_x, 1500)) {
        if (!G.Player.Damage_cnt || (!EM36_FP(pEm)->T1 && G.Player.Life >= 0 && G.Player.Routine_0 == RT_EM_DAMAGE &&
                                     G.Player.Routine_1 < 2)) {
          Pl_life_down(40, LIFE_DOWN_NO_KILL);
          SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          G.Player.pEnemy_ptr = pEm;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          EM36_FP(pEm)->T1 = 10;
          Snd_se_enem(EM36_SE_LASH_B, pEm);
          Rumble_pulse(8, 0);
          Rumble_set(10, 250, 4);
        }
      }
      pEm->Atd[1].X -= 900;
      EM36_FP(pEm)->T0 += 0x100;
      break;
    case 3:
      if (--EM36_FP(pEm)->T2 == -1) {
        EM36_FP(pEm)->R1 = 4;
      }
      KUCHI_SA(pP_ptr, 6) += 0x40 - ((EM36_FP(pEm)->T2 & 1) << 8);
      break;
    case 4:
      KUCHI_SA(pP_ptr, 6) -= 0x40;
      pEm->Atd[1].X += 900;
      if (L_pos_ckXZ((VECTOR *)&pEm->Atd[1], (VECTOR *)&G.Player.Pos_x, 3000)) {
        KUCHI_SA(pP_ptr, 6) -= 0x20;
      }
      pEm->Atd[1].X -= 900;
      if (KUCHI_SA(pP_ptr, 6) < 0) {
        KUCHI_SA(pP_ptr, 6) = 0;
        EM36_FP(pEm)->R0 = 0;
        EM36_FP(pEm)->R1 = 0;
        EM36_FP(pEm)->Kuchi_at_timer = 5;
      }
      pEm->Atd[1].Ofs_x -= 15;
      if (pEm->Atd[1].Ofs_x < 0x898) {
        pEm->Atd[1].Ofs_x = 0x898;
      }
      break;
  }
  if (EM36_FP(pEm)->T1) {
    EM36_FP(pEm)->T1--;
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 1200;
    Sv.vy = ((Rnd() & 0xff) << 1) + 0x38;
    Sv.vz = (Rnd() & 0xff) + 0x80;
    Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, ((Rnd() & 0xff) << 2) + 0x2770), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);
    Sv.vx = 1400;
    Sv.vy = ((Rnd() & 0xff) << 1) + 0x38;
    Sv.vz = (Rnd() & 0xff) + 0x80;
    Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, ((Rnd() & 0xff) << 2) + 0x2770), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);
    pP_ptr = G.Player.pSin_parts_ptr;
    Sv.vx = 0x100 - ((Rnd() & 0xff) << 1);
    Sv.vy = 0;
    Sv.vz = 0x100 - ((Rnd() & 0xff) << 1);
    Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, ((Rnd() & 0xff) << 2) + 0x17d0), 0, &pP_ptr->Workm, &Sv);
  }
}

void Em37_K_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = 0x24;
      EM36_FP(pEm)->T1 = 10;
      EM36_FP(pEm)->T3 = 10;
      EM36_FP(pEm)->T2 = 1;
    case 1:
      KUCHI_SA(pP_ptr, 4) += EM36_FP(pEm)->T0;
      EM36_FP(pEm)->T0 -= EM36_FP(pEm)->T2 * 4;
      if (--EM36_FP(pEm)->T1 == -1) {
        EM36_FP(pEm)->T1 = EM36_FP(pEm)->T3;
        EM36_FP(pEm)->T3--;
        EM36_FP(pEm)->T2 *= -1;
        if (!EM36_FP(pEm)->T1) {
          EM36_FP(pEm)->R0 = 0;
          EM36_FP(pEm)->R1 = 0;
        }
      }
  }
}

void Em37_K_mv03(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = (Rnd() & 0x1f) + 30;
      EM36_FP(pEm)->T2 = 6;
      EM36_FP(pEm)->T1 = 0;
    case 1:
      if (KUCHI_SA(pP_ptr, 6)) {
        KUCHI_SA(pP_ptr, 6) >>= 1;
      }
      KUCHI_SA(pP_ptr, 3) += EM36_FP(pEm)->T2;
      if (EM36_FP(pEm)->T2 < 162 && !EM36_FP(pEm)->T1) {
        EM36_FP(pEm)->T2 += 6;
        if (EM36_FP(pEm)->T2 > 161) {
          EM36_FP(pEm)->T1 = 1;
          EM36_FP(pEm)->T2 = 162;
        }
      }
      if (KUCHI_SA(pP_ptr, 3) > 0x2134) {
        EM36_FP(pEm)->T2 -= 6;
        if (EM36_FP(pEm)->T2 < 0) {
          EM36_FP(pEm)->R1 = 2;
          EM36_FP(pEm)->T2 = 8;
          EM36_FP(pEm)->T1 = 0;
        }
      }
      break;
    case 2:
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T2;
      if (EM36_FP(pEm)->T2 < 192 && !EM36_FP(pEm)->T1) {
        EM36_FP(pEm)->T2 += 8;
        if (EM36_FP(pEm)->T2 > 191) {
          EM36_FP(pEm)->T1 = 1;
          EM36_FP(pEm)->T2 = 192;
        }
      }
      if (KUCHI_SA(pP_ptr, 3) < -0x418) {
        EM36_FP(pEm)->T2 -= 8;
        if (EM36_FP(pEm)->T2 < 0) {
          EM36_FP(pEm)->R1 = 1;
          EM36_FP(pEm)->T2 = 6;
          EM36_FP(pEm)->T1 = 0;
        }
      }
      if (KUCHI_SA(pP_ptr, 3) > 0 && KUCHI_SA(pP_ptr, 3) < 0x800) {
        EM36_FP(pEm)->R1 = 6;
      }
      if (EM36_FP(pEm)->T0) {
        EM36_FP(pEm)->T0--;
      }
      break;
    case 3:
      EM36_FP(pEm)->T1 = (Rnd() & 3) + 7;
      EM36_FP(pEm)->R1 = 4;
      EM36_FP(pEm)->T2 = 0;
    case 4:
      KUCHI_SA(pP_ptr, 3) -= 0x858;
      if (--EM36_FP(pEm)->T2 == -1) {
        EM36_FP(pEm)->T2 = 2;
        EM36_FP(pEm)->R1 = 5;
      }
      break;
    case 5:
      KUCHI_SA(pP_ptr, 3) += 0x2c8;
      if (--EM36_FP(pEm)->T2 == -1) {
        EM36_FP(pEm)->R1 = 4;
        EM36_FP(pEm)->T2 = 0;
        if (EM36_FP(pEm)->T1-- == 0) {
          EM36_FP(pEm)->R1 = 0;
        }
      }
      break;
    case 6:
      EM36_FP(pEm)->T3 = 0;
      EM36_FP(pEm)->R1 = 7;
    case 7:
      KUCHI_SA(pP_ptr, 3) = 8000 - Em37_K_mv03_tbl[EM36_FP(pEm)->T3] * 24;
      if (++EM36_FP(pEm)->T3 == 110) {
        EM36_FP(pEm)->R1 = 6;
      }
      break;
  }
}

void Em37_K_mv04(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  SVECTOR Sv0;
  PARTS_W *pP;

  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = 0;
      EM36_FP(pEm)->T2 = 0;
      EM36_FP(pEm)->T1 = 0;
      Rumble_pulse(30, 0);
      Rumble_set(35, 250, 15);
    case 1:
      if (KUCHI_SA(pP_ptr, 6)) {
        KUCHI_SA(pP_ptr, 6) >>= 1;
        EM36_FP(pEm)->T0 = 0x400;
      }
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) < -0xfd0) {
        EM36_FP(pEm)->R1 = 2;
      }
      EM36_FP(pEm)->T0 += 0x20;
      break;
    case 2:
      KUCHI_SA(pP_ptr, 3) += EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) > 10000) {
        EM36_FP(pEm)->R1 = 3;
        EM36_FP(pEm)->T1 = (Rnd() & 0x3f) + 0x40;
        EM36_FP(pEm)->T0 = 0;
        EM36_FP(pEm)->T2 = (Rnd() & 0xff) + (Rnd() & 0xff) * 2 + (Rnd() & 0xff) * 4 + (Rnd() & 0xff) * 8 +
            (Rnd() & 0xff) * 16;
        Snd_se_enem(Rnd() & 1 ? EM36_SE_LASH_A : EM36_SE_LASH_B, pEm);
        pP = &pEm->pSin_parts_ptr[4];
        Sv0.vx = 0;
        Sv0.vy = 0x100 - (Rnd() & 0xff) * 2;
        Sv0.vz = 0x100 - (Rnd() & 0xff) * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
        Sv0.vx = 0;
        Sv0.vy = 0x100 - (Rnd() & 0xff) * 2;
        Sv0.vz = 0x100 - (Rnd() & 0xff) * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
        Rumble_pulse((Rnd() & 3) + 2, Rnd() & 3);
        Rumble_set((Rnd() & 3) + 3, 250, Rnd() & 3);
      }
      break;
    case 3:
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) < EM36_FP(pEm)->T2) {
        EM36_FP(pEm)->R1 = 2;
        EM36_FP(pEm)->T0 = (Rnd() & 0xff) * 4 + 0x800;
      }
      EM36_FP(pEm)->T0 += EM36_FP(pEm)->T1;
      break;
  }
}

void Em37_K_mv05(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  PARTS_W *pP;
  SVECTOR Sv;
  ulong Bit;

  switch (EM36_FP(pEm)->R1) {
    case 0:
      EM36_FP(pEm)->R1 = 1;
      EM36_FP(pEm)->T0 = 0;
      EM36_FP(pEm)->T2 = 0;
      EM36_FP(pEm)->T1 = 0;
    case 1:
      if (KUCHI_SA(pP_ptr, 6)) {
        KUCHI_SA(pP_ptr, 6) >>= 1;
      }
      KUCHI_SA(pP_ptr, 3) -= EM36_FP(pEm)->T0;
      if (KUCHI_SA(pP_ptr, 3) < -0xfd0) {
        EM36_FP(pEm)->R1 = 2;
      }
      EM36_FP(pEm)->T0 += 0x20;
      break;
    case 2:
      KUCHI_SA(pP_ptr, 3) += 0x20 + ((Rnd() & 0xff) << 2) * (1 - ((EM36_FP(pEm)->T2 & 1) << 1));
      if (KUCHI_SA(pP_ptr, 3) > 8000) {
        KUCHI_SA(pP_ptr, 3) = 8000;
      }
      if (KUCHI_SA(pP_ptr, 3) < -5000) {
        KUCHI_SA(pP_ptr, 3) = -5000;
      }
      if (++EM36_FP(pEm)->T2 > 300) {
        EM36_FP(pEm)->R1 = 3;
      }
      Bit = 0x1fa0;
      if (EM36_FP(pEm)->T2 > 150) {
        Bit = 0x17d0;
      }
      if (EM36_FP(pEm)->T2 > 250) {
        Bit = 0xfd0;
      }
      if (EM36_FP(pEm)->T2 & 1) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0x80 - (Rnd() & 0xff);
        Sv.vy = 0x80 - (Rnd() & 0xff);
        Sv.vz = 0x80 - (Rnd() & 0xff);
        Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) + (Rnd() & 0x10), Bit + ((Rnd() & 0xff) << 2)), pEm->Cdir_y,
                 &pP[4].Workm, &Sv);
      }
      break;
    case 3:
      KUCHI_SA(pP_ptr, 3) += 0x40;
      if (KUCHI_SA(pP_ptr, 3) > 12000) {
        EM36_FP(pEm)->R1 = 4;
      }
      break;
    case 4:
      KUCHI_SA(pP_ptr, 3) -= 0x80;
      if (KUCHI_SA(pP_ptr, 3) < 0) {
        EM36_FP(pEm)->R1 = 5;
      }
      break;
    case 5:
      break;
  }
}

void Em36_set_em37_all(ulong R) {
  GLOBAL *pG = &G;

  R = Swap32(R);
  *(ulong *)&pG->pEnemy[3]->Routine_0 = R;
  *(ulong *)&pG->pEnemy[4]->Routine_0 = R;
  *(ulong *)&pG->pEnemy[5]->Routine_0 = R;
  *(ulong *)&pG->pEnemy[6]->Routine_0 = R;
}

void Em36_set_em37_1set(long No, ulong R) {
  ENEMY_WORK *pE = G.pEnemy[No + 3];

  *(ulong *)&pE->Routine_0 = Swap32(R);
}

void Em36_mv_quake(ENEMY_WORK *pEm) {
  EM36_FP(pEm)->Q0_t &= ~1;
  EM36_FP(pEm)->Q1_t &= ~1;
  if (EM36_FP(pEm)->Q_timer) {
    EM36_FP(pEm)->Q_timer--;
    EM36_FP(pEm)->Q0_t |= 1;
    Rumble_set(3, 100, 0);
    Rumble_ramp(20, 100, 0, 3);
  }
  if (pEm->Spd_x > 120) {
    EM36_FP(pEm)->Q1_t |= 1;
    Rumble_set(3, 150, 0);
    Rumble_ramp(30, 150, 0, 3);
  }
  if (pEm->Spd_x > 20) {
    EM36_FP(pEm)->Q0_t |= 1;
    Rumble_set(3, 100, 0);
    Rumble_ramp(20, 100, 0, 3);
  }
  if (!EM36_FP(pEm)->Q0_t) {
    G.Status_flg &= ~STAT_QUAKE1;
  } else {
    G.Status_flg |= STAT_QUAKE1;
  }
  if (!EM36_FP(pEm)->Q1_t) {
    G.Status_flg &= ~STAT_QUAKE2;
  } else {
    G.Status_flg |= STAT_QUAKE2;
  }
}

void Em36_core_set_dest(uchar No, short D_x, short D_y) {
  MEDAMA *pMe;

  pMe = &Em36_Me[No];
  pMe->Tate_d = D_x;
  pMe->Yoko_d = D_y;
}

void Em36_core_me_mv(ENEMY_WORK *pEm, uchar No) {
  PARTS_W *pP_ptr;
  short Tmp_t;
  short Tmp_y;
  MEDAMA *pMe;

  pMe = &Em36_Me[No];
  Tmp_t = pMe->Tate_a;
  Tmp_y = pMe->Yoko_a;
  pP_ptr = &pEm->pSin_parts_ptr[pMe->Parts_no];
  if (pMe->Tate > pMe->Tate_d) {
    pMe->Tate_a = -1;
  }
  if (pMe->Tate < pMe->Tate_d) {
    pMe->Tate_a = 1;
  }
  if (pMe->Yoko > pMe->Yoko_d) {
    pMe->Yoko_a = -1;
  }
  if (pMe->Yoko < pMe->Yoko_d) {
    pMe->Yoko_a = 1;
  }
  if (-pMe->Tate_a == Tmp_t) {
    pMe->Tate_mv = pMe->Tate_mv * 2 / 3;
  }
  if (-pMe->Yoko_a == Tmp_y) {
    pMe->Yoko_mv = pMe->Yoko_mv * 2 / 3;
  }
  if (pMe->Tate == pMe->Tate_d && abs(pMe->Tate_mv) < 3) {
    pMe->Tate = pMe->Tate_d;
    pMe->Tate_a = 0;
    pMe->Tate_mv = 0;
  }
  if (pMe->Yoko == pMe->Yoko_d && abs(pMe->Yoko_mv) < 3) {
    pMe->Yoko = pMe->Yoko_d;
    pMe->Yoko_a = 0;
    pMe->Yoko_mv = 0;
  }
  pMe->Tate_mv += pMe->Tate_a;
  pMe->Yoko_mv += pMe->Yoko_a;
  Tmp_t = pMe->Tate;
  Tmp_y = pMe->Yoko;
  pMe->Tate += pMe->Tate_mv;
  pMe->Yoko += pMe->Yoko_mv;
  if (pMe->Tate > pMe->T_max) {
    pMe->Tate = pMe->T_max;
  }
  if (pMe->Tate < pMe->T_min) {
    pMe->Tate = pMe->T_min;
  }
  if (pMe->Yoko > pMe->Y_max) {
    pMe->Yoko = pMe->Y_max;
  }
  if (pMe->Yoko < pMe->Y_min) {
    pMe->Yoko = pMe->Y_min;
  }
  Tmp_t = pMe->Tate - Tmp_t;
  Tmp_y = pMe->Yoko - Tmp_y;
  Texture_Move_uv(pP_ptr, Tmp_y, Tmp_t, Me_tex_no);
}

void Em36_die_wait(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;

  if (!(EM36_FP(pEm)->Etc_flg & EM36_ETC_DIE_PENDING)) {
    return;
  }
  if (EM36_FP(pEm)->Etc_flg & EM36_ETC_BUSY) {
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    if (!(pEm->Move_cnt & 7)) {
      pP_ptr = &pEm->pSin_parts_ptr[0];
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pP_ptr = &pEm->pSin_parts_ptr[4];
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pP_ptr = &pEm->pSin_parts_ptr[5];
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
    if ((pEm->Move_cnt & 7) == 4) {
      pP_ptr = &pEm->pSin_parts_ptr[6];
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pP_ptr = &pEm->pSin_parts_ptr[1];
      Sv.vx += 1200;
      Sv.vy += 400;
      Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
  }
}
