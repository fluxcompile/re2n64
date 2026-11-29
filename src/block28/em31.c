#include "common/common.h"
#include "block28/em31.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em31_routine_0[8])() = {
  Em31_Init, Em31_Move, Em31_Damage, Em31_Die, Em31_Scenario, 0, 0, Em31_Dead,
};
char Em31_iki[64] = {
  12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96, 97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85,
  83, 80, 78, 75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7, 0, -6, -15, -11, -26, -30, -32, -34, -35,
  -35, -34, -31, -25, -20, -10, 0
};
char Em31_me_tate = 0;
char Em31_me_yoko = 0;
short Em31_me_tate_mv = 0;
short Em31_me_yoko_mv = 0;
short Em31_me_tate_a = 0;
short Em31_me_yoko_a = 0;
char Em31_me_tate_d = 0;
char Em31_me_yoko_d = 0;
void (*Em31_Move_type[4])() = {
  Em31_Move_type00, Em31_Move_type01, Em31_Move_type02, Em31_Move_type00,
};
void (*Em31_mv_br_type00[10])() = {
  Em31_mv00_br, Em31_mv01_br, Em31_mv02_br, Em31_mv03_br, Em31_mv04_br, Em31_mv05_br, Em31_mv07_br,
  Em31_mv0a_br, Em31_mv0b_br, Em31_mv0c_br,
};
void (*Em31_mv_type00[10])() = {
  Em31_mv00, Em31_mv01, Em31_mv02, Em31_mv03, Em31_mv04, Em31_mv05, Em31_mv07, Em31_mv0a,
  Em31_mv0b, Em31_mv0c,
};
void (*Em31_mv_br_type01[7])() = {
  Em31_mv00_br, Em31_mv01_br1, Em31_mv06_br, 0, Em31_mv06_br, Em31_mv05_br1, Em31_mv07_br,
};
void (*Em31_mv_type01[7])() = {
  Em31_mv00, Em31_mv01, Em31_mv06, 0, Em31_mv06, Em31_mv05, Em31_mv07,
};
void (*Em31_mv_br_type02[2])() = {
  Em31_mv08_br, Em31_mv09_br,
};
void (*Em31_mv_type02[2])() = {
  Em31_mv08, Em31_mv09,
};
short Em31_mv08_pod[6][2] = {
  {-25056, -22878},
  {-20574, -23130},
  {-16020, -23040},
  {-25020, -25344},
  {-22014, -25200},
  {-15948, -25596},
};
uchar Em31_mv08_no[8] = {0, 1, 2, 3, 0, 2, 1, 3};
char Em31_Dm_cnt[18] = {1, 4, 4, 3, 10, 20, 6, 10, 8, 20, 8, 3, 2, 20, 1, 0, 20, 2};
void (*Pldamage_Em31_tbl[2])() = {
  Em31_pldm00, Em31_pldm00,
};
void (*Pldie_Em31_tbl[1])() = {
  Em31_pldie00,
};
void (*Em31_core_me_sa_tbl[3])() = {
  Em31_core_mv00, Em31_core_mv01, Em31_core_mv02,
};

void Em131(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  VECTOR Pv;
  short Max_life[2] = {500, 0};
  SVECTOR Rot;

  Pv = *(VECTOR *)&G.Player.Pos_x;
  Root_ck(pEm, &Pv, 0, 0);
  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  if (EM31_FP(pEm)->Etc_flg & EM31_ETC_DM_DECAY && --EM31_FP(pEm)->Dm_timer0 == 0xff) {
    if (EM31_FP(pEm)->Dm_cnt) {
      EM31_FP(pEm)->Dm_cnt--;
    }
    EM31_FP(pEm)->Dm_timer0 = 15;
    if (!EM31_FP(pEm)->Dm_cnt) {
      EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_DM_DECAY;
    }
  }
  if (pEm->Life <= 500 && EM31_FP(pEm)->life_timer) {
    EM31_FP(pEm)->life_timer--;
  }
  if (!(G.System_flg & SYS_EASY) && --EM31_FP(pEm)->plus_life == 0xff && EM31_FP(pEm)->life_timer) {
    EM31_FP(pEm)->plus_life = 7;
    if (pEm->Life > 0 && pEm->Life < Max_life[pEm->Type & 1]) {
      pEm->Life++;
    }
  }
  if (EM31_FP(pEm)->At_timer) {
    EM31_FP(pEm)->At_timer--;
  }
  if (EM31_FP(pEm)->Fire_c) {
    EM31_FP(pEm)->Fire_c--;
  }
  if (EM31_FP(pEm)->Etc_flg & EM31_ETC_BREATHING) {
    pP_ptr = &pEm->pSin_parts_ptr[1];
    KUCHI_SA(pP_ptr, 3) = 0x1000 - Em31_iki[EM31_FP(pEm)->Iki_timer] * 16;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    KUCHI_SA(pP_ptr, 3) -= (1 - (EM31_FP(pEm)->Iki_timer & 1) * 2) * 128;
    KUCHI_SA(pP_ptr, 4) += (1 - (EM31_FP(pEm)->Iki_timer & 1) * 2) * 128;
    Sa_parts_allmv(pEm, pP_ptr);
    EM31_FP(pEm)->Iki_timer++;
    EM31_FP(pEm)->Iki_timer &= 0x3f;
    if (EM31_FP(pEm)->Iki_timer & 0x10) {
      Em31_me_tate_d = 7 - Rnd() % 15;
      Em31_me_yoko_d = 7 - Rnd() % 15;
    }
  }
  (*Em31_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
  Em31_mgdm(pEm);
  pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
  Rot_neck_em_n(pEm, pEm->Cdir_y, &Rot);
  Rot.vx &= 0xfff;
  if (Rot.vx > 0x800) {
    Rot.vx -= 0xfff;
  }
  pP_ptr = &pEm->pSin_parts_ptr[3];
  pP_ptr->Cdir_y += Rot.vx;
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  pP_ptr->Cdir_y -= Rot.vx;
  Em31_core_me_mv(pEm, &pEm->pSin_parts_ptr[4]);
  Em31_core_me_sa(pEm, &pEm->pSin_parts_ptr[4]);
  Em_seq_sound(pEm);
  Oba_ck_em(pEm);
  Sca_ck_em(pEm, 0x400);
}

void Em31_after(void) {
}

void Em31_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  char Tbl[15] = {14, 19, 22, 24, 25, 26, 27, 35, 36, 37, 38, 39, 40, 42, 50};
  PARTS_W *pP_ptr;
  ulong i;

  SET_ROUTINE(pEm, RT_MOVE, EM31_MV_IDLE, 0, 0);
  pEm->Life = 700;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = 600;
  }
  pEm->Neck_no = 3;
  pEm->D_life_u = 0;
  pEm->D_life_c = 0;
  pEm->D_life_d = 0;
  pEm->Neck_flg = 0;
  pP_ptr = &pEm->pSin_parts_ptr[3];
  NECK_FP(pP_ptr)->Add_dir_y = 32;
  NECK_FP(pP_ptr)->Add_dir_z = 32;
  NECK_FP(pP_ptr)->L_rot_y = 612;
  NECK_FP(pP_ptr)->L_rot_z = 312;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  EM31_FP(pEm)->plus_life = 5;
  EM31_FP(pEm)->life_timer = 2000;
  EM31_FP(pEm)->Dm_timer0 = 0;
  EM31_FP(pEm)->Dm_cnt = 0;
  EM31_FP(pEm)->At_timer = 0;
  EM31_FP(pEm)->Iki_timer = 0;
  EM31_FP(pEm)->Me_r_0 = 0;
  EM31_FP(pEm)->Me_r_1 = 0;
  EM31_FP(pEm)->Yane_cnt = 0;
  EM31_FP(pEm)->Yane_no = 0;
  EM31_FP(pEm)->ikaku_num = 0;
  Em31_me_tate = 0;
  Em31_me_yoko = 0;
  Em31_me_tate_mv = 0;
  Em31_me_yoko_mv = 0;
  Em31_me_tate_a = 0;
  Em31_me_yoko_a = 0;
  Em31_me_tate_d = 0;
  Em31_me_yoko_d = 0;
  pEm->nOba = 1;
  EM31_FP(pEm)->Etc_flg = 0;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1500;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 900;
  pEm->Atd[0].At_h = 1500;
  pEm->Atd[0].At_d = 900;
  pEm->Atd[0].W = 900;
  pEm->Atd[0].D = 900;
  pEm->Eff_at_r = 800;
  pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  SET_MOTION(pEm, EM31_MOT_IDLE, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x3200384, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em131;
  G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em131;
  pEm->Be_flg |= BE_NO_PUSH;
  pP_ptr = pEm->pSin_parts_ptr;
  for (i = 18; i; i--) {
    pP_ptr->Poly_rgb = 0x808080;
    pP_ptr++;
  }
  pP_ptr = &pEm->pSin_parts_ptr[1];
  SA_DAT(pP_ptr)[6] = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  SA_DAT(pP_ptr)[6] = 0;
  SA_DAT(pP_ptr)[8] = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pEm->Routine_1 = EM31_MV_ENTRANCE;
  SET_MOTION(pEm, EM31_MOT_STAND_UP, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  pP_ptr = &pEm->pSin_parts_ptr[2];
  SA_DAT(pP_ptr)[6] = 0x1000;
  SA_DAT(pP_ptr)[8] = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  SA_DAT(pP_ptr)[6] = 0x1000;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[6];
  pP_ptr->Be_flg |= PARTS_SCALE;
  pP_ptr->Size_x = 0x800;
  pP_ptr->Size_y = 0x200;
  pP_ptr->Size_z = 0x800;
  pP_ptr = &pEm->pSin_parts_ptr[7];
  pP_ptr->Be_flg |= PARTS_SCALE;
  pP_ptr->Size_x = 0x800;
  pP_ptr->Size_y = 0x200;
  pP_ptr->Size_z = 0x800;
  pP_ptr = &pEm->pSin_parts_ptr[8];
  pP_ptr->Be_flg |= PARTS_SCALE;
  pP_ptr->Size_x = 0x800;
  pP_ptr->Size_y = 0x200;
  pP_ptr->Size_z = 0x800;
  pP_ptr = &pEm->pSin_parts_ptr[3];
  pP_ptr->Be_flg |= PARTS_SCALE;
  pP_ptr->Size_x = 0x1000;
  pP_ptr->Size_y = 0x200;
  pP_ptr->Size_z = 0x1000;
  if ((pEm->Type & 0xfff) == EM31_TYPE_AMBUSH) {
    pEm->Timer0 = 60;
    pEm->Life = 5000;
    pEm->Be_flg |= BE_NO_OBA;
    EM31_FP(pEm)->Yane_no |= (Rnd() & 1) << 4;
    pEm->pKage_work->Be_flg = 0;
    pEm->Routine_1 = EM31_AMBUSH_HIDE;
    pEm->Routine_2 = 3;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 18; i; i--) {
      pP_ptr->Be_flg |= PARTS_HIDE;
      pP_ptr++;
    }
    pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_SCALE;
    pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_SCALE;
    pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_SCALE;
  }
  if ((pEm->Type & 0xfff) == EM31_TYPE_ROOM_EVENT) {
    pEm->Life = 5000;
    pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
    pEm->pKage_work->Be_flg = 0;
    pEm->Routine_1 = EM31_MV_ROOM_EVENT;
    pEm->Routine_2 = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 18; i; i--) {
      pP_ptr->Be_flg |= PARTS_HIDE;
      pP_ptr++;
    }
    pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_SCALE;
    pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_SCALE;
    pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_SCALE;
  }
}

