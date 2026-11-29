#include "common/common.h"
#include "block0/pl_wep.h"

ulong Em_ck(ENEMY_WORK *pEm, ulong LL);

typedef struct {
  uchar Parts_no;
  char V_y;
  uchar V_xz;
  uchar Flg;
  short Dir;
} PL_MAG_TBL;

extern void (*pl_mv05_t2_init[19])();
extern void (*pl_mv05_t2_spr[19])();
extern uchar Gun_jtg_bit[5];
extern ATTACK_WEAPON_TBL Pl_weapon_tbl[18][3];
extern char Stick_th_p, Stick_th_m;
extern uchar Pl_wep_mag_type[21];
extern ushort G_rot_data_z[];
extern char Stick_th_p, Stick_th_m, Stick2_th_p, Stick2_th_m;
extern uchar Pl_weapon_kyan[19][3];
extern PL_MAG_TBL Pl_mag[4];

void Pl_gun_flare(ENEMY_WORK *pEm, PARTS_W *pP);
void Pl_weapon_rumble(ENEMY_WORK *pEm);

extern char Mw_ck[];
extern uchar W_at_ck[3][9];
extern short Ghand_len[][4];
extern long *Plw_tmd_no[];
extern long *Plw_no[];
extern long *Plw_seq_no[];
extern long *Plw_kan_no[];
extern void (*Pl_weapon_init[])(ENEMY_WORK *pEm);
extern ulong Wep_parts_num;
extern ulong Pl_emd_overflow;

static const char Str_TM_RT_800B9060[] = "TM_RT: Warning: %x vs %x\n";

static inline int Flg_chk(int Flg) {
  return Flg != 0;
}

void Pl_weapon_ch(ENEMY_WORK *pEm) {
  MODEL_GFX W;
  void **pTex;
  long *pHandle;
  PARTS_W *pP_ptr;
  PARTS_W *pO_ptr;
  ulong Mem;
  ulong Emd_top;
  long Type;
  ulong Id;
  long Tmd;
  ulong *pFile;
  ulong Wparts_num;
  ulong Parts_no;
  uchar *pModel;
  long i;
  long j;
  short *pd;
  short *ps;
  short *d;
  short *s;

  pP_ptr = (PARTS_W *)G.pPl_emd_top;
  Id = pEm->Id;
  pO_ptr = pP_ptr;
  Emd_top = (ulong)(pO_ptr + 20);
  Mem = Emd_top;
  Type = pEm->Type & PL_TYPE_WEAPON_MASK;
  if (Type >= ITEM_WEAPON_END) {
    Type = 0;
    pEm->Type &= 0xf000;
  }
  Tex_slot_free_range(Mem, Emd_top + 0x2000, "weapon");
  Tmd = Plw_tmd_no[Id][Type];
  pTex = 0;
  pHandle = 0;
  if (Tmd >= 0) {
    Mem = (ulong)PresetObjectGT3_neo((uchar *)Mem, &pTex, &pHandle, Tmd, 0);
  }
  if (Mem - Emd_top < 0x2000) {
    Mem = Emd_top + 0x2000;
  }
  pFile = (ulong *)Mem;
  Mem += File_read(Plw_no[Id][Type], (void *)Mem, 0, "WEP TM3");
  Mem = (Mem + 7) & ~7;
  Mapping_tim(pFile);
  W.pTmd = (ulong)pFile;
  Mapping_tmd(&W, Tmd);
  Wparts_num = pFile[1];
  pModel = (uchar *)pFile[2];
  Parts_no = pEm->Parts_num;
  pEm->pSub0_seq_t_ptr = (ulong *)Mem;
  pEm->Parts_num = Parts_no + Wparts_num;
  Wep_parts_num = Wparts_num;
  Mem = (Seq_load(Plw_seq_no[Id][Type], Mem) + 7) & ~7;
  pEm->pSub0_kan_t_ptr = (ulong *)Mem;
  Mem = (Kan_load(Plw_kan_no[Id][Type], Mem) + 7) & ~7;
  do {
    pP_ptr->pSuper = &GsIDMATRIX;
    pP_ptr->pOya_parts = 0;
    pP_ptr->Old_x = 0;
    pP_ptr->Pos_x = 0;
    pP_ptr->Old_y = 0;
    pP_ptr->Pos_y = 0;
    pP_ptr->Old_z = 0;
    pP_ptr->Pos_z = 0;
    pP_ptr->Workm = GsIDMATRIX;
    pd = pP_ptr->M[0];
    i = 2;
    ps = Ident_rot[0];
    for (; i != -1; i--) {
      d = pd;
      j = 2;
      s = ps;
      for (; j != -1; j--) {
        *d++ = *s++;
      }
      pd += 3;
      ps += 3;
    }
    pP_ptr->Poly_rgba = -1;
    pP_ptr->Attribute = 0;
    pP_ptr->Poly_rgb = 0x808080;
    *(long *)&pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_z = 0;
    pP_ptr->Be_flg = 0;
    pP_ptr->Parts_no = Parts_no;
    pP_ptr->pModel = (ulong)pModel;
    ((SVECTOR *)pP_ptr->Workm.t)->vx = 0;
    pP_ptr->pTmd = 0;
    pP_ptr->pTmd2 = 0;
    pP_ptr->pTex = (ulong)pTex;
    pP_ptr->pHandle = (ulong)pHandle;
    pModel += 16;
    Parts_no++;
    pP_ptr++;
  } while (--Wparts_num);
  pP_ptr = pO_ptr;
  pO_ptr = pEm->pSin_parts_ptr + 11;
  pO_ptr->pTex = pP_ptr->pTex;
  pO_ptr->pModel = pP_ptr->pModel;
  pO_ptr->pTmd = pP_ptr->pTmd;
  pO_ptr->pTmd2 = pP_ptr->pTmd2;
  pO_ptr->pTex = pP_ptr->pTex;
  pO_ptr->pHandle = pP_ptr->pHandle;
  Pl_weapon_init[pEm->Type & PL_TYPE_WEAPON_MASK](pEm);
  if ((ulong)pWork_buf->Scr < Mem) {
    Pl_emd_overflow = Mem - (ulong)pWork_buf->Scr;
  }
}

void Non_init(ENEMY_WORK *pEm) {
}

void Plw02_init(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pO;

  pP_ptr = pEm->pSin_parts_ptr + 16;
  pO = pEm->pSin_parts_ptr + 11;
  if (pEm->Id & 1) {
    pP_ptr = pEm->pSin_parts_ptr + 20;
  }
  if (pEm->Id == PL_ADA) {
    pP_ptr++;
  }
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->Be_flg = 0;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 0;
  pP_ptr->Pos_y = 150;
  pP_ptr->Pos_z = 0;
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_HANDGUN_LEON) {
    Pl_weapon_kyan[1][0] |= 0x80;
    if (pEm->Id == PL_LEON_COSTUME1 || pEm->Id == PL_LEON_COSTUME2) {
      Pl_weapon_kyan[1][0] = 3;
    }
  }
}

void Plw09_init(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pO;

  pP = pEm->pSin_parts_ptr + 20;
  pO = pEm->pSin_parts_ptr + 11;
  pP->Be_flg = 1;
  pP->pSuper = &pO->Workm;
  pP->pOya_parts = &pO->Be_flg;
  pP->Pos_x = 64;
  pP->Pos_y = 960;
  pP->Pos_z = 0;
  pP->Timer3 = 255;
  pP++;
  pP->Be_flg = 0;
  pP->Pos_x = 135;
  pP->pSuper = &pO->Workm;
  pP->pOya_parts = &pO->Be_flg;
  pP->Pos_y = 451;
  pP->Pos_z = 0;
}

void Plw0c_init(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pO;

  pP_ptr = pEm->pSin_parts_ptr + 20;
  pO = pEm->pSin_parts_ptr + 11;
  pP_ptr->Be_flg = 0;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = 0;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].Be_flg = 0;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
  pP_ptr += 2;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = -200;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
  pP_ptr += 2;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = 200;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
  pP_ptr += 2;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = 0;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
  pP_ptr += 2;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = -200;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
  pP_ptr += 2;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = 200;
  BOW_FP(pP_ptr)->R_0 = 255;
  pP_ptr[1].pSuper = &pP_ptr->Workm;
  pP_ptr[1].pOya_parts = &pP_ptr->Be_flg;
  pP_ptr[1].Pos_x = 0;
  pP_ptr[1].Pos_y = 443;
  pP_ptr[1].Pos_z = 0;
}

void Plw0f_init(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pO;

  pP_ptr = pEm->pSin_parts_ptr + 16;
  pO = pEm->pSin_parts_ptr + 11;
  if (pEm->Id & 1) {
    pP_ptr = pEm->pSin_parts_ptr + 20;
  }
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->Be_flg = 0;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Pos_x = 0;
  pP_ptr->Pos_y = 150;
  pP_ptr->Pos_z = 0;
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_FLAMETHROWER) {
    pP_ptr->Pos_y = 400;
    pP_ptr->Pos_x = -200;
  }
}

void Plw12_init(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pP_ptr;
  PARTS_W *pO;

  pP = pEm->pSin_parts_ptr;
  pP_ptr = pP + 16;
  *(MATRIX *)pP_ptr->M = GsIDMATRIX;
  pO = pP + 11;
  if (pEm->Id & 1) {
    pP_ptr = pP + 20;
    pP_ptr->Pos_x = -214;
    pP_ptr->Pos_y = 392;
    pP_ptr->Pos_z = 0;
  } else {
    pP_ptr->Pos_x = -197;
    pP_ptr->Pos_y = 395;
    pP_ptr->Pos_z = -1;
  }
  pP_ptr->Be_flg = 1;
  pP_ptr->Timer0 = 0;
  pP_ptr->Timer1 = 0;
  pP_ptr->Timer2 = 0;
  pP_ptr->Timer3 = 0;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Cdir_x = 0;
  pP_ptr->Cdir_y = 0;
  pP_ptr->Cdir_z = 0;
}

void Weapon_cls(ENEMY_WORK *pEm) {
  pEm->Parts_num -= Wep_parts_num;
}

void init_Weapon_at(ENEMY_WORK *pEm, ATTACK_WEAPON_TBL *At_tbl_top) {
  if (G.Enemy_num != 0) {
    pEm->Attw_seq_no = 0;
    pEm->Attw_timer = At_tbl_top->At_seq_top->Timer;
  }
}

