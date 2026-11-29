#include "common/common.h"
#include "block18/em27.h"

typedef struct { uchar v[4]; } EM27_KAM_T;

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em27_routine_0[8])() = {Em27_Init, Em27_Move, Em27_Damage, Em27_Die, Em27_Scenario, 0, 0, Em27_Dead};
void (*Em27_mv_br_type00[8])() = {Em27_mv00_br, Em27_mv01_br, Em27_mv02_br, Em27_mv03_br, Em27_mv04_br, Em27_mv05_br,
                                  Em27_mv06_br, Em27_mv07_br};
void (*Em27_mv_type00[8])() = {Em27_mv00, Em27_mv01, Em27_mv02, Em27_mv03, Em27_mv04, Em27_mv05, Em27_mv06, Em27_mv07};
void (*Em27_die[18])() = {Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00,
                          Em27_die00, Em27_die00,
                          Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00, Em27_die00,
                          Em27_die00, Em27_die00};
void (*Pldamage_Em27_tbl[1])() = {Em27_pldm00};
void (*Pldie_Em27_tbl[1])() = {0};

void Em127(ENEMY_WORK *pEm) {
  SVECTOR Sv;

  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    (*Em27_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    EM27_FP(pEm)->Drf_0 = EM27_FP(pEm)->Drf_1;
    EM27_FP(pEm)->Drf_1 = EM27_FP(pEm)->Drf_2;
    EM27_FP(pEm)->Drf_2 = EM27_FP(pEm)->Drf_3;
    EM27_FP(pEm)->Drf_3 = EM27_FP(pEm)->Drf_4;
    EM27_FP(pEm)->Drf_4 = EM27_FP(pEm)->Drf_3;
    EM27_FP(pEm)->Drf_3 = EM27_FP(pEm)->Drf_6;
    EM27_FP(pEm)->Drf_6 = EM27_FP(pEm)->Drf_7;
    EM27_FP(pEm)->Drf_7 = pEm->Cdir_y;
    Em_seq_sound(pEm);
    Oba_set_ofs(pEm, (VECTOR *)&pEm->Pos_x);
    Sca_ck_em(pEm, 0x400);
  }
}

void Em27_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  SVECTOR Sv1;
  ulong i;
  MATRIX M;

  SET_ROUTINE(pEm, RT_MOVE, EM27_MV_NONE, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->Spd_x = 150;
  pEm->Life = (Rnd() & 1) + 1;
  pEm->Neck_flg = 0;
  pEm->Neck_no = 0;
  pEm->Spd_x = 80;
  pEm->Be_flg |= BE_BLOOD(1);
  EM27_FP(pEm)->Etc_flg = 0;
  pEm->Type |= TYPE_NO_TARGET;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -200;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 200;
  pEm->Atd[0].At_h = 200;
  pEm->Atd[0].At_d = 200;
  pEm->Atd[0].W = 200;
  pEm->Atd[0].D = 200;
  pEm->nOba = 1;
  pEm->Be_flg |= BE_NO_OBA;
  pEm->Eff_at_r = 300;
  pEm->Be_flg |= BE_JTG_LOW;
  SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0x12c0190, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  if ((pEm->Type & 0xfff) == EM27_TYPE_HIDDEN) {
    pEm->Be_flg &= ~BE_JTG_LOW;
    pEm->Type |= TYPE_SCE;
    pEm->nOba = 0;
    pEm->pKage_work->Be_flg |= KAGE_HIDE;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 10; i != 0; i--) {
      pP_ptr->Be_flg |= PARTS_HIDE;
      pP_ptr++;
    }
  }
  if ((pEm->Type & 0xfff) == EM27_TYPE_EMERGE) {
    pEm->Routine_1 = EM27_MV_EMERGE;
    pEm->Routine_2 = 0;
    G.pEnemy[2]->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.pEnemy[2]->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pEm->Be_flg &= ~BE_JTG_LOW;
    pEm->Type |= TYPE_SCE;
    pEm->nOba = 0;
    pEm->pKage_work->Be_flg |= KAGE_HIDE;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 10; i != 0; i--) {
      pP_ptr->Be_flg |= PARTS_HIDE;
      pP_ptr++;
    }
  }
  if ((pEm->Type & 0xfff) == EM27_TYPE_SPAWN) {
    pEm->Routine_1 = EM27_MV_SPAWN;
    pEm->Be_flg &= ~BE_JTG_LOW;
    pEm->pSin_parts_ptr[4].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[5].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[6].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[7].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[9].Be_flg |= PARTS_HIDE;
    pEm->pSin_parts_ptr[1].Be_flg |= PARTS_HIDE;
    pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[4];
    Sv.vx = 0;
    Sv.vy = 50;
    Sv.vz = 0;
    ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
    pEm->Pos_x = Sv.vx + pP_ptr->Workm.t[0];
    pEm->Pos_y = Sv.vy + pP_ptr->Workm.t[1];
    pEm->Pos_z = Sv.vz + pP_ptr->Workm.t[2];
    pEm->Be_flg |= BE_SCALE;
    pEm->Size = 0x800;
    pEm->Damage_cnt = DAMAGE_LOCK;
  }
  if ((pEm->Type & 0xfff) == EM27_TYPE_CRAWL) {
    pEm->Routine_1 = EM27_MV_CRAWL;
    pEm->Life = (Rnd() & 1) + 2;
  }
  G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em127;
  G.pPldie_Em[pEm->Id - 16] = Pldie_Em127;
}

void Em27_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em27_Move_type00(pEm, Kan, Seq);
}

