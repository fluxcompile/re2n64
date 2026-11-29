#include "common/common.h"
#include "block16/em25.h"

void (*Em25_dm[19])() = {
  Em25_dm_nml, Em25_dm_nml, Em25_dm_nml, Em25_dm_combo, Em25_dm_ftl, Em25_dm_ftl, Em25_dm_ftl,
  Em25_dm_ftl, Em25_dm_gnml, Em25_dm_fire, Em25_dm_H2SO4, Em25_dm_nml, Em25_dm_nml, Em25_dm_spark,
  Em25_dm_combo, Em25_dm_fire2, Em25_dm_ftl, Em25_dm_combo, Em25_dm_nml,
};

void (*dmg_nml_tbl[4])() = {
  Em25_dm_nml00, Em25_dm_nml10, Em25_dm_nml20, Em25_dm_nml20,
};

uchar next_rtn_tbl[8] = {1, 9, 1, 9, 1, 5, 1, 5};

void (*dmg_ftl_tbl[4])() = {
  Em25_dm_ftl00, Em25_dm_ftl10, Em25_dm_ftl20, Em25_dm_ftl20,
};

void (*dm_ftl11_tbl[3])() = {
  Em25_dm_ftl110, Em25_dm_ftl111, Em25_dm_ftl112,
};

void (*dm_ftl21_tbl[3])() = {
  Em25_dm_ftl210, Em25_dm_ftl211, Em25_dm_ftl112,
};

uchar hitmark_tbl00[4] = {0, 1, 2, 19};

void (*em25_die_tbl[19])() = {
  Em25_Die_nml, Em25_Die_nml, Em25_Die_nml, Em25_Die_nml, Em25_Die_ftl, Em25_Die_ftl, Em25_Die_ftl,
  Em25_Die_ftl, Em25_Die_gnml, Em25_Die_fire, Em25_Die_H2SO4, Em25_Die_nml, Em25_Die_nml,
  Em25_Die_spark, Em25_Die_nml, Em25_Die_fire, Em25_Die_ftl, Em25_Die_nml, Em25_Die_nml,
};

void (*die_nml_tbl[4])() = {
  Em25_Die_nml00, Em25_Die_nml10, Em25_Die_nml20, Em25_Die_nml20,
};

void (*die_nml10_tbl[3])() = {
  Em25_Die_nml100, Em25_Die_nml101, Em25_Die_nml102,
};

SVECTOR shibuki_tbl[8] = {
  {0, 0, 0, 0},
  {250, 0, 500, 0},
  {250, 0, -500, 0},
  {500, 0, 1000, 0},
  {500, 0, -1000, 0},
  {750, 0, 500, 0},
  {750, 0, -500, 0},
  {1000, 0, 0, 0},
};

void (*die_nml20_tbl[3])() = {
  Em25_Die_nml200, Em25_Die_nml201, Em25_Die_nml102,
};

void (*die_ftl_tbl[4])() = {
  Em25_Die_ftl00, Em25_Die_ftl10, Em25_Die_ftl20, Em25_Die_ftl20,
};

void (*die_ftl20_tbl[3])() = {
  Em25_Die_ftl200, Em25_Die_nml201, Em25_Die_nml102,
};

uchar float_fy[8] = {0, 8, 16, 32, 32, 16, 8, 0};

EM20_BLOOD_TBL blood_id_tbl[11] = {
  {0x00, 0x19, 0x000, 0x2000},
  {0x00, 0x19, 0x000, 0x2800},
  {0x09, 0x0a, 0x200, 0x0800},
  {0x00, 0x09, 0x000, 0x1000},
  {0x85, 0x03, 0x000, 0x1400},
  {0x85, 0x04, 0x000, 0x1000},
  {0x84, 0x0f, 0x000, 0x0c00},
  {0x84, 0x0f, 0x000, 0x1400},
  {0x1a, 0x00, 0x000, 0x1800},
  {0x86, 0x00, 0x000, 0x1000},
  {0x84, 0x0c, 0x000, 0x1000},
};

uchar foot_se_tbl[4] = {EM25_SE_STEP_A, EM25_SE_STEP_B, EM25_SE_STEP_C, EM25_SE_STEP_B};

uchar biripos_tbl[8] = {0, 3, 6, 9, 11, 0, 16, 19};

void Em25_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    EM25_FP(pEm)->Dmg_type = pEm->Routine_1;
  }
  if (!pEm->Water) {
    pEm->Water = Water_ck(pEm->Pos_x, pEm->Pos_z);
  }
  Em25_dm[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

void Em25_dm_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*dmg_nml_tbl[EM25_FP(pEm)->Place])(pEm, Kan, Seq);
}

void Em25_dm_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 3, 0);
      if (EM25_FP(pEm)->Dmg_type != 1) {
        Set_blood(pEm, 0, 0);
      }
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      if (pEm->Routine_1 == ITEM_KNIFE || DMG_RANGE(pEm->Damage_no) == DMG_RANGE_NEAR) {
        SET_ROUTINE(pEm, RT_MOVE, EM25_MV_DODGE, 0, 0);
      } else {
        *(ulong *)&pEm->Routine_0 = (next_rtn_tbl[Rnd() & 7] << 16) + 0x1000000;
      }
      break;
  }
}

void Em25_dm_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (pFp->Cont_flg) {
    *(ulong *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x1000000;
    if (EM25_FP(pEm)->Dmg_type != 1) {
      Set_blood(pEm, 0, 0);
    }
    Em25_Move(pEm, Kan, Seq);
  } else {
    Em25_dm_nml00(pEm, Kan, Seq);
  }
}

void Em25_dm_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (EM25_FP(pEm)->Dmg_type != 1) {
    Set_blood(pEm, 1, 0);
  }
  if (pFp->Cont_flg) {
    *(ulong *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x1000000;
    Em25_Move(pEm, Kan, Seq);
  } else {
    pFp->Em_next = 1;
    SET_ROUTINE(pEm, RT_MOVE, EM25_WALL_CLIMB, 0, 0);
  }
}

