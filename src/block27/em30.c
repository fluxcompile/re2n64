#include "common/common.h"
#include "block27/em30.h"

typedef struct { uchar v[7]; } EM30_ME3_T;

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em30_routine_0[8])() = {
  Em30_Init, Em30_Move, Em30_Damage, Em30_Die, Em30_Scenario, 0, 0, Em30_Dead,
};
short Em30_dest[2][2] = {
  {-8800, -8000},
  {-8800, 1200},
};
short Em30_dest303[3][2] = {
  {-25000, -25400},
  {-12200, -25300},
  {-17800, -19700},
};
short Em30_hani[2][4] = {
  {-23600, -14500, -12300, -14500},
  {-12000, -17000, 6200, 19400},
};
short Em30_hani303[6][4] = {
  {-18100, -1400, 5200, 6300},
  {-25500, -26500, 4100, 2700},
  {-14100, -26600, 3000, 2500},
  {-19200, -21400, 2700, 3800},
  {-25300, -15600, 3900, 2400},
  {-14500, -15600, 3400, 2700},
};
char Em30_me_tate = 0;
char Em30_me_yoko = 0;
short Em30_me_tate_mv = 0;
short Em30_me_yoko_mv = 0;
short Em30_me_tate_a = 0;
short Em30_me_yoko_a = 0;
char Em30_me_tate_d = 0;
char Em30_me_yoko_d = 0;
void (*Em30_Move_type[6])() = {
  Em30_Move_type00, Em30_Move_type00, Em30_Move_type00, Em30_Move_type00, Em30_Move_type00,
  Em30_Move_type05,
};
void (*Em30_mv_br_type00[14])() = {
  Em30_mv00_br, Em30_mv01_br, Em30_mv02_br, Em30_mv03_br, Em30_mv04_br, Em30_mv05_br, Em30_mv06_br,
  Em30_mv02_br, Em30_mv07_br, Em30_mv08_br, Em30_mv09_br, Em30_mv0a_br, Em30_mv0b_br, Em30_mv0c_br,
};
void (*Em30_mv_type00[14])() = {
  Em30_mv00, Em30_mv01, Em30_mv02, Em30_mv03, Em30_mv04, Em30_mv05, Em30_mv06, Em30_mv02,
  Em30_mv07, Em30_mv08, Em30_mv09, Em30_mv0a, Em30_mv0b, Em30_mv0c,
};
short Em30_dir[2] = {0, 0};
short Em30_dir303[6] = {3072, 3072, 0, 1024, 1024, 0};
char Em30_iki[64] = {
  12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96, 97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85,
  83, 80, 78, 75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7, 0, -6, -15, -11, -26, -30, -32, -34, -35,
  -35, -34, -31, -25, -20, -10, 0
};
uchar Em30_kuchi_mv09[12] = {0, 5, 1, 4, 2, 40, 1, 4, 0, 2, 255, 0};
uchar Em30_kuchi_mv09_01[12] = {0, 5, 1, 4, 2, 64, 1, 4, 0, 2, 255, 0};
void (*Em30_san_tbl[3])() = {
  Em30_san_mv00, Em30_san_mv01, Em30_san_mv02,
};
uchar Em30_Dm_cnt[18] = {1, 4, 4, 4, 10, 20, 6, 7, 10, 10, 20, 6, 4, 20, 1, 0, 20, 2};
void (*Pldamage_Em30_tbl[2])() = {
  Em30_pldm00, Em30_pldm00,
};
void (*Pldie_Em30_tbl[1])() = {
  Em30_pldie00,
};
void (*Em30_core_me_sa_tbl[3])() = {
  Em30_core_mv00, Em30_core_mv01, Em30_core_mv02,
};

void Em130(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  VECTOR Pos;
  SVECTOR Neck;
  PARTS_W *pP_ptr;

  Pos = *(VECTOR *)&G.Player.Pos_x;
  if (EM30_FP(pEm)->Etc_flg & EM30_ETC_FLEEING) {
    if (G.Room_no != 3) {
      Pos.vx = Em30_dest[EM30_FP(pEm)->Nige & 0xf][0];
      Pos.vz = Em30_dest[EM30_FP(pEm)->Nige & 0xf][1];
    } else {
      Pos.vx = Em30_dest303[EM30_FP(pEm)->Nige & 0xf][0];
      Pos.vz = Em30_dest303[EM30_FP(pEm)->Nige & 0xf][1];
    }
  }
  Root_ck(pEm, &Pos, 0, 0);
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (EM30_FP(pEm)->Etc_flg & EM30_ETC_DM_DECAY && --EM30_FP(pEm)->Dm_timer0 == 0xff) {
      if (EM30_FP(pEm)->Dm_cnt) {
        EM30_FP(pEm)->Dm_cnt--;
      }
      EM30_FP(pEm)->Dm_timer0 = 15;
      if (!EM30_FP(pEm)->Dm_cnt) {
        EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_DM_DECAY;
      }
    }
    if (EM30_FP(pEm)->Etc_flg & EM30_ETC_LOW_LIFE) {
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_ENRAGED;
    }
    if (EM30_FP(pEm)->At_timer) {
      EM30_FP(pEm)->At_timer--;
    }
    if (EM30_FP(pEm)->Fire_c) {
      EM30_FP(pEm)->Fire_c--;
    }
    EM30_FP(pEm)->Iki_timer = (EM30_FP(pEm)->Iki_timer + 1) & 0x3f;
    (*Em30_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Em30_mgdm(pEm);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    Rot_neck_em_n(pEm, pEm->Cdir_y, &Neck);
    Neck.vx &= 0xfff;
    if (Neck.vx > 0x800) {
      Neck.vx -= 0xfff;
    }
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Cdir_y += Neck.vx;
    RotMatrix(&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= Neck.vx;
    Em30_core_me_mv(pEm, &pEm->pSin_parts_ptr[4]);
    Em30_core_me_sa(pEm, &pEm->pSin_parts_ptr[4]);
    if (!(EM30_FP(pEm)->Etc_flg & EM30_ETC_NO_SEQ_SOUND)) {
      Em_seq_sound(pEm);
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, 0x400);
  }
}

void Em30_after(void) {
}

void Em30_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  PARTS_W *pO_ptr;
  SVECTOR Sv;
  ulong i;
  ulong Tmp;
  EM30_ME4_T Me4 = Em30_me4_init;

  SET_ROUTINE(pEm, RT_MOVE, 0, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = 500;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = 400;
  }
  pEm->D_life_u = -126;
  pEm->D_life_c = -126;
  pEm->D_life_d = -126;
  pP_ptr = &pEm->pSin_parts_ptr[3];
  pEm->Neck_flg = 0;
  pEm->Neck_no = 3;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->Add_dir_y = 32;
  NECK_FP(pP_ptr)->Add_dir_z = 32;
  NECK_FP(pP_ptr)->L_rot_y = 612;
  NECK_FP(pP_ptr)->L_rot_z = 312;
  EM30_FP(pEm)->Dm_timer0 = 0;
  EM30_FP(pEm)->Dm_cnt = 0;
  EM30_FP(pEm)->At_timer = 0;
  EM30_FP(pEm)->Etc_flg = 0;
  EM30_FP(pEm)->Iki_timer = 0;
  EM30_FP(pEm)->Me_r_0 = 0;
  EM30_FP(pEm)->Me_r_1 = 0;
  EM30_FP(pEm)->Mg_rout0 = 0;
  EM30_FP(pEm)->Fire_c = 0;
  Em30_me_tate = 0;
  Em30_me_yoko = 0;
  Em30_me_tate_mv = 0;
  Em30_me_yoko_mv = 0;
  Em30_me_tate_a = 0;
  Em30_me_yoko_a = 0;
  Em30_me_tate_d = 0;
  Em30_me_yoko_d = 0;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 800;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 800;
  pEm->Atd[0].W = 800;
  pEm->Atd[0].D = 800;
  pEm->Eff_at_r = 500;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  SET_MOTION(pEm, EM30_MOT_IDLE, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x2bc0320, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em130;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em130;
  pEm->Be_flg |= BE_NO_PUSH;
  pP_ptr = &pEm->pSin_parts_ptr[16];
  pP_ptr->Be_flg |= PARTS_HIDE;
  pP_ptr = &pEm->pSin_parts_ptr[17];
  pO_ptr = &pEm->pSin_parts_ptr[6];
  pP_ptr->Be_flg = 0;
  pP_ptr->pSuper = &pO_ptr->Workm;
  pP_ptr->pOya_parts = (ulong *)pO_ptr;
  pP_ptr->Pos_x = 12;
  pP_ptr->Pos_y = 134;
  pP_ptr->Pos_z = 30;
  pP_ptr->Cdir_x = -200;
  pP_ptr->Cdir_y = 0;
  pP_ptr->Cdir_z = 0;
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  pP_ptr = &pEm->pSin_parts_ptr[18];
  pP_ptr->Be_flg = 0;
  if ((pEm->Type & 0xfff) == EM30_TYPE_WALK) {
    pEm->Routine_1 = EM30_MV_WALK;
    return;
  }
  if ((pEm->Type & 0xfff) == EM30_TYPE_ROOM_EVENT) {
    pEm->Routine_1 = EM30_MV_ROOM_EVENT;
    pEm->Type &= 0xf000;
    return;
  }
  pEm->Routine_1 = EM30_MV_MUTATE;
  pEm->Type |= TYPE_SCE;
  pEm->Parts0_pos_y = 3768;
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
  pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  Sa_parts_offset_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[5];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = pEm->pSin_parts_ptr;
  for (i = 16; i != 0; i--) {
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 3112;
    pP_ptr->Size_y = 3768;
    pP_ptr->Size_z = 3112;
    pP_ptr++;
  }
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->Be_flg &= ~PARTS_SCALE;
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->Be_flg &= ~PARTS_SCALE;
  pP_ptr = &pEm->pSin_parts_ptr[4];
  pP_ptr->Be_flg &= ~PARTS_SCALE;
  pP_ptr = &pEm->pSin_parts_ptr[5];
  pP_ptr->Be_flg &= ~PARTS_SCALE;
  pP_ptr = &pEm->pSin_parts_ptr[6];
  pP_ptr->Be_flg &= ~PARTS_SCALE;
  pP_ptr = &pEm->pSin_parts_ptr[16];
  pP_ptr->Be_flg |= PARTS_HIDE;
  pO_ptr = &pEm->pSin_parts_ptr[6];
  Tmp = pP_ptr->pTex;
  pP_ptr->pTex = pO_ptr->pTex;
  pO_ptr->pTex = Tmp;
  Tmp = pP_ptr->pHandle;
  pP_ptr->pHandle = pO_ptr->pHandle;
  pO_ptr->pHandle = Tmp;
  Tmp = pP_ptr->pVtx;
  pP_ptr->pVtx = pO_ptr->pVtx;
  pO_ptr->pVtx = Tmp;
  Tmp = pP_ptr->pTmd;
  pP_ptr->pTmd = pO_ptr->pTmd;
  pO_ptr->pTmd = Tmp;
  Tmp = pP_ptr->Tex_w;
  pP_ptr->Tex_w = pO_ptr->Tex_w;
  pO_ptr->Tex_w = Tmp;
  Tmp = pP_ptr->Tex_h;
  pP_ptr->Tex_h = pO_ptr->Tex_h;
  pO_ptr->Tex_h = Tmp;
  Tmp = pP_ptr->Poly_rgba;
  pP_ptr->Poly_rgba = pO_ptr->Poly_rgba;
  pO_ptr->Poly_rgba = Tmp;
  Tmp = pP_ptr->pModel;
  pP_ptr->pModel = pO_ptr->pModel;
  pO_ptr->pModel = Tmp;
  if (G.pEnemy[2]->Be_flg) {
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pO_ptr = &G.pEnemy[2]->pSin_parts_ptr[8];
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = (ulong *)pO_ptr;
    pP_ptr->Pos_x = 235;
    pP_ptr->Pos_y = -183;
    pP_ptr->Pos_z = 0;
    if (G.pEnemy[2]->Id == SPL_BEN) {
      pP_ptr->Pos_x = 246;
      pP_ptr->Pos_y = -251;
      pP_ptr->Pos_z = 0;
    }
  }
  if ((pEm->Type & 0xfff) == EM30_TYPE_INJECT) {
    pP_ptr = &pEm->pSin_parts_ptr[17];
    pP_ptr->Be_flg = 1;
    pEm->Routine_1 = EM30_MV_INJECT;
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0;
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pP_ptr->Be_flg = 0x4401;
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0x1000;
    pEm->Timer3 = 0;
    pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
    pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
    pEm->Type |= TYPE_SCE;
    SET_MOTION(pEm, EM30_MOT_ARM_FORWARD, 0, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  }
  if ((pEm->Type & 0xfff) == EM30_TYPE_PULSE) {
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pP_ptr->pSuper = &pEm->pSin_parts_ptr->Workm;
    pP_ptr->pOya_parts = (ulong *)pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = 1;
    pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
    pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr->Pos_x = 0;
    pP_ptr->Pos_y = 0;
    pP_ptr->Pos_z = 0;
    pEm->Routine_1 = EM30_MV_PULSE;
    pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
    pEm->pKage_work->Be_flg = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 16; i != 0; i--) {
      pP_ptr->Be_flg |= PARTS_HIDE;
      pP_ptr++;
    }
  }
  if ((pEm->Type & 0xfff) == EM30_TYPE_ROOM_EVENT2) {
    pEm->Routine_1 = EM30_MV_ROOM_EVENT2;
    pEm->Type &= 0xf000;
  }
}

void Em30_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em30_Move_type[pEm->Type & 0x3f](pEm, Kan, Seq);
}

