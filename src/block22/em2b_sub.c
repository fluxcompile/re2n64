#include "common/common.h"
#include "block22/em2b.h"

void Em2b_parts_fly_init(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  PARTS_FLY *pP_fly;
  SVECTOR Svec;
  ulong i;

  G.Random = 0x2de4;
  for (i = 0; i < 15; i++) {
    pP_fly = &Parts_fly[i];
    pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
    pParts->Be_flg |= PARTS_DETACH;
    pP_fly->Dir_y = (Rnd() & 0xff) << 4;
    pP_fly->Spd += (char)Rnd() / 2;
    pP_fly->Spd_y += (char)Rnd();
    pP_fly->Cdirspd = (char)Rnd() * 2;
    pP_fly->Cdiradd = 0;
    Svec.vz = 0;
    Svec.vy = 0;
    Svec.vx = 0;
    Rot_add_matrix(&pParts->Pos_x, &pParts->Cdir_x, &pParts->Workm, &Svec);
    pParts->Cdir_z &= 0xfff;
    pP_fly->Cflg = pParts->Cdir_z >= 0x400 && pParts->Cdir_z < 0xc00;
    pP_fly->Timer = 0;
  }
}

void Em2b_parts_fly_move(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  PARTS_FLY *pP_fly;
  SVECTOR Svec;
  ulong i;
  long Dir;
  char Flg;

  for (i = 0; i < 15; i++) {
    pP_fly = &Parts_fly[i];
    pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
    pP_fly->Timer++;
    pP_fly->Spd_y += pP_fly->Timer * 98 * pP_fly->Timer / 20 - (pP_fly->Timer - 1) * 98 * (pP_fly->Timer - 1) / 20;
    if (pParts->Workm.t[1] >= 0) {
      pP_fly->Spd /= 20;
      pP_fly->Spd_y /= -28;
      pParts->Workm.t[1] = 0;
      pP_fly->Timer = 0;
      Dir = pParts->Cdir_z & 0xfff;
      pParts->Cdir_z = Dir;
      if (Dir < 0x400 || Dir >= 0xc00) {
        if (Dir < 0x400) {
          pP_fly->Cdiradd = 10;
        } else {
          pP_fly->Cdiradd = -10;
        }
      } else {
        pP_fly->Cdiradd = Dir > 0x800 ? 10 : -10;
      }
    }
    pParts->Cdir_z += pP_fly->Cdirspd;
    pP_fly->Cdirspd += pP_fly->Cdiradd;
    pParts->Cdir_z &= 0xfff;
    Flg = pParts->Cdir_z >= 0x400 && pParts->Cdir_z < 0xc00;
    if (pP_fly->Cdiradd) {
      if (Flg != pP_fly->Cflg) {
        pP_fly->Cdirspd /= -20;
      }
    } else {
      pP_fly->Cflg = Flg;
    }
    if (pP_fly->Cdirspd < 10) {
      if (pParts->Cdir_z >= 1015) {
        if (pParts->Cdir_z < 1034) {
          pP_fly->Cdirspd = 0;
          pP_fly->Cdiradd = 0;
        }
      }
      if (pP_fly->Cdirspd < 10 && pParts->Cdir_z >= 3063 && pParts->Cdir_z < 3082) {
        pP_fly->Cdirspd = 0;
        pP_fly->Cdiradd = 0;
      }
    }
    Svec.vx = pP_fly->Spd;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y + pP_fly->Dir_y, &Svec, &Svec);
    pParts->Workm.t[0] += Svec.vx;
    pParts->Workm.t[1] += pP_fly->Spd_y;
    pParts->Workm.t[2] += Svec.vz;
    RotMatrix(&pParts->Cdir_x, &pParts->Workm);
    pP_fly->Spd += pP_fly->Add;
  }
}

