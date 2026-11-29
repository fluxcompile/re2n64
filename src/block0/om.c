#include "common/common.h"

extern long Col_chg_cnt;
extern ulong Model_draw_flg;
void Light_block_set(SUB_LIGHTS *pL, long *pPos);
void SortGT4_neo(PARTS_W *pP, MODEL_GFX *pW, long Arg);
void Om_tex_tbl_set(MODEL_GFX *pGw, PARTS_W *pP, long n);
void Bomb_Parts_Sort(MODEL_GFX *pW, PARTS_W *pP);

void Tex_chg(CC_PARTS_WORK *pCcp, RECT *pRect, ulong Ctr);
void Col_chg(CC_PARTS_WORK *pCc, RECT *pRect, ulong Ctr);

typedef struct {
  char *pVert;
  long pDl;
  long pCol;
  short Vtx;
  short Num;
} OM_PRIM;

typedef struct {
  long Num;
  long pSub;
  OM_PRIM *pPrim;
} OM_MODEL;

extern long Rand_seed;

#define OM_JITTER(x) do { \
    Rand_seed = Rand_seed * 0x41c64e6d + 0x3039; \
    v = (x) + ((Rand_seed >> 16) & 0xf) - 8; \
    if (v > 0x7f) { v = 0x80; } else if (v < -0x80) { v = -0x80; } \
    (x) = v; \
  } while (0)

#define OM_NEXT_TRI(p, n) do { \
    (p) += 0x30; \
    (n) -= 3; \
  } while (0)

static const char Str_TM_RT_800B8BB0[] = "TM_RT: Warning: %x vs %x\n";

ulong Om_tex_cnt = 0;
long Om_trans_cnt = 0;
long Om_list_num = 0;
CC_WORK Cc_work = {
  {
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0},
    {0, 0, 0, 0, 0, 0, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0}
  },
  0, 0, 0
};
short Om_fall_dir_x = 0;
short Om_fall_dir_y = 0;
short Om_fall_dir_z = 0;
short Om_fall_dir = 0;
short Om_fall_old_dir_x = 0;
short Om_fall_old_dir_y = 0;
short Om_fall_old_dir_z = 0;
ushort D_8010BF8E = 0x0000;
void *pOm_list[4] = {0, 0, 0, 0};
short Pos_spd BSS = {0};
short Pos_spd_add BSS = {0};
short Om_Dir_spd BSS = {0};
short Dir_spd_add BSS = {0};
short Fall_spd BSS = {0};
short Dir_sum BSS = {0};
short Om_Ground BSS = {0};
ushort D_80139BCE BSS = {0};
SVECTOR Om_Add_dir BSS = {0};
uchar In_water_flg BSS = {0};
uchar D_80139BD9 BSS = {0};
ushort D_80139BDA BSS = {0};
uchar D_80139BDC[0x4] BSS = {0};

void Col_chg_init(ulong Col_wk_no, CC_PARTS_WORK *pCcp) {
}

void Tex_chg_init(ulong Col_wk_no, CC_PARTS_WORK *pCcp) {
}

void Tex_ctr(void) {
  CC_PARTS_WORK *pCc;
  RECT *pRect;
  ulong i;
  ulong n;
  ulong Ofs;

  n = Cc_work.Ccol_no;
  if (n) {
    Ofs = G.Cbuf_id * 8 + 8;
    pCc = Cc_work.Cc_parts;
    i = 0;
    do {
      pRect = (RECT *)((uchar *)pCc + Ofs);
      if (pCc->Cc_ctr & 0x80) {
        Col_chg(pCc, pRect, pCc->Cc_ctr & ~0x80);
      } else if (pCc->Cc_ctr & 0x40) {
        Tex_chg(pCc, pRect, pCc->Cc_ctr & ~0x40);
      }
      pCc++;
    } while (++i < n);
  }
}

