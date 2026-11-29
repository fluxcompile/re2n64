#include "common/common.h"
#include "block17/em26.h"

void (*Em26_routine_0[8])() = {Em26_Init, Em26_Move, Em26_Damage, Em26_Die, Em26_Scenario, 0, 0, Em26_Dead};
uchar routine_tbl[6] = {EM26_MV_IDLE, EM26_MV_IDLE, EM26_MV_WALK, EM26_MV_SWIM, EM26_MV_FALL, EM26_MV_FALL};
void (*em26_move_tbl[5])() = {Em26_Mv_dummy, Em26_Mv_walk, Em26_Mv_fall, Em26_Mv_jump, Em26_Mv_swim};
void (*mv_walk_tbl[2])() = {Em26_Mv_walk00, Em26_Mv_walk10};
uchar dieblood_type_tbl[21] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 0, 0, 0, 0, 3, 0, 0, 0, 0};
EM20_BLOOD_TBL blood_id_tbl[5] = {{0x00, 0x19, 0x0000, 0x1000}, {0x00, 0x01, 0x0800, 0x0800},
                                  {0x1A, 0x00, 0x0000, 0x0400},
                                  {0x05, 0x04, 0x0000, 0x1000}, {0x04, 0x0F, 0x0000, 0x0C00}};

void Em126(ENEMY_WORK *pEm) {
  if (!(G.Stop_flg & STOP_ENEMY)) {
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    (*Em26_routine_0[pEm->Routine_0])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    pEm->nFloor = -pEm->Pos_y / 1800;
    if (pEm->Be_flg) {
      Oba_ck_em(pEm);
      Sca_ck_em(pEm, 0x400);
    }
  }
}

void Em26_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ulong i;

  pEm->Life = 1;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  for (i = 0; i < 12; i++) {
    pEm->Free[i] = 0;
  }
  SET_MOTION(pEm, 0, 0, 15, 0);
  pEm->Be_flg |= (BE_BLOOD_MASK | BE_JTG_LOW);
  EM26_FP(pEm)->kasakasarot = 120;
  EM26_FP(pEm)->No_catch_cnt = Rnd() & 0x1f;
  EM26_FP(pEm)->pTarget_pl = &G.Player;
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -10;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 10;
  pEm->Atd[0].At_h = 10;
  pEm->Atd[0].At_d = 10;
  pEm->Atd[0].W = 10;
  pEm->Atd[0].D = 10;
  pEm->Eff_at_r = 20;
  pEm->Spd_x = 0;
  pEm->Spd_y = 0;
  pEm->Spd_z = 0;
  pEm->Cdir_x = 0;
  pEm->Cdir_z = 0;
  pEm->Damage_cnt = 6;
  pEm->Timer0 = 0;
  *(ulong *)&pEm->Routine_0 = (routine_tbl[(uchar)pEm->Type] << 16) + 0x01000000;
  switch ((uchar)pEm->Type) {
    case 0:
      pEm->Be_flg |= (BE_NO_DRAW | BE_NO_SHADOW | BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
      pEm->Life = -1;
      pEm->Type |= TYPE_SCE;
      break;
    case 4:
    case 5:
      pEm->Be_flg &= ~BE_JTG_MASK;
      pEm->Be_flg |= BE_NO_OBA;
      pEm->Spd_x = 200;
      break;
    case 1:
    case 2:
    case 3:
      break;
  }
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0xc800c8, 0, (VECTOR *)&pEm->Pos_x);
  if (Water_ck(pEm->Pos_x, pEm->Pos_z)) {
    pEm->Be_flg |= BE_NO_SHADOW;
  }
}

void Em26_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*em26_move_tbl[pEm->Routine_1])();
}

void Em26_Mv_dummy(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
}

