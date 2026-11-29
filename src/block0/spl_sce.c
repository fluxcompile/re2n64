#include "common/common.h"
#include "block0/spl.h"

extern SCA_DATA *pStairs;

uchar Spl_sce_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce0e(void);
void Spl_sce0f(void);
void Spl_sce10(void);
void Spl_sce11(void);
void Spl_sce12(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce13(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce14(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce15(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sce20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv07();
void Aida_mv08();
void Aida_mv09();
uchar Subpl_walk[32][2] = {
  {20, 16},
  {70, 48},
  {20, 16},
  {70, 48},
  {60, 48},
  {50, 48},
  {60, 48},
  {65, 48},
  {60, 48},
  {65, 48},
  {30, 16},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {50, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {75, 48},
  {70, 48},
  {50, 48}
};
uchar Subpl_back[32][2] = {
  {25, 16},
  {55, 48},
  {25, 16},
  {55, 48},
  {55, 48},
  {35, 48},
  {55, 48},
  {55, 48},
  {55, 48},
  {55, 48},
  {25, 16},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {35, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {70, 48},
  {55, 48},
  {35, 48}
};
uchar Subpl_dir[32][2] = {
  {0, 32}, {0, 88}, {0, 32}, {0, 88}, {0, 88}, {0, 80}, {0, 88}, {0, 88},
  {0, 88}, {0, 88}, {0, 32}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 80},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 88}, {0, 80},
};
uchar Subpl_ato[32][2] = {
  {10, 8},
  {45, 48},
  {10, 8},
  {45, 48},
  {40, 48},
  {30, 40},
  {40, 48},
  {40, 40},
  {40, 40},
  {40, 40},
  {10, 8},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {30, 40},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {40, 48},
  {45, 48},
  {30, 40}
};
uchar Subpl_run[32][2] = {
  {30, 30},
  {220, 72},
  {30, 30},
  {220, 72},
  {190, 72},
  {120, 64},
  {190, 72},
  {170, 72},
  {160, 60},
  {170, 72},
  {30, 30},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {120, 64},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {200, 72},
  {220, 72},
  {120, 64}
};
uchar Em4a_zobiparts_tbl_8011B6B0[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};
void (*Spl_sce[33])() = {
  Spl_sce00, Spl_sce01, Spl_sce02, Spl_sce03, Spl_sce04, Spl_sce05, Spl_sce06, Spl_sce07, Spl_sce08, Spl_sce09,
  Spl_sce0a, Spl_sce0b, Spl_sce0c, Spl_sce0d, Spl_sce0e, Spl_sce0f, Spl_sce10, Spl_sce11, Spl_sce12, Spl_sce13,
  Spl_sce14, Spl_sce15, Aida_mv08, Aida_mv09, Aida_mv08, Aida_mv09, Aida_mv07, 0, 0, 0, 0, 0, Spl_sce20
};
ulong D_8011B744[3] = {
  0x00000000, 0x00000000, 0x00000000
};

static inline int Flg_chk(int Flg) {
  return Flg != 0;
}

static const PL_WALK_MOT_T Pl_walk_mot_init = {
    {SPL_SUB0_MOT_WALK, SPL_SUB0_MOT_WALK_CAUTION, SPL_SUB0_MOT_WALK_DANGER}};

void Spl_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  VECTOR Tv0;

  if (pEm->Id < 16) {
    if (!(pEm->Type & TYPE_SCE)) {
      pEm->Type |= (TYPE_SCE | TYPE_DIRECT);
    }
    if (!(pEm->Type & TYPE_DIRECT)) {
      Tv0.vx = pEm->Sce_free2;
      Tv0.vz = pEm->Sce_free3;
      Tv0.vy = 0;
      Root_ck(pEm, &Tv0, 0, 0);
    }
  }
  if (pEm->Id >= 16 && pEm->Id < 32) {
    Kan = (ulong)pEm->pKan_t_ptr;
    Seq = (ulong)pEm->pSeq_t_ptr;
  }
  if (pEm->Sce_flg & SCEF_HALF_SPEED) {
    if (pEm->Sce_flg & SCEF_ODD_FRAME) {
      goto skip;
    }
  }
  (*Spl_sce[pEm->Routine_1])(pEm, Kan, Seq);
skip:
  pEm->Sce_flg ^= SCEF_ODD_FRAME;
  if (pEm->Sce_flg & SCEF_PIN_FOOT0) {
    Foot_set_pl(pEm, 0, 0);
  }
  if (pEm->Sce_flg & SCEF_PIN_FOOT1) {
    Foot_set_pl(pEm, 0, 1);
  }
}

void Spl_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv00(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr);
}

void Spl_sce01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv00(pEm, Kan, Seq);
}

void Spl_sce02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv00(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr);
}