void Em27_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em27_mv_br_type00[pEm->Routine_1])(pEm);
  (*Em27_mv_type00[pEm->Routine_1])(pEm, Kan, Seq);
}

void Em27_mv00_br(void) {
}

void Em27_mv00(void) {
}

void Em27_mv01_br(ENEMY_WORK *pEm) {
  ulong LL;
  short Ck;

  LL = pEm->L_pl;
  Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 128);
  if (LL < 3000 && Ck == 0) {
    SET_ROUTINE(pEm, RT_MOVE, EM27_MV_LEAP, 0, 0);
  }
}

void Em27_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Add;
  SVECTOR Sv;
  SVECTOR Sv1;
  MATRIX M;

  if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_WALK))) {
    SET_ROUTINE(pEm, RT_DIE, 1, 1, 0);
    pEm->Damage_no = 0;
    pEm->Spd_x = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x1fa0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + (EM27_MOT_TWITCH << 24);
    pEm->Timer0 = 0;
    Rumble_pulse(1, 0);
    Rumble_set(5, 80, 0);
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 15, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Timer1 = 0;
      pEm->Timer2 = 0;
      pEm->Timer0 = (Rnd() & 0x1f) + 20;
    case 1:
      pEm->Spd_x -= 10;
      if (pEm->Spd_x < 30) {
        pEm->Spd_x = 30;
      }
      if (pEm->Spd_x > 120) {
        pEm->Spd_x -= 30;
      }
      if (pEm->Timer2-- == 0) {
        pEm->Timer2 = (Rnd() & 0xf) + 10;
        pEm->Timer3 = (uchar)pEm->Timer2 >> 1;
      }
      if (pEm->Timer2 > pEm->Timer3) {
        pEm->Spd_x += pEm->Timer2 * 3;
      } else {
        pEm->Spd_x -= 20;
      }
      Add = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 16);
      if (!(Rnd() & 3)) {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, (Rnd() & 1) * -32);
      }
      if (Add > 0) {
        pEm->Timer1 += 4;
        if (pEm->Timer1 < -64) {
          pEm->Timer1 += 8;
        }
        if (pEm->Timer1 < -128) {
          pEm->Timer1 += 16;
        }
        if (pEm->Timer1 < -256) {
          pEm->Timer1 += 16;
        }
      }
      if (Add < 0) {
        pEm->Timer1 -= 4;
        if (pEm->Timer1 > -64) {
          pEm->Timer1 -= 8;
        }
        if (pEm->Timer1 > 128) {
          pEm->Timer1 -= 16;
        }
        if (pEm->Timer1 > 256) {
          pEm->Timer1 -= 16;
        }
      }
      pEm->Cdir_y += pEm->Timer1;
      Sv.vx = 0;
      Sv.vy = EM27_FP(pEm)->Drf_0;
      Sv.vz = 0;
      RotMatrix(&Sv, &M);
      Sv.vx = pEm->Spd_x;
      Sv.vy = 0;
      Sv.vz = 0;
      ApplyMatrixSV(&M, &Sv, &Sv1);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Pos_x += Sv1.vx;
      pEm->Pos_z += Sv1.vz;
      if (pEm->Timer0) {
        pEm->Timer0--;
      }
      if (!pEm->Timer0) {
        if (Rnd() & 1) {
          SET_ROUTINE(pEm, RT_MOVE, EM27_MV_REAR_UP, 0, 0);
          if (Rnd() & 1) {
            SET_ROUTINE(pEm, RT_MOVE, EM27_MV_LUNGE, 0, 0);
          }
        }
        pEm->Timer0 = (Rnd() & 0x1f) + 20;
      }
      break;
  }
}

void Em27_mv02_br(void) {
}

void Em27_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_LEAP, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_y = -180;
      pEm->Spd_x += 200;
      if (pEm->Spd_x > 300) {
        pEm->Spd_x = 300;
      }
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 40);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Add_speedXYZ(pEm, 0, 0);
      pEm->Spd_y += pEm->Timer0 * 15;
      if (pEm->Spd_y > 0 && pEm->Timer1 == 0) {
        pEm->Timer1 = 1;
        SET_MOTION(pEm, EM27_MOT_FALL, 0, 7, 0);
      }
      pEm->Timer0++;
      if (pEm->Pos_y > pEm->Ground) {
        pEm->Pos_y = pEm->Ground;
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        pEm->Spd_x -= 150;
        if (Rnd() & 1) {
          SET_ROUTINE(pEm, RT_MOVE, EM27_MV_LUNGE, 0, 0);
        }
      }
      if (pEm->L_pl < 700 && G.Player.Damage_cnt == 0) {
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CLING, 0, 0);
      }
  }
}

void Em27_mv03_br(void) {
}