ulong Weapon_at_ck(ENEMY_WORK *pEm, ulong W_no, ATTACK_WEAPON_TBL *At_tbl_top) {
  ulong Em_num;
  ulong Tbl_no;
  ulong At_flg;
  ulong Ba_at_flg;
  ATTACK_WORK3 *pAtw3;
  ENEMY_WORK **ppEm;
  long Dir;
  long x;
  long z;
  ATTACK_WEAPON_EM *pAwe;
  ATTACK_WEAPON_EM *pMa;
  ulong L_max;
  ulong L;
  ulong Off;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  long Jtg_no;
  long L_Jtg_no;
  ulong MinMax_ck;
  long Min;
  long Max;
  long MM_sa;
  ulong B0;
  ulong B1;
  ulong Jtg_flg;
  long Pos_y;
  long Half_w;
  VECTOR *pV;
  VECTOR V_pos;
  VECTOR Tmp_v;
  GLOBAL *pG;

  Ba_at_flg = 0;
  L_max = 0x7fffffff;
  pLm = 0;
  pG = &G;
  Em_num = pG->Enemy_num;
  if (!Em_num) {
    return 0;
  }
  if (!pEm->Attw_timer) {
    pEm->Attw_seq_no++;
    pEm->Attw_timer = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Timer;
  }
  Tbl_no = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
  if (Tbl_no == 255) {
    pEm->Attw_timer--;
    return 0;
  }
  if (Tbl_no == 254) {
    pEm->Attw_seq_no = 0;
    pEm->Attw_timer = At_tbl_top->At_seq_top[0].Timer;
    Tbl_no = At_tbl_top->At_seq_top[pEm->Attw_seq_no].Tbl_no;
    if (Tbl_no == 255) {
      return 0;
    }
  }
  if (pEm->Attw_timer == 255) {
    return 0;
  }
  ppEm = &G.pEnemy[2];
  pAtw3 = &At_tbl_top->At_work_top[Tbl_no];
  pV = (VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t;
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE) || pAem->Damage_cnt || pAem->Life < 0 || (pAem->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      continue;
    }
    V_pos.vx = pAem->Atd[0].X;
    V_pos.vy = pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t[1];
    V_pos.vz = pAem->Atd[0].Z;
    if (Sca_ck_line(pV, &V_pos, 128, 1)) {
      ppEm++;
      continue;
    }
    At_flg = 0;
    Half_w = pAem->Atd[0].At_w;
    pAtw3->Half0_R_z += Half_w >> 2;
    pAtw3->Half1_R_z += Half_w >> 2;
    pAtw3->Half2_R_z += Half_w >> 2;
    pAtw3->R0_x += pAem->Eff_at_r >> 2;
    Tmp_v.vx = pAem->Pos_x;
    Tmp_v.vz = pAem->Pos_z;
    pAem->Pos_x = pAem->Atd[0].X;
    pAem->Pos_z = pAem->Atd[0].Z;
    pAem->Damage_flg &= 0xff00;
    pAwe = pEnemy_damage_tbl[pAem->Id - 16];
    pAwe += W_no >> 16;
    Pos_y = pAem->Pos_y - pEm->Pos_y;
    Jtg_flg = (pAem->Be_flg >> 26) & 7;
    if (Jtg_flg) {
      if (pAtw3->Ck_kin) {
        MM_sa = Set_MinMax(pAwe, pAtw3->Ck_kin, &Max, &Min);
        MinMax_ck = Min - Max;
        if (Pos_y - Max <= MinMax_ck) {
          B0 = Flg_chk(pAtw3->Ck_kin & 8);
          B1 = 6;
          if (Pos_y >= Min + MM_sa * 2) {
            B1 = 3;
          }
          if (Pos_y >= Min + MM_sa) {
            B1 = 0;
          }
          if (Attack_r_ck0((MODEL_WORK *)&pEm->Attribute, (MODEL_WORK *)&pAem->Attribute,
                           (ATTACK_WORK *)&pAtw3->Off0_x)) {
            if (W_at_ck[B0][B1 + 2] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 2] >> 1;
              At_flg = Jtg_no * 8 + AT_NEAR;
            }
            if (W_at_ck[B0][B1 + 1] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 1] >> 1;
              At_flg = Jtg_no * 8 + AT_NEAR;
            }
            if (W_at_ck[B0][B1 + 0] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 0] >> 1;
              At_flg = Jtg_no * 8 + AT_NEAR;
            }
          }
        }
      }
      if (pAtw3->Ck_tyu) {
        MM_sa = Set_MinMax(pAwe, pAtw3->Ck_tyu, &Max, &Min);
        MinMax_ck = Min - Max;
        if (Pos_y - Max <= MinMax_ck) {
          B0 = Flg_chk(pAtw3->Ck_tyu & 8);
          B1 = 6;
          if (Pos_y >= Min + MM_sa * 2) {
            B1 = 3;
          }
          if (Pos_y >= Min + MM_sa) {
            B1 = 0;
          }
          if (Attack_r_ck0((MODEL_WORK *)&pEm->Attribute, (MODEL_WORK *)&pAem->Attribute,
                           (ATTACK_WORK *)&pAtw3->Off1_x)) {
            At_flg = 0;
            if (W_at_ck[B0][B1 + 2] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 2] >> 1;
              At_flg = Jtg_no * 8 + AT_MID;
            }
            if (W_at_ck[B0][B1 + 1] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 1] >> 1;
              At_flg = Jtg_no * 8 + AT_MID;
            }
            if (W_at_ck[B0][B1 + 0] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 0] >> 1;
              At_flg = Jtg_no * 8 + AT_MID;
            }
          }
        }
      }
      if (pAtw3->Ck_en) {
        MM_sa = Set_MinMax(pAwe, pAtw3->Ck_en, &Max, &Min);
        MinMax_ck = Min - Max;
        if (Pos_y - Max <= MinMax_ck) {
          B0 = Flg_chk(pAtw3->Ck_en & 8);
          B1 = 6;
          if (Pos_y >= Min + MM_sa * 2) {
            B1 = 3;
          }
          if (Pos_y >= Min + MM_sa) {
            B1 = 0;
          }
          if (Attack_r_ck0((MODEL_WORK *)&pEm->Attribute, (MODEL_WORK *)&pAem->Attribute,
                           (ATTACK_WORK *)&pAtw3->Off2_x)) {
            At_flg = 0;
            if (W_at_ck[B0][B1 + 2] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 2] >> 1;
              At_flg = Jtg_no * 8 + AT_FAR;
            }
            if (W_at_ck[B0][B1 + 1] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 1] >> 1;
              At_flg = Jtg_no * 8 + AT_FAR;
            }
            if (W_at_ck[B0][B1 + 0] & Jtg_flg) {
              Jtg_no = W_at_ck[B0][B1 + 0] >> 1;
              At_flg = Jtg_no * 8 + AT_FAR;
            }
          }
        }
      }
      pAem->Damage_flg |= At_flg;
      if (At_flg) {
        x = pEm->Pos_x - pAem->Pos_x;
        z = pEm->Pos_z - pAem->Pos_z;
        L = SquareRoot0(x * x + z * z);
        if (L < L_max) {
          pLm = pAem;
          L_max = L;
          Ba_at_flg = At_flg;
          L_Jtg_no = Jtg_no;
          pMa = pAwe;
        }
      }
    }
    pAtw3->Half0_R_z -= Half_w >> 2;
    pAtw3->Half1_R_z -= Half_w >> 2;
    pAtw3->Half2_R_z -= Half_w >> 2;
    pAtw3->R0_x -= pAem->Eff_at_r >> 2;
    pAem->Pos_x = Tmp_v.vx;
    pAem->Pos_z = Tmp_v.vz;
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  pEm->Attw_timer--;
  if (W_no & 0x8000) {
    return (ulong)pLm;
  }
  if (!pLm) {
    return 255;
  }
  Off = Flg_chk(Ba_at_flg & AT_MID);
  if (Ba_at_flg & AT_FAR) {
    Off = 2;
  }
  pLm->Life -= (pMa->Damage >> (Off * 10)) & 0x3ff;
  pLm->Tmp_routine = *(ulong *)&pLm->Routine_0;
  SET_ROUTINE(pLm, RT_DAMAGE, 0, 0, 0);
  if (pLm->Life < 0) {
    SET_ROUTINE(pLm, RT_DIE, 0, 0, 0);
  }
  if (L_Jtg_no == 0) {
    pLm->D_life_d -= (pMa->SubDamage >> (Off * 3)) & 7;
    if (pLm->D_life_d < 0) {
      pLm->D_life_d = -1;
    }
  }
  if (L_Jtg_no == 1) {
    pLm->D_life_c -= (pMa->SubDamage >> (Off * 3)) & 7;
    if (pLm->D_life_c < 0) {
      pLm->D_life_c = -1;
    }
  }
  if (L_Jtg_no == 2) {
    pLm->D_life_u -= (pMa->SubDamage >> (Off * 3)) & 7;
    if (pLm->D_life_u < 0) {
      pLm->D_life_u = -1;
    }
  }
  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pLm->Pos_x, pLm->Pos_z);
  Dir -= pLm->Cdir_y;
  if (((Dir + 0x400) & 0xfff) < 0x800) {
    pLm->Damage_flg |= DMGF_FROM_BEHIND;
  }
  if (((Dir + 0x600) & 0xfff) < 0x400) {
    pLm->Damage_flg |= DMGF_FROM_RIGHT;
  }
  if (((Dir - 0x200) & 0xfff) < 0x400) {
    pLm->Damage_flg |= DMGF_FROM_LEFT;
  }
  pLm->Damage_no = Off * 3 + L_Jtg_no;
  pLm->Routine_1 = (W_no >> 16) + 1;
  pLm->Damage_cnt &= DAMAGE_LOCK;
  pLm->Damage_cnt |= (pMa->SubDamage >> (Off * 7 + 9)) & 0x7f;
  return Jtg_no + 1;
}

long Set_MinMax(ATTACK_WEAPON_EM *pAwe, uchar Ck_flg, long *pMax, long *pMin) {
  ulong Mode_no;
  long Sa;

  for (Mode_no = 0; !(Ck_flg & 1); Mode_no++) {
    Ck_flg >>= 1;
  }
  switch (Mode_no) {
    case 0:
      Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
      *pMax = pAwe->Ge_ue - Sa * 2;
      *pMin = pAwe->Ge_ge - Sa * 2;
      break;
    case 1:
      Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
      *pMax = pAwe->Ge_ue - Sa;
      *pMin = pAwe->Ge_ge - Sa;
      break;
    case 2:
      Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
      *pMax = pAwe->Ge_ue;
      *pMin = pAwe->Ge_ge;
      break;
    case 3:
      Sa = (pAwe->Tyu_ue - pAwe->Tyu_ge) / 3;
      *pMax = pAwe->Tyu_ue;
      *pMin = pAwe->Tyu_ge;
      break;
    case 4:
      Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
      *pMax = pAwe->Jyo_ue;
      *pMin = pAwe->Jyo_ge;
      break;
    case 5:
      Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
      *pMax = pAwe->Jyo_ue + Sa;
      *pMin = pAwe->Jyo_ge + Sa;
      break;
    case 6:
      Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
      *pMax = pAwe->Jyo_ue + Sa * 2;
      *pMin = pAwe->Jyo_ge + Sa * 2;
      break;
  }
  return Sa;
}