void Spl_sce03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv00(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr);
}

void Spl_sce04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PL_WALK_MOT_T Pl_walk_mot = Pl_walk_mot_init;

  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Id < 16) {
        pEm->Spd_x = Subpl_walk[pEm->Id + 16][0];
      } else {
        pEm->Spd_x = Subpl_walk[pEm->Id - 64][0];
      }
      pEm->Spd_z = 0;
      *(int *)&pEm->Move_no = (Pl_walk_mot.v[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      if (Spl_sce_mv01(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      Oma_Spl_updown_ck(pEm);
      if (Spl_sce_mv02(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        Flg_on(G.Room_flg, pEm->Set_flg_no);
        pEm->Routine_1 = SPL_SCE_IDLE;
        pEm->Routine_2 = 0;
        if (pEm->Sce_flg & SCEF_LOOP) {
          pEm->Routine_1 = SPL_SCE_WALK_TO;
          pEm->Routine_2 = 2;
        }
      }
      break;
  }
}

void Spl_sce05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PL_WALK_MOT_T Pl_walk_mot = Pl_walk_mot_init;
  uchar Pl_run_mot[3] = {SPL_SUB0_MOT_RUN, SPL_SUB0_MOT_RUN_CAUTION, SPL_SUB0_MOT_RUN_DANGER};

  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Id < 16) {
        pEm->Spd_x = Subpl_run[pEm->Id + 16][0];
      } else {
        pEm->Spd_x = Subpl_run[pEm->Id - 64][0];
      }
      pEm->Spd_z = 0;
      *(int *)&pEm->Move_no = (Pl_walk_mot.v[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      if (Spl_sce_mv01(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        *(int *)&pEm->Move_no = (Pl_run_mot[0] << 24) + 0x700;
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      Oma_Spl_updown_ck(pEm);
      if (Spl_sce_mv02(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        Flg_on(G.Room_flg, pEm->Set_flg_no);
        pEm->Routine_1 = SPL_SCE_IDLE;
        pEm->Routine_2 = 0;
        if (pEm->Sce_flg & SCEF_LOOP) {
          pEm->Routine_1 = SPL_SCE_RUN_TO;
          pEm->Routine_2 = 2;
        }
      }
      break;
  }
}

void Spl_sce06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ushort Pl_taiki_mot[3] = {SPL_SUB0_MOT_IDLE, SPL_SUB0_MOT_IDLE_CAUTION, SPL_SUB0_MOT_IDLE_DANGER};

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_taiki_mot[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      break;
  }
}

void Spl_sce07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Id < 16) {
        pEm->Spd_x = -Subpl_back[pEm->Id + 16][0];
      } else {
        pEm->Spd_x = -Subpl_back[pEm->Id - 64][0];
      }
      *(int *)&pEm->Move_no = (SPL_MOT_BACK_WALK << 24) + 0x700;
      pEm->Spd_z = 0;
      pEm->Routine_2 = 1;
    case 1:
      break;
    default:
      return;
  }
  if (Spl_sce_mv02(pEm, Kan, Seq)) {
    Flg_on(G.Room_flg, pEm->Set_flg_no);
    pEm->Routine_1 = SPL_SCE_IDLE;
    pEm->Routine_2 = 0;
    if (pEm->Sce_flg & SCEF_LOOP) {
      pEm->Routine_1 = SPL_SCE_BACK_WALK;
      pEm->Routine_2 = 2;
    }
  }
}

void Spl_sce08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Id < 16) {
        pEm->Spd_x = -Subpl_ato[pEm->Id + 16][0];
        pEm->Spd_y = -Subpl_ato[pEm->Id + 16][0] >> 16;
      } else {
        pEm->Spd_x = -Subpl_ato[pEm->Id - 64][0];
        pEm->Spd_y = -Subpl_ato[pEm->Id - 64][0] >> 16;
      }
      *(int *)&pEm->Move_no = (SPL_MOT_BACK_AWAY << 24) + 0x700;
      pEm->Spd_z = 0;
      pEm->Routine_2 = 1;
    case 1:
      break;
    default:
      return;
  }
  if (Spl_sce_mv02(pEm, Kan, Seq)) {
    Flg_on(G.Room_flg, pEm->Set_flg_no);
    pEm->Routine_1 = SPL_SCE_IDLE;
    pEm->Routine_2 = 0;
    if (pEm->Sce_flg & SCEF_LOOP) {
      pEm->Routine_1 = SPL_SCE_BACK_AWAY;
      pEm->Routine_2 = 2;
    }
  }
}

