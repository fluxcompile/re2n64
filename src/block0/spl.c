#include "common/common.h"
#include "block0/spl.h"

void Tex_tbl_set(ENEMY_WORK *pEm, PARTS_W *pP, long n);

extern void (*Spl_in[])(ENEMY_WORK *pEm);

extern long Tex_blend;

void Mirror_draw(ENEMY_WORK *pEm);

uchar *Mirror_Jh_init(ENEMY_WORK *pEm, uchar *b);

extern void (*Spl_dm[])();

extern void (*Spl_die[])();

extern void (*Spl_dead[])();

void Spl(ENEMY_WORK *pEm);

void Spl_chenge04(ENEMY_WORK *pEm);

void Spl_chenge06(ENEMY_WORK *pEm);

void Spl_chenge07(ENEMY_WORK *pEm);

void Spl_chenge02(ENEMY_WORK *pEm);

void Spl_chenge00(ENEMY_WORK *pEm);

extern void (*Spl_sp[][8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_chenge09(ENEMY_WORK *pEm);

void Spl_chenge10(ENEMY_WORK *pEm);

void Spl_Root_ck_sys(ENEMY_WORK *pEm);

extern void (*Spl_routine_0[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Spl_mv[])(ENEMY_WORK *pEm);

void Spl_chenge08(ENEMY_WORK *pEm);

void Spl_chenge05(ENEMY_WORK *pEm);

static const char Str_TM_RT_800B9A80[] = "TM_RT: Warning: %x vs %x\n";

void Spl_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_Sp_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_dead00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_in00(ENEMY_WORK *pEm);
void Spl_in40(ENEMY_WORK *pEm);
void Spl_in41(ENEMY_WORK *pEm);
void Spl_in42(ENEMY_WORK *pEm);
void Spl_in44(ENEMY_WORK *pEm);
void Spl_in45(ENEMY_WORK *pEm);
void Spl_in47(ENEMY_WORK *pEm);
void Spl_in48(ENEMY_WORK *pEm);
void Spl_in4a(ENEMY_WORK *pEm);
void Spl_in50(ENEMY_WORK *pEm);
void Spl_in51(ENEMY_WORK *pEm);
void Spl_mv00(ENEMY_WORK *pEm);
void Spl_mv40(ENEMY_WORK *pEm);
void Spl_mv41(ENEMY_WORK *pEm);
void Spl_mv42(ENEMY_WORK *pEm);
void Spl_mv44(ENEMY_WORK *pEm);
void Spl_mv45(ENEMY_WORK *pEm);
void Spl_mv47(ENEMY_WORK *pEm);
void Spl_mv48(ENEMY_WORK *pEm);
void Spl_mv49(ENEMY_WORK *pEm);
void Spl_mv4a(ENEMY_WORK *pEm);
void Spl_mv4b(ENEMY_WORK *pEm);
void Spl_mv50(ENEMY_WORK *pEm);
void Spl_mv51(ENEMY_WORK *pEm);
void Spl_sp40_00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_sp44_00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Spl_in5a(ENEMY_WORK *pEm);

void Spl_Auto();
void Spl_die00();
void Spl_dm00();
void Spl_dm01();
uchar Em4a_zobiparts_tbl_8011A860[8][2] = {{8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0}};
void (*Spl_routine_0[9])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Spl_Init, Spl_Auto, Spl_Damage, Spl_Die,
                                                                   Spl_Scenario, 0, 0, Spl_Dead, Spl_Sp_Move};
void (*Spl_mv[28])(ENEMY_WORK *pEm) = {
  Spl_mv40, Spl_mv41, Spl_mv42, Spl_mv41, Spl_mv44, Spl_mv45, Spl_mv44, Spl_mv47, Spl_mv48, Spl_mv49, Spl_mv4a,
  Spl_mv4b, Spl_mv00, Spl_mv00, Spl_mv00, Spl_mv45, Spl_mv50, Spl_mv51, Spl_mv50, Spl_mv51, Spl_mv50, Spl_mv51,
  Spl_mv50, Spl_mv51, Spl_mv50, Spl_mv51, Spl_mv50, Spl_mv51
};
void (*Spl_in[28])(ENEMY_WORK *pEm) = {
  Spl_in40, Spl_in41, Spl_in42, Spl_in41, Spl_in44, Spl_in45, Spl_in44, Spl_in47, Spl_in48, Spl_in47, Spl_in4a,
  Spl_in4b, Spl_in00, Spl_in00, Spl_in00, Spl_in45, Spl_in50, Spl_in51, Spl_in50, Spl_in51, Spl_in50, Spl_in51,
  Spl_in50, Spl_in51, Spl_in50, Spl_in51, Spl_in5a, Spl_in51
};
void (*Spl_dm[4])() = {Spl_dm00, Spl_dm00, Spl_dm01, Spl_dm01};
void (*Spl_die[1])() = {Spl_die00};
void (*Spl_dead[86])() = {
  Spl_dead00, 0, (void *)0x14104630, (void *)0x14104630, (void *)0x3C303230, (void *)0x3C304130, (void *)0x3C304130,
  (void *)0x1E100000, 0, (void *)0x00003230, (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304630,
  (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304B30, (void *)0x46303230,
  (void *)0x19103730, (void *)0x19103730, (void *)0x37302330, (void *)0x37303730, (void *)0x37303730,
  (void *)0x19100000, 0, (void *)0x00002330, (void *)0x46304130, (void *)0x46304130, (void *)0x46304130,
  (void *)0x46304130, (void *)0x46304130, (void *)0x46304130, (void *)0x46304630, (void *)0x37302330,
  (void *)0x00200058, (void *)0x00200058, (void *)0x00580050, (void *)0x00580058, (void *)0x00580058,
  (void *)0x00200000, 0, (void *)0x00000050, (void *)0x00600060, (void *)0x00600060, (void *)0x00600060,
  (void *)0x00600060, (void *)0x00600060, (void *)0x00600060, (void *)0x00600060, (void *)0x00580050,
  (void *)0x0A082D30, (void *)0x0A082D30, (void *)0x28301E28, (void *)0x28302828, (void *)0x28282828,
  (void *)0x0A080000, 0, (void *)0x00001E28, (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302D30,
  (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302830, (void *)0x2D301E28,
  (void *)0x1E1EDC48, (void *)0x1E1EDC48, (void *)0xBE487840, (void *)0xBE48AA48, (void *)0xA03CAA48,
  (void *)0x1E1E0000, 0, (void *)0x00007840, (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848D248,
  (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848C848, (void *)0xDC487840,
  (void *)0x08110C12, (void *)0x0D0F0E13, (void *)0x09140A15, (void *)0x0B160000
};
void (*Spl_sp[34][8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {
  {Spl_sp40_00, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {Spl_sp44_00, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {Spl_sp44_00, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {
    (void *)0x14104630, (void *)0x14104630, (void *)0x3C303230, (void *)0x3C304130, (void *)0x3C304130,
    (void *)0x1E100000, 0, (void *)0x00003230
  },
  {
    (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304630, (void *)0x4B304630,
    (void *)0x4B304630, (void *)0x4B304B30, (void *)0x46303230
  },
  {
    (void *)0x19103730, (void *)0x19103730, (void *)0x37302330, (void *)0x37303730, (void *)0x37303730,
    (void *)0x19100000, 0, (void *)0x00002330
  },
  {
    (void *)0x46304130, (void *)0x46304130, (void *)0x46304130, (void *)0x46304130, (void *)0x46304130,
    (void *)0x46304130, (void *)0x46304630, (void *)0x37302330
  },
  {
    (void *)0x00200058, (void *)0x00200058, (void *)0x00580050, (void *)0x00580058, (void *)0x00580058,
    (void *)0x00200000, 0, (void *)0x00000050
  },
  {
    (void *)0x00600060, (void *)0x00600060, (void *)0x00600060, (void *)0x00600060, (void *)0x00600060,
    (void *)0x00600060, (void *)0x00600060, (void *)0x00580050
  },
  {
    (void *)0x0A082D30, (void *)0x0A082D30, (void *)0x28301E28, (void *)0x28302828, (void *)0x28282828,
    (void *)0x0A080000, 0, (void *)0x00001E28
  },
  {
    (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302D30, (void *)0x28302D30,
    (void *)0x28302D30, (void *)0x28302830, (void *)0x2D301E28
  },
  {
    (void *)0x1E1EDC48, (void *)0x1E1EDC48, (void *)0xBE487840, (void *)0xBE48AA48, (void *)0xA03CAA48,
    (void *)0x1E1E0000, 0, (void *)0x00007840
  },
  {
    (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848D248, (void *)0xC848D248,
    (void *)0xC848D248, (void *)0xC848C848, (void *)0xDC487840
  }
};
ulong D_8011AF20[4] = {
  0x08110C12, 0x0D0F0E13, 0x09140A15, 0x0B160000
};

void Spl(ENEMY_WORK *pEm) {
  VECTOR Tv0;
  SVECTOR Sv0;

  Spl_Root_ck_sys(pEm);
  if ((pEm == G.pEnemy[1] ? G.Stop_flg & STOP_PARTNER : G.Stop_flg & STOP_ENEMY)) {
    return;
  }
  (*Spl_routine_0[pEm->Routine_0])(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
  Rot_neck(pEm, pEm->Cdir_y);
  (*Spl_mv[pEm->Id - 64])(pEm);
  Oba_ck_em(pEm);
  if (pEm->Id == SPL_SHERRY || pEm->Id == SPL_SHERRY2) {
    Sca_ck_em(pEm, 0x800);
  } else {
    Sca_ck_em(pEm, 0x1000);
  }
}

void Spl_mv40(ENEMY_WORK *pEm) {
  PARTS_W *pO;

  pO = pEm->pSin_parts_ptr;
  *(MATRIX *)pO[16].M = *(MATRIX *)pO->M;
}

void Spl_mv42(ENEMY_WORK *pEm) {
  Spl_chenge04(pEm);
}

void Spl_mv41(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pD;

  if (pEm->Type & 0x800) {
    pEm->Type &= ~0x800;
    pP = pEm->pSin_parts_ptr;
    pS = &pP[15];
    pD = &pP[11];
    pD->pTex = pS->pTex;
    pD->pHandle = pS->pHandle;
    pD->pVtx = pS->pVtx;
    pD->pTmd = pS->pTmd;
    pD->Tex_w = pS->Tex_w;
    pD->Tex_h = pS->Tex_h;
    pD->Poly_rgba = pS->Poly_rgba;
    pD->pModel = pS->pModel;
    pP[11].Be_flg = 1;
    pP[15].Be_flg = 0;
  }
  Spl_chenge09(pEm);
  Spl_chenge10(pEm);
}

void Spl_mv44(ENEMY_WORK *pEm) {
  PARTS_W *pO;

  pO = pEm->pSin_parts_ptr;
  *(MATRIX *)pO[15].M = *(MATRIX *)pO->M;
  Spl_chenge05(pEm);
}

void Spl_mv45(ENEMY_WORK *pEm) {
  if (Flg_ck(G.Common_flg, COM_SHERRY_PENDANT)) {
    Op_PartsSort06(pEm);
  }
}

void Spl_mv47(ENEMY_WORK *pEm) {
  Spl_chenge06(pEm);
}

void Spl_mv49(ENEMY_WORK *pEm) {
  Spl_chenge07(pEm);
}

void Spl_mv48(ENEMY_WORK *pEm) {
  Spl_chenge02(pEm);
}

void Spl_mv4a(ENEMY_WORK *pEm) {
  Spl_chenge00(pEm);
}

void Spl_mv4b(ENEMY_WORK *pEm) {
}

void Spl_mv50(ENEMY_WORK *pEm) {
  if (!Flg_ck(G.Zapping_flg, ZAP_LEON_COSTUME1) && !Flg_ck(G.Zapping_flg, ZAP_LEON_COSTUME2) && (pEm->Type & 0x100)) {
    pEm->Type &= ~0x100;
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
  }
}

void Spl_mv51(ENEMY_WORK *pEm) {
  Op_PartsSort05(pEm);
}

void Spl_mv00(ENEMY_WORK *pEm) {
}

void Spl_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  ushort Sub_waist_pos[] = {4219, 4178, 4219, 4178, 4506, 4096, 4506, 4096, 4342, 4096, 3927, 4096,
                            0, 0, 0, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096,
                            4096, 4096, 4096};
  ushort Sub_at_size[2][28] = {
      {85, 75, 85, 75, 86, 45, 86, 75, 85, 75, 85, 75, 0, 75,
       0, 45, 85, 75, 85, 75, 85, 75, 85, 75, 85, 75, 85, 75},
      {500, 350, 500, 350, 86, 250, 86, 350, 450, 350, 450, 350, 0, 0,
       0, 250, 450, 350, 450, 350, 450, 350, 450, 350, 450, 350, 450, 350}};
  short Sub_kage_size[2][28] = {
      {500, 420, 500, 420, 500, 370, 500, 420, 500, 420, 500, 420, 500, 500,
       500, 370, 500, 420, 500, 420, 500, 420, 500, 420, 500, 420, 500, 420},
      {600, 520, 600, 520, 600, 460, 600, 520, 600, 520, 600, 520, 600, 600,
       600, 460, 600, 520, 600, 520, 600, 520, 600, 520, 600, 520, 600, 520}};
  PARTS_W *pP;

  SET_ROUTINE(pEm, RT_MOVE, AIDA_MV_IDLE, 0, 0);
  pEm->Parts0_pos_y = Sub_waist_pos[pEm->Id - 0x40];
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Spl_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->pEnemy_ptr = pEm;
  pEm->pEnemy_neck = &pEm->Be_flg;
  SET_MOTION(pEm, SPL_MOT_BACK_WALK, 0, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
  if (pEm->Id != SPL_MAYOR_DAUGHTER) {
    pP = &pEm->pSin_parts_ptr[8];
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    NECK_FP(pP)->Add_dir_y = 96;
    NECK_FP(pP)->Add_dir_z = 96;
    NECK_FP(pP)->L_rot_y = 512;
    NECK_FP(pP)->N_rot_y = 0;
    NECK_FP(pP)->N_rot_z = 0;
    NECK_FP(pP)->L_rot_z = 312;
    pEm->Neck_flg |= (NECK_FORWARD | NECK_SCE);
  }
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -Sub_at_size[0][pEm->Id - 0x40] * 18;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = Sub_at_size[1][pEm->Id - 0x40];
  pEm->Atd[0].At_h = Sub_at_size[0][pEm->Id - 0x40] * 18;
  pEm->Atd[0].At_d = Sub_at_size[1][pEm->Id - 0x40];
  pEm->Atd[0].W = Sub_at_size[1][pEm->Id - 0x40];
  pEm->Atd[0].D = Sub_at_size[1][pEm->Id - 0x40];
  Kage_work_set((ulong *)&pEm->pKage_work, 0, Sub_kage_size[0][pEm->Id - 0x40] | Sub_kage_size[1][pEm->Id - 0x40] << 16,
                0,
                (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  pEm->Type |= TYPE_DIRECT;
  if (pEm->Type & TYPE_PARTNER) {
    G.Status_flg |= STAT_SUB_PLAYER;
    pEm->Type &= ~TYPE_DIRECT;
  } else {
    pEm->Type |= TYPE_SCE;
    pEm->Life = -1;
    pEm->Max_life = -1;
    if (pEm->Id == SPL_ADA || pEm->Id == SPL_ADA2 || pEm->Id == SPL_SHERRY || pEm->Id == SPL_SHERRY2) {
      G.Status_flg &= ~STAT_SUB_PLAYER;
    }
  }
  if (pEm->Type & TYPE_SCE) {
    pEm->Routine_0 = RT_SCE;
    pEm->Routine_1 = SPL_SCE_IDLE;
  }
  (*Spl_in[pEm->Id - 0x40])(pEm);
}

void Spl_in40(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pB;

  pEm->pSin_parts_ptr[15].Be_flg = 0;
  if (pEm->Type & 0x800) {
    pB = pEm->pSin_parts_ptr;
    pS = &pB[15];
    pP_ptr = &pB[11];
    pP_ptr->pTex = pS->pTex;
    pP_ptr->pHandle = pS->pHandle;
    pP_ptr->pVtx = pS->pVtx;
    pP_ptr->pTmd = pS->pTmd;
    pP_ptr->Tex_w = pS->Tex_w;
    pP_ptr->Tex_h = pS->Tex_h;
    pP_ptr->Poly_rgba = pS->Poly_rgba;
    pP_ptr->pModel = pS->pModel;
    pB[15].Be_flg = 0;
    pB[11].Be_flg = 1;
  }
  pP = pEm->pSin_parts_ptr;
  pP_ptr = &pP[16];
  pP_ptr->Be_flg = 0;
  pP_ptr->pSuper = pP->pSuper;
  pP_ptr->pOya_parts = pP->pOya_parts;
  pP_ptr->Pos_x = pP->Pos_x;
  pP_ptr->Pos_y = pP->Pos_y;
  pP_ptr->Pos_z = pP->Pos_z;
  pP_ptr->Cdir_x = 0;
  pP_ptr->Cdir_y = 0;
  pP_ptr->Cdir_z = 0;
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[10], 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[13], 0);
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[16];
  pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  if (pEm->Type & 0x200) {
    if (G.Option_flg & OPT_VIOLENCE_HIGH) {
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[16];
      pP_ptr->Be_flg |= PARTS_ON;
      pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
    }
    Spl_chenge08(pEm);
  }
}

void Spl_in42(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pD;

  pEm->pSin_parts_ptr[15].Be_flg = 0;
  if (pEm->Type & 0x800) {
    pP = pEm->pSin_parts_ptr;
    pS = &pP[15];
    pD = &pP[11];
    pD->pTex = pS->pTex;
    pD->pHandle = pS->pHandle;
    pD->pVtx = pS->pVtx;
    pD->pTmd = pS->pTmd;
    pD->Tex_w = pS->Tex_w;
    pD->Tex_h = pS->Tex_h;
    pD->Poly_rgba = pS->Poly_rgba;
    pD->pModel = pS->pModel;
    pP[15].Be_flg = 0;
    pP[11].Be_flg = 1;
  }
}

void Spl_in41(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pD;

  if (pEm->Type & TYPE_PARTNER) {
    pEm->Type |= 0x800;
  }
  pEm->pSin_parts_ptr[15].Be_flg = 0;
  if (pEm->Type & 0x800) {
    pEm->Type &= ~0x800;
    pS = pEm->pSin_parts_ptr;
    pP = &pS[15];
    pD = &pS[11];
    pD->pTex = pP->pTex;
    pD->pHandle = pP->pHandle;
    pD->pVtx = pP->pVtx;
    pD->pTmd = pP->pTmd;
    pD->Tex_w = pP->Tex_w;
    pD->Tex_h = pP->Tex_h;
    pD->Poly_rgba = pP->Poly_rgba;
    pD->pModel = pP->pModel;
    pS[11].Be_flg = 1;
    pS[15].Be_flg = 0;
  }
  pD = &pEm->pSin_parts_ptr[16];
  pP = pEm->pSin_parts_ptr;
  pD->Be_flg = 0;
  pD->pSuper = &pP->Workm;
  pD->Pos_x = 0x42;
  pD->pOya_parts = &pP->Be_flg;
  pD->Pos_y = -0x28e;
  pD->Pos_z = 0;
  pD->Cdir_x = 0;
  pD->Cdir_y = 0;
  pD->Cdir_z = 0;
  KAMI_FP(pD)->Swing_z = 0;
  KAMI_FP(pD)->Swing_x = 0;
  if (Flg_ck(G.Scenario_flg, SCN_ADA_PENDANT)) {
    pD->Be_flg = 1;
  }
  pEm->pSin_parts_ptr->Be_flg |= PARTS_HIDE;
  pEm->pTbefore_func = Aida_before;
  pEm->pTafter_func = Aida_after;
  if (!(pEm->Type & SPL_TYPE_SET_UP)) {
    G.pFree_work = (uchar *)Aida_Jh_init(pEm, (ulong)G.pFree_work);
  }
  pEm->Type |= SPL_TYPE_SET_UP;
  if (G.Status_flg & STAT_SUB_PLAYER) {
    pEm->pEnemy_neck = &G.Player.Be_flg;
    pEm->Routine_0 = RT_MOVE;
    pEm->Neck_flg = 0;
    pEm->Routine_1 = AIDA_MV_IDLE;
    pEm->Life = G.Partner_life;
    pEm->Max_life = 200;
  }
  SPL_FP(pEm)->Move_flg = 0;
  SPL_FP(pEm)->Sake_timer = 0;
  SPL_FP(pEm)->Sake_dir = 0;
  SPL_FP(pEm)->Em_pos_flg = 0;
  SPL_FP(pEm)->Wait_timer = 0;
  pEm->D_life_u = 0;
}

void Spl_in44(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pP;

  pP = pEm->pSin_parts_ptr;
  pP_ptr = &pP[15];
  pP_ptr->Be_flg = 0;
  pP_ptr->pSuper = pP->pSuper;
  pP_ptr->pOya_parts = pP->pOya_parts;
  pP_ptr->Pos_x = pP->Pos_x;
  pP_ptr->Pos_y = pP->Pos_y;
  pP_ptr->Pos_z = pP->Pos_z;
  pP_ptr->Cdir_x = 0;
  pP_ptr->Cdir_y = 0;
  pP_ptr->Cdir_z = 0;
  RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
  Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 0);
  Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 0);
  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  pP_ptr = &pEm->pSin_parts_ptr[15];
  pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
  Sa_parts_allmv(pEm, pP_ptr);
  if (pEm->Type & 0x200) {
    if (G.Option_flg & OPT_VIOLENCE_HIGH) {
      pP_ptr = pEm->pSin_parts_ptr;
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
      pP_ptr = &pEm->pSin_parts_ptr[15];
      pP_ptr->Be_flg |= PARTS_ON;
      pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
    }
    pEm->Type |= 0x100;
  }
}

void Spl_in45(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *p15;

  if (G.Status_flg & STAT_SUB_PLAYER) {
    pEm->pEnemy_neck = &G.Player.Be_flg;
    pEm->Routine_0 = RT_MOVE;
    pEm->Neck_flg = 0;
    pEm->Routine_1 = AIDA_MV_IDLE;
    pEm->Life = G.Partner_life;
    pEm->Max_life = 200;
  }
  SPL_FP(pEm)->Move_flg = 0;
  SPL_FP(pEm)->Sake_timer = 0;
  SPL_FP(pEm)->Sake_dir = 0;
  SPL_FP(pEm)->Em_pos_flg = 0;
  SPL_FP(pEm)->Wait_timer = 0;
  pEm->D_life_u = 0;
  pP = pEm->pSin_parts_ptr;
  p15 = &pP[15];
  p15->Be_flg = 0;
  p15->pSuper = &pP->Workm;
  p15->Pos_x = 8;
  p15->pOya_parts = &pP->Be_flg;
  p15->Pos_y = -429;
  p15->Pos_z = 0;
  p15->Cdir_x = 0;
  p15->Cdir_y = 0;
  p15->Cdir_z = 0;
  RotMatrix((SVECTOR *)&p15->Cdir_x, (MATRIX *)p15->M);
  KAMI_FP(p15)->Swing_z = 0;
  KAMI_FP(p15)->Swing_x = 0;
  p15->Be_flg |= PARTS_DETACH;
  if (Flg_ck(G.Common_flg, COM_SHERRY_PENDANT)) {
    p15->Be_flg |= PARTS_ON;
  }
}

void Spl_in47(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pD;

  pEm->pSin_parts_ptr[15].Be_flg = 0;
  if (pEm->Type & 0x800) {
    pP = pEm->pSin_parts_ptr;
    pS = &pP[15];
    pD = &pP[11];
    pD->pTex = pS->pTex;
    pD->pHandle = pS->pHandle;
    pD->pVtx = pS->pVtx;
    pD->pTmd = pS->pTmd;
    pD->Tex_w = pS->Tex_w;
    pD->Tex_h = pS->Tex_h;
    pD->Poly_rgba = pS->Poly_rgba;
    pD->pModel = pS->pModel;
    pP[15].Be_flg = 0;
    pP[11].Be_flg = 1;
  }
}

void Spl_in48(ENEMY_WORK *pEm) {
}

void Spl_in4a(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pS;
  PARTS_W *pP;
  ulong i;

  Tex_blend = 0xff;
  pEm->pKage_work->Be_flg = 0;
  if (pEm->Type & 0x800) {
    pP = pEm->pSin_parts_ptr;
    pS = &pP[15];
    pP_ptr = &pP[11];
    pP_ptr->pTex = pS->pTex;
    pP_ptr->pHandle = pS->pHandle;
    pP_ptr->pVtx = pS->pVtx;
    pP_ptr->pTmd = pS->pTmd;
    pP_ptr->Tex_w = pS->Tex_w;
    pP_ptr->Tex_h = pS->Tex_h;
    pP_ptr->Poly_rgba = pS->Poly_rgba;
    pP_ptr->pModel = pS->pModel;
    pP[15].Be_flg = 0;
    pP[11].Be_flg = 1;
  }
  if (*(ulong *)&pEm->Water & 0x300) {
    Tex_blend = 0;
    pEm->Type &= ~0x300;
  } else {
    for (i = 7; i != 0; i--) {
      pP_ptr = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl_8011A860[i - 1][0]];
      Late_set((MODEL_WORK *)&pP_ptr->Attribute, 1);
      pP_ptr->Timer0 = 0;
      pP_ptr->Poly_rgb = 0;
      pP_ptr->Attribute |= 2;
    }
  }
}

void Spl_in4b(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  pP_ptr->Pos_y = 0;
  pEm->Neck_flg = NECK_OFF;

  pEm->Routine_0 = RT_SCE;
  pEm->Neck_no = 0;
  pEm->Routine_1 = SPL_SCE_NOP;
  pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
}

void Spl_in50(ENEMY_WORK *pEm) {
}

void Spl_in5a(ENEMY_WORK *pEm) {
  pEm->pSin_parts_ptr->Be_flg |= PARTS_HIDE;
  pEm->pTbefore_func = Mirror_draw;
  pEm->pTafter_func = Aida_after;
  if (!(pEm->Type & SPL_TYPE_SET_UP)) {
    G.pFree_work = Mirror_Jh_init(pEm, G.pFree_work);
  }
  SPL_FP(pEm)->Move_flg = 0;
  SPL_FP(pEm)->Sake_timer = 0;
  SPL_FP(pEm)->Sake_dir = 0;
  SPL_FP(pEm)->Em_pos_flg = 0;
  pEm->D_life_u = 0;
  pEm->Type |= SPL_TYPE_SET_UP;
}

void Spl_in51(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *p;

  pP = pEm->pSin_parts_ptr;
  p = &pP[15];
  p[0].Pos_x = -40;
  p[0].Pos_y = -368;
  p[0].Pos_z = 0;
  KAMI_FP(&p[0])->Swing_z = 0;
  KAMI_FP(&p[0])->Swing_x = 0;
  p[0].Cdir_y = 0;
  p[0].Be_flg |= (PARTS_DETACH | PARTS_ON);
  p[1].Pos_x = -48;
  p[1].Pos_y = -32;
  p[1].Pos_z = 0;
  KAMI_FP(&p[1])->Swing_z = 0;
  KAMI_FP(&p[1])->Swing_x = 0;
  p[1].Cdir_y = 0;
  p[1].Be_flg |= (PARTS_DETACH | PARTS_ON);
  p[2].Pos_x = -91;
  p[2].Pos_y = 97;
  p[2].Pos_z = 0;
  KAMI_FP(&p[2])->Swing_z = 0;
  KAMI_FP(&p[2])->Swing_x = 0;
  p[2].Cdir_y = 0;
  p[2].Be_flg |= (PARTS_DETACH | PARTS_ON);
  p[3].Pos_x = -1;
  p[3].Pos_y = 127;
  p[3].Pos_z = 0;
  KAMI_FP(&p[3])->Swing_z = 0;
  KAMI_FP(&p[3])->Swing_x = 0;
  p[3].Cdir_y = 0;
  p[3].Be_flg |= (PARTS_DETACH | PARTS_ON);
}

void Spl_in00(ENEMY_WORK *pEm) {
}

void Spl_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Spl_dm[pEm->Routine_1])();
}

void Spl_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Spl_die[pEm->Routine_1])();
}

void Spl_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Spl_dead[pEm->Routine_1])();
}

void Spl_dead00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Spl_set(void) {
  G.Em_move_tbl[0x30] = Spl;
  G.Em_move_tbl[0x31] = Spl;
  G.Em_move_tbl[0x32] = Spl;
  G.Em_move_tbl[0x33] = Spl;
  G.Em_move_tbl[0x34] = Spl;
  G.Em_move_tbl[0x35] = Spl;
  G.Em_move_tbl[0x36] = Spl;
  G.Em_move_tbl[0x37] = Spl;
  G.Em_move_tbl[0x38] = Spl;
  G.Em_move_tbl[0x39] = Spl;
  G.Em_move_tbl[0x3a] = Spl;
  G.Em_move_tbl[0x3b] = Spl;
  G.Em_move_tbl[0x3c] = Spl;
  G.Em_move_tbl[0x3d] = Spl;
  G.Em_move_tbl[0x3e] = Spl;
  G.Em_move_tbl[0x3f] = Spl;
  G.Em_move_tbl[0x40] = Spl;
  G.Em_move_tbl[0x41] = Spl;
  G.Em_move_tbl[0x42] = Spl;
  G.Em_move_tbl[0x43] = Spl;
  G.Em_move_tbl[0x44] = Spl;
  G.Em_move_tbl[0x45] = Spl;
  G.Em_move_tbl[0x46] = Spl;
  G.Em_move_tbl[0x47] = Spl;
  G.Em_move_tbl[0x48] = Spl;
  G.Em_move_tbl[0x49] = Spl;
  G.Em_move_tbl[0x4a] = Spl;
  G.Em_move_tbl[0x4b] = Spl;
}

void Spl_chenge00(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  long i;

  if (!(pEm->Type & 0x200)) {
    return;
  }
  for (i = 7; i != 0; i--) {
    pP = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl_8011A860[i - 1][0]];
    if (pP->Timer0 == 0) {
      pP->Poly_rgb += 0x10101;
      if ((pP->Poly_rgb & 0xffffff) == 0x404040) {
        pP->Timer0 = 1;
      }
    }
    if (pP->Timer0 == 1) {
      pP->Poly_rgb -= 0x10101;
      if (!(pP->Poly_rgb & 0xffffff)) {
        pP->Timer0 = 2;
        pEm->Type &= ~0x200;
        pP->Attribute &= ~2;
      }
    }
  }
  Tex_blend -= 2;
  if (Tex_blend < 0) {
    Tex_blend = 0;
  }
}

void Spl_kizu00(void) {
}

void Spl_chenge02(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
  }
}

void Spl_chenge04(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pS;
  PARTS_W *pD;
  ulong w;

  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
    pP = pEm->pSin_parts_ptr;
    pS = &pP[16];
    w = pS->pTex;
    do {
      pD = &pP[1];
    } while (0);
    pD->pTex = w;
    pD->pHandle = pS->pHandle;
    pD->pVtx = pS->pVtx;
    pD->pTmd = pS->pTmd;
    pD->Tex_w = pS->Tex_w;
    pD->Tex_h = pS->Tex_h;
    pD->Poly_rgba = pS->Poly_rgba;
    pD->pModel = pS->pModel;
    pP[16].Be_flg = 0;
    pEm->pSin_parts_ptr[2].Be_flg = 0;
    pEm->pSin_parts_ptr[3].Be_flg = 0;
    pEm->pSin_parts_ptr[4].Be_flg = 0;
    pEm->pSin_parts_ptr[5].Be_flg = 0;
    pEm->pSin_parts_ptr[6].Be_flg = 0;
    pEm->pSin_parts_ptr[7].Be_flg = 0;
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[10], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[13], 1);
  }
}

void Spl_chenge05(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
  }
}

void Spl_chenge06(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
  }
}

void Spl_chenge07(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[1], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[2], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[5], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[10], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[13], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
  }
}

void Spl_chenge08(ENEMY_WORK *pEm) {
  if (G.Option_flg & OPT_VIOLENCE_MASK) {
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[10], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[13], 1);
  }
}

void Spl_chenge09(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x100) {
    pEm->Type &= ~0x100;
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
  }
}

