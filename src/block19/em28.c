#include "common/common.h"
#include "block19/em28.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em28_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  Em28_Init, Em28_Move, Em28_Damage, Em28_Die, Em28_Scenario, 0, 0, Em28_Dead,
};
char Em28_iki[64] = {
  12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96, 97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85,
  83, 80, 78, 75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7, 0, -6, -15, -11, -26, -30, -32, -34, -35,
  -35, -34, -31, -25, -20, -10, 0
};
char Em28_me_tate = 0;
char Em28_me_yoko = 0;
short Em28_me_tate_mv = 0;
short Em28_me_yoko_mv = 0;
short Em28_me_tate_a = 0;
short Em28_me_yoko_a = 0;
char Em28_me_tate_d = 0;
char Em28_me_yoko_d = 0;
void (*Em28_Move_type[2])() = {
  Em28_Move_type00, Em28_Move_type01,
};
void (*Em28_mv_br_type00[10])() = {
  Em28_mv00_br, Em28_mv01_br, Em28_mv02_br, Em28_mv03_br, Em28_mv04_br, Em28_mv05_br, Em28_mv06_br,
  Em28_mv07_br, Em28_mv08_br, Em28_mv09_br,
};
void (*Em28_mv_type00[10])() = {
  Em28_mv00, Em28_mv01, Em28_mv02, Em28_mv03, Em28_mv04, Em28_mv05, Em28_mv06, Em28_mv07,
  Em28_mv08, Em28_mv09,
};
void (*Em28_dm[18][9])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
  {Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0, Em28_dm02, Em28_dm02, 0},
  {Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0, Em28_dm01, Em28_dm01, 0},
};
uchar Em28_Dm_cnt[18][2] = {
  {2, 3},
  {2, 1},
  {2, 1},
  {2, 1},
  {10, 3},
  {15, 3},
  {4, 2},
  {6, 2},
  {16, 0},
  {16, 0},
  {20, 0},
  {6, 0},
  {2, 1},
  {16, 0},
  {1, 0},
  {4, 0},
  {20, 0},
  {2, 0},
};
void (*Pldamage_Em28_tbl[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  Em28_pldm00, Em28_pldm00,
};
void (*Pldie_Em28_tbl[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {0, 0};

void Em128(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  PARTS_W *pS;
  ENEMY_WORK **ppEm;
  short Rot;
  short Sa;

  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  if (EM28_FP(pEm)->Dm_cnt & 0x7f) {
    EM28_FP(pEm)->Dm_cnt--;
  }
  (*Em28_routine_0[pEm->Routine_0])(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
  if (EM28_FP(pEm)->Ko_timer) {
    EM28_FP(pEm)->Ko_timer--;
  }
  if (EM28_FP(pEm)->At_timer) {
    EM28_FP(pEm)->At_timer--;
  }
  if (EM28_FP(pEm)->Fire_c) {
    EM28_FP(pEm)->Fire_c--;
  }
  if (*pEm->pNow_seq & SEQF_EM_SE) {
    Em28_me_tate_d = 3 - (uchar)Rnd() % 6;
    Em28_me_yoko_d = 7 - (uchar)Rnd() % 14;
  }
  Em28_core_me_mv(pEm, &pEm->pSin_parts_ptr[1]);
  if (EM28_FP(pEm)->Etc_flg & EM28_ETC_BREATHE) {
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sa = KUCHI_SA(pP_ptr, 3);
    KUCHI_SA(pP_ptr, 3) = Sa - Em28_iki[EM28_FP(pEm)->Iki_timer] * 5;
    EM28_FP(pEm)->Iki_timer = (EM28_FP(pEm)->Iki_timer + 1) & 0x3f;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    KUCHI_SA(pP_ptr, 3) = Sa;
  }
  Em28_mgdm(pEm);
  Em28_ude(pEm, &pEm->pSin_parts_ptr[9]);
  pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
  if (!(EM28_FP(pEm)->Etc_flg & EM28_ETC_DYING)) {
    Rot_neck_em_n(pEm, pEm->Cdir_y, &Rot);
    Rot &= 0xfff;
    if (Rot > 0x800) {
      Rot -= 0xfff;
    }
    pS = pEm->pSin_parts_ptr;
    pP_ptr = &pS[2];
    Rot /= 3;
    pP_ptr->Cdir_y += Rot;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= Rot;
    pP_ptr = &pS[3];
    pP_ptr->Cdir_y += Rot;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= Rot;
    pP_ptr = &pS[4];
    pP_ptr->Cdir_y += Rot;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= Rot;
  }
  Em_seq_sound(pEm);
  Oba_set_ofs(pEm, &pEm->Pos_x);
  pP_ptr = &pEm->pSin_parts_ptr[3];
  pEm->Atd[1].X = pP_ptr->Workm.t[0];
  pEm->Atd[1].Z = pP_ptr->Workm.t[2];
  pP_ptr = &pEm->pSin_parts_ptr[18];
  pEm->Atd[2].X = pP_ptr->Workm.t[0];
  pEm->Atd[2].Z = pP_ptr->Workm.t[2];
  pEm->At_em_no = 0xff;
  for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
    if (pEm != *ppEm && (*ppEm)->Be_flg & BE_ACTIVE) {
      Oba_ck_hit(*ppEm, pEm);
    }
  }
  Sca_ck_em(pEm, 0x400);
}

void Em28_after(ENEMY_WORK *pEm) {
  Kg_Jh_move(pEm);
}

void Em28_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  PARTS_W *pP;

  SET_ROUTINE(pEm, RT_MOVE, EM28_MV_IDLE, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = 600;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = 450;
  }
  pEm->D_life_u = -126;
  pEm->D_life_c = -126;
  pEm->D_life_d = -126;
  pEm->Be_flg |= BE_BLOOD(1);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  pEm->Neck_flg = 0;
  pEm->Neck_no = 4;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->Add_dir_y = 32;
  NECK_FP(pP_ptr)->Add_dir_z = 32;
  NECK_FP(pP_ptr)->L_rot_y = 812;
  NECK_FP(pP_ptr)->L_rot_z = 312;
  EM28_FP(pEm)->Ko_timer = 10;
  EM28_FP(pEm)->Re_timer = 0;
  EM28_FP(pEm)->Kudure_t = (Rnd() >> 1) + 120;
  EM28_FP(pEm)->At_timer = 0;
  EM28_FP(pEm)->Etc_flg = 0;
  EM28_FP(pEm)->Ude_life = 6;
  EM28_FP(pEm)->Iki_timer = 0;
  EM28_FP(pEm)->Dm_cnt = 0;
  EM28_FP(pEm)->Mg_rout0 = 0;
  EM28_FP(pEm)->Fire_c = 0;
  Em28_me_tate = 0;
  Em28_me_yoko = 0;
  Em28_me_tate_mv = 0;
  Em28_me_yoko_mv = 0;
  Em28_me_tate_a = 0;
  Em28_me_yoko_a = 0;
  Em28_me_tate_d = 0;
  Em28_me_yoko_d = 0;
  pEm->nOba = 3;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 1300;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 1300;
  pEm->Atd[0].W = 1300;
  pEm->Atd[0].D = 1300;
  pEm->Atd[1].At_w = 800;
  pEm->Atd[1].At_h = 1500;
  pEm->Atd[1].At_d = 800;
  pEm->Atd[1].W = 800;
  pEm->Atd[1].D = 800;
  pEm->Atd[1].Ofs_x = 0;
  pEm->Atd[1].Ofs_y = -1500;
  pEm->Atd[1].Ofs_z = 0;
  pEm->Atd[2].At_w = 800;
  pEm->Atd[2].At_h = 1500;
  pEm->Atd[2].At_d = 800;
  pEm->Atd[2].W = 800;
  pEm->Atd[2].D = 800;
  pEm->Atd[2].Ofs_x = 0;
  pEm->Atd[2].Ofs_y = -1500;
  pEm->Atd[2].Ofs_z = 0;
  pEm->Eff_at_r = 800;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  SET_MOTION(pEm, EM28_MOT_WALK, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x5140514, 0, (VECTOR *)&pEm->Pos_x);
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em128;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em128;
  pEm->Be_flg |= BE_NO_PUSH;
  pP = pEm->pSin_parts_ptr;

  pP_ptr = &pP[9];
  pP_ptr->Be_flg &= ~PARTS_DETACH;
  pP_ptr->Be_flg &= ~PARTS_WSCALE;
  pP_ptr->Poly_rgb = 0x808080;
  pP_ptr->Size_x = 0x1000;
  pP_ptr->Size_y = 0x1000;
  pP_ptr->Size_z = 0x1000;
  pP_ptr = &pP[10];
  pP_ptr->Be_flg &= ~PARTS_NOROT;
  pP_ptr->Be_flg &= ~PARTS_WSCALE;
  pP_ptr->Poly_rgb = 0x808080;
  pP_ptr->Size_x = 0x1000;
  pP_ptr->Size_y = 0x1000;
  pP_ptr->Size_z = 0x1000;
  pP_ptr = &pP[11];
  pP_ptr->Be_flg &= ~PARTS_NOROT;
  pP_ptr->Be_flg &= ~PARTS_WSCALE;
  pP_ptr->Poly_rgb = 0x808080;
  pP_ptr->Size_x = 0x1000;
  pP_ptr->Size_y = 0x1000;
  pP_ptr->Size_z = 0x1000;
  pP_ptr = &pP[12];
  pP_ptr->Be_flg &= ~PARTS_NOROT;
  pP_ptr->Be_flg &= ~PARTS_WSCALE;
  pP_ptr->Poly_rgb = 0x808080;
  pP_ptr->Size_x = 0x1000;
  pP_ptr->Size_y = 0x1000;
  pP_ptr->Size_z = 0x1000;
  pEm->pSin_parts_ptr[2].Be_flg |= PARTS_HIDE;
  G.pFree_work = (uchar *)Kg_Jh_init(pEm, (ulong)G.pFree_work);
  pEm->pTafter_func = Em28_after;
  if ((pEm->Type & 0xfff) == EM28_TYPE_WALK) {
    pEm->Routine_1 = EM28_MV_WALK;
    pEm->Type = 0;
    EM28_FP(pEm)->Etc_flg |= EM28_ETC_BREATHE;
  } else {
    pEm->Type |= TYPE_SCE;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
    pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    SET_MOTION(pEm, EM28_MOT_BIRTH_PULSE, 0, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16));
    pEm->Routine_1 = EM28_MV_BIRTH;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[10];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[11];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[12];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[13];
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[14];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[15];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = 0x1000;
    pP_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr->Be_flg |= PARTS_SCALE;
    pP_ptr->Size_x = 0x400;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x400;
    pP_ptr = &pEm->pSin_parts_ptr[17];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x400;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x400;
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[19];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[20];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[21];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[22];
    pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xc00;
    pP_ptr->Size_z = 0x800;
    pEm->Neck_flg |= NECK_NO_YAW;
  }
}

void Em28_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em28_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em28_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em28_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em28_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em28_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em28_mv_br_type01[pEm->Routine_1])(pEm);
  (*Em28_mv_type01[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em28_mv00_br(ENEMY_WORK *pEm) {
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 800);
  SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
}

void Em28_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Rnd() & 0x1f) << 16) + 0x3f00;
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      break;
  }
}