void Spl_sce09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Ret;
  PL_WALK_MOT_T Pl_walk_mot = Pl_walk_mot_init;

  switch (pEm->Routine_2) {
    case 0:
      *(int *)&pEm->Move_no = (Pl_walk_mot.v[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      break;
    default:
      return;
  }
  Ret = Spl_sce_mv01(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr);
  if (Ret) {
    Flg_on(G.Room_flg, pEm->Set_flg_no);
    pEm->Routine_1 = SPL_SCE_IDLE;
    pEm->Routine_2 = 0;
    if (pEm->Sce_flg & SCEF_LOOP) {
      pEm->Routine_1 = SPL_SCE_TURN_TO;
      pEm->Routine_2 = 2;
    }
  }
}

void Spl_sce0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv04(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr);
}

void Spl_sce0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv04(pEm, Kan, Seq);
}

void Spl_sce0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv04(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr);
}

void Spl_sce0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sce_mv04(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr);
}

void Spl_sce0e(void) {
}

void Spl_sce0f(void) {
}

void Spl_sce10(void) {
}

void Spl_sce11(void) {
}

void Spl_sce12(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PL_WALK_MOT_T Pl_walk_mot = Pl_walk_mot_init;

  switch (pEm->Routine_2) {
    case 0:
      if (pEm->Id < 16) {
        pEm->Spd_x = Subpl_walk[pEm->Id + 16][0];
      } else {
        pEm->Spd_x = Subpl_walk[pEm->Id - 64][0];
      }
      pEm->Spd_z = 0;
      *(int *)&pEm->Move_no = (Pl_walk_mot.v[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      if (Spl_sce_mv01(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      if (((pEm->Sca_info >> 16) & 0x10) && Sca_hit_stairs(pEm, 450, pStairs)) {
        break;
      }
      if (Spl_sce_mv02(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr)) {
        Flg_on(G.Room_flg, pEm->Set_flg_no);
        pEm->Routine_1 = SPL_SCE_IDLE;
        pEm->Routine_2 = 0;
        if (pEm->Sce_flg & SCEF_LOOP) {
          pEm->Routine_1 = SPL_SCE_STAIRS_WALK_TO;
          pEm->Routine_2 = 2;
        }
      }
      break;
  }
}

void Spl_sce13(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Spl_sce14(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Spl_sce15(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Ret;
  PL_WALK_MOT_T Pl_walk_mot = Pl_walk_mot_init;

  switch (pEm->Routine_2) {
    case 0:
      *(int *)&pEm->Move_no = (Pl_walk_mot.v[0] << 24) + 0x700;
      pEm->Routine_2 = 1;
    case 1:
      break;
    default:
      return;
  }
  Ret = Spl_sce_mv03(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr);
  if (Ret) {
    Flg_on(G.Room_flg, pEm->Set_flg_no);
    pEm->Routine_1 = SPL_SCE_IDLE;
    pEm->Routine_2 = 0;
    if (pEm->Sce_flg & SCEF_LOOP) {
      pEm->Routine_1 = SPL_SCE_TURN_DIR;
      pEm->Routine_2 = 2;
    }
  }
}

void Spl_sce16(void) {
}

void Spl_sce17(void) {
}

void Spl_sce18(void) {
}

void Spl_sce20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  uchar Em10_pldie00_mot[2] = {15, 17};

  switch (pEm->Routine_2) {
    case 0:
      *(int *)&pEm->Move_no = (SPL_SUB1_MOT_DIE_FACE_UP << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0x800;
      pEm->Timer2 = 6;
      pEm->Timer3 = 6;
      pEm->Neck_flg |= NECK_OFF;
    case 1:
      break;
    case 2:
    default:
      return;
  }
  if (pEm->Timer2) {
    pEm->Timer2--;
    pEm->Pos_y += 50;
  }
  if (!pEm->Timer2 && pEm->Timer3) {
    pEm->Timer3--;
    pEm->Pos_y -= 50;
  }
  pEm->Cdir_y += pEm->Timer0;
  Null_pos_set(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, 0);
  pEm->Cdir_y -= pEm->Timer0;
  pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(16));
  if (pEm->Move_cnt >= 41 && pEm->Move_cnt < 99 && !(pEm->Move_cnt & 1)) {
    pP_ptr = &pEm->pSin_parts_ptr[8];
    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 0x400), Rnd() << 4, &pP_ptr->Workm, &Sv);
  }
  if (pEm->Move_cnt >= 100 && pEm->Move_cnt < 105) {
    pP_ptr = &pEm->pSin_parts_ptr[8];
    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[8];
    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1400), Rnd() << 4, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[8];
    pP_ptr->Be_flg |= PARTS_COLOR_CH;
    COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
    COLOR_CH_FP(pP_ptr)->Color2 = 0x202030;
    pP_ptr = pEm->pSin_parts_ptr;
    COLOR_CH_FP(pP_ptr)->Color1 = 0x80;
    COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
    pP_ptr->Be_flg |= PARTS_COLOR_CH;
  }
}

void Spl_sce_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Hokan_flg = 7;
      if (pEm->Sce_flg & SCEF_NO_BLEND) {
        pEm->Hokan_flg = 0;
      }
    case 1:
      if (Joint_move(pEm, Kan, Seq, Flg_chk(pEm->Sce_flg & SCEF_REVERSE) << 16 | 0x200)) {
        pEm->Routine_2 = 2;
        if (pEm->Sce_flg & SCEF_LOOP) {
          pEm->Routine_2 = 1;
        }
        pEm->Cdir_y += pEm->Sce_free1;
      } else {
        if ((pEm->Sce_flg & SCEF_DOUBLE_SPEED) &&
            Joint_move(pEm, Kan, Seq, Flg_chk(pEm->Sce_flg & SCEF_REVERSE) << 16 | 0x200)) {
          pEm->Routine_2 = 2;
          if (pEm->Sce_flg & SCEF_LOOP) {
            pEm->Routine_2 = 1;
          }
          pEm->Cdir_y += pEm->Sce_free1;
        }
        pEm->Cdir_y += pEm->Sce_free0;
      }
      break;
    case 2:
      break;
  }
}

