#include "common/common.h"
#include "block13/em22.h"

static const SVECTOR Wall_escape_pos = { 1800, 0, 0 };

ushort Em23_life = 240;

ushort Em23_life_easy = 240;

ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};

ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};

ushort Em2b_life = 250;

ushort Em2b_life_easy = 200;

short Axis_add_tbl[6][4][3] = {
  {{0, 0, -1024}, {-1024, 0, 0}, {0, 0, 1024}, {1024, 0, 0}},
  {{0, 0, 1024}, {1024, 0, 0}, {0, 0, -1024}, {-1024, 0, 0}},
  {{0, -1024, 0}, {0, 0, -1024}, {0, 1024, 0}, {0, 0, 1024}},
  {{0, 1024, 0}, {0, 0, 1024}, {0, -1024, 0}, {0, 0, -1024}},
  {{-1024, 0, 0}, {0, -1024, 0}, {1024, 0, 0}, {0, 1024, 0}},
  {{1024, 0, 0}, {0, 1024, 0}, {-1024, 0, 0}, {0, -1024, 0}},
};

BLOOD_DATA Blood_point_tbl[24] = {
  {-300, 0, 0, 7},
  {0, -200, 0, 4},
  {0, 200, 200, 6},
  {0, -300, 0, 8},
  {-300, 0, 0, 10},
  {300, 100, 0, 11},
  {0, 200, 200, 6},
  {0, -300, 0, 13},
  {300, -100, 0, 5},
  {-200, -600, 0, 6},
  {300, 400, 0, 12},
  {0, 0, -100, 13},
  {0, 0, -400, 0},
  {-400, 0, -300, 0},
  {-300, 0, 200, 2},
  {-300, 0, -200, 2},
  {-500, -300, 200, 2},
  {-200, -600, -400, 2},
  {-200, 600, -200, 14},
  {0, 600, 200, 18},
  {0, 0, 0, 16},
  {0, 0, 0, 20},
  {-400, 200, 0, 18},
  {-100, 400, -200, 18},
};

DM_ESP2 Spark_tbl[16] = {
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 100, 100, 0, 6, 0},
  {0, 0, 0, 0, 0, 2},
  {-100, 0, -100, 0, 15, 0},
  {0, 0, 0, 0, 0, 2},
  {-200, 0, 200, 0, 1, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {-300, -600, -200, 0, 2, 0},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 0, 2},
  {0, 0, 0, 0, 20, 0},
};

ushort Tongue_hit_l[10] = {2500, 3500, 4600, 4500, 4200, 3500, 3000, 2500, 2000, 0};

uchar Normal_type_set[4] = {EM22_MV_IDLE, EM22_MV_WALL_CRAWL, EM22_MV_CEILING, EM22_MV_CEILING_CUE};

uchar Scenario_type_set[4] = {EM22_MV_SCE_CEILING_DROP, EM22_MV_SCE_FALL, EM22_MV_SCE_CRAWL, EM22_MV_SCE_ENTRY};

SVECTOR Ck_pos = {2200, 0, 0, 0};

ulong Wep_blood_tbl[20][2] = {
  {0x00000000, 0x00062000},
  {0x00000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x05000018, 0x00062000},
  {0x08000018, 0x00062000},
  {0x04000C0C, 0x05041400},
  {0x06000018, 0x05041800},
  {0x04000018, 0x04092800},
  {0x00000C0C, 0x00062000},
  {0x01000C0C, 0x00062000},
  {0x00000C0C, 0x06001000},
  {0x01000018, 0x00062000},
  {0x06000018, 0x05041800},
  {0x0100080C, 0x05062000},
  {0x0100080C, 0x00062000},
  {0x0100080C, 0x00062000},
};

void (*Em22_routine_0[8])() = {
  Em22_Init, Em22_Move, Em22_Damage, Em22_Die, Em22_Move, 0, 0, Em22_Dead,
};

void (*Em22_mv[24])() = {
  Em22_mv00, Em22_mv01, Em22_mv02, Em22_mv03, Em22_mv04, Em22_mv05, Em22_mv06, Em22_mv07,
  Em22_mv08, Em22_mv09, Em22_mv0a, Em22_mv0b, Em22_mv0c, Em22_mv0d, Em22_mv0e, Em22_mv0f,
  Em22_mv10, Em22_mv11, Em22_mv12, Em22_mv13, Em22_mv14, Em22_mv15, Em22_mv16, Em22_mv17,
};

void (*Em22_dm[8])() = {
  Em22_dm_no, Em22_dm_s, Em22_dm_fall, Em22_dm_lf, Em22_dm_lb, Em22_dm_fall_v, Em22_dm_flame,
  Em22_dm_air,
};

void (*Em22_die[6])() = {
  Em22_die_f, Em22_die_b, Em22_die_wall, Em22_die_climb, Em22_die_wall_v, Em22_die_air,
};

void (*Em22_pldm_tbl[1])() = {0};

DM_ESP2 *pEsp2 = 0;

ulong D_80168D54 = 0;

SVECTOR Em22_add_dir = {0, 0, 0, 0};

ulong Tongue_flg = 0;

ulong Em22_Wall_escape(ENEMY_WORK *pEm, short Spd, ulong Flg) {
  SVECTOR Ck_pos = Wall_escape_pos;
  VECTOR Vec;
  long Dir;
  long Cdir;
  long Abs;

  Rot_vector_super(pEm->Cdir_y, pEm->pSuper, &Ck_pos, &Ck_pos);
  Vec.vx = pEm->Pos_x + Ck_pos.vx;
  Vec.vz = pEm->Pos_z + Ck_pos.vz;
  Sca_ck_hit(&Vec, 400, 1 << pEm->nFloor, 0x400);
  if (G.pSca_hit_data[0]) {
    if (!EM22_FP(pEm)->Wall_at) {
      Dir = Sca_get_dir((VECTOR *)&pEm->Pos_x, G.pSca_hit_data[0]);
      Dir = ((Dir << 10) + 0x800) & 0xfff;
      Cdir = (pEm->Cdir_y & 0xfff) - Dir;
      Abs = Cdir;
      if (Cdir < 0) {
        Abs = -Cdir;
      }
      if (Abs > 0x800) {
        Cdir -= 0x1000;
      }
      if (Cdir) {
        EM22_FP(pEm)->Wall_at = Spd;
      } else {
        EM22_FP(pEm)->Wall_at = -Spd;
      }
      if (Flg) {
        EM22_FP(pEm)->Wall_at = -EM22_FP(pEm)->Wall_at;
      }
    }
    pEm->Cdir_y += (char)EM22_FP(pEm)->Wall_at;
    return 1;
  }
  EM22_FP(pEm)->Wall_at = 0;
  return 0;
}

void Em22_die_parts_set(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  ulong i;

  i = 0;
  pParts = pEm->pSin_parts_ptr;
  for (; i < 22; i++) {
    pParts->Be_flg |= PARTS_CULL;
    pParts++;
  }
}

void Em22_no_br(void) {
}

void Em22_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM22_FP(pEm)->Gun_area = 4;
  if ((pEm->Free[4] = (ulong)Em22_search_lv0(pEm))) {
    switch (EM22_FP(pEm)->Sence_lv) {
      case 1:
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_ALERT, 0, 0);
        break;
      case 2:
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
        break;
    }
    return;
  }
  switch (pEm->Routine_2) {
    case 0:
    case 3:
      SET_MOTION(pEm, EM22_MOT_IDLE_CROUCHED, 0, 47, 0);
      EM22_FP(pEm)->Wall_at = 0;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      if (++pEm->Routine_3 >= 2) {
        SET_ROUTINE_2_3(pEm, 4, 0);
        goto Escape;
      }
      pEm->Routine_2 = 1;
    case 1:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(48))) {
        pEm->Routine_2 = 3;
      }
      Add_speedXZ(pEm, 0);
      break;
    case 2:
      pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(4));
      break;
    Escape:
      SET_MOTION(pEm, EM22_MOT_CREEP, 0, 31, 0);
    case 4:
      Em22_Wall_escape(pEm, 12, 0);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(32)) && !(Rnd() & 3)) {
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
      Add_speedXYZsuper(pEm, 0, 0);
  }
}

void Em22_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_WALK_RAISED, 0, 15, 0);
      EM22_FP(pEm)->Gun_area = 3;
      pEm->Routine_2 = 1;
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
    case 1:
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 96);
      Spd_get(pEm, Kan, Seq, 0);
      pEm->Spd_x /= 4;
      pEm->Spd_z /= 4;
      pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXYZsuper(pEm, 0, 0);
      break;
    case 2:
      SET_MOTION(pEm, EM22_MOT_IDLE_RAISED, 0, 15, 0);
      SET_ROUTINE_2_3(pEm, 3, 0);
    case 3:
      pEm->Routine_3++;
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Routine_3 >= 5) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
  }
}

void Em22_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_CROUCH, 0, 15, 0);
      EM22_FP(pEm)->Gun_area = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_2++;
    case 1:
      if (pEm->Free[4]) {
        Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 32);
      }
      if (Joint_move2(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16))) {
        EM22_FP(pEm)->Gun_area = 3;
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SEARCH, 0, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
      }
  }
}

void Em22_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_CROUCH_SLOW, 0, 15, 0);
      EM22_FP(pEm)->Gun_area = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_2++;
    case 1:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
      }
  }
}

