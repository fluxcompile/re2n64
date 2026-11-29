#include "common/common.h"
#include "block10/em10.h"

ushort Em10_life[16] = {
  0x0050, 0x005E, 0x0080, 0x004B, 0x003C, 0x005F, 0x003A, 0x004B,
  0x0032, 0x0053, 0x004F, 0x0042, 0x0050, 0x0041, 0x0052, 0x0041,
};

ushort Em10_life_easy[16] = {
  0x0036, 0x001C, 0x0036, 0x0036, 0x0046, 0x0028, 0x0036, 0x0064,
  0x0028, 0x0036, 0x0046, 0x0036, 0x0036, 0x0046, 0x0036, 0x0028,
};

ushort Em23_life = 240;

ushort Em23_life_easy = 240;

ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};

ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};

ushort Em2b_life = 250;

ushort Em2b_life_easy = 200;

uchar Subpl_walk_8016E000[32][2] = {
  {20, 16}, {70, 48}, {20, 16}, {70, 48}, {60, 48}, {50, 48}, {60, 48}, {65, 48},
  {60, 48}, {65, 48}, {30, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {50, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {75, 48}, {70, 48}, {50, 48},
};

uchar Subpl_back_8016E040[32][2] = {
  {25, 16}, {55, 48}, {25, 16}, {55, 48}, {55, 48}, {35, 48}, {55, 48}, {55, 48},
  {55, 48}, {55, 48}, {25, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {35, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {70, 48}, {55, 48}, {35, 48},
};

uchar Subpl_dir_8016E080[32][2] = {
  {0, 32}, {0, 88}, {0, 32}, {0, 88}, {0, 88}, {0, 80}, {0, 88}, {0, 88},
  {0, 88}, {0, 88}, {0, 32}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 80},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 88}, {0, 80},
};

uchar Subpl_ato_8016E0C0[32][2] = {
  {10, 8}, {45, 48}, {10, 8}, {45, 48}, {40, 48}, {30, 40}, {40, 48}, {40, 40},
  {40, 40}, {40, 40}, {10, 8}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {30, 40},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {40, 48}, {45, 48}, {30, 40},
};

uchar Subpl_run_8016E100[32][2] = {
  {30, 30}, {220, 72}, {30, 30}, {220, 72}, {190, 72}, {120, 64}, {190, 72}, {170, 72},
  {160, 60}, {170, 72}, {30, 30}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {120, 64},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {200, 72}, {220, 72}, {120, 64},
};

uchar Em4a_zobiparts_tbl_8016E140[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};

void (*Em10_routine_0[9])() = {
  Em10_Init,
  Em10_Move,
  Em10_Damage,
  Em10_Die,
  Spl_Scenario,
  0,
  0,
  Em10_Dead,
  Em10_Scenario,
};

void (*Em10_Move_type[14])() = {
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
  Em10_Move_type00, Em10_Move_type01,
};

void (*Em10_mv_br_type00[16])() = {
  Em10_mv00_br, Em10_mv01_br,
  Em10_mv02_br, Em10_mv03_br,
  Em10_mv05_br, Em10_mv06_br,
  Em10_mv08_br, Em10_mv07_br,
  Em10_mv0a_br, Em10_mv0b_br,
  Em10_mv0c_br, Em10_mv0d_br,
  Em10_mv0e_br, Em10_mv0f_br,
  Em10_mv10_br, Em10_mv11_br,
};

void (*Em10_mv_type00[16])() = {
  Em10_mv00, Em10_mv01,
  Em10_mv02, Em10_mv03,
  Em10_mv05, Em10_mv06,
  Em10_mv08, Em10_mv07,
  Em10_mv0a, Em10_mv0b,
  Em10_mv0c, Em10_mv0d,
  Em10_mv0e, Em10_mv0f,
  Em10_mv10, Em10_mv11,
};

void (*Em10_mv_br_type01[3])() = {
  Em10_mv04_br,
  Em10_mv03_br,
  Em10_mv09_br,
};

void (*Em10_mv_type01[3])() = {
  Em10_mv04,
  Em10_mv03,
  Em10_mv09,
};

ushort Em10_walk_rnd[32] = {
  0x00BE, 0x8032, 0x0096, 0x8040, 0x006E, 0x8040, 0x00B4, 0x8034,
  0x008C, 0x8034, 0x0078, 0x803A, 0x0096, 0x804E, 0x008C, 0x8032,
  0x0096, 0x803E, 0x0096, 0x8048, 0x006E, 0x8046, 0x0078, 0x804A,
  0x00B4, 0x8022, 0x006E, 0x8034, 0x00C8, 0x8042, 0x00B4, 0x8042,
};

void (*Em10_dm[18][9])() = {
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0},
  {Em10_dm05, Em10_dm02, 0, Em10_dm05, Em10_dm01, 0, Em10_dm05, Em10_dm00, 0},
  {Em10_dm05, Em10_dm02, 0, Em10_dm05, Em10_dm01, 0, Em10_dm05, Em10_dm01, 0},
  {Em10_dm05, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00},
  {Em10_dm01, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00},
  {Em10_dm01, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00},
  {Em10_dm05, Em10_dm04, 0, Em10_dm05, Em10_dm04, 0, Em10_dm05, Em10_dm04, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {Em10_dm08, Em10_dm08, 0, Em10_dm08, Em10_dm08, 0, Em10_dm08, Em10_dm08, 0},
  {Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0, Em10_dm00, Em10_dm00, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0},
  {Em10_dm08, Em10_dm08, 0, Em10_dm08, Em10_dm08, 0, Em10_dm08, Em10_dm08, 0},
};

void (*Em10_haidm[18])() = {
  Em10_dm06, Em10_dm06, Em10_dm06,
  Em10_dm06, Em10_dm06, Em10_dm06,
  Em10_dm06, Em10_dm06, Em10_dm06,
  Em10_dm06, Em10_dm06, Em10_dm06,
  Em10_dm06, Em10_dm06, Em10_dm06,
  Em10_dm06, Em10_dm06, Em10_dm06,
};

uchar Em10_dm00_usonum[17] = {
  0x09, 0x0F, 0x0F, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00,
};

void (*Em10_die[18][9])() = {
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_dm05, Em10_die03, 0, Em10_dm05, Em10_die03, 0, Em10_dm05, Em10_die03, 0},
  {Em10_dm05, Em10_die03, 0, Em10_dm05, Em10_die03, 0, Em10_dm05, Em10_die03, 0},
  {Em10_dm05, Em10_dm02, 0, Em10_dm05, Em10_die00, 0, Em10_dm05, Em10_die00, 0},
  {Em10_dm05, Em10_die02, 0, Em10_dm05, Em10_die04, 0, Em10_dm05, Em10_die00, 0},
  {Em10_dm05, Em10_die02, Em10_die02, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00},
  {Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00},
  {Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00},
  {Em10_die00, Em10_die04, 0, Em10_die00, Em10_die04, 0, Em10_die00, Em10_die04, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
  {Em10_dm05, Em10_die02, 0, Em10_dm05, Em10_die04, 0, Em10_dm05, Em10_die00, 0},
  {Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0, Em10_die00, Em10_die00, 0},
};

void (*Em10_haidie[18])() = {
  Em10_die01, Em10_die01, Em10_die01,
  Em10_die01, Em10_die01, Em10_die01,
  Em10_die01, Em10_die01, Em10_die01,
  Em10_die01, Em10_die01, Em10_die01,
  Em10_die01, Em10_die01, Em10_die01,
  Em10_die01, Em10_die01, Em10_die01,
};

void (*Em10_sce[5])() = {
  Em10_sce00,
  Em10_sce01,
  Em10_sce02,
  Em10_sce03,
  Em10_sce04,
};

void (*Pldamage_Em10_tbl[4])() = {
  Em10_pldm00,
  Em10_pldm00,
  Em10_pldm02,
  Em10_pldm02,
};

void (*Pldie_Em10_tbl[2])() = {
  Em10_pldie00,
  Em10_pldie00,
};

ulong D_8016E864[3] = {0};
uchar Em10_pldm00_hajiki[4] = {0};
uchar Em10_hajiki_no = 0;

const char Str_TM_RT_8016DCE0[] = "TM_RT: Warning: %x vs %x\n";

static inline short Flg_chk(ulong Flg) {
  return Flg != 0;
}

void Em110(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  VECTOR *pTv;

  pTv = (VECTOR *)&G.Player.Pos_x;
  if (G.Status_flg & STAT_SUB_PLAYER) {
    if ((pEm->L_spl & 0xc0000000) == 0x40000000) {
      pTv = (VECTOR *)&G.pEnemy[1]->Pos_x;
    }
    if ((uchar)Guide_check(pTv->vx, pTv->vz) == 0xff) {
      pTv = (VECTOR *)&G.Player.Pos_x;
    }
  }
  Root_ck(pEm, pTv, EM10_FP(pEm)->Rnd_area, 0);
  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Type & EM10_TYPE_CRAWL || (EM10_FP(pEm)->Etc_flg & EM10_ETC_DOWN)) {
    pEm->Be_flg |= BE_JTG_LOW;
  }
  if ((pEm->Be_flg & (BE_JTG_MID | BE_JTG_LOW)) == 0x4000000) {
    pEm->Be_flg |= BE_JTG_LOW;
    if ((G.Player.Type & 0xfff) != ITEM_SPARKSHOT && (G.Player.Type & 0xfff) != ITEM_GATLING_GUN) {
      if (G.Player.Status_flg & ACT_AIM_UP && G.Player.Pos_y - 1500 < pEm->Pos_y) {
        pEm->Be_flg &= ~BE_JTG_LOW;
      }
      if (G.Player.Status_flg & ACT_AIM_LEVEL && G.Player.Pos_y - 1000 < pEm->Pos_y) {
        pEm->Be_flg &= ~BE_JTG_LOW;
      }
    }
  }
  if (EM10_FP(pEm)->Dam_s) {
    EM10_FP(pEm)->Dam_s--;
  }
  if (EM10_FP(pEm)->Atk_wait) {
    EM10_FP(pEm)->Atk_wait--;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  if (EM10_FP(pEm)->Hanare_cnt) {
    EM10_FP(pEm)->Hanare_cnt--;
    G.Room_enemy_flg |= 0x100;
  }
  (*Em10_routine_0[pEm->Routine_0])(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
  Em10_ude_down(pEm);
  EM10_FP(pEm)->A_timer++;
  pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
  pEm->Neck_flg &= ~NECK_NO_YAW;
  if (pEm->Type & TYPE_SCE || (EM10_FP(pEm)->Etc_flg & EM10_ETC_LYING)) {
    pEm->Neck_flg |= NECK_NO_YAW;
  }
  Rot_neck_em(pEm, pEm->Cdir_y);
  Em10_Kahannsin_walk(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr);
  if (pEm->Water && G.Player.Life >= 0) {
    pP_ptr = pEm->pSin_parts_ptr;
    if (pP_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xf) == 1 && pEm->Spd_x > 10) {
      Em10_water(pEm);
    }
    if ((*pEm->pNow_seq & SEQF_EM_SE_FIELD) == SEQF_EM_SE_ID(0)) {
      Em10_water(pEm);
    }
    if ((*pEm->pNow_seq & SEQF_EM_SE_FIELD) == SEQF_EM_SE_ID(EM10_SE_THUD)) {
      Em10_water(pEm);
    }
  }
  Em10_Kubigoro(pEm);
  EM10_FP(pEm)->Old_r = *(ulong *)&pEm->Routine_0;
  Em_seq_sound(pEm);
  Oba_ck_em(pEm);
  Sca_ck_em(pEm, 0x400);
}

void Em10_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  ulong Tex;
  uchar Em10_walk_no[8] = {
    EM10_MAIN_MOT_WALK_A, EM10_MAIN_MOT_WALK_B, EM10_MAIN_MOT_WALK_A, EM10_MAIN_MOT_WALK_B,
    EM10_MAIN_MOT_WALK_A, EM10_MAIN_MOT_WALK_B, EM10_MAIN_MOT_WALK_B, EM10_MAIN_MOT_WALK_A,
  };

  SET_ROUTINE(pEm, RT_MOVE, EM10_MV_IDLE, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = Em10_life[Rnd() >> (Rnd() & 3) & 0xf];
  if (G.System_flg & SYS_EASY) {
    pEm->Life = Em10_life_easy[Rnd() >> (Rnd() & 3) & 0xf];
  }
  if (!(G.System_flg & SYS_EASY) && G.Enemy_num < 4) {
    pEm->Life += 15;
  }
  pEm->D_life_u = 13;
  pEm->D_life_c = 13;
  pEm->D_life_d = 13;
  pEm->Neck_no = 8;
  pEm->Neck_flg = 0;
  pP_ptr = &pEm->pSin_parts_ptr[8];
  NECK_FP(pP_ptr)->Add_dir_y = 0x60;
  NECK_FP(pP_ptr)->Add_dir_z = 0x60;
  NECK_FP(pP_ptr)->L_rot_y = 0x200;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->L_rot_z = 0x138;
  EM10_FP(pEm)->Walk_no = Em10_walk_no[Rnd() >> (Rnd() & 3) & 7];
  EM10_FP(pEm)->Etc_flg = 0;
  EM10_FP(pEm)->Kahan_r0 = 0;
  EM10_FP(pEm)->Dm_r0 = 0;
  EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
  EM10_FP(pEm)->Hanare_cnt = 0;
  EM10_FP(pEm)->Die_r0 = 0;
  EM10_FP(pEm)->A_timer = 0;
  EM10_FP(pEm)->Dam_s = 0;
  EM10_FP(pEm)->Fire_c = 0;
  EM10_FP(pEm)->Ude_down = 0;
  EM10_FP(pEm)->Ude_down_r0 = 0;
  if (pEm->Id == 17) {
    pEm->Life = 250;
    EM10_FP(pEm)->Etc_flg |= EM10_ETC_FAST;
  }
  if (!((Rnd() >> (Rnd() & 3)) % 3)) {
    EM10_FP(pEm)->Etc_flg |= EM10_ETC_FAST;
    EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 32;
  }
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 500;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 500;
  pEm->Atd[0].W = 500;
  pEm->Atd[0].D = 500;
  pEm->Eff_at_r = 500;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  if (pEm->Id == 19) {
    pEm->Parts0_pos_y = 3686;
  }
  if (pEm->Id == 30) {
    pEm->Parts0_pos_y = 3686;
  }
  SET_MOTION(pEm, EM10_MOT_FALL_FORWARD, 0, 0, 0);
  if ((pEm->Type & 0x3f) == EM10_TYPE_LIE_FACE_UP) {
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_UP, 0, 0, 0);
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LIE, 0, 0);
    EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_LIE_FACE_DOWN) {
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 0, 0);
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LIE, 0, 0);
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_CORPSE_FACE_UP) {
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_UP, 0, 0, 0);
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LIE, 0, 0);
    pEm->Type = TYPE_SCE | EM10_TYPE_LIE_FACE_UP;
    pEm->Life = -1;
    EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
    pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_CORPSE_FACE_DOWN) {
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 0, 0);
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LIE, 0, 0);
    pEm->Type = TYPE_SCE | EM10_TYPE_LIE_FACE_DOWN;
    pEm->Life = -1;
    pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_WALK) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_EAT) {
    SET_MOTION(pEm, EM10_MOT_EAT_A, 0, 0, 0);
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_EAT, 0, 0);
  }
  if (pEm->Type & EM10_TYPE_CRAWL) {
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 0, 0);
    pEm->Atd[0].At_w = 200;
    pEm->Atd[0].At_d = 200;
    pEm->Atd[0].W = 200;
    pEm->Atd[0].D = 200;
    pEm->Atd[0].Ofs_y = -350;
    pEm->Atd[0].At_h = 350;
    pEm->Type |= TYPE_NO_TARGET;
    pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
    pEm->Life /= 2;
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_CRAWL) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_WAIT, 0, 0);
  }
  if ((pEm->Type & 0x3f) == EM10_TYPE_CRAWL_MOVING) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_MOVE, 0, 0);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  if ((pEm->Type & 0x3f) == EM10_TYPE_ROOM_EVENT) {
    pEm->Atd[0].Ofs_y = -350;
    pEm->Atd[0].At_h = 350;
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_ROOM_EVENT, 0, 0);
    EM10_FP(pEm)->Dm_r0 = 0;
    pEm->Atd[0].At_w = 0;
    pEm->Atd[0].At_d = 0;
    pEm->Atd[0].W = 0;
    pEm->Atd[0].D = 0;
    SET_MOTION(pEm, 0, 0, 0, 0);
    pEm->Damage_cnt |= DAMAGE_LOCK;
    pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
    EM10_FP(pEm)->Etc_flg = (EM10_FP(pEm)->Etc_flg & ~EM10_ETC_FACE_UP) | EM10_ETC_DOWN;
    pEm->Be_flg |= BE_NO_SCA;
    Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(16));
  }
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x2580190, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  if (pEm->Id == 18) {
    if (Rnd() & 1) {
      pP_ptr = &pEm->pSin_parts_ptr[8];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1e2);
    }
    if (!(Rnd() & 1)) {
      pP_ptr = &pEm->pSin_parts_ptr[0];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[16];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[1];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[2];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[4];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[5];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[6];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[7];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[9];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[10];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[11];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1e2);
      pP_ptr = &pEm->pSin_parts_ptr[12];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[13];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1e3);
      pP_ptr = &pEm->pSin_parts_ptr[14];
      Texture_Move(&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1e2);
    }
  }
  if (pEm->Id == 31) {
    if (!(pEm->Model_type & 0xc0)) {
      Tex = (Rnd() + (Rnd() << (Rnd() & 3))) % 3;
    }
    if (pEm->Model_type & 0x3f) {
      Tex = (pEm->Model_type & 0x3f) - 1;
    }
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[6];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[7];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Tex_tbl_set(pEm, pP_ptr, Tex);
  }
  if (pEm->Type & EM10_TYPE_BURNING) {
    Em10_Firedm(pEm);
  }
  pEm->pSin_parts_ptr[15].Be_flg = 0;
  pEm->pSin_parts_ptr[16].Be_flg = 0;
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em110;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em110;
}