void Spl_chenge10(ENEMY_WORK *pEm) {
  if (pEm->Type & 0x200) {
    pEm->Type &= ~0x200;
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
    Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
  }
}

void Spl_chenge03(ENEMY_WORK *pEm) {
}

void Spl_Sp_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  Spl_sp[pEm->Id - 0x40][pEm->Routine_1](pEm, Kan, Seq);
}

static const char Str_TM_RT_800B9BC0[] = "TM_RT: Warning: %x vs %x\n";

void Spl_sp40_00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  Kan = (ulong)pEm->pRoom_kan_t_ptr;
  Seq = (ulong)pEm->pRoom_seq_t_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 0, 0, 15, 0);
      pEm->Routine_2 = 1;
      if (G.Option_flg & OPT_VIOLENCE_HIGH) {
        pEm->pSin_parts_ptr[16].Be_flg |= PARTS_ON;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->pSa_dat_head->Ent[1].Rate = 0x200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[16];
        pP_ptr->pSa_dat_head->Ent[1].Rate = 0x200;
        Sa_parts_allmv(pEm, pP_ptr);
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Sv0.vx = 200;
      Sv0.vy = -400;
      Sv0.vz = -200;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
      Sv0.vx = 150;
      Sv0.vy = -350;
      Sv0.vz = -200;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
      pEm->Timer0 = 0;
      pEm->Timer2 = 5;
      pEm->Timer3 = 0;
      pEm->pSin_parts_ptr[9].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[10].Be_flg |= PARTS_CULL;
      pEm->pSin_parts_ptr[11].Be_flg |= PARTS_CULL;
    case 1:
      if (pEm->Move_cnt < 42) {
        if (!(pEm->Move_cnt & 3)) {
          pP_ptr = pEm->pSin_parts_ptr;
          Sv0.vx = 200;
          Sv0.vy = pEm->Timer0 * 30 - 400;
          Sv0.vz = pEm->Timer0 * 15 - 200;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0xbb8), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vx = 100;
          Sv0.vy = pEm->Timer0 * 25 - 350;
          Sv0.vz = pEm->Timer0 * 15 - 200;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5000), pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
          pEm->Timer0++;
        }
        if (pEm->Move_cnt < 42) {
          if (G.Option_flg & OPT_VIOLENCE_HIGH) {
            if (pEm->Timer2 > 3) {
              pP_ptr = pEm->pSin_parts_ptr;
              pP_ptr->pSa_dat_head->Ent[1].Rate += 200;
              Sa_parts_allmv(pEm, pP_ptr);
              pP_ptr = &pEm->pSin_parts_ptr[16];
              pP_ptr->pSa_dat_head->Ent[1].Rate += 200;
              Sa_parts_allmv(pEm, pP_ptr);
            } else {
              pP_ptr = pEm->pSin_parts_ptr;
              pP_ptr->pSa_dat_head->Ent[1].Rate -= 80;
              Sa_parts_allmv(pEm, pP_ptr);
              pP_ptr = &pEm->pSin_parts_ptr[16];
              pP_ptr->pSa_dat_head->Ent[1].Rate -= 80;
              Sa_parts_allmv(pEm, pP_ptr);
            }
          }
          if (!pEm->Timer2--) {
            pEm->Timer2 = 5;
          }
        }
      }
      if (pEm->Move_cnt == 40 && (G.Option_flg & OPT_VIOLENCE_MASK)) {
        Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
      }
      if (pEm->Move_cnt == 50 && (G.Option_flg & OPT_VIOLENCE_MASK)) {
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[10], 1);
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[13], 1);
      }
      if (pEm->Move_cnt > 50 && !pEm->Timer3 && (G.Option_flg & OPT_VIOLENCE_HIGH)) {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->pSa_dat_head->Ent[1].Rate += 200;
        if (pP_ptr->pSa_dat_head->Ent[1].Rate > 0x1000) {
          pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
          pEm->Timer3 = 1;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[16];
        pP_ptr->pSa_dat_head->Ent[1].Rate += 200;
        if (pP_ptr->pSa_dat_head->Ent[1].Rate > 0x1000) {
          pP_ptr->pSa_dat_head->Ent[1].Rate = 0x1000;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Move_cnt >= 36 && pEm->Move_cnt <= 54 && !(pEm->Move_cnt & 3)) {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1770), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      if (pEm->Move_cnt == 70) {
        G.pEnemy[3]->Routine_2 = 5;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      pEm->Timer0 = 150;
      pEm->Routine_2 = 3;
    case 3:
      if (pEm->Timer0 == 130) {
        G.pEnemy[3]->Routine_2++;
      }
      if (G.Option_flg & OPT_VIOLENCE_HIGH) {
        if (pEm->Timer0 >= 120 && pEm->Timer0 < 130) {
          pP_ptr = pEm->pSin_parts_ptr;
          pP_ptr->pSa_dat_head->Ent[1].Rate += 100;
          Sa_parts_allmv(pEm, pP_ptr);
          pP_ptr = &pEm->pSin_parts_ptr[16];
          pP_ptr->pSa_dat_head->Ent[1].Rate += 100;
          Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->Timer0 >= 114 && pEm->Timer0 < 119) {
          pP_ptr = pEm->pSin_parts_ptr;
          pP_ptr->pSa_dat_head->Ent[1].Rate -= 200;
          Sa_parts_allmv(pEm, pP_ptr);
          pP_ptr = &pEm->pSin_parts_ptr[16];
          pP_ptr->pSa_dat_head->Ent[1].Rate -= 200;
          Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->Timer0 >= 103 && pEm->Timer0 < 113) {
          pP_ptr = pEm->pSin_parts_ptr;
          pP_ptr->pSa_dat_head->Ent[1].Rate += 80;
          Sa_parts_allmv(pEm, pP_ptr);
          pP_ptr = &pEm->pSin_parts_ptr[16];
          pP_ptr->pSa_dat_head->Ent[1].Rate += 80;
          Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->Timer0 >= 97 && pEm->Timer0 < 102) {
          pP_ptr = pEm->pSin_parts_ptr;
          pP_ptr->pSa_dat_head->Ent[1].Rate -= 160;
          Sa_parts_allmv(pEm, pP_ptr);
          pP_ptr = &pEm->pSin_parts_ptr[16];
          pP_ptr->pSa_dat_head->Ent[1].Rate -= 160;
          Sa_parts_allmv(pEm, pP_ptr);
        }
      }
      if (pEm->Timer0 >= 116 && pEm->Timer0 < 140 && !(pEm->Timer0 & 7)) {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0xfa0), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      if (pEm->Timer0-- == 0) {
        pEm->Routine_2 = 4;
        G.pEnemy[3]->Routine_2++;
      }
      break;
    case 4:
      break;
  }
}

void Spl_sp44_00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP_ptr;
  SVECTOR Sv0;

  Kan = (ulong)pEm->pRoom_kan_t_ptr;
  Seq = (ulong)pEm->pRoom_seq_t_ptr;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 0, 0, 15, 0);
      pEm->Routine_2 = 1;
      if (G.Option_flg & OPT_VIOLENCE_HIGH) {
        pEm->pSin_parts_ptr[15].Be_flg |= PARTS_ON;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->pSa_dat_head->Ent[0].Rate = 0x200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[15];
        pP_ptr->pSa_dat_head->Ent[0].Rate = 0x200;
        Sa_parts_allmv(pEm, pP_ptr);
      }
      pP_ptr = pEm->pSin_parts_ptr;
      Sv0.vx = 200;
      Sv0.vy = -400;
      Sv0.vz = -200;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
      Sv0.vx = 150;
      Sv0.vy = -350;
      Sv0.vz = -200;
      Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 6000), pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
      pEm->Timer0 = 0;
      pEm->Timer2 = 5;
      pEm->Timer3 = 0;
    case 1:
      if (pEm->Move_cnt < 42) {
        if (!(pEm->Move_cnt & 3)) {
          pP_ptr = pEm->pSin_parts_ptr;
          Sv0.vx = 200;
          Sv0.vy = pEm->Timer0 * 30 - 400;
          Sv0.vz = pEm->Timer0 * 15 - 200;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x1, 0xbb8), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
          Sv0.vx = 100;
          Sv0.vy = pEm->Timer0 * 25 - 350;
          Sv0.vz = pEm->Timer0 * 15 - 200;
          Esp_call(ESP_BIT(ESP_BLOOD, 0x0, 5000), pEm->Cdir_y + 0x800, &pP_ptr->Workm, &Sv0);
          pEm->Timer0++;
        }
        if (pEm->Move_cnt < 42) {
          if (G.Option_flg & OPT_VIOLENCE_HIGH) {
            if (pEm->Timer2 > 3) {
              pP_ptr = pEm->pSin_parts_ptr;
              pP_ptr->pSa_dat_head->Ent[0].Rate += 200;
              Sa_parts_allmv(pEm, pP_ptr);
              pP_ptr = &pEm->pSin_parts_ptr[15];
              pP_ptr->pSa_dat_head->Ent[0].Rate += 200;
              Sa_parts_allmv(pEm, pP_ptr);
            } else {
              pP_ptr = pEm->pSin_parts_ptr;
              pP_ptr->pSa_dat_head->Ent[0].Rate -= 80;
              Sa_parts_allmv(pEm, pP_ptr);
              pP_ptr = &pEm->pSin_parts_ptr[15];
              pP_ptr->pSa_dat_head->Ent[0].Rate -= 80;
              Sa_parts_allmv(pEm, pP_ptr);
            }
          }
          if (!pEm->Timer2--) {
            pEm->Timer2 = 5;
          }
        }
      }
      if (pEm->Move_cnt == 40 && (G.Option_flg & OPT_VIOLENCE_MASK)) {
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[9], 1);
        Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
      }
      if (pEm->Move_cnt == 50 && (G.Option_flg & OPT_VIOLENCE_MASK)) {
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[8], 1);
        Tex_tbl_set(pEm, &pEm->pSin_parts_ptr[12], 1);
      }
      if (pEm->Move_cnt > 50 && !pEm->Timer3 && (G.Option_flg & OPT_VIOLENCE_HIGH)) {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->pSa_dat_head->Ent[0].Rate += 200;
        if (pP_ptr->pSa_dat_head->Ent[0].Rate > 0x1000) {
          pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
          pEm->Timer3 = 1;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[15];
        pP_ptr->pSa_dat_head->Ent[0].Rate += 200;
        if (pP_ptr->pSa_dat_head->Ent[0].Rate > 0x1000) {
          pP_ptr->pSa_dat_head->Ent[0].Rate = 0x1000;
        }
        Sa_parts_allmv(pEm, pP_ptr);
      }
      if (pEm->Move_cnt >= 36 && pEm->Move_cnt <= 54 && !(pEm->Move_cnt & 3)) {
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(ESP_BLOOD, 0x2, 0x1770), pEm->Cdir_y, &pP_ptr->Workm, 0);
      }
      if (pEm->Move_cnt == 70) {
        G.pEnemy[3]->Routine_2 = 5;
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(16));
      break;
    case 2:
      pEm->Timer0 = 150;
      pEm->Routine_2 = 3;
    case 3:
    case 4:
      break;
  }
}