void Col_chg(CC_PARTS_WORK *pCcp, RECT *pRect, ulong Ctr) {
  switch (Ctr) {
    case 0:
      pRect->x = pCcp->Cc_num << 4;
      break;
    case 1:
      pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
      if (pCcp->Cc_cnt != pCcp->Cc_num * pCcp->Cc_wait - 1) {
        pCcp->Cc_cnt++;
      }
      break;
    case 2:
      pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
      pCcp->Cc_cnt++;
      if (pCcp->Cc_cnt == pCcp->Cc_num * pCcp->Cc_wait) {
        pCcp->Cc_cnt = 0;
      }
      break;
    case 3:
      pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
      pCcp->Cc_cnt++;
      if (pCcp->Cc_cnt == pCcp->Cc_num * pCcp->Cc_wait) {
        pCcp->Cc_cnt -= pCcp->Cc_wait;
        pCcp->Cc_ctr = 0x84;
      }
      break;
    case 4:
      pCcp->Cc_cnt--;
      pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
      if (!pCcp->Cc_cnt) {
        pCcp->Cc_cnt += pCcp->Cc_wait;
        pCcp->Cc_ctr = 0x83;
      }
      break;
  }
}

void Tex_chg(CC_PARTS_WORK *pCcp, RECT *pRect, ulong Ctr) {
}

void Om_move(void) {
  GLOBAL *pG;
  OBJ_MODEL_WORK *pOm;
  OBJ_MODEL_WORK *pOm2;
  OBJ_MODEL_WORK *pHit_om;
  ENEMY_WORK *pEm;
  ENEMY_WORK **ppEm;
  short Bak_pos_x;
  short Bak_pos_z;
  ulong Hit_cnt;

  pG = &G;
  if (G.Stop_flg & STOP_OM) {
    return;
  }
  Hit_cnt = 0;
  G.Status_flg &= ~STAT_PUSHING;
  pHit_om = 0;
  Tex_ctr();
  Om_Jump_ck((ENEMY_WORK *)&G.Player);
  for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++) {
    if (pOm->Be_flg & BE_ACTIVE) {
      if (pOm->Id == OM_ID_BOX) {
        Om_move_box(pOm);
      }
      Oma_set_ofs(pOm);
      pOm->nFloor = pOm->Pos_y / -1800;
      if (pG->Player.Routine_1 != PL_MV_WALK && pG->Player.Routine_1 != PL_MV_PUSH &&
          pG->Player.Routine_1 != PL_MV_RUN) {
        pOm->Push_cnt = 0;
      }
      for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
        pEm = *ppEm;
        if (pEm->Be_flg & BE_ACTIVE) {
          Oma_ck_oba(pEm, pOm, 0);
        }
      }
      if (pOm->Be_flg & 0x200) {
        Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 1);
      } else if (pOm != pG->Player.pOn_om) {
        if (Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 2)) {
          Hit_cnt++;
          if (pG->Player.nFloor == pOm->nFloor && Oma_ck_front((ENEMY_WORK *)&pG->Player, pOm)) {
            pHit_om = pOm;
          }
        }
      } else {
        Oma_pull((ENEMY_WORK *)&pG->Player, pOm);
      }
      if (pOm->Id == OM_ID_BOX && pOm->Routine_0 == OM_BOX_IDLE && Sca_ck_hit_om(pOm, 0x4000, 0x100) & 4) {
        Om_set_fall_dir(pOm);
        pOm->Routine_0 = OM_BOX_TIP;
      }
    }
    pOm->Water = 0;
  }
  if (Hit_cnt != 1 || !pHit_om) {
    goto end;
  }
  pOm = pHit_om;
  if (pOm->Be_flg & BE_NO_OBA) {
    goto end;
  }
  if (pOm->Be_flg & BE_PUSHABLE) {
    Bak_pos_x = pOm->Pos_x;
    Bak_pos_z = pOm->Pos_z;
    if (++pOm->Push_cnt > 5) {
      Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 1);
      if (!(Sca_ck_hit_om(pOm, 0x4000, 0) & 1)) {
        Hit_cnt = 0;
        for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
          pEm = *ppEm;
          if (pEm->Be_flg & BE_ACTIVE) {
            Hit_cnt += Oma_ck_oba(pEm, pOm, 1);
          }
        }
        for (pOm2 = pG->Ob_model; pOm2 != pG->pObj_work_end; pOm2++) {
          if (pOm != pOm2 && pOm2->Be_flg & BE_ACTIVE) {
            Hit_cnt += Oma_ck_om(pOm2, pOm);
          }
        }
        if (!Hit_cnt) {
          G.Status_flg |= STAT_PUSHING;
          if (pOm->Push_cnt != 6) {
            pOm->Push_cnt = 7;
            goto end;
          }
          goto set;
        }
      }
      pOm->Push_cnt = 0;
    }
  set:
    pOm->Pos_x = Bak_pos_x;
    pOm->Pos_z = Bak_pos_z;
    Oma_set_ofs(pOm);
    Sca_ck_hit_om(pOm, 0x4000, 0);
  }