void Em31_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em31_Move_type[pEm->Type & 0x3f])(pEm, Kan, Seq);
}

void Em31_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em31_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em31_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em31_mv_br_type01[pEm->Routine_1])(pEm);
  (*Em31_mv_type01[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_Move_type02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em31_mv_br_type02[pEm->Routine_1])(pEm);
  (*Em31_mv_type02[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_mv00_br(ENEMY_WORK *pEm) {
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 800);
  pEm->Routine_1 = EM31_MV_WALK;
}

void Em31_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_IDLE, 0, 31, 0);
      pEm->Routine_2 = 1;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      pEm->Timer3 = 1;
      pEm->Timer2 = 1;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(32));
      break;
  }
}

void Em31_mv01_br(ENEMY_WORK *pEm) {
  short Dir0;
  short Dir1;
  short Dir2;
  ulong LL;
  ulong Ck;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;

  Ck = 0;
  LL = pEm->L_pl;
  Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1224);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 624);
  Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  if (!EM31_FP(pEm)->life_timer || pEm->Life < 100) {
    pEm->Type = EM31_TYPE_MUTANT;
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_TRANSFORM, 0, 0);
    return;
  }
  if (!Dir2 && LL < 1500) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_BACK_OFF, 0, 0);
    pEm->Timer0 = 40;
    return;
  }
  if (!EM31_FP(pEm)->At_timer && !G.Player.Damage_cnt) {
    if (!Dir2 && LL < 3400 && LL >= 2501) {
      SET_ROUTINE(pEm, RT_MOVE, EM31_MV_SWING, 0, 0);
      Ck = 1;
    }
  }
  if (LL < 2500 && !Dir0 && !G.Player.Damage_cnt && EM31_FP(pEm)->At_timer < 10) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_GRAB, 0, 0);
    Ck = 1;
  }
  if (EM31_FP(pEm)->At_timer && !G.Player.Damage_cnt && !Dir1 && LL < 3400 && (G.Room_player_flg & ROOM_PL_RUN) &&
      !(Rnd() & 3)) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_SMASH, 0, 0);
    Ck = 1;
  }
  if (G.Player.Life && G.Player.Life < 60 && Ck == 1) {
    EM31_FP(pEm)->ikaku_num++;
    if (EM31_FP(pEm)->ikaku_num < 3) {
      SET_ROUTINE(pEm, RT_MOVE, EM31_MV_INTIMIDATE, 0, 0);
    } else {
      EM31_FP(pEm)->ikaku_num = 0;
    }
  }
}

void Em31_mv01_br1(ENEMY_WORK *pEm) {
  short Dir1;
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;
  short Dir0;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1524);
  Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 624);
  Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  if (!Dir0 && LL < 1500) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_BACK_OFF, 0, 0);
  }
  if (!EM31_FP(pEm)->At_timer && !G.Player.Damage_cnt && !Dir1 && LL < 3000) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_SLASH, 0, 0);
  }
}

void Em31_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_WALK, 0, 31, 0);
      if (pEm->Type & 1) {
        SET_MOTION(pEm, EM31_MOT_MUTANT_WALK, 0, 31, 0);
      }
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
    case 1:
      if (!(pEm->Type & 1)) {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 824)) {
          Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 48);
        }
      } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 824)) {
          Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
        }
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (pEm->Hokan_flg >= 16) {
        pEm->Spd_x >>= 1;
      }
      if (!Hit_ck_point4((VECTOR *)&pEm->Pos_x, G.Cccut)) {
        pEm->Spd_x += 20;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(32))) {
        pEm->Timer0++;
        if ((pEm->Type & 1) && (Rnd() & 1)) {
          Snd_se_enem(EM31_SE_GROWL, pEm);
        }
        if (!(pEm->Type & 1) && !(pEm->Timer0 & 1)) {
          Snd_se_enem(EM31_SE_WALK, pEm);
        }
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em31_mv02_br(void) {
}

void Em31_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  PARTS_W *pP_ptr;
  MATRIX M;
  short Ck;
  long Hit;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_SWING, 0, 15, 0);
      pEm->Routine_2 = 1;
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Timer3 = 0;
      pEm->Timer2 = 0;
      pEm->Timer1 = 0;
      if (G.Player.Life > 60) {
        pEm->Move_cnt = 15;
        Spd_get(pEm, Kan, Seq, 0);
      }
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (pEm->Hokan_flg) {
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 20;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_FLINCH;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 19 && !pEm->Timer3) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        if (pEm->L_pl > 3800 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1424)) {
          SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
          EM31_FP(pEm)->At_timer = 10;
        }
      }
      if (pEm->Move_cnt == 40 && pEm->L_pl < 3000 && !pEm->Timer3) {
        SET_MOTION(pEm, EM31_MOT_SWING_RETURN, 0, 15, 0);
        pEm->Timer3 = 1;
        if (G.Player.Damage_cnt & DAMAGE_LOCK && G.Player.Life > 0) {
          G.Player.Damage_cnt = 0;
        }
      }
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_FLINCH;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1024)) {
          pEm->Cdir_y += 128;
        }
        Sv0.vx = 0;
        Sv0.vy = -300;
        Sv0.vz = 0;
        Sv1.vx = 0;
        Sv1.vy = 400;
        Sv1.vz = 0;
        Em31_hand(pEm, &M);
        Hit = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 1200, &Sv0) ||
            L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 1200, &Sv1);
        if (Hit && !G.Player.Damage_cnt) {
          Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 1024;
          Ck = ((G.Player.Cdir_y - Ck + 1024) & 0xfff) < 2048;
          if (pEm->Timer3) {
            Ck ^= 1;
          }
          Pl_life_down(20, LIFE_DOWN_NO_KILL);
          *(ulong *)&G.Player.Routine_0 = ((Ck | PL_DM_STAGGER) << 16) + 0x2000000;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_DM_COUNT;
          pEm->Timer2 = 6;
          Snd_se_enem(3, pEm);
          Em31_Tume_color(pEm);
          Rumble_pulse(8, 0);
          Rumble_set(8, 250, 4);
        }
        Sv0.vx = 0;
        Sv0.vy = 1000;
        Sv0.vz = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        M.t[0] += Sv0.vx;
        M.t[1] += Sv0.vy;
        M.t[2] += Sv0.vz;
        Sca_get_ground((VECTOR *)M.t, 600, 0x8000, 1);
        if (Ground_in_flg) {
          pP_ptr = &pEm->pSin_parts_ptr[6];
          Sv0.vx = 0;
          Sv0.vy = 1000;
          Sv0.vz = 0;
          pP_ptr->Workm = M;
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vx += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vy += 128 - (Rnd() & 0xff);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vz += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          if (!pEm->Timer1) {
            Snd_se_enem(EM31_SE_SCRAPE, pEm);
            pEm->Timer1 = 7;
          }
        }
      }
      G.Status_flg &= ~STAT_QUAKE1;
      if (pEm->Timer1) {
        pEm->Timer1--;
        G.Status_flg |= STAT_QUAKE1;
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 1256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 0;
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), 0, &pP_ptr->Workm, &Sv0);
      }
      break;
  }
}

void Em31_mv03_br(ENEMY_WORK *pEm) {
  short Dir2;
  ulong LL;

  if (!EM31_FP(pEm)->life_timer || pEm->Life < 100) {
    pEm->Type = EM31_TYPE_MUTANT;
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_TRANSFORM, 0, 0);
    return;
  }
  LL = pEm->L_pl;
  Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  if (!G.Player.Damage_cnt && pEm->Move_cnt >= 11) {
    if (!Dir2 && LL < 1500) {
      if (G.Player.Spd_x > 0 && !Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_GRAB, 0, 0);
        EM31_FP(pEm)->ikaku_num = 0;
      }
      if (G.Player.Spd_x < 0 && Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_GRAB, 0, 0);
        EM31_FP(pEm)->ikaku_num = 0;
      }
    }
  }
  if ((Dir2 || LL > 5000) && pEm->Move_cnt >= 26) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
    EM31_FP(pEm)->At_timer = 10;
  }
}