void Em22_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Add_dir_y;

  switch (pEm->Routine_2) {
    case 0:
      if (!EM22_FP(pEm)->pTarget) {
        SET_MOTION(pEm, EM22_MOT_IDLE_RAISED, 0, 15, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        EM22_FP(pEm)->Gun_area = 3;
        pEm->Routine_2 = 1;
      } else {
        SET_MOTION(pEm, EM22_MOT_WALK_RAISED, 0, 15, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        EM22_FP(pEm)->Gun_area = 3;
        pEm->Routine_2 = 2;
        goto Chase;
      }
    case 1:
      EM22_FP(pEm)->pTarget = Em22_search_lv0(pEm);
      pEm->Routine_3++;
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      if (EM22_FP(pEm)->pTarget) {
        SET_MOTION(pEm, EM22_MOT_WALK_RAISED, 0, 15, 0);
        pEm->Routine_2 = 2;
      } else {
        if (pEm->Routine_3 > 120) {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CALM, 0, 0);
          SET_MOTION(pEm, EM22_MOT_WALK_RAISED, 0, 15, 0);
        }
        break;
      }
    case 2:
    Chase:
      if (!Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x200)) {
        if (SquareRoot0((EM22_FP(pEm)->pTarget->Pos_x - pEm->Pos_x) * (EM22_FP(pEm)->pTarget->Pos_x - pEm->Pos_x) +
                        (EM22_FP(pEm)->pTarget->Pos_z - pEm->Pos_z) * (EM22_FP(pEm)->pTarget->Pos_z - pEm->Pos_z)) <
                        4000) {
          Add_dir_y = Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 64);
        } else {
          Add_dir_y = Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 16);
          pEm->Routine_3++;
        }
        pEm->Cdir_y += Add_dir_y;
        pEm->Spd_x = -40;
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);
      } else {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
      }
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      if (!Add_dir_y) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TURN, 0, 0);
      }
      if (pEm->Routine_3 > 32) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SEARCH, 0, 0);
      }
  }
}

void Em22_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_CREEP, 0, 15, 0);
      EM22_FP(pEm)->Gun_area = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_2++;
    case 1:
      if (EM22_FP(pEm)->At_cnt == 0 && pEm->L_pl < 2000) {
        if (Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x300)) {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TURN, 0, 0);
        } else {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SLASH, 0, 0);
        }
      } else {
        if (pEm->L_pl > 4000) {
          if (EM22_FP(pEm)->pTarget->Life >= 100) {
            if ((Rnd() & 7) < 3) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
            } else if (Rnd() & 2) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TONGUE, 0, 0);
            }
          }
          if (EM22_FP(pEm)->pTarget->Life < 100) {
            if ((Rnd() & 7) < 2) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
            }
          }
        }
        Spd_get(pEm, Kan, Seq, 1);
        Add_speedXZ(pEm, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16));
        if (pEm->Move_cnt == 46) {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
        }
      }
  }
}

void Em22_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Ofs = {200, 0, 0};
  PARTS_W *pParts;
  uchar Cnt;

  pParts = &pEm->pSin_parts_ptr[9];
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_3 = 0;
      if (EM22_FP(pEm)->Attribute & EM22_ATTR_CROUCH) {
        Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 16);
        pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_CROUCH, 15, 1);
        break;
      }
      pEm->Routine_2++;
    case 1:
      if (Tongue_flg) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
        break;
      }
      pEm->Timer0 = 0;
      Tongue_flg = pEm->Work_no;
      EM22_FP(pEm)->Tongue_Rno = 1;
      EM22_FP(pEm)->Gun_area = 3;
      SET_MOTION(pEm, EM22_MOT_TONGUE, 0, 3, 0);
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
      SET_ROUTINE_2_3(pEm, 2, 0);
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 8);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Routine_2++;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt == 17) {
        Esp_call(ESP_BIT(ESP_BLOOD, 0x14, 0x1800), 0, &pParts->Workm, &Ofs);
        Snd_se_enem(EM22_SE_TONGUE, pEm);
      }
      break;
    case 3:
      if (!EM22_FP(pEm)->Tongue_Rno) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
      break;
  }
  Cnt = pEm->Routine_3++;
  if (Cnt >= 17 && Cnt < 25 && !pEm->Timer0 && !EM22_FP(pEm)->pTarget->Damage_cnt &&
      !(short)Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x100) &&
      pEm->L_pl < Tongue_hit_l[pEm->Routine_3 - 17]) {
    EM22_FP(pEm)->pTarget->pEnemy_ptr = pEm;
    SET_ROUTINE(EM22_FP(pEm)->pTarget, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
    EM22_FP(pEm)->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
    Rumble_pulse(3, 0);
    Rumble_ramp(4, 255, 50, 2);
    Rumble_ramp(10, 140, 50, 2);
    if (Pl_life_down(25, LIFE_DOWN_CAN_KILL) & LIFE_DEAD) {
      SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
    }
    EM22_FP(pEm)->At_cnt = 40;
    pEm->Timer0 = 1;
  }
}

void Em22_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pParts;
  SVECTOR Bpos;
  uchar Cnt;

  pParts = &pEm->pSin_parts_ptr[13];
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_3 = 0;
      if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_CROUCH)) {
        pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_CROUCH, 15, 0);
        break;
      }
      pEm->Routine_2++;
    case 1:
      SET_MOTION(pEm, EM22_MOT_SLASH, 0, 3, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 4;
      pEm->Routine_2++;
      pEm->Timer0 = 0;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 8);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      Cnt = pEm->Routine_3++;
      if (!EM22_FP(pEm)->pTarget->Damage_cnt && !pEm->Timer0 && (uchar)(Cnt - 1) < 5 &&
          !(short)Goto00_ck(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 340) && pEm->L_pl < 2800 &&
          EM22_FP(pEm)->pTarget->Life >= 0) {
        EM22_FP(pEm)->pTarget->pEnemy_ptr = pEm;
        SET_ROUTINE(EM22_FP(pEm)->pTarget, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
        EM22_FP(pEm)->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        Bpos.vx = pParts->Workm.t[0];
        Bpos.vy = pParts->Workm.t[1] + 200;
        Bpos.vz = pParts->Workm.t[2];
        Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 0x2400), 0, &GsIDMATRIX, &Bpos);
        Rumble_pulse(5, 0);
        Rumble_ramp(11, 200, 40, 3);
        if (Pl_life_down(15, LIFE_DOWN_CAN_KILL) & LIFE_DEAD) {
          SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
        }
        EM22_FP(pEm)->At_cnt = 40;
        pEm->Timer0 = 1;
      }
  }
}

void Em22_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_CROUCH, 5, 3, 0);
      EM22_FP(pEm)->Gun_area = 4;
      SET_ROUTINE_2_3(pEm, 1, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
    case 1:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_MOTION(pEm, EM22_MOT_CRAWL, 0, 0, 0);
        SET_ROUTINE_2_3(pEm, 2, 0);
      }
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x40);
      break;
    case 2:
      if (pEm->L_pl < 2500) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x40);
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1))) {
        if (pEm->L_pl > 8000) {
          EM22_FP(pEm)->Sence_lv = 1;
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
          break;
        }
        if (pEm->L_pl < 2000) {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
        } else {
          if (!(Rnd() & 3)) {
            SET_MOTION(pEm, EM22_MOT_CRAWL, 0, 0, 0);
            SET_ROUTINE_2_3(pEm, 2, 0);
          } else {
            SET_ROUTINE_2_3(pEm, 2, 0);
          }
        }
      }
      Add_speedXYZsuper(pEm, 0, 0);
      break;
    case 3:
      if (++pEm->Routine_3 >= 6) {
        SET_MOTION(pEm, EM22_MOT_CRAWL, 0, 0, 0);
        SET_ROUTINE_2_3(pEm, 2, 0);
      }
      break;
  }
}

void Em22_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_IDLE_RAISED, 0, 15, 0);
      EM22_FP(pEm)->Gun_area = 3;
      SET_ROUTINE_2_3(pEm, 1, 0);
      pEm->Timer0 = 0;
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
    case 1:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_MOTION(pEm, EM22_MOT_IDLE_RAISED, 0, 3, 0);
        pEm->Routine_2++;
      }
      break;
    case 2:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CALM, 0, 0);
      }
      break;
  }
  if (++pEm->Routine_3 > 10) {
    if ((pEm->Free[4] = (ulong)Em22_search_lv1(pEm))) {
      SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
    }
  }
}

void Em22_mv13(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      EM22_FP(pEm)->Gun_area = 4;
      SET_MOTION(pEm, EM22_MOT_CREEP, 0, 15, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_2++;
    case 1:
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 16);
      Spd_get(pEm, Kan, Seq, 0);
      Add_speedXZ(pEm, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
      if (pEm->L_pl > 4000) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
      } else if (EM22_FP(pEm)->At_cnt == 0 && pEm->L_pl < 2000) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SLASH, 0, 0);
      }
  }
}

void Em22_mv14(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      EM22_FP(pEm)->Gun_area = 4;
      SET_MOTION(pEm, EM22_MOT_RUN, 0, 15, 0);
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      EM22_FP(pEm)->Wall_at = 0;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_2++;
    case 1:
      if (pEm->Sca_info & 1) {
        pEm->Timer1++;
      } else {
        pEm->Timer1 = 0;
      }
      if (pEm->Timer1 >= 6) {
        pEm->Timer0++;
        if (pEm->Timer1 > 20) {
          if (pEm->Timer1 == 21) {
            EM22_FP(pEm)->Wall_at = 0;
          }
          Em22_Wall_escape(pEm, 50, 0);
        } else {
          Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 50);
        }
      } else if (Rnd() & 2) {
        Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 50);
      } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 50);
      }
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXZ(pEm, 0);
      if (++pEm->Timer0 >= 180) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
      } else if (pEm->L_pl < 2200) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
  }
}

static const SVECTOR Ck_pos_init = {2200, 0, 0};