end:
  for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++) {
    if (pOm->Be_flg & BE_ACTIVE) {
      Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 0);
    }
    pOm->Sca_old_x = pOm->Atd[0].X;
    pOm->Sca_old_z = pOm->Atd[0].Z;
  }
  if (!pG->Player.pOn_om) {
    pG->Player.Status_flg &= ~0x600;
  }
}

void Om_trans(void) {
  ulong Room;
  ulong Cnt;
  ulong D0;
  ulong Vis;
  long pModel;
  long j;
  ulong Rate;
  ulong Inv;
  long f;
  long Move;
  long n;
  long a;
  long b;
  long c;
  ushort *pDst;
  ushort *pOrg;
  ushort *pTo;
  short *pA;
  MATRIX M;
  OBJ_MODEL_WORK *pOm;
  PARTS_W *pP_ptr;

  Cnt = G.pRoom->nOmodel;
  Room = (G.Stage_no + 1) << 12 | G.Room_no << 4 | G.Cut_no;
  if (Room == ROOM_KEY(0x507, 6)) {
    Om_tex_cnt = Om_tex_cnt < 5 ? Om_tex_cnt + 1 : 0;
  }
  D0 = 0;
  while (1) {
    if (!(D0 < Cnt)) {
      break;
    }
    pOm = &G.Ob_model[D0];
    D0++;
    if (!(pOm->Be_flg & BE_ACTIVE)) {
      continue;
    }
    if (pOm->Be_flg & BE_NO_DRAW) {
      continue;
    }
    if (Room == ROOM_KEY(0x615, 12) && Col_chg_cnt && D0 == 7) {
      ushort c0, c1;
      uchar r, g, bl;

      pDst = (ushort *)*(long *)pOm->Gw.pTex;
      pDst += 8;
      pTo = pDst + 8;
      pOrg = pDst + 0xf8;
      if (Col_chg_cnt == 1) {
        for (j = 7; j != -1; j--) {
          *pOrg++ = *pDst++;
        }
        pDst -= 8;
        pOrg -= 8;
      }
      Rate = Col_chg_cnt++ << 5;
      if (Rate > 0x1000) {
        Rate = 0x1000;
      }
      Inv = 0x1000 - Rate;
      j = 0;
      while (1) {
        if (!(j < 8)) {
          break;
        }
        j++;
        c0 = *pOrg++;
        c1 = *pTo++;
        r = ((c0 >> 11) * Inv + (c1 >> 11) * Rate) >> 12;
        g = (((c0 >> 6) & 0x1f) * Inv + ((c1 >> 6) & 0x1f) * Rate) >> 12;
        bl = (((c0 >> 1) & 0x1f) * Inv + ((c1 >> 1) & 0x1f) * Rate) >> 12;
        *pDst++ = r << 11 | g << 6 | bl << 1 | 1;
      }
    }
    RotMatrix((SVECTOR *)&pOm->Cdir_x, (MATRIX *)pOm->M);
    CompM(pOm->pSuper, (MATRIX *)pOm->M, &pOm->Workm);
    if (pOm->Id == OM_ID_BOX) {
      pOm->Workm.t[1] -= 900;
    }
    Light_block_set(&pOm->Gw.Lights, pOm->Workm.t);
    MulMatrix0(&LIGHTMATRIX, &pOm->Workm, &M);
    if (D0 == 2) {
      Om_trans_cnt++;
    }
    if (pOm->Id == OM_ID_SCROLL) {
      pModel = pOm->Gw.pTmd;
      Model_draw_flg |= MDRAWF_TEX_WRAP;
      if (pModel) {
        f = ((short *)((long *)pOm->Work)[1])[1];
        Move = ((short *)((long *)pOm->Work)[1])[0];
        if ((f & 4) && D0 >= 2) {
          pOm->Be_flg |= BE_NO_DRAW;
          continue;
        }
        if (f & 2) {
          Move = -Move;
        }
        if (*(long *)pOm->Work) {
          long o;

          f &= 1;
          o = f * 2 + 8;
          n = *(short *)(*(long *)(*(long *)(pOm->Gw.pTmd + 8) + 8) + 0xe);
          pA = (short *)(pOm->Gw.pVtx + o);
          while (1) {
            if (!n) {
              break;
            }
            a = *pA;
            b = pA[8];
            c = pA[16];
            a += Move;
            b += Move;
            c += Move;
            if (a > 0x7fff || b > 0x7fff || c > 0x7fff) {
              a -= 0x4000;
              b -= 0x4000;
              c -= 0x4000;
            } else if (a < -0x7fff || b < -0x7fff || c < -0x7fff) {
              a += 0x4000;
              b += 0x4000;
              c += 0x4000;
            }
            *pA = a;
            pA[8] = b;
            pA[16] = c;
            pA += 0x18;
            n -= 3;
          }
        }
        Vis = 0;
        if ((ulong)(Room - ROOM_KEY(0x40a, 0)) >= 3) {
          if ((Room & 0xfff0) == ROOM_KEY(0x408, 0) || Room == ROOM_KEY(0x405, 2) || Room == ROOM_KEY(0x400, 0) ||
              Room == ROOM_KEY(0x400, 10) || Room == ROOM_KEY(0x409, 1) || Room == ROOM_KEY(0x40a, 12) ||
              Hit_ck_point4((VECTOR *)pOm->Workm.t, G.Cccut) || (pOm->Be_flg & BE_ALWAYS_DRAW)) {
            Vis = 1;
          }
        }
        if (Vis) {
          pP_ptr = &pOm->Parts;
          SortGT3_neo(&pOm->Workm, (long *)pP_ptr->Mtx1);
          pP_ptr->Be_flg |= PARTS_BOMB;
          SortGT4_neo(pP_ptr, &pOm->Gw, 0);
          pP_ptr->Be_flg &= ~PARTS_BOMB;
        }
      }
      Model_draw_flg &= ~MDRAWF_TEX_WRAP;
    } else if (pOm->Gw.pTmd && (Hit_ck_point4((VECTOR *)pOm->Workm.t, G.Cccut) || (pOm->Be_flg & BE_ALWAYS_DRAW))) {
      pP_ptr = &pOm->Parts;
      if (Room == ROOM_KEY(0x507, 6) && D0 >= 4 && D0 < 7) {
        j = 3;
        Model_draw_flg |= MDRAWF_POINT_FILTER;
        if (!(Om_tex_cnt & 1)) {
          j = Om_tex_cnt >> 1;
        }
        Om_tex_tbl_set(&pOm->Gw, pP_ptr, j);
      }
      if (pOm->Attribute & 0x10) {
        Model_draw_flg |= MDRAWF_NO_LIGHT;
      }
      if (pP_ptr->Be_flg & PARTS_BOMB) {
        Bomb_Parts_Sort(&pOm->Gw, pP_ptr);
        if (++BOMB_FP(pP_ptr)->Cnt0 == 30) {
          pOm->Be_flg = 0;
        }
      }
      SortGT3_neo(&pOm->Workm, (long *)pP_ptr->Mtx1);
      SortGT4_neo(pP_ptr, &pOm->Gw, 0);
      Model_draw_flg &= ~(MDRAWF_NO_LIGHT | MDRAWF_POINT_FILTER);
    }
    pOm->Old_x = pOm->Pos_x;
    pOm->Old_y = pOm->Pos_y;
    pOm->Old_z = pOm->Pos_z;
    pOm->Old_x2 = pOm->Atd[0].X;
    pOm->Old_y2 = pOm->Atd[0].Y;
    pOm->Old_z2 = pOm->Atd[0].Z;
  }
}