void Em25_dm_ftl(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*dmg_ftl_tbl[EM25_FP(pEm)->Place])(pEm, Kan, Seq);
}

void Em25_dm_ftl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 3, 0);
      Foot_break_set(pEm);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_MOVE, EM25_MV_DODGE, 0, 0);
      break;
  }
}

void Em25_dm_ftl10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (pFp->Cont_flg) {
    Foot_break_set(pEm);
    *(ulong *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x1000000;
    Em25_Move(pEm, Kan, Seq);
  } else if (!(pEm->Type & 1)) {
    (*dm_ftl11_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  } else {
    Em25_dm_ftl12(pEm, Kan, Seq);
  }
}

void Em25_dm_ftl110(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  pEm->Routine_2 = 1;
  pEm->Spd_x = 0;
  pEm->Spd_y = 40;
  pEm->Spd_z = 0;
  pEm->Timer0 = 2048;
  SET_MOTION(pEm, EM25_MOT_WALK_FAST, 0, 3, 0);
  pFp->Jump_flg = 1;
  pFp->Flip = 0;
  pEm->Be_flg &= ~BE_JTG_MASK;
  pEm->Damage_cnt |= DAMAGE_LOCK;
  Foot_break_set(pEm);
  Em25_Set_child(pEm, 8196, (Rnd() & 1) + 1);
}

void Em25_dm_ftl111(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Add_speedXYZ(pEm, 0, pEm->Timer0);
  pEm->Spd_y += 40;
  if (pEm->Timer0) {
    pEm->Cdir_z += 0x200;
    pEm->Timer0 -= 0x200;
  }
  if (pEm->Pos_y >= pEm->Ground) {
    pEm->Pos_y = pEm->Ground;
    pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_HIGH) | 0xc000000;
    if (!pEm->Timer0) {
      pEm->Routine_2 = 2;
      SET_MOTION(pEm, EM25_MOT_LAND, 0, 3, 0);
    }
    Snd_se_enem(EM25_FP(pEm)->Hitline < 0 ? EM25_SE_LAND_WATER : EM25_SE_LAND, pEm);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
}

void Em25_dm_ftl112(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
    pFp->Jump_flg = 0;
    pFp->Place = 0;
    SET_ROUTINE(pEm, RT_MOVE, EM25_MV_IDLE, 0, 0);
    pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
    pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
  }
}

void Em25_dm_ftl12(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    Em25_Set_child(pEm, 0x2004, (Rnd() & 1) + 1);
  }
  Em25_dm_ftl00(pEm, Kan, Seq);
}

void Em25_dm_ftl20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (pFp->Cont_flg) {
    Foot_break_set(pEm);
    *(ulong *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x1000000;
    Em25_Move(pEm, Kan, Seq);
  } else if (!(pEm->Type & 1)) {
    (*dm_ftl21_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  } else {
    Foot_break_set(pEm);
    Em25_Set_child(pEm, 8196, (Rnd() & 1) + 1);
    pFp->Em_next = 1;
    SET_ROUTINE(pEm, RT_MOVE, EM25_WALL_CLIMB, 0, 0);
  }
}

void Em25_dm_ftl210(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em25_dm_ftl110(pEm, Kan, Seq);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  pEm->Spd_x = 480;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  if (EM25_FP(pEm)->Wall_pos & 1) {
    pEm->Timer0 = 0;
    pEm->Timer1 = (EM25_FP(pEm)->Wall_pos << 10) - pEm->Cdir_y;
  } else {
    pEm->Timer0 = -pEm->Cdir_x;
    pEm->Timer1 = 0;
  }
  pEm->Be_flg &= ~BE_JTG_MASK;
}

void Em25_dm_ftl211(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
  pEm->Spd_x += 40;
  if (pEm->Pos_y + 400 >= pEm->Ground) {
    pEm->Cdir_y = -(EM25_FP(pEm)->Sc_dir +
                    (EM25_FP(pEm)->Wall_pos << 10) * (EM25_FP(pEm)->Wall_pos & 1));
    pEm->Pos_y = pEm->Ground;
    pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_HIGH) | 0x0c000000;
    pEm->Cdir_x = 0;
    pEm->Cdir_z = 0;
    pEm->Routine_2 = 2;
    SET_MOTION(pEm, EM25_MOT_LAND, 0, 3, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
    pEm->Atd[0] = Em25_hit_tbl[0];
    EM25_FP(pEm)->Kage_routine = 0;
    Snd_se_enem(EM25_FP(pEm)->Hitline < 0 ? EM25_SE_LAND_WATER : EM25_SE_LAND, pEm);
  }
}

void Em25_dm_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong no;

  if (!pEm->Routine_2) {
    Set_blood(pEm, hitmark_tbl00[Rnd() & 3], 3);
    no = Rnd() & 7;
    if (!(EM25_FP(pEm)->Foot_flg >> no & 1)) {
      Set_blood(pEm, no * 2 + 3, 3);
    }
    if (pEm->D_life_u < 0 || pEm->D_life_c < 0 || pEm->D_life_d < 0) {
      Foot_break_set(pEm);
      pEm->D_life_u = 6;
      pEm->D_life_c = 6;
      pEm->D_life_d = 6;
    }
  }
  Em25_dm_nml(pEm, Kan, Seq);
}

void Em25_dm_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong d0;

  pEm->Routine_1 = ITEM_SHOTGUN;
  Em25_dm_ftl(pEm, Kan, Seq);
  for (i = 0; i < DMG_RANGE_FAR - DMG_RANGE(pEm->Damage_no); i++) {
    d0 = (Rnd() & 0xf) + 3;
    pP_ptr = &pEm->pSin_parts_ptr[d0];
    if ((pP_ptr->Be_flg & (PARTS_ON | PARTS_BURST)) == PARTS_ON) {
      Set_blood(pEm, d0, 5);
    }
  }
}