void Em30_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em30_mv_br_type00[pEm->Routine_1](pEm);
  Em30_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em30_mv_br_type01[pEm->Routine_1](pEm);
  Em30_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_Move_type05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em30_syoku(pEm, &pEm->pSin_parts_ptr[18]);
}

void Em30_mv00_br(ENEMY_WORK *pEm) {
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 800);
}

void Em30_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_IDLE, 0, 31, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pEm->Timer3 = 1;
      pEm->Timer2 = 1;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 16; i != 0; i--) {
        pP_ptr->Size_x += pEm->Timer3 * 35;
        pP_ptr->Size_y += pEm->Timer3 * 35;
        pP_ptr->Size_z += pEm->Timer3 * 35;
        pP_ptr++;
      }
      pEm->Parts0_pos_y += pEm->Timer3 * 16;
      pP_ptr = &pEm->pSin_parts_ptr[1];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer3 * 200;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[2];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer3 * 200;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[5];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer3 * 200;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[4];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer3 * 200;
      pP_ptr->pSa_dat_head->Ent[1].Rate += pEm->Timer3 * 200;
      if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
        pEm->Timer3 *= -1;
      }
      if (pP_ptr->pSa_dat_head->Ent[0].Rate > 4096) {
        pEm->Timer3 *= -1;
      }
      Sa_parts_allmv(pEm, pP_ptr);
      Sa_parts_offset_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[1];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer3 * 200;
      Sa_parts_allmv(pEm, pP_ptr);
      break;
  }
}

void Em30_mv01_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Ck1;
  short Ck2;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1524);
  Ck1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 624);
  Ck2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 824);
  if (Ck2 == 0 && LL < 1500) {
    SET_ROUTINE(pEm, RT_MOVE, EM30_MV_BACK_OFF, 0, 0);
    if (EM30_FP(pEm)->At_timer < 10 && (Rnd() & 1)) {
      SET_ROUTINE(pEm, RT_MOVE, EM30_MV_STRIKE, 0, 0);
    }
  }
  if (EM30_FP(pEm)->At_timer == 0 && G.Player.Damage_cnt == 0) {
    if (Ck2 == 0 && LL < 3000 && LL > 1800) {
      SET_ROUTINE(pEm, RT_MOVE, EM30_MV_SWING, 0, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED && (Rnd() & 3)) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_SWING2, 0, 0);
      }
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_SWING2_NEXT) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_SWING2, 0, 0);
      }
    }
    if (Ck1 == 0 && LL < 2500 && LL > 1800 && !(Rnd() & 3)) {
      SET_ROUTINE(pEm, RT_MOVE, EM30_MV_SWING2, 0, 0);
    }
    if (Ck2 == 0 && LL < 1800) {
      SET_ROUTINE(pEm, RT_MOVE, EM30_MV_STRIKE, 0, 0);
    }
  }
  if (G.Player.Damage_cnt && LL < 3000) {
    SET_ROUTINE(pEm, RT_MOVE, EM30_MV_KILL, 0, 0);
  }
}