void Em10_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em10_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em10_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em10_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em10_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em10_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em10_mv_br_type01[pEm->Routine_1])(pEm);
  (*Em10_mv_type01[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em10_mv00_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Dir0;
  short Dir1;

  LL = pEm->L_pl;
  Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 800);
  if (LL < 5000 && !Dir0 && (pEm->Status_flg & ACT_SEE_PL)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
  }
  if (LL < 3000 && Dir1 && (G.Room_player_flg & (ROOM_PL_AIM_GUN | ROOM_PL_RUN | ROOM_PL_SHOT)) &&
      (pEm->Status_flg & ACT_SEE_PL) && !(Rnd() & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
  }
  if (LL < 2000 && Dir0 && (pEm->Status_flg & ACT_SEE_PL) &&
      (G.Room_player_flg & (ROOM_PL_AIM_GUN | ROOM_PL_RUN | ROOM_PL_WALK | ROOM_PL_SHOT)) && (Rnd() & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
  }
}

void Em10_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Rnd() & 0x1f) << 16) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer0 = Rnd() + 150;
      pEm->Timer1 = Rnd() + 300;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (--pEm->Timer1 == -1) {
        if (!EM10_FP(pEm)->Dam_s && (Rnd() & 1)) {
          Snd_se_enem(EM10_SE_VOICE_B, pEm);
          EM10_FP(pEm)->Dam_s = 150;
        }
        pEm->Timer1 = Rnd() + 300;
      }
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      if (!pEm->Timer1 && !(Rnd() & 1)) {
        pEm->Routine_2 = 2;
      }
      if (!pEm->Timer0) {
        if (pEm->L_pl < 7500 && (pEm->Status_flg & ACT_SEE_PL)) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
        }
      }
      if (pEm->Timer0) {
        pEm->Timer0--;
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      pEm->Timer0 = Rnd() + 150;
      EM10_FP(pEm)->Rnd_area = Rnd_area();
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_ROAM;
    case 3:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (!--pEm->Timer0) {
        pEm->Routine_2 = 0;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_ROAM;
      }
      if (pEm->L_pl < 3000) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_ROAM;
      }
      if (pEm->L_pl < 7500 && (pEm->Status_flg & ACT_SEE_PL)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_ROAM;
      }
      break;
  }
}

void Em10_seq_sound(ENEMY_WORK *pEm) {
  ulong seq;
  ushort no;

  seq = *pEm->pNow_seq;
  if (seq & SEQF_EM_SE) {
    no = seq >> 28;
    if (no < 2) {
      Snd_se_enem(no, pEm);
    }
  }
}

void Em10_mv01_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Dir0;
  short Dir1;

  LL = pEm->L_pl;
  Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1300);
  if (!EM10_FP(pEm)->Atk_wait && (pEm->L_spl & 0xc0000000) && (pEm->L_spl & 0x3fffffff) < 2000 &&
      !Goto01_ck(pEm, pEm->Dir_spl, 0x100)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
    return;
  }
  if (!EM10_FP(pEm)->Atk_wait && !Dir1 && LL < 2000 && pEm->nFloor != G.Player.nFloor && !G.Player.Damage_cnt) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
  }
  if (pEm->Sce_free0 & (EM10_CUE_ROOM_LOOP | EM10_CUE_ROOM_LOOP_ALT) && (pEm->Sca_info & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_ROOM_LOOP, 0, 0);
  }
  if (LL < 3500 && Dir0 && (G.Room_player_flg & (ROOM_PL_AIM_GUN | ROOM_PL_RUN | ROOM_PL_SHOT)) && !(Rnd() & 3)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
  }
  if (LL < 2500 && Dir0 && (G.Room_player_flg & (ROOM_PL_AIM_GUN | ROOM_PL_RUN | ROOM_PL_WALK | ROOM_PL_SHOT)) &&
      !(Rnd() & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
  }
  if (G.Player.Id != PL_SHERRY) {
    if (LL < 1200 && !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->nFloor == G.Player.nFloor) {
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT) &&
          !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x100)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) &&
          !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x100)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
    }
  } else if (!EM10_FP(pEm)->Atk_wait && !Dir1 && LL < 2000 && !G.Player.Damage_cnt) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
  }
  if (G.Player.Life == -32768 && !Dir1 && LL < 1000) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_EAT, 6, 0);
    pEm->Type |= TYPE_SCE;
  }
}

void Em10_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      pEm->Timer3 = (Rnd() & 0xf) * 2;
      pEm->Timer0 = (Em10_walk_rnd[pEm->Timer3] & 0x7fff) + Rnd();
      pEm->Timer2 = (Rnd() & 0x1f) + 30;
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Move_cnt = Rnd() & 0x1f;
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Timer1 = (Rnd() >> 3) + 100;
    case 1:
      if (--pEm->Timer0 == -1) {
        if (++pEm->Timer3 > 31) {
          pEm->Timer3 = 0;
        }
        pEm->Timer0 = (Em10_walk_rnd[pEm->Timer3] & 0x7fff) + (Rnd() & 0x1f);
        pEm->Cdir_y += (Rnd() & 1) * 32 - 16;
      }
      if (pEm->L_pl > 5000) {
        Dir = 8 - (Em10_walk_rnd[pEm->Timer3] >> 15) * 16;
      } else {
        Dir = 8;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, Dir);
      if (pEm->Timer2-- == 0) {
        pEm->Timer2 = (Rnd() & 0xf) + 30;
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
        if (!EM10_FP(pEm)->Dam_s) {
          if (!(Rnd() & 0x1f)) {
            Snd_se_enem(EM10_SE_VOICE_A, pEm);
            EM10_FP(pEm)->Dam_s = 150;
          } else if (!(Rnd() & 0x1f)) {
            Snd_se_enem(EM10_SE_VOICE_B, pEm);
            EM10_FP(pEm)->Dam_s = 150;
          }
        }
      }
      if (pEm->L_pl < 3000) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      }
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      if ((pEm->Type & EM10_TYPE_BURNING || (EM10_FP(pEm)->Etc_flg & EM10_ETC_FAST)) && pEm->Move_cnt % 3 == 2) {
        Em10_seq_sound(pEm);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        Joint_seq_step(pEm, pEm->pSeq_t_ptr);
      }
      Add_speedXZ(pEm, 0);
      if (!--pEm->Timer1) {
        pEm->Timer1 = (Rnd() >> 3) + 100;
        if (!(Rnd() & 3) && pEm->L_pl < 5000) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
        }
      }
      if (pEm->Type & EM10_TYPE_BURNING || (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID)) {
        if (!(EM10_FP(pEm)->A_timer & 7) && (EM10_FP(pEm)->Etc_flg & EM10_ETC_LIFE_DRAIN)) {
          pEm->Cdir_y += 0x40 - (Rnd() >> (Rnd() & 3) & 1) * 0x80;
          if (--pEm->Life < 0) {
            SET_ROUTINE(pEm, RT_DIE, 10, 0, 0);
            if (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID) {
              SET_ROUTINE(pEm, RT_DIE, 11, 0, 0);
            }
            pEm->Damage_no = 4;
            pEm->Damage_cnt |= DAMAGE_LOCK;
            EM10_FP(pEm)->Etc_flg |= EM10_ETC_DRAIN_DEATH;
            return;
          }
        }
        if (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID) {
          pEm->Cdir_y += 0x40 - (Rnd() >> 1);
        }
      }
      if (pEm->L_pl < 2000 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) &&
          !(G.Player.Damage_cnt & DAMAGE_LOCK)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
      }
      if (G.Room_player_flg & ROOM_PL_RUN && pEm->L_pl < 2500 &&
          !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x52c)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
      }
  }
}

void Em10_mv02_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Dir0;
  short Dir1;

  LL = pEm->L_pl;
  Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1300);
  if (!EM10_FP(pEm)->Atk_wait && (pEm->L_spl & 0xc0000000) && (pEm->L_spl & 0x3fffffff) < 2000 &&
      !Goto01_ck(pEm, pEm->Dir_spl, 0x100)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
    return;
  }
  if (!EM10_FP(pEm)->Atk_wait && !Dir1 && LL < 2000 && pEm->nFloor != G.Player.nFloor && !G.Player.Damage_cnt) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
  }
  if (pEm->Sce_free0 & (EM10_CUE_ROOM_LOOP | EM10_CUE_ROOM_LOOP_ALT) && (pEm->Sca_info & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_ROOM_LOOP, 0, 0);
  }
  if (LL < 3000 && Dir0 && (G.Room_player_flg & (ROOM_PL_AIM_GUN | ROOM_PL_RUN | ROOM_PL_WALK | ROOM_PL_SHOT)) &&
      !(Rnd() & 1)) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
  }
  if (G.Player.Id != PL_SHERRY) {
    if (LL < 1200 && !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->nFloor == G.Player.nFloor) {
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT) &&
          !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x100)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) &&
          !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x100)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
    }
  } else if (!EM10_FP(pEm)->Atk_wait && !Dir1 && LL < 2000 && !G.Player.Damage_cnt) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_VOMIT, 0, 0);
  }
  if (G.Player.Life == -32768 && !Dir1 && LL < 1000) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_EAT, 6, 0);
    pEm->Type |= TYPE_SCE;
  }
}

void Em10_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = ((EM10_FP(pEm)->Walk_no + 4) << 24) + 0xf00;
      pEm->Timer0 = (Rnd() & 0x3f) + 180;
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(!(Rnd() & 1) ? EM10_SE_VOICE_A : EM10_SE_VOICE_B, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Move_cnt = Rnd() & 0x1f;
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Timer1 = (Rnd() & 0x1f) + 45;
      pEm->Timer2 = 0;
    case 1:
      if (!pEm->Timer2) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -16);
        pEm->Timer2--;
      }
      if (pEm->Sca_info & 1 && --pEm->Timer1 == -1) {
        pEm->Timer1 = (Rnd() & 0x1f) + 45;
        pEm->Timer2 = (Rnd() & 7) + 5;
      }
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      if ((pEm->Type & EM10_TYPE_BURNING || (EM10_FP(pEm)->Etc_flg & EM10_ETC_FAST)) && pEm->Move_cnt % 3 == 2) {
        Em10_seq_sound(pEm);
        Joint_seq_step(pEm, pEm->pSeq_t_ptr);
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Type & EM10_TYPE_BURNING || (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID)) {
        if (!(EM10_FP(pEm)->A_timer & 7) && (EM10_FP(pEm)->Etc_flg & EM10_ETC_LIFE_DRAIN) && --pEm->Life < 0) {
          SET_ROUTINE(pEm, RT_DIE, 10, 0, 0);
          if (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID) {
            SET_ROUTINE(pEm, RT_DIE, 11, 0, 0);
          }
          pEm->Damage_no = 4;
          pEm->Damage_cnt |= DAMAGE_LOCK;
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_DRAIN_DEATH;
          break;
        }
        if (EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID) {
          pEm->Cdir_y += 64 - (Rnd() >> 1);
        }
      }
      if (--pEm->Timer0 == -1 || (G.Player.Damage_cnt & DAMAGE_LOCK)) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      }
      if ((pEm->L_pl > 5000 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400)) && pEm->Timer0 < 120) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em10_mv03_br(ENEMY_WORK *pEm) {
}

void Em10_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv03_type[4][2] = {
    {EM10_MOT_GRAB, EM10_MOT_GRAB}, {EM10_MOT_CRAWL_GRAB, EM10_MOT_CRAWL_GRAB},
    {EM10_MOT_GRAB, EM10_MOT_GRAB}, {EM10_MOT_CRAWL_GRAB, EM10_MOT_CRAWL_GRAB},
  };
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  MATRIX M;
  uchar Em10_mv03_atck[4][2] = {{16, 20}, {1, 5}, {16, 30}, {1, 10}};
  ENEMY_WORK *pT;
  ulong Flg;
  ulong Life_ck;
  PARTS_W *pP;

  Flg = pEm->Type & EM10_TYPE_CRAWL;
  if (pEm->Id == 23 || pEm->Id == 17) {
    Flg += 2;
  }
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em10_mv03_type[Flg][0] << 24) + 0xf00;
      pEm->Routine_2 = 1;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x800);
      G.Player.pEnemy_ptr = pEm;
      Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
      SET_ROUTINE(&G.Player, RT_EM_DAMAGE, Cdir_ck(pEm, (ENEMY_WORK *)&G.Player), 0, 0);
      if (Flg & 1) {
        G.Player.Routine_1 += EM10_PL_CRAWL_GRAB;
      }
      G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
      G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      G.Player.Damage_cnt |= DAMAGE_LOCK;
      pEm->Damage_cnt = 15;
      pEm->Be_flg |= BE_GRAB;
      G.Player.Be_flg |= BE_GRAB;
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_A, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_B, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      Rumble_ramp(20, 0, 250, 0);
    case 1:
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_MOTION(pEm, Em10_mv03_type[Flg][0] + 1, 0, 0, 0);
      pEm->Routine_2 = 3;
      pEm->Timer0 = 148;
    case 3:
      Null_pos_set(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Timer0 -= (short)(Gacha_ch() * 5 + 2);
      if (pEm->Timer0 < 0) {
        pEm->Routine_2 = 4;
        G.Player.Routine_2 = 4;
      }
      if (pEm->Move_cnt == Em10_mv03_atck[Flg][0]) {
        Rumble_set(6, 250, 0);
        Rumble_pulse(10, 0);
        Rumble_set(4, 250, 15);
        Rumble_pulse(4, 13);
        Snd_se_enem(EM10_SE_BITE, pEm);
        Life_ck = Pl_life_down(Em10_mv03_atck[Flg][1], Flg & 1);
        if (Life_ck & 1) {
          pEm->Routine_2 = 4;
          G.Player.Routine_2 = 4;
          G.Player.Timer2 = 1;
        }
        if (Life_ck & 2) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_MV_KILL, 0, 0);
          SET_ROUTINE(&G.Player, RT_EM_DIE, Cdir_ck(pEm, (ENEMY_WORK *)&G.Player), 0, 0);
          G.System_flg |= SYS_EM_KILL;
        }
      }
      break;
    case 4:
      *(ulong *)&pEm->Move_no = ((Em10_mv03_type[Flg][0] + 2) << 24) + 0x700;
      pEm->Routine_2 = 5;
      pEm->Timer0 = 0;
      pEm->Timer2 = 0;
      Rumble_set(4, 250, 10);
    case 5:
      if (G.Option_flg & OPT_VIOLENCE_HIGH &&
          !(EM10_FP(pEm)->Etc_flg & (EM10_ETC_NO_ARM_RIGHT | EM10_ETC_NO_ARM_LEFT)) && pEm->Move_cnt == 3 &&
          !(Flg & 1) && !(Rnd() >> (Rnd() & 3) & 0xf)) {
        EM10_FP(pEm)->Ude_down_r0 = 1;
        EM10_FP(pEm)->Ude_flg = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        EM10_FP(pEm)->Ude_flg |= Rnd() & 2;
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_NO_ARM_LEFT;
        if (EM10_FP(pEm)->Ude_flg & 2) {
          EM10_FP(pEm)->Etc_flg = (EM10_FP(pEm)->Etc_flg & ~EM10_ETC_NO_ARM_LEFT) | EM10_ETC_NO_ARM_RIGHT;
        }
      }
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (Flg & 1) {
        if ((!(G.Player.Id & 1) && G.Player.Id < PL_HUNK) || G.Player.Id == PL_HUNK || G.Player.Id == PL_TOFU) {
          if (pEm->Move_cnt == 22) {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_BURST : 0;
            BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y;
            BOMB_FP(pP_ptr)->Cnt0 = 0;
            BOMB_FP(pP_ptr)->V0_z = 0;
            BOMB_FP(pP_ptr)->V0_y = 0;
            BOMB_FP(pP_ptr)->G = 0;
            BOMB_FP(pP_ptr)->Gxz = 0;
            pP_ptr->Poly_rgb = 0x101040;
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = -600;
            Sv.vz = 0;
            Esp_call(ESP_BIT(ESP_GORE, 0x0, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Snd_se_enem(EM10_SE_SPLAT, pEm);
            Rumble_set(4, 250, 0);
          }
        } else if (pEm->Move_cnt == 27) {
          if (G.Option_flg & OPT_VIOLENCE_HIGH) {
            EM10_FP(pEm)->Etc_flg |= EM10_ETC_HEAD_OFF;
          }
          Snd_se_enem(EM10_SE_HEAD_KICK, pEm);
          Rumble_set(4, 250, 0);
        }
        if (pEm->Move_cnt >= 23 && pEm->Move_cnt < 42 && (pEm->Move_cnt & 1)) {
          pP = pEm->pSin_parts_ptr;
          Sv.vx = 0;
          Sv.vy = 100;
          Sv.vz = 0;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1000), pEm->Cdir_y + Rnd() * 4 - 0x200, &pP[8].Workm, &Sv);
        }
      }
      if (!(Flg & 1) && pEm->Move_cnt == 7) {
        pEm->Routine_2 = 7;
      }
      break;
    case 6:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      pEm->Life = -1;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      break;
    case 7:
      Spd_get(pEm, Kan, Seq, 0);
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 = 8;
    case 8:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      pEm->Spd_x -= 30;
      Add_speedXZ(pEm, 0);
      if ((Rnd() >> (Rnd() & 3) & 0xf) != 2 && pEm->Move_cnt == 22) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 0, 0);
        EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_PUSHED;
        pEm->Timer2 = 1;
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
        *(ulong *)&pEm->Move_no = ((pEm->Timer2 * 10 + 10) << 16) + ((EM10_MOT_FALL_BACK << 24) + 0xa00);
        pEm->Routine_2 = 1;
        EM10_FP(pEm)->Etc_flg |= (EM10_ETC_DOWN | EM10_ETC_LYING);
        pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
        pEm->Damage_cnt |= DAMAGE_LOCK;
        EM10_FP(pEm)->Dm_r0 = 0;
        pEm->Timer3 = 0;
        pEm->Type |= TYPE_NO_TARGET;
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_D, pEm);
        }
        pEm->Timer0 = 1;
        break;
      }
      if (pEm->Move_cnt >= 7 && pEm->Move_cnt < 25 && pEm->At_em_no != 0xff) {
        pT = G.pEnemy[pEm->At_em_no];
        if (pT->Id & 0x10 && pT->Life >= 0 && !(pT->Type & EM10_TYPE_CRAWL) && !pT->Damage_cnt &&
            !(EM10_FP(pT)->Etc_flg & EM10_ETC_PUSHED) && !(pT->Type & TYPE_NO_TARGET)) {
          SET_ROUTINE(pT, RT_MOVE, EM10_MV_PUSHED, 0, 0);
          pT->Timer3 = Cdir_ck(pEm, pT);
          Snd_se_enem(EM10_SE_THUD, pEm);
        }
      }
      break;
    case 9:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_IDLE, 0, 0);
      break;
  }
}