void Em25_dm_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong d0;

  for (i = 0; i < 5; i++) {
    d0 = (Rnd() & 0xf) + 3;
    pP_ptr = &pEm->pSin_parts_ptr[d0];
    if ((pP_ptr->Be_flg & (PARTS_ON | PARTS_BURST)) == PARTS_ON) {
      Set_blood(pEm, d0, 5);
    }
  }
  pEm->Routine_1 = ITEM_HANDGUN_LEON;
  Em25_dm_nml(pEm, Kan, Seq);
}

void Em25_dm_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong base;
  ulong no;
  EM25_FREE *pFp;
  PARTS_W *pP;

  pFp = EM25_FP(pEm);
  no = Rnd() & 7;
  base = no * 2 + 3;
  if (pFp->Foot_cnt > 2 && !((pFp->Foot_flg >> no) & 1)) {
    pFp->Foot_flg |= 1 << no;
    pFp->Foot_cnt--;
    pP = &pEm->pSin_parts_ptr[base];
    pP_ptr = &pP[1];
    pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_FLY_OFF : 0;
    pP_ptr->Poly_rgb = 0x101f3f;
    pP_ptr->Old_x = pEm->Cdir_y + 0x800;
    pP_ptr->Timer3 = 0;
    pP_ptr->Old_z = 100;
    pP_ptr->Old_y = 0;
    pP_ptr->Timer1 = 30;
    pP_ptr->Old_x2 = 0;
    pP_ptr->Old_y2 = pEm->Cdir_y;
    pP_ptr->Old_z2 = 0x400;
  }
  Set_blood(pEm, base, 7);
  pP_ptr = &pEm->pSin_parts_ptr[base];
  pP_ptr->Poly_rgb = 0x102f4f;
  pEm->Routine_1 = ITEM_HANDGUN_LEON;
  Em25_dm_nml(pEm, Kan, Seq);
}

void Em25_dm_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FP(pEm)->Spark_cnt = 20;
  Set_blood(pEm, 0, 10);
  pEm->Routine_1 = ITEM_SHOTGUN;
  Em25_dm_ftl(pEm, Kan, Seq);
}

void Em25_dm_fire2(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  EM25_FREE *pFp;
  ulong i;
  ulong d0;

  pFp = EM25_FP(pEm);
  if (!pFp->No_fire) {
    for (i = 0; i < 5; i++) {
      d0 = (Rnd() & 0xf) + 3;
      pP_ptr = &pEm->pSin_parts_ptr[d0];
      if ((pP_ptr->Be_flg & (PARTS_ON | PARTS_BURST)) == PARTS_ON) {
        Set_blood(pEm, d0, 5);
      }
    }
    pFp->No_fire = 30;
  }
  *(ulong *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x1000000;
  Em25_Move(pEm, Kan, Seq);
}

void Em25_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    EM25_FP(pEm)->Dmg_type = pEm->Routine_1;
  }
  if (pEm->Water == 0) {
    pEm->Water = Water_ck(pEm->Pos_x, pEm->Pos_z);
  }
  em25_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
  Em25_float_move(pEm);
  Em_dead_flg_on(pEm);
}

void Em25_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!EM25_FP(pEm)->Die_weak) {
    (*die_nml_tbl[EM25_FP(pEm)->Place])(pEm, Kan, Seq);
  } else {
    Em25_Die_nml30(pEm, Kan, Seq);
  }
}

void Em25_Die_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    SET_MOTION(pEm, EM25_MOT_DIE_FLIP_OVER, 0, 7, 0);
    if (EM25_FP(pEm)->Dmg_type != 1) {
      Set_blood(pEm, 0, 0);
    }
    pEm->Be_flg |= (BE_NO_OMA | BE_NO_OBA);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  if (*pEm->pNow_seq & EM25_SEQ_DOWN) {
    pEm->Be_flg &= ~BE_JTG_MASK;
    if (pEm->Water) {
      switch (EM25_FP(pEm)->Dmg_type) {
        case 9:
        case 10:
        case 16:
          Set_blood(pEm, 0, 7);
          break;
      }
      EM25_FP(pEm)->Hitline = -1;
      if (!EM25_FP(pEm)->Water_rno) {
        EM25_FP(pEm)->Water_rno = 3;
        EM25_FP(pEm)->Float_flg = 1;
      }
    }
    SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
    if (!pFp->No_redie) {
      pEm->Life = 1;
      pFp->Die_weak = 1;
    }
  }
}

void Em25_Die_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*die_nml10_tbl[pEm->Routine_2])(pEm, Kan, Seq);
}

void Em25_Die_nml100(ENEMY_WORK *pEm) {
  pEm->Routine_2 = 1;
  pEm->Spd_y = 40;
  pEm->Spd_x = 0;
  pEm->Spd_z = 0;
  pEm->Cdir_z = 0;
  SET_MOTION(pEm, EM25_MOT_DIE_FLIP_OVER, 9, 0, 0);
  pEm->Pos_y += 800;
  if (EM25_FP(pEm)->Dmg_type != 1) {
    Set_blood(pEm, 0, 0);
  }
}

void Em25_Die_nml101(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;
  long Type;

  pFp = EM25_FP(pEm);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  Add_speedXYZ(pEm, 0, 0);
  pEm->Spd_y += 40;
  if (Ck_land(pEm, 0, 0, 0)) {
    pEm->Routine_2 = 2;
    pEm->Be_flg = (pEm->Be_flg & ~(BE_JTG_HIGH | BE_JTG_MID)) | 0x4000000;
    pFp->Place = 0;
    pEm->Be_flg |= (BE_NO_OMA | BE_NO_OBA);
    Snd_se_enem(EM25_FP(pEm)->Hitline < 0 ? EM25_SE_LAND_WATER : EM25_SE_LAND, pEm);
    Em25_Die_nml1010(pEm);
    if (pFp->Hitline < 0) {
      Type = pFp->Dmg_type;
      if (Type > 8 && (Type < 11 || Type == 16)) {
        Set_blood(pEm, 0, 7);
      }
    }
  }
}