void Em30_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        SET_MOTION(pEm, EM30_MOT_WALK_ARM_RAISED, 0, 31, 0);
      }
      pEm->Routine_2 = 1;
    case 1:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 824)) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (pEm->Hokan_flg > 15) {
        pEm->Spd_x >>= 1;
      }
      if (Hit_ck_point4((VECTOR *)&pEm->Pos_x, G.Cccut) == 0) {
        pEm->Spd_x += 40;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32)) && (Rnd() & 3) == 0) {
        Snd_se_enem(EM30_SE_GROWL, pEm);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_mv02_br(void) {
}

const EM30_ME4_T Em30_me4_init = {{14, 19, 22, 24, 25, 26, 27, 35, 36, 37, 38, 39, 40, 42, 50}};

void Em30_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  uchar Ck;
  short Dir;
  ulong Flg;
  uchar Em30_mv02_end[2] = {30, 20};
  ushort Em30_mv02_ikari[4][3] = {{15, 0, 256}, {3, 33, 1024}, {15, 0, 256}, {3, 17, 1024}};

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Em30_mv02_ikari[EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED][1] << 16) +
          (EM30_MOT_SWING << 24) + (Em30_mv02_ikari[EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED][0] << 8);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        Snd_se_enem(EM30_SE_SWING, pEm);
      }
      pEm->Routine_2 = 1;
      pEm->Timer2 = 0;
      if (pEm->Routine_1 == EM30_MV_SWING2) {
        *(ulong *)&pEm->Move_no = (Em30_mv02_ikari[(EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) + 2][1] << 16) +
            (EM30_MOT_LUNGE_SWING << 24) + (Em30_mv02_ikari[(EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) + 2][0] << 8);
        pEm->Timer2 = 1;
        EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_SWING2_NEXT;
      }
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Timer3 = 0;
      pEm->Timer1 = 0;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (pEm->Hokan_flg) {
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
      }
      if (Joint_move(pEm, Kan, Seq, Em30_mv02_ikari[EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED][2])) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
        EM30_FP(pEm)->At_timer = pEm->Timer1 + 30;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt > 5 && pEm->Move_cnt < Em30_mv02_end[pEm->Timer2] && pEm->Timer3 == 0) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        if (pEm->L_pl > 3800 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1324)) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
          EM30_FP(pEm)->At_timer = 10;
          if (!(Rnd() & 3)) {
            SET_ROUTINE(pEm, RT_MOVE, EM30_MV_ROAR, 0, 0);
          }
        }
      }
      if (pEm->Timer2 == 0) {
        if (pEm->Move_cnt == 46 && (pEm->Timer3 == 0 || (Rnd() & 3) == 0)) {
          *(ulong *)&pEm->Move_no = (Em30_mv02_ikari[EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED][0] << 8) +
              (EM30_MOT_BACKHAND << 24);
          pEm->Timer3 = 1;
        }
      } else {
        if (pEm->Move_cnt == 30 && pEm->Timer3 == 0) {
          *(ulong *)&pEm->Move_no = (Em30_mv02_ikari[EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED][0] << 8) +
              (EM30_MOT_BACKHAND << 24);
          pEm->Timer3 = 1;
        }
      }
      if (*pEm->pNow_seq & EM30_SEQ_HIT) {
        PARTS_W *pP;

        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024)) {
          pEm->Cdir_y += 128;
        }
        Sv0.vx = 500;
        Sv0.vy = 387;
        Sv0.vz = 0;
        Sv1.vx = 1100;
        Sv1.vy = 387;
        Sv1.vz = 0;
        Em30_hand(pEm, &M);
        Flg = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 900, &Sv0) ||
              L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 900, &Sv1);
        if (Flg && G.Player.Damage_cnt == 0) {
          Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 1024;
          Ck = ((G.Player.Cdir_y - Dir + 1024) & 0xfff) < 2048;
          if (pEm->Timer3) {
            Ck ^= 1;
            Dir -= 2048;
          }
          Pl_life_down(30, LIFE_DOWN_NO_KILL);
          if (pEm->Timer2 == 0) {
            *(ulong *)&G.Player.Routine_0 = ((Ck + PL_DM_KNOCKDOWN) << 16) + 0x02000000;
            if (!Ck) {
              G.Player.Cdir_y = Dir + 2048;
            }
          } else {
            *(ulong *)&G.Player.Routine_0 = ((Ck + PL_DM_KNOCKDOWN) << 16) + 0x02000000;
            if (!Ck && pEm->Timer3 == 0) {
              SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_KNOCKDOWN | PL_DM_FROM_BEHIND, 1, 0);
              G.Player.Move_no = 5;
              G.Player.Move_cnt = 5;
              G.Player.Hokan_flg = 3;
              G.Player.Spd_x = 150;
              G.Player.Spd_y = 0;
              G.Player.Spd_z = 0;
            } else if (pEm->Timer3 && !Ck) {
              G.Player.Cdir_y = Dir + 2048;
            }
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          pEm->Timer3 = 1;
          EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_ENRAGED;
          Snd_se_enem(EM30_SE_HIT, pEm);
          pEm->Timer1 = 15;
          Rumble_pulse(2, 0);
          Rumble_set(6, 250, 0);
        }
        Sv0.vx = 800;
        Sv0.vy = 387;
        Sv0.vz = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        M.t[0] += Sv0.vx;
        M.t[1] += Sv0.vy + 150;
        M.t[2] += Sv0.vz;
        Sca_get_ground((VECTOR *)M.t, 400, 0x8000, 1);
        if (Ground_in_flg) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_STUCK, 0, 0);
          EM30_FP(pEm)->At_timer = 30;
          pP = &pEm->pSin_parts_ptr[6];
          Sv0.vx = 800;
          Sv0.vy = 387;
          Sv0.vz = 0;
          pP->Workm = M;
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
          Sv0.vx += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
          Sv0.vy += 128 - (Rnd() & 0xff);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
          Sv0.vz += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
        }
      }
      break;
  }
}

void Em30_mv03_br(void) {
}

void Em30_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  PARTS_W *pP_ptr;
  ulong Hit;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_CHOP, 0, 15, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        SET_MOTION(pEm, EM30_MOT_CHOP, 10, 15, 0);
      }
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 = 1;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
        EM30_FP(pEm)->At_timer = 15;
      }
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM30_SEQ_HIT) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        Sv0.vx = 500;
        Sv0.vy = 387;
        Sv0.vz = 0;
        Sv1.vx = 1000;
        Sv1.vy = 387;
        Sv1.vz = 0;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Hit = L_pos_ckXZM(&pP_ptr->Workm, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) ||
              L_pos_ckXZM(&pP_ptr->Workm, (VECTOR *)&G.Player.Pos_x, 800, &Sv1);
        if (Hit && !G.Player.Damage_cnt) {
          Pl_life_down(20, LIFE_DOWN_NO_KILL);
          G.Player.Move_no = 5;
          G.Player.Move_cnt = 5;
          G.Player.Hokan_flg = 3;
          G.Player.Spd_x = 150;
          G.Player.Spd_y = 0;
          G.Player.Spd_z = 0;
          G.Player.pEnemy_ptr = pEm;
          G.Player.Neck_flg |= NECK_FORWARD;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_KNOCKDOWN | PL_DM_FROM_BEHIND, 1, 0);
          EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_ENRAGED;
          Snd_se_enem(EM30_SE_HIT, pEm);
          Rumble_pulse(2, 0);
          Rumble_set(6, 250, 0);
        }
      }
      break;
  }
}

void Em30_mv04_br(void) {
}

void Em30_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  ulong LL;
  ulong Flg;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        SET_MOTION(pEm, EM30_MOT_WALK_ARM_RAISED, 0, 31, 0);
      }
      pEm->Routine_2 = 1;
      pEm->Timer0 = 60;
      pEm->Timer1 = 90;
      pEm->Timer3 = 0;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      Spd_get(pEm, Kan, Seq, 1);
      if (pEm->Hokan_flg > 20) {
        pEm->Spd_x >>= 1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(32));
      LL = pEm->L_pl;
      if (LL > 2400) {
        pEm->Spd_x >>= 1;
      }
      if (pEm->Timer0) {
        pEm->Timer0--;
      }
      if (pEm->Timer0 == 0 && LL > 2000 && LL < 3300 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256)) {
        pEm->Routine_2 = 2;
      }
      if (LL > 2000 && LL < 3300 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256)) {
        pEm->Timer3 = 1;
      }
      if (--pEm->Timer1 == -1) {
        if (pEm->Timer3 == 0) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
          if (!(Rnd() & 1)) {
            SET_ROUTINE(pEm, RT_MOVE, EM30_MV_ROAR, 0, 0);
          }
        } else {
          pEm->Routine_2 = 2;
        }
        EM30_FP(pEm)->At_timer = 10;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      SET_MOTION(pEm, EM30_MOT_STAB_DOWN, 0, 15, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        pEm->Move_cnt = 10;
      }
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 = 3;
      pEm->Timer3 = 0;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 4;
        if (pEm->Timer3 == 0) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
          EM30_FP(pEm)->At_timer = 10;
          if (!(Rnd() & 1)) {
            SET_ROUTINE(pEm, RT_MOVE, EM30_MV_ROAR, 0, 0);
          }
        }
      }
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM30_SEQ_HIT) {
        Em30_hand(pEm, &M);
        if (*pEm->pNow_seq & EM30_SEQ_HIT_LOW) {
          Sca_get_ground((VECTOR *)M.t, 200, 0x8000, 1);
          if (Ground_in_flg) {
            PARTS_W *pP;

            SET_ROUTINE(pEm, RT_MOVE, EM30_MV_STUCK, 0, 0);
            EM30_FP(pEm)->At_timer = 30;
            pP = &pEm->pSin_parts_ptr[6];
            Sv0.vx = 800;
            Sv0.vy = 387;
            Sv0.vz = 0;
            pP->Workm = M;
            Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
            Sv0.vx += 64 - (Rnd() & 0x7f);
            Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
            Sv0.vy += 128 - (Rnd() & 0xff);
            Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
            Sv0.vz += 64 - (Rnd() & 0x7f);
            Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP->Workm, &Sv0);
            return;
          }
        }
        Sv0.vx = 300;
        Sv0.vy = 387;
        Sv0.vz = 0;
        Sv1.vx = 1100;
        Sv1.vy = 387;
        Sv1.vz = 0;
        Flg = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 600, &Sv0) ||
              L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 600, &Sv1);
        if (Flg && G.Player.Life >= 0) {
          Pl_life_down(500, LIFE_DOWN_CAN_KILL);
          G.System_flg |= SYS_EM_KILL;
          SET_ROUTINE(&G.Player, RT_EM_DIE, EM30_PLDIE_KILL, 0, 0);
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_ENRAGED;
          pEm->Timer3 = 1;
          Snd_se_enem(EM30_SE_KILL, pEm);
        }
      }
      break;
    case 4:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Routine_2 = 5;
      pEm->Timer0 = 60;
    case 5:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      Spd_get(pEm, Kan, Seq, 1);
      if (pEm->Hokan_flg > 20) {
        pEm->Spd_x >>= 1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(32));
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 6:
      SET_MOTION(pEm, EM30_MOT_STAB_DOWN, 0, 15, 0);
      pEm->Routine_2 = 7;
      pEm->Timer3 = 0;
    case 7:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 8;
      }
      if ((*pEm->pNow_seq & EM30_SEQ_KILL_BLOOD) && pEm->Timer3 == 0) {
        Snd_se_enem(EM30_SE_KILL, pEm);
        pEm->Timer3 = 1;
        pP_ptr = G.Player.pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = G.Player.pSin_parts_ptr + 8;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
    case 8:
      pEm->Routine_2 = 9;
      SET_MOTION(pEm, EM30_MOT_ROAR2, 0, 31, 0);
    case 9:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Hokan_flg = 28;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      break;
    case 10:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Routine_2 = 11;
    case 11:
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -32);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_mv05_br(ENEMY_WORK *pEm) {
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1524);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 824);
  if ((short)Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024) == 0 && LL > 2500) {
    SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
  }
}