void Em28_mv01_br(ENEMY_WORK *pEm) {
  short Dir1;
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;
  short ck;
  short ck2;

  LL = pEm->L_pl;
  ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1224);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 824);
  ck2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024);
  if (ck2) {
    EM28_FP(pEm)->Re_timer++;
  }
  if (EM28_FP(pEm)->Kudure_t) {
    EM28_FP(pEm)->Kudure_t--;
  }
  if (ck && LL < 6000 && EM28_FP(pEm)->Re_timer > 60) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_TURN, 0, 0);
  }
  RotMatrix((SVECTOR *)&pEm->Cdir_x, &M);
  Sv.vx = 2000;
  Sv.vy = 0;
  Sv.vz = 0;
  ApplyMatrix(&M, &Sv, &V);
  V.vx += pEm->Pos_x;
  V.vz += pEm->Pos_z;
  if (G.Enemy_num < 5 && !EM28_FP(pEm)->Ko_timer &&
      !Sca_ck_hit(&V, 400, 1 << (pEm->Ground / -1800), 1024)) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_SPAWN, 0, 0);
  }
  if (!Dir1 && LL < 3500 && !G.Player.Damage_cnt && !EM28_FP(pEm)->At_timer) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_ATTACK, 0, 0);
  }
  if (!Dir1 && LL < 2000) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_RETREAT, 0, 0);
  }
}

void Em28_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_WALK, 0, 63, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
    case 1:
      if (pEm->Spd_x >= 16) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
      }
      if (pEm->Spd_x >= 11) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
      }
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (!Hit_ck_point4((VECTOR *)&pEm->Pos_x, G.Cccut)) {
        pEm->Spd_x += 50;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em28_mv02_br(ENEMY_WORK *pEm) {
}

void Em28_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (EM28_FP(pEm)->Dm_cnt < 3) {
    EM28_FP(pEm)->Dm_cnt |= 0x82;
  }
  if (EM28_FP(pEm)->Ude_life < 2) {
    EM28_FP(pEm)->Ude_life = 1;
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_TURN_AROUND, 0, 31, 0);
      pEm->Routine_2 = 1;
      EM28_FP(pEm)->Re_timer = 0;
      pEm->Neck_flg |= NECK_NO_YAW;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_TURNING;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -32);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        pEm->Cdir_y += 2048;
        EM28_FP(pEm)->Kudure_t = (Rnd() >> 1) + 120;
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
        EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_TURNING;
        break;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em28_mv03_br(ENEMY_WORK *pEm) {
}

void Em28_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ushort Ck;
  PARTS_W *pP_ptr;
  long Hit;

  if (EM28_FP(pEm)->Dm_cnt < 3) {
    EM28_FP(pEm)->Dm_cnt |= 0x82;
  }
  if (EM28_FP(pEm)->Ude_life < 2) {
    EM28_FP(pEm)->Ude_life = 1;
  }
  EM28_FP(pEm)->At_timer = 15;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_ARM_SWING, 0, 63, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pEm->Neck_flg |= NECK_NO_YAW;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        pEm->Cdir_y += 1024;
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        EM28_FP(pEm)->Kudure_t = (Rnd() >> 1) + 120;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 30) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        if (pEm->L_pl > 4500 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1224)) {
          SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
          EM28_FP(pEm)->Dm_cnt &= 0x7f;
          EM28_FP(pEm)->At_timer = 15;
        }
      }
      pEm->Cdir_y += 512;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
      pEm->Cdir_y -= 512;
      if (pEm->Move_cnt >= 54 && pEm->Move_cnt < 76) {
        pEm->Cdir_y += 512;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        pEm->Cdir_y -= 512;
        if (pEm->Timer0 == 0) {
          pP_ptr = pEm->pSin_parts_ptr;
          Hit = L_pos_ckXZ((VECTOR *)pP_ptr[12].Workm.t, (VECTOR *)&G.Player.Pos_x, 800) ||
                L_pos_ckXZ((VECTOR *)pP_ptr[10].Workm.t, (VECTOR *)&G.Player.Pos_x, 1000);
          if (Hit && !G.Player.Damage_cnt) {
            if (Pl_life_down(30, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
              SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
            } else {
              SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM28_PL_HIT, 0, 0);
              Ck = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z) - 1024;
              if (((short)Ck - G.Player.Cdir_y + 1024 & 0xfff) < 2048) {
                G.Player.Routine_1++;
              }
            }
            G.Player.Damage_cnt |= DAMAGE_LOCK;
            G.Player.pEnemy_ptr = pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            pEm->Timer0 = 1;
            pEm->Timer1 = 4;
            Rumble_pulse(3, 0);
            Rumble_set(10, 200, 0);
            Snd_se_enem(EM28_SE_ATTACK_HIT, pEm);
          }
        }
      }
      if (pEm->Timer0 && pEm->Timer1) {
        pEm->Timer1--;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, pEm->Timer1 * 200 + 2072), 0, &pEm->pSin_parts_ptr[12].Workm, 0);
      }
      break;
    case 2:
      EM28_FP(pEm)->At_timer = 30;
      break;
  }
}