void Om_move_box(OBJ_MODEL_WORK *pOm) {
  VECTOR Water_pos;

  switch (pOm->Routine_0) {
    case OM_BOX_IDLE:
      return;
    case OM_BOX_TIP:
      Dir_sum = 0;
      Pos_spd = Pos_spd_add = 13;
      Om_Dir_spd = 0;
      Dir_spd_add = 8;
      Om_Add_dir.vx = 0;
      Om_Add_dir.vy = 0;
      Om_Add_dir.vz = 0;
      Fall_spd = 0;
      In_water_flg = 0;
      pOm->Routine_0 = OM_BOX_FALL;
      pOm->Routine_1 = 0;
    case OM_BOX_FALL:
      pOm->Pos_x += Pos_spd * Om_fall_dir_x;
      pOm->Pos_z += Pos_spd * Om_fall_dir_z;
      if (Dir_sum < 1024) {
        Dir_sum += Om_Dir_spd;
        if (Dir_sum > 1024) {
          Om_Dir_spd += 1024 - Dir_sum;
        }
        Om_Add_dir.vx = Om_Dir_spd * -Om_fall_dir_z;
        Om_Add_dir.vz = Om_Dir_spd * Om_fall_dir_x;
      } else {
        Om_Add_dir.vz = 0;
        Om_Add_dir.vx = 0;
      }
      Om_Dir_spd += Dir_spd_add;
      Pos_spd += Pos_spd_add;
      if (++pOm->Routine_1 >= 13) {
        Pos_spd_add = 0;
        pOm->Pos_y += Fall_spd;
        Fall_spd += 160;
        if (pOm->Routine_1 == 13) {
          Om_Ground = Sca_get_ground((VECTOR *)&pOm->Atd[0], 450, 0x4000, 0);
          pOm->Old_x = pOm->Pos_x;
          pOm->Old_z = pOm->Pos_z;
          pOm->nFloor = Om_Ground / -1800;
        }
        if (!In_water_flg && pOm->Water && pOm->Water < pOm->Pos_y) {
          In_water_flg = 1;
          Water_pos.vy = pOm->Pos_y;
          Water_pos.vx = pOm->Pos_x + 900;
          Water_pos.vz = pOm->Pos_z + 900;
          Water_pos.vz = pOm->Pos_z + 225;
          Water_pos.vz = pOm->Pos_z - 225;
          Water_pos.vz = pOm->Pos_z - 900;
          Water_pos.vx = pOm->Pos_x + 225;
          Water_pos.vz = pOm->Pos_z + 900;
          Water_pos.vz = pOm->Pos_z - 900;
          Water_pos.vx = pOm->Pos_x - 225;
          Water_pos.vz = pOm->Pos_z + 900;
          Water_pos.vz = pOm->Pos_z - 900;
          Water_pos.vx = pOm->Pos_x - 900;
          Water_pos.vz = pOm->Pos_z + 900;
          Water_pos.vz = pOm->Pos_z + 225;
          Water_pos.vz = pOm->Pos_z - 225;
          Water_pos.vz = pOm->Pos_z - 900;
        }
        if (Om_Ground < pOm->Pos_y) {
          pOm->Pos_y = Om_Ground;
          pOm->Routine_0 = OM_BOX_BOUNCE;
        }
      } else {
        pOm->Pos_y += (short)(Pos_spd / 3);
      }
      break;
    case OM_BOX_BOUNCE:
      pOm->Pos_y -= 30;
      pOm->Pos_x += Om_fall_dir_x * 20;
      pOm->Pos_z += Om_fall_dir_z * 20;
      Om_Add_dir.vx = -(Om_fall_dir_z * 30);
      Om_Add_dir.vz = Om_fall_dir_x * 30;
      pOm->Routine_0++;
      break;
    case OM_BOX_SETTLE:
      pOm->Pos_y += 30;
      pOm->Pos_x += Om_fall_dir_x * 20;
      pOm->Pos_z += Om_fall_dir_z * 20;
      Om_Add_dir.vx = Om_fall_dir_z * 30;
      Om_Add_dir.vz = -(Om_fall_dir_x * 30);
      pOm->Routine_0 = OM_BOX_IDLE;
      break;
  }
  Rot_add_matrix(&pOm->Pos_x, &pOm->Cdir_x, pOm->M, &Om_Add_dir);
}