void Em10_mv04_br(ENEMY_WORK *pEm) {
  ulong LL;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
  if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->nFloor == G.Player.nFloor) {
    if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT) &&
        !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x100)) {
      SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_GRAB, 0, 0);
      G.Player.Damage_cnt |= DAMAGE_LOCK;
    }
    if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) &&
        !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x100)) {
      SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_GRAB, 0, 0);
      G.Player.Damage_cnt |= DAMAGE_LOCK;
    }
  }
}

void Em10_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_CRAWL, 0, 15, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = (Rnd() & 7) + 7;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Move_cnt = Rnd() & 0xf;
      Spd_get(pEm, Kan, Seq, 0);
    case 1:
      if (pEm->Spd_x > 20) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 24);
        if (--pEm->Timer0 == -1) {
          Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 24);
          pEm->Timer0 = (Rnd() & 7) + 7;
        }
      }
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em10_mv05_br(ENEMY_WORK *pEm) {
}

void Em10_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em10_mv06_br(ENEMY_WORK *pEm) {
}

void Em10_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[3][2] = {
    {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK}, {EM10_MOT_LIE_FACE_DOWN, EM10_MOT_LIE_FACE_UP},
    {EM10_MOT_GET_UP_FACE_DOWN, EM10_MOT_GET_UP_FACE_UP},
  };
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  ushort Em10_mv06_timer[16] = {90, 30, 170, 160, 10, 40, 100, 50, 110, 20, 35, 70, 30, 180, 30, 60};

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer2 = Rnd() & 1;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      if (pEm->Timer2) {
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      }
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[0][pEm->Timer2] << 24) + ((pEm->Timer2 * 5 + 10) << 16) + 0xf00;
      pEm->Routine_2 = 1;
      EM10_FP(pEm)->Etc_flg |= (EM10_ETC_DOWN | EM10_ETC_LYING);
      pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      EM10_FP(pEm)->Dm_r0 = 0;
      pEm->Timer3 = 0;
      pEm->Type |= TYPE_NO_TARGET;
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_D, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      pEm->Timer0 = 0;
      pEm->Spd_x = 11;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Atd[0].At_w > 20) {
        pEm->Atd[0].At_w -= 10;
        pEm->Atd[0].At_d -= 10;
        if (pEm->Atd[0].W > 200) {
          pEm->Atd[0].W -= 10;
          pEm->Atd[0].D -= 10;
        }
      }
      if (!pEm->Hokan_flg || pEm->Timer0) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[1][pEm->Timer2] << 24) + 0xf00;
      pEm->Timer1 = Em10_mv06_timer[Rnd() >> (Rnd() & 3) & 0xf] + (Rnd() & 0xf);
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Atd[0].At_w = 0;
      pEm->Atd[0].At_d = 0;
      pEm->Atd[0].W = 200;
      pEm->Atd[0].D = 200;
      pEm->Atd[0].Ofs_y = -350;
      pEm->Atd[0].At_h = 350;
      pEm->Spd_x = Rnd() & 3;
      if (pEm->Type & EM10_TYPE_BURNING) {
        pEm->Spd_x = 0;
        pEm->Timer1 = Em10_mv06_timer[Rnd() >> (Rnd() & 3) & 0xf] >> 1;
      }
    case 3:
      if (!pEm->Spd_x) {
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      }
      if (--pEm->Timer1 == -1) {
        pEm->Routine_2 = 6;
      }
      break;
    case 4:
      pEm->Timer0 = (Rnd() & 0xf) + 3;
      pEm->Routine_2 = 5;
    case 5:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
      }
      if (--pEm->Timer1 == -1) {
        pEm->Routine_2 = 6;
      }
      break;
    case 6:
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[2][pEm->Timer2] << 24) + 0xf00;
      pEm->Routine_2 = 7;
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_GET_UP;
      EM10_FP(pEm)->Mot_dm = 1;
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) {
        EM10_FP(pEm)->Mot_dm = 0;
      }
      if (pEm->Timer3 == 1) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      if (!EM10_FP(pEm)->Dam_s && !(Rnd() & 3)) {
        Snd_se_enem(EM10_SE_VOICE_B, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_LYING;
      pEm->Spd_x = 11;
    case 7:
      if (pEm->Atd[0].At_w < 500) {
        pEm->Atd[0].At_w += 10;
        pEm->Atd[0].At_d += 10;
        if (pEm->Atd[0].W < 500) {
          pEm->Atd[0].W += 10;
          pEm->Atd[0].D += 10;
        }
      }
      if (pEm->Atd[0].Ofs_y > -1500) {
        pEm->Atd[0].Ofs_y -= 10;
        pEm->Atd[0].At_h += 10;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_GET_UP;
        pEm->Routine_2 = 8;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_DOWN;
      }
      if (pEm->Move_cnt == 55) {
        pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
      }
      break;
    case 8:
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
      pEm->Type &= ~TYPE_NO_TARGET;
      EM10_FP(pEm)->Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GET_UP);
      pEm->Atd[0].At_w = 500;
      pEm->Atd[0].At_d = 500;
      pEm->Atd[0].W = 500;
      pEm->Atd[0].D = 500;
      pEm->Atd[0].Ofs_y = -1500;
      pEm->Atd[0].At_h = 1500;
      break;
  }
}

void Em10_mv07_br(ENEMY_WORK *pEm) {
}

void Em10_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 0, 0);
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) {
        SET_MOTION(pEm, EM10_MOT_LIE_FACE_UP, 0, 0, 0);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg |= NECK_OFF;
    case 1:
      if (!(pEm->Type & TYPE_SCE)) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      *(ulong *)&pEm->Move_no = ((Rnd() & 0xf) << 16) + ((EM10_MOT_GET_UP_FACE_DOWN << 24) + 0xf00);
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) {
        *(ulong *)&pEm->Move_no = ((Rnd() & 0xf) << 16) + ((EM10_MOT_GET_UP_FACE_UP << 24) + 0xf00);
      }
      pEm->Routine_2 = 3;
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_B, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_A, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
    case 3:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 4:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
      pEm->Neck_flg &= ~NECK_OFF;
      break;
  }
}

void Em10_mv08_br(ENEMY_WORK *pEm) {
}

void Em10_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_KNEEL_TO_EAT, 0, 15, 0);
      pEm->Routine_2 = 1;
      Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
      Snd_se_enem(Rnd() & 1 ? EM10_SE_VOICE_A : EM10_SE_VOICE_B, pEm);
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_EAT, 0, 0);
      pEm->Type |= TYPE_SCE;
  }
}

void Em10_mv09_br(ENEMY_WORK *pEm) {
  ulong LL;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  if (!(short)Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && LL < 1300 &&
      !(G.Player.Damage_cnt & DAMAGE_LOCK) &&
      (pEm->Status_flg & ACT_SEE_PL) && pEm->nFloor == G.Player.nFloor) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_GRAB, 0, 0);
    G.Player.Damage_cnt |= DAMAGE_LOCK;
  }
}

void Em10_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 0, 0);
  }
}

void Em10_mv0a_br(ENEMY_WORK *pEm) {
}

void Em10_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv0a_mot[8] = {
    EM10_MOT_EAT_A, EM10_MOT_EAT_B, EM10_MOT_EAT_C, EM10_MOT_EAT_A,
    EM10_MOT_EAT_B, EM10_MOT_EAT_C, EM10_MOT_EAT_A, EM10_MOT_EAT_B,
  };
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x700;
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      if (*pEm->pNow_seq & EM10_SEQ_EAT_BLOOD) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 200;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5072), Rnd() << 4, &pP_ptr[8].Workm, &Sv);
      }
      if (!(pEm->Type & TYPE_SCE)) {
        pEm->Routine_2 = 3;
      }
      break;
    case 2:
      *(ulong *)&pEm->Move_no = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x30000;
      pEm->Routine_2 = 1;
      break;
    case 3:
      pEm->Routine_2 = 4;
      SET_MOTION(pEm, EM10_MOT_EAT_GET_UP, 0, 15, 0);
      EM10_FP(pEm)->Mot_dm = 2;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_GET_UP;
      if (!EM10_FP(pEm)->Dam_s) {
        if (!(Rnd() & 1)) {
          if (Rnd() & 1) {
            Snd_se_enem(EM10_SE_VOICE_B, pEm);
          } else if (Rnd() & 1) {
            Snd_se_enem(EM10_SE_VOICE_A, pEm);
          }
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 5;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_GET_UP;
      }
      break;
    case 5:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_GET_UP;
      break;
    case 6:
      pEm->Routine_2 = 7;
      *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + ((EM10_MOT_EAT_GET_UP << 24) + 0xf00);
    case 7:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16));
      break;
    case 8:
      pEm->Routine_2 = 0;
      break;
  }
}

void Em10_mv0b_br(ENEMY_WORK *pEm) {
}

void Em10_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv0b_mot[2][2] = {
    {EM10_MOT_STAGGER_FORWARD, EM10_MOT_STAGGER_FORWARD}, {EM10_MOT_STAGGER_BACK, EM10_MOT_KNOCKED_BACK},
  };
  uchar Em10_mv06_mot[3][2] = {
    {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK}, {EM10_MOT_LIE_FACE_DOWN, EM10_MOT_LIE_FACE_UP},
    {EM10_MOT_GET_UP_FACE_DOWN, EM10_MOT_GET_UP_FACE_UP},
  };

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer2 = Rnd() & 1;
      *(ulong *)&pEm->Move_no = (Em10_mv0b_mot[pEm->Timer3][pEm->Timer2] << 24) + ((Rnd() & 3) << 16);
      if (pEm->Timer3 && pEm->Timer2) {
        pEm->Move_cnt = (Rnd() & 3) + 20;
      }
      pEm->Routine_2 = 1;
      pEm->Spd_x = 400;
      pEm->Spd_z = 0;
      pEm->Timer0 = pEm->Timer3 * 2048;
      EM10_FP(pEm)->Etc_flg = (EM10_FP(pEm)->Etc_flg & ~EM10_ETC_GET_UP) | EM10_ETC_PUSHED;
      pEm->Timer1 = 0;
      if (!EM10_FP(pEm)->Dam_s && (Rnd() & 1)) {
        Snd_se_enem(EM10_SE_VOICE_C, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
    case 1:
      Add_speedXZ(pEm, pEm->Timer0);
      pEm->Spd_x -= 30;
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
        pEm->Timer1++;
      }
      if (pEm->Timer1 == 1 && Rnd() >> (Rnd() & 3) & 7) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 0, 0);
        EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_PUSHED;
        pEm->Timer2 = pEm->Timer3;
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
        if (pEm->Timer2) {
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
        }
        *(ulong *)&pEm->Move_no = (Em10_mv06_mot[0][pEm->Timer2] << 24) + ((pEm->Timer2 * 5 + 10) << 16) + 0xf00;
        pEm->Routine_2 = 1;
        EM10_FP(pEm)->Etc_flg |= (EM10_ETC_DOWN | EM10_ETC_LYING);
        pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
        pEm->Damage_cnt |= DAMAGE_LOCK;
        EM10_FP(pEm)->Dm_r0 = 0;
        pEm->Timer3 = 0;
        pEm->Type |= TYPE_NO_TARGET;
        if (!EM10_FP(pEm)->Dam_s) {
          if (Rnd() & 1) {
            Snd_se_enem(EM10_SE_VOICE_C, pEm);
          } else {
            Snd_se_enem(EM10_SE_VOICE_D, pEm);
          }
          EM10_FP(pEm)->Dam_s = 150;
        }
        pEm->Timer0 = 0;
        break;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_PUSHED;
      break;
  }
}

void Em10_mv0c_br(ENEMY_WORK *pEm) {
}

void Em10_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv0c_mot[3] = {0, 2, 4};
  short Dir;

  pEm->Sce_free1 |= EM10_SCE_IN_ROOM_LOOP;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + ((Rnd() & 3) << 16) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer2 = 0;
      if (pEm->Sce_free0 & EM10_CUE_ROOM_LOOP_ALT) {
        pEm->Timer2 = (Rnd() & 1) + 1;
      }
    case 1:
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      Dir = Goto01_ck(pEm, pEm->Sce_free0 & 0xfff, 32);
      pEm->Cdir_y += Dir;
      if (!Dir) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      *(ulong *)&pEm->Move_no = ((Em10_mv0c_mot[pEm->Timer2] + (Rnd() & 1)) << 24) + ((Rnd() & 7) << 16) + 0xf00;
      pEm->Routine_2 = 3;
      pEm->Timer0 = (Rnd() & 0x7f) + 60;
    case 3:
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(16))) {
        *(ulong *)&pEm->Move_no = ((Em10_mv0c_mot[pEm->Timer2] + (Rnd() & 1)) << 24) + ((Rnd() & 7) << 16) + 0xf00;
      }
      pEm->Sce_free1 &= 0x7fff;
      if (*pEm->pNow_seq & EM10_SEQ_SCRIPT_CUE) {
        pEm->Sce_free1 |= 0x8000;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      break;
  }
}

void Em10_mv0d_br(ENEMY_WORK *pEm) {
}

void Em10_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_DIVE, 0, 15, 0);
      pEm->Routine_2 = 1;
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 128);
      pEm->Timer0 = 0;
      EM10_FP(pEm)->Dm_r0 = 0;
      pEm->Timer3 = 0;
      EM10_FP(pEm)->Etc_flg = (EM10_FP(pEm)->Etc_flg & ~EM10_ETC_FACE_UP) | EM10_ETC_DOWN;
      pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Type |= TYPE_NO_TARGET;
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(Rnd() & 1 ? EM10_SE_VOICE_A : EM10_SE_VOICE_B, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
    case 1:
      if (++pEm->Timer0 & 1) {
        Spd_get(pEm, Kan, Seq, 0);
      } else {
        pEm->Spd_x >>= 2;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt >= 18) {
        if (!(short)Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256) && pEm->L_pl < 1800 &&
            !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->nFloor == G.Player.nFloor) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_GRAB, 0, 0);
          pEm->Type = (pEm->Type & 0xffc0) | EM10_TYPE_CRAWL;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
        }
      } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 2, 0);
      EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
      pEm->Timer2 = 0;
      break;
  }
}

void Em10_mv0e_br(ENEMY_WORK *pEm) {
  ulong LL;

  LL = pEm->L_pl;
  if (pEm->Routine_2 == 3 && LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->Move_cnt < 11 &&
      pEm->nFloor == G.Player.nFloor && G.Player.Id != PL_SHERRY) {
    if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT) &&
        !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x100)) {
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
      G.Player.Damage_cnt |= DAMAGE_LOCK;
    }
    if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) &&
        !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x100)) {
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
      G.Player.Damage_cnt |= DAMAGE_LOCK;
    }
  }
}

void Em10_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_REACH, 0, 7, 0);
      pEm->Routine_2 = 1;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      pEm->Timer0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 190);
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(EM10_SE_VOICE_A, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      pEm->Spd_x = 11;
    case 1:
      if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 320)) {
        pEm->Timer0 = 0;
        pEm->Routine_2 = 2;
      }
      pEm->Cdir_y += pEm->Timer0;
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM10_MOT_LUNGE, 0, 7, 0);
      pEm->Routine_2 = 3;
    case 3:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 25) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em10_mv0f_br(ENEMY_WORK *pEm) {
}