void Em22_mv17(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Ck_pos;

  switch (pEm->Routine_2) {
    case 0:
      EM22_FP(pEm)->pSca_dat = 0;
      pEm->Sce_free0 = 0;
      SET_MOTION(pEm, EM22_MOT_IDLE_CROUCHED, 0, 0, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 0;
      pEm->Spd_y = 0;
      pEm->Type |= TYPE_SCE;
      pEm->Routine_2++;
    case 1:
      if (!pEm->Sce_free0) {
        break;
      }
      EM22_FP(pEm)->Gun_area = 5;
      SET_MOTION(pEm, EM22_MOT_DROP_OFF_CEILING, 0, 0, 0);
      pEm->Timer0 = -1;
      pEm->Type &= ~TYPE_SCE;
      pEm->Routine_2++;
      break;
    case 2:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1))) {
        SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
        pEm->Routine_2++;
      }
      break;
    case 3:
      Ck_pos = Ck_pos_init;
      pEm->Pos_y += 2700;
      Rot_vector_super(pEm->Cdir_y, pEm->pSuper, &Ck_pos, &Ck_pos);
      G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 256) & 0xc00;
      Em_init_super(pEm);
      pEm->Routine_2++;
    case 4:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      if (pEm->Pos_y + pEm->Spd_y + 72 >= 0) {
        SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
        pEm->Routine_2++;
      }
      break;
    case 5:
      EM22_FP(pEm)->Gun_area = 4;
      pEm->Pos_y = 0;
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
      }
      break;
  }
  pEm->Timer0++;
}

void Em122(ENEMY_WORK *pEm) {
  VECTOR V0;
  VECTOR V1;
  SVECTOR Ofs;
  SVECTOR Tmp;
  PARTS_W *pP = pEm->pSin_parts_ptr;
  ENEMY_WORK **ppEm;

  Root_ck(pEm, (VECTOR *)&G.Player.Pos_x, 0, 0);
  if (G.Stop_flg & STOP_ENEMY) {
    return;
  }
  *(long *)&Em22_add_dir.vx = 0;
  Em22_add_dir.vz = 0;
  if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
    pEm->Damage_cnt--;
  }
  if (EM22_FP(pEm)->At_cnt) {
    EM22_FP(pEm)->At_cnt--;
  }
  (*Em22_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
  Gunarea_chg(pEm, EM22_FP(pEm)->Gun_area);
  if (Em22_add_dir.vx || Em22_add_dir.vy || Em22_add_dir.vz) {
    Rot_add_matrix(&pEm->Pos_x, (short *)&pEm->Super_vector, &pEm->Super_matrix, &Em22_add_dir);
    pEm->Super_vector.vx = (pEm->Super_vector.vx + 0x40) & ~0x7f;
    pEm->Super_vector.vy = (pEm->Super_vector.vy + 0x40) & ~0x7f;
    pEm->Super_vector.vz = (pEm->Super_vector.vz + 0x40) & ~0x7f;
    RotMatrix(&pEm->Super_vector, pEm->pSuper);
  }
  Em22_tongue_move(pEm);
  if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_MUTE)) {
    Em_seq_sound(pEm);
  }
  if (EM22_FP(pEm)->Dm_eff_func) {
    EM22_FP(pEm)->Dm_eff_func(pEm);
  }
  V0.vx = pP->Workm.t[0];
  V0.vy = pP->Workm.t[1];
  V0.vz = pP->Workm.t[2];
  Oba_set_ofs(pEm, &V0);
  pEm->At_em_no = 0xff;
  for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
    if (pEm != *ppEm && (*ppEm)->Be_flg & BE_ACTIVE) {
      Oba_ck_hit(*ppEm, pEm);
    }
  }
  memset(&Tmp, 0, 8);
  Tmp.vx = EM22_FP(pEm)->Sca_ofs;
  Ofs = Tmp;
  Rot_vector(pEm->Cdir_y, &Ofs, &Ofs);
  V1.vx = pP[1].Workm.t[0] + Ofs.vx;
  V1.vy = pP[1].Workm.t[1] + Ofs.vy;
  V1.vz = pP[1].Workm.t[2] + Ofs.vz;
  Oba_set_ofs(pEm, &V1);
  if (EM22_FP(pEm)->Attribute & EM22_ATTR_SCA_SKIP) {
    EM22_FP(pEm)->Attribute &= ~EM22_ATTR_SCA_SKIP;
    pEm->Sca_old_x = pEm->Atd[0].X;
    pEm->Sca_old_z = pEm->Atd[0].Z;
  } else {
    Sca_ck_em(pEm, 0x400);
  }
  Oba_set_ofs(pEm, &V0);
}

void Em22_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  pEm->Damage_flg = 0;
  pEm->Damage_cnt = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  G.pPldamage_Em[18] = Em122_Pldm;
  SET_MOTION(pEm, EM22_MOT_CREEP, 0, 0, 0);
  Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
  pEm->Neck_no = 8;
  pEm->Neck_flg = 0;
  pEm->Be_flg |= BE_SUPER;
  pP_ptr = &pEm->pSin_parts_ptr[8];
  NECK_FP(pP_ptr)->Add_dir_y = 0x60;
  NECK_FP(pP_ptr)->Add_dir_z = 0x60;
  NECK_FP(pP_ptr)->L_rot_y = 0x200;
  NECK_FP(pP_ptr)->N_rot_y = 0;
  NECK_FP(pP_ptr)->N_rot_z = 0;
  NECK_FP(pP_ptr)->L_rot_z = 0x138;
  pP_ptr = &pEm->pSin_parts_ptr[22];
  pP_ptr->Be_flg = 0;
  pP_ptr->pSuper = &pEm->pSin_parts_ptr[8].Workm;
  pP_ptr->pOya_parts = (ulong *)&pEm->pSin_parts_ptr[8];
  pP_ptr->Pos_x = 0;
  pP_ptr->Pos_y = 0;
  pP_ptr->Pos_z = 0;
  pP_ptr->Cdir_x = 0x400;
  pP_ptr->Cdir_y = 0;
  pP_ptr->Cdir_z = 0x400;
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  Tongue_flg = 0;
  if (G.System_flg & SYS_EASY) {
    pEm->Life = Em22_life_easy[Rnd() & 0xf];
    if (Flg_ck(G.Common_flg, COM_ANTI_BOW_GAS)) {
      pEm->Life -= 20;
    }
  } else {
    pEm->Life = Em22_life[Rnd() & 0xf];
    if (Flg_ck(G.Common_flg, COM_ANTI_BOW_GAS)) {
      pEm->Life -= 10;
    }
  }
  pEm->Super_vector.vz = 0;
  pEm->Super_vector.vy = 0;
  pEm->Super_vector.vx = 0;
  pEm->Super_matrix = GsIDMATRIX;
  EM22_FP(pEm)->pTarget = (ENEMY_WORK *)&G.Player;
  EM22_FP(pEm)->Kage_x = 0x44c;
  EM22_FP(pEm)->Kage_z = 0x352;
  EM22_FP(pEm)->Sca_ofs = -500;
  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
  pEm->Timer1 = 0;
  pEm->Timer0 = 0;
  EM22_FP(pEm)->pSca_dat = 0;
  EM22_FP(pEm)->Sence_lv = 0;
  EM22_FP(pEm)->Attribute = 0;
  EM22_FP(pEm)->At_cnt = 0;
  EM22_FP(pEm)->Tongue_Rno = 0;
  EM22_FP(pEm)->Kage_Rno = 0;
  EM22_FP(pEm)->Dm_eff_rtn = 0;
  EM22_FP(pEm)->Dm_eff_func = 0;
  pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_OBA);
  if (pEm->Type & TYPE_SCE) {
    pEm->Routine_1 = Scenario_type_set[pEm->Type & 0xf];
  } else {
    pEm->Routine_1 = Normal_type_set[pEm->Type & 0xf];
  }
  Em22_add_dir.vz = 0;
  Em22_add_dir.vy = 0;
  Em22_add_dir.vx = 0;
  switch ((pEm->Type >> 8) & 0xf) {
    case 0:
      Em22_Atd_set_1(pEm);
      break;
    case 1:
      Em22_add_dir.vz = 0x400;
      *(uchar *)&pEm->Timer3 = 0;
      pEm->Be_flg |= BE_NO_SCA;
      Em22_Atd_set_2(pEm);
      break;
    case 2:
      Em22_add_dir.vz = -0x400;
      *(uchar *)&pEm->Timer3 = 2;
      Em22_Atd_set_2(pEm);
      pEm->Be_flg |= BE_NO_SCA;
      break;
    case 3:
      Em22_add_dir.vx = -0x400;
      *(uchar *)&pEm->Timer3 = 3;
      Em22_Atd_set_2(pEm);
      pEm->Be_flg |= BE_NO_SCA;
      break;
    case 4:
      Em22_add_dir.vx = 0x400;
      *(uchar *)&pEm->Timer3 = 1;
      Em22_Atd_set_2(pEm);
      pEm->Be_flg |= BE_NO_SCA;
      break;
    case 5:
      Em22_add_dir.vx = 0x800;
      Em22_add_dir.vy = 0x800;
      Em22_Atd_set_1(pEm);
      break;
  }
  pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0xc000000;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, EM22_FP(pEm)->Kage_x | EM22_FP(pEm)->Kage_z << 16, 0,
                (VECTOR *)pEm->pSin_parts_ptr[2].Workm.t);
  pEm->pKage_work->Off_x = 250;
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr->Workm.t[0] = pEm->Pos_x;
  pP_ptr->Workm.t[1] = pEm->Pos_y;
  pP_ptr->Workm.t[2] = pEm->Pos_z;
  pP_ptr = &pEm->pSin_parts_ptr[1];
  pP_ptr->Workm.t[0] = pEm->Pos_x;
  pP_ptr->Workm.t[1] = pEm->Pos_y;
  pP_ptr->Workm.t[2] = pEm->Pos_z;
  pEm->pTbefore_func = Shadow_move;
}