ulong Attack_r_ck0(ulong *pOm, ulong *pPm, ATTACK_WORK *pAt) {
  SVECTOR Tsvm;
  SVECTOR Tsvck0;
  SVECTOR Tsvck1;
  SVECTOR Tsvp0;
  SVECTOR Tsvp1;
  SVECTOR Tsvp2;
  MATRIX Tm1;
  MATRIX Tm2;
  ulong Work;

  Tm1 = GsIDMATRIX;
  Tm1.t[0] = pAt->Off_x;
  Tm1.t[1] = 0;
  Tm1.t[2] = -pAt->Off_z - pAt->Half_R_z * 4;
  CompM((MATRIX *)(pOm + 1), &Tm1, &Tm2);
  Tsvp0.vy = 0;
  Tsvp0.vx = Tm2.t[0] >> 2;
  Tsvp0.vz = Tm2.t[2] >> 2;
  Tsvm.vx = pAt->R_x;
  Tsvm.vy = 0;
  *(long *)&Tsvm.vz = 0;
  ApplyMatrixSV((MATRIX *)(pOm + 1), &Tsvm, &Tsvck0);
  *(long *)&Tsvm.vx = 0;
  Tsvm.vz = (ushort)pAt->Half_R_z * 2;
  Tsvm.pad = 0;
  ApplyMatrixSV((MATRIX *)(pOm + 1), &Tsvm, &Tsvck1);
  Tsvp1.vx = Tsvp0.vx + Tsvck0.vx;
  Tsvp1.vy = 0;
  Tsvp1.vz = Tsvp0.vz + Tsvck0.vz;
  Tsvp2.vx = Tsvp0.vx + Tsvck1.vx;
  Tsvp2.vy = 0;
  Tsvp2.vz = Tsvp0.vz + Tsvck1.vz;
  Work = (((MATRIX *)(pPm + 1))->t[0] >> 2) - Tsvp0.vx;
  Tsvp0.vx = Work;
  Tsvp0.vy = Work >> 16;
  Tsvp0.vz = (((MATRIX *)(pPm + 1))->t[2] >> 2) - Tsvp0.vz;
  Work = (((MATRIX *)(pPm + 1))->t[0] >> 2) - Tsvp1.vx;
  Tsvp1.vx = Work;
  Tsvp1.vy = Work >> 16;
  Tsvp1.vz = (((MATRIX *)(pPm + 1))->t[2] >> 2) - Tsvp1.vz;
  Work = (((MATRIX *)(pPm + 1))->t[0] >> 2) - Tsvp2.vx;
  Tsvp2.vx = Work;
  Tsvp2.vy = Work >> 16;
  Tsvp2.vz = (((MATRIX *)(pPm + 1))->t[2] >> 2) - Tsvp2.vz;
  Tm1.m[0][0] = Tsvck0.vx;
  Tm1.m[0][1] = 0;
  Tm1.m[0][2] = Tsvck0.vz;
  Tm1.m[1][0] = Tsvck1.vx;
  Tm1.m[1][1] = 0;
  Tm1.m[1][2] = Tsvck1.vz;
  Tm2.m[0][0] = Tsvp0.vx;
  Tm2.m[0][1] = Tsvp1.vx;
  Tm2.m[0][2] = Tsvp2.vx;
  Tm2.m[1][0] = 0;
  Tm2.m[1][1] = 0;
  Tm2.m[1][2] = 0;
  Tm2.m[2][0] = Tsvp0.vz;
  Tm2.m[2][1] = Tsvp1.vz;
  Tm2.m[2][2] = Tsvp2.vz;
  MulMatrix0(&Tm1, &Tm2, &Tm1);
  if ((Tm1.m[0][0] & 0x8000) != (Tm1.m[0][1] & 0x8000)) {
    if ((Tm1.m[1][0] & 0x8000) != (Tm1.m[1][2] & 0x8000)) {
      return 1;
    }
  }
  return 0;
}

ulong Attack_r_ck1(VECTOR *pH, short Cdir_y, VECTOR *pT, ATTACK_WORK *pAt) {
  SVECTOR Tsvm;
  SVECTOR Tsvck0;
  SVECTOR Tsvck1;
  SVECTOR Tsvp0;
  SVECTOR Tsvp1;
  SVECTOR Tsvp2;
  MATRIX Tm1;
  MATRIX Tm2;
  MATRIX M;
  SVECTOR Sv;
  ulong Work;

  Tm1 = GsIDMATRIX;
  Tm1.t[0] = pAt->Off_x;
  Tm1.t[1] = 0;
  Tm1.t[2] = -pAt->Off_z - pAt->Half_R_z * 4;
  Sv.vy = Cdir_y;
  Sv.vx = 0;
  Sv.vz = 0;
  RotMatrix(&Sv, &M);
  M.t[0] = pH->vx;
  M.t[1] = 0;
  M.t[2] = pH->vz;
  CompM(&M, &Tm1, &Tm2);
  Tsvp0.vy = 0;
  Tsvp0.vx = Tm2.t[0] >> 2;
  Tsvp0.vz = Tm2.t[2] >> 2;
  Tsvm.vx = pAt->R_x;
  Tsvm.vy = 0;
  Tsvm.vz = 0;
  Tsvm.pad = 0;
  ApplyMatrixSV(&M, &Tsvm, &Tsvck0);
  Tsvm.vx = 0;
  Tsvm.vy = 0;
  Tsvm.vz = (ushort)pAt->Half_R_z * 2;
  Tsvm.pad = 0;
  ApplyMatrixSV(&M, &Tsvm, &Tsvck1);
  Tsvp1.vx = Tsvp0.vx + Tsvck0.vx;
  Tsvp1.vy = 0;
  Tsvp1.vz = Tsvp0.vz + Tsvck0.vz;
  Tsvp2.vx = Tsvp0.vx + Tsvck1.vx;
  Tsvp2.vy = 0;
  Tsvp2.vz = Tsvp0.vz + Tsvck1.vz;
  Work = (pT->vx >> 2) - Tsvp0.vx;
  Tsvp0.vx = Work;
  Tsvp0.vy = Work >> 16;
  Tsvp0.vz = (pT->vz >> 2) - Tsvp0.vz;
  Work = (pT->vx >> 2) - Tsvp1.vx;
  Tsvp1.vx = Work;
  Tsvp1.vy = Work >> 16;
  Tsvp1.vz = (pT->vz >> 2) - Tsvp1.vz;
  Work = (pT->vx >> 2) - Tsvp2.vx;
  Tsvp2.vx = Work;
  Tsvp2.vy = Work >> 16;
  Tsvp2.vz = (pT->vz >> 2) - Tsvp2.vz;
  Tm1.m[0][0] = Tsvck0.vx;
  Tm1.m[0][1] = 0;
  Tm1.m[0][2] = Tsvck0.vz;
  Tm1.m[1][0] = Tsvck1.vx;
  Tm1.m[1][1] = 0;
  Tm1.m[1][2] = Tsvck1.vz;
  Tm2.m[0][0] = Tsvp0.vx;
  Tm2.m[0][1] = Tsvp1.vx;
  Tm2.m[0][2] = Tsvp2.vx;
  Tm2.m[1][0] = 0;
  Tm2.m[1][1] = 0;
  Tm2.m[1][2] = 0;
  Tm2.m[2][0] = Tsvp0.vz;
  Tm2.m[2][1] = Tsvp1.vz;
  Tm2.m[2][2] = Tsvp2.vz;
  MulMatrix0(&Tm1, &Tm2, &Tm1);
  if ((Tm1.m[0][0] & 0x8000) != (Tm1.m[0][1] & 0x8000)) {
    if ((Tm1.m[1][0] & 0x8000) != (Tm1.m[1][2] & 0x8000)) {
      return 1;
    }
  }
  return 0;
}

ulong Em_ck(ENEMY_WORK *pEm, ulong LL) {
  GLOBAL *pG;
  ulong Em_num;
  ENEMY_WORK **ppEm;
  long x;
  long z;
  ulong L_max;
  ulong L;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  VECTOR V;
  ulong DL_max;
  ENEMY_WORK *pDLm;

  pG = &G;
  L_max = 0x7fffffff;
  pLm = 0;
  DL_max = 0x7fffffff;
  pDLm = 0;
  Em_num = pG->Enemy_num;
  if (!Em_num) {
    pEm->pEnemy_ptr = pEm;
    return 0;
  }
  if (LL) {
    L_max = LL;
  }
  ppEm = &G.pEnemy[2];
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE) || (pAem->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      continue;
    }
    x = pEm->Pos_x - pAem->Pos_x;
    z = pEm->Pos_z - pAem->Pos_z;
    L = SquareRoot0(x * x + z * z);
    V.vx = pAem->Atd[0].X;
    V.vy = pAem->pSin_parts_ptr[pEm->Neck_no].Workm.t[1];
    V.vz = pAem->Atd[0].Z;
    if (pAem->Life < 0) {
      ppEm++;
      continue;
    }
    if (!Sca_ck_line((VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &V, 0x80, 1)) {
      if (!(pAem->Type & TYPE_NO_TARGET)) {
        if (L < L_max) {
          L_max = L;
          pLm = pAem;
        }
      } else if (L < DL_max) {
        DL_max = L;
        pDLm = pAem;
      }
    }
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  if (pLm) {
    pEm->pEnemy_ptr = pLm;
    return 1;
  }
  if (pDLm) {
    pEm->pEnemy_ptr = pDLm;
    return 1;
  }
  pEm->pEnemy_ptr = pEm;
  return 0;
}

void Hand_ck(ENEMY_WORK *pEm, long Ck_pos_y, short Type) {
  long Base_pos_y;

  pEm->Be_flg &= ~(PL_AIM_UP | PL_AIM_LEVEL | PL_AIM_DOWN);
  Base_pos_y = Ghand_len[Type - 1][Mw_ck[pEm->Id] + 2] + pEm->Pos_y;
  Base_pos_y *= pEm->Parts0_pos_y;
  Base_pos_y >>= 12;
  if (Ck_pos_y < Base_pos_y + Ghand_len[Type - 1][0]) {
    pEm->Be_flg |= PL_AIM_UP;
  } else if (Ck_pos_y > Base_pos_y + Ghand_len[Type - 1][1]) {
    pEm->Be_flg |= PL_AIM_DOWN;
  } else {
    pEm->Be_flg |= PL_AIM_LEVEL;
  }
}