void Em30_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      if (EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED) {
        SET_MOTION(pEm, EM30_MOT_WALK_ARM_RAISED, 0, 31, 0);
      }
      pEm->Routine_2 = 1;
      pEm->Timer0 = 60;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      Spd_get(pEm, Kan, Seq, 1);
      if (pEm->Hokan_flg > 20) {
        pEm->Spd_x >>= 1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em30_mv06_br(void) {
}

void Em30_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong flg;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_PULL_ARM_FREE, 0, 2, 0);
      pEm->Routine_2 = 1;
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_SWING2_NEXT;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
        EM30_FP(pEm)->At_timer = 40;
        if (!(Rnd() & 1)) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_ROAR, 0, 0);
        }
        flg = (Rnd() & 1) == 0 && G.Player.Damage_cnt == 0 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 256) == 0;
        if (flg) {
          SET_ROUTINE(pEm, RT_MOVE, EM30_MV_KILL, 2, 0);
        }
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_mv07_br(void) {
}

void Em30_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_ROAR, 0, 7, 0);
      pEm->Routine_2 = 1;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 64);
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_ENRAGED;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
        EM30_FP(pEm)->At_timer = 10;
        EM30_FP(pEm)->Etc_flg |= EM30_ETC_ENRAGED;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_mv08_br(void) {
}

void Em30_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long i;
  long x;
  long z;
  short (*pD)[2];
  ulong Min;
  ulong L;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 14, 0, 31, 0);
      pEm->Routine_2 = 1;
      if (G.Room_no != 3) {
        i = 2;
        Min = 0x7fffffff;
        pD = Em30_dest;
      top2:
        i--;
        x = pEm->Pos_x - pD[i][0];
        z = pEm->Pos_z - pD[i][1];
        L = SquareRoot0(x * x + z * z);
        if (L < Min) {
          Min = L;
          EM30_FP(pEm)->Nige = i;
        }
        if (i) goto top2;
      } else {
        i = 5;
        Min = 0x7fffffff;
        pD = Em30_dest303;
      top5:
        i--;
        x = pEm->Pos_x - pD[i][0];
        z = pEm->Pos_z - pD[i][1];
        L = SquareRoot0(x * x + z * z);
        if (L < Min) {
          Min = L;
          EM30_FP(pEm)->Nige = i;
        }
        if (i) goto top5;
      }
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_FLEEING;
    case 1:
      if (G.Room_no != 3) {
        i = 2;
        do {
          if (Hani_ck(&pEm->Pos_x, Em30_hani[i])) {
            pEm->Routine_2 = 2;
            pEm->Timer1 = Em30_dir[i - 1];
          }
        } while (--i);
      } else {
        i = 5;
        do {
          if (Hani_ck(&pEm->Pos_x, Em30_hani303[i])) {
            pEm->Routine_2 = 2;
            pEm->Timer1 = Em30_dir303[i - 1];
          }
        } while (--i);
      }
      Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      pEm->Life = 0;
      break;
    case 2:
      Goto01(pEm, pEm->Timer1, 0x20);
      if (G.Room_no == 3) {
        if (!Goto01_ck(pEm, pEm->Timer1, 0x10) && (pEm->Sca_info & 1)) {
          pEm->Routine_2 = 3;
          pEm->Be_flg |= BE_NO_SCA;
        }
      } else if (!Goto01_ck(pEm, pEm->Timer1, 0x10) && (pEm->Sca_info & 1) && pEm->Pos_x >= -0x2133) {
        pEm->Routine_2 = 3;
        pEm->Be_flg |= BE_NO_SCA;
      }
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      pEm->Life = 0;
      break;
    case 3:
      SET_MOTION(pEm, EM30_MOT_JUMP_DOWN, 0, 31, 0);
      pEm->Routine_2 = 4;
      pEm->Life = -1;
    case 4:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 5;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 5:
      break;
  }
}

void Em30_mv09_br(void) {
}

void Em30_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong Tmp;
  SVECTOR Sv;

  if (pEm->Routine_2 < 4) {
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 14, 0, 31, 0);
      pEm->Timer0 = 120;
      pEm->Neck_flg |= NECK_NO_YAW;
      if (pEm->Sce_free0 & EM30_CUE_MUTATE_BEGIN) {
        pEm->Routine_2 = 1;
      }
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM30_MOT_MUTATE_ARM, 0, 31, 0);
        pEm->Timer3 = 0;
        pEm->Timer0 = 80;
        pEm->Timer1 = 5;
        pEm->Timer2 = 1;
      }
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM30_MOT_MUTATE_GROW, 0, 31, 0);
        pEm->Timer0 = 90;
        pEm->Timer1 = 5;
        pEm->Timer2 = 1;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 118) {
        PARTS_W *pP;

        pP_ptr = &pEm->pSin_parts_ptr[16];
        pP = &pEm->pSin_parts_ptr[6];
        Tmp = pP_ptr->pTex;
        pP_ptr->pTex = pP->pTex;
        pP->pTex = Tmp;
        Tmp = pP_ptr->pHandle;
        pP_ptr->pHandle = pP->pHandle;
        pP->pHandle = Tmp;
        Tmp = pP_ptr->pVtx;
        pP_ptr->pVtx = pP->pVtx;
        pP->pVtx = Tmp;
        Tmp = pP_ptr->pTmd;
        pP_ptr->pTmd = pP->pTmd;
        pP->pTmd = Tmp;
        Tmp = pP_ptr->Tex_w;
        pP_ptr->Tex_w = pP->Tex_w;
        pP->Tex_w = Tmp;
        Tmp = pP_ptr->Tex_h;
        pP_ptr->Tex_h = pP->Tex_h;
        pP->Tex_h = Tmp;
        Tmp = pP_ptr->Poly_rgba;
        pP_ptr->Poly_rgba = pP->Poly_rgba;
        pP->Poly_rgba = Tmp;
        Tmp = pP_ptr->pModel;
        pP_ptr->pModel = pP->pModel;
        pP->pModel = Tmp;
      }
      break;
    case 3:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
        EM30_FP(pEm)->K_timer = 0;
        EM30_FP(pEm)->K_seq = 0;
        EM30_FP(pEm)->K_zan = 0;
      }
      if (pEm->Timer0 < 40) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head->Ent[0].Rate += pEm->Timer1 * pEm->Timer2;
        pEm->Timer1 += 5;
        pEm->Timer2 *= -1;
        Sa_parts_allmv(pEm, pP_ptr);
      }
      break;
    case 4:
      pEm->Parts0_pos_y = 4096;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 16; i != 0; i--) {
        pP_ptr->Size_x += 30;
        pP_ptr->Size_y += 10;
        pP_ptr->Size_z += 30;
        if (pP_ptr->Size_z > 4096) {
          pP_ptr->Be_flg &= ~PARTS_SCALE;
        }
        pP_ptr++;
      }
      if (pEm->Move_cnt == 15) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Sv.vx = 100;
        Sv.vy = 0;
        Sv.vz = -200;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Sv.vy = -200;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Sv.vy = -400;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Sv.vy = -600;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 2096), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Sv.vy = 200;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x830), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      if (pEm->Move_cnt > 20) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head->Ent[0].Rate -= 200;
        if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head->Ent[0].Rate -= 200;
        if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head->Ent[0].Rate -= 200;
        pP_ptr->pSa_dat_head->Ent[1].Rate += 200;
        if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
          pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      pP_ptr = &pEm->pSin_parts_ptr[2];
      pP_ptr->pSa_dat_head->Ent[0].Rate += pEm->Timer1 * pEm->Timer2;
      pEm->Timer2 *= -1;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[5];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= 100;
      if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
        pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
      }
      Sa_parts_allmv(pEm, pP_ptr);
      Sa_parts_offset_allmv(pEm, pP_ptr);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 5;
        SET_MOTION(pEm, EM30_MOT_ROAR2, 0, 31, 0);
        pEm->Timer0 = 90;
        pEm->Timer3 = 10;
        EM30_FP(pEm)->Iki_timer = 0;
        pEm->Neck_flg &= ~NECK_NO_YAW;
      }
      Add_speedXZ(pEm, 0);
      Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09_01);
      break;
    case 5:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
        Em30_me_tate_d = 0;
        Em30_me_yoko_d = 0;
        EM30_FP(pEm)->K_timer = 0;
        EM30_FP(pEm)->K_seq = 0;
        EM30_FP(pEm)->K_zan = 0;
        EM30_FP(pEm)->Etc_flg |= EM30_ETC_NO_SEQ_SOUND;
      }
      pP_ptr = &pEm->pSin_parts_ptr[1];
      pP_ptr->pSa_dat_head->Ent[0].Rate = -Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[2];
      pP_ptr->pSa_dat_head->Ent[0].Rate = -Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pEm->Timer1 > 0) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head->Ent[0].Rate += pEm->Timer1 * pEm->Timer2;
        pEm->Timer1 -= 10;
        pEm->Timer2 *= -1;
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Timer0 < 70) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head->Ent[1].Rate -= pEm->Timer3 * 10;
        pEm->Timer3++;
        if (pP_ptr->pSa_dat_head->Ent[1].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Timer0 == 40) {
        Em30_me_tate_d = -10;
        Em30_me_yoko_d = 14;
      }
      if (pEm->Timer0 == 10) {
        Em30_me_tate_d = -10;
        Em30_me_yoko_d = -14;
      }
      break;
    case 6:
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Hokan_flg = 28;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (pEm->Move_cnt == 50) {
        pEm->Routine_2 = 7;
        SET_MOTION(pEm, EM30_MOT_ROAR2, 0, 31, 0);
        EM30_FP(pEm)->K_timer = 0;
        EM30_FP(pEm)->K_seq = 0;
      }
      Add_speedXZ(pEm, 0);
      Sa_parts_offset_allmv(pEm, &pEm->pSin_parts_ptr[5]);
      Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09);
      break;
    case 7:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_WALK, 0, 0);
        pEm->Type &= ~TYPE_SCE;
        EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_NO_SEQ_SOUND;
      }
      Add_speedXZ(pEm, 0);
      Sa_parts_offset_allmv(pEm, &pEm->pSin_parts_ptr[5]);
      Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09);
      break;
  }
}