void Em22_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em22_mv[pEm->Routine_1])();
}

void Em22_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Ck_pos = Ck_pos_init;
  GLOBAL *pG = &G;
  VECTOR Dest;
  SCA_DATA **ppSca;
  long L;
  long T;
  long Min = 0x7fffffff;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_no = 1;
      pEm->Routine_2++;
    case 1:
      if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_CROUCH)) {
        pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_CROUCH, 15, 0);
        break;
      }
      pEm->Routine_2++;
    case 2:
      EM22_FP(pEm)->Gun_area = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      Sca_search(15, 0x200, -1);
      ppSca = pG->pSca_hit_data;
      do {
        switch (Sca_get_dir((VECTOR *)&pEm->Pos_x, *ppSca)) {
          case 0:
            T = pEm->Pos_x - ((*ppSca)->X + (*ppSca)->W);
            if (T < 0) {
              T = -T;
            }
            L = T;
            break;
          case 1:
            T = (*ppSca)->Z - pEm->Pos_z;
            if (T < 0) {
              T = -T;
            }
            L = T;
            break;
          case 2:
            T = (*ppSca)->X - pEm->Pos_x;
            if (T < 0) {
              T = -T;
            }
            L = T;
            break;
          case 3:
            T = pEm->Pos_z - ((*ppSca)->Z + (*ppSca)->D);
            if (T < 0) {
              T = -T;
            }
            L = T;
            break;
        }
        if (L < Min) {
          Min = L;
          EM22_FP(pEm)->pDest_wall = *ppSca;
        }
        ppSca++;
      } while (*ppSca);
      EM22_FP(pEm)->Dest_x = EM22_FP(pEm)->pDest_wall->X + (EM22_FP(pEm)->pDest_wall->W >> 1);
      EM22_FP(pEm)->Dest_z = EM22_FP(pEm)->pDest_wall->Z + (EM22_FP(pEm)->pDest_wall->D >> 1);
      pEm->Move_cnt = 1;
      pEm->Timer0 = 0;
      pEm->Routine_2++;
    case 3:
      Dest.vx = EM22_FP(pEm)->Dest_x;
      Dest.vy = pEm->Pos_y;
      Dest.vz = EM22_FP(pEm)->Dest_z;
      Goto00_super(pEm, &Dest, 0x40);
      if (pEm->Sca_info & 1) {
        pEm->Timer1++;
      }
      if (pEm->Timer0 >= 180) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
      }
      if (Wall_turn_ck(pEm, &Ck_pos)) {
        Wall_turn_init(pEm);
        EM22_FP(pEm)->Attribute |= (EM22_ATTR_FLOOR_WALL_TURN | EM22_ATTR_ON_WALL);
        pEm->Be_flg |= BE_NO_PUSH;
        pEm->Routine_2++;
      }
      Mot_play2_sp(pEm, EM22_MOT_CRAWL, 15, 0);
      break;
    case 4:
      if (Mot_play2(pEm, EM22_MOT_TURN_CORNER_IN, 15, 0)) {
        Wall_turn_end(pEm);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_FLOOR_WALL_TURN;
        pEm->Routine_2++;
      } else {
        Wall_turning(pEm);
      }
      break;
    case 5:
      if (Wall_turn_ck(pEm, &Ck_pos)) {
        EM22_FP(pEm)->Gun_area = 1;
        pEm->Be_flg &= ~BE_NO_PUSH;
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        Wall_turn_init(pEm);
        pEm->Routine_2++;
      }
      Mot_play2_sp(pEm, EM22_MOT_CRAWL, 15, 0);
      break;
    case 6:
      if (Mot_play2(pEm, EM22_MOT_TURN_CORNER_IN, 15, 0)) {
        Wall_turn_end(pEm);
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CEILING_CHASE, 0, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_ON_WALL;
      } else {
        Wall_turning(pEm);
      }
      break;
  }
}

void Em22_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong Wall_dir;
  SVECTOR Svec;

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, EM22_MOT_CREEP, 0, 15, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 4;
      pEm->Routine_2 = 1;
    case 1:
      Wall_dir = Em22_wall_hosei(pEm, &Ck_pos);
      if (Em22_search_lv0(pEm) || (Wall_dir & 0x20000000)) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_WALL_DROP, 0, 0);
        return;
      }
      if (!(Wall_dir & 0x80000000)) {
        pEm->Be_flg |= BE_NO_PUSH;
        if (Wall_dir & 0x40000000) {
          pEm->Routine_2 = 5;
          goto Turn_out;
        }
        pEm->Routine_2 = 3;
        EM22_FP(pEm)->Wall_dir_new = Wall_dir;
        goto Turn_in;
      }
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      Add_speedXYZsuper(pEm, 0, 0);
      return;
    case 3:
    Turn_in:
      SET_MOTION(pEm, EM22_MOT_TURN_CORNER_IN, 0, 15, 0);
      pEm->Routine_2 = 4;
    case 4:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        Em22_add_dir.vy = (*(uchar *)&pEm->Timer2 << 10) - (*(uchar *)&pEm->Timer3 << 10);
        Em22_add_dir.vy += (*(uchar *)&pEm->Timer2 - EM22_FP(pEm)->Wall_dir_new) << 10;
        Svec.vx = 1693;
        Svec.vz = 0;
        Rot_vector((*(uchar *)&pEm->Timer2 << 10) + Em22_add_dir.vy, &Svec, &Svec);
        if (EM22_FP(pEm)->Wall_dir_new & 1) {
          pEm->Pos_x += Svec.vx;
          pEm->Pos_z = Sca_get_pos(EM22_FP(pEm)->Wall_dir_new, EM22_FP(pEm)->pSca_dat);
        } else {
          pEm->Pos_z += Svec.vz;
          pEm->Pos_x = Sca_get_pos(EM22_FP(pEm)->Wall_dir_new, EM22_FP(pEm)->pSca_dat);
        }
        pEm->Timer3 = EM22_FP(pEm)->Wall_dir_new;
        EM22_FP(pEm)->Attribute |= EM22_ATTR_SCA_SKIP;
        pEm->Be_flg &= ~BE_NO_PUSH;
        pEm->Routine_2 = 0;
      }
      break;
    case 5:
    Turn_out:
      SET_MOTION(pEm, EM22_MOT_TURN_CORNER_OUT, 0, 15, 0);
      pEm->Routine_2 = 6;
    case 6:
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        Em22_add_dir.vy = (*(uchar *)&pEm->Timer2 << 10) - (*(uchar *)&pEm->Timer3 << 10);
        Svec.vx = 1648;
        Svec.vz = 0;
        Rot_vector((*(uchar *)&pEm->Timer2 << 10) + Em22_add_dir.vy, &Svec, &Svec);
        *(uchar *)&pEm->Timer3 = (*(uchar *)&pEm->Timer3 + (Em22_add_dir.vy >> 10)) & 3;
        if (*(uchar *)&pEm->Timer3 & 1) {
          pEm->Pos_x += Svec.vx;
          pEm->Pos_z = Sca_get_pos(*(uchar *)&pEm->Timer3, EM22_FP(pEm)->pSca_dat);
        } else {
          pEm->Pos_z += Svec.vz;
          pEm->Pos_x = Sca_get_pos(*(uchar *)&pEm->Timer3, EM22_FP(pEm)->pSca_dat);
        }
        pEm->Be_flg &= ~BE_NO_PUSH;
        pEm->Routine_2 = 0;
      }
      break;
  }
}

static const long Mv0a_vec[3] = { 400, 0, 0 };