void Em26_Mv_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  long Dir0;
  long dist;

  (*mv_walk_tbl[pEm->Routine_2])(pEm, Kan, Seq);
  pTg = EM26_FP(pEm)->pTarget_pl;
  Dir0 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 256);
  if (EM26_FP(pEm)->No_catch_cnt) {
    EM26_FP(pEm)->No_catch_cnt--;
  }
  dist = pTg == &G.Player ? pEm->L_pl : pEm->L_spl;
  if (dist < 2000 && !Dir0 && !EM26_FP(pEm)->No_catch_cnt && !(pTg->Damage_cnt & DAMAGE_LOCK)) {
    pEm->Routine_1 = EM26_MV_JUMP;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
  pTg = &G.Player;
  if (pEm->L_pl < 500 && (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_WALK)) && pEm->nFloor == pTg->nFloor) {
    if ((*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, PL_MV_WALK, 0, 0) ||
        (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, PL_MV_RUN, 0, 0) ||
        (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, PL_MV_BACK_WALK, 0, 0) ||
        (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, PL_MV_TURN, 0, 0)) {
      SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
      Rumble_pulse(1, 0);
      Rumble_set(3, 0x50, 0);
    }
  }
  if (G.Status_flg & STAT_SUB_PLAYER) {
    pTg = (PLAYER_WORK *)G.pEnemy[1];
    if (pEm->nFloor == pTg->nFloor && (pEm->L_spl & 0x3fffffff) < 500) {
      if ((*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, AIDA_MV_WALK, 0, 0) ||
          (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, AIDA_MV_RUN, 0, 0) ||
          (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, AIDA_MV_MAKE_WAY, 0, 0) ||
          (*(ulong *)&pTg->Routine_0 & 0xffff0000) == ROUTINE(RT_MOVE, AIDA_MV_FACE_PLAYER, 0, 0)) {
        SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
      }
    }
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
}

void Em26_Mv_walk00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Timer0 = (Rnd() + 30) & (EM26_FP(pEm)->Atck_flg * 30 + 63);
      EM26_FP(pEm)->Atck_flg = 0;
      EM26_FP(pEm)->Chase_rot = (0x1111 >> (Rnd() & 0xf)) & 1 ? -64 : 64;
      if (G.Status_flg & STAT_SUB_PLAYER) {
        if (pEm->L_pl < (pEm->L_spl & 0x3fffffff)) {
          EM26_FP(pEm)->pTarget_pl = &G.Player;
        } else {
          EM26_FP(pEm)->pTarget_pl = (PLAYER_WORK *)G.pEnemy[1];
        }
      }
    case 1:
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE_2_3(pEm, 1, 0);
      }
  }
  if (!Get_sc_hit(pEm)) {
    pEm->Routine_1 = EM26_MV_FALL;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}

void Em26_Mv_walk10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;

  pTg = EM26_FP(pEm)->pTarget_pl;
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Spd_x = (Rnd() & 0x3f) + 90;
      pEm->Spd_z = 0;
      pEm->Timer0 = Rnd() & 0x4e;
    case 1:
      Goto00(pEm, pTg->Pos_x, pTg->Pos_z, EM26_FP(pEm)->Chase_rot);
      pEm->Cdir_y += EM26_FP(pEm)->kasakasarot;
      EM26_FP(pEm)->kasakasarot *= -1;
      if (--pEm->Timer0 == -1) {
        SET_ROUTINE_2_3(pEm, 0, 0);
      }
  }
  Add_speedXZ(pEm, EM26_FP(pEm)->kasakasarot);
  if (Water_ck(pEm->Pos_x, pEm->Pos_z)) {
    pEm->Pos_x = pEm->Old_x;
    pEm->Pos_y = pEm->Old_y;
    pEm->Pos_z = pEm->Old_z;
  } else if (!Get_sc_hit(pEm)) {
    pEm->Routine_1 = EM26_MV_FALL;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
}