void Em30_mv0a_br(void) {
}

void Em30_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Lim;
  PARTS_W *pP_ptr;
  ulong i;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_ARM_FORWARD, 0, 0, 0);
      pEm->Timer2 = 60;
      pEm->Routine_2 = 1;
      pP_ptr = &pEm->pSin_parts_ptr[18];
      EM30_FP(pEm)->Dm_timer0 = 0;
      EM30_FP(pEm)->Dm_cnt = 0;
      pP_ptr->Timer0 = 0;
      pP_ptr->Timer1 = 0;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 16; i != 0; i--) {
        pP_ptr->Be_flg |= PARTS_HIDE;
        pP_ptr++;
      }
      pP_ptr = &pEm->pSin_parts_ptr[4];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[5];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[6];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[10];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[11];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[12];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[13];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[14];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[15];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[4];
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
      pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
      Sa_parts_allmv(pEm, pP_ptr);
    case 1:
      pEm->Spd_x = pEm->Timer2 >> 2;
      pEm->Spd_z = 0;
      if (pEm->Sce_free0 & EM30_CUE_INJECT_PLUNGE) {
        pEm->Routine_2 = 2;
        pEm->Timer3 = 1;
      }
      break;
    case 2:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pP_ptr = &pEm->pSin_parts_ptr[17];
      pP_ptr->Size_z += 409;
      pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - pEm->Timer3 * 4096;
      pP_ptr->pSa_dat_head->Ent[1].Rate = pEm->Timer3 * 4096;
      Sa_parts_allmv(pEm, pP_ptr);
      pEm->Timer3++;
      pEm->Timer3 &= 1;
      break;
    case 3:
      pEm->Timer0 = 45;
      pEm->Routine_2 = 4;
      pEm->Timer1 = 128;
      pEm->Timer2 = 6;
      pEm->Timer0 = 0;
    case 4:
      pP_ptr = &pEm->pSin_parts_ptr[17];
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer1;
      Sa_parts_allmv(pEm, pP_ptr);
      if (--pEm->Timer2 == -1) {
        pEm->Timer2 = 6;
        pEm->Timer1 *= -1;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 5;
        pEm->Timer0 = 0;
      }
      break;
    case 5:
      pP_ptr = &pEm->pSin_parts_ptr[17];
      if (pEm->Timer0 > 15) {
        pP_ptr->Size_z += 20;
        pP_ptr->pSa_dat_head->Ent[0].Rate -= 512;
        Sa_parts_allmv(pEm, pP_ptr);
      } else {
        pP_ptr->pSa_dat_head->Ent[0].Rate += 256;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr->Size_z -= 20;
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 6;
        pEm->Timer0 = 30;
        pEm->Timer1 = 0;
        pP_ptr = &pEm->pSin_parts_ptr[18];
        EM30_FP(pEm)->Dm_timer0 = 1;
        EM30_FP(pEm)->Dm_cnt = 0;
        pP_ptr->Timer0 = 0;
        pP_ptr->Timer1 = 0;
      }
      break;
    case 6:
      pP_ptr = &pEm->pSin_parts_ptr[17];
      pP_ptr->pSa_dat_head->Ent[1].Rate += 256;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr->Cdir_x += pEm->Timer1;
      pEm->Timer1 += 3;
      if (pEm->Timer0 < 5) {
        pEm->Timer1 -= 6;
      }
      RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
      if (--pEm->Timer0 == -1) {
        pP_ptr = &pEm->pSin_parts_ptr[17];
        pP_ptr->Be_flg |= (PARTS_CULL | PARTS_DETACH);
        pP_ptr->Cdir_x = 600;
        pP_ptr->Cdir_y = 0;
        pP_ptr->Cdir_z = 1024;
        RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
        MulMatrix(&pP_ptr->Workm, (MATRIX *)pP_ptr->M);
        pP_ptr->Workm.t[0] = -13635;
        pP_ptr->Workm.t[2] = -17488;
        pEm->Timer3 = 1;
        if (G.pEnemy[2]->Id == SPL_BEN) {
          pP_ptr->Workm.t[0] = -20922;
          pP_ptr->Workm.t[2] = -25020;
          pEm->Timer3 = 0;
        }
        pEm->Routine_2 = 7;
        pEm->Timer0 = 30;
        pEm->Timer2 = 3;
        SET_MOTION(pEm, EM30_MOT_IDLE, 0, 31, 0);
        if (pEm->Timer3) {
          pP_ptr->Workm.t[1] -= 2000;
        }
      }
      break;
    case 7:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      pP_ptr = &pEm->pSin_parts_ptr[17];
      pP_ptr->Cdir_x = pEm->Timer1;
      pP_ptr->Cdir_y = 0;
      pP_ptr->Cdir_z = 0;
      pEm->Timer1 -= 2;
      RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
      MulMatrix2((MATRIX *)pP_ptr->M, &pP_ptr->Workm);
      pP_ptr->Workm.t[1] += pEm->Timer0;
      pEm->Timer0 += 9;
      Lim = 0;
      if (pEm->Timer3) {
        Lim = 150;
      }
      if (pP_ptr->Workm.t[1] > Lim) {
        pP_ptr->Workm.t[1] = Lim;
        pEm->Timer0 = -(pEm->Timer0 >> 3);
        if (--pEm->Timer2 == -1) {
          pEm->Routine_2 = 8;
          pEm->Timer0 = 8;
          SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
          pEm->Timer3 = 0;
          pEm->Timer2 = 0;
        }
        pP_ptr->pSa_dat_head->Ent[1].Rate -= 256;
      }
      pP_ptr->pSa_dat_head->Ent[1].Rate -= 256;
      Sa_parts_allmv(pEm, pP_ptr);
      pEm->Spd_x = -20;
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      break;
    case 8:
      pP_ptr = &pEm->pSin_parts_ptr[17];
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 9;
        pEm->Timer0 = 8;
      }
      pP_ptr->pSa_dat_head->Ent[1].Rate += 64;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pEm->Sce_free0 & EM30_CUE_INJECT_EYE_OPEN) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head->Ent[1].Rate -= pEm->Timer3 * 10;
        if (pEm->Timer3 < 90) {
          pEm->Timer3++;
        }
        if (pP_ptr->pSa_dat_head->Ent[1].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Sce_free0 & EM30_CUE_WALK) {
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
        Add_speedXZ(pEm, 0);
      }
      break;
    case 9:
      pP_ptr = &pEm->pSin_parts_ptr[17];
      pP_ptr->pSa_dat_head->Ent[1].Rate -= 64;
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 8;
        pEm->Timer0 = 8;
      }
      Sa_parts_allmv(pEm, pP_ptr);
      if (pEm->Sce_free0 & EM30_CUE_INJECT_EYE_OPEN) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head->Ent[1].Rate -= pEm->Timer3 * 10;
        if (pEm->Timer3 < 90) {
          pEm->Timer3++;
        }
        if (pP_ptr->pSa_dat_head->Ent[1].Rate < 0) {
          pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Sce_free0 & EM30_CUE_WALK) {
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
        Add_speedXZ(pEm, 0);
      }
      break;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_LOOK_1) {
    Em30_me_tate_d = -10;
    Em30_me_yoko_d = 14;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_LOOK_2) {
    Em30_me_tate_d = -10;
    Em30_me_yoko_d = -14;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_CENTER) {
    Em30_me_tate_d = 0;
    Em30_me_yoko_d = 0;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_CLOSE) {
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->pSa_dat_head->Ent[1].Rate += pEm->Timer2 * 10;
    if (pEm->Timer2 < 90) {
      pEm->Timer2++;
    }
    if (pP_ptr->pSa_dat_head->Ent[1].Rate > 4096) {
      pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
    }
    Sa_parts_allmv(pEm, pP_ptr);
  }
  Em30_san(pEm, &pEm->pSin_parts_ptr[18]);
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_san(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  Em30_san_tbl[EM30_FP(pEm)->Dm_timer0](pEm, pP_ptr);
}