void Em22_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv = *(SVECTOR *)Mv0a_vec;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Spd_x = 0;
      pEm->Spd_z = 0;
      pEm->Spd_y = 0;
      EM22_FP(pEm)->Leap_dx = 0;
      EM22_FP(pEm)->Leap_dy = 0;
      pEm->Timer0 = 0;
      EM22_FP(pEm)->Leap_y0 = pEm->Pos_y;
      if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_CROUCH)) {
        pEm->Routine_2 = 2;
        goto Jump;
      }
      SET_MOTION(pEm, EM22_MOT_CROUCH, 0, 3, 0);
      pEm->Routine_2++;
    case 1:
      pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(4));
      break;
    case 2:
    Jump:
      EM22_FP(pEm)->Gun_area = 3;
      EM22_FP(pEm)->Leap_dx = -10;
      EM22_FP(pEm)->Leap_dy = 0;
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
      Snd_se_enem(8, pEm);
      pEm->Routine_2++;
    case 3:
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_LEAP_START, 0, 0);
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 6);
      break;
    case 4:
      pEm->Spd_x = 0x226;
      pEm->Spd_y = -0xf5;
      EM22_FP(pEm)->Leap_dx = -8;
      EM22_FP(pEm)->Leap_dy = 0x23;
      pEm->Pos_y -= 0x72f;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_LEAP_AIR;
      pEm->Routine_2++;
    case 5:
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_LEAP_AIR, 0, 0);
      Goto00(pEm, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z, 0x20);
      if (!EM22_FP(pEm)->pTarget->Damage_cnt && (uchar)(pEm->Move_cnt - 11) < 4 &&
          (ulong)(Get_dir_pl(pEm) + 199) < 911 && pEm->L_pl < 2200 && !pEm->Timer0) {
        EM22_FP(pEm)->Dm_eff_func = Dm_eff_leap_hit;
        EM22_FP(pEm)->Dm_eff_rtn = 0;
        pEm->Timer0 = 1;
        EM22_FP(pEm)->pTarget->pEnemy_ptr = pEm;
        Rumble_pulse(10, 0);
        Rumble_ramp(22, 255, 50, 3);
        Rumble_ramp(12, 55, 40, 22);
        Pl_life_down(EM22_FP(pEm)->pTarget->Life >= 111 ? 100 : 80, LIFE_DOWN_CAN_KILL);
        Snd_se_enem(EM22_SE_LEAP_HIT, pEm);
        if (EM22_FP(pEm)->pTarget->Life < 0) {
          SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
          EM22_FP(pEm)->pTarget->Life = -1;
          G.System_flg |= (SYS_PL_DEAD | SYS_EM_KILL);
          G.Player.Timer0 = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        } else {
          if (EM22_FP(pEm)->pTarget->Life < 40) {
            EM22_FP(pEm)->pTarget->Life = 40;
          }
          SET_ROUTINE(EM22_FP(pEm)->pTarget, RT_DAMAGE, PL_DM_STAGGER, 0, 0);
          EM22_FP(pEm)->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        }
      }
      break;
    case 6:
      SET_MOTION(pEm, EM22_MOT_LEAP_AIR, 28, 0, 0);
      if (EM22_FP(pEm)->Leap_y0 - 0x60f >= pEm->Pos_y) {
        break;
      }
      EM22_FP(pEm)->Leap_dx = -60;
      pEm->Spd_y = 0;
      EM22_FP(pEm)->Leap_dy = 0;
      pEm->Pos_y = EM22_FP(pEm)->Leap_y0;
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_LEAP_AIR;
      pEm->Routine_2++;
    case 7:
      if (Mot_play2(pEm, EM22_MOT_LEAP_LAND, 0, 0)) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
      }
      break;
  }
  pEm->Pos_y += pEm->Spd_y;
  Add_speedXZ(pEm, 0);
  pEm->Spd_x += EM22_FP(pEm)->Leap_dx;
  pEm->Spd_y += EM22_FP(pEm)->Leap_dy;
  if (pEm->Spd_x < 0) {
    EM22_FP(pEm)->Leap_dx = 0;
    pEm->Spd_x = 0;
  }
}

void Dm_eff_leap_hit(ENEMY_WORK *pEm) {
  SVECTOR Sv[4] = {{350, -400, 400}, {350, -300, 250}, {350, -200, 100}, {350, -100, -50}};

  if (!(EM22_FP(pEm)->Dm_eff_rtn & 1)) {
    Rot_vector(G.Player.Timer0 * 2048, &Sv[EM22_FP(pEm)->Dm_eff_rtn / 2], &Sv[EM22_FP(pEm)->Dm_eff_rtn / 2]);
    Set_esp_s((ENEMY_WORK *)&G.Player, 0, 2, 0x2400, 0, 0, &Sv[EM22_FP(pEm)->Dm_eff_rtn / 2]);
  }
  if (++EM22_FP(pEm)->Dm_eff_rtn == 7) {
    EM22_FP(pEm)->Dm_eff_func = 0;
  }
}

void Em22_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Ck_pos;

  switch (pEm->Routine_2) {
    case 0:
      EM22_FP(pEm)->pSca_dat = 0;
      SET_MOTION(pEm, EM22_MOT_IDLE_CROUCHED, 0, 0, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 0;
      pEm->Spd_y = 0;
      pEm->Routine_2++;
    case 1:
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      if (EM22_FP(pEm)->Sence_lv != 2 && !(EM22_FP(pEm)->pTarget = Em22_search_lv0(pEm))) {
        break;
      }
      EM22_FP(pEm)->Gun_area = 5;
      SET_MOTION(pEm, EM22_MOT_DROP_OFF_CEILING, 0, 0, 0);
      pEm->Timer0 = -1;
      pEm->Routine_2++;
      break;
    case 2:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1))) {
        SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
        pEm->Routine_2++;
      }
      break;
    case 3:
      Ck_pos = Ck_pos_init;
      pEm->Pos_y += 2700;
      Rot_vector_super(pEm->Cdir_y, pEm->pSuper, &Ck_pos, &Ck_pos);
      G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 256) & 0xc00;
      Em_init_super(pEm);
      pEm->Routine_2++;
    case 4:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      if (pEm->Pos_y + pEm->Spd_y + 72 >= 0) {
        SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
        pEm->Routine_2++;
      }
      break;
    case 5:
      EM22_FP(pEm)->Gun_area = 4;
      pEm->Pos_y = 0;
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1))) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_IDLE, 0, 0);
      }
      break;
  }
  pEm->Timer0++;
}

static const SVECTOR Mv0d_vec = { 1615, 0, 0 };

void Em22_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long Tmp;
  long Abs;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Timer0 = 0;
      pEm->Timer1 = 0;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_PUSH);
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Tmp = (uchar)pEm->Timer3 - (uchar)pEm->Timer2;
      Abs = Tmp;
      if (Tmp < 0) {
        Abs = -Tmp;
      }
      if (Abs > 1) {
        Tmp /= -3;
      }
      if (pEm->Pos_y >= pEm->Ground - 2307) {
        if (pEm->Pos_y > pEm->Ground - 1585 || pEm->Pos_y < pEm->Ground - 1645) {
          pEm->Timer1 = -(pEm->Pos_y + 1615) + pEm->Ground;
          pEm->Spd_y = pEm->Timer1 / 22;
        } else {
          pEm->Spd_y = 0;
          pEm->Pos_y = pEm->Ground - 1615;
        }
        if (Tmp < 0) {
          SET_MOTION(pEm, EM22_MOT_WALL_DROP_LEFT, 0, 15, 0);
        } else {
          SET_MOTION(pEm, EM22_MOT_WALL_DROP_RIGHT, 0, 15, 0);
        }
        pEm->Routine_2++;
      } else {
        SET_MOTION(pEm, EM22_MOT_CRAWL_SIDE, 0, 15, 0);
        if (Tmp < 0) {
          pEm->Timer1 = 1;
        }
        pEm->Routine_2 = 3;
        Em22_Atd_set_1(pEm);
        goto Land;
      }
    case 1:
      if (pEm->Timer1 < -20 || pEm->Timer1 > 20) {
        pEm->Timer1 -= pEm->Spd_y;
        pEm->Pos_y += pEm->Spd_y;
      }
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16))) {
        SVECTOR Vec = Mv0d_vec;

        Rot_vector((uchar)pEm->Timer3 << 10, &Vec, &Vec);
        pEm->Pos_x += Vec.vx;
        pEm->Pos_z += Vec.vz;
        pEm->Pos_y = 0;
        Em_init_super(pEm);
        pEm->Cdir_y = (uchar)pEm->Timer2 << 10;
        EM22_FP(pEm)->pSca_dat = 0;
        pEm->Routine_2++;
      }
      break;
    case 2:
      pEm->Move_cnt = 0;
      Mot_play2_spxz(pEm, EM22_MOT_IDLE_CROUCHED, 3, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 4;
      pEm->Timer0++;
      pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      if (pEm->Timer0 >= 4) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_ALERT, 0, 0);
      }
      break;
    case 3:
    Land:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, pEm->Timer1 << 16 | 0x100)) {
        pEm->Routine_2 = 0;
      }
      if (pEm->Timer1) {
        Add_speedXYZsuper(pEm, 0x800, 0);
      } else {
        Add_speedXYZsuper(pEm, 0, 0);
      }
  }
}

void Em22_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  short Dir;

  if (EM22_FP(pEm)->pTarget->Life < 0 || pEm->Routine_0 == RT_DEAD) {
    SET_ROUTINE(pEm, RT_MOVE, EM22_MV_ALERT, 0, 0);
  } else if (pEm->Type & 0x10 && pEm->Life < 50 && !(Rnd() & 3)) {
    SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CLIMB, 0, 0);
  } else {
    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, EM22_FP(pEm)->pTarget->Pos_x, EM22_FP(pEm)->pTarget->Pos_z);
    Dir = (Dir - pEm->Cdir_y) & 0xfff;
    if (Dir > 0x800) {
      Dir = 0x1000 - Dir;
    }
    Dir = Branch(Dir, 256, 512, 1536);
    switch (Branch(pEm->L_pl, 2500, 4500, 6500)) {
      case 0:
        switch (Dir) {
          case 0:
            if (EM22_FP(pEm)->At_cnt) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else if (Rnd() & 3) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SLASH, 0, 0);
            }
            break;
          case 1:
            if (EM22_FP(pEm)->At_cnt) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else if (Rnd() & 3) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SLASH, 0, 0);
            }
            break;
          case 2:
          case 3:
            if (EM22_FP(pEm)->At_cnt) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else if (Rnd() & 3) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TURN, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SLASH, 0, 0);
            }
            break;
        }
        break;
      case 1:
        switch (Dir) {
          case 0:
            if (EM22_FP(pEm)->At_cnt) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
            } else {
              if (EM22_FP(pEm)->pTarget->Life >= 100) {
                if ((Rnd() & 7) < 3) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else if (Rnd() & 2) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TONGUE, 0, 0);
                }
              }
              if (EM22_FP(pEm)->pTarget->Life < 100) {
                if ((Rnd() & 7) < 2) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TONGUE, 0, 0);
                }
              }
            }
            break;
          case 1:
            if (!EM22_FP(pEm)->At_cnt) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TONGUE, 0, 0);
            } else if (Rnd() & 1) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_BACK_OFF, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
            }
            break;
          case 2:
          case 3:
            SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TURN, 0, 0);
            break;
        }
        break;
      case 2:
        switch (Dir) {
          case 0:
            if (EM22_FP(pEm)->Attribute & EM22_ATTR_JUST_HIT) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
            } else {
              if (EM22_FP(pEm)->pTarget->Life >= 100) {
                if ((Rnd() & 7) < 5) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
                }
              }
              if (EM22_FP(pEm)->pTarget->Life < 100) {
                if ((Rnd() & 7) < 2) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
                }
              }
            }
            break;
          case 1:
            if (Rnd() & 3) {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
            } else {
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_TURN, 0, 0);
            }
            break;
          case 2:
          case 3:
            SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
            break;
        }
        break;
      case 3:
        if (pEm->L_pl < 10000 || EM22_FP(pEm)->Sence_lv != 2) {
          EM22_FP(pEm)->Sence_lv = 2;
          switch (Dir) {
            case 0:
            case 1:
            case 2:
              if (EM22_FP(pEm)->pTarget->Life >= 100) {
                if ((Rnd() & 7) < 5) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
                }
              }
              if (EM22_FP(pEm)->pTarget->Life < 100) {
                if ((Rnd() & 7) < 2) {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_LEAP, 0, 0);
                } else {
                  SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
                }
              }
              break;
            case 3:
              SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CRAWL, 0, 0);
              break;
          }
        } else {
          SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CRAWL, 0, 0);
        }
        break;
    }
  }
  if (pEm->Routine_1 != EM22_MV_THINK) {
    (*Em22_mv[pEm->Routine_1])(pEm, Kan, Seq);
  }
  EM22_FP(pEm)->Attribute &= ~EM22_ATTR_JUST_HIT;
}