void Om_set_fall_dir(ENEMY_WORK *pOm) {
  short dx;
  short dz;
  long ax;

  dx = pOm->Pos_x - G.Player.Pos_x;
  dz = pOm->Pos_z - G.Player.Pos_z;
  ax = dx;
  if (dx < 0) {
    ax = -dx;
  }
  if (ax < 900) {
    Om_fall_dir_x = 0;
    Om_fall_dir_z = (dz >> 15) | 1;
  } else {
    Om_fall_dir_z = 0;
    Om_fall_dir_x = (dx >> 15) | 1;
  }
  Om_fall_old_dir_x = pOm->Cdir_x;
  Om_fall_old_dir_z = pOm->Cdir_z;
}

void Oma_set_ofs(OBJ_MODEL_WORK *pOm) {
  if (pOm->Cdir_y & 0x400) {
    pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_z;
    pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_x;
    pOm->Atd[0].W = pOm->Atd[0].At_d;
    pOm->Atd[0].D = pOm->Atd[0].At_w;
  } else {
    pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_x;
    pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_z;
    pOm->Atd[0].W = pOm->Atd[0].At_w;
    pOm->Atd[0].D = pOm->Atd[0].At_d;
  }
  pOm->Atd[0].X = pOm->Pos_x + pOm->Atd[0].Atw_x;
  pOm->Atd[0].Y = pOm->Pos_y + pOm->Atd[0].Ofs_y;
  pOm->Atd[0].Z = pOm->Pos_z + pOm->Atd[0].Atw_z;
}