void Em31_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_INTIMIDATE, 0, 15, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 60;
    case 1:
      if (pEm->Hokan_flg) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        if (pEm->L_pl < 3400) {
          if (!(Rnd() & 3)) {
            SET_MOTION(pEm, EM31_MOT_SWING, 0, 15, 0);
            pEm->Routine_2 = 3;
            break;
          }
          SET_ROUTINE(pEm, RT_MOVE, EM31_MV_SWING, 0, 0);
          break;
        }
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 15;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 18) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 15;
      }
      break;
  }
}

void Em31_mv04_br(void) {
}

void Em31_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  int Hit;
  PARTS_W *pParts;

  EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_FLINCH;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_GRAB, 0, 15, 0);
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 = 1;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      pEm->Timer3 = 0;
      pEm->Timer2 = 0;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Routine_2 = 2;
        if (G.Player.Life > 20) {
          pEm->Routine_2 = 5;
          pEm->Timer2 = 0;
          if (!((Rnd() >> (Rnd() & 3)) & 3)) {
            SET_ROUTINE(pEm, RT_MOVE, EM31_MV_SWING, 0, 0);
          }
        }
        if (!pEm->Timer3) {
          SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
          EM31_FP(pEm)->At_timer = 15;
        }
      }
      Add_speedXZ(pEm, 0);
      Em31_hand_left(pEm, &M);
      pEm->pSin_parts_ptr[9].Workm = M;
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE && !pEm->Timer3) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 128);
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) && !G.Player.Damage_cnt) {
          SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM31_PL_GRAB, 0, 0);
          G.Player.Neck_flg |= NECK_FORWARD;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_DM_COUNT;
          pEm->Timer3 = 1;
          Snd_se_enem(EM31_SE_GRAB, pEm);
          Rumble_pulse(2, 0);
          Rumble_set(15, 120, 0);
        }
      }
      if (pEm->Timer3 && *pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        G.Player.Pos_x = M.t[0];
        G.Player.Pos_z = M.t[2];
        if (!(pEm->Move_cnt & 3)) {
          Esp_call(ESP_BIT(ESP_SMOKE, 0xb, 0x17d0), pEm->Cdir_y, &G.Player.pSin_parts_ptr[4].Workm, 0);
          Esp_call(ESP_BIT(ESP_SMOKE, 0xb, 0x17d0), pEm->Cdir_y, &G.Player.pSin_parts_ptr[7].Workm, 0);
        }
      }
      if (!(*pEm->pNow_seq & EM31_SEQ_ACTIVE) && pEm->Timer3 && !pEm->Timer2) {
        SET_ROUTINE(&G.Player, RT_MOVE, PL_MV_IDLE, 0, 0);
        G.Player.Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Be_flg &= ~BE_GRAB;
        G.Player.Be_flg &= ~BE_GRAB;
      }
      if (!(*pEm->pNow_seq & EM31_SEQ_ACTIVE) && pEm->Timer3) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 64);
      }
      break;
    case 2:
      SET_MOTION(pEm, EM31_MOT_LIFT_SLAM, 0, 7, 0);
      pEm->Routine_2 = 3;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 2048);
      G.Player.pEnemy_ptr = pEm;
      Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
      SET_ROUTINE(&G.Player, RT_EM_DIE, EM31_PLDIE_KILL, 0, 0);
      G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
      G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      G.Player.Damage_cnt |= DAMAGE_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Be_flg |= BE_GRAB;
      G.Player.Be_flg |= BE_GRAB;
      G.Player.Cdir_y = pEm->Cdir_y + 2048;
      G.System_flg |= SYS_EM_KILL;
      Pl_life_down(500, LIFE_DOWN_CAN_KILL);
    case 3:
      Null_pos_set(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, EM31_MOT_INTIMIDATE, 0, 15, 0);
        pEm->Routine_2 = 4;
      }
      if (pEm->Move_cnt == 6) {
        Snd_se_enem(EM31_SE_KILL, pEm);
        Em31_Tume_color(pEm);
      }
      Em31_hand(pEm, &M);

      pParts = &pEm->pSin_parts_ptr[6];
      pParts->Workm = M;
      if (pEm->Move_cnt >= 7 && !(pEm->Move_cnt & 3)) {
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 328 - Rnd();
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), pEm->Cdir_y, &pParts->Workm, &Sv0);
      }
      break;
    case 4:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Hokan_flg = 15;
      }
      break;
    case 5:
      SET_MOTION(pEm, EM31_MOT_LIFT_SLAM, 1, 7, 0);
      pEm->Routine_2 = 6;
      pEm->Timer3 = 0;
      Spd_get(pEm, Kan, Seq, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      pEm->Timer2 = 0;
      pEm->Timer1 = 0;
    case 6:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 30;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_FLINCH;
        if (pEm->Timer3) {
          EM31_FP(pEm)->At_timer = (Rnd() & 7) + 10;
        }
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      }
      Add_speedXZ(pEm, 0);
      Em31_hand(pEm, &M);
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        Sv1.vx = 0;
        Sv1.vy = 500;
        Sv1.vz = 0;
        Hit = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) ||
              L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv1);
        if (Hit && !G.Player.Damage_cnt) {
          Pl_life_down(15, LIFE_DOWN_NO_KILL);
          SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          G.Player.Neck_flg |= NECK_FORWARD;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_DM_COUNT;
          pEm->Timer2 = 5;
          Snd_se_enem(EM31_SE_HIT_B, pEm);
          Em31_Tume_color(pEm);
          pEm->Timer3 = 1;
          Rumble_pulse(8, 0);
          Rumble_set(8, 250, 4);
        }
        Sv0.vx = 0;
        Sv0.vy = 1000;
        Sv0.vz = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        M.t[0] += Sv0.vx;
        M.t[1] += Sv0.vy;
        M.t[2] += Sv0.vz;
        Sca_get_ground((VECTOR *)M.t, 600, 0x8000, 1);
        if (Ground_in_flg) {
          pP_ptr = &pEm->pSin_parts_ptr[6];
          Sv0.vx = 0;
          Sv0.vy = 1000;
          Sv0.vz = 0;
          pP_ptr->Workm = M;
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vx += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vy += 128 - (Rnd() & 0xff);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vz += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          if (!pEm->Timer1) {
            Snd_se_enem(EM31_SE_SCRAPE, pEm);
            pEm->Timer1 = 7;
          }
        }
      }
      G.Status_flg &= ~STAT_QUAKE1;
      if (pEm->Timer1) {
        pEm->Timer1--;
        G.Status_flg |= STAT_QUAKE1;
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 1256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 0;
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), 0, &pP_ptr->Workm, &Sv0);
      }
      if (pEm->Move_cnt == 10 && !pEm->Timer3) {
        SET_MOTION(pEm, EM31_MOT_LUNGE, 0, 7, 0);
        pEm->Timer3 = 1;
      }
      break;
  }
}

void Em31_mv05_br(ENEMY_WORK *pEm) {
  short Dir2;
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;

  LL = pEm->L_pl;
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1524);
  Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 824);
  Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
  if (!EM31_FP(pEm)->life_timer) {
    pEm->Type = EM31_TYPE_MUTANT;
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_TRANSFORM, 0, 0);
    return;
  }
  if (pEm->Life < 100) {
    pEm->Type = EM31_TYPE_MUTANT;
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_TRANSFORM, 0, 0);
    return;
  }
  if (!Dir2 && LL > 2500) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
  }
  if (!G.Player.Damage_cnt && pEm->Timer0 < 10 && !Dir2 && LL < 2500 && (G.Room_player_flg & ROOM_PL_RUN)) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MV_GRAB, 0, 0);
  }
}

void Em31_mv05_br1(ENEMY_WORK *pEm) {
  ulong LL;
  SVECTOR Sv;
  VECTOR V;
  MATRIX M;

  LL = pEm->L_pl;
  if (!(short)Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400) && LL > 2500) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_WALK, 0, 0);
  }
}

void Em31_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_WALK, 0, 31, 0);
      if (pEm->Type & 1) {
        SET_MOTION(pEm, EM31_MOT_MUTANT_WALK, 0, 31, 0);
      }
      pEm->Routine_2 = 1;
      pEm->Timer0 = 40;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      Spd_get(pEm, Kan, Seq, 1);
      if (pEm->Hokan_flg > 20) {
        pEm->Spd_x >>= 1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(32));
      Add_speedXZ(pEm, 0);
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400) && pEm->L_pl < 3000) {
          SET_ROUTINE(pEm, RT_MOVE, EM31_MV_SWING, 0, 0);
          if (Rnd() & 1 || G.Player.Life <= 0) {
            SET_ROUTINE(pEm, RT_MOVE, EM31_MV_GRAB, 0, 0);
          }
        }
      }
  }
}

void Em31_mv06_br(void) {
}