void Em22_mv10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Ck_pos;

  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_cnt = 0;
      Mot_play2_spxz(pEm, EM22_MOT_IDLE_CROUCHED, 0, 0);
      if (pEm->Sce_free0) {
        pEm->Sce_free0 = 0;
        pEm->Type &= ~TYPE_SCE;
        pEm->Routine_2++;
        pEm->Spd_y = 0;
      }
      break;
    case 1:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_DROP_OFF_CEILING, 0, 0);
      break;
    case 2:
      Ck_pos = Ck_pos_init;
      pEm->Pos_y += 2700;
      Rot_vector_super(pEm->Cdir_y, pEm->pSuper, &Ck_pos, &Ck_pos);
      G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 256) & 0xc00;
      Em_init_super(pEm);
      SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 0, 0);
      pEm->Routine_2++;
    case 3:
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      pEm->Move_cnt = 0;
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Pos_y + pEm->Spd_y + 72 >= 0) {
        EM22_FP(pEm)->Gun_area = 3;
        Em22_Atd_set_1(pEm);
        pEm->Move_no = 0;
        pEm->Be_flg &= ~BE_NO_SCA;
        pEm->Routine_2++;
      }
      break;
    case 4:
      pEm->Pos_y = 0;
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_FALL_LAND, 0, 0);
      break;
    case 5:
      Mot_play2_spxz(pEm, EM22_MOT_IDLE_CROUCHED, 3, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      EM22_FP(pEm)->Gun_area = 4;
      if (pEm->Sce_free0) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_ALERT, 0, 0);
      }
  }
}

void Em22_mv11(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_cnt = 0;
      Mot_play2_spxz(pEm, EM22_MOT_IDLE_CROUCHED, 0, 0);
      if (pEm->Sce_free0) {
        SET_MOTION(pEm, EM22_MOT_FALL_LAND, 0, 15, 0);
        pEm->Sce_free0 = 0;
        pEm->Spd_y = 0;
        pEm->Type &= ~TYPE_SCE;
        pEm->Routine_2++;
      }
      break;
    case 1:
      pEm->Move_cnt = 0;
      pEm->Spd_y += 72;
      pEm->Pos_y += pEm->Spd_y;
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(16));
      if (pEm->Pos_y + pEm->Spd_y + 72 >= 0) {
        EM22_FP(pEm)->Gun_area = 3;
        Snd_se_enem(EM22_SE_LAND, pEm);
        Em22_Atd_set_1(pEm);
        pEm->Move_no = 0;
        pEm->Be_flg &= ~BE_NO_SCA;
        pEm->Routine_2++;
      }
      break;
    case 2:
      pEm->Pos_y = 0;
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_FALL_LAND, 0, 0);
      break;
    case 3:
      Mot_play2_spxz(pEm, EM22_MOT_IDLE_CROUCHED, 3, 0);
      EM22_FP(pEm)->Gun_area = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      if (pEm->Sce_free0) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_ALERT, 0, 0);
      }
  }
}

void Em22_mv12(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_cnt = 0;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_MUTE;
      Mot_play2(pEm, EM22_MOT_CRAWL, 0, 0);
      if (pEm->Sce_free0) {
        pEm->Sce_free0 = 0;
        pEm->Move_no = 0xff;
        pEm->Routine_2++;
      }
      break;
    case 1:
      Mot_play2_sp(pEm, EM22_MOT_CRAWL, 0, 0);
      if (pEm->Sce_free0) {
        pEm->Routine_2++;
      }
      break;
    case 2:
      break;
  }
}

void Em22_mv15(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Move_no = 1;
      pEm->Timer0 = 0;
      EM22_FP(pEm)->Wall_at = 0;
      pEm->Routine_2++;
    case 1:
      pEm->Timer0++;
      Goto00_super(pEm, (VECTOR *)&EM22_FP(pEm)->pTarget->Pos_x, 64);
      Mot_play2_sp(pEm, EM22_MOT_CRAWL, 15, 0);
      if (pEm->L_pl < 2500 || pEm->Timer0 > 255) {
        EM22_FP(pEm)->Sence_lv = 2;
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CEILING, 0, 0);
      }
  }
}

void Em22_mv16(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Be_flg |= BE_NO_SCA;
      Mot_play2(pEm, EM22_MOT_JUMP_DOWN, 0, 0);
      pEm->Move_no = 0;
      pEm->Move_cnt = 0;
      if (pEm->Sce_free0) {
        pEm->Routine_2++;
      }
      break;
    case 1:
      if (pEm->Move_cnt >= 5) {
        Approach_one(&pEm->Pos_y, 0, 100);
      }
      if (Mot_play2_sp(pEm, EM22_MOT_JUMP_DOWN, 0, 0)) {
        SET_ROUTINE(pEm, RT_MOVE, EM22_MV_SEARCH, 0, 0);
        pEm->Be_flg &= ~BE_NO_SCA;
        pEm->Type &= 0xfff;
      }
      break;
    case 2:
      break;
  }
}

void Em22_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 != DMG_HANDLED) {
    pEm->Free[4] = (ulong)&G.Player;
    EM22_FP(pEm)->Wep_no = pEm->Routine_1;
    if (Tongue_flg == pEm->Work_no) {
      Tongue_flg = 0;
    }
    EM22_FP(pEm)->Sence_lv = 2;
    pEm->Routine_1 = DMG_HANDLED;
    Em22_damage_ck(pEm);
    if (pEm->Damage_no) {
      pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH | BE_NO_OBA);
      EM22_FP(pEm)->Attribute &= 0xfd0f;
    }
  }
  (*Em22_dm[pEm->Damage_no])(pEm, Kan, Seq);
}

void Em22_damage_ck(ENEMY_WORK *pEm) {
  ulong Dir;

  if (EM22_FP(pEm)->Attribute & EM22_ATTR_FLOOR_WALL_TURN) {
    pEm->Damage_no = 0;
    return;
  }
  if (EM22_FP(pEm)->Attribute & EM22_ATTR_LEAP_AIR) {
    pEm->Damage_no = 7;
    return;
  }
  if (pEm->Free[2] != 0 || pEm->Pos_y < pEm->Ground) {
    if (EM22_FP(pEm)->Attribute & EM22_ATTR_ON_WALL) {
      pEm->Damage_no = 5;
    } else {
      pEm->Damage_no = 2;
    }
    return;
  }
  Dir = Cdir_ck(pEm, EM22_FP(pEm)->pTarget);
  switch (EM22_FP(pEm)->Wep_no) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      if ((Rnd() & 15) < 5) {
        pEm->Damage_no = 1;
      } else if (Dir) {
        pEm->Damage_no = 4;
      } else {
        pEm->Damage_no = 3;
      }
      break;
    case 10:
      if (Dir) {
        pEm->Damage_flg |= DMGF_FROM_BEHIND;
      } else {
        pEm->Damage_flg &= ~DMGF_FROM_BEHIND;
      }
      pEm->Damage_no = 6;
      break;
    case 11:
      if ((Rnd() & 15) < 5) {
        pEm->Damage_no = 1;
      } else if (Dir) {
        pEm->Damage_no = 4;
      } else {
        pEm->Damage_no = 3;
      }
      break;
    case 4:
    case 12:
    case 14:
    case 15:
      pEm->Damage_no = 1;
      break;
    case 17:
      if (Dir) {
        pEm->Damage_flg |= DMGF_FROM_BEHIND;
      } else {
        pEm->Damage_flg &= ~DMGF_FROM_BEHIND;
      }
      pEm->Damage_no = 6;
      break;
    case 1:
    case 2:
    case 3:
    case 13:
    case 16:
    case 18:
    case 19:
      pEm->Damage_no = 0;
      break;
  }
}

void Em22_damage_after_ck(ENEMY_WORK *pEm) {
  if (pEm->L_pl < 2500) {
    if (!Goto00_ck(EM22_FP(pEm)->pTarget, pEm->Pos_x, pEm->Pos_z, 320)) {
      SET_ROUTINE(pEm, RT_MOVE, EM22_MV_APPROACH, 0, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_JUST_HIT;
      return;
    }
    if (Rnd() & 1) {
      SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CRAWL, 0, 0);
    } else {
      SET_ROUTINE(pEm, RT_MOVE, EM22_MV_THINK, 0, 0);
    }
  } else if (Goto00_ck(EM22_FP(pEm)->pTarget, pEm->Pos_x, pEm->Pos_z, 480)) {
    SET_ROUTINE(pEm, RT_MOVE, EM22_MV_CRAWL, 0, 0);
  } else {
    SET_ROUTINE(pEm, RT_MOVE, EM22_MV_RUN, 0, 0);
  }
}