void Em2b_parts_smoke(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  PARTS_FLY *pP_fly;
  SVECTOR Svec;
  ulong i;

  for (i = 0; i < 15; i++) {
    pP_fly = &Parts_fly[i];
    pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
    if (pP_fly->Smoke_flg) {
      Svec.vz = 0;
      Svec.vy = 0;
      Svec.vx = 0;
      Esp_call(ESP_BIT(ESP_EXPLOSION, 0xe, 0x2000), (Rnd() & 0xff) << 4, &pParts->Workm, &Svec);
    }
  }
}

void Em2b_parts_fly_end(ENEMY_WORK *pEm, short X, short Z) {
  PARTS_W *pParts;
  PARTS_FLY *pP_fly;
  SVECTOR Svec;
  VECTOR Pos;
  ulong i;
  long Ox;
  long Oz;

  for (i = 0; i < 15; i++) {
    pP_fly = &Parts_fly[i];
    pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
    Ox = X + 0x38d3;
    Oz = Z + 0x392c;
    pParts->Workm.t[0] = Ox + pParts->Workm.t[0];
    pParts->Workm.t[2] = Oz + pParts->Workm.t[2];
    Pos.vx = pParts->Workm.t[0];
    Pos.vy = 0;
    Pos.vz = pParts->Workm.t[2];
    if (Sca_ck_hit(&Pos, 0, 1 << pEm->nFloor, 0x400)) {
      pParts->Be_flg = 0;
    }
    Color_chg(pEm, pP_fly->Parts_no, 0x40, 0x40, 0x40);
  }
}

ulong Em2b_att_ck2(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis, ulong At_w) {
  PARTS_W *pParts;
  ulong Dis;
  ulong Half_dis;
  long Dir0;
  long Dir1;
  long Dir2;
  long Dir3;
  short Old_x;
  short Old_z;
  SVECTOR Svec;
  PLAYER_WORK *pPl;

  pPl = &G.Player;
  pParts = pEm->pSin_parts_ptr;
  Old_x = EM2B_FP(pEm)->Pold_x;
  Old_z = EM2B_FP(pEm)->Pold_z;
  EM2B_FP(pEm)->Pold_x = pParts[Parts_no].Workm.t[0];
  EM2B_FP(pEm)->Pold_z = pParts[Parts_no].Workm.t[2];
  if (pEm->Move_cnt < Start || pEm->Move_cnt > End) {
    return 0;
  }
  Dis = SquareRoot0((pEm->Pos_x - pParts[Parts_no].Workm.t[0]) * (pEm->Pos_x - pParts[Parts_no].Workm.t[0]) +
                    (pEm->Pos_z - pParts[Parts_no].Workm.t[2]) * (pEm->Pos_z - pParts[Parts_no].Workm.t[2]));
  Dis += SquareRoot0((pEm->Pos_x - Old_x) * (pEm->Pos_x - Old_x) + (pEm->Pos_z - Old_z) * (pEm->Pos_z - Old_z));
  Dir2 = Dis + 500;
  Dis = Dir2 + At_w;
  Half_dis = Dis >> 1;
  if (pEm->Timer0 || pEm->L_pl >= Half_dis) {
    return 0;
  }
  Dir0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, Old_x, Old_z);
  Dir1 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pParts[Parts_no].Workm.t[0], pParts[Parts_no].Workm.t[2]);
  if (Dir1 < Dir0) {
    Dir3 = Dir0;
    Dir0 = Dir1;
    Dir1 = Dir3;
  }
  Dir1 = (Dir1 - Dir0) & 0xfff;
  if (Dir1 >= 0x800) {
    Dir0 = Dir1 + Dir0 - 0x1000;
    Dir1 = 0x1000 - Dir1;
  }
  Dir0 -= At_dis;
  Dir1 += At_dis * 2;
  Dir3 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);
  Dir3 = (Dir3 - Dir0) & 0xfff;
  if (Dir3 > 0 && Dir3 < Dir1) {
    Svec.vx = G.Player.Pos_x;
    Svec.vy = pParts[Parts_no].Workm.t[1];
    Svec.vz = G.Player.Pos_z;
    Esp_call(ESP_BIT(ESP_BLOOD, 0x6, 0x2800), pEm->Cdir_y, &GsIDMATRIX, &Svec);
    pEm->Timer0 = 1;
    return 1;
  }
  return 0;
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