void Em25_Die_nml1010(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  ulong i;

  if (EM25_FP(pEm)->Cont_flg) {
    G.Room_enemy_flg &= ~0x20;
  }
  if (EM25_FP(pEm)->Hitline <= 0) {
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 0; i < 8; i++) {
      Sv.vx = pP_ptr->Workm.t[0] + shibuki_tbl[i].vx;
      Sv.vy = pEm->Water;
      Sv.vz = pP_ptr->Workm.t[2] + shibuki_tbl[i].vz;
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, 0x2000), pEm->Cdir_y, &GsIDMATRIX, &Sv);
    }
    EM25_FP(pEm)->Water_rno = 1;
    EM25_FP(pEm)->Float_flg = 1;
  }
}

void Em25_Die_nml102(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  if (*pEm->pNow_seq & EM25_SEQ_DOWN) {
    SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
    pEm->Be_flg &= ~BE_JTG_MASK;
    if (!EM25_FP(pEm)->No_redie) {
      pEm->Life = 1;
      EM25_FP(pEm)->Die_weak = 1;
    }
  }
}

void Em25_Die_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*die_nml20_tbl[pEm->Routine_2])(pEm, Kan, Seq);
}

void Em25_Die_nml200(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Routine_2 = 1;
  pEm->Timer0 = 0x800;
  SET_MOTION(pEm, EM25_MOT_WALK_FAST, 9, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  EM25_FP(pEm)->Jump_flg = 1;
  EM25_FP(pEm)->Flip = 0;
  pEm->Spd_x = 480;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  if (EM25_FP(pEm)->Wall_pos & 1) {
    pEm->Timer0 = 0;
    pEm->Timer1 = EM25_FP(pEm)->Wall_pos * 0x400 - pEm->Cdir_y;
  } else {
    pEm->Timer1 = 0;
    pEm->Timer0 = -pEm->Cdir_x;
  }
  if (EM25_FP(pEm)->Dmg_type != 1) {
    Set_blood(pEm, 0, 0);
  }
}

void Em25_Die_nml201(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  EM25_FREE *pFp;
  long Type;

  pFp = EM25_FP(pEm);
  Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
  pEm->Spd_x += 40;
  if (Ck_land(pEm, 400, 0, 0)) {
    pEm->Cdir_x = 0;
    pEm->Cdir_z = 0;
    pEm->Cdir_y = -(EM25_FP(pEm)->Sc_dir + (EM25_FP(pEm)->Wall_pos << 10) * (EM25_FP(pEm)->Wall_pos & 1));
    pEm->Routine_2 = 2;
    pFp->Place = 0;
    pEm->Be_flg |= (BE_NO_OMA | BE_NO_OBA);
    SET_MOTION(pEm, EM25_MOT_DIE_FLIP_OVER, 9, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
    pEm->Atd[0] = Em25_hit_tbl[0];
    pFp->Kage_routine = 0;
    Snd_se_enem(EM25_FP(pEm)->Hitline < 0 ? EM25_SE_LAND_WATER : EM25_SE_LAND, pEm);
    Em25_Die_nml1010(pEm);
    if (pFp->Hitline < 0) {
      Type = pFp->Dmg_type;
      if (Type > 8 && (Type < 11 || Type == 16)) {
        Set_blood(pEm, 0, 7);
      }
    }
  }
}

void Em25_Die_nml30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SET_MOTION(pEm, EM25_MOT_DEAD_FLIPPED, 0, 7, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 1);
  Set_blood(pEm, 0, 0);
  SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
  pEm->Be_flg |= (BE_NO_OMA | BE_NO_OBA);
  if (EM25_FP(pEm)->Hitline < 0) {
    pEm->Pos_y = pEm->Water + 70;
  }
}

void Em25_Die_ftl(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!EM25_FP(pEm)->Die_weak) {
    (*die_ftl_tbl[EM25_FP(pEm)->Place])(pEm, Kan, Seq);
  } else {
    Em25_Die_ftl30(pEm, Kan, Seq);
  }
}

void Em25_Die_ftl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    EM25_FP(pEm)->Hitline = 1;
    SET_MOTION(pEm, EM25_MOT_DIE_FLIP_OVER, 0, 7, 0);
    pEm->Be_flg |= BE_NO_OBA;
    Set_blood(pEm, 0x13, 1);
    Die_break_set(pEm);
    Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 6);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  if ((*pEm->pNow_seq & EM25_SEQ_FTL_DOWN) != 0) {
    if (pEm->Water) {
      switch (EM25_FP(pEm)->Dmg_type) {
        case 9:
        case 10:
        case 16:
          Set_blood(pEm, 0, 7);
          break;
      }
      EM25_FP(pEm)->Hitline = -1;
      if (!EM25_FP(pEm)->Water_rno) {
        EM25_FP(pEm)->Water_rno = 3;
        EM25_FP(pEm)->Float_flg = 1;
      }
    }
    SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
  }
}

void Em25_Die_ftl10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!pEm->Routine_2) {
    Set_blood(pEm, 19, 1);
    Die_break_set(pEm);
    Em25_Set_child(pEm, 8196, (Rnd() & 3) + 6);
  }
  Em25_Die_nml10(pEm, Kan, Seq);
}

void Em25_Die_ftl20(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*die_ftl20_tbl[pEm->Routine_2])(pEm, Kan, Seq);
}