void Em10_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  ulong Tex;
  ulong i;
  long j;
  long k;
  short *pD;
  short *pS;
  short *pD0;
  short *pS0;
  uchar Em10_walk_no[8] = {0, 2, 0, 2, 0, 2, 0, 2};

  SET_ROUTINE(pEm, RT_MOVE, EM10_MV_IDLE, 0, 0);
  PartsWork_relink(pEm, pEm->pKan_t_ptr);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = Em10_life[Rnd() & 0xf];
  pEm->D_life_u = 13;
  pEm->D_life_c = 13;
  pEm->D_life_d = 13;
  EM10_FP(pEm)->Walk_no = Em10_walk_no[Rnd() & 7];
  EM10_FP(pEm)->Etc_flg = 0;
  EM10_FP(pEm)->Kahan_r0 = 0;
  EM10_FP(pEm)->Dm_r0 = 0;
  EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
  EM10_FP(pEm)->Hanare_cnt = 0;
  EM10_FP(pEm)->Die_r0 = 0;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 500;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 500;
  pEm->Atd[0].W = 500;
  pEm->Atd[0].D = 500;
  pEm->Be_flg = 0xc000001;
  if (pEm->Id == 19) {
    pEm->Parts0_pos_y = 3686;
  }
  if (pEm->Id == 30) {
    pEm->Parts0_pos_y = 3686;
  }
  SET_MOTION(pEm, EM10_MOT_FALL_FORWARD, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  if ((pEm->Type & 0x3f) == EM10_TYPE_WALK) {
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
  }
  if (pEm->Id == 31) {
    if (!(pEm->Model_type & 0xc0)) {
      Tex = Rnd() % 3;
    }
    if (pEm->Model_type & 0x3f) {
      Tex = (pEm->Model_type & 0x3f) - 1;
    }
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[6];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[7];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Tex_tbl_set(pEm, pP_ptr, Tex);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Tex_tbl_set(pEm, pP_ptr, Tex);
  }
  i = pEm->Parts_num;
  pP_ptr = pEm->pSin_parts_ptr;
  do {
    pP_ptr->Workm = GsIDMATRIX;
    pD0 = pP_ptr->M[0];
    j = 2;
    pS0 = Ident_rot[0];
    for (; j != -1; j--) {
      pD = pD0;
      k = 2;
      pS = pS0;
      for (; k != -1; k--) {
        *pD++ = *pS++;
      }
      pD0 += 3;
      pS0 += 3;
    }
    pP_ptr->Attribute = 0;
    *(long *)&pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Be_flg = 1;
    pP_ptr->Poly_rgb = 0x808080;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0;
    pP_ptr->Free[5] = 0;
    pP_ptr++;
  } while (--i);
  pEm->pSin_parts_ptr[15].Be_flg = 0;
  pEm->pSin_parts_ptr[16].Be_flg = 0;
}

void Em10_mv10_br(ENEMY_WORK *pEm) {
}

void Em10_mv10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_VOMIT, 0, 15, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 11;
    case 1:
      if (pEm->Move_cnt == 10) {
        Esp_call(ESP_BIT(ESP_POISON2, 0x0, 0x1000), pEm->Cdir_y, &pEm->pSin_parts_ptr[8].Workm, 0);
        Snd_se_enem(EM10_SE_VOMIT, pEm);
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_IDLE, 0, 0);
        EM10_FP(pEm)->Atk_wait = 60;
      }
  }
}

void Em10_mv11_br(ENEMY_WORK *pEm) {
}

void Em10_mv11(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 0, 0, 0, 0);
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(16));
      if (pEm->Sce_free0 & EM10_CUE_PLAY_EVENT) {
        pEm->Routine_2 = 1;
        SET_MOTION(pEm, 0, 0, 0, 0);
      }
      break;
    case 1:
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 6, 0);
        pEm->Timer3 = 0;
        pEm->Timer2 = 0;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Type &= ~TYPE_SCE;
        pEm->Be_flg &= ~BE_NO_SCA;
      }
      Add_speedXZ(pEm, 0);
  }
}

void Em10_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pSrc;
  SVECTOR Sv;
  char lim;

  if (G.Player.Routine_0 == RT_EM_DAMAGE && G.Player.pEnemy_ptr == pEm) {
    G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
    G.Player.Neck_flg &= ~NECK_FORWARD;
    pEm->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
    SET_ROUTINE(&G.Player, RT_MOVE, PL_MV_IDLE, 0, 0);
    G.Player.Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
  }
  if (pEm->Type & EM10_TYPE_CRAWL) {
    Em10_haidm[pEm->Routine_1 - 1](pEm, Kan, Seq);
    return;
  }
  if (EM10_FP(pEm)->Etc_flg & EM10_ETC_GET_UP) {
    Em10_dm07(pEm, Kan, Seq);
    return;
  }
  lim = 0;
  if (pEm->Type & EM10_TYPE_EASY_DOWN && pEm->Routine_1 != ITEM_KNIFE) {
    lim = 23;
  }
  if (!pEm->Routine_2 && EM10_FP(pEm)->Dm_cnt <= lim) {
    if (EM10_FP(pEm)->Dm_r0 == 1 || pEm->Routine_1 == ITEM_KNIFE) {
      EM10_FP(pEm)->Dm_r0 = 1;
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 0, 0);
      EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
      if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv.vx = 0;
        Sv.vy = 800;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        return;
      }
      pP_ptr = &pEm->pSin_parts_ptr[8];
      Sv.vx = pP_ptr->Pos_x;
      Sv.vy = pP_ptr->Pos_y + 500;
      Sv.vz = pP_ptr->Pos_z;
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      return;
    }
    EM10_FP(pEm)->Dm_r0 = 1;
  }
  if (EM10_FP(pEm)->Etc_flg & EM10_ETC_DOWN) {
    pEm->Timer3 = 1;
    SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DOWN, 6, 0);
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
      Em10_Firedm(pEm);
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
      Em10_Ryudm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE && !(pEm->Type & EM10_TYPE_BURNING)) {
      Em10_Tudm(pEm);
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em10_Spdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
      if (!(pEm->Type & EM10_TYPE_BURNING) && EM10_FP(pEm)->Fire_c > 8) {
        Em10_Firedm(pEm);
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
      }
      EM10_FP(pEm)->Fire_c++;
    }
    return;
  }
  if (!(EM10_FP(pEm)->Etc_flg & (EM10_ETC_NO_ARM_RIGHT | EM10_ETC_NO_ARM_LEFT)) && pEm->D_life_c < 0 &&
      (pEm->Damage_flg & (DMGF_FROM_RIGHT | DMGF_FROM_LEFT))) {
    Snd_se_enem(EM10_SE_TEAR, pEm);
    if (pEm->Damage_flg & DMGF_FROM_LEFT) {
      pP_ptr = &pEm->pSin_parts_ptr[12];
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_NO_ARM_LEFT;
    } else {
      pP_ptr = &pEm->pSin_parts_ptr[9];
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_NO_ARM_RIGHT;
    }
    if (Rnd() & 1 && pEm->Id != 30) {
      pSrc = &pEm->pSin_parts_ptr[15];
      pP_ptr->pTmd = pSrc->pTmd;
      pP_ptr->pTmd2 = pSrc->pTmd2;
      pP_ptr->pPacket = pSrc->pPacket;
      pP_ptr->pPacket2 = pSrc->pPacket2;
    }
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), Rnd() << 4, &pP_ptr->Workm, 0);
    pP_ptr++;
    pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_FLY_OFF : 0;
    pP_ptr->Old_x = pEm->Cdir_y + 0x800;
    pP_ptr->Timer3 = 0;
    pP_ptr->Old_z = 10;
    pP_ptr->Old_y = -200;
    pP_ptr->Timer1 = 50;
    pP_ptr->Old_x2 = 0;
    pP_ptr->Old_y2 = pEm->Cdir_y;
    pP_ptr->Old_z2 = 1024;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 7000), Rnd() << 4, &pP_ptr->Workm, 0);
  }
  Em10_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em10_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  MATRIX M;
  VECTOR V;
  short Dir;
  uchar Cnt;
  ulong LL;
  ulong Flg;

  LL = pEm->L_pl;
  if (EM10_FP(pEm)->Dm_r0 == 1) {
    Em10_dm01(pEm, Kan, Seq);
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
      if (EM10_FP(pEm)->Walk_no != pEm->Move_no) {
        *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      }
      if (!EM10_FP(pEm)->Dam_s) {
        if (!(Rnd() & 1)) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_B, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      pEm->Timer3 = 24;
      if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
        if (!(pEm->Type & EM10_TYPE_BURNING) && EM10_FP(pEm)->Fire_c > 8) {
          Em10_Firedm(pEm);
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
        }
        EM10_FP(pEm)->Fire_c++;
        pEm->Timer3 = 2;
      }
      Kan = (ulong)pEm->pKan_t_ptr;
      Seq = (ulong)pEm->pSeq_t_ptr;
      Cnt = pEm->Move_cnt;
      pEm->Move_cnt = 0;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Move_cnt = Cnt;
      Dir = 0;
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pEm->Timer1 = 1;
      EM10_FP(pEm)->Dm_cnt -= Em10_dm00_usonum[pEm->Routine_1 - 1];
      if (!(pEm->Type & EM10_TYPE_EASY_DOWN) && EM10_FP(pEm)->Dm_cnt <= 0 && pEm->Life > 80) {
        EM10_FP(pEm)->Dm_cnt = (Rnd() & 0xf) + 16;
      }
      if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
        pEm->Timer1 = -1;
        Dir = 0x800;
      }
      if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
        if (DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW) {
          pP_ptr = &pEm->pSin_parts_ptr[8];
          Sv.vx = pP_ptr->Pos_x - pEm->Timer1 * 100;
          Sv.vy = pP_ptr->Pos_y + 300;
          Sv.vz = pP_ptr->Pos_z;
          pP_ptr = pEm->pSin_parts_ptr;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
        } else {
          pP_ptr = &pEm->pSin_parts_ptr[1];
          Sv.vx = 0;
          Sv.vy = 800;
          Sv.vz = 0;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
        }
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
    case 1:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      pEm->Spd_x >>= 1;
      pEm->Spd_z >>= 1;
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
      RotMatrix(&Sv, &M);
      MulMatrix(pP_ptr->M, &M);
      pP_ptr++;
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = pEm->Timer0 * pEm->Timer3 * (pEm->Timer1 << 3);
      RotMatrix(&Sv, &M);
      MulMatrix2(&M, pP_ptr->M);
      if (pEm->Timer0++ >= 3) {
        pEm->Routine_2 = 2;
        pEm->Timer0 = 16;
        if (pEm->Routine_1 == ITEM_SPARKSHOT) {
          Em10_Spdm(pEm);
        }
      }
      break;
    case 2:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
      RotMatrix(&Sv, &M);
      MulMatrix(pP_ptr->M, &M);
      pP_ptr++;
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = pEm->Timer0 * pEm->Timer3 * pEm->Timer1;
      RotMatrix(&Sv, &M);
      MulMatrix2(&M, pP_ptr->M);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
      }
      if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_LOCK) && pEm->nFloor == G.Player.nFloor &&
          !(G.pEnemy[1]->Be_flg & BE_ACTIVE)) {
        if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT) &&
            !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x120)) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        }
        if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) &&
            !Dir_pos_ck((VECTOR *)&pEm->Pos_x, (VECTOR *)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x120)) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_MV_GRAB, 0, 0);
        }
      }
      break;
    case 3:
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
      Flg = !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 &&
          !(G.Player.Damage_cnt & DAMAGE_LOCK) &&
            !(Rnd() & 0xf);
      if (Flg) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DIVE, 0, 0);
        return;
      }
      Cnt = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400) && Rnd() & 1;
      if (Cnt) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
        return;
      }
      if (Rnd() & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
        return;
      }
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      if (EM10_FP(pEm)->Walk_no != pEm->Move_no) {
        return;
      }
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 1, 0);
      pEm->Timer3 = (Rnd() & 0xf) * 2;
      pEm->Timer0 = 30;
      pEm->Timer2 = (Rnd() & 0x1f) + 30;
      pEm->Timer1 = Rnd() + 300;
      break;
  }
  if (EM10_FP(pEm)->Walk_no == pEm->Move_no) {
    Add_speedXZ(pEm, 0);
  }
}

void Em10_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Spd[2] = {-450, 0};
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  short Dir;
  ulong Flg;
  ulong Flg2;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer1 = 10;
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = ((EM10_MOT_STAGGER_BACK - Flg_chk(pEm->Damage_flg & DMGF_FROM_BEHIND)) << 24) + 0x300;
      pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_D, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      Dir = 0;
      pEm->Timer2 = 1;
      if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
        Dir = 0x800;
        pEm->Timer2 = -1;
      }
      if (DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW) {
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x - pEm->Timer2 * 100;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
      } else {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv.vx = 0;
        Sv.vy = 800;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
        pEm->Timer2 = 0;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID) && !(Rnd() & 1)) {
          Dir = Rnd() >> (Rnd() & 3) & 1;
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_NO_ARM_RIGHT;
          if (Dir) {
            EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_NO_ARM_RIGHT;
            EM10_FP(pEm)->Etc_flg |= EM10_ETC_NO_ARM_LEFT;
          }
          pP_ptr = &pEm->pSin_parts_ptr[Dir * 3 + 10];
          RYU_FP(pP_ptr)->Gt3_y = 0;
          RYU_FP(pP_ptr)->Gt4_y = 0;
          RYU_FP(pP_ptr)->R_timer = -0x7fce;
          RYU_FP(pP_ptr)->Gt3_gy = 5;
          RYU_FP(pP_ptr)->Gt4_gy = 5;
          pP_ptr->Poly_rgb = 0x304040;
          pP_ptr->Be_flg |= PARTS_RYU;
          Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0xbb8), pEm->Cdir_y, &pP_ptr->Workm, 0);
          pP_ptr++;
          RYU_FP(pP_ptr)->Gt3_y = 0;
          RYU_FP(pP_ptr)->Gt4_y = 0;
          RYU_FP(pP_ptr)->R_timer = -0x7fce;
          RYU_FP(pP_ptr)->Gt3_gy = 5;
          RYU_FP(pP_ptr)->Gt4_gy = 5;
          pP_ptr->Poly_rgb = 0x304040;
          pP_ptr->Be_flg |= PARTS_RYU;
          Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0x7d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        Em10_Ryudm(pEm);
      }
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Add_speedXZ(pEm, 0);
      if (pEm->Timer1 && pEm->Timer2) {
        if (!(pEm->Timer1 & 1)) {
          pP_ptr = pEm->pSin_parts_ptr;
          if (!EM10_FP(pEm)->Dm_r0) {
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm,
                     (SVECTOR *)&pEm->Spd_x);
          } else {
            pEm->Spd_y -= 500;
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5096), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm,
                     (SVECTOR *)&pEm->Spd_x);
          }
        }
        pEm->Timer1--;
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      if (EM10_FP(pEm)->Dm_cnt <= 0) {
        EM10_FP(pEm)->Dm_cnt = (Rnd() & 0x10) + 15;
        EM10_FP(pEm)->Dm_r0 = 0;
      }
      Flg = !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 &&
          !(G.Player.Damage_cnt & DAMAGE_LOCK) &&
            !(Rnd() & 3);
      if (Flg) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DIVE, 0, 0);
      } else if ((Flg2 = pEm->L_pl < 3000 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 900) && (Rnd() & 1))) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_LUNGE, 0, 0);
      } else if (Rnd() & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
      }
      break;
  }
}

void Em10_Firedm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  pEm->Type |= EM10_TYPE_BURNING;
  Sv.vx = 0;
  Sv.vy = 200;
  Sv.vz = 0;
  pP_ptr = pEm->pSin_parts_ptr;
  if (Rnd() & 1) {
    Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[8];
    if (pP_ptr->Be_flg & PARTS_ON) {
      Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x1388), pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & PARTS_ON) {
      Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x13e8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
  } else {
    Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & PARTS_ON) {
      Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x1388), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
    pP_ptr = &pEm->pSin_parts_ptr[6];
    Sv.vy = -200;
    if (pP_ptr->Be_flg & PARTS_ON) {
      Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x13e8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
  }
  if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr[0].Poly_rgb = 0x404040;
    pEm->pSin_parts_ptr[1].Poly_rgb = 0x484848;
    pEm->pSin_parts_ptr[2].Poly_rgb = 0x707070;
    pEm->pSin_parts_ptr[5].Poly_rgb = 0x707070;
    pEm->pSin_parts_ptr[8].Poly_rgb = 0x505050;
    pEm->pSin_parts_ptr[9].Poly_rgb = 0x505050;
    pEm->pSin_parts_ptr[10].Poly_rgb = 0x484848;
    pEm->pSin_parts_ptr[11].Poly_rgb = 0x404040;
    pEm->pSin_parts_ptr[12].Poly_rgb = 0x505050;
    pEm->pSin_parts_ptr[13].Poly_rgb = 0x404040;
    pEm->pSin_parts_ptr[14].Poly_rgb = 0x404040;
  }
}

void Em10_Ryudm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  EM10_FP(pEm)->Etc_flg |= (EM10_ETC_LIFE_DRAIN | EM10_ETC_ACID);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  pP_ptr->Poly_rgb = 0x304040;
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->Poly_rgb = 0x304040;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->Poly_rgb = 0x405050;
  pP_ptr = &pEm->pSin_parts_ptr[5];
  pP_ptr->Poly_rgb = 0x405050;
  pP_ptr = &pEm->pSin_parts_ptr[8];
  pP_ptr->Poly_rgb = 0x304040;
  pP_ptr = &pEm->pSin_parts_ptr[9];
  pP_ptr->Poly_rgb = 0x506060;
  pP_ptr = &pEm->pSin_parts_ptr[12];
  pP_ptr->Poly_rgb = 0x506060;
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0x1770), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[12];
  if (pP_ptr->Be_flg & PARTS_ON) {
    Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  }
  pP_ptr = &pEm->pSin_parts_ptr[3];
  if (pP_ptr->Be_flg & PARTS_ON) {
    Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  }
}