void Em27_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  SVECTOR Sv;
  SVECTOR Sv1;
  uchar Em27_mv03_tbl[8] = {
    EM27_MOT_WRITHE_A, EM27_MOT_WRITHE_A, EM27_MOT_WRITHE_B, EM27_MOT_WRITHE_A,
    EM27_MOT_WRITHE_B, EM27_MOT_WRITHE_B, EM27_MOT_WRITHE_A, EM27_MOT_WRITHE_B,
  };
  PARTS_W *pP_ptr;
  ulong i;
  MATRIX M;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_WRITHE_A, 0, 7, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 5;
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Sce_free0 & EM27_CUE_EMERGE) {
        G.pEnemy[2]->Routine_0 = RT_SPECIAL;
        G.pEnemy[2]->Routine_1 = 0;
        G.pEnemy[2]->Routine_2 = 0;
        pEm->Routine_2 = 2;
        pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_HIDE;
        pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_HIDE;
      }
      break;
    case 2:
      if (--pEm->Timer0 == -1) {
        pEm->Move_no = Em27_mv03_tbl[Rnd() & 7];
        pEm->Hokan_flg = 7;
        pEm->Timer0 = (Rnd() & 7) + 8;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x7d0), pEm->Cdir_y, &pEm->pSin_parts_ptr[4].Workm, 0);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Sv0.vx = 0;
      Sv0.vy = -400;
      Sv0.vz = -200;
      ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
      pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
      pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
      pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];
      pEm->Cdir_y = G.pEnemy[2]->Cdir_y;
      break;
    case 3:
      pEm->pSin_parts_ptr[5].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[6].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[7].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[8].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[9].Be_flg |= PARTS_HIDE;
      pEm->Routine_2 = 4;
      SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 0, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 4:
      break;
    case 5:
      pEm->Routine_2 = 6;
      SET_MOTION(pEm, EM27_MOT_BURST_OUT, 0, 7, 0);
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 10; i != 0; i--) {
        pP_ptr->Be_flg &= ~PARTS_HIDE;
        pP_ptr++;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
    case 6:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, EM27_MOT_HANG_HEAD_UP, 0, 7, 0);
        pEm->Routine_2 = 8;
      }
      pEm->Timer0 += pEm->Spd_x;
      pEm->Timer1 += pEm->Spd_y;
      Sv0.vx = pEm->Timer0 + 100;
      Sv0.vy = pEm->Timer1;
      Sv0.vz = -100;
      ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
      pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
      pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
      pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];
      pEm->Cdir_y = G.pEnemy[2]->Cdir_y;
      break;
    case 7:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Sv0.vx = pEm->Timer0 + 100;
      Sv0.vy = pEm->Timer1;
      Sv0.vz = -100;
      ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
      pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
      pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
      pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];
      pEm->Cdir_y = G.pEnemy[2]->Cdir_y;
      break;
    case 8:
      pEm->Spd_y = 100;
      pEm->Spd_x = 300;
      pEm->Spd_z = 0;
      pEm->Timer0 = 0;
      pEm->Routine_2 = 9;
      SET_MOTION(pEm, EM27_MOT_FALL, 0, 7, 0);
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5000), pEm->Cdir_y, &pP_ptr->Workm, 0);
    case 9:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Add_speedXYZ(pEm, 0, 0);
      pEm->Spd_y += pEm->Timer0 * 15;
      pEm->Timer0++;
      if (pEm->Pos_y > pEm->Ground) {
        pEm->Pos_y = pEm->Ground;
        pEm->Routine_2 = 10;
      }
      break;
    case 10:
      SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 15, 0);
      pEm->Routine_2 = 11;
      pEm->Spd_x = 80;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Timer1 = 0;
      pEm->Timer2 = 0;
      pEm->Timer0 = (Rnd() & 0x1f) + 20;
    case 11:
      Goto00(pEm, pEm->Sce_free0, pEm->Sce_free1, 16);
      if (pEm->Spd_x < 60) {
        pEm->Spd_x = 60;
      }
      if (pEm->Spd_x > 150) {
        pEm->Spd_x -= 30;
      }
      if (--pEm->Timer2 == -1) {
        pEm->Timer2 = 10;
        pEm->Timer3 = 5;
      }
      if (pEm->Timer2 > pEm->Timer3) {
        pEm->Spd_x += pEm->Timer2 * 4;
      } else {
        pEm->Spd_x -= 40;
      }
      Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
      Sv.vx = 0;
      Sv.vy = EM27_FP(pEm)->Drf_0;
      Sv.vz = 0;
      RotMatrix(&Sv, &M);
      Sv.vx = pEm->Spd_x;
      Sv.vy = 0;
      Sv.vz = 0;
      ApplyMatrixSV(&M, &Sv, &Sv1);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Pos_x += Sv1.vx;
      pEm->Pos_z += Sv1.vz;
      break;
  }
}

void Em27_mv04_br(void) {
}

static const EM27_KAM_T Em27_kam_init = {{EM27_SE_BITE_A, EM27_SE_BITE_B, EM27_SE_BITE_C, EM27_SE_BITE_D}};