void Om_explosion_set(OBJ_MODEL_WORK *pOm) {
  OM_MODEL *pMd;
  OM_PRIM *pPr;
  long n;
  long Cnt;
  long v;
  char *p;
  PARTS_W *pPw;

  pPw = &pOm->Parts;
  pPw->Be_flg |= PARTS_BURST;
  BOMB_FP(pPw)->V0_x = pOm->Cdir_y + 0x800;
  BOMB_FP(pPw)->V0_z = 0;
  BOMB_FP(pPw)->G = 0;
  BOMB_FP(pPw)->Gxz = 0;
  pPw->Poly_rgb = 0x404040;
  BOMB_FP(pPw)->Cnt0 = 0x8000;
  BOMB_FP(pPw)->V0_y = -10;
  pMd = (OM_MODEL *)pPw->pModel;
  pPr = pMd->pPrim;
  if (pOm->Gw.pVtx == 0 || pPr == 0) {
    if (pPr) {
      pMd->pPrim = 0;
    }
  } else {
    n = pMd->Num;
    while (1) {
      n--;
      if (n == -1) {
        break;
      }
      p = pPr->pVert + 14;
      Cnt = pPr->Num;
    Loop:
      if (Cnt) {
        OM_JITTER(p[-2]);
        OM_JITTER(p[-1]);
        OM_JITTER(p[0]);
        OM_NEXT_TRI(p, Cnt);
        goto Loop;
      }
      pPr++;
    }
  }
}

void Om_list_clr(void) {
  Om_list_num = 0;
}

void Om_list_add(void *p) {
  if (Om_list_num < 5) {
    pOm_list[Om_list_num] = p;
    Om_list_num++;
  }
}

void Om_list_exec(void) {
  long i;

  for (i = 0; i < Om_list_num; i++) {
  }
}

void func_80051130(void) {
}