void Em10_Tudm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  Sv.vx = 0;
  Sv.vy = 200;
  Sv.vz = 0;
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = &pEm->pSin_parts_ptr[3];
  if (pP_ptr->Be_flg & PARTS_ON) {
    Esp_call(ESP_BIT(ESP_FIRE, 0x3, 0x13e8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  }
  pP_ptr = &pEm->pSin_parts_ptr[0];
  pP_ptr->Poly_rgb = 0x404040;
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->Poly_rgb = 0x484848;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->Poly_rgb = 0x707070;
  pP_ptr = &pEm->pSin_parts_ptr[5];
  pP_ptr->Poly_rgb = 0x707070;
  pP_ptr = &pEm->pSin_parts_ptr[9];
  pP_ptr->Poly_rgb = 0x505050;
  pP_ptr = &pEm->pSin_parts_ptr[10];
  pP_ptr->Poly_rgb = 0x484848;
  pP_ptr = &pEm->pSin_parts_ptr[11];
  pP_ptr->Poly_rgb = 0x404040;
  pP_ptr = &pEm->pSin_parts_ptr[12];
  pP_ptr->Poly_rgb = 0x505050;
  pP_ptr = &pEm->pSin_parts_ptr[13];
  pP_ptr->Poly_rgb = 0x404040;
  pP_ptr = &pEm->pSin_parts_ptr[14];
  pP_ptr->Poly_rgb = 0x404040;
}

void Em10_Spdm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xc, Rnd() * 8 + 4096), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[9];
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
  pP_ptr = &pEm->pSin_parts_ptr[3];
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

void Em10_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long One;
  short Spd[2] = {-250, 100};
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  MATRIX M;
  MATRIX M1;
  ulong i;
  PARTS_W *pP;
  PARTS_W *pP2;

  One = 1;
  if (EM10_FP(pEm)->Die_r0 == One) {
    Em10_die04(pEm, Kan, Seq);
    return;
  }
  if (EM10_FP(pEm)->Die_r0 == 2) {
    Em10_die03(pEm, Kan, Seq);
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
      if (G.Player.Be_flg & PL_AIM_UP) {
        EM10_FP(pEm)->Die_r0 = 2;
        Em10_die03(pEm, Kan, Seq);
        return;
      }
      if (pEm->Water || (G.Status_flg & STAT_SUB_PLAYER) || !(G.Option_flg & OPT_VIOLENCE_HIGH) ||
          (Rnd() & 3 && pEm->Routine_0 == RT_DIE)) {
        EM10_FP(pEm)->Die_r0 = One;
        Em10_die04(pEm, Kan, Seq);
        return;
      }
      *(ulong *)&pEm->Move_no = ((EM10_MOT_STAGGER_BACK - Flg_chk(pEm->Damage_flg & DMGF_FROM_BEHIND)) << 24) + 0x300;
      pEm->Routine_2 = 1;
      pEm->Super_vector.vx = 0;
      pEm->Super_vector.vy = 0;
      pEm->Super_vector.vz = 0;
      pEm->Timer0 = 0;
      pEm->Timer3 = 0;
      pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), Rnd() << 4, &pP_ptr->Workm, 0);
      Esp_call(ESP_BIT(ESP_GORE, 0x0, (Rnd() + 2000) * 2), Rnd() << 4, &pP_ptr->Workm, 0);
      i = (Rnd() & 3) + 2;
      do {
        Esp_call(ESP_BIT(ESP_FLESH, 0x2, Rnd() + 0xc00), Rnd() << 4, &pP_ptr->Workm, 0);
      } while (--i);
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_D, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      Snd_se_enem(EM10_SE_TEAR, pEm);
      EM10_FP(pEm)->Ground = pEm->Ground;
      Em_dead_flg_on(pEm);
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Add_speedXZ(pEm, 0);
      if (pEm->Routine_2 == 2) {
        pP_ptr = pEm->pSin_parts_ptr;
        RotMatrix(&pEm->Super_vector, &M);
        MulMatrix(pP_ptr->M, &M);
        pP_ptr++;
        TransposeMatrix(&M, &M1);
        MulMatrix2(&M1, pP_ptr->M);
      }
      if (pEm->Move_cnt && !(pEm->Move_cnt & 3)) {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 6000), Rnd() << 4, &pP_ptr->Workm, (SVECTOR *)&pEm->Spd_x);
      }
      break;
    case 2:
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Old_y = -200;
      pP_ptr->Cdir_x = 0;
      pP_ptr->Cdir_y = 0;
      pP_ptr->Cdir_z = 0x400;
      pEm->Pos_y = EM10_FP(pEm)->Ground;
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_CUT_IN_HALF;
      if (pEm->Routine_0 == RT_DIE) {
        pEm->Life = 10;
      }
      pEm->Type = TYPE_NO_TARGET | EM10_TYPE_CRAWL;
      pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
      pEm->Atd[0].At_w = 200;
      pEm->Atd[0].At_d = 200;
      pEm->Atd[0].W = 200;
      pEm->Atd[0].D = 200;
      pEm->Atd[0].Ofs_y = -350;
      pEm->Atd[0].At_h = 350;
      SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_MOVE, 0, 0);
      SET_MOTION(pEm, EM10_MOT_CRAWL, 0, 15, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      return;
  }
  if (pEm->Routine_2 < 2) {
    pP_ptr = pEm->pSin_parts_ptr;
    if (pEm->Move_cnt < 10) {
      pEm->Super_vector.vx -= pEm->Timer3 * 16;
      pEm->Super_vector.vy = 0;
      pEm->Super_vector.vz += pEm->Timer3 * 24;
      pEm->Timer3++;
    }
    if (pEm->Move_cnt >= 11 && pEm->Move_cnt < 30) {
      pEm->Super_vector.vx += pEm->Timer3 * 8;
      pEm->Super_vector.vy -= pEm->Timer0 * 2;
      pEm->Super_vector.vz -= pEm->Timer3 * 2;
      pEm->Timer3--;
      pEm->Timer0++;
    }
    if (pEm->Move_cnt >= 31 && pEm->Move_cnt < 50) {
      pEm->Super_vector.vx -= pEm->Timer3 * 4;
      pEm->Super_vector.vy += pEm->Timer0 * 2;
      pEm->Super_vector.vz -= pEm->Timer3 * 2;
      pEm->Timer3++;
      pEm->Timer0--;
    }
    RotMatrix(&pEm->Super_vector, &M);
    MulMatrix(pP_ptr->M, &M);
    pP_ptr++;
    TransposeMatrix(&M, &M1);
    MulMatrix2(&M1, pP_ptr->M);
  }
  if (pEm->Move_cnt == 20 && pEm->Routine_2 == 1) {
    pP = pEm->pSin_parts_ptr;
    pP[1].pSuper = &pEm->Super_matrix;
    pEm->Super_matrix = pP->Workm;
    pEm->Super_matrix.t[0] = pEm->Pos_x;
    pEm->Super_matrix.t[2] = pEm->Pos_z;
    pEm->Timer1 = 10;
    pEm->Timer2 = 2;
    pP2 = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x3, 0x1000), Rnd() << 4, &pP2[1].Workm, 0);
    Snd_se_enem(EM10_SE_TEAR, pEm);
  }
  if (pEm->Move_cnt >= 20 && pEm->Routine_2 == 1) {
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr[1].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[2].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[3].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[4].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[5].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[6].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    pP_ptr[7].Be_flg |= (PARTS_CULL | PARTS_NO_CULL);
    RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
    CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &M);
    *(long *)&pEm->Super_matrix.m[0][0] = *(long *)&M.m[0][0];
    *(long *)&pEm->Super_matrix.m[0][2] = *(long *)&M.m[0][2];
    *(long *)&pEm->Super_matrix.m[1][1] = *(long *)&M.m[1][1];
    *(long *)&pEm->Super_matrix.m[2][0] = *(long *)&M.m[2][0];
    *(long *)&pEm->Super_matrix.m[2][2] = *(long *)&M.m[2][2];
    pEm->Super_matrix.t[1] = pP_ptr->Pos_y + EM10_FP(pEm)->Ground;
    if (pEm->Timer2) {
      pEm->Pos_y += pEm->Timer1;
      pEm->Timer1 += 5;
      if (pEm->Move_cnt > 34) {
        pEm->Timer1 += 50;
      }
    }
    if (pEm->Pos_y > EM10_FP(pEm)->Ground - (pP_ptr->Pos_y + 200) && pEm->Timer2) {
      pEm->Timer1 = -(pEm->Timer1 >> 3);
      pEm->Pos_y = EM10_FP(pEm)->Ground - (pP_ptr->Pos_y + 300);
      pEm->Timer2--;
      Snd_se_enem(EM10_SE_THUD, pEm);
    }
  }
}

void Em10_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Spd[2] = {-450, 250};
  SVECTOR Sv;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer1 = 10;
      *(ulong *)&pEm->Move_no = ((EM10_MOT_STAGGER_BACK - Flg_chk(pEm->Damage_flg & DMGF_FROM_BEHIND)) << 24) + 0x300;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      break;
  }
}

void Em10_dm04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  MATRIX M;
  SVECTOR Rot;
  short Dir;

  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pDamage_work;
      pEm->Timer2 = BOW_FP(pP_ptr)->Hit_no;
      if (BOW_FP(pP_ptr)->Hit_no == 3 || BOW_FP(pP_ptr)->Hit_no == 6) {
        pEm->Damage_no = 3;
        break;
      }
      pEm->Timer0 = BOW_FP(pP_ptr)->Dir_y;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Be_flg &= ~PARTS_DETACH;
      if (!EM10_FP(pEm)->Dam_s) {
        if (Rnd() & 1) {
          Snd_se_enem(EM10_SE_VOICE_C, pEm);
        } else {
          Snd_se_enem(EM10_SE_VOICE_D, pEm);
        }
        EM10_FP(pEm)->Dam_s = 150;
      }
      pEm->Spd_x = 300;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Timer1 = 0;
      pEm->Timer3 = 50;
      Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      pP_ptr = &pEm->pSin_parts_ptr[pEm->Timer2];
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 6000), Dir, &pP_ptr->Workm, 0);
    case 1:
      Rot.vx = 0;
      Rot.vy = pEm->Timer0;
      Rot.vz = 0;
      RotMatrix(&Rot, &M);
      ApplyMatrixSV(&M, (SVECTOR *)&pEm->Spd_x, &Rot);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      pEm->Pos_x += Rot.vx;
      pEm->Pos_z += Rot.vz;
      pEm->Spd_x -= pEm->Timer1;
      pEm->Timer1 += pEm->Timer3;
      if (pEm->Spd_x < 0) {
        pEm->Routine_2 = 6;
      }
      break;
    case 2:
      pP_ptr = pEm->pSin_parts_ptr;
      pEm->Routine_2 = 3;
      pEm->Timer3 = (Rnd() & 0x3f) + 30;
      pEm->Timer1 = pP_ptr->Pos_y;
      pEm->Timer0 = 4096;
    case 3:
      if (--pEm->Timer3 == -1) {
        pEm->Routine_2 = 4;
      }
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      pP_ptr = pEm->pSin_parts_ptr;
      M = *(MATRIX *)pP_ptr->M;
      HMatrix(&GsIDMATRIX, &M, (MATRIX *)pP_ptr->M, pEm->Timer0);
      pP_ptr->Pos_y = pEm->Timer1;
      if (pEm->Timer0 > 1024) {
        pEm->Timer0 -= 512;
      }
      break;
    case 4:
      pEm->Routine_2 = 5;
      pEm->Timer3 = 20;
    case 5:
      if (--pEm->Timer3 == -1) {
        pEm->Routine_2 = 6;
      }
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      pP_ptr = pEm->pSin_parts_ptr;
      M = *(MATRIX *)pP_ptr->M;
      HMatrix(&GsIDMATRIX, &M, (MATRIX *)pP_ptr->M, pEm->Timer0);
      pP_ptr->Pos_y = pEm->Timer1;
      pEm->Timer0 += 153;
      break;
    case 6:
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Be_flg &= ~PARTS_DETACH;
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      if (Rnd() & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
      }
      break;
  }
}

void Em10_dm05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Spd[2] = {-450, 250};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_FALL_FORWARD, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Move_cnt = Rnd() & 7;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      if (pEm->Routine_1 != ITEM_BOWGUN) {
        pEm->Timer3 = Rnd() & 1;
        if (pEm->Timer3) {
          pP_ptr = &pEm->pSin_parts_ptr[3];
          pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
          BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 0x800;
          BOMB_FP(pP_ptr)->Cnt0 = 0;
          BOMB_FP(pP_ptr)->V0_z = 0;
          BOMB_FP(pP_ptr)->V0_y = -10;
          BOMB_FP(pP_ptr)->G = 0;
          BOMB_FP(pP_ptr)->Gxz = 0;
          pP_ptr->Poly_rgb = 0x10104f;
          Esp_kill(ESP_FIRE, 3, &pP_ptr->Workm);
          pEm->pSin_parts_ptr[4].Be_flg = 0;
          Snd_se_enem(EM10_SE_SPLAT, pEm);
          if (Rnd() & 1) {
            pP_ptr = &pEm->pSin_parts_ptr[5];
            pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
            BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 0x800;
            BOMB_FP(pP_ptr)->Cnt0 = 0;
            BOMB_FP(pP_ptr)->V0_z = 0;
            BOMB_FP(pP_ptr)->V0_y = -10;
            BOMB_FP(pP_ptr)->G = 0;
            BOMB_FP(pP_ptr)->Gxz = 0;
            pP_ptr->Poly_rgb = 0x10104f;
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), 0, &pP_ptr->Workm, 0);
            Esp_call(ESP_BIT(ESP_GORE, 0x0, 0x1000), Rnd() << 4, &pP_ptr->Workm, 0);
            Esp_kill(ESP_FIRE, 3, &pP_ptr->Workm);
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
            BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 0x800;
            BOMB_FP(pP_ptr)->Cnt0 = 0;
            BOMB_FP(pP_ptr)->V0_z = 0;
            BOMB_FP(pP_ptr)->V0_y = -10;
            BOMB_FP(pP_ptr)->G = 0;
            BOMB_FP(pP_ptr)->Gxz = 0;
            pP_ptr->Poly_rgb = 0x10104f;
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), 0, &pP_ptr->Workm, 0);
            Esp_kill(ESP_FIRE, 3, &pP_ptr->Workm);
            pEm->pSin_parts_ptr[7].Be_flg = 0;
          }
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5000), 0, &pP_ptr->Workm, &Sv);
        Sv.vy = 400;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), Rnd() << 2, &pP_ptr->Workm, &Sv);
        Sv.vy = 800;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 4000), Rnd() << 4, &pP_ptr->Workm, &Sv);
        Esp_call(ESP_BIT(ESP_GORE, 0x0, 0x1000), Rnd() << 4, &pP_ptr->Workm, 0);
      }
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(EM10_SE_VOICE_C, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      Em_dead_flg_on(pEm);
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      if (pEm->Routine_0 == RT_DIE) {
        if (!(Rnd() & 3) && pEm->Timer3) {
          EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
          SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
          break;
        }
        pEm->Life = 10;
      }
      if (pEm->Water || (G.Status_flg & STAT_SUB_PLAYER)) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
        SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
        break;
      }
      pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
      pEm->Atd[0].At_w = 200;
      pEm->Atd[0].At_d = 200;
      pEm->Atd[0].W = 200;
      pEm->Atd[0].D = 200;
      pEm->Atd[0].Ofs_y = -350;
      pEm->Atd[0].At_h = 350;
      pEm->Type = TYPE_NO_TARGET | EM10_TYPE_CRAWL;
      if (Rnd() & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_MOVE, 0, 0);
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_WAIT, 0, 0);
      }
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      break;
  }
}

void Em10_dm06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Spd[2] = {-450, 250};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + ((EM10_MOT_CRAWL_HIT << 24) + 0x300);
      pP_ptr = pEm->pSin_parts_ptr;
      pEm->Routine_2 = 1;
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = 0;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), 0, &pP_ptr->Workm, &Sv);
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(EM10_SE_VOICE_C, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em10_Ryudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
        if (!(pEm->Type & EM10_TYPE_BURNING) && EM10_FP(pEm)->Fire_c > 8) {
          Em10_Firedm(pEm);
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
        }
        EM10_FP(pEm)->Fire_c++;
      }
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      pEm->Type = EM10_TYPE_CRAWL;
      SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_MOVE, 0, 0);
      break;
  }
}