void Em30_san_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  pP_ptr->Be_flg |= PARTS_HIDE;
}

void Em30_san_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  SVECTOR Sv;

  switch (EM30_FP(pEm)->Dm_cnt) {
    case 0:
      pP_ptr->Timer0 = 0x1000;
      EM30_FP(pEm)->Dm_cnt = 1;
      pP_ptr->Timer2 = 1;
      pP_ptr->Timer3 = (Rnd() & 3) + 1;
      pP_ptr->Timer1 = 30;
      pP_ptr->Be_flg &= ~PARTS_HIDE;
    case 1:
      if (--pP_ptr->Timer1 == -1) {
        EM30_FP(pEm)->Dm_cnt = 2;
        pP_ptr->Timer1 = 60;
      }
      break;
    case 2:
      pP_ptr->Size_x -= 20;
      if (--pP_ptr->Timer1 == -1) {
        EM30_FP(pEm)->Dm_cnt = 3;
      }
      break;
    case 3:
      pP_ptr->Size_x -= 0x200;
      if (pP_ptr->Size_x < 0) {
        EM30_FP(pEm)->Dm_cnt = 4;
        pP_ptr->Be_flg |= PARTS_HIDE;
      }
      break;
    case 4:
      break;
  }
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000 - pP_ptr->Timer0;
  pP_ptr->pSa_dat_head->Ent[1].Rate = pP_ptr->Timer0;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
  Sv.vx = 16;
  Sv.vy = 112;
  Sv.vz = 0;
  if (EM30_FP(pEm)->Dm_cnt < 4) {
    if (--pP_ptr->Timer3 == -1) {
      pP_ptr->Timer2 *= -1;
      pP_ptr->Timer3 = (Rnd() & 3) + 1;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x14, Rnd() + 0xddc), 0, &pP_ptr->Workm, &Sv);
    }
    if (pP_ptr->Timer0 < 0) {
      pP_ptr->Timer2 = 1;
      pP_ptr->Timer3 = (Rnd() & 3) + 1;
      pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x14, Rnd() + 0xddc), 0, &pP_ptr->Workm, &Sv);
    }
    if (pP_ptr->Timer0 > 0x1000) {
      pP_ptr->Timer2 = -1;
      pP_ptr->Timer3 = (Rnd() & 3) + 1;
      pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x14, Rnd() + 0xddc), 0, &pP_ptr->Workm, &Sv);
    }
  }
}

void Em30_san_mv02(void) {
}

void Em30_mv0b_br(void) {
}

void Em30_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Timer0 = 60;
      pEm->Neck_flg = 0;
      if (pEm->Sce_free0 & EM30_CUE_ROOM_EVENT_START_WALK) {
        pEm->Routine_2 = 1;
      }
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (pEm->Sce_free0 & EM30_CUE_ROOM_EVENT_ROOM_MOTION) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      SET_MOTION(pEm, 0, 0, 31, 0);
      pEm->Routine_2 = 3;
    case 3:
      Kan = (ulong)pEm->pRoom_kan_t_ptr;
      Seq = (ulong)pEm->pRoom_seq_t_ptr;
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (pEm->Sce_free0 & EM30_CUE_WALK) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Timer0 = 60;
      pEm->Routine_2 = 5;
    case 5:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      break;
  }
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_mv0c_br(void) {
}

void Em30_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Timer0 = 60;
      pEm->Neck_flg = 0;
      pEm->Timer3 = 0;
      pEm->Timer2 = 0;
      if (pEm->Sce_free0 & EM30_CUE_ROOM_EVENT_START_WALK) {
        pEm->Routine_2 = 1;
      }
      i = 16;
      pP_ptr = pEm->pSin_parts_ptr;
      do {
        pP_ptr->Be_flg |= PARTS_HIDE;
        pP_ptr++;
      } while (--i);
      pP_ptr = &pEm->pSin_parts_ptr[4];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[5];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[6];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[10];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[11];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[12];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[13];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[14];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[15];
      pP_ptr->Be_flg &= ~PARTS_HIDE;
      pP_ptr = &pEm->pSin_parts_ptr[4];
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
      pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
      Sa_parts_allmv(pEm, pP_ptr);
      break;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (pEm->Sce_free0 & EM30_CUE_ROOM_EVENT_ROOM_MOTION) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      SET_MOTION(pEm, 0, 0, 31, 0);
      pEm->Routine_2 = 3;
    case 3:
      Kan = (ulong)pEm->pRoom_kan_t_ptr;
      Seq = (ulong)pEm->pRoom_seq_t_ptr;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      break;
    case 4:
      SET_MOTION(pEm, EM30_MOT_WALK, 0, 31, 0);
      pEm->Timer0 = 60;
      if (pEm->Sce_free0 & EM30_CUE_WALK) {
        pEm->Routine_2 = 5;
      }
      break;
    case 5:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (pEm->Sce_free0 & EM30_CUE_STOP) {
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, EM30_MOT_IDLE, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      }
      break;
    case 6:
      break;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_OPEN) {
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->pSa_dat_head->Ent[1].Rate -= pEm->Timer3 * 10;
    if (pEm->Timer3 < 90) {
      pEm->Timer3++;
    }
    if (pP_ptr->pSa_dat_head->Ent[1].Rate < 0) {
      pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
    }
    Sa_parts_allmv(pEm, pP_ptr);
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_LOOK_1) {
    Em30_me_tate_d = -10;
    Em30_me_yoko_d = 14;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_LOOK_2) {
    Em30_me_tate_d = -10;
    Em30_me_yoko_d = -14;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_CENTER) {
    Em30_me_tate_d = 0;
    Em30_me_yoko_d = 0;
  }
  if (pEm->Sce_free0 & EM30_CUE_EYE_CLOSE) {
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->pSa_dat_head->Ent[1].Rate += pEm->Timer2 * 10;
    if (pEm->Timer2 < 90) {
      pEm->Timer2++;
    }
    if (pP_ptr->pSa_dat_head->Ent[1].Rate > 4096) {
      pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
    }
    Sa_parts_allmv(pEm, pP_ptr);
  }
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 4096 - Em30_iki[EM30_FP(pEm)->Iki_timer] * 5;
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  MATRIX M;

  if (pEm->Routine_2 == 0) {
    PARTS_W *pP;
    short Dir;

    pP = &pEm->pSin_parts_ptr[1];
    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    Sv.vx = 0;
    Sv.vy = Dir;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    Sv.vx = 100;
    Sv.vy = 256 - Rnd() * 2;
    Sv.vz = 128 - Rnd();
    if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
      Sv.vx = 100;
      Sv.vy = 956 - Rnd() * 2;
    }
    ApplyMatrixSV(&M, &Sv, &Sv);
    Sv.vx += pP->Workm.t[0];
    Sv.vy += pP->Workm.t[1];
    Sv.vz += pP->Workm.t[2];
    if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 8 + 6096), Dir, &GsIDMATRIX, &Sv);
      Sv.vy += 64 - (Rnd() & 0x3f);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 6096), Dir, &GsIDMATRIX, &Sv);
      if (pEm->Routine_1 != ITEM_KNIFE) {
        Snd_se_enem(EM30_SE_DAMAGE, pEm);
      }
    }
    EM30_FP(pEm)->Me_r_0 = 1;
    EM30_FP(pEm)->Me_r_1 = 0;
    if (DMG_IS_NEAR(pEm->Damage_no)) {
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        Em30_bomdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em30_rocketdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
        Em30_firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em30_ryudm(pEm);
      }
    }
    if (pEm->Routine_1 == ITEM_FLAMETHROWER && EM30_FP(pEm)->Fire_c == 0) {
      Em30_firedm(pEm);
      EM30_FP(pEm)->Fire_c = 45;
    }
    if (pEm->Routine_1 == ITEM_MAGNUM || pEm->Routine_1 == ITEM_CUSTOM_MAGNUM) {
      EM30_FP(pEm)->Mg_rout0 = 1;
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em30_spdm(pEm);
    }
    if (!(EM30_FP(pEm)->Etc_flg & EM30_ETC_LOW_LIFE) && pEm->Life < 200) {
      EM30_FP(pEm)->Dm_cnt = 50;
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_LOW_LIFE;
    }
    if (EM30_FP(pEm)->Etc_flg & EM30_ETC_FLINCHING) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      Em30_dm00(pEm, Kan, Seq);
      return;
    }
    if (!(EM30_FP(pEm)->Etc_flg & EM30_ETC_ENRAGED)) {
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        EM30_FP(pEm)->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
        if (DMG_IS_NEAR(pEm->Damage_no)) {
          EM30_FP(pEm)->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
        }
      } else {
        EM30_FP(pEm)->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1];
      }
      if (!(EM30_FP(pEm)->Etc_flg & EM30_ETC_DM_DECAY)) {
        EM30_FP(pEm)->Etc_flg |= EM30_ETC_DM_DECAY;
        EM30_FP(pEm)->Dm_timer0 = 15;
      }
    }
    if (EM30_FP(pEm)->Dm_cnt < 12) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      Em30_Move(pEm, Kan, Seq);
      return;
    }
    EM30_FP(pEm)->Dm_cnt = 0;
    EM30_FP(pEm)->Dm_timer0 = 0;
    EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_DM_DECAY;
  }
  Em30_dm00(pEm, Kan, Seq);
}

