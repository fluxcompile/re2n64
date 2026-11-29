#include "common/common.h"

void Em38_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_mv00_br(ENEMY_WORK *pEm);
void Em38_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_mv01_br(ENEMY_WORK *pEm);
void Em38_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em38_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em138(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pldie_Em138(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em38_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Em38_Init, Em38_Move, Em38_Damage, Em38_Die,
                                                                    Em38_Scenario, 0, 0, Em38_Dead};
void (*Em38_Move_type[2])() = {Em38_Move_type00, Em38_Move_type01};
void (*Em38_mv_br_type00[2])(ENEMY_WORK *pEm) = {Em38_mv00_br, Em38_mv01_br};
void (*Em38_mv_type00[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Em38_mv00, Em38_mv01};
void (*Em38_mv_br_type01[0])(ENEMY_WORK *pEm) = {};
void (*Em38_mv_type01[0])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {};
void (*Em38_dm[17][9])() = {
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0},
  {Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0, Em38_dm01, Em38_dm01, 0}};
uchar Em38_Dm_cnt[36] = {0x01, 0x02, 0x02, 0x01, 0x02, 0x01, 0x06, 0x01, 0x08, 0x02, 0x0A, 0x02, 0x02, 0x01, 0x03, 0x01,
                         0x02, 0x02,
                        0x14, 0x03, 0x14, 0x03, 0x09, 0x00, 0x02, 0x01, 0x0A, 0x00, 0x01, 0x00, 0x02, 0x00, 0x14, 0x00,
                        0x00, 0x00};
void (*Em38_die[17][9])() = {
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0},
  {Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0, Em38_die00, Em38_die00, 0}};
void (*Em38_sce[0])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {};
void (*Pldamage_Em38_tbl[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Em38_pldm00, Em38_pldm00};
void (*Pldie_Em38_tbl[1])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {0};

void Em138(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  (*Em38_routine_0[pEm->Routine_0])(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
  Oba_ck_em(pEm);
  Sca_ck_em(pEm, 0x400);
}

void Em38_after(void) {
}

void Em38_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;

  SET_ROUTINE(pEm, RT_MOVE, 0, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Life = 200;
  pEm->D_life_u = -126;
  pEm->D_life_c = -126;
  pEm->D_life_d = -126;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 800;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 800;
  pEm->Atd[0].W = 800;
  pEm->Atd[0].D = 800;
  pEm->Eff_at_r = 800;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x2bc0320, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em138;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em138;
  pEm->Be_flg |= BE_NO_PUSH;
}

void Em38_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em38_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em38_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em38_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em38_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em38_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em38_mv_br_type01[pEm->Routine_1])(pEm);
  (*Em38_mv_type01[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em38_mv00_br(ENEMY_WORK *pEm) {
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x320);
  pEm->Routine_1 = 1;
}

void Em38_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 0, 0, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
  }
}

void Em38_mv01_br(ENEMY_WORK *pEm) {
  MATRIX M;
  VECTOR Vec;
  SVECTOR Sv;

  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x5f4);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x338);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
}

void Em38_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em38_mv02_br(void) {
}

void Em38_mv02(void) {
}

void Em38_mv03_br(void) {
}

void Em38_mv03(void) {
}

void Em38_mv04_br(void) {
}

void Em38_mv04(void) {
}

void Em38_mv05_br(void) {
}

void Em38_mv05(void) {
}

void Em38_mv06_br(void) {
}

void Em38_mv06(void) {
}

void Em38_mv07_br(void) {
}

void Em38_mv07(void) {
}

void Em38_mv08_br(void) {
}

void Em38_mv08(void) {
}

void Em38_mv09_br(void) {
}

void Em38_mv09(void) {
}

void Em38_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em38_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em38_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em38_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em38_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em38_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

void Em38_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em38_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em38_sce[pEm->Routine_1](pEm, Kan, Seq);
}

void Em38_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em38_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Pldamege_Em138(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldamage_Em38_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em38_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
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

void Em38_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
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
  Add_speedXZ(pEm, 0x800);
}

void Pldie_Em138(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Pldie_Em38_tbl[pEm->Routine_1](pEm, Kan, Seq);
}