void Em28_mv04_br(ENEMY_WORK *pEm) {
}

void Em28_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_COLLAPSE, 0, 63, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg |= NECK_NO_YAW;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        SET_ROUTINE(pEm, RT_MOVE, 5, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em28_mv05_br(ENEMY_WORK *pEm) {
}

void Em28_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_GET_UP, 0, 63, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em28_mv06_br(ENEMY_WORK *pEm) {
}

void Em28_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pKo;
  SVECTOR Sv;
  PARTS_W *pP;

  if (EM28_FP(pEm)->Dm_cnt < 3) {
    EM28_FP(pEm)->Dm_cnt |= 0x82;
  }
  if (EM28_FP(pEm)->Ude_life < 2) {
    EM28_FP(pEm)->Ude_life = 1;
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_SPAWN, 0, 63, 0);
      pEm->Routine_2 = 1;
      if (!(EM28_FP(pEm)->Etc_flg & EM28_ETC_ENEMY3_REMOVED)) {
        G.pEnemy[3]->Be_flg = 0;
        EM28_FP(pEm)->Etc_flg |= EM28_ETC_ENEMY3_REMOVED;
        G.Enemy_num--;
      }
      pKo = Set_enemy_work(39);
      pP = &pEm->pSin_parts_ptr[4];
      pKo->Pos_x = pP->Workm.t[0];
      pKo->Pos_y = pEm->Pos_y;
      pKo->Pos_z = pP->Workm.t[2];
      pKo->Cdir_y = pEm->Cdir_y + 128 - Rnd();
      pKo->Type = 2;
      pEm->Timer0 = 120;
      pEm->Neck_flg |= NECK_NO_YAW;
    case 1:
      if (pEm->Timer0 == 100 && G.Enemy_num < 5) {
        pKo = Set_enemy_work(39);
        pP = &pEm->pSin_parts_ptr[4];
        pKo->Pos_x = pP->Workm.t[0];
        pKo->Pos_y = pEm->Pos_y;
        pKo->Pos_z = pP->Workm.t[2];
        pKo->Cdir_y = pEm->Cdir_y - Rnd() + 2176;
        pKo->Type = 2;
      }
      if (pEm->Timer0 == 90 && G.Enemy_num < 5 && (Rnd() & 1)) {
        pKo = Set_enemy_work(39);
        pP = &pEm->pSin_parts_ptr[4];
        pKo->Pos_x = pP->Workm.t[0];
        pKo->Pos_y = pEm->Pos_y;
        pKo->Pos_z = pP->Workm.t[2];
        pKo->Cdir_y = pEm->Cdir_y - Rnd() + 1152;
        pKo->Type = 2;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        pEm->Hokan_flg = 63;
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
      }
      if (pEm->Timer0 < 60 && !(pEm->Timer0 & 0xf)) {
        PARTS_W *pP = pEm->pSin_parts_ptr;

        Sv.vx = 128 - Rnd();
        Sv.vy = 0;
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x15, 0x1000), pEm->Cdir_y, &pP[4].Workm, &Sv);
      }
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
        EM28_FP(pEm)->Ko_timer = Rnd() + 300;
        if (G.Enemy_num < 4) {
          EM28_FP(pEm)->Ko_timer >>= 1;
        }
        if (pEm->L_pl < 4000 && !G.Player.Damage_cnt) {
          SET_ROUTINE(pEm, RT_MOVE, EM28_MV_ATTACK, 0, 0);
        }
      }
      break;
    case 2:
      break;
  }
}

void Em28_mv07_br(ENEMY_WORK *pEm) {
}

void Em28_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_STAGGER, 0, 63, 0);
      pEm->Routine_2 = 1;
      EM28_FP(pEm)->Kudure_t = (Rnd() >> 1) + 120;
      pEm->Neck_flg &= ~NECK_NO_YAW;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em28_mv08_br(ENEMY_WORK *pEm) {
}