void Em26_Mv_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long hit;

  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    pEm->Spd_y = 40;
    EM26_FP(pEm)->Jump_flg = 1;
    pEm->Be_flg |= BE_NO_OBA;
  }
  Add_speedXYZ(pEm, 0, 0);
  if (pEm->Spd_y >= 800) {
    pEm->Spd_y = 800;
  } else {
    pEm->Spd_y += 40;
  }
  pEm->Damage_cnt = 0xff;
  hit = Get_sc_hit(pEm);
  if (hit) {
    pEm->Damage_cnt = 0;
    EM26_FP(pEm)->Jump_flg = 0;
    pEm->Be_flg = (pEm->Be_flg & ~BE_NO_OBA) | 0x4000000;
    if (hit < 0) {
      pEm->Pos_y = hit + 10;
      pEm->Routine_1 = EM26_MV_SWIM;
      Set_blood(pEm, 0, 0x82);
      pEm->Be_flg |= BE_NO_SHADOW;
    } else {
      pEm->Routine_1 = EM26_MV_WALK;
      pEm->Pos_y = pEm->Ground;
      pEm->Be_flg &= ~BE_NO_SHADOW;
    }
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
}

void Em26_Mv_jump(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  long hit;
  EM26_FREE *pFp;

  pFp = EM26_FP(pEm);
  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    pEm->Spd_x = (Rnd() & 0x3f) + 90;
    pEm->Spd_y = -300;
    pEm->Be_flg |= BE_JTG_MID;
    pFp->Atck_flg = 0;
    pFp->Jump_flg = 1;
  }
  Add_speedXYZ(pEm, 0, 0);
  pEm->Spd_y += 40;
  if (!Em26_atck_ck(pEm, 0) && (G.Status_flg & STAT_SUB_PLAYER)) {
    Em26_atck_ck(pEm, 1);
  }
  hit = Get_sc_hit(pEm);
  if (hit) {
    pEm->Be_flg &= ~BE_JTG_MID;
    pFp->Jump_flg = 0;
    if (hit < 0) {
      Set_blood(pEm, 0, 0x82);
      pEm->Life = -1;
      pEm->Pos_y = hit + 10;
      SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
      pEm->Be_flg |= BE_NO_SHADOW;
    } else {
      pEm->Routine_1 = EM26_MV_WALK;
      SET_ROUTINE_2_3(pEm, 0, 0);
      pFp->No_catch_cnt = (Rnd() & 0x1f) + 30;
      pEm->Be_flg &= ~BE_NO_SHADOW;
      pEm->Pos_y = pEm->Ground;
    }
  }
}

void Em26_Mv_swim(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PLAYER_WORK *pTg;
  long Dir0;
  long dist;

  pTg = EM26_FP(pEm)->pTarget_pl;
  if (!pEm->Routine_2) {
    pEm->Routine_2 = 1;
    pEm->Timer0 = 450;
    pEm->Timer1 = Rnd() & 1 ? 32 : -32;
    pEm->Timer2 = Rnd() & 0x1f;
    pEm->Be_flg |= (BE_JTG_MID | BE_JTG_LOW);
  }
  Dir0 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 256);
  pEm->Cdir_y += EM26_FP(pEm)->kasakasarot + pEm->Timer1;
  EM26_FP(pEm)->kasakasarot *= -1;
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  if (!(++pEm->Timer2 & 0xf)) {
    Set_blood(pEm, 0, 130);
    pEm->Timer2 += Rnd() & 7;
  }
  dist = EM26_FP(pEm)->pTarget_pl == &G.Player ? pEm->L_pl : pEm->L_spl;
  if (dist < 2000 && !Dir0 && !(pTg->Damage_cnt & DAMAGE_LOCK)) {
    pEm->Routine_1 = EM26_MV_JUMP;
    SET_ROUTINE_2_3(pEm, 0, 0);
  }
  pEm->Pos_y = pEm->Water + 10;
  if (Get_sc_hit(pEm) >= 0) {
    pEm->Routine_1 = EM26_MV_WALK;
    SET_ROUTINE_2_3(pEm, 0, 0);
  } else if (--pEm->Timer0 == 0) {
    pEm->Life = -1;
    SET_ROUTINE(pEm, RT_DIE, 0, 0, 0);
  }
}

void Em26_Damage(void) {
}

void Em26_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      break;
    case 1:
      ;
      break;
    case 2:
      ;
  }
}

void Em26_dm01(void) {
}

void Em26_dm02(void) {
}