uchar Spl_sce_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Flg;

  Flg = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 350);
  if (Flg == 0) {
    return 1;
  }
  Goto00(pEm, pEm->Dest_x, pEm->Dest_z, pEm->Sce_free0);
  if (*pEm->pNow_seq & SEQF_STEP) {
    Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
    G.Room_player_flg |= ROOM_PL_WALK;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  return 0;
}

uchar Spl_sce_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Goto00(pEm, pEm->Dest_x, pEm->Dest_z, (1 - ((ushort)pEm->Spd_x >> 15) * 2) * pEm->Sce_free0);
  Add_speedXZ(pEm, 0);
  if (*pEm->pNow_seq & SEQF_STEP) {
    if (pEm->Routine_1 == SPL_SCE_RUN_TO) {
      Snd_se_walk(1, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
      G.Room_player_flg |= ROOM_PL_RUN;
    } else {
      Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
      G.Room_player_flg |= ROOM_PL_WALK;
    }
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  return SquareRoot0((pEm->Pos_x - pEm->Dest_x) * (pEm->Pos_x - pEm->Dest_x) +
                     (pEm->Pos_z - pEm->Dest_z) * (pEm->Pos_z - pEm->Dest_z)) < 100;
}

uchar Spl_sce_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Flg;

  Flg = Goto01_ck(pEm, pEm->Dest_x, 128);
  if (Flg == 0) {
    return 1;
  }
  Goto01(pEm, pEm->Dest_x, pEm->Dest_z);
  if (*pEm->pNow_seq & SEQF_STEP) {
    Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
    G.Room_player_flg |= ROOM_PL_WALK;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  return 0;
}

void Spl_sce_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Hokan_flg = 7;
      if (pEm->Sce_flg & SCEF_NO_BLEND) {
        pEm->Hokan_flg = 0;
      }
      if (pEm->Sce_flg & SCEF_START_IN_PLACE) {
        Spd_get(pEm, Kan, Seq, Flg_chk(pEm->Sce_flg & SCEF_REVERSE));
      }
    case 1:
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_WALK;
      }
      Spd_get(pEm, Kan, Seq, Flg_chk(pEm->Sce_flg & SCEF_REVERSE));
      if (Joint_move(pEm, Kan, Seq, (Flg_chk(pEm->Sce_flg & SCEF_REVERSE)) << 16 | 0x200)) {
        pEm->Routine_2 = 2;
        if (pEm->Sce_flg & SCEF_LOOP) {
          pEm->Routine_2 = 1;
        }
        pEm->Cdir_y += pEm->Sce_free1;
        Add_speedXYZ(pEm, 0, 0);
      } else {
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Sce_flg & SCEF_DOUBLE_SPEED) {
          if (Joint_move(pEm, Kan, Seq, (Flg_chk(pEm->Sce_flg & SCEF_REVERSE)) << 16 | 0x200)) {
            pEm->Routine_2 = 2;
            if (pEm->Sce_flg & SCEF_LOOP) {
              pEm->Routine_2 = 1;
            }
            pEm->Cdir_y += pEm->Sce_free1;
          }
          Add_speedXYZ(pEm, 0, 0);
        }
        pEm->Cdir_y += pEm->Sce_free0;
      }
      break;
    case 2:
      break;
  }
}