void Em28_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  PARTS_W *pP;

  short Em28_mv08_hen[32] = {5,  14,  26,  37,  44,  48,  50,  48,  45,  40,  33,  26,  19,  14,  7,   0,
                             -5, -10, -15, -19, -23, -26, -28, -30, -29, -27, -23, -19, -16, -11, -6, -1};

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_BIRTH_PULSE, 0, 7, 0);
      pEm->Timer0 = 0;
      pEm->Timer1 = 1;
      pP = pEm->pSin_parts_ptr;

      pP[4].Size_x = 512;
      pEm->Timer3 = (Rnd() & 7) + 7;
      pEm->Timer2 = 5;
      pP_ptr = &pEm->pSin_parts_ptr[13];
      pP_ptr[0].Be_flg |= PARTS_HIDE;
      pP_ptr[1].Be_flg |= PARTS_HIDE;
      pP_ptr[2].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[4].Be_flg |= PARTS_HIDE;
      if (pEm->Sce_free0 & EM28_CUE_BIRTH) {
        pEm->Routine_2 = 1;
      }
      pEm->pSin_parts_ptr[2].Poly_rgb = 0x608060;
      pEm->pSin_parts_ptr[4].Poly_rgb = 0x608060;
      pP_ptr = &pEm->pSin_parts_ptr[9];
      pP_ptr[0].Poly_rgb = 0x608060;
      pP_ptr[1].Poly_rgb = 0x608060;
      pP_ptr[2].Poly_rgb = 0x608060;
      pP_ptr[3].Poly_rgb = 0x608060;
      pP_ptr = &pEm->pSin_parts_ptr[13];
      pP_ptr[0].Poly_rgb = 0x608060;
      pP_ptr[1].Poly_rgb = 0x608060;
      pP_ptr[2].Poly_rgb = 0x608060;
      pP_ptr = &pEm->pSin_parts_ptr[16];
      pP_ptr[0].Poly_rgb = 0x608060;
      pP_ptr[1].Poly_rgb = 0x608060;
      break;
    case 1:
      if (pEm->Timer3-- == 0) {
        pEm->Routine_2 = 2;
        Snd_se_enem(EM28_SE_BIRTH_PULSE, pEm);
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
      }
      break;
    case 2:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        pEm->Routine_2 = 1;
        pEm->Timer3 = (Rnd() & 7) + 7;
        if (pEm->Timer2-- == 0) {
          pEm->Routine_2 = 3;
          pEm->Timer3 = 120;
          pEm->Timer2 = 0;
          Em28_me_tate_d = 0;
          Em28_me_yoko_d = 0;
          Snd_se_enem(9, pEm);
        }
      }
      break;
    case 3:
      pEm->Timer0++;
      pEm->Hokan_flg = 48;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (pEm->Timer3-- == 0) {
        pEm->Routine_2 = 4;
        SET_MOTION(pEm, EM28_MOT_BIRTH_RISE, 0, 63, 0);
      }
      break;
    case 4:
      pEm->Timer0++;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(64));
      if (pEm->Timer0 & 0x10) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
      }
      break;
    case 5:
      {
        PARTS_W *pP = pEm->pSin_parts_ptr;

        pP[1].pSa_dat_head->Ent[0].Rate = 0;
      }
      SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
      pEm->Type &= ~TYPE_SCE;
      pP_ptr = &pEm->pSin_parts_ptr[16];
      pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[3].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[4].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[5].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[6].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      Em28_me_tate_d = 0;
      Em28_me_yoko_d = 0;
  }
  pEm->Timer1 *= -1;
  if (pEm->Timer0 >= 2 && pEm->Timer0 < 15) {
    PARTS_W *pP = pEm->pSin_parts_ptr;

    Sv.vx = 1012 - Rnd() * 4;
    Sv.vy = -200;
    Sv.vz = 512 - Rnd() * 4;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x17d0), Rnd() << 4, &pP[1].Workm, &Sv);
    Sv.vx = 1012 - Rnd() * 4;
    Sv.vy = -200;
    Sv.vz = 512 - Rnd() * 4;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x10, Rnd() * 8 + 0x17d0), Rnd() << 4, &pP[1].Workm, &Sv);
  }
  if (pEm->Timer0 > 1 && !(EM28_FP(pEm)->Etc_flg & EM28_ETC_CORE_FORMED)) {
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head->Ent[0].Rate -= Em28_mv08_hen[pEm->Timer2] * 3;
    pEm->Timer2 = (pEm->Timer2 + 1) & 0x1f;
    if (pP_ptr->pSa_dat_head->Ent[0].Rate < 0) {
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
      EM28_FP(pEm)->Etc_flg |= (EM28_ETC_CORE_FORMED | EM28_ETC_BREATHE);
    }
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    if (!(pEm->Timer2 & 1)) {
      Sv.vx = 1012 - Rnd() * 4;
      Sv.vy = -200;
      Sv.vz = 512 - Rnd() * 4;
      Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) * 8 + 8, Rnd() * 8 + 0xc18), Rnd() << 4, &pP_ptr->Workm, &Sv);
    }
  }
  if (pEm->Timer0 > 230) {
    pP_ptr = &pEm->pSin_parts_ptr[4];
    if (pP_ptr->Size_x < 0x1000) {
      pP_ptr->Size_x += (pEm->Timer0 & 1) * 100 - 10;
      if (pEm->Timer2 < 5) {
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
      }
      pP_ptr = &pEm->pSin_parts_ptr[2];
      if ((pP_ptr->Poly_rgb & 0xff) != 128) {
        pP_ptr->Poly_rgb += 0x10001;
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->Poly_rgb += 0x10001;
      }
    } else {
      pP_ptr->Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
    }
  }
  if (pEm->Timer0 > 160) {
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr[2].Be_flg &= ~PARTS_HIDE;
    if (pP_ptr->Size_x < 0x1000) {
      pP_ptr->Size_x += 10 + (pEm->Timer0 & 1) * 70;
      pP_ptr[1].Size_x += 10 + (pEm->Timer0 & 1) * 70;
      Sv.vx = 64 - (Rnd() & 0x7f);
      Sv.vy = 64;
      Sv.vz = 64 - (Rnd() & 0x7f);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 4 + 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv);
      Sv.vy = -64;
      Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) * 8 + 8, Rnd() * 4 + 0xc18), Rnd() << 4, &pP_ptr->Workm, &Sv);
    } else {
      pP_ptr->Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      if (!(pEm->Timer0 & 7)) {
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
        Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) * 8 + 8, Rnd() * 4 + 0xc18), Rnd() << 4, &pP_ptr->Workm, &Sv);
      }
    }
  }
  if (pEm->Timer0 > 100) {
    pP_ptr = &pEm->pSin_parts_ptr[9];
    if (pP_ptr->Size_y < 0x1000) {
      pP_ptr[0].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[1].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[2].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[3].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
    } else {
      pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[3].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      if ((pP_ptr->Poly_rgb & 0xff) != 128) {
        pP_ptr[0].Poly_rgb += 0x10001;
        pP_ptr[1].Poly_rgb += 0x10001;
        pP_ptr[2].Poly_rgb += 0x10001;
        pP_ptr[3].Poly_rgb += 0x10001;
      }
    }
    if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
      Sv.vx = 64 - (Rnd() & 0x7f);
      Sv.vy = 64 - (Rnd() & 0x7f);
      Sv.vz = 64 - (Rnd() & 0x7f);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x830), Rnd() << 4, &pP_ptr->Workm, &Sv);
    }
  }
  if (pEm->Timer0 > 60) {
    pP_ptr = &pEm->pSin_parts_ptr[13];
    pP_ptr->Be_flg &= ~PARTS_HIDE;
    pP_ptr[1].Be_flg &= ~PARTS_HIDE;
    pP_ptr[2].Be_flg &= ~PARTS_HIDE;
    if (pP_ptr->Size_y < 0x1000) {
      pP_ptr->Size_y += 20 + (pEm->Timer0 & 1) * 80;
      pP_ptr[1].Size_y += 20 + (pEm->Timer0 & 1) * 80;
      pP_ptr[2].Size_y += 20 + (pEm->Timer0 & 1) * 80;
      if (pEm->Timer0 & 1) {
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
      }
    } else {
      pP_ptr->Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      if ((pP_ptr->Poly_rgb & 0xff) != 128) {
        pP_ptr->Poly_rgb += 0x10001;
        pP_ptr[1].Poly_rgb += 0x10001;
        pP_ptr[2].Poly_rgb += 0x10001;
      }
    }
    if (pEm->Timer2 < 15) {
      Sv.vx = 64 - (Rnd() & 0x7f);
      Sv.vy = 64 - (Rnd() & 0x7f);
      Sv.vz = 64 - (Rnd() & 0x7f);
    }
  }
  if (pEm->Timer0 > 1) {
    pP_ptr = &pEm->pSin_parts_ptr[16];
    if (pP_ptr->Size_y < 0x1000 && !(EM28_FP(pEm)->Etc_flg & EM28_ETC_P16_GROWN_Y)) {
      pP_ptr[0].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[1].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
      Sv.vx = 64 - (Rnd() & 0x7f);
      Sv.vy = 64 - (Rnd() & 0x7f);
      Sv.vz = 64 - (Rnd() & 0x7f);
      Esp_call(ESP_BIT(ESP_BLOOD, (Rnd() & 1) * 8 + 8, Rnd() * 8 + 0xc18), Rnd() << 4, &pP_ptr->Workm, &Sv);
    } else {
      pP_ptr[0].Size_y = 0x1000;
      pP_ptr[1].Size_y = 0x1000;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_P16_GROWN_Y;
      if (pEm->Timer0 > 200 && (pP_ptr->Poly_rgb & 0xff) != 128) {
        pP_ptr[0].Poly_rgb += 0x10001;
        pP_ptr[1].Poly_rgb += 0x10001;
      }
    }
    if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
      Sv.vx = 64 - (Rnd() & 0x7f);
      Sv.vy = 64 - (Rnd() & 0x7f);
      Sv.vz = 64 - (Rnd() & 0x7f);
    }
    if (pP_ptr->Size_x < 0x1000 && !(EM28_FP(pEm)->Etc_flg & EM28_ETC_P16_GROWN_XZ)) {
      pP_ptr[0].Size_x += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[1].Size_x += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[0].Size_z += Em28_mv08_hen[pEm->Timer2] * 3;
      pP_ptr[1].Size_z += Em28_mv08_hen[pEm->Timer2] * 3;
    } else {
      pP_ptr[0].Size_x = 0x1000;
      pP_ptr[1].Size_x = 0x1000;
      pP_ptr[0].Size_z = 0x1000;
      pP_ptr[1].Size_z = 0x1000;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_P16_GROWN_XZ;
      pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
    }
    if (pEm->Timer0 > 1) {
      pP_ptr = &pEm->pSin_parts_ptr[18];
      if (pP_ptr->Size_y < 0x1000 && !(EM28_FP(pEm)->Etc_flg & EM28_ETC_P18_GROWN_Y)) {
        pP_ptr[0].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
        pP_ptr[1].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
        pP_ptr[2].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
        pP_ptr[3].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
        pP_ptr[4].Size_y += Em28_mv08_hen[pEm->Timer2] * 3;
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
      } else {
        pP_ptr[0].Size_y = 0x1000;
        pP_ptr[1].Size_y = 0x1000;
        pP_ptr[2].Size_y = 0x1000;
        pP_ptr[3].Size_y = 0x1000;
        pP_ptr[4].Size_y = 0x1000;
        pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[3].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[4].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        EM28_FP(pEm)->Etc_flg |= EM28_ETC_P18_GROWN_Y;
      }
      if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
      }
      if (pP_ptr->Size_x < 0x1000 && !(EM28_FP(pEm)->Etc_flg & EM28_ETC_P18_GROWN_XZ)) {
        pP_ptr[0].Size_x += 10 + (pEm->Timer0 & 1) * 20;
        pP_ptr[1].Size_x += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[2].Size_x += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[3].Size_x += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[4].Size_x += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[0].Size_z += 10 + (pEm->Timer0 & 1) * 20;
        pP_ptr[1].Size_z += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[2].Size_z += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[3].Size_z += 10 + (pEm->Timer0 & 1) * 10;
        pP_ptr[4].Size_z += 10 + (pEm->Timer0 & 1) * 10;
      } else {
        pP_ptr[0].Size_x = 0x1000;
        pP_ptr[1].Size_x = 0x1000;
        pP_ptr[2].Size_x = 0x1000;
        pP_ptr[3].Size_x = 0x1000;
        pP_ptr[4].Size_x = 0x1000;
        pP_ptr[0].Size_z = 0x1000;
        pP_ptr[1].Size_z = 0x1000;
        pP_ptr[2].Size_z = 0x1000;
        pP_ptr[3].Size_z = 0x1000;
        pP_ptr[4].Size_z = 0x1000;
        EM28_FP(pEm)->Etc_flg |= EM28_ETC_P18_GROWN_XZ;
        pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[3].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[4].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
      }
    }
  }
}