void Em25_Die_ftl200(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Routine_2 = 1;
  pEm->Timer0 = 0x800;
  SET_MOTION(pEm, EM25_MOT_WALK_FAST, 9, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  EM25_FP(pEm)->Jump_flg = 1;
  EM25_FP(pEm)->Flip = 0;
  pEm->Spd_x = 480;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  if (EM25_FP(pEm)->Wall_pos & 1) {
    pEm->Timer0 = 0;
    pEm->Timer1 = EM25_FP(pEm)->Wall_pos * 0x400 - pEm->Cdir_y;
  } else {
    pEm->Timer1 = 0;
    pEm->Timer0 = -pEm->Cdir_x;
  }
  Die_break_set(pEm);
  Set_blood(pEm, 19, 1);
  Em25_Set_child(pEm, 0x2004, (Rnd() & 3) + 6);
}

void Em25_Die_ftl30(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SET_MOTION(pEm, EM25_MOT_DEAD_FLIPPED, 0, 7, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
  Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 6);
  Set_blood(pEm, 19, 1);
  Die_break_set(pEm);
  SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
  pEm->Be_flg |= (BE_NO_OMA | BE_NO_OBA);
  if (EM25_FP(pEm)->Hitline < 0) {
    pEm->Pos_y = pEm->Water + 70;
  }
}

void Die_break_set(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  ulong i;

  pEm->Neck_flg |= NECK_OFF;
  pP = &pEm->pSin_parts_ptr[19];
  pP->Be_flg |= G.Option_flg & OPT_VIOLENCE_HIGH ? PARTS_BURST : 0;
  BOMB_FP(pP)->V0_x = pEm->Cdir_y + 0x800;
  BOMB_FP(pP)->V0_y = -240;
  BOMB_FP(pP)->Cnt0 = 0;
  BOMB_FP(pP)->V0_z = 0;
  BOMB_FP(pP)->G = 15;
  BOMB_FP(pP)->Gxz = 0;
  pP->Poly_rgb = 0x2f2f2f;
  Set_blood(pEm, 19, 1);
  for (i = 0; i < 4; i++) {
    Set_blood(pEm, 19, 2);
  }
}

void Em25_Die_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong d0;
  ulong d1;

  if (!pEm->Routine_2 && !EM25_FP(pEm)->Die_weak) {
    d1 = 4;
    if (pEm->Water) {
      d1 = 5;
    }
    Set_blood(pEm, 0, d1);
    for (i = 0; i < 3; i++) {
      d0 = (Rnd() & 0xf) + 3;
      pP_ptr = &pEm->pSin_parts_ptr[d0];
      if ((pP_ptr->Be_flg & (PARTS_ON | PARTS_BURST)) == PARTS_ON) {
        Set_blood(pEm, d0, d1);
        Set_blood(pEm, d0, 5);
      }
    }
  }
  Em25_Die_ftl(pEm, Kan, Seq);
}

void Em25_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong d0;
  ulong d1;

  if (!pEm->Routine_2 && !EM25_FP(pEm)->Die_weak) {
    d1 = 4;
    if (pEm->Water) {
      d1 = 5;
    }
    Set_blood(pEm, 0, d1);
    for (i = 0; i < 4; i++) {
      d0 = (Rnd() & 0xf) + 3;
      pP_ptr = &pEm->pSin_parts_ptr[d0];
      if ((pP_ptr->Be_flg & PARTS_ON) && (!(G.Option_flg & OPT_VIOLENCE_HIGH) || !(pP_ptr->Be_flg & PARTS_BURST))) {
        Set_blood(pEm, d0, d1);
        Set_blood(pEm, d0, 5);
      }
    }
    Chg_modelcol(pEm, 0x202f2f);
  }
  Em25_Die_nml(pEm, Kan, Seq);
}

void Em25_Die_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;

  if (!pEm->Routine_2 && !EM25_FP(pEm)->Die_weak) {
    pP_ptr = &pEm->pSin_parts_ptr[19];
    pP_ptr->Be_flg |= PARTS_RYU;
    RYU_FP(pP_ptr)->Gt3_y = 0;
    RYU_FP(pP_ptr)->Gt4_y = 0;
    RYU_FP(pP_ptr)->R_timer = 90;
    RYU_FP(pP_ptr)->Gt3_gy = 100;
    RYU_FP(pP_ptr)->Gt4_gy = 100;
    Chg_modelcol(pEm, 0x101f3f);
    Set_blood(pEm, 19, 7);
    Set_blood(pEm, 0, 6);
    Set_blood(pEm, 1, 6);
    EM25_FP(pEm)->No_redie = 1;
  }
  Em25_Die_nml(pEm, Kan, Seq);
}

void Em25_Die_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (!EM25_FP(pEm)->Die_weak) {
    Chg_modelcol(pEm, 0x3f3f3f);
    EM25_FP(pEm)->Spark_cnt = 30;
    Set_blood(pEm, 19, 10);
    Set_blood(pEm, 0, 10);
  }
  pEm->Routine_1 = ITEM_HANDGUN_LEON;
  Em25_Die_nml(pEm, Kan, Seq);
}

void Em25_Scenario(void) {
}

void Em25_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (pEm->Routine_1 == 0) {
    if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
      pEm->Routine_1 = 1;
      pEm->Timer2 = (Rnd() & 0x1f) + 30;
    }
  } else if (--pEm->Timer2 == 0) {
    SET_MOTION(pEm, EM25_MOT_DEAD_FLIPPED, 0, 7, 0);
    pEm->Routine_1 = 0;
  }
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    EM25_FP(pEm)->Kage_routine = 2;
    pEm->Timer1 = 0;
  }
  if (EM25_FP(pEm)->Hitline < 0) {
    Em25_float_move(pEm);
  }
  pEm->Be_flg |= BE_JTG_LOW;
  if (pEm->Pos_y < G.Player.Pos_y) {
    pEm->Be_flg |= BE_JTG_MID;
  }
}

void Em25_kage_move(ENEMY_WORK *pEm) {
  KAGE_WORK *pKage;

  pKage = pEm->pKage_work;
  switch (EM25_FP(pEm)->Kage_routine) {
    case 0:
      if (!Water_ck(pEm->Pos_x, pEm->Pos_z)) {
        pEm->Be_flg &= ~BE_NO_SHADOW;
        break;
      }
    case 1:
      pEm->Be_flg |= BE_NO_SHADOW;
      break;
    case 2:
      if (Water_ck(pEm->Pos_x, pEm->Pos_z)) {
        break;
      }
      EM25_FP(pEm)->Kage_routine = 3;
      Kage_work9_color_set(pKage, 0xbf10bf00);
      pEm->Be_flg &= ~BE_NO_SHADOW;
      pEm->Timer3 = 90;
    case 3:
      pKage->Half_x += 8;
      pKage->Half_z += 8;
      if (!--pEm->Timer3) {
        EM25_FP(pEm)->Kage_routine = 4;
      }
      break;
    case 4:
      break;
  }
}