void Mag_set(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pP_ptr;
  MATRIX Tm;
  ulong Type;
  SVECTOR Ts;
  SVECTOR Ts0;

  Type = pEm->Type & PL_TYPE_WEAPON_MASK;
  if (Type) {
    Type = Pl_wep_mag_type[Type - 1];
  }
  if (Type) {
    Type--;
    pP_ptr = &pEm->pSin_parts_ptr[Pl_mag[Type].Parts_no];
    if (pEm->Id & 1) {
      pP_ptr += 4;
    }
    if (pEm->Id == PL_ADA || pEm->Id == SPL_ADA) {
      pP_ptr++;
    }
    pP = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= (PARTS_DETACH | PARTS_ON);
    pP_ptr->Timer0 = Pl_mag[Type].V_y;
    pP_ptr->Timer1 = 1;
    pP_ptr->Timer2 = 0;
    pP_ptr->Timer3 = Pl_mag[Type].Flg;
    pP_ptr->Cdir_x = 0;
    pP_ptr->Cdir_y = 0;
    pP_ptr->Cdir_z = 0;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    CompM(&pP[11].Workm, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
    pP_ptr->Old_x = pEm->Ground;
    Ts.vx = 0;
    Ts.vy = Pl_mag[Type].Dir + pEm->Cdir_y;
    Ts.vz = 0;
    RotMatrix(&Ts, &Tm);
    Ts.vx = Pl_mag[Type].V_xz;
    Ts.vy = 0;
    ApplyMatrixSV(&Tm, &Ts, &Ts0);
    pP_ptr->Old_y = Ts0.vx;
    pP_ptr->Old_z = Ts0.vz;
  }
}

void Mag_down(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  ulong Type;

  Type = pEm->Type & PL_TYPE_WEAPON_MASK;
  if (Type) {
    Type = Pl_wep_mag_type[Type - 1];
  }
  if (Type) {
    Type--;
    pP_ptr = &pEm->pSin_parts_ptr[Pl_mag[Type].Parts_no];
    if (pEm->Id & 1) {
      pP_ptr += 4;
    }
    if (pEm->Id == PL_ADA || pEm->Id == SPL_ADA) {
      pP_ptr++;
    }
    if (pP_ptr->Be_flg & PARTS_ON) {
      pP_ptr->Timer0 += 20;
      pP_ptr->Workm.t[1] += pP_ptr->Timer0;
      if (pP_ptr->Workm.t[1] > pP_ptr->Old_x) {
        if (pP_ptr->Timer1) {
          pP_ptr->Workm.t[1] = pP_ptr->Old_x;
          pP_ptr->Timer1--;
          pP_ptr->Timer0 /= -2;
          if ((pP_ptr->Timer3 & 2) && (Rnd() & 1)) {
            pP_ptr->Old_y *= -1;
            pP_ptr->Old_z *= -1;
          }
          Snd_se_stad(SE_BIT(SE_ARMS, 14, SE_3D), (VECTOR *)pP_ptr->Workm.t);
        } else {
          pP_ptr->Be_flg &= ~PARTS_ON;
        }
      }
      if (pP_ptr->Timer1) {
        if (pP_ptr->Timer3 & 1) {
          pP_ptr->Cdir_x = 256;
          RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
          MulMatrix2((MATRIX *)pP_ptr->M, &pP_ptr->Workm);
          pP_ptr->Workm.t[0] += pP_ptr->Old_y;
          pP_ptr->Workm.t[2] += pP_ptr->Old_z;
        }
      }
      if (!pP_ptr->Timer1) {
        pP_ptr->Cdir_x = 256;
        RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
        MulMatrix2((MATRIX *)pP_ptr->M, &pP_ptr->Workm);
        pP_ptr->Workm.t[0] += pP_ptr->Old_y;
        pP_ptr->Workm.t[2] += pP_ptr->Old_z;
      }
    }
  }
}

void G_rot_st(ENEMY_WORK *pEm) {
  PARTS_W *pP = pEm->pSin_parts_ptr + 20;

  pP->Timer0 = 0;
  pP->Timer2 = 0;
  pP->Timer3 = 0;
}

void G_rot(ENEMY_WORK *pEm) {
  PARTS_W *pP;

  if ((pEm->Type & PL_TYPE_WEAPON_MASK) >= 9 && (pEm->Type & PL_TYPE_WEAPON_MASK) <= 11) {
    pP = pEm->pSin_parts_ptr + 20;
    if (pP->Timer3 != 0xff) {
      pP->Cdir_z = G_rot_data_z[pP->Timer2];
      if ((ushort)pP->Cdir_z == 0x8000) {
        pP->Cdir_z = 0;
        pP->Timer3 = 0xff;
      } else {
        pP->Timer2++;
        RotMatrix((SVECTOR *)&pP->Cdir_x, &pP->M);
      }
    }
  }
}

void Gat_lp_st(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr + 16;
  if (pEm->Id & 1) {
    pP_ptr = pEm->pSin_parts_ptr + 20;
  }
  pP_ptr->Timer2 = 1;
}

const GUN_AT_MOT_T Gun_at_mot_init = {{0, PL_GUN_MOT_FIRE_DOWN, PL_W_MOT_FIRE, 0, PL_GUN_MOT_FIRE_UP}};

void Gat_rot(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_GATLING_GUN) {
    pP_ptr = pEm->pSin_parts_ptr + 16;
    if (pEm->Id & 1) {
      pP_ptr = pEm->pSin_parts_ptr + 20;
    }
    if (pP_ptr->Timer2 == 0) {
      pP_ptr->Timer3 -= 8;
      if (pP_ptr->Timer3 < 0) {
        pP_ptr->Timer3 = 0;
      }
    } else {
      pP_ptr->Timer3 += 0x20;
      if (pP_ptr->Timer3 > 0x200) {
        pP_ptr->Timer3 = 0x200;
      }
    }
    pP_ptr->Cdir_y += pP_ptr->Timer3;
    RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
    pP_ptr->Timer2 = 0;
  }
}

void Pl_water(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  Sv.vx = pP_ptr->Workm.t[0];
  Sv.vy = pEm->Water;
  Sv.vz = pP_ptr->Workm.t[2];
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x818), pEm->Cdir_y - Rnd() * 4, &GsIDMATRIX, &Sv);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x818), pEm->Cdir_y + 0x400 - Rnd() * 4, &GsIDMATRIX, &Sv);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y + 0x800 - Rnd() * 4, &GsIDMATRIX, &Sv);
  Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0xc00), pEm->Cdir_y + 0xc00 - Rnd() * 4, &GsIDMATRIX, &Sv);
}

void pl_mv05_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv05_w0(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w0_tbl[pEm->Routine_2])();
}

void pl_mv05_w0_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  GUN_AT_MOT_T Gun_at_mot = Gun_at_mot_init;
  ulong Ck;
  PARTS_W *pP_ptr;
  MATRIX M;
  SVECTOR Sv;
  ulong Flg;
  ENEMY_WORK *pAt;
  ATTACK_WORK Aw = {-200, 0, 250, 125};
  PARTS_W *pP;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (Gun_at_mot.v[pEm->Status_flg >> 13] << 24) + 0x700;
    (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
    pEm->Timer3 = 0;
    pEm->Timer2 = 0;
    pEm->Be_flg &= ~(PL_AIM_UP | PL_AIM_LEVEL | PL_AIM_DOWN);
    pEm->Be_flg |= (pEm->Status_flg & ACT_AIM_MASK) << 16;
  }
  if (!(Key & KEY_AIM) && (Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][2] & 0x7f) < pEm->Move_cnt) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    return;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
  }
  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  Sv.vx = 0;
  Sv.vz = 300 - (pEm->Move_cnt - 5) * 15;
  Sv.vy = 0;
  ApplyMatrixSV((MATRIX *)pEm->M, &Sv, &Sv);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &M);
  CompM(&M, (MATRIX *)pP_ptr[9].M, &M);
  CompM(&M, (MATRIX *)pP_ptr[10].M, &M);
  CompM(&M, (MATRIX *)pP_ptr[11].M, &M);
  if (pEm->Water) {
    if (pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
      Pl_water(pEm);
    }
    if (pEm->Water < M.t[1]) {
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &M, 0);
      if (!pEm->Timer2) {
        pEm->Timer2 = 1;
        Snd_se_stad(SE_BIT(SE_ARMS, 7, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
    }
  }
  Ck = 0;
  if (pEm->Move_cnt >= 7 && pEm->Move_cnt < 12) {
    M.t[1] += 200;
    Flg = 0x20001;
    if (pEm->Status_flg & ACT_AIM_DOWN) {
      Flg = 0x60001;
    }
    Ck = Pos_em_at_ck((VECTOR *)M.t, pEm->Cdir_y, &Aw, Flg);
    if (Ck) {
      *(ulong *)&pEm->Sce_free2 = Ck;
    }
    M.t[1] -= 200;
  }
  M.t[0] += Sv.vx;
  M.t[2] += Sv.vz;
  Sca_get_ground((VECTOR *)M.t, 10, 0x2080, 0);
  if (pEm->Move_cnt >= 7 && pEm->Move_cnt < 13 && Ground_in_flg) {
    SET_ROUTINE_2_3(pEm, PL_WEP_KNIFE_RECOIL, 0);
    SET_MOTION(pEm, PL_KNIFE_MOT_RECOIL, 0, 3, 0);
    Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
    Snd_se_stad(SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
    Rumble_pulse(6, 0);
    Rumble_set(3, 200, 0);
    return;
  }
  if (Ck && Ck != 255) {
    Snd_se_stad(SE_BIT(SE_ARMS, 6, SE_3D), (VECTOR *)&pEm->Pos_x);
    pEm->Timer3 = 2;
    Rumble_set(8, 160, 0);
  }
  if (pEm->Timer3 && *(ulong *)&pEm->Sce_free2) {
    pP = pEm->pSin_parts_ptr;
    Sv.vx = 50;
    Sv.vy = 100;
    Sv.vz = 0;
    pAt = *(ENEMY_WORK **)&pEm->Sce_free2;
    Esp_call(ESP_BIT(ESP_BLOOD, pAt->Be_flg >> 19 & 0x18, 0xb50), pEm->Cdir_y, &pP[11].Workm, &Sv);
    pEm->Timer3--;
  }
  if (pEm->Id == PL_TOFU && !(pEm->Move_cnt & 7)) {
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x100 - Rnd() * 2;
    Sv.vy = -0x2e8 - Rnd() * 2;
    Sv.vz = 0x100 - Rnd() * 2;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x26, 0x2000), pEm->Cdir_y + 0x900 - Rnd() * 2, &pP_ptr->Workm, &Sv);
  }
  (*pl_mv05_t2_spr[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
}

void pl_mv05_w0_t6(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(4))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
  }
}

void pl_mv05_w1(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w1_tbl[pEm->Routine_2])();
}

void pl_mv05_w1_t0(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  ENEMY_WORK *pTa;
  SVECTOR Sv;
  PARTS_W *pP;
  long Stick;
  long Stick2;
  GLOBAL *pG;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, PL_W_MOT_AIM, 0, 7, 0);
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_LEVEL;
      if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_KNIFE) {
        pG = &G;
        if ((pG->Stage_no == 3 && pG->Room_no == 10) || (pG->Stage_no == 6 && pG->Room_no == 4)) {
          Em_ck(pEm, 30000);
        } else {
          Em_ck(pEm, 5000);
        }
      } else {
        Em_ck(pEm, 0);
      }
      pEm->Timer3 = 0;
      pEm->Spd_x = 0;
      pEm->Neck_flg |= NECK_FORWARD;
    case 1:
      if (pEm->Water) {
        if (pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
          Pl_water(pEm);
        }
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        if (pEm->Water < pP[11].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
        }
        pP = pEm->pSin_parts_ptr;
        if (pEm->Water < pP[14].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
        }
      }
      if (!(G.Weapon_mugen & 1)) {
        pTa = pEm->pEnemy_ptr;
        if (pTa != pEm) {
          if ((pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_COLT_SAA) {
            Goto00(pEm, pTa->Atd[0].X, pTa->Atd[0].Z, 216);
          } else {
            Goto00(pEm, pTa->Atd[0].X, pTa->Atd[0].Z, 288);
          }
        }
      }
      if ((G.Key_trg & KEY_AIM_DOWN) && !pEm->Timer3) {
        Em_ck(pEm, 3000);
        pEm->Timer3 = 1;
      }
      Stick = (char)G.Padd_data[0][4];
      if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
        pEm->Cdir_y -= 32;
      }
      if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
        pEm->Cdir_y += 32;
      }
      pEm->Routine_3 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if ((pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_SPARKSHOT && (pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_ROCKET_LAUNCHER) {
        Stick2 = (char)G.Padd_data[0][5];
        if ((Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][0] & 0x7f) < pEm->Move_cnt && (Key & KEY_AIM_DOWN ||
            Stick2 < Stick2_th_m)) {
          SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
          pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_DOWN;
        } else if ((Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][1] & 0x7f) < pEm->Move_cnt && (Key & KEY_AIM_UP ||
            Stick2 > Stick2_th_p)) {
          SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
          pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_UP;
        }
      }
      break;
    case 2:
      SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      break;
  }
}