void Em31_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  ulong Flg;
  long T;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Rnd() & 1) + EM31_MOT_SLASH_HIGH << 24) + 0xf00;
      pEm->Routine_2 = 1;
      pEm->Timer2 = 0;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 20;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_FLINCH;
      }
      Add_speedXZ(pEm, 0);
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_FLINCH;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        Sv1.vx = 0;
        Sv1.vy = 500;
        Sv1.vz = 0;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Flg = 0;
        if (L_pos_ckXZM(&pP_ptr->Workm, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) ||
            L_pos_ckXZM(&pP_ptr->Workm, (VECTOR *)&G.Player.Pos_x, 800, &Sv1)) {
          Flg = 1;
          T = 0;
        }
        if (Flg && !G.Player.Damage_cnt) {
          Pl_life_down(5, LIFE_DOWN_CAN_KILL);
          if (Pl_life_down(5, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
            SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
          } else {
            SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          pEm->Timer2 = 2;
          Snd_se_enem(EM31_SE_HIT_C, pEm);
          Em31_Tume_color(pEm);
          Rumble_pulse(6, 0);
          Rumble_set(8, 150, 4);
        }
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 628 - Rnd();
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 0;
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 0x1000), 0, &pP_ptr->Workm, &Sv0);
      }
      break;
  }
}

void Em31_mv07_br(void) {
}

void Em31_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;

  EM31_FP(pEm)->Dm_cnt = 0;
  EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_FLINCH;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_MUTATE, 0, 15, 0);
      pEm->Routine_2 = 1;
      pP_ptr = &pEm->pSin_parts_ptr[3];
      Sv.vx = 400;
      Sv.vy = 100;
      Sv.vz = 0;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5072), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      pEm->Neck_flg |= NECK_NO_YAW;
      pEm->Timer1 = pEm->Life;
      Snd_se_enem(EM31_SE_MUTATE, pEm);
      G.Status_flg &= ~STAT_QUAKE1;
    case 1:
      if (pEm->Move_cnt == 30 || pEm->Move_cnt == 35 || pEm->Move_cnt == 50) {
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv.vx = 300;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5072), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 25) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Sv.vx = 400;
        Sv.vy = -44 - Rnd() * 2;
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6072), Rnd() << 4, &pP_ptr->Workm, &Sv);
        Sv.vy = -44 - Rnd() * 2;
        Sv.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x17b8), Rnd() << 4, &pP_ptr->Workm, &Sv);
        if (pEm->Move_cnt == 15) {
          pP_ptr->Be_flg |= PARTS_COLOR_CH;
          COLOR_CH_FP(pP_ptr)->Color1 = 0x101030;
          COLOR_CH_FP(pP_ptr)->Color2 = 0x101020;
        }
      }
      if (pEm->Atd[0].At_w < 1100) {
        pEm->Atd[0].At_w += 5;
        pEm->Atd[0].At_d += 5;
        pEm->Atd[0].W += 5;
        pEm->Atd[0].D += 5;
      }
      pP_ptr = &pEm->pSin_parts_ptr[2];
      SA_DAT(pP_ptr)[8] -= (pEm->Move_cnt & 1) * 128;
      if (pEm->Move_cnt >= 61 && pEm->Move_cnt < 92) {
        SA_DAT(pP_ptr)[8] += 64;
        SA_DAT(pP_ptr)[6] += 128;
      }
      Sa_parts_allmv(pEm, pP_ptr);
      SA_DAT(pP_ptr)[8] += (pEm->Move_cnt & 1) * 128;
      if (pEm->Move_cnt >= 21) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        SA_DAT(pP_ptr)[6] += 64;
        if (SA_DAT(pP_ptr)[6] > 4096) {
          SA_DAT(pP_ptr)[6] = 4096;
          EM31_FP(pEm)->Etc_flg |= EM31_ETC_BREATHING;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Move_cnt >= 21 && pEm->Move_cnt < 62 && !(pEm->Move_cnt & 3)) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Sv.vx = 364 - (Rnd() & 0x7f);
        Sv.vy = 200;
        Sv.vz = 364 - (Rnd() & 0x7f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5072), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        Sv.vz = -236 - (Rnd() & 0x7f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5072), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
      }
      if (pEm->Move_cnt == 40) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 0x101040;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101020;
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MUTANT_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 10;
        pEm->Neck_flg &= ~NECK_NO_YAW;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_FLINCH;
        EM31_FP(pEm)->Etc_flg |= EM31_ETC_MUTATED;
        pEm->Life = pEm->Timer1;
        if (pEm->Life > 100) {
          pEm->Life = 100;
        }
        return;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
  pEm->Life = 9000;
}

void Em31_mv08_br(ENEMY_WORK *pEm) {
  short No;

  if (pEm->Sce_free0 & EM31_CUE_AMBUSH) {
    SET_ROUTINE(pEm, RT_MOVE, EM31_AMBUSH_ATTACK, 0, 0);
    No = pEm->Sce_free0 & 0xf;
    pEm->Pos_x = Em31_mv08_pod[No][0];
    pEm->Pos_z = Em31_mv08_pod[No][1];
  }
}

void Em31_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short No;

  pEm->Damage_cnt |= DAMAGE_LOCK;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_REACH_DOWN, 0, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Routine_2 = 1;
      EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_DM_COUNT;
      pEm->Timer1 = 5;
      pEm->Type &= ~TYPE_SCE;
    case 1:
      if (--pEm->Timer1 == -1) {
        No = Rnd() % 3;
        pEm->Pos_x = Em31_mv08_pod[No][0];
        pEm->Pos_z = Em31_mv08_pod[No][1];
        pEm->Timer1 = (Rnd() & 0xf) + 15;
        pEm->Cdir_y = Rnd() << 4;
      }
      break;
    case 2:
      pEm->Type |= TYPE_SCE;
      pEm->Life = -1;
      break;
    case 3:
      pEm->Timer0 = 10;
      break;
  }
}

void Em31_mv09_br(void) {
}

void Em31_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  MATRIX M;

  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK && pEm->Routine_2 < 4) {
    if (pEm->Routine_2 >= 2) {
      pEm->Routine_2 = 4;
    }
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_REACH_DOWN, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Timer2 = 0;
      Snd_se_enem(3, pEm);
      pEm->pSin_parts_ptr[4].Poly_rgb = 0x404040;
      pEm->pSin_parts_ptr[5].Poly_rgb = 0x606060;
    case 1:
      pEm->Cdir_y -= 2048;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 128);
      pEm->Cdir_y += 2048;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Move_cnt == 4) {
        pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_HIDE;
      }
      if (pEm->Move_cnt >= 5 && pEm->Move_cnt < 10) {
        pEm->Pos_y += 300;
      }
      if (pEm->Move_cnt == 8) {
        Snd_se_enem(1, pEm);
      }
      Em31_hand(pEm, &M);
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) && !G.Player.Damage_cnt) {
          Pl_life_down(5, LIFE_DOWN_CAN_KILL);
          if (Pl_life_down(5, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
            SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
          } else {
            SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          pEm->Timer2 = 5;
          Em31_Tume_color(pEm);
          Snd_se_enem(EM31_SE_HIT_A, pEm);
          Rumble_pulse(8, 0);
          Rumble_set(6, 150, 4);
        }
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 628 - Rnd();
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 64 - (Rnd() >> 1);
        Sv0.vy = 64 - (Rnd() >> 1);
        Sv0.vz = 64 - (Rnd() >> 1);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), 0, &pP_ptr[8].Workm, &Sv0);
      }
      break;
    case 2:
      pEm->Timer0 = 20;
      pEm->Routine_2 = 3;
      SET_MOTION(pEm, EM31_MOT_SWIPE_DOWN, 0, 0, 0);
      pEm->Timer2 = 0;
    case 3:
      if (pEm->Move_cnt >= 21 && pEm->Move_cnt < 34) {
        pEm->Cdir_y -= 2048;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        pEm->Cdir_y += 2048;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 4;
        if (pEm->Sce_free0 & EM31_CUE_LAST_AMBUSH) {
          pEm->Routine_2 = 7;
        }
      }
      Em31_hand(pEm, &M);
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 500, &Sv0) && !G.Player.Damage_cnt) {
          Pl_life_down(5, LIFE_DOWN_CAN_KILL);
          if (Pl_life_down(2, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
            SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
          } else {
            SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          }
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          pEm->Timer2 = 5;
          Em31_Tume_color(pEm);
          Snd_se_enem(EM31_SE_HIT_A, pEm);
          Rumble_pulse(8, 0);
          Rumble_set(6, 150, 4);
        }
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 628 - Rnd();
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 3096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 64 - (Rnd() >> 1);
        Sv0.vy = 64 - (Rnd() >> 1);
        Sv0.vz = 64 - (Rnd() >> 1);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), 0, &pP_ptr[8].Workm, &Sv0);
      }
      break;
    case 4:
      SET_MOTION(pEm, EM31_MOT_PULL_UP, 0, 0, 0);
      pEm->Routine_2 = 5;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Timer3 = 5;
    case 5:
      if (pEm->Timer3) {
        pEm->Timer3--;
        if (!(pEm->Sce_free0 & EM31_CUE_LAST_AMBUSH)) {
          pEm->Pos_y -= 300;
        }
      }
      if (pEm->Sce_free0 & EM31_CUE_LAST_AMBUSH) {
        pEm->Pos_y -= 10;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 6:
      SET_ROUTINE(pEm, RT_MOVE, EM31_AMBUSH_HIDE, 0, 0);
      pEm->Sce_free0 &= ~EM31_CUE_AMBUSH;
      if (pEm->Sce_free0 & EM31_CUE_LAST_AMBUSH) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_AMBUSH_HIDE, 2, 0);
      }
      pEm->Timer0 = 60;
      pEm->pSin_parts_ptr[4].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[5].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[6].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[7].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
      break;
    case 7:
      pEm->Routine_2 = 8;
      pEm->Timer0 = 20;
    case 8:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
      }
      break;
  }
}

void Em31_mv0a_br(void) {
}