void Em28_mv09_br(ENEMY_WORK *pEm) {
  short Dir1;
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;
  short ck;
  short ck2;

  LL = pEm->L_pl;
  ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1524);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 824);
  ck2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024);
  if (ck2) {
    EM28_FP(pEm)->Re_timer += 2;
  }
  if (ck && LL < 5000 && EM28_FP(pEm)->Re_timer > 90) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_TURN, 0, 0);
  }
  if (!Dir1 && LL < 3500 && !G.Player.Damage_cnt && !EM28_FP(pEm)->At_timer && pEm->Timer0 < 30) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_ATTACK, 0, 0);
  }
  if (LL > 3500) {
    SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
  }
}

void Em28_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_WALK, 0, 63, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pEm->Timer0 = (Rnd() & 0x1f) + 130;
      pEm->Spd_x = 10;
      pEm->Spd_z = 0;
    case 1:
      if (pEm->Spd_x >= 16) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
      }
      if (pEm->Spd_x >= 11) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
      }
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(64));
      Add_speedXZ(pEm, 2048);
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
      }
      break;
  }
}

void Em28_firedm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[16].Workm, 0);
}

void Em28_ryudm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[16].Workm, 0);
}

void Em28_bomdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 5096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[16].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 3096), pEm->Cdir_y, &pP_ptr[13].Workm, 0);
}

void Em28_rocketdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 13096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 15960), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 13096), pEm->Cdir_y, &pP_ptr[16].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 10096), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 10096), pEm->Cdir_y, &pP_ptr[9].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 10096), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[13].Workm, 0);
  pP_ptr = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr[9].Workm, 0);
}

void Em28_spdm(ENEMY_WORK *pEm, uchar Flg) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  PARTS_W *pP;
  PARTS_W *pP2;

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = -872 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 6096), pEm->Cdir_y, &pP_ptr[0].Workm, &Sv);
  pP = pEm->pSin_parts_ptr;

  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 6096), pEm->Cdir_y, &pP[0].Workm, &Sv);
  pP2 = pEm->pSin_parts_ptr;

  Sv.vx = 128 - Rnd();
  Sv.vy = -872 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 7096), pEm->Cdir_y, &pP2[1].Workm, &Sv);
  {
    PARTS_W *pP = pEm->pSin_parts_ptr;

    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 7096), pEm->Cdir_y, &pP[1].Workm, &Sv);
  }
  {
    PARTS_W *pP = pEm->pSin_parts_ptr;

    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP[9].Workm, &Sv);
  }
  {
    PARTS_W *pP = pEm->pSin_parts_ptr;

    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP[5].Workm, &Sv);
  }
  {
    PARTS_W *pP = pEm->pSin_parts_ptr;

    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 8 + 5096), pEm->Cdir_y, &pP[3].Workm, &Sv);
  }
  if (Flg) {
    {
      PARTS_W *pP = pEm->pSin_parts_ptr;

      Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP[2].Workm, 0);
    }
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
  }
}

void Em28_mgdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  SVECTOR Sv2;
  MATRIX M;
  short Dir;

  switch (EM28_FP(pEm)->Mg_rout0) {
    case 0:
      break;
    case 1:
      EM28_FP(pEm)->Mg_rout0 = 2;
      EM28_FP(pEm)->Mg_timer0 = 0;
      EM28_FP(pEm)->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    case 2:
      Sv0.vx = 0;
      Sv0.vy = Dir = EM28_FP(pEm)->Mg_dir;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = -(EM28_FP(pEm)->Mg_timer0 * 200) - 200;
      Sv0.vy = 200;
      ApplyMatrixSV(&M, &Sv0, &Sv1);
      Sv0.vx = -200;
      Sv0.vy = 0;
      Sv0.vz = 0;
      ApplyMatrixSV(&M, &Sv0, &Sv2);
      pP_ptr = pEm->pSin_parts_ptr;
      Sv0.vx = pEm->Pos_x + Sv1.vx;
      Sv0.vy = pP_ptr->Workm.t[1];
      Sv0.vz = pEm->Pos_z + Sv1.vz;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x9, 4224 - EM28_FP(pEm)->Mg_timer0 * 160 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM28_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 9 - (Rnd() & 1), 4224 - EM28_FP(pEm)->Mg_timer0 * 160 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM28_FP(pEm)->Mg_timer0 == 1) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0xa, 0x1000), Dir + 2048, &GsIDMATRIX, &Sv0);
      }
      EM28_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 1);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 1);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x9, 4224 - EM28_FP(pEm)->Mg_timer0 * 160 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM28_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 3 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 3 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 9 - (Rnd() & 1), 4224 - EM28_FP(pEm)->Mg_timer0 * 160 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM28_FP(pEm)->Mg_timer0++ > 12) {
        EM28_FP(pEm)->Mg_rout0 = 0;
      }
      break;
  }
}