void Set_tri(SVECTOR *pP1, SVECTOR *pP2, SVECTOR *pP3) {
}

void Foot_set(ENEMY_WORK *pEm, ulong Foot_no) {
  PARTS_W *pP_ptr;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix(&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &M);
  pP_ptr += Foot_no * 17 + 3;
  CompM(&M, (MATRIX *)pP_ptr[-2].M, &M);
  CompM(&M, (MATRIX *)pP_ptr[-1].M, &M);
  CompM(&M, (MATRIX *)pP_ptr->M, &M);
  pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
  pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
}

ulong Em2b_add_dm(ulong Att) {
  if (Pl_life_down(Att, LIFE_DOWN_CAN_KILL) & LIFE_DEAD) {
    SET_ROUTINE(&G.Player, RT_DIE, 0, 0, 0);
  }
}

void Breast_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr = pEm->pSin_parts_ptr + 5;

  switch (EM2B_FP(pEm)->Breast_Rno) {
    case 0:
      Time_80166650 = 0;
      EM2B_FP(pEm)->Breast_Rno++;
    case 1:
      pP_ptr->pSa_dat_head->Ent[0].Rate = Time_80166650 * 0x800 * Time_80166650 / 100;
      Sa_parts_allmv(pEm, pP_ptr);
      if (++Time_80166650 == 10) {
        EM2B_FP(pEm)->Breast_Rno++;
      }
      break;
    case 2:
      if (--Time_80166650 == 0) {
        EM2B_FP(pEm)->Breast_Rno++;
      }
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000 - Time_80166650 * 0x800 * Time_80166650 / 100;
      Sa_parts_allmv(pEm, pP_ptr);
      break;
    case 3:
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000 - Time_80166650 * 0x800 * Time_80166650 / 100;
      Sa_parts_allmv(pEm, pP_ptr);
      if (++Time_80166650 == 10) {
        EM2B_FP(pEm)->Breast_Rno++;
      }
      break;
    case 4:
      if (--Time_80166650 == 0) {
        EM2B_FP(pEm)->Breast_Rno = 1;
      }
      pP_ptr->pSa_dat_head->Ent[0].Rate = Time_80166650 * 0x800 * Time_80166650 / 100;
      Sa_parts_allmv(pEm, pP_ptr);
      break;
  }
}

ulong S_rnd(uchar N, ulong *pBuf, ulong *pBuf2) {
  long Ck;

  if (*pBuf > 32 || --*pBuf == 0) {
    *pBuf = N;
    *pBuf2 = 0x80000000 >> (Rnd() & 0xff) % (ulong)N;
  }
  Ck = *pBuf2;
  *pBuf2 <<= 1;
  return (ulong)Ck >> 31;
}

void Set_esp_w(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Zoom, ulong Cdir_y, ulong Parts_no, SVECTOR *pSvec) {
  PARTS_W *pParts;
  SVECTOR Sv;

  pParts = &pEm->pSin_parts_ptr[Parts_no];
  ApplyMatrixSV(&pParts->Workm, pSvec, &Sv);
  Sv.vx += pParts->Workm.t[0];
  Sv.vy += pParts->Workm.t[1];
  Sv.vz += pParts->Workm.t[2];
  Esp_call(ESP_BIT(Id, Type, Zoom), Cdir_y, &GsIDMATRIX, &Sv);
}

void Set_esp_s(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Zoom, ulong Cdir_y, ulong Parts_no, SVECTOR *pSvec) {
  Esp_call(ESP_BIT(Id, Type, Zoom), Cdir_y, &pEm->pSin_parts_ptr[Parts_no].Workm, pSvec);
}