void Em31_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_STAND_UP, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Timer3 = 0;
      pEm->Neck_flg |= NECK_NO_YAW;
      pP_ptr = &pEm->pSin_parts_ptr[2];
      pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr->Size_x = 4096;
      pP_ptr->Size_y = 4096;
      pP_ptr->Size_z = 4096;
      pEm->pSin_parts_ptr[4].Be_flg |= PARTS_OYA_SCALE;
      pEm->pSin_parts_ptr[3].Be_flg |= (PARTS_HIDE | PARTS_OYA_SCALE);
      pEm->pSin_parts_ptr[9].Be_flg |= PARTS_OYA_SCALE;
      pP_ptr = &pEm->pSin_parts_ptr[1];
      pP_ptr->Be_flg |= (PARTS_OYA_SCALE | PARTS_SCALE);
      pP_ptr->Size_x = 4096;
      pP_ptr->Size_y = 4096;
      pP_ptr->Size_z = 4096;
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr[0].Be_flg |= PARTS_SCALE;
      pP_ptr[0].Size_x = 4096;
      pP_ptr[0].Size_y = 4096;
      pP_ptr[0].Size_z = 4096;
      pEm->Timer0 = 150;
      pEm->Timer2 = 0;
    case 1:
      if (pEm->Sce_free0 & EM31_CUE_ENTRANCE_STAND_UP) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      pP_ptr = &pEm->pSin_parts_ptr[2];
      if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 35) {
        SA_DAT(pP_ptr)[6] -= (pEm->Move_cnt - 10) * 8;
        SA_DAT(pP_ptr)[8] += (pEm->Move_cnt - 10) * 8;
      }
      if (pEm->Move_cnt >= 36 && pEm->Move_cnt < 60) {
        SA_DAT(pP_ptr)[6] += (pEm->Move_cnt - 35) * 4;
        SA_DAT(pP_ptr)[8] -= (pEm->Move_cnt - 35) * 4;
      }
      if (pEm->Move_cnt >= 61 && pEm->Move_cnt < 75) {
        SA_DAT(pP_ptr)[6] -= (pEm->Move_cnt - 60) * 8;
        SA_DAT(pP_ptr)[8] += (pEm->Move_cnt - 60) * 8;
      }
      if (pEm->Move_cnt >= 76) {
        SA_DAT(pP_ptr)[6] += (pEm->Move_cnt - 75) * 2;
        SA_DAT(pP_ptr)[8] -= (pEm->Move_cnt - 75) * 2;
      }
      SA_DAT(pP_ptr)[6] -= ((pEm->Move_cnt & 1) * 2 - 1) * 60;
      SA_DAT(pP_ptr)[8] += ((pEm->Move_cnt & 1) * 2 - 1) * 60;
      Sa_parts_allmv(pEm, pP_ptr);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_MOTION(pEm, EM31_MOT_HUNCH, 0, 15, 0);
        pEm->Routine_2 = 3;
        pEm->Timer3 = 0;
        pEm->Timer0 = 0;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      if (!pEm->Move_cnt) {
        pEm->Move_cnt++;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Move_cnt--;
        pEm->Hokan_flg = 15;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      pP_ptr = &pEm->pSin_parts_ptr[2];
      if (pEm->Timer0 > 30 && !(pEm->Timer3 & 1)) {
        SA_DAT(pP_ptr)[6] -= (pEm->Timer0 - 30) * 4;
        SA_DAT(pP_ptr)[8] += (pEm->Timer0 - 30) * 4;
        if (SA_DAT(pP_ptr)[8] > 4096) {
          SA_DAT(pP_ptr)[8] = 4096;
          SA_DAT(pP_ptr)[6] = 0;
          pEm->Timer3 |= 1;
        }
      }
      if (pEm->Timer3 & 1 && !(pEm->Timer3 & 4)) {
        SA_DAT(pP_ptr)[8] -= 128;
        if (SA_DAT(pP_ptr)[8] < 0) {
          SA_DAT(pP_ptr)[8] = 0;
          pEm->Timer3 |= 4;
        }
      }
      SA_DAT(pP_ptr)[6] += ((pEm->Move_cnt & 1) * 2 - 1) * 120;
      SA_DAT(pP_ptr)[8] -= ((pEm->Move_cnt & 1) * 2 - 1) * 120;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pEm->Timer0 == 41) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x3, 0x1fa0), pEm->Cdir_y, &pEm->pSin_parts_ptr[3].Workm, 0);
      }
      if (pEm->Timer0 >= 46) {
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & PARTS_SCALE) {
          pP_ptr->Be_flg &= ~PARTS_HIDE;
          pP_ptr->Size_y += (pEm->Timer0 - 45) * 2;
          if (pP_ptr->Size_y >= 4096) {
            pP_ptr->Be_flg &= ~PARTS_SCALE;
            SET_MOTION(pEm, EM31_MOT_STRAIGHTEN_UP, 0, 15, 0);
            pEm->Routine_2 = 4;
            pEm->Timer3 = 0;
          }
        }
      }
      pEm->Timer0++;
      break;
    case 4:
      Spd_get(pEm, Kan, Seq, 0);
      if (!pEm->Move_cnt) {
        pEm->Move_cnt++;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Move_cnt--;
      }
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_MOTION(pEm, EM31_MOT_RAISE_ARM, 0, 15, 0);
        pEm->Routine_2 = 5;
        pEm->Timer3 = 0;
        pEm->Timer0 = 0;
        pEm->Neck_flg &= ~NECK_NO_YAW;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 5:
      if (++pEm->Timer0 == 46) {
        pEm->Timer3 = 0;
        pEm->Routine_2 = 6;
        pEm->Neck_flg |= NECK_NO_YAW;
        Em31_me_tate_d = 0;
        Em31_me_yoko_d = 0;
      }
      if (pEm->Timer0 == 20) {
        Em31_me_tate_d = -7;
        Em31_me_yoko_d = 0;
      }
      if (pEm->Timer0 == 30) {
        Em31_me_tate_d = -7;
        Em31_me_yoko_d = 7;
      }
      pP_ptr = &pEm->pSin_parts_ptr[4];
      if (pEm->Timer0 > 0 && !(pEm->Timer3 & 1)) {
        SA_DAT(pP_ptr)[6] -= pEm->Timer0 * 16;
        if (SA_DAT(pP_ptr)[6] < 0) {
          SA_DAT(pP_ptr)[6] = 0;
          pEm->Timer3 |= 1;
        }
      }
      Sa_parts_allmv(pEm, pP_ptr);
      break;
    case 6:
      Sv.vx = -100;
      Sv.vy = 100;
      Sv.vz = 0;
      pP_ptr = &pEm->pSin_parts_ptr[8];
      if (pEm->Move_cnt >= 16 && (pP_ptr->Be_flg & PARTS_SCALE)) {
        pP_ptr->Size_y += (pEm->Move_cnt - 15) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Be_flg &= ~PARTS_SCALE;
        }
        pP_ptr->Size_x += (pEm->Move_cnt - 15) * 32;
        pP_ptr->Size_z += (pEm->Move_cnt - 15) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Size_x = 4096;
          pP_ptr->Size_z = 4096;
        }
        if (pEm->Move_cnt & 1) {
          Esp_call(ESP_BIT(ESP_BLOOD, 0x14, (Rnd() << 3) + 2048), 0, &pP_ptr->Workm, &Sv);
        }
      }

      pP_ptr = &pEm->pSin_parts_ptr[6];
      if (pEm->Move_cnt >= 21 && (pP_ptr->Be_flg & PARTS_SCALE)) {
        pP_ptr->Size_y += (pEm->Move_cnt - 20) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Be_flg &= ~PARTS_SCALE;
        }
        pP_ptr->Size_x += (pEm->Move_cnt - 20) * 32;
        pP_ptr->Size_z += (pEm->Move_cnt - 20) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Size_x = 4096;
          pP_ptr->Size_z = 4096;
        }
        if (pEm->Move_cnt & 1) {
          Esp_call(ESP_BIT(ESP_BLOOD, 0x14, (Rnd() << 3) + 2048), 0, &pP_ptr->Workm, &Sv);
        }
      }

      pP_ptr = &pEm->pSin_parts_ptr[7];
      if (pEm->Move_cnt >= 41 && (pP_ptr->Be_flg & PARTS_SCALE)) {
        pP_ptr->Size_y += (pEm->Move_cnt - 40) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Be_flg &= ~PARTS_SCALE;
        }
        pP_ptr->Size_x += (pEm->Move_cnt - 40) * 32;
        pP_ptr->Size_z += (pEm->Move_cnt - 40) * 32;
        if (pP_ptr->Size_y >= 4096) {
          pP_ptr->Size_x = 4096;
          pP_ptr->Size_z = 4096;
        }
        if (pEm->Move_cnt & 1) {
          Esp_call(ESP_BIT(ESP_BLOOD, 0x14, (Rnd() << 3) + 2048), 0, &pP_ptr->Workm, &Sv);
        }
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 7;
        pEm->Timer0 = 0;
        pEm->Sce_free0 |= EM31_SCE_TRANSFORMED;
        SET_MOTION(pEm, EM31_MOT_IDLE, 0, 255, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
    case 7:
      if (pEm->Timer0 > 30) {
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(256));
      }
      pEm->Timer0++;
      if (pEm->Sce_free0 & EM31_CUE_DROP_DOWN) {
        pEm->Routine_2 = 8;
        pEm->Spd_x = 200;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Timer0 = 0;
        SET_MOTION(pEm, EM31_MOT_LAND, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
        pEm->pSin_parts_ptr[2].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_OYA_SCALE;
        pEm->pSin_parts_ptr[3].Be_flg &= ~(PARTS_HIDE | PARTS_OYA_SCALE);
        pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_OYA_SCALE;
        pEm->pSin_parts_ptr[1].Be_flg &= ~(PARTS_OYA_SCALE | PARTS_SCALE);
        pEm->pSin_parts_ptr[0].Be_flg &= ~PARTS_SCALE;
        Snd_se_enem(EM31_SE_GROWL, pEm);
      }
      break;
    case 8:
      pEm->Pos_y += pEm->Timer0 * 30;
      pEm->Timer0++;
      if (pEm->Pos_y > -2000) {
        pEm->Routine_2 = 9;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 9:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        pEm->Routine_2 = 10;
        pEm->Neck_flg &= ~NECK_NO_YAW;
      }
      pEm->Pos_y += pEm->Timer0 * 30;
      pEm->Timer0++;
      if (pEm->Pos_y > -400) {
        pEm->Pos_y = 0;
      }
      if (pEm->Move_cnt < 12) {
        Add_speedXZ(pEm, 0);
      }
      break;
    case 10:
      SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
      EM31_FP(pEm)->At_timer = 10;
      pEm->Neck_flg &= ~NECK_NO_YAW;
      break;
  }
  pP_ptr = &pEm->pSin_parts_ptr[2];
  pP_ptr->Size_x = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr->Size_y = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr->Size_z = 4096 - Em31_iki[pEm->Timer2];

  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->Size_x = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr->Size_y = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr->Size_z = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr[0].Size_x = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr[0].Size_y = 4096 - Em31_iki[pEm->Timer2];
  pP_ptr[0].Size_z = 4096 - Em31_iki[pEm->Timer2];
  pEm->Timer2++;
  pEm->Timer2 &= 0x3f;
}