void Em30_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((EM30_MOT_HIT_FRONT - Cdir_ck(pEm, &G.Player)) << 24) + 0x300;
      pEm->Routine_2 = 1;
      EM30_FP(pEm)->Etc_flg |= EM30_ETC_FLINCHING;
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Snd_se_enem(EM30_SE_ACID, pEm);
      }
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_ROAR, 0, 0);
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        EM30_FP(pEm)->Etc_flg &= ~EM30_ETC_FLINCHING;
        Snd_se_enem(EM30_SE_GROWL, pEm);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_firedm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
}

void Em30_ryudm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[7].Workm, 0);
}

void Em30_bomdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 5096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 2096), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 2096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 1096), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
}

void Em30_rocketdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x3af8), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[1];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[3];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[5];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[8];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

void Em30_spdm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  PARTS_W *pParts;

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = -472 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 7096), pEm->Cdir_y, &pP_ptr[0].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 7096), pEm->Cdir_y, &pP_ptr[1].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP_ptr[13].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP_ptr[7].Workm, &Sv);

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);

  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pParts[1].Workm, 0);

  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pParts[10].Workm, 0);

  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pParts[4].Workm, 0);
}

void Em30_mgdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  SVECTOR Sv2;
  MATRIX M;
  short Dir;

  switch (EM30_FP(pEm)->Mg_rout0) {
    case 0:
      break;
    case 1:
      EM30_FP(pEm)->Mg_rout0 = 2;
      EM30_FP(pEm)->Mg_timer0 = 0;
      EM30_FP(pEm)->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    case 2:
      Sv0.vx = 0;
      Sv0.vy = Dir = EM30_FP(pEm)->Mg_dir;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = EM30_FP(pEm)->Mg_timer0 * -100;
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
      Sv0.vy = pP_ptr[2].Workm.t[1] + Sv1.vy;
      Sv0.vz = pEm->Pos_z + Sv1.vz;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM30_FP(pEm)->Mg_timer0 == 1) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x17d0), Dir + 2048, &GsIDMATRIX, &Sv0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0xc18), Dir + 2048, &GsIDMATRIX, &Sv0);
      }
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 1);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 1);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 3 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 3 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 2);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 2);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 5 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 5 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 6;
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 6;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM30_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM30_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 7 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 7 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM30_FP(pEm)->Mg_timer0 * 30 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM30_FP(pEm)->Mg_timer0++ > 16) {
        EM30_FP(pEm)->Mg_rout0 = 0;
      }
      break;
  }
}

void Em30_dm01(void) {
}

void Em30_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  MATRIX M;

  if ((EM30_FP(pEm)->Etc_flg & EM30_ETC_DEAD) && pEm->Routine_2 == 0) {
    PARTS_W *pP;
    short Dir;

    pP = &pEm->pSin_parts_ptr[1];
    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    Sv.vx = 0;
    Sv.vy = Dir;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    Sv.vx = 100;
    Sv.vy = 256 - Rnd() * 2;
    Sv.vz = 128 - Rnd();
    if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
      Sv.vx = 100;
      Sv.vy = 956 - Rnd() * 2;
    }
    ApplyMatrixSV(&M, &Sv, &Sv);
    Sv.vx += pP->Workm.t[0];
    Sv.vy += pP->Workm.t[1];
    Sv.vz += pP->Workm.t[2];
    if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 8 + 6096), Dir, &GsIDMATRIX, &Sv);
      Sv.vy += 64 - (Rnd() & 0x3f);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 6096), Dir, &GsIDMATRIX, &Sv);
      if (pEm->Routine_1 != ITEM_KNIFE) {
        Snd_se_enem(EM30_SE_DAMAGE, pEm);
      }
    }
    if (DMG_IS_NEAR(pEm->Damage_no)) {
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        Em30_bomdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em30_rocketdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
        Em30_firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em30_ryudm(pEm);
      }
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em30_spdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_MAGNUM || pEm->Routine_1 == ITEM_CUSTOM_MAGNUM) {
      EM30_FP(pEm)->Mg_rout0 = 1;
    }
    if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
      Em30_firedm(pEm);
    }
    *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
    if (*(ushort *)&pEm->Routine_0 == ROUTINE_0_1(RT_MOVE, EM30_MV_FLEE)) {
      Em30_mv08(pEm, Kan, Seq);
      return;
    }
  }
  Em30_die00(pEm, Kan, Seq);
}

void Em30_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  short Dir;
  uchar Ck;
  ulong Flg;

  pEm->Life = 0;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((EM30_MOT_HIT_FRONT - Cdir_ck(pEm, &G.Player)) << 24) + 0x300;
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      EM30_FP(pEm)->Etc_flg |= (EM30_ETC_ENRAGED | EM30_ETC_DEAD);
      EM30_FP(pEm)->Me_r_0 = 2;
      EM30_FP(pEm)->Me_r_1 = 0;
      Em_dead_flg_on(pEm);
      if (DMG_IS_NEAR(pEm->Damage_no)) {
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
          Em30_bomdm(pEm);
        }
        if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
          Em30_rocketdm(pEm);
        }
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
          Em30_firedm(pEm);
        }
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
          Em30_ryudm(pEm);
        }
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em30_spdm(pEm);
      }
      if (pEm->Routine_1 >= ITEM_MAGNUM && pEm->Routine_1 <= ITEM_CUSTOM_MAGNUM) {
        EM30_FP(pEm)->Mg_rout0 = 1;
      }
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, EM30_MOT_ROAR, 0, 7, 0);
        pEm->Routine_2 = 2;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      Spd_get(pEm, Kan, Seq, 0);
      Add_speedXZ(pEm, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, EM30_MOT_SWING, 33, 3, 0);
        pEm->Routine_2 = 3;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Timer3 = 0;
        Snd_se_enem(EM30_SE_SWING, pEm);
      }
      break;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM30_MV_FLEE, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 46 && pEm->Timer3 == 0) {
        SET_MOTION(pEm, EM30_MOT_BACKHAND, 0, 3, 0);
        pEm->Timer3 = 1;
      }
      if (*pEm->pNow_seq & EM30_SEQ_HIT) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024)) {
          pEm->Cdir_y += 128;
        }
        Sv0.vx = 500;
        Sv0.vy = 387;
        Sv0.vz = 0;
        Sv1.vx = 1100;
        Sv1.vy = 387;
        Sv1.vz = 0;
        Em30_hand(pEm, &M);
        Flg = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 900, &Sv0) ||
              L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 900, &Sv1);
        if (Flg && G.Player.Damage_cnt == 0) {
          Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 1024;
          Ck = ((G.Player.Cdir_y - Dir + 1024) & 0xfff) < 2048;
          if (pEm->Timer3) {
            Ck ^= 1;
            Dir -= 2048;
          }
          Pl_life_down(30, LIFE_DOWN_NO_KILL);
          *(ulong *)&G.Player.Routine_0 = ((Ck + PL_DM_KNOCKDOWN) << 16) + 0x02000000;
          if (!Ck) {
            G.Player.Cdir_y = Dir + 2048;
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          Snd_se_enem(EM30_SE_HIT, pEm);
        }
      }
      break;
  }
}