void Em22_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Life >= 0) {
    *(ulong *)&pEm->Routine_0 = pEm->Tmp_routine;
    Snd_se_enem(EM22_SE_HURT, pEm);
    Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
    if (pEm->Routine_1 != DMG_HANDLED) {
      EM22_FP(pEm)->Attribute |= EM22_ATTR_JUST_HIT;
      (*Em22_mv[pEm->Routine_1])(pEm, Kan, Seq);
      EM22_FP(pEm)->Attribute &= ~EM22_ATTR_JUST_HIT;
    }
  } else {
    SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
  }
}

void Em22_dm_s(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR L_spd;

  if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
    switch (pEm->Routine_3) {
      case 0:
        Snd_se_enem(EM22_SE_HURT, pEm);
        Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 1);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y, 128);
        SET_MOTION(pEm, EM22_MOT_FLINCH, 0, 3, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        pEm->Routine_3 = 1;
      case 1:
        if (pEm->Spd_x > 0) {
          pEm->Spd_x -= 6;
        }
        Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, &L_spd);
        pEm->Pos_x += L_spd.vx;
        pEm->Pos_z += L_spd.vz;
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
        break;
      case 2:
        if (pEm->Life >= 0) {
          Em22_damage_after_ck(pEm);
        } else {
          SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
        }
        break;
    }
  } else {
    switch (pEm->Routine_3) {
      case 0:
        Snd_se_enem(EM22_SE_HURT, pEm);
        Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y + 0x800, 128);
        SET_MOTION(pEm, EM22_MOT_FLINCH, 0, 3, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        pEm->Routine_3 = 1;
      case 1:
        if (pEm->Spd_x > 0) {
          pEm->Spd_x -= 6;
        }
        Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, &L_spd);
        pEm->Pos_x += L_spd.vx;
        pEm->Pos_z += L_spd.vz;
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
        break;
      case 2:
        if (pEm->Life >= 0) {
          Em22_damage_after_ck(pEm);
        } else {
          SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
        }
        break;
    }
  }
}

void Em22_dm_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  long Dir;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_enem(EM22_SE_HURT, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      pEm->Spd_z = 0;
      pEm->Spd_x = 0;
      pEm->Spd_y = 0;
      switch (*(uchar *)&pEm->Timer3) {
        case 0:
          pEm->Spd_x = 150;
          break;
        case 1:
          pEm->Spd_z = -150;
          break;
        case 2:
          pEm->Spd_x = -150;
          break;
        case 3:
          pEm->Spd_z = 150;
          break;
      }
      Dir = 4;
      if (*(uchar *)&pEm->Timer2) {
        Dir = *(uchar *)&pEm->Timer2;
      }
      if (*(uchar *)&pEm->Timer3 - Dir < 0) {
        SET_MOTION(pEm, 23, 0, 0, 0);
      } else {
        SET_MOTION(pEm, 24, 0, 0, 0);
      }
      pEm->Routine_3 = 1;
      pEm->Timer0 = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
    case 1:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 2:
      pEm->Pos_y += 0x4f5;
      pEm->Cdir_y = (*(uchar *)&pEm->Timer2 << 10) - 0x800;
      Em_init_super(pEm);
      pEm->Routine_3++;
    case 3:
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
      if (pEm->Pos_y < 0) {
        break;
      }
      EM22_FP(pEm)->pSca_dat = 0;
      Em22_Atd_set_1(pEm);
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      pEm->Be_flg &= ~BE_NO_SCA;
      pEm->Routine_3++;
    case 4:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 5:
      if (pEm->Life < 0) {
        EM22_FP(pEm)->Gun_area = 3;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
        pEm->Routine_2++;
        break;
      }
      SET_MOTION(pEm, EM22_MOT_GET_UP_FROM_BACK, 0, 0, 0);
      pEm->Routine_3++;
    case 6:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 7:
      EM22_FP(pEm)->Gun_area = 3;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
      Em22_damage_after_ck(pEm);
      break;
  }
  if (pEm->Pos_y + pEm->Spd_y + 0x48 < 0) {
    pEm->Spd_y += 0x30;
    pEm->Pos_y += pEm->Spd_y;
    pEm->Pos_x += pEm->Spd_x;
    pEm->Pos_z += pEm->Spd_z;
  } else {
    pEm->Pos_y = 0;
  }
}

void Em22_dm_lf(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  VECTOR TmpV1;
  VECTOR TmpV2;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_enem(EM22_SE_HURT, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      pEm->Spd_x = 50;
      pEm->Spd_y = pEm->Spd_z = 0;
      Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, (SVECTOR *)&pEm->Spd_x);
      Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y + 0x800, 128);
      pEm->Timer0 = Rnd() & 0x11;
      pEm->Atd[2].Ofs_x = -672;
      pEm->Atd[2].Ofs_z = 0;
      SET_MOTION(pEm, EM22_MOT_BLOWN_BACK, 0, 0, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_3 = 1;
    case 1:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      if (EM22_FP(pEm)->Sca_ofs > -800) {
        EM22_FP(pEm)->Sca_ofs -= 40;
      }
      EM22_FP(pEm)->Gun_area = 3;
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      break;
    case 2:
      if (pEm->Life < 0) {
        pEm->Routine_2++;
        pEm->Routine_3 = 0;
        break;
      }
      if (--pEm->Timer0 > 0) {
        break;
      }
      SET_MOTION(pEm, EM22_MOT_GET_UP_FROM_BACK, 0, 3, 0);
      pEm->Timer0 = 0;
      pEm->Routine_3 = 3;
      break;
    case 3:
      pEm->Timer0++;
      if (EM22_FP(pEm)->Sca_ofs < -500) {
        EM22_FP(pEm)->Sca_ofs += 80;
      }
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4))) {
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        EM22_FP(pEm)->Sca_ofs = -500;
        EM22_FP(pEm)->Gun_area = 3;
        Em22_damage_after_ck(pEm);
      }
      Add_speedXZ(pEm, 0);
  }
}

void Em22_dm_lb(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_enem(EM22_SE_HURT, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 1);
      pEm->Spd_x = 100;
      pEm->Spd_y = pEm->Spd_z = 0;
      Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, (SVECTOR *)&pEm->Spd_x);
      Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y, 128);
      pEm->Timer0 = 0;
      SET_MOTION(pEm, EM22_MOT_BLOWN_FORWARD, 0, 3, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_3 = 1;
    case 1:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
      pEm->Timer0++;
      if (pEm->Timer0 == 4) {
        pEm->Spd_x = 50;
        pEm->Spd_y = pEm->Spd_z = 0;
        Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, (SVECTOR *)&pEm->Spd_x);
      }
      pEm->Pos_x += pEm->Spd_x;
      pEm->Pos_z += pEm->Spd_z;
      break;
    case 2:
      if (pEm->Life < 0) {
        pEm->Routine_2++;
        pEm->Routine_3 = 0;
        break;
      }
      SET_MOTION(pEm, EM22_MOT_CROUCH_SLOW, 0, 15, 0);
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      pEm->Routine_3 = 3;
    case 3:
      if (Joint_move2(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16))) {
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        EM22_FP(pEm)->Gun_area = 3;
        Em22_damage_after_ck(pEm);
      }
  }
}

void Em22_dm_fall_v(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_enem(EM22_SE_HURT, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      SET_MOTION(pEm, EM22_MOT_KNOCKED_OFF_WALL, 0, 0, 0);
      pEm->Routine_3 = 1;
      pEm->Spd_z = 0;
      pEm->Spd_x = 0;
      pEm->Spd_y = 0;
      pEm->Timer0 = 4;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
    case 1:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      if (pEm->Move_cnt < 6) {
        pEm->Spd_y = 0;
      }
      break;
    case 2:
      pEm->Pos_y += 0x4f5;
      switch (Get_axis2(pEm->pSuper)) {
        case 0:
        case 1:
          break;
        case 2:
          pEm->Pos_x -= 600;
          break;
        case 3:
          pEm->Pos_x += 600;
          break;
        case 4:
          pEm->Pos_z -= 600;
          break;
        case 5:
          pEm->Pos_z += 600;
          break;
      }
      Em_init_super(pEm);
      pEm->Routine_3++;
    case 3:
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
      if (pEm->Pos_y < 0) {
        break;
      }
      EM22_FP(pEm)->pSca_dat = 0;
      Em22_Atd_set_1(pEm);
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      pEm->Be_flg &= ~BE_NO_SCA;
      pEm->Routine_3++;
    case 4:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 5:
      if (pEm->Life < 0) {
        EM22_FP(pEm)->Gun_area = 3;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
        pEm->Routine_2++;
        break;
      }
      SET_MOTION(pEm, EM22_MOT_GET_UP_FROM_BACK, 0, 0, 0);
      pEm->Routine_3++;
    case 6:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 7:
      EM22_FP(pEm)->Gun_area = 3;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
      Em22_damage_after_ck(pEm);
      break;
  }
  if (pEm->Pos_y + pEm->Spd_y + 0x48 < 0) {
    pEm->Pos_y += pEm->Spd_y;
    pEm->Pos_x += pEm->Spd_x;
    pEm->Pos_z += pEm->Spd_z;
    pEm->Spd_y += 0x30;
  } else {
    pEm->Pos_y = pEm->Ground;
  }
}