void Em31_mv0b_br(void) {
}

void Em31_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  long Hit;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_MOT_LIFT_SLAM, 1, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Timer3 = 0;
      Spd_get(pEm, Kan, Seq, 0);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      pEm->Timer2 = 0;
      pEm->Timer1 = 0;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        EM31_FP(pEm)->At_timer = 10;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_FLINCH;
      }
      Add_speedXZ(pEm, 0);
      if (!pEm->Timer3) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
      }
      Em31_hand(pEm, &M);
      if (*pEm->pNow_seq & EM31_SEQ_ACTIVE) {
        EM31_FP(pEm)->Etc_flg |= EM31_ETC_NO_FLINCH;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        Sv0.vx = 0;
        Sv0.vy = 0;
        Sv0.vz = 0;
        Sv1.vx = 0;
        Sv1.vy = 500;
        Sv1.vz = 0;
        Hit = L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv0) ||
            L_pos_ckXZM(&M, (VECTOR *)&G.Player.Pos_x, 800, &Sv1);
        if (Hit && !G.Player.Damage_cnt) {
          Pl_life_down(30, LIFE_DOWN_NO_KILL);
          SET_ROUTINE(&G.Player, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          G.Player.Neck_flg |= NECK_FORWARD;
          G.Player.Damage_cnt |= DAMAGE_LOCK;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
          EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_NO_DM_COUNT;
          pEm->Timer2 = 5;
          Snd_se_enem(EM31_SE_HIT_B, pEm);
          Rumble_pulse(8, 0);
          Rumble_set(8, 250, 4);
        }
        Sv0.vx = 0;
        Sv0.vy = 1000;
        Sv0.vz = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        M.t[0] += Sv0.vx;
        M.t[1] += Sv0.vy;
        M.t[2] += Sv0.vz;
        Sca_get_ground((VECTOR *)M.t, 600, 0x8000, 1);
        if (Ground_in_flg) {
          pP_ptr = &pEm->pSin_parts_ptr[6];
          Sv0.vx = 0;
          Sv0.vy = 1000;
          Sv0.vz = 0;
          pP_ptr->Workm = M;
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vx += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vy += 128 - (Rnd() & 0xff);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vz += 64 - (Rnd() & 0x7f);
          Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          if (!pEm->Timer1) {
            Snd_se_enem(EM31_SE_SCRAPE, pEm);
            pEm->Timer1 = 7;
          }
        }
      }
      G.Status_flg &= ~STAT_QUAKE1;
      if (pEm->Timer1) {
        pEm->Timer1--;
        G.Status_flg |= STAT_QUAKE1;
      }
      if (pEm->Timer2) {
        pEm->Timer2--;
        Em31_hand(pEm, &M);
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 1256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Workm = M;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = 0;
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 4096), 0, &pP_ptr->Workm, &Sv0);
      }
      if (pEm->Move_cnt == 10 && !pEm->Timer3) {
        SET_MOTION(pEm, EM31_MOT_LUNGE, 0, 7, 0);
        pEm->Timer3 = 1;
      }
      break;
  }
}

void Em31_mv0c_br(void) {
}

void Em31_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 0, 0, 7, 0);
      pEm->pSin_parts_ptr[4].Poly_rgb = 0x404040;
      pEm->pSin_parts_ptr[5].Poly_rgb = 0x606060;
      pEm->Spd_x = 0;
      pEm->Spd_z = 0;
      pEm->Timer1 = 5;
      if (pEm->Sce_free0 & EM31_CUE_ROOM_EVENT_LUNGE) {
        pEm->Routine_2 = 1;
      }
      break;
    case 1:
      if (pEm->Move_cnt == 17) {
        pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_HIDE;
      }
      if (pEm->Move_cnt == 14) {
        pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_HIDE;
      }
      if (pEm->Move_cnt == 11) {
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_HIDE;
      }
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8))) {
        pEm->Routine_2 = 2;
        SET_MOTION(pEm, 1, 0, 7, 0);
        pEm->Timer0 = 10;
        pEm->Timer1 = 5;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt >= 11) {
        pEm->Spd_x += 70;
      }
      break;
    case 2:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 3;
        pEm->Spd_x = 0;
      }
      pEm->Pos_x += 16 - (Rnd() & 0x1f);
      pEm->Pos_z += 16 - (Rnd() & 0x1f);
      break;
    case 3:
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8))) {
        pEm->Routine_2 = 4;
        SET_MOTION(pEm, 1, 0, 7, 0);
      }
      Add_speedXZ(pEm, 0);
      pEm->Spd_x -= 4;
      if (pEm->Move_cnt == 25) {
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_HIDE;
      }
      if (pEm->Move_cnt == 30) {
        pEm->pSin_parts_ptr[5].Be_flg |= PARTS_HIDE;
      }
      break;
    case 4:
      pEm->Routine_2 = 0;
      pEm->pSin_parts_ptr[6].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[7].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
      break;
  }
}

long Em31_Tume_color(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pP;

  if (EM31_FP(pEm)->Etc_flg & EM31_ETC_CLAWS_TINTED) {
    return 0;
  }
  pP_ptr = pEm->pSin_parts_ptr;
  pP = &pP_ptr[6];
  pP->Be_flg |= PARTS_COLOR_CH;
  COLOR_CH_FP(pP)->Color1 = 0x40;
  COLOR_CH_FP(pP)->Color2 = 0x30;
  pP = &pP_ptr[7];
  pP->Be_flg |= PARTS_COLOR_CH;
  COLOR_CH_FP(pP)->Color1 = 0x40;
  COLOR_CH_FP(pP)->Color2 = 0x30;
  pP = &pP_ptr[8];
  pP->Be_flg |= PARTS_COLOR_CH;
  COLOR_CH_FP(pP)->Color1 = 0x40;
  COLOR_CH_FP(pP)->Color2 = 0x30;
  EM31_FP(pEm)->Etc_flg |= EM31_ETC_CLAWS_TINTED;
}

void Em31_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  SVECTOR Sv0;
  short Ck;
  MATRIX M;

  if (pEm->Routine_2 == 0) {
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    if (pEm->Type != 2) {
      Sv.vx = 0;
      Sv.vy = Ck;
      Sv.vz = 0;
      RotMatrix(&Sv, &M);
      Sv.vx = 200;
      Sv.vy = -200;
      Sv0.vx = (pEm->Spd_x << 2) + 300;
      Sv0.vy = 0;
      Sv0.vz = 0;
      if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
        Sv.vx = 150;
        Sv.vy = 700;
        Sv0.vx = (pEm->Spd_x << 1) + 150;
        Sv0.vy = 700;
      }
      ApplyMatrixSV(&M, &Sv, &Sv);
      Sv.vx += pP_ptr->Workm.t[0];
      Sv.vy += pP_ptr->Workm.t[1];
      Sv.vz += pP_ptr->Workm.t[2];
      ApplyMatrixSV(&M, &Sv0, &Sv0);
      Sv0.vx += pP_ptr->Workm.t[0];
      Sv0.vy += pP_ptr->Workm.t[1];
      Sv0.vz += pP_ptr->Workm.t[2];
      if (pEm->Routine_1 != ITEM_FLAMETHROWER && pEm->Routine_1 != ITEM_BOWGUN) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv);
        Sv.vy += 64 - (Rnd() & 0x3f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv0);
        Sv.vy += 64 - (Rnd() & 0x3f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv0);
        if (pEm->Routine_1 != ITEM_KNIFE) {
          Snd_se_enem(EM31_SE_HIT_A, pEm);
        }
      }
    } else {
      pP_ptr = pEm->pSin_parts_ptr;
      Sv.vx = 64 - (Rnd() >> 1);
      Sv.vy = 0;
      Sv.vz = 64 - (Rnd() >> 1);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() << 3) + 6096), Ck, &pP_ptr[5].Workm, &Sv);
      Sv.vy += 64 - (Rnd() & 0x3f);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &pP_ptr[5].Workm, &Sv);
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &pP_ptr[6].Workm, &Sv);
      Snd_se_enem(EM31_SE_HIT_B, pEm);
    }
    EM31_FP(pEm)->Me_r_0 = 1;
    EM31_FP(pEm)->Me_r_1 = 0;
    if (pEm->Routine_1 == ITEM_MAGNUM || pEm->Routine_1 == ITEM_CUSTOM_MAGNUM) {
      EM31_FP(pEm)->Mg_rout0 = 1;
    }
    if (DMG_IS_NEAR(pEm->Damage_no)) {
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
        Em31_bomdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Em31_rocketdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
        Em31_firedm(pEm);
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
        Em31_ryudm(pEm);
      }
    }
    if (pEm->Routine_1 == ITEM_SPARKSHOT) {
      Em31_spdm(pEm);
    }
    if (pEm->Routine_1 == ITEM_FLAMETHROWER && !EM31_FP(pEm)->Fire_c) {
      Em31_firedm(pEm);
      EM31_FP(pEm)->Fire_c = 45;
    }
    if (!(EM31_FP(pEm)->Etc_flg & EM31_ETC_LOW_LIFE) && pEm->Life < 200) {
      EM31_FP(pEm)->Dm_cnt = 50;
      EM31_FP(pEm)->Etc_flg |= EM31_ETC_LOW_LIFE;
    }
    if (EM31_FP(pEm)->Etc_flg & EM31_ETC_FLINCHING) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      Em31_dm00(pEm, Kan, Seq);
      return;
    }
    if (!(EM31_FP(pEm)->Etc_flg & EM31_ETC_NO_DM_COUNT)) {
      EM31_FP(pEm)->Dm_cnt += Em31_Dm_cnt[pEm->Routine_1 - 1];
      if (!(EM31_FP(pEm)->Etc_flg & EM31_ETC_DM_DECAY)) {
        EM31_FP(pEm)->Etc_flg |= EM31_ETC_DM_DECAY;
        EM31_FP(pEm)->Dm_timer0 = 15;
      }
    }
    if (EM31_FP(pEm)->Etc_flg & EM31_ETC_NO_FLINCH || EM31_FP(pEm)->Dm_cnt < 12) {
      *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
      Em31_Move(pEm, Kan, Seq);
      return;
    }
    EM31_FP(pEm)->Dm_cnt = 0;
    EM31_FP(pEm)->Dm_timer0 = 0;
    EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_DM_DECAY;
  }
  Em31_dm00(pEm, Kan, Seq);
}