void Em27_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv0;
  MATRIX M;
  ushort Rot;
  long x;
  long z;
  long i;
  PARTS_W *pP_ptr;
  EM27_KAM_T Em27_kam = Em27_kam_init;
  PARTS_W *pP;
  PARTS_W *pP2;
  long Y;
  PARTS_W *pP3;

  if (pEm->Routine_2 < 9 && (G.Room_enemy_flg & 1)) {
    pEm->Routine_2 = 9;
  }
  if (pEm->Routine_2 < 9 && (G.Player.Damage_cnt & DAMAGE_LOCK)) {
    pEm->Routine_2 = 9;
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_CLIMB, 0, 3, 0);
      pEm->Routine_2 = 1;
      EM27_FP(pEm)->Dir_h = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);
      EM27_FP(pEm)->Dir_h = (EM27_FP(pEm)->Dir_h - G.Player.Cdir_y) & 0xfff;
      pEm->Timer0 = 64 - ((Rnd() & 1) << 7);
      EM27_FP(pEm)->Hajiki = (Rnd() & 0x3f) + 390;
      EM27_FP(pEm)->Etc_flg &= ~EM27_ETC_DIE_ON_LANDING;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Rumble_set(8, 80, 0);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Em27_pl_on(pEm, 300, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      EM27_FP(pEm)->Dir_h += pEm->Timer0;
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
      pEm->Pos_y -= 150;
      Y = pEm->Pos_y - 300;
      Rot = abs(G.Player.pSin_parts_ptr->Workm.t[1] - Y);
      if (Rot < 300) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      pEm->Timer0 = (Rnd() & 0x1f) + 60;
      pEm->Timer1 = 4;
      pEm->Timer2 = 7;
      pEm->Timer3 = 8;
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Em27_pl_on(pEm, 300, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 4;
      }
      pEm->Pos_y -= 3;
      EM27_FP(pEm)->Dir_h += pEm->Timer1;
      pEm->Timer1 += pEm->Timer3;
      if (--pEm->Timer2 == -1) {
        pEm->Timer2 = 15;
        pEm->Timer3 *= -1;
      }
      EM27_FP(pEm)->Hajiki -= Em27_gacha_ch() * 16;
      if (EM27_FP(pEm)->Hajiki < 0) {
        pEm->Routine_2 = 9;
        pEm->Cdir_y += 0x800;
      }
      break;
    case 4:
      pEm->Timer0 = (Rnd() & 0xf) + 15;
      pEm->Routine_2 = 5;
      if (Rnd() & 1) {
        Snd_se_enem(EM27_SE_ATTACK, pEm);
      }
      pEm->Timer3 = 0;
      Rumble_set(8, 100, 0);
    case 5:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (--pEm->Timer0 == -1) {
        if (G.Player.Routine_0 != RT_EM_DAMAGE) {
          G.Player.Routine_0 = RT_EM_DAMAGE;
          G.Player.Routine_1 = EM27_PL_CLING;
          G.Player.Routine_2 = 0;
        }
        G.Player.pEnemy_ptr = pEm;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pEm->Timer3 = 0x84;
      }
      if (pEm->Timer3 & 0x80) {
        if (!(--pEm->Timer3 & 0x7f)) {
          pEm->Routine_2 = 6;
        }
      }
      Em27_pl_on(pEm, 300, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
      EM27_FP(pEm)->Hajiki -= Em27_gacha_ch() * 16;
      if (EM27_FP(pEm)->Hajiki < 0) {
        pEm->Routine_2 = 9;
        pEm->Cdir_y += 0x800;
      }
      break;
    case 6:
      Rot = (0x340 - EM27_FP(pEm)->Dir_h) & 0xfff;
      pEm->Timer1 = 320;
      if (Rot < 0x280) {
        pEm->Timer1 = 0;
        EM27_FP(pEm)->Dir_h = 0x200;
      }
      EM27_FP(pEm)->Dir_h -= pEm->Timer1;
      if (Rot <= 0x800) {
        EM27_FP(pEm)->Dir_h += pEm->Timer1 << 1;
      }
      pEm->Pos_y -= 200;
      Rot = abs(G.Player.pSin_parts_ptr[8].Workm.t[1] - pEm->Pos_y);
      if (Rot < 200) {
        pEm->Routine_2 = 7;
      }
      Em27_pl_on(pEm, 300, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
      EM27_FP(pEm)->Hajiki -= Em27_gacha_ch() * 16;
      if (EM27_FP(pEm)->Hajiki < 0) {
        pEm->Routine_2 = 9;
        pEm->Cdir_y += 0x800;
      }
      break;
    case 7:
      SET_MOTION(pEm, EM27_MOT_BITE, 0, 7, 0);
      pEm->Routine_2 = 8;
      pEm->Timer0 = (Rnd() & 0xf) + 45;
      if (--pEm->Life < 0) {
        EM27_FP(pEm)->Etc_flg |= EM27_ETC_DIE_ON_LANDING;
      }
      if (Pl_life_down(10, LIFE_DOWN_CAN_KILL) == LIFE_DEAD) {
        pEm->Routine_2 = 11;
        G.System_flg |= SYS_EM_KILL;
        G.Player.Damage_cnt |= DAMAGE_LOCK;
        break;
      }
    case 8:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      x = G.Player.Pos_x;
      z = G.Player.Pos_z;
      G.Player.Pos_x = G.Player.pSin_parts_ptr[8].Workm.t[0];
      G.Player.Pos_z = G.Player.pSin_parts_ptr[8].Workm.t[2];
      Em27_pl_on(pEm, 350, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      G.Player.Pos_x = x;
      G.Player.Pos_z = z;
      Goto00(pEm, x, z, 0x400);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 9;
        pEm->Cdir_y += 0x800;
      }
      if (!(pEm->Timer0 & 3) && pEm->Timer0 > 10) {
        pP = pEm->pSin_parts_ptr;
        Sv0.vx = 100;
        Sv0.vy = 200;
        Sv0.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 2 + 1524), pEm->Cdir_y + 2560 - Rnd() * 4, &pP[3].Workm, &Sv0);
      }
      if (!(pEm->Timer0 & 7)) {
        Snd_se_enem(Em27_kam.v[Rnd() % 4], pEm);
        Rumble_pulse((Rnd() & 1) + 1, Rnd() & 3);
        Rumble_set((Rnd() & 3) + 2, 150, Rnd() & 3);
      }
      break;
    case 9:
      pEm->Spd_y = 100;
      pEm->Spd_x = 120;
      pEm->Spd_z = 0;
      pEm->Timer0 = 0;
      pEm->Routine_2 = 10;
      SET_MOTION(pEm, EM27_MOT_FALL, 0, 0, 0);
      pEm->Cdir_y += 0x900 - Rnd() * 2;
      if (EM27_FP(pEm)->Etc_flg & EM27_ETC_DIE_ON_LANDING) {
        pEm->Cdir_y = G.Player.Cdir_y - (Rnd() * 2 + 256U);
        pEm->Spd_y = 300;
        pEm->Spd_x = 200;
      }
      if (!(G.Player.Damage_cnt & DAMAGE_LOCK) && G.Player.Routine_0 == RT_EM_DAMAGE) {
        G.Player.Routine_2 = 2;
      }
      if (!(G.Player.Damage_cnt & DAMAGE_LOCK) && G.Player.Routine_0 != RT_EM_DAMAGE) {
          G.Player.Routine_0 = RT_EM_DAMAGE;
          G.Player.Routine_1 = EM27_PL_CLING;
          G.Player.Routine_2 = 2;
          G.Player.pEnemy_ptr = pEm;
          G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
          G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
      }
      G.Room_enemy_flg |= 1;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
    case 10:
      if (pEm->Move_cnt == 1) {
        G.Room_enemy_flg &= ~1;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      Add_speedXYZ(pEm, 0, 0);
      pEm->Spd_y += pEm->Timer0 * 15;
      pEm->Timer0++;
      if (pEm->Pos_y > pEm->Ground) {
        pEm->Pos_y = pEm->Ground;
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        if (EM27_FP(pEm)->Etc_flg & EM27_ETC_DIE_ON_LANDING) {
          SET_ROUTINE(pEm, RT_DIE, 1, 0, 0);
          pEm->Damage_no = 0;
        }
      }
      break;
    case 11:
      SET_MOTION(pEm, EM27_MOT_BURROW, 0, 15, 0);
      pEm->Routine_2 = 12;
      pEm->Timer0 = 120;
      pEm->Timer1 = 250;
      G.Player.Damage_cnt |= DAMAGE_LOCK;
      G.Player.Life = -1;
      G.Player.Routine_2 = 4;
      pEm->Pos_y -= 100;
      pEm->pSin_parts_ptr[2].Be_flg |= PARTS_HIDE;
      pEm->pSin_parts_ptr[3].Be_flg |= PARTS_HIDE;
      pEm->Be_flg |= BE_SCALE;
      pEm->Size = 0x1000;
      Rumble_pulse(2, 0);
      Rumble_set(3, 150, 0);
      Rumble_pulse(1, 3);
      Rumble_set(2, 150, 5);
      Rumble_pulse(2, 7);
      Rumble_set(4, 150, 9);
      Rumble_pulse(3, 12);
      Rumble_set(2, 150, 16);
      Rumble_pulse(2, 18);
      Rumble_set(4, 150, 20);
      Rumble_pulse(1, 22);
      Rumble_set(3, 150, 26);
      Rumble_pulse(3, 22);
      Rumble_set(3, 150, 31);
      Rumble_pulse(3, 29);
      Rumble_ramp(20, 200, 100, 37);
      Rumble_pulse(2, 37);
      Rumble_pulse(3, 41);
      Rumble_pulse(3, 48);
      Rumble_pulse(2, 55);
      Rumble_set(80, 140, 55);
      Rumble_pulse(5, 70);
      Rumble_set(15, 250, 75);
      Rumble_pulse(3, 90);
      Rumble_set(10, 250, 95);
      Rumble_ramp(90, 200, 0, 135);
    case 12:
      pEm->Size -= 15;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      x = G.Player.Pos_x;
      z = G.Player.Pos_z;
      G.Player.Pos_x = G.Player.pSin_parts_ptr[8].Workm.t[0];
      G.Player.Pos_z = G.Player.pSin_parts_ptr[8].Workm.t[2];
      Em27_pl_on(pEm, pEm->Timer1, EM27_FP(pEm)->Dir_h + G.Player.Cdir_y);
      G.Player.Pos_x = x;
      G.Player.Pos_z = z;
      Goto00(pEm, x, z, 0x400);
      if (--pEm->Timer0 == -1) {
        pEm->Routine_2 = 13;
      }
      if (!(pEm->Timer0 & 3)) {
        pP2 = pEm->pSin_parts_ptr;
        Sv0.vx = 100;
        Sv0.vy = 200;
        Sv0.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 2 + 3524), pEm->Cdir_y + 2560 - Rnd() * 4, &pP2[3].Workm, &Sv0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 2 + 1524), pEm->Cdir_y + 2560 - Rnd() * 4, &pP2[3].Workm, &Sv0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, Rnd() * 2 + 1524), pEm->Cdir_y + 2560 - Rnd() * 4, &pP2[3].Workm, &Sv0);
        if (pEm->Timer0 < 30) {
          Esp_call(ESP_BIT(ESP_BLOOD, 0x3, Rnd() * 2 + 2524), pEm->Cdir_y + 2560 - Rnd() * 4, &pP2[3].Workm, &Sv0);
        }
      }
      if (!(pEm->Timer0 & 7)) {
        Snd_se_enem(Em27_kam.v[Rnd() % 4], pEm);
      }
      if (pEm->Timer0 == 60) {
        G.Player.Routine_2 = 6;
        pEm->pSin_parts_ptr[1].Be_flg |= PARTS_HIDE;
        Snd_se_enem(EM27_SE_BURROW, pEm);
      }
      if (pEm->Timer0 < 60) {
        pEm->Timer1 -= 2;
        pEm->Pos_y += 5;
      }
      if (pEm->Timer0 == 5) {
        pP3 = pEm->pSin_parts_ptr;
        Sv0.vx = 100;
        Sv0.vy = 200;
        Sv0.vz = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0x1f40), pEm->Cdir_y + 0x800, &pP3[3].Workm, &Sv0);
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 10; i != 0; i--) {
          pP_ptr->Be_flg |= PARTS_HIDE;
          pP_ptr++;
        }
        Snd_se_enem(EM27_SE_BURROW, pEm);
      }
      break;
    case 13:
      pEm->Routine_2 = 14;
      SET_ROUTINE(&G.Player, RT_EM_DAMAGE, EM27_PL_CLING, 8, 0);
      break;
    case 14:
      break;
  }
}