void Em25_float_move(ENEMY_WORK *pEm) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (!pFp->Water_rno) {
    return;
  }
  if (!pEm->Water) {
    pFp->Hitline = 1;
    pFp->Float_flg = 0;
    pEm->Pos_y = pEm->Ground;
    return;
  }
  switch (pFp->Water_rno) {
    case 1:
      pFp->Water_rno = 2;
      pEm->Spd_y = 140;
      pFp->Water_ofs_y = 0;
    case 2:
      pFp->Water_ofs_y += pEm->Spd_y;
      pEm->Pos_y = pEm->Water + 70 + pFp->Water_ofs_y;
      pEm->Spd_y -= 15;
      if (pEm->Spd_y <= 0) {
        if (pEm->Spd_y < -70) {
          pEm->Spd_y = -70;
        }
        if (pEm->Pos_y <= pEm->Water) {
          pEm->Pos_y = pEm->Water;
          pFp->Water_rno = 3;
        }
      } else if (pEm->Pos_y >= pEm->Ground) {
        pEm->Pos_y = pEm->Ground;
        pEm->Spd_y = 0;
      }
      break;
    case 3:
      pEm->Pos_y = pEm->Water + 70 + float_fy[(pEm->Timer1++ & 0x3f) >> 3];
      break;
  }
}

void Em25_foot_set(ENEMY_WORK *pEm, uchar Flg) {
  PARTS_W *pP_ptr;
  uchar no;
  MATRIX Tm;
  short dx;
  short dz;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &Tm);
  pP_ptr = &pP_ptr[(Flg << 3) + 4];
  no = Flg << 2;
  if (EM25_FP(pEm)->Foot_flg >> no & 1) {
    pEm->Spd_x = 0;
  } else {
    CompM(&Tm, (MATRIX *)pP_ptr[-1].M, &Tm);
    CompM(&Tm, (MATRIX *)pP_ptr->M, &Tm);
    dx = Tm.t[0] - pP_ptr->Workm.t[0];
    dz = Tm.t[2] - pP_ptr->Workm.t[2];
    pEm->Spd_x = SquareRoot0(dx * dx + dz * dz);
  }
}

long Em25_goto00(ENEMY_WORK *pEm, short Add_dir) {
  PLAYER_WORK *pPl;
  long Ck;

  if (EM25_FP(pEm)->Target_pl) {
    pPl = (PLAYER_WORK *)G.pEnemy[1];
  } else {
    pPl = &G.Player;
  }
  if (EM25_FP(pEm)->Place) {
    Ck = Goto00_ck(pEm, pEm->Pos_x - (pPl->Pos_x - pEm->Pos_x), pEm->Pos_z - (pPl->Pos_z - pEm->Pos_z), Add_dir);
  } else {
    Ck = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, Add_dir);
  }
  return Ck;
}

long Ck_lock_wall(ENEMY_WORK *pEm) {
  SCA_DATA **ppScd;
  EM25_FREE *pFp;
  ushort pos;

  ppScd = G.pSca_hit_data;
  pFp = EM25_FP(pEm);
  while (*ppScd) {
    pos = Sca_get_dir((VECTOR *)&pEm->Pos_x, *ppScd);
    pFp->pWall = *ppScd++;
    pFp->Sc_dir = pos << 10;
    if (pFp->Sc_dir == (short)((ushort)pEm->Cdir_y + 512 & 0xc00) && pFp->pWall->Floor >= -pEm->Pos_y / 1800) {
      return pos + 1;
    }
  }
  return 0;
}

void Em25_wall_rot(ENEMY_WORK *pEm, short Dir) {
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (pFp->Wall_pos & 1) {
    pEm->Cdir_y += Dir;
  } else {
    if (!(pFp->Wall_pos & 2)) {
      Dir = -Dir;
    }
    pEm->Cdir_x += Dir;
  }
  pFp->Sc_dir += Dir;
}

void Em25_add_speed(ENEMY_WORK *pEm, short Add_x, short Add_y, short Add_z) {
  SVECTOR Sv;
  MATRIX M;

  Sv.vx = pEm->Cdir_x + Add_x;
  Sv.vy = pEm->Cdir_y + Add_y;
  Sv.vz = pEm->Cdir_z + Add_z;
  RotMatrix(&Sv, &M);
  ApplyMatrixSV(&M, (SVECTOR *)&pEm->Spd_x, &Sv);
  pEm->Pos_x += Sv.vx;
  pEm->Pos_y += Sv.vy;
  pEm->Pos_z += Sv.vz;
}

long Ck_wall_edge(ENEMY_WORK *pEm, short Scdir) {
  SCA_DATA *pSc;
  uchar wall;
  short pos;

  wall = EM25_FP(pEm)->Wall_pos;
  pSc = EM25_FP(pEm)->pWall;
  if (wall & 1) {
    pos = Scdir - 1024;
    pos += wall << 10;
    if (pos == 1024) {
      return pEm->Pos_x < Sca_get_pos(2, pSc) + 2500;
    } else {
      return pEm->Pos_x > Sca_get_pos(0, pSc) - 2500;
    }
  }
  if (Scdir == 1024) {
    return pEm->Pos_z > Sca_get_pos(3, pSc) - 2500;
  } else {
    return pEm->Pos_z < Sca_get_pos(1, pSc) + 2500;
  }
}

long Ck_near_wall(ENEMY_WORK *pEm, SCA_DATA *pSc, short dir) {
  long edge;
  ENEMY_WORK *pTg;
  long d;

  pTg = EM25_FP(pEm)->Target_pl ? G.pEnemy[1] : (ENEMY_WORK *)&G.Player;
  edge = Sca_get_pos(dir, pSc);
  if (dir & 1) {
    if (abs(pTg->Pos_z - edge) < 3000) {
      return 1;
    }
  } else {
    d = pTg->Pos_x - edge;
    if (d < 0) {
      d = -d;
    }
    if (d < 3000) {
      return 1;
    }
  }
  return 0;
}