void Em31_firedm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x3af8), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[5];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[15];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[13];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[10];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[3];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

void Em31_ryudm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[5];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[15];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[10];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

void Em31_bomdm(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1bb8), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[15];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x830), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[15];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x448), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[4];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x448), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

void Em31_rocketdm(ENEMY_WORK *pEm) {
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
  pP_ptr = &pEm->pSin_parts_ptr[10];
  Esp_call(ESP_BIT(ESP_FIRE, 0x4, (Rnd() & 0xff) * 4 + 0x1fa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[2];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
  pP_ptr = &pEm->pSin_parts_ptr[0];
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() & 0xff) * 4 + 0x17d0), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

void Em31_spdm(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;
  PARTS_W *pParts;

  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = -472 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 6096), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 7096), pEm->Cdir_y, &pP_ptr[0].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 7096), pEm->Cdir_y, &pP_ptr[1].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 5096), pEm->Cdir_y, &pP_ptr[12].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 5096), pEm->Cdir_y, &pP_ptr[13].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 5096), pEm->Cdir_y, &pP_ptr[10].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 5096), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);
  pP_ptr = pEm->pSin_parts_ptr;
  Sv.vx = 128 - Rnd();
  Sv.vy = 128 - Rnd();
  Sv.vz = 128 - Rnd();
  Esp_call(ESP_BIT(ESP_SPARK, 0x0, (Rnd() << 3) + 5096), pEm->Cdir_y, &pP_ptr[16].Workm, &Sv);
  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() << 2) + 0x1000), pEm->Cdir_y, &pParts[1].Workm, 0);
  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() << 2) + 0x1000), pEm->Cdir_y, &pParts[12].Workm, 0);
  pParts = pEm->pSin_parts_ptr;
  Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, (Rnd() << 2) + 0x1000), pEm->Cdir_y, &pParts[4].Workm, 0);
}

void Em31_mgdm(ENEMY_WORK *pEm) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  SVECTOR Sv2;
  MATRIX M;
  PARTS_W *pP_ptr;
  short Dir;

  switch (EM31_FP(pEm)->Mg_rout0) {
    case 1:
      EM31_FP(pEm)->Mg_rout0 = 2;
      EM31_FP(pEm)->Mg_timer0 = 0;
      EM31_FP(pEm)->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    case 2:
      Sv0.vx = 0;
      Sv0.vy = Dir = EM31_FP(pEm)->Mg_dir;
      Sv0.vz = 0;
      RotMatrix(&Sv0, &M);
      Sv0.vx = -(EM31_FP(pEm)->Mg_timer0 * 100);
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
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM31_FP(pEm)->Mg_timer0 == 1) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x17d0), Dir + 2048, &GsIDMATRIX, &Sv0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0xc18), Dir + 2048, &GsIDMATRIX, &Sv0);
      }
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 1);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 1);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 3 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 3 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + (Sv2.vx << 2);
      Sv0.vz = pEm->Pos_z + Sv1.vz + (Sv2.vz << 2);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 5 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 5 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 6;
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 6;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 1628 - EM31_FP(pEm)->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);
      EM31_FP(pEm)->Mg_timer0++;
      Sv0.vx = pEm->Pos_x + Sv1.vx + Sv2.vx * 7 - (short)(Rnd() - 128);
      Sv0.vz = pEm->Pos_z + Sv1.vz + Sv2.vz * 7 - (short)(Rnd() - 128);
      Esp_call(ESP_BIT(ESP_BLOOD, 1 - (Rnd() & 1), 1628 - EM31_FP(pEm)->Mg_timer0 * 30 - Rnd()), Dir, &GsIDMATRIX,
               &Sv0);
      if (EM31_FP(pEm)->Mg_timer0++ > 16) {
        EM31_FP(pEm)->Mg_rout0 = 0;
      }
      break;
    case 0:
      break;
  }
}

void Em31_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((4 - Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) << 24) + 0x300;
      pEm->Routine_2 = 1;
      Snd_se_enem(EM31_SE_GROWL, pEm);
      EM31_FP(pEm)->ikaku_num++;
      EM31_FP(pEm)->Etc_flg |= EM31_ETC_FLINCHING;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 15) {
        if (pEm->Routine_1 == ITEM_SPARKSHOT) {
          Em31_spdm(pEm);
        }
        SET_ROUTINE(pEm, RT_MOVE, EM31_MV_WALK, 0, 0);
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_FLINCHING;
      }
      break;
  }
}

void Em31_dm01(void) {
}

void Em31_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  MATRIX M;

  Em31_die00(pEm, Kan, Seq);
}

void Em31_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv1;
  MATRIX M;
  uchar Ck;
  KAGE_WORK *pKage = pEm->pKage_work;
  SVECTOR Sv;
  PARTS_W *pParts;
  PARTS_W *pParts2;

  switch (pEm->Routine_2) {
    case 0:
      {
        PARTS_W *pParts;

        pParts = &pEm->pSin_parts_ptr[1];
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
        Sv.vx = 0;
        Sv.vy = Ck;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 100;
        Sv.vy = 0;
        if (DMG_ZONE(pEm->Damage_no) == DMG_ZONE_LOW) {
          Sv.vx = 100;
          Sv.vy = 700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pParts->Workm.t[0];
        Sv.vy += pParts->Workm.t[1];
        Sv.vz += pParts->Workm.t[2];
      }
      if (pEm->Routine_1 != ITEM_FLAMETHROWER) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv);
        Sv.vy += 64 - (Rnd() & 0x3f);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 3) + 6096), Ck, &GsIDMATRIX, &Sv);
      }
      if (pEm->Routine_1 == ITEM_MAGNUM || pEm->Routine_1 == ITEM_CUSTOM_MAGNUM) {
        EM31_FP(pEm)->Mg_rout0 = 1;
      }
      if (DMG_IS_NEAR(pEm->Damage_no)) {
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE) {
          Em31_bomdm(pEm);
        }
        if (pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
          Em31_rocketdm(pEm);
        }
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME) {
          Em31_firedm(pEm);
        }
        if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID) {
          Em31_ryudm(pEm);
        }
      }
      if (pEm->Routine_1 == ITEM_SPARKSHOT) {
        Em31_spdm(pEm);
      }
      if (pEm->Routine_1 == ITEM_FLAMETHROWER) {
        Em31_firedm(pEm);
      }
      if (!(EM31_FP(pEm)->Etc_flg & EM31_ETC_MUTATED)) {
        pEm->Life = 10;
        *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
        break;
      }
      SET_MOTION(pEm, EM31_MOT_DIE_FORWARD, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      EM31_FP(pEm)->Etc_flg |= (EM31_ETC_NO_DM_COUNT | EM31_ETC_DEAD);
      EM31_FP(pEm)->Me_r_0 = 2;
      EM31_FP(pEm)->Me_r_1 = 0;
      Em_dead_flg_on(pEm);
      pEm->Neck_flg |= NECK_NO_YAW;
    case 1:
      if (pEm->Move_cnt < 15) {
        PARTS_W *pParts;

        pParts = pEm->pSin_parts_ptr;
        Sv.vx = 64 - (Rnd() >> 1);
        Sv.vy = 0;
        Sv.vz = 64 - (Rnd() >> 1);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, 0xc00), Rnd() << 4, &pParts[3].Workm, &Sv);
      }
      if (pEm->Move_cnt >= 81 && pEm->Move_cnt < 109) {
        if (pEm->Move_cnt == 81) {
          Snd_se_enem(EM31_SE_GROWL, pEm);
        }

        pParts = pEm->pSin_parts_ptr;
        Sv.vx = 64 - (Rnd() >> 1);
        Sv.vy = -200;
        Sv.vz = 64 - (Rnd() >> 1);
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, 0xc00), Rnd() << 4, &pParts[3].Workm, &Sv);

        pParts2 = pEm->pSin_parts_ptr;
        Sv.vx = 256 - Rnd() * 2;
        Sv.vy = 212 - Rnd() * 4;
        Sv.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, Rnd() & 1, 0x17b8), Rnd() << 4, &pParts2[2].Workm, &Sv);
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_2 = 2;
        EM31_FP(pEm)->Etc_flg &= ~EM31_ETC_BREATHING;
        pEm->Be_flg |= BE_NO_OBA;
        EM31_FP(pEm)->Me_r_0 = 0;
        EM31_FP(pEm)->Me_r_1 = 0;
        pEm->Timer0 = 210;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      if (pKage->Prim[0].r0 != 16) {
        pKage->Prim[0].r0--;
        pKage->Prim[1].r0--;
      }
      if (*(ulong *)&pKage->Prim[1].r0 & 1) {
        *(ulong *)&pKage->Prim[0].r0 += RGBC(0, 1, 1, 0);
        *(ulong *)&pKage->Prim[1].r0 += RGBC(0, 1, 1, 0);
        pKage->Prim[0].code = 1;
      }
      if (pEm->Timer0) {
        pKage->Half_x += 5;
        pKage->Half_z += 5;
        pEm->Timer0--;
      }
      break;
  }
}