ulong Em27_gacha_ch(void) {
  ulong R;

  R = (G.Key_trg & KEY_MASH) != 0;
  return G.Room_player_flg & ROOM_PL_WALK ? R + 3 : R;
}

void Em27_mv05_br(void) {
}

void Em27_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_WALK))) {
    SET_ROUTINE(pEm, RT_DIE, 1, 1, 0);
    pEm->Damage_no = 0;
    pEm->Spd_x = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x1fa0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + (EM27_MOT_TWITCH << 24);
    pEm->Timer0 = 0;
    Rumble_pulse(1, 0);
    Rumble_set(5, 80, 0);
  } else {
    switch (pEm->Routine_2) {
      case 0:
        SET_MOTION(pEm, EM27_MOT_REAR_UP, 0, 15, 0);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
      case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
        Add_speedXZ(pEm, 0);
        pEm->Spd_x -= pEm->Timer0 * 2;
        pEm->Timer0++;
        if (pEm->Spd_x < 0) {
          pEm->Routine_2 = 2;
          pEm->Timer0 = (Rnd() & 0x1f) + 30;
          pEm->Timer2 = 0;
        }
        break;
      case 2:
        pEm->Timer2 = 0;
        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200)) {
          pEm->Timer2 = 1;
        }
        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20)) {
          pEm->Timer2 = 0;
        }
        if (pEm->Timer2) {
          Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
        }
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
        if (--pEm->Timer0 == -1) {
          pEm->Routine_2 = 3;
          if (Rnd() & 1) {
            pEm->Routine_1 = EM27_MV_CRAWL;
            pEm->Routine_2 = 0;
          }
        }
        break;
      case 3:
        SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 15, 0);
        pEm->Routine_2 = 4;
        pEm->Timer1 = Rnd() + 30;
      case 4:
        Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -8);
        pEm->Spd_x += 10;
        if (pEm->Spd_x > 100) {
          pEm->Spd_x = 100;
          SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        }
    }
  }
}