void Em30_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em30_sce[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_sce00(void) {
}

void Em30_Dead(void) {
}

void Pldamege_Em130(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldamage_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (pEm->Routine_1 << 24) + 0x300;
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg = NECK_OFF;
      if (pEm->Routine_1 == 0) {
        Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
      } else {
        Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
        pEm->Neck_flg = 0;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        G.Status_flg &= ~STAT_STATUS_LOCK;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em30_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_PLMOT_PUSH_UP, 6, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 800;
      pEm->Spd_z = 0;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Spd_x -= 150;
      if (pEm->Spd_x < 300) {
        pEm->Spd_x = 300;
      }
      break;
    case 2:
      SET_MOTION(pEm, EM30_PLMOT_KNOCK_BACK, 0, 3, 0);
      pEm->Routine_2 = 3;
    case 3:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Spd_x -= 20;
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 4:
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      G.Status_flg &= ~STAT_STATUS_LOCK;
  }
  Add_speedXZ(pEm, 2048);
}

void Pldie_Em130(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldie_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM30_PLMOT_DIE, 0, 3, 0);
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Neck_flg = NECK_OFF;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      G.Player.Life = -1;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1000), pEm->Cdir_y, &pEm->pSin_parts_ptr[8].Workm, 0);
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), (VECTOR *)&pEm->Pos_x);
      Rumble_pulse(2, 0);
      Rumble_set(10, 250, 0);
      Rumble_ramp(30, 250, 80, 10);
      Rumble_pulse(2, 55);
      Rumble_pulse(3, 60);
      Rumble_pulse(3, 66);
      Rumble_pulse(8, 75);
      Rumble_set(30, 120, 45);
      Rumble_ramp(30, 120, 0, 75);
      Rumble_set(5, 250, 170);
      Rumble_ramp(60, 250, 0, 175);
    case 1:
      if (pEm->Move_cnt == 23) {
        Snd_se_stad(SE_BIT(SE_CORE, 3, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
      if (pEm->Move_cnt < 10) {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, 0x1000), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, 0x1000), pEm->Cdir_y, &pP_ptr[8].Workm, 0);
      }
      if (pEm->Move_cnt == 5) {
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x202030;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x80;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_2 = 2;
        pEm->Be_flg |= BE_NO_OBA;
      }
      break;
    case 2:
      break;
  }
}

static const EM30_ME3_T Em30_me3_init = {{6, 48, 55, 59, 62, 64, 79}};

void Em30_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  EM30_ME3_T Me3 = Em30_me3_init;
  EM30_ME4_T Me4 = Em30_me4_init;
  short Tmp_t;
  short Tmp_y;

  Tmp_t = Em30_me_tate_a;
  Tmp_y = Em30_me_yoko_a;
  if (Em30_me_tate > Em30_me_tate_d) {
    Em30_me_tate_a = -1;
  }
  if (Em30_me_tate < Em30_me_tate_d) {
    Em30_me_tate_a = 1;
  }
  if (Em30_me_yoko > Em30_me_yoko_d) {
    Em30_me_yoko_a = -1;
  }
  if (Em30_me_yoko < Em30_me_yoko_d) {
    Em30_me_yoko_a = 1;
  }
  if (-Em30_me_tate_a == Tmp_t) {
    Em30_me_tate_mv = Em30_me_tate_mv * 2 / 3;
  }
  if (-Em30_me_yoko_a == Tmp_y) {
    Em30_me_yoko_mv = Em30_me_yoko_mv * 2 / 3;
  }
  if (Em30_me_tate == Em30_me_tate_d && Abs(Em30_me_tate_mv) < 3) {
    Em30_me_tate = Em30_me_tate_d;
    Em30_me_tate_a = 0;
    Em30_me_tate_mv = 0;
  }
  if (Em30_me_yoko == Em30_me_yoko_d && Abs(Em30_me_yoko_mv) < 3) {
    Em30_me_yoko = Em30_me_yoko_d;
    Em30_me_yoko_a = 0;
    Em30_me_yoko_mv = 0;
  }
  Em30_me_tate_mv += Em30_me_tate_a;
  Em30_me_yoko_mv += Em30_me_yoko_a;
  Tmp_t = Em30_me_tate;
  Tmp_y = Em30_me_yoko;
  Em30_me_tate += Em30_me_tate_mv;
  Em30_me_yoko += Em30_me_yoko_mv;
  if (Em30_me_tate > 20) {
    Em30_me_tate = 20;
  }
  if (Em30_me_tate < -17) {
    Em30_me_tate = -17;
  }
  if (Em30_me_yoko > 20) {
    Em30_me_yoko = 20;
  }
  if (Em30_me_yoko < -17) {
    Em30_me_yoko = -17;
  }
  Tmp_t = Em30_me_tate - Tmp_t;
  Tmp_y = Em30_me_yoko - Tmp_y;
  Texture_Move_uv(pP_ptr, Tmp_y, Tmp_t, Me_tex_no);
}

void Em30_kuchi_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr, uchar *pK_tbl) {
  uchar Kuchi0[5] = {0x04, 0x20, 0x55, 0x5c, 0x68};
  uchar Kuchi1[3] = {0x02, 0x09, 0x16};
  uchar Kuchi2[6] = {0x00, 0x2f, 0x3e, 0x43, 0x5f, 0x43};
  uchar *pK;
  uchar Zan;
  uchar Timer;

  pK = (uchar *)(EM30_FP(pEm)->K_seq * 2 + (long)pK_tbl);
  Zan = pK[0];
  if (Zan != 0xff) {
    Timer = pK[1];
    if (Timer == 0xff) {
      EM30_FP(pEm)->K_timer = 0;
      EM30_FP(pEm)->K_seq = 0;
    } else if (EM30_FP(pEm)->K_timer) {
      EM30_FP(pEm)->K_timer--;
    } else {
      EM30_FP(pEm)->K_timer = Timer;
      EM30_FP(pEm)->K_zan = Zan;
      EM30_FP(pEm)->K_seq++;
    }
  }
}

void Em30_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  Em30_core_me_sa_tbl[EM30_FP(pEm)->Me_r_0](pEm, pP_ptr);
}

void Em30_core_mv00(void) {
}

void Em30_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM30_FP(pEm)->Me_r_1) {
    case 0:
      pP_ptr->pSa_dat_head->Ent[1].Rate += 1024;
      if (pP_ptr->pSa_dat_head->Ent[1].Rate > 4096) {
        pP_ptr->pSa_dat_head->Ent[1].Rate = 4096;
        EM30_FP(pEm)->Me_r_1 = 1;
        EM30_FP(pEm)->Me_timer0 = 0;
        Em30_me_yoko_d = 14 - Rnd() % 28;
        Em30_me_tate_d = 14 - Rnd() % 28;
      }
      break;
    case 1:
      pP_ptr->pSa_dat_head->Ent[1].Rate -= EM30_FP(pEm)->Me_timer0;
      EM30_FP(pEm)->Me_timer0 += 100;
      if (pP_ptr->pSa_dat_head->Ent[1].Rate < 0) {
        pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
        EM30_FP(pEm)->Me_r_0 = 0;
        EM30_FP(pEm)->Me_r_1 = 0;
        Em30_me_yoko_d = 0;
        Em30_me_tate_d = 0;
      }
      break;
  }
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM30_FP(pEm)->Me_r_1) {
    case 0:
      pP_ptr->pSa_dat_head->Ent[1].Rate += 1024;
      if (pP_ptr->pSa_dat_head->Ent[1].Rate > 3072) {
        pP_ptr->pSa_dat_head->Ent[1].Rate = 3072;
        EM30_FP(pEm)->Me_r_1 = 1;
        EM30_FP(pEm)->Me_timer0 = 0;
        EM30_FP(pEm)->Me_timer1 = 3;
      }
      break;
    case 1:
      pP_ptr->pSa_dat_head->Ent[1].Rate -= 500;
      EM30_FP(pEm)->Me_timer0 += 100;
      if (--EM30_FP(pEm)->Me_timer1 == -1) {
        EM30_FP(pEm)->Me_timer1 = 3;
        EM30_FP(pEm)->Me_r_1 = 2;
      }
      break;
    case 2:
      pP_ptr->pSa_dat_head->Ent[1].Rate += 500;
      EM30_FP(pEm)->Me_timer0 -= 100;
      if (--EM30_FP(pEm)->Me_timer1 == -1) {
        EM30_FP(pEm)->Me_timer1 = 3;
        EM30_FP(pEm)->Me_r_1 = 1;
      }
      break;
  }
  Em30_me_yoko_d = 14 - Rnd() % 28;
  Em30_me_tate_d = 14 - Rnd() % 28;
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_syoku(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (pEm->Routine_1) {
    case 0:
      pEm->Timer0 = 512;
      pEm->Routine_1 = 1;
    case 1:
      pP_ptr->pSa_dat_head->Ent[0].Rate -= pEm->Timer0;
      pP_ptr->pSa_dat_head->Ent[1].Rate += pEm->Timer0;
      if (pP_ptr->pSa_dat_head->Ent[1].Rate >= 1573) {
        pEm->Timer0 -= 64;
        if (pEm->Timer0 < 192) {
          pEm->Routine_1 = 2;
          pEm->Timer0 = 192;
        }
      } else {
        pEm->Timer0 += 64;
        if (pEm->Timer0 > 384) {
          pEm->Timer0 = 384;
        }
      }
      break;
    case 2:
      pP_ptr->pSa_dat_head->Ent[0].Rate += pEm->Timer0;
      pP_ptr->pSa_dat_head->Ent[1].Rate -= pEm->Timer0;
      if (pP_ptr->pSa_dat_head->Ent[1].Rate < 512) {
        pEm->Timer0 -= 48;
        if (pEm->Timer0 < 144) {
          pEm->Routine_1 = 1;
          pEm->Timer0 = 256;
        }
      } else {
        pEm->Timer0 += 48;
        if (pEm->Timer0 > 256) {
          pEm->Timer0 = 256;
        }
      }
      break;
  }
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_hand(ENEMY_WORK *pEm, MATRIX *pM) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr[0].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[1].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[2].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[4].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[5].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[6].M, pM);
}