void Em28_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  MATRIX M;

  if (!pEm->Routine_2) {
    Em28_me_tate_d = 3 - Rnd() % 6;
    Em28_me_yoko_d = 15 - Rnd() % 30;
    if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
      PARTS_W *pP_ptr;
      short Dir;

      pP_ptr = &pEm->pSin_parts_ptr[1];
      Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
      Sv.vx = 0;
      Sv.vy = Dir;
      Sv.vz = 128 - Rnd();
      RotMatrix(&Sv, &M);
      Sv.vx = 800;
      Sv.vy = 0;
      if (!pEm->Damage_no) {
        Sv.vx = 500;
        Sv.vy = 200;
      }
      ApplyMatrixSV(&M, &Sv, &Sv);
      Sv.vx += pP_ptr->Workm.t[0];
      Sv.vy += pP_ptr->Workm.t[1];
      Sv.vz += pP_ptr->Workm.t[2];
      Esp_call(ESP_BIT(ESP_BLOOD, 0x9, Rnd() * 8 + 0x1fa0), Dir, &GsIDMATRIX, &Sv);
      if (Em28_Dm_cnt[pEm->Routine_1 - 1][0] > 3) {
        Sv.vy += 64 - (Rnd() & 0x3f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x1fa0), Dir, &GsIDMATRIX, &Sv);
      }
      if (!(Rnd() & 3)) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x10, 0x17d0), Dir, &GsIDMATRIX, &Sv);
        Esp_call(ESP_BIT(ESP_G_BLOOD, 0x8, 0x17d0), Dir + 512 - (Rnd() << 2), &GsIDMATRIX, &Sv);
      }
    }
    if (EM28_FP(pEm)->Ude_life) {
      short Ck;

      EM28_FP(pEm)->Ude_life -= Em28_Dm_cnt[pEm->Routine_1 - 1][1];
      if (EM28_FP(pEm)->Ude_life <= 0) {
        EM28_FP(pEm)->Ude_life = 1;
      }
      pEm->Cdir_y -= 574;
      Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 450);
      pEm->Cdir_y += 574;
      if (!Ck && EM28_FP(pEm)->Ude_life == 1) {
        EM28_FP(pEm)->Ude_life = 0;
      }
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
      Em28_bomdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
      Em28_rocketdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
      Em28_firedm(pEm);
    }
    if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
      Em28_ryudm(pEm);
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em28_spdm(pEm, 1);
    }
    if (pEm->Routine_1 == ITEM_FLAMETHROWER && !EM28_FP(pEm)->Fire_c) {
      Em28_firedm(pEm);
      EM28_FP(pEm)->Fire_c = 45;
    }
    if (pEm->Routine_1 >= ITEM_MAGNUM && pEm->Routine_1 <= ITEM_CUSTOM_MAGNUM && !EM28_FP(pEm)->Mg_rout0) {
      EM28_FP(pEm)->Mg_rout0 = 1;
    }
    EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_TURNING;
    if (EM28_FP(pEm)->Dm_cnt) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      if (pEm->Routine_0 != RT_DAMAGE) {
        Em28_Move(pEm, Kan, Seq);
        return;
      }
      if (EM28_FP(pEm)->Etc_flg & EM28_ETC_FLINCH && !EM28_FP(pEm)->Ude_life) {
        EM28_FP(pEm)->Ude_life = 1;
      }
    }
  }
  if (!EM28_FP(pEm)->Ude_life) {
    Em28_dm00(pEm, Kan, Seq);
    return;
  }
  Em28_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em28_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  EM28_FP(pEm)->Dm_cnt |= 0x52;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM28_MOT_COLLAPSE, 0, 31, 0);
      pEm->Routine_2 = 1;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_ARM_CUT;
      pEm->pSin_parts_ptr[9].Be_flg |= PARTS_DETACH;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_ARM_STAGGER;
    case 1:
      if (pEm->Move_cnt == 35) {
        Rumble_set(8, 150, 0);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        pEm->Routine_2 = 2;
        pP_ptr[10].Be_flg |= PARTS_NOROT;
        pP_ptr[11].Be_flg |= PARTS_NOROT;
        pP_ptr[12].Be_flg |= PARTS_NOROT;
        SET_MOTION(pEm, EM28_MOT_DOWN_WRITHE, 0, 31, 0);
        pEm->Timer0 = 180;
        pEm->Timer3 = 0;
      }
      Add_speedXZ(pEm, 0);
      pP_ptr = pEm->pSin_parts_ptr;
      MulMatrix0(&pP_ptr[1].Workm, (MATRIX *)pP_ptr[9].M, &pP_ptr[9].Workm);
      break;
    case 2:
      if (--pEm->Timer3 == -1) {
        pEm->Timer3 = (Rnd() & 1) + 1;
        pEm->Timer1 = 32 - (Rnd() & 63);
        pEm->Spd_x = 16 - (Rnd() & 31);
        pEm->Spd_z = 16 - (Rnd() & 31);
      }
      pEm->Cdir_y += pEm->Timer1;
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
        pEm->pSin_parts_ptr[9].Timer0 = 255;
      }
      if ((pEm->Timer0 & 3) == 0) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        PARTS_W *pP9 = &pP_ptr[9];

        Sv.vx = pP9->Pos_x - (short)((Rnd() & 127) - 64);
        Sv.vy = pP9->Pos_y - (short)((Rnd() & 127) - 64);
        Sv.vz = pP9->Pos_z - (short)((Rnd() & 127) - 64);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x9, Rnd() * 8 + 4096U), pEm->Cdir_y - 1024, &pP_ptr[1].Workm, &Sv);
      }
      break;
    case 3:
      SET_MOTION(pEm, EM28_MOT_DOWN_HEAVE, 0, 31, 0);
      pEm->Routine_2 = 4;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Routine_2 = 5;
        SET_MOTION(pEm, EM28_MOT_GET_UP, 0, 31, 0);
      }
      break;
    case 5:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        EM28_FP(pEm)->Ude_life = 6;
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
        EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_ARM_STAGGER;
      }
  }
  if ((pEm->Move_cnt & 15) == 0) {
    Em28_me_tate_d = 3 - Rnd() % 6;
    Em28_me_yoko_d = 15 - Rnd() % 30;
  }
}

void Em28_ude(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  VECTOR *pPos;
  PARTS_W *pO;
  SVECTOR Sv;
  ulong i;
  PARTS_W *pQ;

  if (EM28_FP(pEm)->Etc_flg & EM28_ETC_ARM_CUT) {
    pP_ptr->Be_flg |= PARTS_DETACH;
    EM28_FP(pEm)->Etc_flg |= EM28_ETC_ARM_LOST;
    EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_ARM_CUT;
    EM28_PFP(pP_ptr)->R0 = 0;
  }
  if (!(EM28_FP(pEm)->Etc_flg & EM28_ETC_ARM_LOST)) {
    return;
  }
  pO = &pEm->pSin_parts_ptr[1];
  pPos = (VECTOR *)pP_ptr->Workm.t;
  switch (EM28_PFP(pP_ptr)->R0) {
    case 0:
      EM28_PFP(pP_ptr)->R0 = 1;
      pP_ptr->Timer0 = 100;
      pP_ptr->Timer2 = 4;
      pP_ptr->Timer1 = 0;
      Sv.vx = pP_ptr->Pos_x - ((ulong)(Rnd() & 0x7f) - 64);
      Sv.vy = pP_ptr->Pos_y - ((ulong)(Rnd() & 0x7f) - 64);
      Sv.vz = pP_ptr->Pos_z - ((ulong)(Rnd() & 0x7f) - 64);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x9, 0x1f40), pEm->Cdir_y - 1024, &pO->Workm, &Sv);
    case 1:
      pP_ptr->Timer1++;
      if (pP_ptr->Timer1 < 90 && !(pP_ptr->Timer1 & 3)) {
        Sv.vx = pP_ptr->Pos_x - ((ulong)(Rnd() & 0x7f) - 64);
        Sv.vy = pP_ptr->Pos_y - ((ulong)(Rnd() & 0x7f) - 64);
        Sv.vz = pP_ptr->Pos_z - ((ulong)(Rnd() & 0x7f) - 64);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x1000), pEm->Cdir_y - 1024, &pO->Workm, &Sv);
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x1000), 0, &pP_ptr->Workm, &Sv);
      }
      pP_ptr->Timer0 += 30;
      pPos->vy += pP_ptr->Timer0;
      if (pPos->vy > pEm->Ground - 200) {
        pPos->vy = pEm->Ground - 200;
        pP_ptr->Timer2--;
        pP_ptr->Timer0 = (short)(pP_ptr->Timer0 * -1) >> 1;
        Sv.vx = 64 - (Rnd() & 0x7f);
        Sv.vy = 64 - (Rnd() & 0x7f);
        Sv.vz = 64 - (Rnd() & 0x7f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0x1000), 0, &pP_ptr->Workm, &Sv);
        if (!pP_ptr->Timer2) {
          EM28_PFP(pP_ptr)->R0 = 2;
        }
      }
      break;
    case 2:
      EM28_PFP(pP_ptr)->R0 = 3;
      for (i = 4; i != 0; i--) {
        pO = &pP_ptr[i] - 1;
        pO->Be_flg |= PARTS_WSCALE;
        pO->Size_x = 0x1000;
        pO->Size_y = 0x1000;
        pO->Size_z = 0x1000;
      }
      pP_ptr->Timer0 = 0;
    case 3:
      pP_ptr->Timer0++;
      pPos->vy += 2;
      for (i = 4; i != 0; i--) {
        pO = &pP_ptr[i] - 1;
        pO->Be_flg |= PARTS_WSCALE;
        pO->Size_x += 20;
        pO->Size_y -= 40;
        pO->Size_z += 20;
        pO->Poly_rgb -= 0x10001;
      }
      if (!(pP_ptr->Timer0 & 1)) {
        Sv.vx = 128 - Rnd();
        Sv.vy = 128 - Rnd();
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 4 + 0x448), 0, &pP_ptr[(Rnd() & 1) + 1].Workm, &Sv);
      }
      if (pP_ptr->Size_y < 40) {
        EM28_PFP(pP_ptr)->R0 = 4;
      }
      break;
    case 4:
      for (i = 4; i != 0; i--) {
        pO = &pP_ptr[i] - 1;
        Late_set((MODEL_WORK *)&pO->Attribute, 1);
        pO->Attribute |= 2;
        pO->Poly_rgb -= 0x2000;
      }
      EM28_PFP(pP_ptr)->R0 = 5;
    case 5:
      if ((uchar)pP_ptr->Poly_rgb) {
        for (i = 4; i != 0; i--) {
          pO = &pP_ptr[i] - 1;
          pO->Poly_rgb -= 0x10001;
        }
      }
      if (pP_ptr->Poly_rgb & 0xff00) {
        for (i = 4; i != 0; i--) {
          pO = &pP_ptr[i] - 1;
          pO->Poly_rgb -= 0x100;
        }
        break;
      }
      EM28_PFP(pP_ptr)->R0 = 6;
      break;
    case 6:
      for (i = 4; i != 0; i--) {
        pO = &pP_ptr[i] - 1;
        pO->Attribute &= ~2;
        pO->Be_flg &= ~PARTS_WSCALE;
        pO->Be_flg |= PARTS_SCALE;
        pO->Be_flg &= ~PARTS_DETACH;
        pO->Be_flg &= ~PARTS_NOROT;
        if (i != 1) {
          pO->Be_flg |= PARTS_OYA_SCALE;
        }
        pO->Poly_rgb = 0x508050;
        pO->Size_x = 0x1000;
        pO->Size_y = 0;
        pO->Size_z = 0x1000;
      }
      EM28_PFP(pP_ptr)->R0 = 7;
      pP_ptr->Timer0 = 0;
    case 7:
      if (pP_ptr->Timer0 == 255) {
        EM28_PFP(pP_ptr)->R0 = 8;
        pP_ptr->Timer2 = 4;
        pP_ptr->Timer0 = 0;
        pP_ptr->Timer1 = 1;
        pP_ptr->Timer3 = 0;
      }
      break;
    case 8:
      pP_ptr->Timer0++;
      if (!(pP_ptr->Timer0 & 3)) {
        Sv.vx = 128 - Rnd();
        Sv.vy = 128 - Rnd();
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, Rnd() * 8 + 0xc18), pEm->Cdir_y - 1024, &pP_ptr->Workm, &Sv);
        Sv.vx = 128 - Rnd();
        Sv.vy = 128 - Rnd();
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x11, Rnd() * 8 + 0x830), pEm->Cdir_y - 1024, &pP_ptr->Workm, &Sv);
      }
      if (pP_ptr->Timer0 > 60 && (uchar)pP_ptr->Poly_rgb != 128) {
        PARTS_W *pQ = pP_ptr;

        for (i = 4; i != 0; i--) {
          pQ->Poly_rgb += 0x80008;
          pQ++;
        }
      }
      pQ = &pP_ptr[pP_ptr->Timer2];
      pO = pQ - 1;

      pO->Size_y += 240 + pP_ptr->Timer1 * 120;
      pP_ptr->Timer1 *= -1;
      if (pO->Size_y > 0x1000) {
        pO->Size_y = 0x1000;
        pQ[-1].Be_flg &= ~PARTS_SCALE;
        pO[1].Be_flg &= ~PARTS_OYA_SCALE;
        pP_ptr->Timer2--;
        pEm->Timer3 = 0;
        if (!pP_ptr->Timer2) {
          EM28_PFP(pP_ptr)->R0 = 9;
        }
      }
      break;
    case 9:
      break;
  }
}