void Em27_mv06_br(void) {
}

void Em27_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  ulong i;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_HANG_HEAD_DOWN, 0, 0, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 30;
      pEm->Timer2 = 90;
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 10; i != 0; i--) {
        pP_ptr->Poly_rgb = 0xc0c0c0;
        pP_ptr++;
      }
      Snd_se_enem(EM27_SE_SPAWN, pEm);
    case 1:
      if (pEm->Timer2 == 60) {
        pEm->pSin_parts_ptr[1].Be_flg &= ~PARTS_HIDE;
      }
      pP = G.pEnemy[2]->pSin_parts_ptr;
      pP_ptr = &pP[4];
      Sv.vx = pEm->Timer0;
      Sv.vy = pEm->Timer0 / 5 + 60;
      Sv.vz = 64 - (Rnd() & 0x7f);
      ApplyMatrixSV(&pP[4].Workm, &Sv, &Sv);
      pEm->Pos_x = Sv.vx + pP_ptr->Workm.t[0];
      pEm->Pos_y = Sv.vy + pP_ptr->Workm.t[1];
      pEm->Pos_z = Sv.vz + pP_ptr->Workm.t[2];
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Timer0 += 5;
      if (--pEm->Timer2 == -1) {
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      pEm->Timer0 = 0;
      pEm->Routine_2 = 3;
      pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_HIDE;
      pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_HIDE;
      pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_HIDE;
      pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_HIDE;
      pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_HIDE;
      pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_HIDE;
      Snd_se_enem(EM27_SE_SPAWN, pEm);
    case 3:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      pEm->Pos_y += pEm->Timer0;
      pEm->Timer0 += 30;
      if (pEm->Pos_y > pEm->Ground) {
        pEm->Routine_2 = 4;
        pEm->Pos_y = pEm->Ground;
        pEm->nFloor = 3;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      }
      break;
    case 4:
      SET_MOTION(pEm, EM27_MOT_TWITCH_SLOW, 0, 3, 0);
      pEm->Timer0 = (Rnd() & 0x1f) + 120;
      pEm->Routine_2 = 5;
      pEm->Be_flg |= BE_JTG_LOW;
      pEm->Timer1 = 1;
      Snd_se_enem(EM27_SE_WRITHE, pEm);
    case 5:
      pEm->Size += 18 + pEm->Timer1 * 30;
      pEm->Timer1 *= -1;
      if (pEm->Size > 0x1000) {
        pEm->Size = 0x1000;
      }
      if (pEm->Timer0 == 60) {
        SET_MOTION(pEm, EM27_MOT_TWITCH, 0, 3, 0);
      }
      if ((pEm->Timer0 & 0x3f) && !(Rnd() & 0x1f)) {
        Snd_se_enem(EM27_SE_WRITHE, pEm);
      }
      pEm->Spd_x = 16 - (Rnd() & 0x1f);
      pEm->Spd_z = 16 - (Rnd() & 0x1f);
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      pEm->Cdir_y += 128 - Rnd();
      if (pEm->Timer0 < 90) {
        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        do {
          pP_ptr->Poly_rgb -= 0x10101;
          pP_ptr++;
        } while (--i);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        pEm->Spd_x = 80;
        pEm->Be_flg &= ~BE_SCALE;
      }
      if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_WALK))) {
        SET_ROUTINE(pEm, RT_DIE, 1, 1, 0);
        pEm->Damage_no = 0;
        pEm->Spd_x = 0;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x1fa0), Rnd() << 4, (MATRIX *)pEm->M, 0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
        *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + (EM27_MOT_TWITCH << 24);
        pEm->Timer0 = 0;
        Rumble_pulse(1, 0);
        Rumble_set(5, 0x50, 0);
      }
      break;
  }
}