void Em26_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  if (Water_ck(pEm->Pos_x, pEm->Pos_z) >= pEm->Ground || EM26_FP(pEm)->Jump_flg) {
    Em26_Die00(pEm, Kan, Seq);
  } else {
    Em26_Die10(pEm, Kan, Seq);
  }
}

void Em26_Die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  KAGE_WORK *pKage;

  if (pEm->Routine_2 == 0) {
    pEm->Routine_2 = 1;
    pKage = pEm->pKage_work;
    if (EM26_FP(pEm)->Jump_flg == 0) {
      Kage_work9_color_set(pKage, 0xbf10bf00);
    } else {
      pEm->Be_flg |= BE_NO_SHADOW;
    }
    Snd_se_enem(EM26_SE_DIE, pEm);
    Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1]);
  } else {
    Kill_enemy_work(pEm);
  }
}

void Em26_Die10(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  pEm->Be_flg |= BE_NO_OBA;
  pEm->Pos_y += 30;
  pEm->Cdir_y += 32;
  pEm->Cdir_z += 64;
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
  if (pEm->Pos_y >= pEm->Ground || pEm->Pos_y < pEm->Water) {
    Kill_enemy_work(pEm);
  }
}

void Em26_Scenario(void) {
}

void Em26_Dead(void) {
}

void Pldamage_Em126(void) {
}

ulong Em26_atck_ck(ENEMY_WORK *pEm, ulong pl) {
  ulong dist;
  PLAYER_WORK *pPl;
  EM26_FREE *pFp;

  pFp = EM26_FP(pEm);
  if (pl == 0) {
    pPl = &G.Player;
    dist = pEm->L_pl;
  } else {
    pPl = (PLAYER_WORK *)G.pEnemy[1];
    dist = pEm->L_spl & 0x3fffffff;
  }
  if (dist < pPl->Atd[0].At_w + 10 && (ulong)(pPl->Pos_y - pEm->Pos_y) < 3000 && pFp->Atck_flg == 0) {
    if (pPl->Damage_cnt & DAMAGE_LOCK) {
      return 0;
    }
    if (pl == 0) {
      Em26_Pl_to_dmg(pPl, Cdir_ck(pEm, (ENEMY_WORK *)pPl));
      Pl_life_down(1, LIFE_DOWN_NO_KILL);
      Rumble_pulse(3, 0);
    } else {
      Spl_life_down(pEm, 1, LIFE_DOWN_NO_KILL);
    }
    Set_blood(pEm, 0, 1);
    pFp->Atck_flg = 1;
    pEm->Spd_x = 90;
    pEm->Cdir_y += 0x800;
    return 1;
  }
  return 0;
}

void Set_blood(ENEMY_WORK *pTg, uchar parts, uchar type) {
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long dir;
  EM20_BLOOD_TBL *tbl;

  tbl = &blood_id_tbl[type & 0x7f];
  dir = pTg->Cdir_y + tbl->Dir;
  pP_ptr = pTg->pSin_parts_ptr;
  pP_ptr += parts;
  Sv.vx = pP_ptr->Workm.t[0];
  Sv.vy = pP_ptr->Workm.t[1];
  if ((type & 0x80) && pTg->Water < pTg->Ground) {
    Sv.vy = pTg->Water + 10;
  }
  Sv.vz = pP_ptr->Workm.t[2];
  Esp_call(ESP_BIT(tbl->Id, tbl->Type, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
}

void Em26_Pl_to_dmg(PLAYER_WORK *pPl, uchar dir) {
  pPl->Routine_0 = RT_DAMAGE;
  pPl->Routine_1 = dir;
  pPl->Routine_2 = 0;
  pPl->Routine_3 = 0;
  pPl->Damage_cnt |= DAMAGE_LOCK;
}

long Get_sc_hit(ENEMY_WORK *pEm) {
  long wat;

  wat = Water_ck(pEm->Pos_x, pEm->Pos_z);
  if (pEm->Pos_y >= pEm->Ground) {
    return 1;
  }
  if (pEm->Pos_y - 10 >= wat) {
    return wat;
  }
  return 0;
}