void Em10_dm07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  MATRIX M;
  MATRIX M1;
  VECTOR V;

  Sv.vx = 0;
  Sv.vy = 0;
  Sv.vz = 0;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pEm->Timer1 = 1;
      pEm->Timer2 = 0;
      if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
        pEm->Timer1 = -1;
      }
      pP_ptr = &pEm->pSin_parts_ptr[8];
      Sv.vy = 300;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pEm->Hokan_flg = 15;
      if ((EM10_FP(pEm)->Old_r & 0xff000000) == 0x01000000) {
        EM10_FP(pEm)->Next_r = EM10_FP(pEm)->Old_r;
      }
      if (pEm->Life < 0) {
        pEm->Life = 0;
        pEm->Timer2 = 1;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x3, 0x1f40), Rnd() << 4, &pP_ptr->Workm, &Sv);
        pEm->Hokan_flg = 15;
      }
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(EM10_SE_VOICE_C, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING) && DMG_IS_NEAR(pEm->Damage_no)) {
        Em10_Firedm(pEm);
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
      }
      pEm->Timer3 = 24;
      if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
        if (!(pEm->Type & EM10_TYPE_BURNING) && EM10_FP(pEm)->Fire_c > 8) {
          Em10_Firedm(pEm);
          EM10_FP(pEm)->Etc_flg |= EM10_ETC_LIFE_DRAIN;
        }
        EM10_FP(pEm)->Fire_c++;
        pEm->Timer3 = 2;
      }
      if (pEm->Routine_1 == ITEM_SUB_MACHINE_GUN || pEm->Routine_1 == ITEM_GATLING_GUN) {
        pEm->Timer3 = 2;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID && DMG_IS_NEAR(pEm->Damage_no)) {
        Em10_Ryudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        *(ulong *)&pEm->Routine_0 = EM10_FP(pEm)->Next_r;
        pEm->Routine_2++;
        EM10_FP(pEm)->Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GET_UP);
        pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
        pEm->Type &= ~TYPE_NO_TARGET;
        pEm->Atd[0].At_w = 500;
        pEm->Atd[0].At_d = 500;
        pEm->Atd[0].W = 500;
        pEm->Atd[0].D = 500;
        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
        break;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vz = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
      RotMatrix(&Sv, &M);
      MulMatrix(pP_ptr->M, &M);
      pP_ptr++;
      TransposeMatrix(&M, &M1);
      MulMatrix2(&M1, pP_ptr->M);
      if (pEm->Timer0++ >= 3) {
        pEm->Routine_2 = 2;
        pEm->Timer0 = 16;
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        *(ulong *)&pEm->Routine_0 = EM10_FP(pEm)->Next_r;
        pEm->Routine_2++;
        EM10_FP(pEm)->Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GET_UP);
        pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
        pEm->Type &= ~TYPE_NO_TARGET;
        pEm->Atd[0].At_w = 500;
        pEm->Atd[0].At_d = 500;
        pEm->Atd[0].W = 500;
        pEm->Atd[0].D = 500;
        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
        break;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vz = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
      RotMatrix(&Sv, &M);
      MulMatrix(pP_ptr->M, &M);
      pP_ptr++;
      TransposeMatrix(&M, &M1);
      MulMatrix2(&M1, pP_ptr->M);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        *(ulong *)&pEm->Routine_0 = EM10_FP(pEm)->Next_r;
        pEm->Routine_2++;
        EM10_FP(pEm)->Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GET_UP);
        pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
        pEm->Type &= ~TYPE_NO_TARGET;
        pEm->Atd[0].At_w = 500;
        pEm->Atd[0].At_d = 500;
        pEm->Atd[0].W = 500;
        pEm->Atd[0].D = 500;
        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
      }
      break;
  }
}

void Em10_dm08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  ulong Flg;
  uchar Em10_dm08_mot[8] = {
    EM10_MOT_FLINCH_B, EM10_MOT_FLINCH_A, EM10_MOT_FLINCH_C, EM10_MOT_FLINCH_A,
    EM10_MOT_FLINCH_A, EM10_MOT_FLINCH_B, EM10_MOT_FLINCH_A, EM10_MOT_FLINCH_C,
  };

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em10_dm08_mot[Rnd() & 7] << 24) + 0x700;
      pEm->Routine_2 = 1;
      pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      if (DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 256 - Rnd() * 2;
        Sv.vy = 312 - Rnd() * 4;
        Sv.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, Rnd() * 8 + 7000), pEm->Timer0, &pP_ptr->Workm, &Sv);
      } else {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv.vx = 127 - Rnd();
        Sv.vy = 927 - Rnd();
        Sv.vz = 127 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, Rnd() * 8 + 6096), pEm->Timer0, &pP_ptr->Workm, &Sv);
      }
      if (!EM10_FP(pEm)->Dam_s) {
        Snd_se_enem(EM10_SE_VOICE_C, pEm);
        EM10_FP(pEm)->Dam_s = 150;
      }
      pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      pEm->Spd_x = (Rnd() & 0x3f) + 20;
      pEm->Spd_z = 64 - (Rnd() & 0x7f);
      Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y + 0x800);
      pEm->Cdir_y += 64 - (Rnd() & 0x7f);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM10_MV_WALK, 0, 0);
      if (Rnd() & 1) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_CHASE, 0, 0);
      }
      Flg = !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 5000 &&
          !(G.Player.Damage_cnt & DAMAGE_LOCK) &&
            !(Rnd() & 7);
      if (Flg) {
        SET_ROUTINE(pEm, RT_MOVE, EM10_MV_DIVE, 0, 0);
      }
      break;
  }
}

void Em10_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_COUNTED)) {
    G.Zonbi_cnt++;
    EM10_FP(pEm)->Etc_flg |= EM10_ETC_COUNTED;
  }
  EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_LYING;
  if (G.Player.Routine_0 == RT_EM_DAMAGE && G.Player.pEnemy_ptr == pEm) {
    G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
    G.Player.Neck_flg &= ~NECK_FORWARD;
    pEm->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
    SET_ROUTINE(&G.Player, RT_MOVE, PL_MV_IDLE, 0, 0);
    G.Player.Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
  }
  if (pEm->Routine_2 == 0) {
    pEm->pSin_parts_ptr[3].Be_flg |= PARTS_CULL;
    pEm->pSin_parts_ptr[4].Be_flg |= PARTS_CULL;
    pEm->pSin_parts_ptr[6].Be_flg |= PARTS_CULL;
    pEm->pSin_parts_ptr[7].Be_flg |= PARTS_CULL;
    pEm->pSin_parts_ptr[8].Be_flg |= PARTS_CULL;
  }
  if (pEm->Type & EM10_TYPE_CRAWL) {
    Em10_haidie[pEm->Routine_1 - 1](pEm, Kan, Seq);
  } else if (EM10_FP(pEm)->Etc_flg & EM10_ETC_GET_UP) {
    Em10_die05(pEm, Kan, Seq);
  } else if (EM10_FP(pEm)->Etc_flg & EM10_ETC_DOWN) {
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), 0, &pP_ptr->Workm, 0);
    Snd_se_enem(Rnd() & 1 ? EM10_SE_VOICE_D : EM10_SE_VOICE_B, pEm);
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
      Em10_Firedm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
      Em10_Ryudm(pEm);
    }
    if ((pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) &&
        !(pEm->Type & EM10_TYPE_BURNING)) {
      Em10_Tudm(pEm);
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em10_Spdm(pEm);
    }
    SET_ROUTINE(pEm, RT_DEAD, 9, 0, 0);
  } else {
    Em10_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
  }
}

void Em10_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[2] = {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer2 = Rnd() & 1;
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_DRAIN_DEATH) {
        pEm->Timer2 = 0;
      }
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      if (pEm->Timer2) {
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      }
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[pEm->Timer2] << 24) + pEm->Timer2 * 0xa0000 + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Neck_flg |= NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      if (DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW) {
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vx = pP_ptr->Pos_x;
        Sv.vy = pP_ptr->Pos_y + 300;
        Sv.vz = pP_ptr->Pos_z;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      } else {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv.vx = 0;
        Sv.vy = 800;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      if (Rnd() & 1) {
        Snd_se_enem(EM10_SE_VOICE_D, pEm);
      } else {
        Snd_se_enem(EM10_SE_VOICE_B, pEm);
      }
      Em_dead_flg_on(pEm);
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
      }
      pEm->Timer3 = 0;
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em10_Ryudm(pEm);
        if (Rnd() & 1) {
          pP_ptr = &pEm->pSin_parts_ptr[8];
          pP_ptr->Be_flg |= PARTS_RYU;
          RYU_FP(pP_ptr)->Gt3_y = 0;
          RYU_FP(pP_ptr)->Gt4_y = 0;
          RYU_FP(pP_ptr)->R_timer = -32738;
          RYU_FP(pP_ptr)->Gt3_gy = 10;
          RYU_FP(pP_ptr)->Gt4_gy = 10;
          pP_ptr->Poly_rgb = 0x304040;
          Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
          pEm->Timer3 = 1;
        }
      }
      if ((pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) &&
          !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Tudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_FLAMETHROWER && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
      }
      pEm->Spd_x = 11;
    case 1:
      if (DMG_ZONE(pEm->Damage_no) != DMG_ZONE_LOW) {
        if (pEm->Move_cnt >= pEm->Timer2 * 10 + 4 && pEm->Move_cnt <= pEm->Timer2 * 10 + 16) {
          if (pEm->Move_cnt & 1) {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = pP_ptr->Pos_x;
            Sv.vy = pP_ptr->Pos_y + 500;
            Sv.vz = pP_ptr->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 4048), Rnd() << 4, &pP_ptr->Workm, &Sv);
          }
        }
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      if (!(Rnd() & 3) && !(EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) && !pEm->Water && !pEm->Timer3 &&
          !(G.Status_flg & STAT_SUB_PLAYER)) {
        pEm->Life = 1;
        pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_MID | BE_JTG_LOW)) | 0x4000000;
        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        pEm->Type = TYPE_NO_TARGET | EM10_TYPE_CRAWL;
        if (!(Rnd() & 7)) {
          SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_MOVE, 0, 0);
        } else {
          SET_ROUTINE(pEm, RT_MOVE, EM10_CRAWL_WAIT, 0, 0);
        }
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      }
      break;
  }
}

void Em10_die01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[2] = {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_CRAWL_DIE, 0, 15, 0);
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      pEm->Neck_flg |= NECK_OFF;
      pP_ptr = pEm->pSin_parts_ptr;
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Sv.vx = 0;
      Sv.vy = 300;
      Sv.vz = 0;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      Snd_se_enem(Rnd() & 1 ? EM10_SE_VOICE_D : EM10_SE_VOICE_B, pEm);
      Em_dead_flg_on(pEm);
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID && !(EM10_FP(pEm)->Etc_flg & EM10_ETC_ACID)) {
        Em10_Ryudm(pEm);
      }
      if ((pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) &&
          !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Tudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Em10_die02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Spd[2] = {-450, 250};
  PARTS_W *pP_ptr;
  PARTS_W *pO;
  SVECTOR Sv;
  uchar Em10_die02_mot[2] = {EM10_MOT_FALL_BACK, EM10_MOT_FALL_FORWARD};
  PARTS_W *pB;

  if (EM10_FP(pEm)->Die_r0 == 1) {
    Em10_die04(pEm, Kan, Seq);
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
      if (Rnd() & 3 && !(G.Player.Be_flg & PL_AIM_UP) && pEm->Routine_1 != ITEM_G_LAUNCHER_GRENADE &&
          pEm->Routine_1 != ITEM_ROCKET_LAUNCHER) {
        EM10_FP(pEm)->Die_r0 = 1;
        Em10_die04(pEm, Kan, Seq);
        break;
      }
      if ((pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) &&
          !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Tudm(pEm);
      }
      if (Rnd() >> (Rnd() & 7) & 3 && pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        EM10_FP(pEm)->Die_r0 = 1;
        Em10_die04(pEm, Kan, Seq);
        break;
      }
      pEm->Timer3 = (pEm->Damage_flg & DMGF_FROM_BEHIND) >> 5;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      if (!pEm->Timer3) {
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      }
      *(ulong *)&pEm->Move_no = ((EM10_MOT_STAGGER_BACK - pEm->Timer3) << 24) + 0x300;
      pEm->Routine_2 = 1;
      pEm->Timer1 = 10;
      pEm->Spd_x = Spd[pEm->Timer3];
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pP_ptr = &pEm->pSin_parts_ptr[8];
      pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
      BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 0x800;
      BOMB_FP(pP_ptr)->Cnt0 = 0;
      BOMB_FP(pP_ptr)->V0_z = 400;
      BOMB_FP(pP_ptr)->V0_y = -100;
      BOMB_FP(pP_ptr)->G = 10;
      BOMB_FP(pP_ptr)->Gxz = -50;
      pP_ptr->Poly_rgb = 0x101030;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 3000), Rnd() << 4, &pP_ptr->Workm, 0);
      Esp_kill(ESP_FIRE, 3, &pP_ptr->Workm);
      pB = pEm->pSin_parts_ptr;
      pP_ptr = &pB[9];
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_RIGHT)) {
        pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_FLY_OFF : 0;
        pP_ptr->Old_x = pEm->Cdir_y + 0x800;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 100;
        pP_ptr->Old_y = 0;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = pEm->Cdir_y;
        pP_ptr->Old_z2 = 0x400;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      } else {
        pP_ptr->Be_flg = 0;
        pP_ptr[1].Be_flg = 0;
        Esp_kill(ESP_FIRE, 3, &pB[10].Workm);
        pP_ptr[2].Be_flg = 0;
        Esp_kill(ESP_FIRE, 3, &pB[11].Workm);
      }
      pB = pEm->pSin_parts_ptr;
      pP_ptr = &pB[12];
      if (!(EM10_FP(pEm)->Etc_flg & EM10_ETC_NO_ARM_LEFT) && !(Rnd() & 1)) {
        pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_FLY_OFF : 0;
        pP_ptr->Old_x = pEm->Cdir_y + 0x800;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 100;
        pP_ptr->Old_y = 0;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = pEm->Cdir_y;
        pP_ptr->Old_z2 = 0x400;
        pP_ptr = &pB[13];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      }
      pP_ptr = &pEm->pSin_parts_ptr[11];
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x20;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x20;
      if (G.Option_flg & OPT_VIOLENCE_HIGH) {
        pO = pEm->pSin_parts_ptr;
        pP_ptr = &pO[16];
        pO->pTex = pP_ptr->pTex;
        pO->pHandle = pP_ptr->pHandle;
        pO->pVtx = pP_ptr->pVtx;
        pO->pTmd = pP_ptr->pTmd;
        pO->Tex_w = pP_ptr->Tex_w;
        pO->Tex_h = pP_ptr->Tex_h;
        pO->Poly_rgba = pP_ptr->Poly_rgba;
        pO->pModel = pP_ptr->pModel;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vx = 0;
      Sv.vy = -500;
      Sv.vz = 0;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &Sv);
      Esp_call(ESP_BIT(ESP_GORE, 0x0, (Rnd() + 4000) * 4), Rnd() << 4, &pP_ptr->Workm, &Sv);
      Snd_se_enem(EM10_SE_SPLAT, pEm);
      Em_dead_flg_on(pEm);
      pEm->Spd_x = 11;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Add_speedXZ(pEm, 0);
      if (pEm->Timer1) {
        if (!(pEm->Timer1 & 1)) {
          pP_ptr = pEm->pSin_parts_ptr;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm,
                   (SVECTOR *)&pEm->Spd_x);
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm,
                   (SVECTOR *)&pEm->Spd_x);
        }
        pEm->Timer1--;
      }
      break;
    case 2:
      if (Rnd() & 1) {
        pEm->Routine_2 = 5;
        break;
      }
      *(ulong *)&pEm->Move_no = (Em10_die02_mot[pEm->Timer3] << 24) + (pEm->Timer3 * 15 + 10) * 0x10000 + 0x700;
      pEm->Routine_2 = 3;
    case 3:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 4:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
    case 5:
      pEm->Routine_2 = 6;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      pEm->Timer0 = (Rnd() & 0x1f) + 15;
    case 6:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM10_MOT_FALL_FORWARD, 0, 7, 0);
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em10_die03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[2] = {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK};
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  short Dir;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer2 = Rnd() & 1;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      if (pEm->Timer2) {
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      }
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[pEm->Timer2] << 24) + pEm->Timer2 * 0xa0000 + 0x300;
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pP_ptr = &pEm->pSin_parts_ptr[8];
      Sv.vx = pP_ptr->Pos_x;
      Sv.vy = pP_ptr->Pos_y + 300;
      Sv.vz = pP_ptr->Pos_z;
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      Sv.vy -= 400;
      Esp_call(ESP_BIT(ESP_GORE, 0x0, 0x1b58), Dir, &pP_ptr->Workm, &Sv);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1f40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pEm->Neck_flg = NECK_OFF;
      pP_ptr = &pEm->pSin_parts_ptr[8];
      pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
      BOMB_FP(pP_ptr)->V0_x = Dir + 0x800;
      BOMB_FP(pP_ptr)->Cnt0 = 0;
      BOMB_FP(pP_ptr)->V0_z = 400;
      BOMB_FP(pP_ptr)->V0_y = -100;
      BOMB_FP(pP_ptr)->G = 10;
      BOMB_FP(pP_ptr)->Gxz = -50;
      pP_ptr->Poly_rgb = 0x101040;
      Esp_kill(ESP_FIRE, 3, &pP_ptr->Workm);
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      COLOR_CH_FP(pP_ptr)->Color1 = 64;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      Snd_se_enem(EM10_SE_SPLAT, pEm);
      Em_dead_flg_on(pEm);
      pEm->Spd_x = 11;
      if (Rnd() & 1) {
        pEm->Routine_2 = 3;
        break;
      }
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
    case 3:
      pEm->Routine_2 = 4;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
      pEm->Timer0 = (Rnd() & 0x3f) + 30;
    case 4:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 1;
        SET_MOTION(pEm, EM10_MOT_FALL_FORWARD, 0, 15, 0);
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em10_die04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[2] = {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK};
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  ulong i;
  uchar Se;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Neck_flg |= NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      i = (Rnd() & 3) + 1;
      if (pEm->Routine_1 != ITEM_BOWGUN) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = -300;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8096), pEm->Timer0, &pP_ptr->Workm, &Sv);
        Sv.vx = 0;
        Sv.vy = -100;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Timer0, &pP_ptr->Workm, &Sv);
        do {
          Sv.vx = 256 - Rnd() * 2;
          Sv.vy = 56 - Rnd() * 2;
          Sv.vz = 256 - Rnd() * 2;
          Esp_call(ESP_BIT(ESP_FLESH, 0x2, Rnd() * 4 + 1536), pEm->Timer0 + 512 - Rnd() * 4, &pP_ptr->Workm, &Sv);
        } while (--i);
      } else {
        pP_ptr = pEm->pDamage_work;
        pEm->Timer2 = BOW_FP(pP_ptr)->Hit_no;
        pP_ptr = &pEm->pSin_parts_ptr[pEm->Timer2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Timer0, &pP_ptr->Workm, 0);
      }
      pEm->Timer2 = ~Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) & 1;
      EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      if (pEm->Timer2) {
        EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      }
      *(ulong *)&pEm->Move_no = (Em10_mv06_mot[pEm->Timer2] << 24) + 0xf0f00;
      pEm->Routine_2 = 1;
      if (Rnd() & 1) {
        Se = EM10_SE_VOICE_D;
      } else {
        Se = EM10_SE_VOICE_B;
      }
      Snd_se_enem(Se, pEm);
      Em_dead_flg_on(pEm);
      pEm->Spd_x = 400;
      pEm->Spd_z = 0;
    case 1:
      if (pEm->Routine_1 != ITEM_BOWGUN) {
        if (pEm->Move_cnt >= pEm->Timer2 * 10 + 4 && pEm->Move_cnt <= pEm->Timer2 * 10 + 16) {
          if (pEm->Move_cnt & 1) {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = pP_ptr->Pos_x;
            Sv.vy = pP_ptr->Pos_y + 500;
            Sv.vz = pP_ptr->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 4048), Rnd() << 4, &pP_ptr->Workm, &Sv);
          }
        }
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, pEm->Timer2 << 11);
      pEm->Spd_x -= 50;
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      if (!pEm->Spd_x) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Em10_die05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_die05_tbl[3][3] = {
    {55, EM10_MOT_LIE_FACE_UP, EM10_MOT_FALL_FORWARD}, {40, EM10_MOT_LIE_FACE_DOWN, EM10_MOT_FALL_FORWARD},
    {0, EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_FORWARD},
  };
  SVECTOR Sv;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      if (EM10_FP(pEm)->Mot_dm == 1) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
      }
      if (pEm->Move_cnt < Em10_die05_tbl[EM10_FP(pEm)->Mot_dm][0]) {
        *(ulong *)&pEm->Move_no = (Em10_die05_tbl[EM10_FP(pEm)->Mot_dm][1] << 24) + 0x1f00;
        pEm->Timer3 = 0;
      } else {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_FACE_UP;
        *(ulong *)&pEm->Move_no = (Em10_die05_tbl[EM10_FP(pEm)->Mot_dm][2] << 24) + 0x1e1f00;
        pEm->Timer3 = 1;
      }
      pP = pEm->pSin_parts_ptr + 8;
      pEm->Routine_2 = 1;
      pEm->Neck_flg |= NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Sv.vx = pP->Pos_x;
      Sv.vy = pP->Pos_y + 300;
      Sv.vz = pP->Pos_z;
      pP = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv);
      Snd_se_enem(Rnd() & 1 ? EM10_SE_VOICE_D : EM10_SE_VOICE_B, pEm);
      Em_dead_flg_on(pEm);
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME && !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em10_Ryudm(pEm);
        pP = pEm->pSin_parts_ptr + 8;
        pP->Be_flg |= PARTS_RYU;
        RYU_FP(pP)->R_timer = -0x7fe2;
        RYU_FP(pP)->Gt3_y = 0;
        RYU_FP(pP)->Gt4_y = 0;
        RYU_FP(pP)->Gt3_gy = 10;
        RYU_FP(pP)->Gt4_gy = 10;
        pP->Poly_rgb = 0x304040;
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, 0xfa0), pEm->Cdir_y, &pP->Workm, 0);
      }
      if ((pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) &&
          !(pEm->Type & EM10_TYPE_BURNING)) {
        Em10_Tudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em10_Spdm(pEm);
      }
      pEm->Spd_x = 11;
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        if (pEm->Timer3 == 0) {
          pEm->Routine_2 = 2;
        } else {
          pEm->Routine_2 = 3;
        }
      }
      break;
    case 2:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Hokan_flg == 0) {
        pEm->Routine_2 = 3;
      }
      break;
    case 3:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Em10_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em10_sce[pEm->Routine_1])();
}