void Em27_mv07_br(void) {
}

void Em27_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_WALK))) {
    SET_ROUTINE(pEm, RT_DIE, 1, 1, 0);
    pEm->Damage_no = 0;
    pEm->Spd_x = 0;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x1fa0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), Rnd() << 4, (MATRIX *)pEm->M, 0);
    *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + (EM27_MOT_TWITCH << 24);
    pEm->Timer0 = 0;
    Rumble_pulse(1, 0);
    Rumble_set(5, 80, 0);
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_MOT_CRAWL, 0, 15, 0);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
    case 1:
      Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      pEm->Spd_x -= pEm->Timer0 * 5;
      pEm->Timer0++;
      if (pEm->Spd_x < 0) {
        pEm->Routine_2 = 2;
        pEm->Timer0 = (Rnd() & 0x1f) + 60;
        pEm->Timer2 = 0;
      }
      break;
    case 2:
      if (pEm->L_pl < 2500) {
        pEm->Routine_2 = 3;
        SET_MOTION(pEm, EM27_MOT_LUNGE, 0, 7, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
        break;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        pEm->Spd_x = 80;
      }
      break;
    case 3:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE(pEm, RT_MOVE, EM27_MV_CRAWL, 0, 0);
        pEm->Spd_x = 100;
        pEm->Spd_z = 0;
        break;
      }
      Add_speedXZ(pEm, 0);
      break;
  }
}

void Em27_pl_on(ENEMY_WORK *pEm, ulong L, short Dir) {
  SVECTOR Sv0;
  MATRIX M;

  Sv0.vx = 0;
  Sv0.vy = Dir;
  Sv0.vz = 0;
  RotMatrix(&Sv0, &M);
  Sv0.vx = L;
  Sv0.vy = 0;
  Sv0.vz = 0;
  ApplyMatrixSV(&M, &Sv0, &Sv0);
  pEm->Pos_x = Sv0.vx + G.Player.Pos_x;
  pEm->Pos_z = Sv0.vz + G.Player.Pos_z;
}

void Em27_Damage(void) {
}

void Em27_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;

  i = pEm->Routine_1 - 1;
  (*Em27_die[i])();
}

void Em27_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  KAGE_WORK *pKage;
  SVECTOR Sv;

  pKage = pEm->pKage_work;
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = ((Rnd() & 7) << 16) + ((EM27_MOT_TWITCH << 24) + 0xf00);
      pEm->Routine_2 = 1;
      pEm->Timer0 = 0;
      pP_ptr = pEm->pSin_parts_ptr;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x17d0), 0, &pP_ptr->Workm, 0);
      pEm->Life = -1;
      pEm->Timer3 = 0;
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_GRENADE || pEm->Routine_1 == ITEM_G_LAUNCHER_FLAME ||
          pEm->Routine_1 == ITEM_FLAMETHROWER || pEm->Routine_1 == ITEM_ROCKET_LAUNCHER) {
        Esp_call(ESP_BIT(ESP_FIRE, 0x4, Rnd() * 4 + 3096), pEm->Cdir_y, (MATRIX *)pEm->M, 0);
        pEm->Timer3 = 1;
      }
      if (pEm->Routine_1 == ITEM_G_LAUNCHER_ACID || pEm->Routine_1 == ITEM_SPARKSHOT) {
        Esp_call(ESP_BIT(ESP_EXPLOSION, 0xf, Rnd() * 4 + 3096), pEm->Cdir_y, (MATRIX *)pEm->M, 0);
        pEm->Timer3 = 1;
      }
      if (pEm->Routine_1 == ITEM_BOWGUN) {
        pEm->Spd_x = 0;
        pEm->Spd_z = 0;
      }
      Snd_se_enem(EM27_SE_DIE, pEm);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      pEm->Spd_x -= pEm->Timer0 * 20;
      pEm->Timer0++;
      if (pEm->Spd_x < 0) {
        pEm->Routine_2 = 2;
        pEm->Timer0 = Rnd() & 7;
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 10; i != 0; i--) {
          pP_ptr->Be_flg |= PARTS_WSCALE;
          pP_ptr->Size_x = 0x1000;
          pP_ptr->Size_y = 0x1000;
          pP_ptr->Size_z = 0x1000;
          pP_ptr++;
        }
      }
      break;
    case 2:
      if (pEm->Timer0 == 30 || pEm->Timer0 == 60) {
        pEm->Move_no++;
        pEm->Hokan_flg = 7;
      }
      pEm->Timer0++;
      if (!(pEm->Timer0 & 0x1f) && !pEm->Timer3) {
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = (Rnd() >> 1) + 64;
        Sv.vy = 200;
        Sv.vz = 64 - (Rnd() >> 1);
        Esp_call(ESP_BIT(ESP_BLOOD, 0x8, 0x5f4), Rnd() << 4, &pP_ptr->Workm, &Sv);
      }
      pP_ptr = pEm->pSin_parts_ptr;
      for (i = 10; i != 0; i--) {
        pP_ptr->Size_x += 10;
        pP_ptr->Size_y -= 40;
        pP_ptr->Size_z += 10;
        pP_ptr++;
      }
      pP_ptr = pEm->pSin_parts_ptr;
      if ((uchar)pP_ptr->Poly_rgb != 32) {
        for (i = 10; i != 0; i--) {
          pP_ptr->Poly_rgb -= 0x10001;
          pP_ptr++;
        }
        pP_ptr--;
      }
      if ((*(ulong *)&pKage->Prim[0].r0 & 0xff0000) != 0x200000) {
        *(ulong *)&pKage->Prim[0].r0 -= 0x40000;
        *(ulong *)&pKage->Prim[0].r0 += RGBC(3, 0, 3, 0);
        pKage->Prim[0].code = 1;
        pKage->Half_x += 10;
        pKage->Half_z += 10;
      }
      if (pP_ptr->Size_y < 0) {
        pEm->Routine_2 = 3;
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 3:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
  if (pEm->Pos_y < pEm->Ground) {
    pEm->Pos_y += 100;
    if (pEm->Pos_y >= pEm->Ground) {
      pEm->Pos_y = pEm->Ground;
    }
  }
}