void pl_mv05_w1_t1(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  long Jtg_no;
  short Gun_taiki_mot[5] = {0, PL_GUN_MOT_AIM_DOWN_HOLD, PL_GUN_MOT_AIM_HOLD, 0, PL_GUN_MOT_AIM_UP_HOLD};
  long Stick;
  long Stick2;

  Jtg_no = pEm->Status_flg >> 13;
  if (!pEm->Routine_3 || (pEm->Status_flg >> 16)) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (Gun_taiki_mot[(ushort)Jtg_no] << 24) + 0x700;
    Jtg_no = G.Room_player_flg | (ROOM_PL_AIM_GUN | ROOM_PL_AIM);
    G.Room_player_flg = Jtg_no;
    if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_KNIFE) {
      G.Room_player_flg = Jtg_no & ~ROOM_PL_AIM_GUN;
    }
  }
  if (!(Key & KEY_AIM)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_LOWER, 0);
    return;
  }
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_ROCKET_LAUNCHER) {
    Stick2 = (char)G.Padd_data[0][5];
    if ((Key & KEY_AIM_UP || Stick2 > Stick2_th_p) && !(pEm->Status_flg & ACT_AIM_UP)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_UP;
      return;
    }
    if ((Key & KEY_AIM_DOWN || Stick2 < Stick2_th_m) && !(pEm->Status_flg & ACT_AIM_DOWN)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_DOWN;
      return;
    }
    if (!(Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && Stick2 <= Stick2_th_p && Stick2 >= Stick2_th_m &&
        !(pEm->Status_flg & ACT_AIM_LEVEL)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_LEVEL;
      return;
    }
  } else {
    G.Status_flg |= STAT_PL_SHOT;
  }
  if (!(G.Weapon_mugen & 1) && (G.Padd1_trg & PAD_C_DOWN)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_RETARGET, 0);
  }
  if (Key & KEY_FIRE) {
    if (Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
      SET_ROUTINE_2_3(pEm, PL_WEP_FIRE, 0);
      return;
    }
    if (G.Key_trg & KEY_FIRE) {
      Jtg_no = Tama_reload_ck();
      if ((uchar)Jtg_no && ((pEm->Type & PL_TYPE_WEAPON_MASK) < ITEM_G_LAUNCHER_GRENADE ||
                            (pEm->Type & PL_TYPE_WEAPON_MASK) > ITEM_G_LAUNCHER_ACID)) {
        SET_ROUTINE_2_3(pEm, PL_WEP_RELOAD, 0);
      } else {
        Snd_se_stad(SE_BIT(SE_ARMS, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
    }
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 64;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 64;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
}

void pl_mv05_w1_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  GUN_AT_MOT_T Gun_at_mot = Gun_at_mot_init;
  SVECTOR Sv;
  PARTS_W *pP;
  long Stick;
  ulong Type;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (Gun_at_mot.v[pEm->Status_flg >> 13] << 24) + 0x700;
    G.Room_player_flg |= ROOM_PL_SHOT;
    (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
    if ((pEm->Id == PL_LEON_COSTUME1 || pEm->Id == PL_LEON_COSTUME2) &&
        (ushort)(Type = pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_HANDGUN_LEON) {
      Hand_ck(pEm, pEm->pSin_parts_ptr[11].Workm.t[1], Type);
    } else {
      Hand_ck(pEm, pEm->pSin_parts_ptr[14].Workm.t[1], pEm->Type & PL_TYPE_WEAPON_MASK);
    }
    init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[pEm->Be_flg >> 29]]);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
    Pl_gun_flare(pEm, &pEm->pSin_parts_ptr[11]);
    Pl_weapon_rumble(pEm);
  }
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) < ITEM_G_LAUNCHER_GRENADE || (pEm->Type & PL_TYPE_WEAPON_MASK) > ITEM_BOWGUN) {
    Weapon_at_ck(pEm, ((pEm->Type & PL_TYPE_WEAPON_MASK) - 1) << 16 | pEm->Be_flg >> 29,
                 &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[pEm->Be_flg >> 29]]);
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 8;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 8;
  }
  if (!(Key & KEY_AIM) && (Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][2] & 0x7f) < pEm->Move_cnt) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
    return;
  }
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_CUSTOM_SHOTGUN || (pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_CUSTOM_MAGNUM) {
    Spd_get(pEm, Kan, Seq, 0);
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  if (pEm->Water) {
    if (pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
      Pl_water(pEm);
    }
    pP = pEm->pSin_parts_ptr;
    Sv.vx = 0;
    Sv.vy = 300;
    Sv.vz = 0;
    if (pEm->Water < pP[11].Workm.t[1] + 300) {
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
    }
    pP = pEm->pSin_parts_ptr;
    if (pEm->Water < pP[14].Workm.t[1] + 200) {
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
    }
  }
  Add_speedXZ(pEm, 0);
  (*pl_mv05_t2_spr[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
}

extern ATTACK_WEAPON_EM Em10_damage_tbl[];
extern ATTACK_WEAPON_EM Em15_damage_tbl[];
extern ATTACK_WEAPON_EM Em20_damage_tbl[];
extern ATTACK_WEAPON_EM Em21_damage_tbl[];
extern ATTACK_WEAPON_EM Em22_damage_tbl[];
extern ATTACK_WEAPON_EM Em24_damage_tbl[];
extern ATTACK_WEAPON_EM Em23_damage_tbl[];
extern ATTACK_WEAPON_EM Em25_damage_tbl[];
extern ATTACK_WEAPON_EM Em27_damage_tbl[];
extern ATTACK_WEAPON_EM Em28_damage_tbl[];
extern ATTACK_WEAPON_EM Em29_damage_tbl[];
extern ATTACK_WEAPON_EM Em2d_damage_tbl[];
extern ATTACK_WEAPON_EM Em2a_damage_tbl[];
extern ATTACK_WEAPON_EM Em2b_damage_tbl[];
extern ATTACK_WEAPON_EM Em2e_damage_tbl[];
extern ATTACK_WEAPON_EM Em30_damage_tbl[];
extern ATTACK_WEAPON_EM Em31_damage_tbl[];
extern ATTACK_WEAPON_EM Em33_damage_tbl[];
extern ATTACK_WEAPON_EM Em34_damage_tbl0[];
extern ATTACK_WEAPON_EM Em36_damage_tbl[];
extern ATTACK_WEAPON_EM Em3a_damage_tbl[];
extern ATTACK_WEAPON_EM Em3b_damage_tbl[];
extern ulong Pl_w00[];
extern ulong Pl_w00_s;
extern ulong Pl_w011[];
extern ulong Pl_w01_s1[];
extern ulong Pl_w010[];
extern ulong Pl_w01_s0[];
extern ulong Pl_w012[];
extern ulong Pl_w01_s2[];
extern ulong Pl_w02[];
extern ulong Pl_w02_1[];
extern ulong Pl_w02_2[];
extern ulong Pl_w02_s;
extern ulong Pl_w05[];
extern ulong Pl_w05_1[];
extern ulong Pl_w05_2[];
extern ulong Pl_w05_s;
extern ulong Pl_w06[];
extern ulong Pl_w06_1[];
extern ulong Pl_w06_2[];
extern ulong Pl_w06_s[];
extern ulong Pl_w07[];
extern ulong Pl_w07_1[];
extern ulong Pl_w07_2[];
extern ulong Pl_w07_s[];
extern ulong Pl_w08[];
extern ulong Pl_w08_1[];
extern ulong Pl_w08_2[];
extern ulong Pl_w08_s[];
extern ulong Pl_w0e[];
extern ulong Pl_w0e_1[];
extern ulong Pl_w0e_2[];
extern ulong Pl_w0e_s;
extern ulong Pl_w0f[];
extern ulong Pl_w0f_1[];
extern ulong Pl_w0f_2[];
extern ulong Pl_w0f_s[];
extern ulong Pl_w12[];
extern ulong Pl_w12_1[];
extern ulong Pl_w12_2[];
extern ulong Pl_w12_s[];
extern ulong Plw_no_0[];
extern ulong Plw_no_1[];
extern ulong Plw_no_14[];
extern ulong Plw_no_15[];
extern ulong Plw_tmd_no_0[];
extern ulong Plw_tmd_no_1[];
extern ulong Plw_tmd_no_14[];
extern ulong Plw_tmd_no_15[];
extern ulong Plw_seq_no_0[];
extern ulong Plw_seq_no_10[];
extern ulong Plw_seq_no_1[];
extern ulong Plw_seq_no_14[];
extern ulong Plw_seq_no_15[];
extern ulong Plw_kan_no_0[];
extern ulong Plw_kan_no_10[];
extern ulong Plw_kan_no_1[];
extern ulong Plw_kan_no_14[];
extern ulong Plw_kan_no_15[];
ATTACK_WEAPON_EM Em10_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(3, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 1, 1, 1), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(200, 60, 40), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(300, 80, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(200, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(200, 50, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(200, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(4, 4, 4), AW_SUB(2, 1, 0, 1, 1, 1), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 5, 5, 5), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 2, 2, 2), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em15_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(3, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(4, 2, 0, 1, 1, 1), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(60, 40, 30), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 60, 50), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(80, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(80, 50, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(200, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(25, 25, 25), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(41, 41, 41), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(3, 3, 3), AW_SUB(2, 1, 0, 1, 1, 1), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 5, 5, 5), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(900, 900, 900), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(6, 6, 6), AW_SUB(2, 1, 0, 2, 2, 2), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em20_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(10, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(18, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(18, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500,
                               3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(18, 16, 15), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(59, 40, 30), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(300, 75, 65), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 500, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(300, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(300, 50, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(300, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(26, 26, 26), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(18, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(65, 65, 65), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 3, 3, 3), -5000, 50, -2000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 5, 5, 5), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 3, 3, 3), -5000, 50, -2000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em21_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                               3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                               3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(60, 20, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(120, 40, 30), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                                   3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(60, 60, 15), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(60, 60, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 0, 0, 0), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                                3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500,
                                3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 15, 15, 15), -6000, -3000, -4000, -500, -500, 3000},
};
ATTACK_WEAPON_EM Em22_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(8, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(14, 13, 12), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(14, 13, 12), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                               2000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(14, 13, 12), AW_SUB(2, 1, 0, 0, 0, 0), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                              2000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(50, 45, 40), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(110, 95, 80), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                               2000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 20), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                   2000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(85, 60, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(130, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                2000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 0, 0, 0), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(14, 13, 12), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(70, 70, 70), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(11, 11, 11), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 7, 7, 7), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                2000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -500, 2000},
};
ATTACK_WEAPON_EM Em24_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(6, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(10, 9, 8), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(10, 9, 8), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(10, 9, 8), AW_SUB(2, 1, 0, 0, 0, 0), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(65, 65, 65), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(30, 27, 25), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(50, 47, 45), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                               2000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(45, 45, 10), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                   2000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(50, 30, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(65, 65, 15), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                2000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 0, 0, 0), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(10, 9, 8), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -500, 2000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 7, 7, 7), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -500,
                                2000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -500, 2000},
};
ATTACK_WEAPON_EM Em23_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(10, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 2, 2, 2), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(31, 31, 31), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(50, 50, 50), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(27, 25, 24), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(50, 45, 40), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(31, 31, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(25, 25, 25), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 10, 10, 10), -5000, 500, -3000, 2000, -500,
                                3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 10, 10, 10), -3000, -2000, -2000, -1000, -1000,
                             3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(110, 110, 110), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 10, 10, 10), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em25_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -3500, -500, -500, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500,
                               2000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(2, 1, 0, 0, 0, 0), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(130, 130, 130), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(150, 150, 150), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500,
                              2000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(55, 45, 40), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(130, 100, 90), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500,
                               2000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 20), AW_SUB(4, 6, 6, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                   500},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(130, 130, 5), AW_SUB(0, 5, 5, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(90, 60, 10), AW_SUB(0, 5, 5, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                500},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 0, 0, 0), -7000, -2000, -2500, -500, -500, 500},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(70, 70, 70), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -6000, 6000, -500, 500},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -7000, -2000, -4200, 500, -500, 2000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -7000, -2000, -4200, 500, -500,
                                2000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -4200, 500, -500, 2000},
};
ATTACK_WEAPON_EM Em27_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(105, 100, 95), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(120, 120, 120), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(65, 60, 55), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 75, 70), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(80, 80, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(121, 121, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(3, 3, 3), AW_SUB(2, 1, 0, 1, 1, 1), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(201, 201, 201), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em28_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(105, 100, 95), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(120, 120, 120), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(65, 60, 55), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 75, 70), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(80, 80, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(121, 121, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(20, 19, 18), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(3, 3, 3), AW_SUB(2, 1, 0, 1, 1, 1), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(201, 201, 201), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em29_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -4000, -2400, -2500, -1500, -1600, 100},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 15, 15, 15), -4000, -2800, -3100, -1200, -1200,
                             100},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 15, 15, 15), -4000, -2800, -3100, -1200, -1200,
                               100},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 15, 15, 15), -4000, -2900, -3000, -1200, -1100,
                               100},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2800, -3100, -1200, -1200, 100},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2800, -3100, -1200, -1200,
                              100},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(300, 40, 20), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2300, -3200, -700, -1500, 100},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(300, 60, 40), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2200, -3400, -600, -1600,
                               100},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 15), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(60, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(60, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 15, 15, 15), -4000, -2800, -3100, -1200, -1200, 100},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 1, 1, 1), -4000, -2800, -3100, -1200, -1200, 100},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1200, -1000,
                             3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2800, -3100, -1200,
                                -1200, 100},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 1, 1, 1), -4000, -2800, -3100, -1200, -1200, 100},
};
ATTACK_WEAPON_EM Em2d_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(5, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -3000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -3000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -3000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -3000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -3000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(300, 30, 20), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(300, 50, 30), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2500, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 20), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(60, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(60, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 17, 15), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -3000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 1, 1, 1), -3000, -2000, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 7, 7, 7), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -3000, -1000, -1000,
                                3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(14, 14, 14), AW_SUB(2, 1, 0, 1, 1, 1), -3000, -2000, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em2a_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 100, -2300, 2200, -1400, 2000},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000,
                               2600},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 0, 0, 0), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(81, 78, 75), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000,
                              2600},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(50, 45, 40), AW_SUB(2, 1, 0, 15, 15, 15), -4500, 800, -3000, 2400, -1000, 2600},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 75, 70), AW_SUB(4, 6, 6, 15, 15, 15), -4500, 800, -3000, 2400, -1000,
                               2600},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(50, 50, 50), AW_SUB(2, 1, 0, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                   2600},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(60, 60, 5), AW_SUB(2, 3, 3, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                 2600},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(81, 81, 10), AW_SUB(2, 3, 3, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                2600},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 0, 0, 0), -3500, 100, -3000, 2400, -1000, 2600},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(70, 70, 70), AW_SUB(2, 1, 0, 15, 15, 15), -3200, 100, -2000, 1600, -1000, 2600},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(13, 13, 13), AW_SUB(2, 1, 0, 9, 9, 9), -3200, 100, -1000, 1600, -1000, 2600},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 100, -2000, 1600, -1000, 2600},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(500, 500, 500), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, 1600, -1000,
                                2600},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(24, 24, 24), AW_SUB(2, 1, 0, 9, 9, 9), -3200, 100, -1000, 1600, -1000, 2600},
};
ATTACK_WEAPON_EM Em2b_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 100, -2300, 2200, -1400, 2000},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000,
                               2600},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 0, 0, 0), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(80, 78, 75), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000,
                              2600},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(50, 45, 40), AW_SUB(2, 1, 0, 15, 15, 15), -4500, 800, -3000, 2400, -1000, 2600},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 75, 70), AW_SUB(4, 6, 6, 15, 15, 15), -4500, 800, -3000, 2400, -1000,
                               2600},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(50, 50, 50), AW_SUB(2, 1, 0, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                   2600},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(60, 60, 5), AW_SUB(2, 3, 3, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                 2600},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(101, 101, 10), AW_SUB(2, 3, 3, 15, 15, 15), -3200, 100, -2000, 1600, -1000,
                                2600},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 0, 0, 0), -3500, 100, -3000, 2400, -1000, 2600},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 15, 15, 15), -4000, 100, -3000, 2400, -1000, 2600},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3200, 100, -2000, 1600, -1000, 2600},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(13, 13, 13), AW_SUB(2, 1, 0, 9, 9, 9), -3200, 100, -1000, 1600, -1000, 2600},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 100, -2000, 1600, -1000, 2600},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(500, 500, 500), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, 1600, -1000,
                                2600},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(24, 24, 24), AW_SUB(2, 1, 0, 9, 9, 9), -3200, 100, -1000, 1600, -1000, 2600},
};
ATTACK_WEAPON_EM Em2e_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(4, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(4, 2, 0, 5, 5, 5), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(4, 2, 0, 5, 5, 5), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(4, 2, 0, 1, 1, 1), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(25, 22, 20), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(45, 42, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, 500, -3000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(30, 30, 30), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(70, 30, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(40, 40, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(4, 2, 0, 5, 5, 5), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(35, 35, 35), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(4, 4, 4), AW_SUB(2, 1, 0, 6, 6, 6), -3000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 3, 3, 3), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 6, 6, 6), -3000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em30_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(16, 15, 14), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(90, 88, 85), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(60, 55, 51), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(90, 85, 80), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(70, 70, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(101, 101, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(80, 80, 80), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(4, 4, 4), AW_SUB(2, 1, 0, 2, 2, 2), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(16, 16, 16), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em31_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(18, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(21, 20, 19), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -6000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(21, 20, 19), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -6000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(21, 20, 19), AW_SUB(4, 2, 0, 0, 0, 0), -5000, -2000, -6000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(90, 88, 85), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -6000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(105, 105, 105), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -6000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(70, 65, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -6000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(90, 85, 80), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -6000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(100, 100, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(80, 80, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(21, 20, 19), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -6000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(70, 70, 70), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -6000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -6000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(2, 1, 0, 2, 2, 2), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(18, 18, 18), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -6000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em33_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(20, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(27, 26, 25), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(27, 26, 25), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(27, 26, 25), AW_SUB(4, 2, 0, 0, 0, 0), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(101, 98, 95), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(120, 120, 120), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(70, 65, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(100, 95, 90), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(101, 101, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(80, 80, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(19, 19, 19), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(27, 26, 25), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(80, 80, 80), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 8, 8, 8), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(8, 8, 8), AW_SUB(2, 1, 0, 4, 4, 4), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(400, 400, 400), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 7, 7, 7), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em34_damage_tbl0[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(20, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 0, 0, 0), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(101, 98, 95), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(120, 120, 120), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(70, 65, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(100, 95, 90), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(90, 90, 90), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(70, 70, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(60, 60, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(19, 19, 19), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(9, 9, 9), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(2, 1, 0, 2, 2, 2), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(301, 301, 301), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em34_damage_tbl1[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(20, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 1000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 1000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 0, 0, 0), -5000, -2000, -3000, 1000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(101, 98, 95), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 1000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(120, 120, 120), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 1000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(70, 65, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 1000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(100, 95, 90), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 1000, -500,
                               3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(80, 80, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(70, 70, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(19, 19, 19), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(29, 28, 27), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 1000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(70, 70, 70), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 1000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(9, 9, 9), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 1000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(2, 1, 0, 2, 2, 2), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 1000, -500, 3000},
};
ATTACK_WEAPON_EM Em36_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(4, 2, 0, 15, 15, 15), -3000, -500, -1900, 1000, -300, 2500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(75, 73, 70), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3000, 2000, -500,
                              3000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(50, 48, 45), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(70, 68, 65), AW_SUB(2, 1, 0, 15, 15, 15), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(80, 80, 80), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                   -1000, 3000},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(70, 70, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                 3000},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(70, 70, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000, -1000,
                                3000},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 0, 0, 0), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(17, 16, 15), AW_SUB(4, 2, 0, 5, 5, 5), -5000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -4000, -2000, -3000, 2000, -500, 3000},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(5, 5, 5), AW_SUB(2, 1, 0, 2, 2, 2), -3000, -2000, -2000, -1000, -1000, 3000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(200, 200, 200), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2000, -1000,
                                -1000, 3000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(17, 17, 17), AW_SUB(2, 1, 0, 5, 5, 5), -5000, 500, -3000, 2000, -500, 3000},
};
ATTACK_WEAPON_EM Em3a_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(10, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(2, 1, 0, 1, 1, 1), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(50, 50, 50), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(80, 80, 80), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(35, 32, 30), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(50, 47, 45), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500,
                               2000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(45, 45, 45), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                   500},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(80, 40, 5), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(50, 50, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -500,
                                500},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 0, 0, 0), -3000, -2000, -2500, -500, -500, 500},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(11, 10, 9), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -4000, -500, -500, 500},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(10, 10, 10), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(12, 12, 12), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -4000, 500, -500, 2000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -4000, 500, -500,
                                2000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(20, 20, 20), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -4000, 500, -500, 2000},
};
ATTACK_WEAPON_EM Em3b_damage_tbl[18] = {
  [ITEM_KNIFE - 1] = {AW_DAMAGE(15, 0, 0), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -1300, 500},
  [ITEM_HANDGUN_LEON - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_HANDGUN_CLAIRE - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300,
                               2000},
  [ITEM_CUSTOM_HANDGUN - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300,
                               2000},
  [ITEM_MAGNUM - 1] = {AW_DAMAGE(60, 60, 60), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_CUSTOM_MAGNUM - 1] = {AW_DAMAGE(100, 100, 100), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300,
                              2000},
  [ITEM_SHOTGUN - 1] = {AW_DAMAGE(60, 40, 30), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_CUSTOM_SHOTGUN - 1] = {AW_DAMAGE(80, 60, 50), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300,
                               2000},
  [ITEM_G_LAUNCHER_GRENADE - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -1300,
                                   500},
  [ITEM_G_LAUNCHER_FLAME - 1] = {AW_DAMAGE(40, 40, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -1300,
                                 500},
  [ITEM_G_LAUNCHER_ACID - 1] = {AW_DAMAGE(40, 40, 10), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -1300,
                                500},
  [ITEM_BOWGUN - 1] = {AW_DAMAGE(20, 16, 15), AW_SUB(2, 1, 0, 0, 0, 0), -3000, -2000, -2500, -500, -1300, 500},
  [ITEM_COLT_SAA - 1] = {AW_DAMAGE(15, 15, 15), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_SPARKSHOT - 1] = {AW_DAMAGE(40, 40, 40), AW_SUB(2, 1, 0, 15, 15, 15), -3000, -2000, -2500, -500, -1300, 500},
  [ITEM_SUB_MACHINE_GUN - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_FLAMETHROWER - 1] = {AW_DAMAGE(7, 7, 7), AW_SUB(2, 1, 0, 5, 5, 5), -5000, -2000, -3500, 500, -1300, 2000},
  [ITEM_ROCKET_LAUNCHER - 1] = {AW_DAMAGE(300, 300, 300), AW_SUB(2, 1, 0, 15, 15, 15), -5000, -2000, -3500, 500, -1300,
                                2000},
  [ITEM_GATLING_GUN - 1] = {AW_DAMAGE(14, 14, 14), AW_SUB(2, 1, 0, 5, 5, 5), -3500, 500, -1300, 2000, 0, 0},
};
ulong Pl_w00[21] = {
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000
};
ulong Pl_w00_s = 0x00FF0000;
ulong Pl_w011[35] = {
  0x00080000, 0x00FA0320, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00080000,
  0x02BC0320, 0x01460079, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00080000, 0x047E012C,
  0x01460079, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00080000, 0x04E20000, 0x01460079,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00080000, 0x041AFF38, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w01_s1[43] = {
  0xFF060001, 0x01010201, 0x03010401, 0x00FF0000,
  0x00080000, 0x00FA0320, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00080000,
  0x02BC0320, 0x01460079, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00080000, 0x03B6012C,
  0x01460079, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00080000, 0x041A0000, 0x01460079,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00080000, 0x0352FF38, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0xFF060001,
  0x01010201, 0x03010401, 0x00FF0000
};
ulong Pl_w010[35] = {
  0x00800000, 0xFE0C0320, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00100000,
  0x0000044C, 0x016A0079, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00100000, 0x02BC0320,
  0x019A009D, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00100000, 0x012CFF9C, 0x019A009D,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00100000, 0x041AFDDA, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w01_s0[4] = {
  0xFF060001, 0x01010201, 0x03010401, 0x00FF0000
};
ulong Pl_w012[35] = {
  0x00080000, 0x003201F4, 0x01460079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00040000,
  0x01C2015E, 0x01820091, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00040000, 0x01900064,
  0x01820091, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00040000, 0x03B6FFCE, 0x018C00A1,
  0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00040000, 0x01F4FF6A, 0x010A0079, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w01_s2[4] = {
  0xFF060001, 0x01010201, 0x03010401, 0x00FF0000
};
ulong Pl_w02[7] = {
  0x00040201, 0x00640000, 0x03E80177, 0x10040000,
  0x03E801F4, 0x1FA40000, 0x09C40271
};
ulong Pl_w02_1[7] = {
  0x00080808, 0x00C80000, 0x03E80177, 0x10680000,
  0x03E801F4, 0x20080000, 0x1D4C0271
};
ulong Pl_w02_2[7] = {
  0x00102040, 0x00640000, 0x03E80177, 0x10040000,
  0x03E801F4, 0x20080000, 0x09C40271
};
ulong Pl_w02_s = 0x000100FF;
ulong Pl_w05[7] = {
  0x00040201, 0x00640000, 0x03E8007D, 0x10040000,
  0x03E80096, 0x1FA40000, 0x09C400AF
};
ulong Pl_w05_1[7] = {
  0x00080808, 0x00C80000, 0x03E8007D, 0x10680000,
  0x03E80096, 0x1C200000, 0x1D4C00AF
};
ulong Pl_w05_2[7] = {
  0x00102040, 0x00640000, 0x03E8007D, 0x10040000,
  0x03E80096, 0x1FA40000, 0x09C400AF
};
ulong Pl_w05_s = 0x000100FF;
ulong Pl_w06[7] = {
  0x00040201, 0x00640000, 0x03E8007D, 0x10040000,
  0x03E80096, 0x1FA40000, 0x09C400AF
};
ulong Pl_w06_1[7] = {
  0x00080808, 0x00C80000, 0x03E8007D, 0x10680000,
  0x03E80096, 0x1C200000, 0x1D4C00AF
};
ulong Pl_w06_2[7] = {
  0x00102040, 0x00640000, 0x03E8007D, 0x10040000,
  0x03E80096, 0x1FA40000, 0x09C400AF
};
ulong Pl_w06_s[2] = {
  0x00010001, 0x000100FF
};
ulong Pl_w07[7] = {
  0x00040201, 0x00640000, 0x03E801F4, 0x10040000,
  0x03E802EE, 0x1FA40000, 0x09C403E8
};
ulong Pl_w07_1[7] = {
  0x00080808, 0x00C80000, 0x03E80271, 0x10680000,
  0x03E8036B, 0x20080000, 0x1D4C0465
};
ulong Pl_w07_2[7] = {
  0x00102040, 0x00640000, 0x02EE01F4, 0x0C1C0000,
  0x05DC02EE, 0x238C0000, 0x09C403E8
};
ulong Pl_w07_s[4] = {
  0x0001FF01, 0x0001FF01, 0x0001FF01, 0x00FF0000
};
ulong Pl_w08[7] = {
  0x00040201, 0x00640000, 0x03E801F4, 0x10040000,
  0x03E8036B, 0x1FA40000, 0x09C40465
};
ulong Pl_w08_1[7] = {
  0x00080808, 0x00C80000, 0x03E80271, 0x10680000,
  0x03E803E8, 0x20080000, 0x1D4C04E2
};
ulong Pl_w08_2[7] = {
  0x00102040, 0x00640000, 0x02EE01F4, 0x0C1C0000,
  0x03E8036B, 0x1BBC0000, 0x09C40465
};
ulong Pl_w08_s[5] = {
  0x0001FF01, 0x0001FF01, 0x0001FF01, 0x0001FF01,
  0x00FF0000
};
ulong Pl_w0e[7] = {
  0x00040000, 0x00C80000, 0x08CA01F4, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w0e_1[7] = {
  0x00080000, 0x00C80000, 0x08CA01F4, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w0e_2[7] = {
  0x00100000, 0x00C80000, 0x08CA01F4, 0x00000000,
  0x00000000, 0x00000000, 0x00000000
};
ulong Pl_w0e_s = 0x000100FF;
ulong Pl_w0f[7] = {
  0x00040201, 0x00640000, 0x03E80177, 0x10040000,
  0x03E801F4, 0x1FA40000, 0x09C40271
};
ulong Pl_w0f_1[7] = {
  0x00080808, 0x00C80000, 0x03E80177, 0x10680000,
  0x03E801F4, 0x20080000, 0x1D4C0271
};
ulong Pl_w0f_2[7] = {
  0x00102040, 0x00640000, 0x03E80177, 0x10040000,
  0x03E801F4, 0x20080000, 0x09C40271
};
ulong Pl_w0f_s[2] = {
  0x0001FF02, 0xFEFF0000
};
ulong Pl_w12[7] = {
  0x00040201, 0x00640000, 0x03E801F4, 0x10040000,
  0x03E80271, 0x1FA40000, 0x09C40271
};
ulong Pl_w12_1[7] = {
  0x00080410, 0x00C80000, 0x1D4C01F4, 0x00C80000,
  0x1D4C01F4, 0x00C80000, 0x1D4C01F4
};
ulong Pl_w12_2[7] = {
  0x00102040, 0x00640000, 0x03E80177, 0x10040000,
  0x03E801F4, 0x20080000, 0x09C40271
};
ulong Pl_w12_s[2] = {
  0x0002FF01, 0xFEFF0000
};
ATTACK_WEAPON_TBL Pl_weapon_tbl[18][3] = {
  {
    {(void *)&Pl_w012, (void *)&Pl_w01_s2},
    {(void *)&Pl_w011, (void *)&Pl_w01_s1},
    {(void *)&Pl_w010, (void *)&Pl_w01_s0}
  },
  {{(void *)&Pl_w02, (void *)&Pl_w02_s}, {(void *)&Pl_w02_1, (void *)&Pl_w02_s},
   {(void *)&Pl_w02_2, (void *)&Pl_w02_s}},
  {{(void *)&Pl_w02, (void *)&Pl_w02_s}, {(void *)&Pl_w02_1, (void *)&Pl_w02_s},
   {(void *)&Pl_w02_2, (void *)&Pl_w02_s}},
  {{(void *)&Pl_w02, (void *)&Pl_w02_s}, {(void *)&Pl_w02_1, (void *)&Pl_w02_s},
   {(void *)&Pl_w02_2, (void *)&Pl_w02_s}},
  {{(void *)&Pl_w05, (void *)&Pl_w05_s}, {(void *)&Pl_w05_1, (void *)&Pl_w05_s},
   {(void *)&Pl_w05_2, (void *)&Pl_w05_s}},
  {{(void *)&Pl_w06, (void *)&Pl_w06_s}, {(void *)&Pl_w06_1, (void *)&Pl_w06_s},
   {(void *)&Pl_w06_2, (void *)&Pl_w06_s}},
  {{(void *)&Pl_w07, (void *)&Pl_w07_s}, {(void *)&Pl_w07_1, (void *)&Pl_w07_s},
   {(void *)&Pl_w07_2, (void *)&Pl_w07_s}},
  {{(void *)&Pl_w08, (void *)&Pl_w08_s}, {(void *)&Pl_w08_1, (void *)&Pl_w08_s},
   {(void *)&Pl_w08_2, (void *)&Pl_w08_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}},
  {{(void *)&Pl_w02, (void *)&Pl_w02_s}, {(void *)&Pl_w02_1, (void *)&Pl_w02_s},
   {(void *)&Pl_w02_2, (void *)&Pl_w02_s}},
  {{(void *)&Pl_w0e, (void *)&Pl_w0e_s}, {(void *)&Pl_w0e_1, (void *)&Pl_w0e_s},
   {(void *)&Pl_w0e_2, (void *)&Pl_w0e_s}},
  {{(void *)&Pl_w0f, (void *)&Pl_w0f_s}, {(void *)&Pl_w0f_1, (void *)&Pl_w0f_s},
   {(void *)&Pl_w0f_2, (void *)&Pl_w0f_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}},
  {{(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}, {(void *)&Pl_w00, (void *)&Pl_w00_s}}
,
  {{(void *)&Pl_w12, (void *)&Pl_w12_s}, {(void *)&Pl_w12_1, (void *)&Pl_w12_s}, {(void *)&Pl_w12_2, (void *)&Pl_w12_s}}
};
ATTACK_WEAPON_EM *pEnemy_damage_tbl[48] = {
  Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl,
  Em10_damage_tbl, Em15_damage_tbl, Em15_damage_tbl, Em15_damage_tbl,
  Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl,
  Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl,
  Em20_damage_tbl, Em21_damage_tbl, Em22_damage_tbl, Em23_damage_tbl,
  Em24_damage_tbl, Em25_damage_tbl, Em25_damage_tbl, Em27_damage_tbl,
  Em28_damage_tbl, Em29_damage_tbl, Em2a_damage_tbl, Em2b_damage_tbl,
  Em10_damage_tbl, Em2d_damage_tbl, Em2e_damage_tbl, Em2e_damage_tbl,
  Em30_damage_tbl, Em31_damage_tbl, Em30_damage_tbl, Em33_damage_tbl,
  Em34_damage_tbl0, Em30_damage_tbl, Em36_damage_tbl, Em10_damage_tbl,
  Em10_damage_tbl, Em2e_damage_tbl, Em3a_damage_tbl, Em3b_damage_tbl,
  Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl, Em10_damage_tbl
};
BOW_HIT_PARTS Pl_bow_hit_parts[48] = {
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {1, 100, 2, 50, 6, 50, 14, 50}, {0, 100, 0, 50, 0, 50, 0, 50}, {0, 100, 2, 50, 1, 50, 8, 50},
  {7, 100, 1, 50, 2, 50, 8, 50},
  {0, 100, 2, 50, 1, 50, 8, 50}, {0, 100, 1, 50, 2, 50, 19, 50}, {0, 100, 0, 50, 0, 50, 0, 50},
  {0, 100, 0, 50, 0, 50, 0, 50},
  {4, 100, 9, 50, 5, 50, 16, 50}, {0, 100, 3, 50, 1, 50, 2, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {10, 100, 15, 50, 21, 50, 2, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {2, 100, 4, 50, 3, 50, 14, 50}, {2, 100, 4, 50, 3, 50, 16, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {2, 100, 12, 50, 17, 50, 27, 50},
  {26, 100, 9, 50, 6, 50, 17, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {1, 100, 4, 50, 5, 50, 6, 50},
  {0, 100, 1, 50, 2, 50, 3, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {11, 100, 15, 50, 21, 50, 6, 50}, {0, 100, 1, 50, 3, 50, 6, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50}, {0, 100, 3, 50, 6, 50, 8, 50},
  {0, 100, 3, 50, 6, 50, 8, 50},
};
ulong Plw_no_0[19] = {
  0x000016D0, 0x000016D3, 0x000016D6, 0x000016F9,
  0x000016D9, 0x000016DC, 0x000016DF, 0x000016E2,
  0x000016E5, 0x000016FC, 0x000016FF, 0x00001702,
  0x00001705, 0x00001708, 0x0000170B, 0x000016E9,
  0x000016EC, 0x000016EF, 0x000016F2
};
ulong Plw_no_1[19] = {
  0x000016F3, 0x000016F6, 0x000016D6, 0x000016F9,
  0x000016D9, 0x000016DC, 0x000016DF, 0x000016E2,
  0x000016E5, 0x000016FC, 0x000016FF, 0x00001702,
  0x00001705, 0x00001708, 0x0000170B, 0x0000170E,
  0x000016EC, 0x00001711, 0x00001714
};
ulong Plw_no_14[19] = {
  0x0000171F, 0x000016D3, 0x000016D6, 0x00001720,
  0x000016D9, 0x000016DC, 0x000016DF, 0x000016E2,
  0x000016E5, 0x000016FC, 0x000016FF, 0x00001702,
  0x00001705, 0x00001720, 0x0000170B, 0x000016E9,
  0x000016EC, 0x000016EF, 0x000016F2
};
ulong Plw_no_15[19] = {
  0x00001721, 0x000016D3, 0x000016D6, 0x000016F9,
  0x000016D9, 0x000016DC, 0x000016DF, 0x000016E2,
  0x000016E5, 0x000016FC, 0x000016FF, 0x00001702,
  0x00001705, 0x00001708, 0x0000170B, 0x000016E9,
  0x000016EC, 0x000016EF, 0x000016F2
};
ulong Plw_tmd_no_0[19] = {
  0x0000044B, 0x0000044E, 0x00000452, 0x00000485,
  0x00000456, 0x0000045A, 0x0000045E, 0x00000462,
  0x00000466, 0x00000489, 0x000004AA, 0x0000048D,
  0x00000491, 0x00000496, 0x0000049A, 0x0000046A,
  0x0000046E, 0x00000472, 0x00000476
};
ulong Plw_tmd_no_1[19] = {
  0x0000047E, 0x00000481, 0x00000452, 0x00000485,
  0x00000456, 0x0000045A, 0x0000045E, 0x00000462,
  0x00000466, 0x00000489, 0x000004AA, 0x0000048D,
  0x00000491, 0x00000496, 0x0000049A, 0x0000049E,
  0x0000046E, 0x000004A2, 0x000004A6
};
ulong Plw_tmd_no_14[19] = {
  0x000004D0, 0x0000044E, 0x00000452, 0x000004D3,
  0x00000456, 0x0000045A, 0x0000045E, 0x00000462,
  0x00000466, 0x00000489, 0x000004AA, 0x0000048D,
  0x00000491, 0x000004D3, 0x0000049A, 0x0000046A,
  0x0000046E, 0x00000472, 0x00000476
};
ulong Plw_tmd_no_15[19] = {
  0x000004D7, 0x0000044E, 0x00000452, 0x00000485,
  0x00000456, 0x0000045A, 0x0000045E, 0x00000462,
  0x00000466, 0x00000489, 0x000004AA, 0x0000048D,
  0x00000491, 0x00000496, 0x0000049A, 0x0000046A,
  0x0000046E, 0x00000472, 0x00000476
};
ulong Plw_seq_no_0[19] = {
  0x00001675, 0x000016D1, 0x000016D4, 0x000016F7,
  0x000016D7, 0x000016DA, 0x000016DD, 0x000016E0,
  0x000016E3, 0x000016FA, 0x000016FD, 0x00001700,
  0x00001703, 0x00001706, 0x00001709, 0x000016E7,
  0x000016EA, 0x000016ED, 0x000016F0
};
ulong Plw_seq_no_10[19] = {
  0x00001675, 0x000016D1, 0x00001715, 0x000016F7,
  0x000016D7, 0x000016DA, 0x000016DD, 0x000016E0,
  0x000016E3, 0x000016FA, 0x000016FD, 0x00001700,
  0x00001703, 0x00001706, 0x00001709, 0x000016E7,
  0x000016EA, 0x000016ED, 0x000016F0
};
ulong Plw_seq_no_1[19] = {
  0x00001693, 0x000016F4, 0x000016D4, 0x000016F7,
  0x000016D7, 0x000016DA, 0x000016DD, 0x000016E0,
  0x000016E3, 0x000016FA, 0x000016FD, 0x00001700,
  0x00001703, 0x00001706, 0x00001709, 0x0000170C,
  0x00001E64, 0x0000170F, 0x00001712
};
ulong Plw_seq_no_14[19] = {
  0x0000166E, 0x000016F4, 0x000016D4, 0x0000166E,
  0x000016D7, 0x000016DA, 0x000016DD, 0x000016E0,
  0x000016E3, 0x000016FA, 0x000016FD, 0x00001700,
  0x00001703, 0x00001706, 0x00001709, 0x0000170C,
  0x00001E64, 0x0000170F, 0x00001712
};
ulong Plw_seq_no_15[19] = {
  0x0000167A, 0x000016F4, 0x000016D4, 0x000016F7,
  0x000016D7, 0x000016DA, 0x000016DD, 0x000016E0,
  0x000016E3, 0x000016FA, 0x000016FD, 0x00001700,
  0x00001703, 0x00001706, 0x00001709, 0x0000170C,
  0x00001E64, 0x0000170F, 0x00001712
};
ulong Plw_kan_no_0[19] = {
  0x00001676, 0x000016D2, 0x000016D5, 0x000016F8,
  0x000016D8, 0x000016DB, 0x000016DE, 0x000016E1,
  0x000016E4, 0x000016FB, 0x000016FE, 0x00001701,
  0x00001704, 0x00001707, 0x0000170A, 0x000016E8,
  0x000016EB, 0x000016EE, 0x000016F1
};
ulong Plw_kan_no_10[19] = {
  0x00001676, 0x000016D2, 0x00001716, 0x000016F8,
  0x000016D8, 0x000016DB, 0x000016DE, 0x000016E1,
  0x000016E4, 0x000016FB, 0x000016FE, 0x00001701,
  0x00001704, 0x00001707, 0x0000170A, 0x000016E8,
  0x000016EB, 0x000016EE, 0x000016F1
};
ulong Plw_kan_no_1[19] = {
  0x00001694, 0x000016F5, 0x000016D5, 0x000016F8,
  0x000016D8, 0x000016DB, 0x000016DE, 0x000016E1,
  0x000016E4, 0x000016FB, 0x000016FE, 0x00001701,
  0x00001704, 0x00001707, 0x0000170A, 0x0000170D,
  0x00001E65, 0x00001710, 0x00001713
};
ulong Plw_kan_no_14[19] = {
  0x0000166F, 0x000016F5, 0x000016D5, 0x0000166F,
  0x000016D8, 0x000016DB, 0x000016DE, 0x000016E1,
  0x000016E4, 0x000016FB, 0x000016FE, 0x00001701,
  0x00001704, 0x00001707, 0x0000170A, 0x0000170D,
  0x00001E65, 0x00001710, 0x00001713
};
ulong Plw_kan_no_15[19] = {
  0x0000167B, 0x000016F5, 0x000016D5, 0x000016F8,
  0x000016D8, 0x000016DB, 0x000016DE, 0x000016E1,
  0x000016E4, 0x000016FB, 0x000016FE, 0x00001701,
  0x00001704, 0x00001707, 0x0000170A, 0x0000170D,
  0x00001E65, 0x00001710, 0x00001713
};
long *Plw_no[16] = {
  (void *)&Plw_no_0, (void *)&Plw_no_1, (void *)&Plw_no_0, (void *)&Plw_no_1, (void *)&Plw_no_0, (void *)&Plw_no_1,
  (void *)&Plw_no_0, (void *)&Plw_no_1, (void *)&Plw_no_0, (void *)&Plw_no_1, (void *)&Plw_no_0, (void *)&Plw_no_1,
  (void *)&Plw_no_0, (void *)&Plw_no_0, (void *)&Plw_no_14, (void *)&Plw_no_15
};
long *Plw_tmd_no[16] = {
  (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_1, (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_1, (void *)&Plw_tmd_no_0,
  (void *)&Plw_tmd_no_1, (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_1, (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_1,
  (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_1, (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_0, (void *)&Plw_tmd_no_14,
  (void *)&Plw_tmd_no_15
};
long *Plw_seq_no[16] = {
  (void *)&Plw_seq_no_0, (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_0, (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_0,
  (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_0, (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_0, (void *)&Plw_seq_no_1,
  (void *)&Plw_seq_no_10, (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_0, (void *)&Plw_seq_no_1, (void *)&Plw_seq_no_14,
  (void *)&Plw_seq_no_15
};
long *Plw_kan_no[16] = {
  (void *)&Plw_kan_no_0, (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_0, (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_0,
  (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_0, (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_0, (void *)&Plw_kan_no_1,
  (void *)&Plw_kan_no_10, (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_0, (void *)&Plw_kan_no_1, (void *)&Plw_kan_no_14,
  (void *)&Plw_kan_no_15
};
void (*Pl_weapon_init[20])(ENEMY_WORK *pEm) = {
  Non_init, Non_init, Plw02_init, Plw02_init, Plw02_init, Plw02_init, Plw02_init, Non_init, Non_init, Plw09_init,
  Plw09_init, Plw09_init, Plw0c_init, Non_init, Non_init, Plw0f_init, Plw0f_init, Non_init, Plw12_init, Non_init
};
ulong Pl_emd_overflow = 0;
uchar Pl_weapon_kyan[19][3] = {
  {133, 133, 50},
  {133, 135, 8},
  {133, 135, 8},
  {133, 135, 15},
  {133, 135, 30},
  {133, 135, 50},
  {7, 10, 30},
  {136, 10, 40},
  {138, 140, 26},
  {138, 140, 26},
  {138, 140, 26},
  {134, 135, 10},
  {133, 134, 5},
  {158, 158, 30},
  {135, 136, 0},
  {135, 136, 0},
  {158, 158, 90},
  {90, 90, 90},
  {158, 158, 90}
};
uchar W_at_ck[3][9] = {{4, 2, 1, 2, 1, 4, 1, 2, 4}, {4, 2, 0, 2, 0, 0, 1, 2, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}};
short Ghand_len[17][4] = {
  {-200, 0x12C, 0, 0},
  {-200, 0x12C, -0x97B, -0x848},
  {-200, 0x12C, -0x97B, -0x848},
  {-200, 0x12C, -0x97B, -0x848},
  {-200, 0x12C, -0x97B, 0},
  {-200, 0x12C, -0x97B, 0},
  {-0x1F4, 150, -0x715, 0},
  {-0x1F4, 200, -0x715, 0},
  {-200, 0x12C, 0, 0},
  {-200, 0x12C, 0, 0},
  {-200, 0x12C, 0, 0},
  {-200, 0x12C, 0, 0},
  {-0x190, 30, 0, -0x762},
  {-0x258, 0x258, -0x766, -0x711},
  {-0x190, 200, -0x766, -0x711},
  {-200, 0x12C, 0, 0},
  {-200, 0x12C, 0, 0}
};
char Mw_ck[16] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1};
uchar Pl_wep_mag_type[21] = {0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 4, 0, 0, 0, 0, 0};
PL_MAG_TBL Pl_mag[4] = {{16, 0, 30, 2, 0x400}, {16, 0, 30, 2, 0x400}, {17, -50, 50, 0, 0x400}, {16, 0, 30, 2, 0x400}};
ushort G_rot_data_z[20] = {0, 67, 134, 201, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C, 0x10C,
                           201, 134, 67, 0, 0x8000};