void Em10_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_STAND, 0, 15, 0);
      pEm->Routine_2 = 1;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Hokan_flg == 0) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
  }
}

void Em10_sce01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (EM10_FP(pEm)->Walk_no << 24) + 0xf00;
    case 1:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x24);
      Spd_get(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em10_sce02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pAt;

  pAt = G.pEnemy[pEm->Sce_free3];
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_DIVE, 0, 15, 0);
      pEm->Routine_2 = 1;
      Goto00(pEm, pAt->Pos_x, pAt->Pos_z, 0x400);
      pEm->Timer0 = 0;
      Snd_se_enem(EM10_SE_VOICE_A, pEm);
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      if (++pEm->Timer0 & 1) {
        Spd_get(pEm, Kan, Seq, 0);
      } else {
        pEm->Spd_x >>= 2;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 17) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM10_MOT_KNEEL_TO_EAT, 0, 15, 0);
      pEm->Routine_2 = 3;
      Set_base_pos(pAt, Kan, Seq, 0);
      SET_ROUTINE(pAt, RT_SCE, 32, 0, 0);
      pAt->pEnemy_ptr = pEm;
      pAt->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
      pAt->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      pEm->Be_flg |= BE_GRAB;
      pAt->Be_flg |= BE_GRAB;
    case 3:
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 4:
      SET_ROUTINE(pEm, RT_SPECIAL, 3, 2, 0);
      break;
  }
}

void Em10_sce03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv0a_mot[8] = {
    EM10_MOT_EAT_A, EM10_MOT_EAT_B, EM10_MOT_EAT_C, EM10_MOT_EAT_A,
    EM10_MOT_EAT_B, EM10_MOT_EAT_C, EM10_MOT_EAT_A, EM10_MOT_EAT_B,
  };
  SVECTOR Sv;
  ENEMY_WORK *pAt;
  PARTS_W *pP_ptr;

  pAt = G.pEnemy[pEm->Sce_free3];
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + ((EM10_MOT_EAT_GET_UP << 24) + 0xf00);
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      Goto00(pEm, pAt->Pos_x, pAt->Pos_z, 16);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16));
      break;
    case 2:
      pEm->Routine_2 = 3;
      *(ulong *)&pEm->Move_no = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x700;
    case 3:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (!pEm->Hokan_flg) {
        Foot_set_pl(pEm, 0, 1);
      }
      if (*pEm->pNow_seq & EM10_SEQ_EAT_BLOOD) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 200;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6072), Rnd() << 4, &pP_ptr[8].Workm, &Sv);
      }
      break;
    case 4:
      *(ulong *)&pEm->Move_no = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x30000;
      pEm->Routine_2 = 1;
      break;
  }
}

void Em10_sce04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Em10_mv06_mot[2] = {EM10_MOT_FALL_FORWARD, EM10_MOT_FALL_BACK};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM10_MOT_FALL_BACK, 10, 3, 0);
      EM10_FP(pEm)->Etc_flg |= EM10_ETC_FACE_UP;
      pEm->Timer2 = 1;
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pP_ptr = pEm->pSin_parts_ptr + 8;
      Sv.vx = pP_ptr->Pos_x;
      Sv.vy = pP_ptr->Pos_y + 300;
      Sv.vz = pP_ptr->Pos_z;
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 8000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      Sv.vy -= 400;
      Esp_call(ESP_BIT(ESP_GORE, 0x0, 0x1b58), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1f40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pP_ptr = pEm->pSin_parts_ptr + 8;
      pEm->Neck_flg = NECK_OFF;
      pP_ptr->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
      BOMB_FP(pP_ptr)->V0_y = -100;
      BOMB_FP(pP_ptr)->V0_x = 0;
      BOMB_FP(pP_ptr)->Cnt0 = 0;
      BOMB_FP(pP_ptr)->V0_z = 0;
      BOMB_FP(pP_ptr)->G = 10;
      BOMB_FP(pP_ptr)->Gxz = 0;
      pP_ptr->Poly_rgb = 0x101040;
      pP_ptr = pEm->pSin_parts_ptr;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      Snd_se_enem(EM10_SE_SPLAT, pEm);
      Em_dead_flg_on(pEm);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Hokan_flg == 0) {
        Foot_set_pl(pEm, 0, 1);
      }
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Em10_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  KAGE_WORK *pKage;
  PARTS_W *pP_ptr;
  ulong i;

  pKage = pEm->pKage_work;
  switch (pEm->Routine_1) {
    case 0:
      pEm->Neck_flg |= NECK_OFF;
      SET_MOTION(pEm, EM10_MOT_LIE_FACE_DOWN, 0, 7, 0);
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) {
        SET_MOTION(pEm, EM10_MOT_LIE_FACE_UP, 0, 7, 0);
      }
      pEm->Be_flg |= BE_NO_OBA;
      pEm->Life = -1;
      pEm->Routine_1 = 1;
      Kage_work9_color_set(pKage, G.Kage_rgb);
      pEm->Timer2 = 120;
      pEm->Timer0 = 40;
      EM10_FP(pEm)->W_timer = 0;
      pEm->Spd_x = 0;
      Em_dead_flg_on(pEm);
      pEm->pSin_parts_ptr[3].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[4].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[6].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[7].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[8].Be_flg |= PARTS_CULL;
      if (Rnd() % 3) {
        pEm->Routine_1 = 8;
        return;
      }
      pEm->Timer1 = 0;
    case 1:
      if (pEm->Timer2) {
        pEm->Timer2--;
        pKage->Half_x += 5;
        pKage->Half_z += 5;
      }
      pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      pEm->Timer3 = (Rnd() & 0xf) + 1;
      pEm->Routine_1 = 3;
      if (--pEm->Timer0 == -1) {
        pEm->Routine_1 = 4;
        pEm->Timer0 = 30;
        break;
      }
    case 3:
      if (pEm->Timer2) {
        pEm->Timer2--;
        pKage->Half_x += 5;
        pKage->Half_z += 5;
      }
      if (--pEm->Timer3 == -1) {
        pEm->Routine_1 = 1;
      }
      break;
    case 4:
      if (--pEm->Timer3 == -1) {
        pEm->Routine_1 = 5;
      }
      break;
    case 5:
      pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 6:
      pEm->Timer3 = (Rnd() & 0x3f) + 60;
      pEm->Routine_1 = 4;
      if (--pEm->Timer0 == -1) {
        pEm->Routine_1 = 7;
        pEm->pSin_parts_ptr[3].Be_flg |= PARTS_CULL;
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_CULL;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_CULL;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_CULL;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_CULL;
      }
      break;
    case 7:
      break;
    case 8:
      if (pEm->Timer2) {
        pEm->Timer2--;
        pKage->Half_x += 5;
        pKage->Half_z += 5;
      }
      if (!pEm->Timer2) {
        pEm->Routine_1 = 7;
      }
      break;
    case 9:
      SET_MOTION(pEm, EM10_MOT_CRAWL_DIE, 0, 7, 0);
      if (EM10_FP(pEm)->Etc_flg & EM10_ETC_FACE_UP) {
        SET_MOTION(pEm, EM10_MOT_LIE_FACE_UP, 0, 7, 0);
      }
      pEm->Routine_1 = 10;
    case 10:
      pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 11:
      pEm->Routine_1 = 0;
      break;
  }
  pEm->Timer1++;
  if (pEm->Type & EM10_TYPE_BURNING) {
    pP_ptr = pEm->pSin_parts_ptr;
    i = 15;
    if ((pP_ptr->Poly_rgb & 0xff) != 16 && !(pEm->Timer1 & 3)) {
      do {
        pP_ptr->Poly_rgb -= 0x10101;
        pP_ptr++;
      } while (--i);
    }
  }
  if (pEm->Water) {
    if (!(EM10_FP(pEm)->W_timer & 0x80)) {
      pEm->Pos_y -= 5;
      if (pEm->Pos_y < pEm->Water + 300) {
        pEm->Pos_y = pEm->Water + 300;
        EM10_FP(pEm)->W_timer = 128;
      }
    } else if (EM10_FP(pEm)->W_timer < 160) {
      pEm->Pos_y -= 2;
    } else {
      pEm->Pos_y += 2;
      if (EM10_FP(pEm)->W_timer == 191) {
        EM10_FP(pEm)->W_timer = 128;
      }
    }
    EM10_FP(pEm)->W_timer++;
  }
}

void Pldamege_Em110(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em10_tbl[pEm->Routine_1])();
  if (pEm->Water && pEm->pSin_parts_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xf) == 1) {
    Em10_water(pEm);
  }
}

void Em10_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pAi;
  ENEMY_WORK *pT;
  SVECTOR Sv;
  PARTS_W *pP;
  ulong i;
  short Ck_flg;
  uchar Em10_pldm00_mot[2] = {EM10_PLMOT_GRABBED_FRONT, EM10_PLMOT_GRABBED_BACK};
  short Em10_pldm00_blo[2][3] = {{0, 200, 100}, {-100, 100, -200}};

  pAi = pEm->pEnemy_ptr;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em10_pldm00_mot[pEm->Routine_1] << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0x800;
      pEm->Timer2 = 0;
      Goto00(pEm, pAi->Pos_x, pAi->Pos_z, 0x800);
      if (pEm->Routine_1 & 1) {
        pEm->Cdir_y += 0x800;
        pEm->Timer0 = 0;
      }
      Em10_pldm00_hajiki[0] = 0xff;
      Em10_pldm00_hajiki[1] = 0xff;
      Em10_pldm00_hajiki[2] = 0xff;
      Em10_pldm00_hajiki[3] = 0xff;
      Em10_hajiki_no = 0;
      Snd_se_stad(((Rnd() & 1) << 17) | 0x4000001, (VECTOR *)&pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      pEm->Timer1 = 0;
    case 1:
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_MOTION(pEm, Em10_pldm00_mot[pEm->Routine_1] + 1, 0, 0, 0);
      pEm->Routine_2 = 3;
    case 3:
      if (pEm->Move_cnt == 15) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
        Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
        Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800,
                 &pP[8].Workm, &Sv);
        pEm->Timer2 = 0;
      }
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 4:
      *(ulong *)&pEm->Move_no = ((Em10_pldm00_mot[pEm->Routine_1] + 2) << 24) + 0x700;
      pEm->Routine_2 = 5;
      if (pEm->Timer2) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
        Sv.vy = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
        Sv.vz = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), pEm->Cdir_y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800,
                 &pP[8].Workm, &Sv);
      }
    case 5:
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Move_cnt >= 9 && pEm->Move_cnt < 14) {
        Ck_flg = pEm->At_em_flg;
        Ck_flg <<= 2;
        i = 2;
        while (Ck_flg) {
          if (Ck_flg & 0x8000 && !(pEm->Timer1 >> i & 1)) {
            pT = G.pEnemy[i];
            if (pT->Id & 0x10 && pT->Life >= 0 && !(pT->Type & EM10_TYPE_CRAWL) && !pT->Damage_cnt &&
                !(EM10_FP(pT)->Etc_flg & EM10_ETC_PUSHED) && !(pT->Type & TYPE_NO_TARGET)) {
              SET_ROUTINE(pT, RT_MOVE, EM10_MV_PUSHED, 0, 0);
              pT->Timer3 = ~Cdir_ck2(pEm, pT) & 1;
            }
          }
          i++;
          Ck_flg <<= 1;
        }
        pEm->Timer1 |= pEm->At_em_flg;
      }
      break;
    case 6:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Neck_flg &= ~NECK_FORWARD;
      pEm->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
      pAi->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
      break;
  }
}

void Em10_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em10_pldm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pAi;
  SVECTOR Sv;
  uchar Em10_pldm02_mot[2] = {EM10_PLMOT_CRAWL_GRABBED_FRONT, EM10_PLMOT_CRAWL_GRABBED_BACK};
  short Em10_pldm02_blo[2][3] = {{-400, -100, 0}, {200, -100, 0}};
  PARTS_W *pP_ptr;

  pAi = pEm->pEnemy_ptr;
  pEm->Be_flg |= BE_NO_PUSH;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em10_pldm02_mot[pEm->Routine_1 - 2] << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer0 = 2048;
      Goto00(pEm, pAi->Pos_x, pAi->Pos_z, 2048);
      if (pEm->Routine_1 & 1) {
        pEm->Cdir_y += 2048;
        pEm->Timer0 = 0;
      }
      Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      SET_MOTION(pEm, Em10_pldm02_mot[pEm->Routine_1 - 2] + 1, 0, 0, 0);
      pEm->Routine_2 = 3;
    case 3:
      if (!pEm->Move_cnt) {
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
        Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
        Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 4048), pEm->Cdir_y + Rnd() * 2 - 256 + (pEm->Routine_1 & 1) * 2048,
                 &pP_ptr->Workm, &Sv);
      }
      if (pEm->Move_cnt == 3) {
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv.vx = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
        Sv.vy = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
        Sv.vz = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6096), pEm->Cdir_y + Rnd() * 2 - 256 + (pEm->Routine_1 & 1) * 2048,
                 &pP_ptr->Workm, &Sv);
      }
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 4:
      *(ulong *)&pEm->Move_no = ((Em10_pldm02_mot[pEm->Routine_1 - 2] + 2) << 24) + 0x700;
      pEm->Routine_2 = 5;
      goto turn;
    case 6:
      SET_MOTION(pEm, EM10_PLMOT_CRAWL_GRAB_RECOVER, 0, 0, 0);
      pEm->Routine_2 = 7;
      if (pEm->Routine_1 & 1) {
        pEm->Cdir_y += 2048;
        pEm->Timer0 = 2048;
      }
    case 5:
    case 7:
    turn:
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 8:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Neck_flg &= ~NECK_FORWARD;
      pEm->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
      pAi->Be_flg &= ~(BE_GRAB | BE_NO_PUSH);
      break;
  }
}