void Em31_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em31_sce[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_sce00(void) {
}

void Em31_Dead(void) {
}

void Pldamege_Em131(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em31_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_PLMOT_LIFT_SLAM, 0, 3, 0);
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Neck_flg = NECK_OFF;
      Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), &pEm->Pos_x);
    case 1:
      pEm->Move_cnt = 0;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      Goto00(pEm, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z, 0x100);
      break;
  }
}

void Pldie_Em131(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldie_Em31_tbl[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em31_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM31_PLMOT_LIFT_SLAM, 0, 7, 0);
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg = NECK_OFF;
      pEm->Routine_2 = 1;
      Rumble_pulse(30, 0);
      Rumble_set(15, 120, 15);
    case 1:
      if (pEm->Move_cnt == 10) {
        Snd_se_stad(SE_BIT(SE_CORE, 3, SE_3D), &pEm->Pos_x);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 48;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_COLOR_CH;
        COLOR_CH_FP(pP_ptr)->Color1 = 96;
        COLOR_CH_FP(pP_ptr)->Color2 = 0x101030;
        Rumble_set(10, 250, 0);
        Rumble_ramp(30, 250, 110, 10);
        Rumble_set(40, 110, 40);
        Rumble_pulse(8, 10);
        Rumble_pulse(3, 20);
        Rumble_pulse(2, 25);
        Rumble_pulse(3, 30);
        Rumble_pulse(3, 35);
        Rumble_pulse(5, 40);
        Rumble_pulse(3, 55);
        Rumble_pulse(3, 70);
      }
      G.Player.Cdir_y += 0x800;
      Null_pos_set(pEm, Kan, Seq, 0);
      G.Player.Cdir_y -= 0x800;
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Move_cnt >= 7 && !(pEm->Move_cnt & 3)) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 200;
        Sv0.vy = 328 - Rnd();
        Sv0.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
      }
      if (pEm->Move_cnt == 89 || pEm->Move_cnt == 98) {
        Snd_se_walk(2, 0, pEm);
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = 128 - Rnd();
        Sv0.vy = 328 - Rnd();
        Sv0.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, (Rnd() << 2) + 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv0);
        Sv0.vx = 128 - Rnd();
        Sv0.vy = 328 - Rnd();
        Sv0.vz = 128 - Rnd();
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, (Rnd() << 2) + 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv0);
        Rumble_pulse(3, 0);
        Rumble_set(6, 250, 0);
        if (pEm->Move_cnt == 98) {
          Rumble_ramp(60, 250, 0, 6);
        }
      }
      break;
    case 2:
      pEm->Timer0 = 30;
      pEm->Routine_2 = 3;
    case 3:
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      break;
  }
}

void Em31_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  char Tbl0[3] = {2, 46, 54};
  char Tbl1[15] = {14, 23, 26, 28, 29, 30, 31, 32, 41, 42, 43, 44, 45, 46, 48};
  short Tmp_t;
  short Tmp_y;

  Tmp_t = Em31_me_tate_a;
  Tmp_y = Em31_me_yoko_a;
  if (Em31_me_tate > Em31_me_tate_d) {
    Em31_me_tate_a = -1;
  }
  if (Em31_me_tate < Em31_me_tate_d) {
    Em31_me_tate_a = 1;
  }
  if (Em31_me_yoko > Em31_me_yoko_d) {
    Em31_me_yoko_a = -1;
  }
  if (Em31_me_yoko < Em31_me_yoko_d) {
    Em31_me_yoko_a = 1;
  }
  if (-Em31_me_tate_a == Tmp_t) {
    Em31_me_tate_mv = Em31_me_tate_mv * 2 / 3;
  }
  if (-Em31_me_yoko_a == Tmp_y) {
    Em31_me_yoko_mv = Em31_me_yoko_mv * 2 / 3;
  }
  if (Em31_me_tate == Em31_me_tate_d && Abs(Em31_me_tate_mv) < 3) {
    Em31_me_tate = Em31_me_tate_d;
    Em31_me_tate_a = 0;
    Em31_me_tate_mv = 0;
  }
  if (Em31_me_yoko == Em31_me_yoko_d && Abs(Em31_me_yoko_mv) < 3) {
    Em31_me_yoko = Em31_me_yoko_d;
    Em31_me_yoko_a = 0;
    Em31_me_yoko_mv = 0;
  }
  Em31_me_tate_mv += Em31_me_tate_a;
  Em31_me_yoko_mv += Em31_me_yoko_a;
  Tmp_t = Em31_me_tate;
  Tmp_y = Em31_me_yoko;
  Em31_me_tate += Em31_me_tate_mv;
  Em31_me_yoko += Em31_me_yoko_mv;
  if (Em31_me_tate > 8) {
    Em31_me_tate = 8;
  }
  if (Em31_me_tate < -8) {
    Em31_me_tate = -8;
  }
  if (Em31_me_yoko > 8) {
    Em31_me_yoko = 8;
  }
  if (Em31_me_yoko < -8) {
    Em31_me_yoko = -8;
  }
  Tmp_t = Em31_me_tate - Tmp_t;
  Tmp_y = Em31_me_yoko - Tmp_y;
  Texture_Move_uv(pP_ptr, Tmp_y, Tmp_t, Me_tex_no);
}

void Em31_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  (*Em31_core_me_sa_tbl[EM31_FP(pEm)->Me_r_0])(pEm, pP_ptr);
}

void Em31_core_mv00(void) {
}

void Em31_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM31_FP(pEm)->Me_r_1) {
    case 0:
      SA_DAT(pP_ptr)[6] += 1024;
      if (SA_DAT(pP_ptr)[6] > 4096) {
        SA_DAT(pP_ptr)[6] = 4096;
        EM31_FP(pEm)->Me_r_1 = 1;
        EM31_FP(pEm)->Me_timer0 = 0;
        Em31_me_yoko_d = 7 - Rnd() % 14;
        Em31_me_tate_d = 7 - Rnd() % 14;
      }
      break;
    case 1:
      SA_DAT(pP_ptr)[6] -= EM31_FP(pEm)->Me_timer0;
      EM31_FP(pEm)->Me_timer0 += 100;
      if (SA_DAT(pP_ptr)[6] < 0) {
        SA_DAT(pP_ptr)[6] = 0;
        EM31_FP(pEm)->Me_r_0 = 0;
        EM31_FP(pEm)->Me_r_1 = 0;
        Em31_me_yoko_d = 0;
        Em31_me_tate_d = 0;
      }
      break;
  }
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em31_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  switch (EM31_FP(pEm)->Me_r_1) {
    case 0:
      SA_DAT(pP_ptr)[6] += 1024;
      if (SA_DAT(pP_ptr)[6] > 3072) {
        SA_DAT(pP_ptr)[6] = 3072;
        EM31_FP(pEm)->Me_r_1 = 1;
        EM31_FP(pEm)->Me_timer0 = 0;
        EM31_FP(pEm)->Me_timer1 = 3;
      }
      break;
    case 1:
      SA_DAT(pP_ptr)[6] -= 500;
      EM31_FP(pEm)->Me_timer0 += 100;
      if (--EM31_FP(pEm)->Me_timer1 == -1) {
        EM31_FP(pEm)->Me_timer1 = 3;
        EM31_FP(pEm)->Me_r_1 = 2;
      }
      break;
    case 2:
      SA_DAT(pP_ptr)[6] += 500;
      EM31_FP(pEm)->Me_timer0 -= 100;
      if (--EM31_FP(pEm)->Me_timer1 == -1) {
        EM31_FP(pEm)->Me_timer1 = 3;
        EM31_FP(pEm)->Me_r_1 = 1;
      }
      break;
  }
  Em31_me_yoko_d = 7 - Rnd() % 15;
  Em31_me_tate_d = 7 - Rnd() % 15;
  Sa_parts_allmv(pEm, pP_ptr);
}

void Em31_hand(ENEMY_WORK *pEm, MATRIX *pM) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix(&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr[0].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[1].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[2].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[4].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[5].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[6].M, pM);
}

void Em31_hand_left(ENEMY_WORK *pEm, MATRIX *pM) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix(&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr[0].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[1].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[2].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[9].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[10].M, pM);
  CompM(pM, (MATRIX *)pP_ptr[11].M, pM);
}