void Dm_eff_blood(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, ulong Atr) {
  DM_ESP *pEsp;
  ulong Ofs;
  ulong Mask;
  ulong i;

  Ofs = 0;
  Mask = 36;
  if (Atr & 2) {
    Ofs = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) ? 18 : 0;
    Mask = 18;
  }
  if (Atr & 1) {
    Mask = 6;
    Ofs += (uchar)DMG_ZONE(pEm->Damage_no) * 6;
  }
  while (No--) {
    i = Ofs + (Rnd() & 0xff) % Mask;
    pEsp = &Blood_tbl[i];
    if (Atr & 4) {
      Set_esp_s(pEm, Id, Type, Zoom, pEm->Cdir_y + pEsp->Dir_y, pEsp->Parts, (SVECTOR *)pEsp);
    } else {
      Set_esp_w(pEm, Id, Type, Zoom, pEm->Cdir_y + pEsp->Dir_y, pEsp->Parts, (SVECTOR *)pEsp);
    }
  }
}

void Dm_eff_0f(ENEMY_WORK *pEm) {
  switch (EM2B_FP(pEm)->Dm_eff_rtn) {
    case 0:
      Damage_no = pEm->Damage_no;
      Dm_eff_blood(pEm, 1, 0, 6, 0x2000, 3);
      EM2B_FP(pEm)->Dm_eff_func = Dm_eff_0f;
      EM2B_FP(pEm)->Dm_eff_rtn++;
      break;
    case 4:
    case 7:
    case 10:
      Damage_old = pEm->Damage_no;
      pEm->Damage_no = Damage_no;
      if (G.Key & KEY_FIRE) {
        Dm_eff_blood(pEm, 1, 0, 6, 0x1800, 3);
      }
      pEm->Damage_no = Damage_old;
      if (EM2B_FP(pEm)->Dm_eff_rtn == 10) {
        EM2B_FP(pEm)->Dm_eff_func = 0;
      }
    default:
      EM2B_FP(pEm)->Dm_eff_rtn++;
      break;
  }
}

void Pl_dm_set(ENEMY_WORK *pEm) {
  PLAYER_WORK *pPl;

  pPl = &G.Player;
  pPl->pEnemy_ptr = pEm;
  SET_ROUTINE(pPl, RT_DAMAGE, PL_DM_FLINCH, 0, 0);
  pPl->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)pPl);
}

void Pl_dm_set_push(ENEMY_WORK *pEm, short Old_x, short Old_z, ulong Parts_no) {
  ENEMY_WORK *pPl;

  pPl = (ENEMY_WORK *)&G.Player;
  SET_ROUTINE(pPl, RT_EM_DAMAGE, EM2B_PL_HIT_FRONT, 0, 0);
  if (Cdir_ck(pEm, pPl)) {
    Goto01(pPl, pEm->Cdir_y, 0x200);
    pPl->Routine_1++;
  } else {
    Goto01(pPl, pEm->Cdir_y - 0x800, 0x200);
  }
  pPl->pEnemy_ptr = pEm;
  pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
  pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

void Dm_eff_spark(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  MATRIX *pMat;

  pParts = pEm->pSin_parts_ptr;
  if (!EM2B_FP(pEm)->Dm_eff_rtn) {
    pEsp2 = Spark_tbl;
    EM2B_FP(pEm)->Dm_eff_func = Dm_eff_spark;
    EM2B_FP(pEm)->Dm_eff_rtn++;
  } else {
    do {
      if (!(pEsp2->Next_flg & 2)) {
        pMat = &pParts[pEsp2->Parts].Workm;
        Esp_call(ESP_BIT(ESP_SPARK, 0x0, ((Rnd() & 0xff) << 1) + 0x1400), 0, pMat, pEsp2);
      }
    } while (pEsp2++->Next_flg & 1);
    if (EM2B_FP(pEm)->Dm_eff_rtn == 21) {
      EM2B_FP(pEm)->Dm_eff_func = 0;
    }
    EM2B_FP(pEm)->Dm_eff_rtn++;
  }
}

void Set_flame(ENEMY_WORK *pEm) {
  ulong i;
  DM_ESP *pEsp;
  PARTS_W *pParts;

  pParts = pEm->pSin_parts_ptr;
  for (i = 0; i < 14; i++) {
    pEsp = &Flame_tbl[i];
    Esp_call2(ESP_BIT(ESP_FIRE, 0x3, pEsp->Dir_y), pEm->Cdir_y << 16 | (i + 144), &pParts[pEsp->Parts].Workm,
              (SVECTOR *)pEsp);
  }
}

void Em_explosion_set(ENEMY_WORK *pEm, ulong Parts_no) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[Parts_no];
  pP_ptr->Be_flg |= PARTS_BURST;
  BOMB_FP(pP_ptr)->V0_x = pEm->Cdir_y + 0x800;
  BOMB_FP(pP_ptr)->Cnt0 = 0x8000;
  BOMB_FP(pP_ptr)->V0_z = 0;
  BOMB_FP(pP_ptr)->V0_y = -10;
  BOMB_FP(pP_ptr)->G = 0;
  BOMB_FP(pP_ptr)->Gxz = 0;
  pP_ptr->Poly_rgb = 0x202038;
}