void Pldie_Em110(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldie_Em10_tbl[pEm->Routine_1])();
  if (pEm->Water && pEm->pSin_parts_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xf) == 1) {
    Em10_water(pEm);
    Snd_se_stad(SE_BIT(SE_ROOM, 2, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void Em10_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pP;
  PARTS_W *pP2;
  SVECTOR Sv;
  uchar Em10_pldie00_mot[2] = {EM10_PLMOT_DIE_FACE_UP, EM10_PLMOT_DIE_FACE_DOWN};

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em10_pldie00_mot[pEm->Routine_1] << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0x800;
      if (pEm->Routine_1 & 1) {
        pEm->Timer0 = 0;
      }
      pEm->Neck_flg |= NECK_OFF;
      Snd_se_stad(SE_BIT(SE_CORE, 3, SE_3D), (VECTOR *)&pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      Rumble_ramp(33, 50, 150, 0);
      Rumble_set(8, 250, 33);
      Rumble_pulse(50, 65);
      Rumble_set(6, 250, 75);
      Rumble_set(6, 250, 86);
      Rumble_set(6, 250, 115);
      Rumble_ramp(90, 250, 0, 121);
    case 1:
      pEm->Cdir_y += pEm->Timer0;
      Null_pos_set(pEm, Kan, Seq, 0);
      pEm->Cdir_y -= pEm->Timer0;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Move_cnt >= 41 && pEm->Move_cnt < 99 && !(pEm->Move_cnt & 1)) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 0xbd0), Rnd() << 4, &pP[8].Workm, &Sv);
      }
      if (pEm->Move_cnt >= 100 && pEm->Move_cnt < 105) {
        pP2 = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x17d0), Rnd() << 4, &pP2[8].Workm, &Sv);
        pP2 = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1bd0), Rnd() << 4, &pP2[8].Workm, &Sv);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x202030;
        pP_ptr = pEm->pSin_parts_ptr;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x80;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      pEm->Move_cnt = 0;
      pEm->Life = -0x8000;
      pEm->Move_no++;
    case 3:
      pEm->Hokan_flg = 10;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 4:
      pEm->Routine_2 = 5;
      pEm->Timer3 = (Rnd() & 0x1f) + 3;
    case 5:
      if (pEm->Timer3-- == 0) {
        pEm->Routine_2 = 3;
      }
      break;
    case 6:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Em10_Kahannsin_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  JOINT_P Em10_Jp0 = {0, 0, 0, 0, 0x7e};
  short Tmp;
  SVECTOR Spd;
  SVECTOR Sv;
  MATRIX M;
  KAGE_WORK *pKage;
  PARTS_W *pP_ptr;

  if (EM10_FP(pEm)->Etc_flg & EM10_ETC_CUT_IN_HALF) {
    switch (EM10_FP(pEm)->Kahan_r0) {
      case 0:
        EM10_FP(pEm)->K_move_no = EM10_FP(pEm)->Walk_no;
        EM10_FP(pEm)->K_move_cnt = 0;
        EM10_FP(pEm)->K_hokan_flg = 7;
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pEm->Super_matrix.t[0] = pP_ptr->Workm.t[0];
        pEm->Super_matrix.t[2] = pP_ptr->Workm.t[2];
        EM10_FP(pEm)->Kahan_r0 = 1;
        EM10_FP(pEm)->K_dir_y = pEm->Cdir_y;
        EM10_FP(pEm)->K_timer0 = (Rnd() & 0x1f) + 10;
        Kage_work_set((ulong *)&EM10_FP(pEm)->pK_kage, 0, 0x2bc01f4, 0, (VECTOR *)pEm->Super_matrix.t);
      case 1:
        Em10_Jp0.Move_no = EM10_FP(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EM10_FP(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EM10_FP(pEm)->K_hokan_flg;
        Joint_move_p(&Em10_Jp0, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_BLEND(8));
        EM10_FP(pEm)->K_move_no = Em10_Jp0.Move_no;
        EM10_FP(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EM10_FP(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;
        Spd.vx = 0;
        Spd.vy = EM10_FP(pEm)->K_dir_y;
        Spd.vz = 0;
        RotMatrix(&Spd, &M);
        Spd.vx = (Rnd() & 7) + 10;
        Spd.vy = 0;
        ApplyMatrixSV(&M, &Spd, &Sv);
        pEm->Super_matrix.t[0] += Sv.vx;
        pEm->Super_matrix.t[2] += Sv.vz;
        if (--EM10_FP(pEm)->K_timer0 == 0xff) {
          EM10_FP(pEm)->Kahan_r0 = 2;
        }
        break;
      case 2:
        EM10_FP(pEm)->K_move_no = 1;
        EM10_FP(pEm)->K_move_cnt = 0;
        EM10_FP(pEm)->K_hokan_flg = 7;
        EM10_FP(pEm)->Kahan_r0 = 3;
      case 3:
        Em10_Jp0.Move_no = EM10_FP(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EM10_FP(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EM10_FP(pEm)->K_hokan_flg;
        EM10_FP(pEm)->Kahan_r0 += Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_BLEND(8));
        EM10_FP(pEm)->K_move_no = Em10_Jp0.Move_no;
        EM10_FP(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EM10_FP(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;
        Spd.vx = 0;
        Spd.vy = EM10_FP(pEm)->K_dir_y;
        Spd.vz = 0;
        RotMatrix(&Spd, &M);
        Spd.vx = 30;
        Spd.vy = 0;
        ApplyMatrixSV(&M, &Spd, &Sv);
        pEm->Super_matrix.t[0] += Sv.vx;
        pEm->Super_matrix.t[2] += Sv.vz;
        break;
      case 4:
        pEm->pSin_parts_ptr[1].Be_flg |= PARTS_DETACH;
        EM10_FP(pEm)->Kahan_r0 = 5;
        EM10_FP(pEm)->K_move_no = 22;
        EM10_FP(pEm)->K_move_cnt = 0;
        EM10_FP(pEm)->K_hokan_flg = 7;
        EM10_FP(pEm)->K_timer0 = (Rnd() & 0x1f) + 10;
        pKage = (KAGE_WORK *)EM10_FP(pEm)->pK_kage;
        Kage_work9_color_set(pKage, G.Kage_rgb);
        if (Rnd() & 1) {
          EM10_FP(pEm)->Kahan_r0 = 8;
          return;
        }
      case 5:
        Em10_Jp0.Move_no = EM10_FP(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = EM10_FP(pEm)->K_move_cnt;
        Em10_Jp0.Hokan_flg = EM10_FP(pEm)->K_hokan_flg;
        EM10_FP(pEm)->Kahan_r0 += Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_BLEND(8));
        EM10_FP(pEm)->K_move_no = Em10_Jp0.Move_no;
        EM10_FP(pEm)->K_move_cnt = Em10_Jp0.Move_cnt;
        EM10_FP(pEm)->K_hokan_flg = Em10_Jp0.Hokan_flg;
        break;
      case 6:
        EM10_FP(pEm)->K_timer0 = (Rnd() & 0x1f) + 60;
        EM10_FP(pEm)->Kahan_r0 = 7;
        if (!(Rnd() & 0xf)) {
          EM10_FP(pEm)->Kahan_r0 = 8;
          return;
        }
      case 7:
        Em10_Jp0.Move_no = EM10_FP(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_BLEND(8));
        if (--EM10_FP(pEm)->K_timer0 == 0xff) {
          EM10_FP(pEm)->Kahan_r0 = 5;
        }
        break;
      case 8:
        Em10_Jp0.Move_no = EM10_FP(pEm)->K_move_no;
        Em10_Jp0.Move_cnt = 0;
        Em10_Jp0.Hokan_flg = 0;
        Joint_move_p(&Em10_Jp0, Kan, Seq, JOINT_BLEND(8));
        break;
    }
    if (EM10_FP(pEm)->Kahan_r0 < 4) {
      Tmp = pEm->Cdir_y;
      pEm->Cdir_y = EM10_FP(pEm)->K_dir_y;
      RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
      pEm->Cdir_y = Tmp;
      CompM((MATRIX *)pEm->M, &Em10_Jp0.P0_m, &M);
      *(long *)&pEm->Super_matrix.m[0][0] = *(long *)&M.m[0][0];
      *(long *)&pEm->Super_matrix.m[0][2] = *(long *)&M.m[0][2];
      *(long *)&pEm->Super_matrix.m[1][1] = *(long *)&M.m[1][1];
      *(long *)&pEm->Super_matrix.m[2][0] = *(long *)&M.m[2][0];
      *(long *)&pEm->Super_matrix.m[2][2] = *(long *)&M.m[2][2];
      pEm->Super_matrix.t[1] = Em10_Jp0.P0_m.t[1] + EM10_FP(pEm)->Ground;
    }
    MulKage((KAGE_WORK *)EM10_FP(pEm)->pK_kage, pEm->Ground, EM10_FP(pEm)->K_dir_y, (pEm->Be_flg & BE_NO_SHADOW) >> 9);
  }
}

void Em10_Kubigoro(ENEMY_WORK *pEm) {
  MATRIX M;
  SVECTOR TMP_SV = {300, -300, 0, 0};
  short Ground;
  VECTOR Tv0;
  PARTS_W *pP;

  if (EM10_FP(pEm)->Etc_flg & (EM10_ETC_HEAD_OFF | EM10_ETC_HEAD_ROLL)) {
    pP = pEm->pSin_parts_ptr + 8;
    if (EM10_FP(pEm)->Etc_flg & EM10_ETC_HEAD_OFF) {
      pEm->Neck_flg = NECK_OFF;
      pP->Be_flg |= (PARTS_CULL | PARTS_DETACH);
      EM10_FP(pEm)->Etc_flg = (EM10_FP(pEm)->Etc_flg & ~EM10_ETC_HEAD_OFF) | EM10_ETC_HEAD_ROLL;
      M = GsIDMATRIX;
      RotMatrixY(pEm->Cdir_y + 0x800, &M);
      ApplyMatrixSV(&M, &TMP_SV, (SVECTOR *)&pP->Old_x);
      pP->Timer1 = 2;
    }
    M = GsIDMATRIX;
    RotMatrixZ(0x80, &M);
    RotMatrixX(0x40, &M);
    CompM(&pP->Workm, &M, &pP->Workm);
    Tv0 = *(VECTOR *)pP->Workm.t;
    pP->Workm.t[0] += pP->Old_x;
    pP->Workm.t[1] += pP->Old_y;
    pP->Workm.t[2] += pP->Old_z;
    Ground = Sca_get_ground(&Tv0, 100, 0x2000, 1);
    if (Sca_ck_hit((VECTOR *)pP->Workm.t, 100, 1 << pP->Workm.t[1] / -1800, 0x2000)) {
      *(VECTOR *)pP->Workm.t = Tv0;
      Ground = Sca_get_ground((VECTOR *)pP->Workm.t, 100, 0x2000, 1);
      pP->Old_x *= -1;
      pP->Old_z *= -1;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 1000), Rnd() << 4, &pP->Workm, 0);
      if (--pP->Timer1 == -1) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_HEAD_ROLL;
        pP->Be_flg = 0;
        Esp_kill(ESP_FIRE, 3, &pP->Workm);
        return;
      }
      if (Sca_ck_hit((VECTOR *)pP->Workm.t, 100, 1 << pP->Workm.t[1] / -1800, 0x2000)) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_HEAD_ROLL;
        pP->Be_flg = 0;
        Esp_kill(ESP_FIRE, 3, &pP->Workm);
        return;
      }
    }
    pP->Old_y += 50;
    if (pP->Workm.t[1] > Ground - 200) {
      pP->Workm.t[1] = Ground - 200;
      pP->Old_x >>= 1;
      pP->Old_z >>= 1;
      pP->Old_y = -(pP->Old_y >> 2);
      Tv0.vz = 0;
      Tv0.vy = 0;
      Tv0.vx = 0;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 1000), Rnd() << 4, &pP->Workm, 0);
      Snd_se_enem(EM10_SE_HEAD_THUD, pEm);
      if (--pP->Timer1 == -1) {
        EM10_FP(pEm)->Etc_flg &= ~EM10_ETC_HEAD_ROLL;
        pP->Be_flg = 0;
        Esp_kill(ESP_FIRE, 3, &pP->Workm);
      }
    }
  }
}

void Em10_water(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  SVECTOR Ofs;
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  Sv.vx = pP_ptr->Workm.t[0];
  Sv.vy = pEm->Water;
  Sv.vz = pP_ptr->Workm.t[2];
  Ofs.vx = 300;
  Ofs.vy = 0;
  Ofs.vz = 0;
  ApplyMatrixSV((MATRIX *)pEm->M, &Ofs, &Ofs);
  Ofs.vx += Sv.vx;
  Ofs.vy += Sv.vy;
  Ofs.vz += Sv.vz;
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y - Rnd() * 4, &GsIDMATRIX, &Ofs);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y + 0x400 - Rnd() * 4, &GsIDMATRIX, &Ofs);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y + 0x800 - Rnd() * 4, &GsIDMATRIX, &Sv);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y + 0xc00 - Rnd() * 4, &GsIDMATRIX, &Sv);
}

void Em10_ude_down(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  MATRIX M;
  PARTS_W *pP;

  pP = &pEm->pSin_parts_ptr[(EM10_FP(pEm)->Ude_flg >> 1) * 3 + 9];
  switch (EM10_FP(pEm)->Ude_down_r0) {
    case 0:
      break;
    case 1:
      COLOR_CH_FP(pP)->Color1 = 0x30;
      COLOR_CH_FP(pP)->Color2 = 0x101020;
      pP->Be_flg |= (PARTS_CULL | PARTS_NO_CULL | PARTS_NOROT | PARTS_COLOR_CH);
      pP[1].Be_flg |= (PARTS_CULL | PARTS_NO_CULL | PARTS_NOROT);
      pP[2].Be_flg |= (PARTS_CULL | PARTS_NO_CULL | PARTS_NOROT);
      pP->Be_flg |= PARTS_COLOR_CH;
      pP->pSuper = &G.Player.pSin_parts_ptr->Workm;
      pP->pOya_parts = G.Player.pSin_parts_ptr;
      MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP->Workm, (MATRIX *)pP->M);
      MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP[2].Workm, &M);
      EM10_FP(pEm)->U_pos_x = M.t[0] >> 1;
      EM10_FP(pEm)->U_pos_y = M.t[1] + 200;
      EM10_FP(pEm)->U_pos_z = M.t[2] >> 1;
      EM10_FP(pEm)->Ude_down_r0 = 2;
      EM10_FP(pEm)->Ude_down = 60;
      Snd_se_enem(EM10_SE_TEAR, pEm);
      if (SquareRoot0(EM10_FP(pEm)->U_pos_x * EM10_FP(pEm)->U_pos_x +
                      EM10_FP(pEm)->U_pos_z * EM10_FP(pEm)->U_pos_z) > 800) {
        EM10_FP(pEm)->Ude_down_r0 = 3;
        break;
      }
    case 2:
      if (--EM10_FP(pEm)->Ude_down == 0xff) {
        EM10_FP(pEm)->Ude_down_r0 = 3;
      }
      MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP[2].Workm, &M);
      pP->Pos_x += EM10_FP(pEm)->U_pos_x - M.t[0];
      pP->Pos_y += EM10_FP(pEm)->U_pos_y - M.t[1];
      pP->Pos_z += EM10_FP(pEm)->U_pos_z - M.t[2];
      Sv.vx = 0;
      Sv.vy = 0;
      Sv.vz = (Rnd() & 0xf) * (1 - (EM10_FP(pEm)->Ude_down & 1) * 2) - 8;
      RotMatrix(&Sv, &M);
      MulMatrix(pP->M, &M);
      if (!(EM10_FP(pEm)->Ude_down & 3)) {
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, Rnd() + 0xc18), pEm->Cdir_y, &pP->Workm, 0);
        Sv.vx = 0;
        Sv.vy = -500;
        Sv.vz = (EM10_FP(pEm)->Ude_flg >> 1) * 500 - 250;
        pP = pEm->pSin_parts_ptr;
        Esp_call((Rnd() & 1) | 0xc18, pEm->Cdir_y, &pP->Workm, &Sv);
      }
      break;
    case 3:
      pP->Be_flg |= PARTS_FLY_OFF;
      pP->Old_x = pEm->Cdir_y + 0x800;
      pP->Old_y = -20;
      pP->Timer3 = 0;
      pP->Old_z = 0;
      pP->Timer1 = 30;
      pP->Old_x2 = 0;
      pP->Old_y2 = G.Player.Cdir_y + ((~EM10_FP(pEm)->Ude_flg & 1) << 11);
      pP->Old_z2 = -0x400;
      EM10_FP(pEm)->Ude_down_r0 = 4;
      break;
    case 4:
      break;
  }
}