void Em22_dm_flame(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR L_spd;

  if (pEm->Damage_flg & DMGF_FROM_BEHIND) {
    switch (pEm->Routine_3) {
      case 0:
        Snd_se_enem(EM22_SE_HURT, pEm);
        Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 1);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y, 128);
        SET_MOTION(pEm, EM22_MOT_FLINCH, 0, 3, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        pEm->Routine_3 = 1;
      case 1:
        if (pEm->Spd_x > 0) {
          pEm->Spd_x -= 6;
        }
        Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, &L_spd);
        pEm->Pos_x += L_spd.vx;
        pEm->Pos_z += L_spd.vz;
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
        break;
      case 2:
        if (pEm->Life >= 0) {
          Em22_damage_after_ck(pEm);
        } else {
          SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
        }
        break;
    }
  } else {
    switch (pEm->Routine_3) {
      case 0:
        Snd_se_enem(EM22_SE_HURT, pEm);
        Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Goto01(pEm, EM22_FP(pEm)->pTarget->Cdir_y + 0x800, 128);
        SET_MOTION(pEm, EM22_MOT_FLINCH, 0, 3, 0);
        EM22_FP(pEm)->Attribute &= ~EM22_ATTR_CROUCH;
        pEm->Routine_3 = 1;
      case 1:
        if (pEm->Spd_x > 0) {
          pEm->Spd_x -= 6;
        }
        Rot_vector(EM22_FP(pEm)->pTarget->Cdir_y, (SVECTOR *)&pEm->Spd_x, &L_spd);
        pEm->Pos_x += L_spd.vx;
        pEm->Pos_z += L_spd.vz;
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
        break;
      case 2:
        if (pEm->Life >= 0) {
          Em22_damage_after_ck(pEm);
        } else {
          SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
        }
        break;
    }
  }
}

void Em22_dm_air(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_enem(EM22_SE_HURT, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      pEm->Spd_z = 0;
      pEm->Spd_x = 0;
      pEm->Spd_y = 0;
      EM22_FP(pEm)->Attribute |= EM22_ATTR_CROUCH;
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      pEm->Pos_y += 0x546;
      pEm->Routine_3++;
    case 1:
      Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      pEm->Move_cnt = 0;
      if (pEm->Pos_y < EM22_FP(pEm)->Leap_y0) {
        break;
      }
      EM22_FP(pEm)->pSca_dat = 0;
      Em22_Atd_set_1(pEm);
      SET_MOTION(pEm, EM22_MOT_FALL_ONTO_BACK, 0, 0, 0);
      pEm->Be_flg &= ~BE_NO_SCA;
      pEm->Routine_3++;
    case 2:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 3:
      if (pEm->Life < 0) {
        EM22_FP(pEm)->Gun_area = 3;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
        pEm->Routine_2++;
        break;
      }
      SET_MOTION(pEm, EM22_MOT_GET_UP_FROM_BACK, 0, 0, 0);
      pEm->Routine_3++;
    case 4:
      pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 5:
      EM22_FP(pEm)->Gun_area = 3;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Be_flg &= ~(BE_NO_SCA | BE_NO_PUSH);
      Em22_damage_after_ck(pEm);
      break;
  }
  if (pEm->Pos_y + pEm->Spd_y + 0x48 < EM22_FP(pEm)->Leap_y0) {
    pEm->Spd_y += 0x30;
    pEm->Pos_y += pEm->Spd_y;
    pEm->Pos_x += pEm->Spd_x;
    pEm->Pos_z += pEm->Spd_z;
  } else {
    pEm->Pos_y = EM22_FP(pEm)->Leap_y0;
  }
}

void Em22_die_ck(ENEMY_WORK *pEm) {
  if (EM22_FP(pEm)->Attribute & EM22_ATTR_FLOOR_WALL_TURN) {
    pEm->Damage_no = 3;
  } else if (EM22_FP(pEm)->Attribute & EM22_ATTR_LEAP_AIR) {
    pEm->Damage_no = 5;
  } else if (pEm->Free[2] != 0 || pEm->Pos_y < pEm->Ground) {
    if (EM22_FP(pEm)->Attribute & EM22_ATTR_ON_WALL) {
      pEm->Damage_no = 4;
    } else {
      pEm->Damage_no = 2;
    }
  } else if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
    pEm->Damage_no = 1;
  } else {
    pEm->Damage_no = 0;
  }
}

void Em22_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 != DMG_HANDLED) {
    EM22_FP(pEm)->Wep_no = pEm->Routine_1;
    pEm->Routine_1 = DMG_HANDLED;
    pEm->Free[4] = (ulong)&G.Player;
    Em_dead_flg_on(pEm);
    Em22_die_parts_set(pEm);
    Em22_die_ck(pEm);
  }
  (*Em22_die[pEm->Damage_no])(pEm, Kan, Seq);
}

void Em22_die_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Snd_se_enem(8, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      pEm->Be_flg |= BE_NO_OBA;
      pEm->Routine_2++;
    case 1:
      pEm->Routine_2 += Mot_play2_sp(pEm, EM22_MOT_FALL_BACK, 0, 0);
      if (EM22_FP(pEm)->Sca_ofs > -1000) {
        EM22_FP(pEm)->Sca_ofs -= 50;
      }
      break;
    case 2:
      pEm->Routine_2++;
    case 3:
      if (Mot_play2(pEm, EM22_MOT_DYING_ON_BACK, 15, 0)) {
        EM22_FP(pEm)->Kage_Rno = 1;
        pEm->Routine_2++;
      }
      break;
    case 4:
      break;
    case 5:
      break;
  }
}

void Em22_die_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Snd_se_enem(8, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 1);
      pEm->Be_flg |= BE_NO_OBA;
      pEm->Routine_2++;
    case 1:
      pEm->Routine_2 += Mot_play2_sp(pEm, EM22_MOT_FALL_FORWARD, 15, 0);
      if (EM22_FP(pEm)->Sca_ofs < -100) {
        EM22_FP(pEm)->Sca_ofs += 25;
      }
      break;
    case 2:
      EM22_FP(pEm)->Kage_Rno = 1;
      pEm->Routine_2++;
      break;
  }
}

void Em22_die_wall(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Em22_dm_fall(pEm, Kan, Seq);
      break;
    case 1:
      Snd_se_enem(8, pEm);
      pEm->Routine_2++;
      break;
    case 2:
      if (Mot_play2(pEm, EM22_MOT_DYING_ON_BACK, 15, 0)) {
        EM22_FP(pEm)->Kage_Rno = 1;
        pEm->Routine_2++;
      }
  }
}

void Em22_die_climb(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Em_init_super(pEm);
      Snd_se_enem(8, pEm);
      Blood_move(pEm, Wep_blood_tbl[EM22_FP(pEm)->Wep_no], 0);
      pEm->Move_no = 0;
      pEm->Routine_2++;
    case 1:
      pEm->Routine_2 += Mot_play2(pEm, EM22_MOT_BLOWN_BACK, 0, 0);
      break;
    case 2:
      pEm->Routine_2++;
      break;
    case 3:
      if (Mot_play2(pEm, EM22_MOT_DYING_ON_BACK, 15, 0)) {
        EM22_FP(pEm)->Kage_Rno = 1;
        pEm->Routine_2++;
      }
  }
}

void Em22_die_wall_v(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Em22_dm_fall_v(pEm, Kan, Seq);
      break;
    case 1:
      Snd_se_enem(8, pEm);
      pEm->Routine_2++;
      break;
    case 2:
      if (Mot_play2(pEm, EM22_MOT_DYING_ON_BACK, 15, 0)) {
        EM22_FP(pEm)->Kage_Rno = 1;
        pEm->Routine_2++;
      }
  }
}

void Em22_Scenario(void) {
}

void Em22_Dead(void) {
}

void Em122_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Em22_pldm_tbl[pEm->Routine_1])();
}

void Em22_die_air(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      Em22_dm_air(pEm, Kan, Seq);
      break;
    case 1:
      Snd_se_enem(8, pEm);
      pEm->Routine_2++;
      break;
    case 2:
      if (Mot_play2(pEm, EM22_MOT_DYING_ON_BACK, 15, 0)) {
        EM22_FP(pEm)->Kage_Rno = 1;
        pEm->Routine_2++;
      }
  }
}

void Set_esp_w(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong No, short Dir_y, ulong Parts, SVECTOR *pSv) {
  PARTS_W *pP = &pEm->pSin_parts_ptr[Parts];
  SVECTOR Sv;

  ApplyMatrixSV(&pP->Workm, pSv, &Sv);
  Sv.vx += pP->Workm.t[0];
  Sv.vy += pP->Workm.t[1];
  Sv.vz += pP->Workm.t[2];
  Esp_call(ESP_BIT(Id, Type, No), Dir_y, &GsIDMATRIX, &Sv);
}

void Set_esp_s(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong No, short Dir_y, ulong Parts, SVECTOR *pSv) {
  Esp_call(ESP_BIT(Id, Type, No), Dir_y, &pEm->pSin_parts_ptr[Parts].Workm, pSv);
}

long Get_dir_pl(ENEMY_WORK *pEm) {
  short Dir;
  PLAYER_WORK *pPl = &G.Player;

  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);
  Dir = (Dir - pEm->Cdir_y) & 0xfff;
  if (Dir > 0x800) {
    Dir |= 0xf000;
  }
  return Dir;
}

const short Em22_life[16] = {97, 111, 91, 85, 120, 125, 109, 111, 111, 109, 91, 111, 125, 120, 97, 111};

const short Em22_life_easy[16] = {75, 75, 80, 80, 85, 79, 72, 100, 90, 85, 92, 107, 99, 111, 100, 110};