void Bomb_tbl_set(void) {
  ulong i;

  for (i = 0; i < 30; i++) {
    Bomb_tbl[0][i] *= 6;
  }
}

void Bomb_tbl_reset(void) {
  ulong i;

  for (i = 0; i < 30; i++) {
    Bomb_tbl[0][i] /= 6;
  }
}

void Color_chg(ENEMY_WORK *pEm, ulong Num, ulong r, ulong g, ulong b) {
  pEm->pSin_parts_ptr[Num].Poly_rgb = (pEm->pSin_parts_ptr[Num].Poly_rgb & 0xff000000) | (b << 16 | g << 8 | r);
}

void Pl_launcher_set(ENEMY_WORK *pEm, ulong Dis) {
  SVECTOR Svec;
  PLAYER_WORK *pPl = &G.Player;

  Svec.vx = Dis;
  Svec.vy = 0;
  Svec.vz = 0;
  Rot_vector(pEm->Cdir_y, &Svec, &Svec);
  Svec.vx += pEm->Pos_x;
  Svec.vz += pEm->Pos_z;
  pPl->Pos_x = Svec.vx;
  pPl->Pos_z = Svec.vz;
  pPl->Cdir_y = Direction_ck(pPl->Pos_x, pPl->Pos_z, pEm->Pos_x, pEm->Pos_z) - 50;
}

void Add_spdXZ(ENEMY_WORK *pEm, long Dir) {
  SVECTOR Sv;
  MATRIX M;

  Sv.vx = 0;
  Sv.vz = 0;
  Sv.vy = Dir;
  RotMatrix(&Sv, &M);
  ApplyMatrixSV(&M, &pEm->Spd_x, &Sv);
  pEm->Pos_x += Sv.vx;
  pEm->Pos_z += Sv.vz;
}

void Set_flame_light(ENEMY_WORK *pEm) {
  LIGHT_CUT_DATA *pLight;

  pLight = &G.pRoom->pLight[G.Cut_no];
  if (G.Cbuf_id) {
    pLight->Col[2][0] = 200;
    pLight->Col[2][1] = 95;
    pLight->Col[2][2] = 0;
    pLight->L[2] = 10000;
  } else {
    pLight->Col[2][0] = 170;
    pLight->Col[2][1] = 70;
    pLight->Col[2][2] = 0;
    pLight->L[2] = 7000;
  }
  pLight->Mode[2] = 0;
  pLight->Pos[2][0] = pEm->Pos_x;
  pLight->Pos[2][1] = pEm->Pos_y - 4500;
  pLight->Pos[2][2] = pEm->Pos_z;
}