void Em28_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  MATRIX M;
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  EM28_FP(pEm)->Dm_cnt |= 0x82;
  switch (pEm->Routine_2) {
    case 0:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM28_MOT_FLINCH, 0, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pEm->Cdir_y += pP_ptr->Cdir_y;
      pP_ptr->Cdir_y = 0;
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_FLINCH;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr[0].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pP_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_FLINCH;
      }
      Add_speedXZ(pEm, 0);
  }
  if (!(pEm->Move_cnt & 0xf)) {
    Em28_me_tate_d = 3 - Rnd() % 6;
    Em28_me_yoko_d = 15 - Rnd() % 30;
  }
}

void Em28_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;

  EM28_FP(pEm)->Dm_cnt |= 0x82;
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM28_MOT_FLINCH, 0, 7, 0);
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pP_ptr = pEm->pSin_parts_ptr;
      pEm->Cdir_y += pP_ptr->Cdir_y;
      pP_ptr->Cdir_y = 0;
      if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em28_ryudm(pEm);
      }
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_FLINCH;
    case 1:
      if (pEm->Routine_1 == ITEM_SPARKSHOT && !(pEm->Move_cnt & 3)) {
        Em28_spdm(pEm, 0);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, EM28_MOT_STAGGER, 0, 63, 0);
        pEm->Routine_2 = 2;
        pEm->Neck_flg &= ~NECK_NO_YAW;
        pP_ptr = &pEm->pSin_parts_ptr[9];
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 6096), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[13];
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 8096), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 4096), pEm->Cdir_y, &pP_ptr->Workm, 0);
        if (pEm->Routine_1 == ITEM_SPARKSHOT) {
          Em28_spdm(pEm, 1);
        }
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(64))) {
        SET_ROUTINE(pEm, RT_MOVE, EM28_MV_WALK, 0, 0);
        EM28_FP(pEm)->Dm_cnt &= 0x7f;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
  if (!(pEm->Move_cnt & 3)) {
    Em28_me_tate_d = 3 - Rnd() % 6;
    Em28_me_yoko_d = 15 - Rnd() % 30;
  }
}

void Em28_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (EM28_FP(pEm)->Etc_flg & EM28_ETC_TURNING) {
    *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
    pEm->Life = 0;
    Em28_Move(pEm, Kan, Seq);
  } else {
    Em28_die00(pEm, Kan, Seq);
  }
}