long Ck_wall_other(ENEMY_WORK *pEm, short R) {
  SCA_DATA **ppSca;

  if (Sca_ck_hit((VECTOR *)&pEm->Pos_x, R, 1 << pEm->nFloor, 0x400)) {
    for (ppSca = G.pSca_hit_data; *ppSca; ppSca++) {
      if (*ppSca != EM25_FP(pEm)->pWall && (ulong)(-pEm->Pos_y / 1800) <= (*ppSca)->Floor) {
        return 1;
      }
    }
  }
  return 0;
}

short Ck_wall_to_pl(ENEMY_WORK *pEm, short Add_dir) {
  PLAYER_WORK *pPl;
  short Cdir_x;
  short Cdir_y;
  short Cdir_z;
  short Ck;

  if (EM25_FP(pEm)->Target_pl) {
    pPl = (PLAYER_WORK *)G.pEnemy[1];
  } else {
    pPl = &G.Player;
  }
  Cdir_x = pEm->Cdir_x;
  Cdir_z = pEm->Cdir_z;
  Cdir_y = pEm->Cdir_y;
  pEm->Cdir_x = 0;
  pEm->Cdir_z = 0;
  pEm->Cdir_y = EM25_FP(pEm)->Wall_pos << 10 & 0xfff;
  Ck = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, Add_dir);
  pEm->Cdir_x = Cdir_x;
  pEm->Cdir_y = Cdir_y;
  pEm->Cdir_z = Cdir_z;
  return Ck;
}

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  SVECTOR Sv2;
  EM20_BLOOD_TBL *tbl;
  long dir;
  long Id;
  MATRIX M;

  tbl = &blood_id_tbl[type & 0x7f];
  dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pEm->Pos_x, pEm->Pos_z);
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr += parts;
  Id = tbl->Id & 0x7f;
  if (tbl->Id & 0x80) {
    Sv.vx = 0;
    Sv.vy = -100;
    Sv.vz = 0;
    Esp_call(ESP_BIT(Id, tbl->Type, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
  } else {
    Sv.vx = 0;
    Sv.vy = dir;
    Sv.vz = 0;
    RotMatrix(&Sv, &M);
    Sv2.vx = Sv2.vy = Sv2.vz = 0;
    switch (EM25_FP(pEm)->Place) {
      case 1:
        Sv2.vy = 800;
        break;
      case 2:
      case 3:
        Sv2.vx = 400;
        break;
    }
    ApplyMatrixSV(&M, &Sv2, &Sv);
    Sv.vx += pP_ptr->Workm.t[0];
    Sv.vy += pP_ptr->Workm.t[1];
    Sv.vz += pP_ptr->Workm.t[2];
    if (type & 0x80) {
      Sv.vy = pEm->Water;
    }
    Esp_call(ESP_BIT(Id, tbl->Type, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
  }
}

void Set_poison(ENEMY_WORK *pEm, ulong Type, short Dir) {
  PARTS_W *pP_ptr;
  SVECTOR sv;
  SVECTOR sv2;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  Sca_get_ground((VECTOR *)&pEm->Pos_x, 100, 0x400, 0);
  if (!(Type & 0x80)) {
    sv.vx = 1000;
    sv.vy = 0;
    sv.vz = -100;
    Esp_call(ESP_BIT(ESP_POISON, Type, 0x1000), Dir, &pP_ptr->Workm, &sv);
  } else {
    sv.vx = pEm->Cdir_x;
    sv.vy = pEm->Cdir_y;
    sv.vz = pEm->Cdir_z;
    RotMatrix(&sv, &M);
    sv2.vx = 1000;
    sv2.vy = 0;
    sv2.vz = -100;
    ApplyMatrixSV(&M, &sv2, &sv);
    sv.vx += pP_ptr->Workm.t[0];
    sv.vy += pP_ptr->Workm.t[1];
    sv.vz += pP_ptr->Workm.t[2];
    Esp_call(ESP_BIT(ESP_POISON, Type & 0x7f, 0x1000), Dir, &GsIDMATRIX, &sv);
  }
}

long atck_ck_main(ENEMY_WORK *pEm, ulong pl, long R) {
  ENEMY_WORK *pTg;
  long dist;
  long ck;

  if (pl) {
    pTg = G.pEnemy[1];
    dist = pEm->L_spl & 0x3fffffff;
  } else {
    pTg = (ENEMY_WORK *)&G.Player;
    dist = pEm->L_pl;
  }
  if (dist < R) {
    if (!(pTg->Damage_cnt & DAMAGE_LOCK)) {
      if (pl) {
        ck = Spl_life_down(pEm, 20, LIFE_DOWN_CAN_KILL);
      } else {
        ck = Pl_life_down(20, LIFE_DOWN_CAN_KILL);
      }
      if (ck != 2) {
        Em25_Pl_to_dmg(pl, Cdir_ck(pEm, pTg));
        return 1;
      }
      Em25_Pl_to_die(pl);
      return 1;
    }
    return 0;
  }
  return 0;
}

long Em25_atck_ck(ENEMY_WORK *pEm, long R, long H) {
  long d;

  d = pEm->Pos_y - G.Player.Pos_y;
  if (d < 0) {
    d = -d;
  }
  if (d < H) {
    if (atck_ck_main(pEm, 0, R)) {
      Snd_se_enem(EM25_SE_ATTACK_HIT, pEm);
      Rumble_pulse(2, 0);
      Rumble_set(8, 200, 0);
      return 1;
    }
  }
  if (G.Status_flg & STAT_SUB_PLAYER) {
    d = pEm->Pos_y - G.pEnemy[1]->Pos_y;
    if (abs(d) < H && atck_ck_main(pEm, 1, R)) {
      Snd_se_enem(EM25_SE_ATTACK_HIT, pEm);
      return 1;
    }
  }
  return 0;
}

long Foot_break_set(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  ulong i;
  ulong base;
  ulong no;
  EM25_FREE *pFp;

  pFp = EM25_FP(pEm);
  if (pFp->Dmg_type == 14) {
    return 1;
  }
  no = Rnd() & 7;
  if (pFp->Foot_cnt >= 3 && !(pFp->Foot_flg >> no & 1)) {
    pFp->Foot_flg |= 1 << no;
    pFp->Foot_cnt--;
    base = no * 2 + 3;
    for (i = base; i <= base + 1; i++) {
      pP_ptr = &pEm->pSin_parts_ptr[i];
      pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_BURST : 0;
      BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 2048;
      BOMB_FP(pP_ptr)->Cnt0 = 0;
      BOMB_FP(pP_ptr)->V0_z = 600;
      BOMB_FP(pP_ptr)->V0_y = -120;
      BOMB_FP(pP_ptr)->G = 10;
      BOMB_FP(pP_ptr)->Gxz = -100;
      pP_ptr->Poly_rgb = 0x2f2f2f;
    }
    Set_blood(pEm, base, 1);
    return 0;
  }
  Set_blood(pEm, 19, 1);
  return 1;
}

void Em25_Set_child(ENEMY_WORK *pEm, ushort type, uchar cnt) {
  ENEMY_WORK *pWk;
  ulong total;

  if (EM25_FP(pEm)->Dmg_type == 14) {
    return;
  }
  total = Ck_em_id(pEm, 0, 38, 0);
  if (total + cnt >= 18) {
    if (!(cnt = 17 - total)) {
      return;
    }
  }
  while (cnt--) {
    pWk = Set_enemy_work(EM_SPIDER_CHILD);
    if (!pWk) {
      return;
    }
    pWk->Type = type | (pEm->Water ? 1 : 0);
    pWk->Pos_x = pEm->Pos_x;
    pWk->Pos_y = pEm->Pos_y;
    pWk->Pos_z = pEm->Pos_z;
    if (EM25_FP(pEm)->Place < 2) {
      pWk->Cdir_y = Rnd() << 4;
    } else {
      pWk->Cdir_y = (EM25_FP(pEm)->Wall_pos << 10) + ((Rnd() << 2) - 512);
    }
    pWk->nOba = 1;
    pWk->Atd[0] = Em25_hit_tbl[3];
  }
}

void Em25_Pl_to_dmg(ulong pl, uchar dir) {
  PLAYER_WORK *pPl;

  if (pl) {
    pPl = (PLAYER_WORK *)G.pEnemy[1];
  } else {
    pPl = &G.Player;
  }
  pPl->Routine_0 = RT_DAMAGE;
  pPl->Routine_1 = dir + PL_DM_STAGGER;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
  pPl->Damage_cnt |= DAMAGE_LOCK;
}

void Em25_Pl_to_die(ulong Target) {
  PLAYER_WORK *pPl;

  if (Target) {
    pPl = (PLAYER_WORK *)G.pEnemy[1];
  } else {
    pPl = &G.Player;
  }
  pPl->Routine_0 = RT_DIE;
  pPl->Routine_1 = 0;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
}

PLAYER_WORK *Get_target_pl(ENEMY_WORK *pEm) {
  PLAYER_WORK *pTg;

  pTg = &G.Player;
  EM25_FP(pEm)->Target_pl = 0;
  if ((G.Status_flg & STAT_SUB_PLAYER) && (pEm->L_spl & 0xc0000000) == 0x40000000 &&
      (pEm->L_spl & 0x3fffffff) < pEm->L_pl) {
    pTg = (PLAYER_WORK *)G.pEnemy[1];
    EM25_FP(pEm)->Target_pl = 1;
  }
  return pTg;
}

void Set_foot_se(ENEMY_WORK *pEm) {
  if (*pEm->pNow_seq & EM25_SEQ_STEP) {
    Snd_se_enem(pEm->Water ? EM25_SE_STEP_WATER : foot_se_tbl[EM25_FP(pEm)->Foot_se], pEm);
    EM25_FP(pEm)->Foot_se = (EM25_FP(pEm)->Foot_se + 1) % 3;
  }
}

void Chg_modelcol(ENEMY_WORK *pEm, ulong Rgb) {
  PARTS_W *pP_ptr;
  ulong i;

  for (i = 0; i < 20; i++) {
    pP_ptr = &pEm->pSin_parts_ptr[i];
    pP_ptr->Poly_rgb = Rgb;
  }
}

long Ck_land(ENEMY_WORK *pEm, long Fe, long Fg, long Fw) {
  if (pEm->Water < pEm->Ground) {
    if (pEm->Pos_y + Fe >= pEm->Water) {
      pEm->Pos_y = pEm->Water + Fw;
      EM25_FP(pEm)->Hitline = -1;
      return -1;
    }
    return 0;
  }
  if (pEm->Pos_y + Fe >= pEm->Ground) {
    pEm->Pos_y = pEm->Ground + Fg;
    EM25_FP(pEm)->Hitline = 1;
    return 1;
  }
  return 0;
}

void Em25_spark_move(ENEMY_WORK *pEm) {
  ulong i;
  ulong No;
  PARTS_W *pP;

  if (EM25_FP(pEm)->Spark_cnt) {
    if (--EM25_FP(pEm)->Spark_cnt & 1) {
      for (i = 0; i < 3; i++) {
        No = biripos_tbl[Rnd() & 7];
        pP = &pEm->pSin_parts_ptr[No];
        if ((pP->Be_flg & (PARTS_ON | PARTS_BURST)) == PARTS_ON) {
          Set_blood(pEm, No, 9);
        }
      }
    }
  }
}

void Set_gunrange(ENEMY_WORK *pEm) {
  ENEMY_WORK *pTg;
  long dh;

  pTg = (ENEMY_WORK *)&G.Player;
  pEm->Be_flg &= ~BE_JTG_MASK;
  switch (EM25_FP(pEm)->Place) {
    case 0:
      pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
      break;
    case 1:
      pEm->Be_flg |= BE_JTG_HIGH;
      break;
    case 2:
    case 3:
      dh = pTg->Pos_y - pEm->Pos_y;
      if (dh > 4200) {
        pEm->Be_flg |= BE_JTG_HIGH;
      } else {
        pEm->Be_flg |= (BE_JTG_HIGH | BE_JTG_MID);
        if (dh < 2100) {
          pEm->Be_flg |= BE_JTG_LOW;
        }
      }
      break;
  }
}