void Em27_Scenario(void) {
}

void Em27_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  KAGE_WORK *pKage;
  SVECTOR Sv;

  pKage = pEm->pKage_work;
  switch (pEm->Routine_1) {
    case 0:
      pEm->Life = -1;
      SET_MOTION(pEm, EM27_MOT_TWITCH, 0, 0, 0);
      pEm->Routine_1 = 1;
      pEm->Timer0 = 0;
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
    case 1:
      if (++pEm->Timer0 == 31) {
        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        for (; i != 0; i--) {
          Late_set((MODEL_WORK *)&pP_ptr->Attribute, 1);
          pP_ptr->Attribute |= 2;
          pP_ptr->Poly_rgb -= 0x103010;
          pP_ptr++;
        }
      }
      if (pEm->Timer0 >= 31) {
        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        if ((uchar)pP_ptr->Poly_rgb) {
          for (; i != 0; i--) {
            pP_ptr->Poly_rgb -= 0x10001;
            pP_ptr++;
          }
          pP_ptr = pEm->pSin_parts_ptr;
        }
        i = 10;
        if (pP_ptr->Poly_rgb & 0xff00) {
          for (; i != 0; i--) {
            pP_ptr->Poly_rgb -= 0x100;
            pP_ptr++;
          }
        }
      }
      pP_ptr = pEm->pSin_parts_ptr;
      if (!(pP_ptr->Poly_rgb & 0xffffff)) {
        pEm->Routine_1 = 2;
      }
      if (*(ulong *)&pKage->Prim[0].r0 & 0xff0000) {
        *(ulong *)&pKage->Prim[0].r0 -= 0x10000;
      }
      if (*(ulong *)&pKage->Prim[0].r0 & 0xff000000) {
        *(ulong *)&pKage->Prim[0].r0 -= 0x2000200;
      }
      pKage->Prim[0].code = 1;
      break;
    case 2:
      Kill_enemy_work(pEm);
      pKage->Be_flg = 0;
      break;
  }
}

void Pldamege_Em127(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldamage_Em27_tbl[pEm->Routine_1])();
}

void Em27_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM27_PLMOT_STRUGGLE, 0, 7, 0);
      pEm->Routine_2 = 1;
      Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
    case 1:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      SET_MOTION(pEm, EM27_PLMOT_RECOVER, 0, 7, 0);
      pEm->Routine_2 = 3;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
    case 3:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
      break;
    case 4:
      pP_ptr = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM27_PLMOT_STRUGGLE_SHORT, 0, 15, 0);
      pEm->Routine_2 = 5;
      pEm->Neck_flg = NECK_OFF;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      goto Move;
    case 6:
      pP_ptr = &pEm->pSin_parts_ptr[8];
      SET_MOTION(pEm, EM27_PLMOT_HEAD_JERK, 0, 15, 0);
      pEm->Routine_2 = 7;
      pP_ptr->Be_flg |= PARTS_COLOR_CH;
      COLOR_CH_FP(pP_ptr)->Color1 = 0x40;
      COLOR_CH_FP(pP_ptr)->Color2 = 0x101010;
    case 5:
    case 7:
    Move:
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 8:
      SET_MOTION(pEm, EM27_PLMOT_DIE_FACE_UP, 0, 15, 0);
      pEm->Routine_2 = 9;
      pP_ptr = &pEm->pSin_parts_ptr[8];
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x13e8), pEm->Cdir_y, &pP_ptr->Workm, 0);
      Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1000), pEm->Cdir_y + 0x800, &pP_ptr->Workm, 0);
    case 9:
      pP_ptr = &pEm->pSin_parts_ptr[8];
      if (pEm->Move_cnt < 15 && !(pEm->Move_cnt & 1)) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, Rnd() * 8 + 0x400), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      if (pEm->Move_cnt == 45 || pEm->Move_cnt == 48 || pEm->Move_cnt == 5) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      break;
    case 10:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
}

void Pldie_Em127(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pldie_Em27_tbl[pEm->Routine_1])();
}