void Em28_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ENEMY_WORK *pE;
  short n;
  PARTS_W *pP_ptr;
  ulong i;
  ulong j;
  SVECTOR Sv;
  KAGE_WORK *pKage;
  short Em28_die00_hen[8] = {31, 40, 22, -20, -30, 10, 22, 0};

  pKage = pEm->pKage_work;
  switch (pEm->Routine_2) {
    case 0:
      Em_dead_flg_on(pEm);
      SET_MOTION(pEm, EM28_MOT_DIE_FALL_FORWARD, 0, 63, 0);
      if (EM28_FP(pEm)->Etc_flg & EM28_ETC_ARM_STAGGER) {
        pEm->Move_cnt = 50;
        Spd_get(pEm, Kan, Seq, 0);
      }
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Timer3 = 0;
      if (EM28_FP(pEm)->Etc_flg & EM28_ETC_ARM_LOST) {
        EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_ARM_LOST;
        pEm->Timer3 = 1;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        Em28_bomdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em28_rocketdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
        Em28_firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em28_ryudm(pEm);
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em28_spdm(pEm, 1);
      }
      if ((pEm->Routine_1 == ITEM_MAGNUM || pEm->Routine_1 == ITEM_CUSTOM_MAGNUM) && !EM28_FP(pEm)->Mg_rout0) {
        EM28_FP(pEm)->Mg_rout0 = 1;
      }
      if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
        Em28_firedm(pEm);
      }
      EM28_FP(pEm)->Etc_flg |= EM28_ETC_DYING;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(64))) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, EM28_MOT_LIE_TWITCH, 0, 63, 0);
        pEm->Timer0 = 0;
        pEm->Timer2 = (Rnd() & 0x1f) + 8;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 23;
        j = 0;
        do {
          if (!pEm->Timer3 || !(j >= 9 && j <= 12)) {
            pP_ptr->Be_flg |= PARTS_WSCALE;
            pP_ptr->Size_x = 0x1000;
            pP_ptr->Size_y = 0x1000;
            pP_ptr->Size_z = 0x1000;
          }
          j++;
          pP_ptr++;
        } while (--i);
        pEm->pSin_parts_ptr[1].Be_flg &= ~PARTS_WSCALE;
        pEm->Timer3 = -1;
        Snd_se_enem(EM28_SE_DIE, pEm);
      }
      Add_speedXZ(pEm, 0);
      if (!(pEm->Move_cnt & 15)) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
      }
      if (pEm->Move_cnt == 49) {
        Rumble_set(8, 150, 5);
      }
      break;
    case 2:
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(64));
      if (pEm->Atd[0].At_w > 300) {
        pEm->Atd[0].At_w -= 6;
        pEm->Atd[0].At_d -= 6;
        pEm->Atd[0].W -= 6;
        pEm->Atd[0].D -= 6;
        pEm->Atd[1].At_w -= 3;
        pEm->Atd[1].At_d -= 3;
        pEm->Atd[1].W -= 3;
        pEm->Atd[1].D -= 3;
        pEm->Atd[2].At_w -= 3;
        pEm->Atd[2].At_d -= 3;
        pEm->Atd[2].W -= 3;
        pEm->Atd[2].D -= 3;
      }
      if (pEm->Timer0 == 60) {
        SET_MOTION(pEm, EM28_MOT_LIE_TWITCH_SLOW, 0, 63, 0);
      }
      if (pEm->Timer0 == 120) {
        SET_MOTION(pEm, EM28_MOT_LIE_TWITCH_SLOWER, 0, 63, 0);
      }
      pP_ptr = pEm->pSin_parts_ptr;
      if (pP_ptr->Size_y > 20) {
        for (i = 23; i != 0; i--) {
          if (pP_ptr->Size_y > 20) {
            pP_ptr->Size_y -= 7;
            pP_ptr->Size_x -= 4;
            pP_ptr->Size_z -= 4;
          }
          pP_ptr++;
        }
      }
      pP_ptr = &pEm->pSin_parts_ptr[1];
      pP_ptr->pSa_dat_head->Ent[1].Rate += 10;
      if (!pEm->Timer2) {
        pEm->Timer3 = 0;
        pEm->Timer2 = (Rnd() & 0x1f) + 12;
      } else {
        pEm->Timer2--;
      }
      if ((uchar)pEm->Timer3 != 255) {
        pP_ptr->pSa_dat_head->Ent[1].Rate -= Em28_die00_hen[pEm->Timer3] * 2;
        if (++pEm->Timer3 > 7) {
          pEm->Timer3 = -1;
        }
      }
      if ((*(ulong *)&pKage->Prim[0].r0 & 0xff0000) != 0x100000) {
        *(ulong *)&pKage->Prim[0].r0 -= 0x10000;
        *(ulong *)&pKage->Prim[0].r0 += RGBC(1, 0, 1, 0);
        pKage->Half_x += 5;
        pKage->Half_z += 5;
      }
      if (pP_ptr->pSa_dat_head->Ent[1].Rate > 0x1000) {
        pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
        pEm->Routine_2 = 3;
      }
      if (!(pEm->Timer0 % 3)) {
        if ((pP_ptr->Poly_rgb & 0xff) != 64) {
          pP_ptr->Poly_rgb -= 0x10001;
        }
        if ((pP_ptr->Poly_rgb & 0xff00) != 0x6000) {
          pP_ptr->Poly_rgb -= 0x100;
        }
        if ((pP_ptr[1].Poly_rgb & 0xff) != 64) {
          pP_ptr[1].Poly_rgb -= 0x10001;
        }
        if ((pP_ptr[1].Poly_rgb & 0xff00) != 0x6000) {
          pP_ptr[1].Poly_rgb -= 0x100;
        }
        if ((pP_ptr[3].Poly_rgb & 0xff) != 64) {
          pP_ptr[3].Poly_rgb -= 0x10001;
        }
        if ((pP_ptr[3].Poly_rgb & 0xff00) != 0x6000) {
          pP_ptr[3].Poly_rgb -= 0x100;
        }
        Sv.vx = 1024 - Rnd() * 8;
        Sv.vy = -200;
        Sv.vz = 1024 - Rnd() * 8;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x9, Rnd() * 8 + 0x830), Rnd() << 4, &pP_ptr->Workm, &Sv);
      }
      pEm->Timer0++;
      do {
      } while (0);
      if (!(pEm->Move_cnt & 7)) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
      }
      break;
    case 3:
      pEm->Be_flg |= BE_NO_OBA;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 23; i != 0; i--) {
        pP_ptr->Be_flg = 0;
        pP_ptr++;
      }
      pEm->pSin_parts_ptr[1].Be_flg = 1;
      n = 4 - G.Enemy_num;
      if (n < 0) {
        n = 0;
      }
      while (--n != -1) {
        pE = Set_enemy_work(0x27);
        pE->Pos_x = pEm->Pos_x;
        pE->Pos_y = pEm->Pos_y;
        pE->Pos_z = pEm->Pos_z;
        pE->Cdir_y = Rnd() << 4;
        pE->Type = 3;
      }
      pEm->Routine_2 = 4;
      pEm->Timer0 = 500;
      pEm->Timer1 = KUCHI_SA(&pEm->pSin_parts_ptr[1], 4);
      Em28_me_tate_d = 0;
      Em28_me_yoko_d = 10;
    case 4:
      pP_ptr = &pEm->pSin_parts_ptr[1];
      if (!pEm->Timer2) {
        pEm->Timer3 = 0;
        pEm->Timer2 = (Rnd() & 0x3f) + 16;
      } else {
        pEm->Timer2--;
      }
      if ((uchar)pEm->Timer3 != 255) {
        pP_ptr->pSa_dat_head->Ent[1].Rate = pEm->Timer1 + Em28_die00_hen[pEm->Timer3] * 3;
        if (++pEm->Timer3 > 7) {
          pEm->Timer3 = -1;
        }
      }
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 5;
        EM28_FP(pEm)->Etc_flg &= ~EM28_ETC_BREATHE;
      }
    case 5:
      break;
  }
}

void Em28_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em28_sce[pEm->Routine_1](pEm, Kan, Seq);
}

void Em28_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em28_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Pldamege_Em128(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldamage_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em28_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (pEm->Routine_1 << 24) + 0x300;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg = NECK_OFF;
      if (pEm->Routine_1 == 0) {
        Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), &pEm->Pos_x);
      } else {
        Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), &pEm->Pos_x);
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

void Em28_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 1, 6, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 800;
      pEm->Spd_z = 0;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg = NECK_OFF;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Spd_x -= 150;
      if (pEm->Spd_x < 300) {
        pEm->Spd_x = 300;
      }
      break;
    case 2:
      SET_MOTION(pEm, 2, 0, 3, 0);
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
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Neck_flg = NECK_OFF;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      break;
  }
  Add_speedXZ(pEm, 2048);
}

void Pldie_Em128(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldie_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em28_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  char Tbl0[17] = {16, 12, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60, 63, -110, -109, -102, -98};
  char Tbl1[13] = {12, 1, 9, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26};
  short Tmp_t;
  short Tmp_y;

  Tmp_t = Em28_me_tate_a;
  Tmp_y = Em28_me_yoko_a;
  if (Em28_me_tate > Em28_me_tate_d) {
    Em28_me_tate_a = -1;
  }
  if (Em28_me_tate < Em28_me_tate_d) {
    Em28_me_tate_a = 1;
  }
  if (Em28_me_yoko > Em28_me_yoko_d) {
    Em28_me_yoko_a = -1;
  }
  if (Em28_me_yoko < Em28_me_yoko_d) {
    Em28_me_yoko_a = 1;
  }
  if (-Em28_me_tate_a == Tmp_t) {
    Em28_me_tate_mv = Em28_me_tate_mv * 2 / 3;
  }
  if (-Em28_me_yoko_a == Tmp_y) {
    Em28_me_yoko_mv = Em28_me_yoko_mv * 2 / 3;
  }
  if (Em28_me_tate == Em28_me_tate_d && Abs(Em28_me_tate_mv) < 3) {
    Em28_me_tate = Em28_me_tate_d;
    Em28_me_tate_a = 0;
    Em28_me_tate_mv = 0;
  }
  if (Em28_me_yoko == Em28_me_yoko_d && Abs(Em28_me_yoko_mv) < 3) {
    Em28_me_yoko = Em28_me_yoko_d;
    Em28_me_yoko_a = 0;
    Em28_me_yoko_mv = 0;
  }
  Em28_me_tate_mv += Em28_me_tate_a;
  Em28_me_yoko_mv += Em28_me_yoko_a;
  Tmp_t = Em28_me_tate;
  Tmp_y = Em28_me_yoko;
  Em28_me_tate += Em28_me_tate_mv;
  Em28_me_yoko += Em28_me_yoko_mv;
  if (Em28_me_tate > 3) {
    Em28_me_tate = 3;
  }
  if (Em28_me_tate < -3) {
    Em28_me_tate = -3;
  }
  if (Em28_me_yoko > 15) {
    Em28_me_yoko = 15;
  }
  if (Em28_me_yoko < -15) {
    Em28_me_yoko = -15;
  }
  Tmp_t = Em28_me_tate - Tmp_t;
  Tmp_y = Em28_me_yoko - Tmp_y;
  Texture_Move_uv(pP_ptr, Tmp_y, Tmp_t, Me_tex_no);
}
