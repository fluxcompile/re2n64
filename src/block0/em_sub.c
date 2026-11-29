#include "common/common.h"
#define F3DEX_GBI_2
#include "block0/n64gfx.h"

extern ulong Stick_trg;
extern ushort **Room_rbj_ptr_a;
extern ushort **Room_rbj_ptr_b;

uchar *Rbj_file_load(ulong No, uchar *pWork);
typedef struct {
  ulong Fmt;
  ulong W;
  ulong H;
  ulong Cw;
  ulong Ch;
  uchar *pTex;
  uchar *pTlut;
} KAGE_TEX;
void Parts_work_copy(ENEMY_WORK *pEm);
void TransposeMatrix(MATRIX *m0, MATRIX *m1);

typedef struct {
  ushort X;
  ushort Y;
  short Base;
  short Max;
  short Min;
  short unk_a;
  short Flg;
} EM_LOOK;
void RotMatrixY(long r, MATRIX *m);

typedef struct {
  uchar *pPrim; 
  long unk_4;
  long *pInfo; 
  short unk_C;
  short nPrim;
} UV_GROUP;
typedef struct {
  long unk_0[2];
  ushort u;
  ushort v;
  long unk_C;
} UV_PRIM;

void RotMatrixX(long r, MATRIX *m);
void RotMatrixZ(long r, MATRIX *m);

/* the shadow's color from a byte: fades from 0x80, 0xc0 or 0xff downwards */
#define FX_COL(d, s)                \
  {                                 \
    ulong c = (s);                  \
                                    \
    if ((uchar)c > 0xc0) {          \
      (d) = 0xff - c;               \
    } else if ((uchar)c > 0x80) {   \
      (d) = 0xc0 - c;               \
    } else {                        \
      (d) = 0x80 - c;               \
    }                               \
  }

static const char Str_TM_RT_800B8690[] = "TM_RT: Warning: %x vs %x\n";

extern ulong Parts_aim0[];
extern ulong Parts_aim1[];
extern ulong Parts_aim2[];
extern ulong Parts_aim3[];
extern JH_TBL Aida_jh0_tbl[];
extern JH_TBL Aida_jh1_tbl[];
extern JH_TBL Aida_jh2_tbl[];
extern JH_TBL Aida_jh3_tbl[];
extern JH_TBL Aida_jh4_tbl[];
extern JH_TBL Aida_jh5_tbl[];
extern JH_TBL Kg_jh0_tbl[];
extern JH_TBL Mirror_jh_tbl[];
long Kage_rot_x = 0;
long Kage_rot_y = 0;
long Kage_rot_z = 0;
ulong Parts_aim0[4] = {
  0xFFD0FFE0, 0x097F0000, 0x00000000, 0x00000000
};
ulong Parts_aim1[4] = {
  0xFFA50061, 0x05EB0000, 0xFF800000, 0x00010000
};
ulong Parts_aim2[4] = {
  0xFFFF007F, 0x04000080, 0xFF000000, 0x00020000
};
ulong Parts_aim3[4] = {
  0xFFFF007F, 0x04000120, 0xFF000000, 0x00030000
};
EM_LOOK *pParts_aim_tbl[4] = {(void *)&Parts_aim0, (void *)&Parts_aim1, (void *)&Parts_aim2, (void *)&Parts_aim3};
JH_TBL Aida_jh0_tbl[73] = {
  {25, 0x1000}, {26, 0x1000}, {17, 0x1000}, {28, 0x1000}, {37, 0x1000}, {36, 0x1000},
  {38, 0x1000}, {3, 0x1000}, {8, 0x1000}, {9, 0x1000}, {6, 0x1000}, {7, 0x1000},
  {22, 0x1000}, {10, 0x1000}, {34, 0x1000}, {103, 0x1000}, {35, 0x1000}, {13, 0x1000},
  {4, 0x1000}, {29, 0x1000}, {33, 0x1000}, {18, 0x1000}, {31, 0x1000}, {0, 0x1000},
  {14, 0x1000}, {5, 0x1000}, {1, 0x1000}, {27, 0x1000}, {12, 0x1000}, {30, 0x1000},
  {24, 0x1000}, {20, 0x1000}, {23, 0x1000}, {104, 0x1000}, {40, 0x1000}, {41, 0x1000},
  {11, 0x1000}, {19, 0x1000}, {39, 0x1000}, {15, 0x1000}, {47, 0xC00}, {54, 0xC00},
  {49, 0xC00}, {105, 0xC00}, {55, 0xC00}, {53, 0xC00}, {48, 0xC00}, {65, 0x800},
  {68, 0x800}, {69, 0x800}, {106, 0x800}, {70, 0x800}, {66, 0x800}, {67, 0x800},
  {77, 0x400}, {79, 0x400}, {64, 0x400}, {59, 0x400}, {75, 0x400}, {76, 0x400},
  {78, 0x400}, {74, 0x400}, {63, 0x400}, {58, 0}, {83, 0}, {82, 0},
  {62, 0}, {110, 0}, {117, 0}, {87, 0}, {61, 0}, {85, 0},
  {86, 0}
};
JH_HEAD Aida_jh0_head[1] = {{0, 1, 73, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {0, 0, 0, 0}, Aida_jh0_tbl}};
JH_TBL Aida_jh1_tbl[23] = {
  {97, 0}, {100, 0}, {73, 0}, {99, 0}, {120, 0}, {109, 0},
  {118, 0}, {122, 0}, {108, 0}, {112, 0}, {91, 0}, {90, 0},
  {88, 0}, {92, 0}, {94, 0}, {84, 0}, {98, 0}, {96, 0},
  {93, 0}, {95, 0}, {81, 0}, {102, 0}, {101, 0}
};
JH_HEAD Aida_jh1_head[1] = {{1, 2, 23, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {25, -199, 140, 0}, Aida_jh1_tbl}};
JH_TBL Aida_jh2_tbl[23] = {
  {52, 0}, {50, 0}, {32, 0}, {16, 0}, {121, 0}, {115, 0},
  {119, 0}, {123, 0}, {107, 0}, {111, 0}, {72, 0}, {80, 0},
  {71, 0}, {89, 0}, {42, 0}, {2, 0}, {57, 0}, {44, 0},
  {21, 0}, {46, 0}, {43, 0}, {51, 0}, {45, 0}
};
JH_HEAD Aida_jh2_head[1] = {{1, 5, 23, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {25, -199, -139, 0}, Aida_jh2_tbl}};
JH_TBL Aida_jh3_tbl[4] = {
  {60, 0x800}, {117, 0x800}, {60, 0x800}, {117, 0x800}
};
JH_HEAD Aida_jh3_head[1] = {{2, 5, 2, 0, 0, 0, 0, {25, -199, 140, 0}, 0, 0, 0, 0, {25, -199, -139, 0}, Aida_jh3_tbl}};
JH_TBL Aida_jh4_tbl[18] = {
  {9, 0xDF4}, {8, 0xDF4}, {140, 0x800}, {134, 0x800}, {125, 0x800}, {124, 0x800},
  {139, 0}, {133, 0}, {148, 0}, {147, 0}, {132, 0}, {141, 0},
  {135, 0}, {138, 0}, {129, 0}, {128, 0}, {130, 0}, {131, 0}
};
JH_HEAD Aida_jh4_head[1] = {{0, 9, 18, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {40, 0x23B, 0x11D, 0}, Aida_jh4_tbl}};
JH_TBL Aida_jh5_tbl[18] = {
  {6, 0xDF4}, {7, 0xDF4}, {56, 0x800}, {146, 0x800}, {126, 0x800}, {127, 0x800},
  {136, 0}, {116, 0}, {149, 0}, {150, 0}, {113, 0}, {114, 0},
  {137, 0}, {60, 0}, {144, 0}, {145, 0}, {143, 0}, {142, 0}
};
JH_HEAD Aida_jh5_head[1] = {{0, 12, 18, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {40, 0x23B, -0x11D, 0}, Aida_jh5_tbl}};
JH_TBL Kg_jh0_tbl[52] = {
  {2, 0x1000}, {4, 0x1000}, {5, 0x1000}, {12, 0x1000}, {15, 0x1000}, {0, 0xC00},
  {1, 0xC00}, {3, 0xC00}, {6, 0xC00}, {7, 0xC00}, {13, 0xC00}, {26, 0xC00},
  {22, 0x800}, {31, 0x800}, {23, 0x800}, {8, 0x800}, {24, 0x800}, {27, 0x800},
  {25, 0x800}, {32, 0x400}, {33, 0x400}, {30, 0x400}, {9, 0x400}, {28, 0x400},
  {29, 0x400}, {11, 0x400}, {19, 0}, {21, 0}, {18, 0}, {14, 0},
  {16, 0}, {17, 0}, {10, 0}, {20, 0}, {43, 0xE00}, {46, 0xE00},
  {40, 0xE00}, {49, 0xE00}, {37, 0xE00}, {34, 0xE00}, {44, 0x800}, {47, 0x800},
  {41, 0x800}, {50, 0x800}, {38, 0x800}, {35, 0x800}, {45, 0}, {48, 0},
  {42, 0}, {51, 0}, {39, 0}, {36, 0}
};
JH_HEAD Kg_jh0_head[1] = {{2, 3, 52, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {-0x1F8, 0, 0, 0}, Kg_jh0_tbl}};
JH_TBL Mirror_jh_tbl[73] = {
  {5, 0x1000}, {7, 0x1000}, {9, 0x1000}, {6, 0x1000}, {4, 0x1000}, {8, 0x1000},
  {11, 0x1000}, {14, 0x1000}, {13, 0x1000}, {28, 0x1000}, {21, 0x1000}, {22, 0x1000},
  {23, 0x1000}, {20, 0x1000}, {39, 0x1000}, {38, 0x1000}, {34, 0x1000}, {43, 0x1000},
  {44, 0x1000}, {46, 0x1000}, {42, 0x1000}, {41, 0x1000}, {45, 0x1000}, {40, 0x1000},
  {65, 0x1000}, {69, 0x1000}, {66, 0x1000}, {67, 0x1000}, {68, 0x1000}, {70, 0x1000},
  {71, 0x1000}, {72, 0x1000}, {16, 0xE00}, {10, 0xE00}, {17, 0xE00}, {3, 0xC00},
  {36, 0xC00}, {33, 0xC00}, {24, 0xC00}, {26, 0xC00}, {32, 0xC00}, {35, 0xC00},
  {31, 0x800}, {12, 0x800}, {30, 0x800}, {18, 0x800}, {37, 0x800}, {15, 0x800},
  {19, 0x800}, {0, 0x400}, {1, 0x400}, {25, 0x400}, {2, 0x400}, {27, 0x400},
  {29, 0x400}, {56, 0x400}, {49, 0x400}, {48, 0x400}, {50, 0x400}, {57, 0x400},
  {47, 0x400}, {51, 0x200}, {58, 0x200}, {53, 0}, {61, 0}, {62, 0},
  {54, 0}, {55, 0}, {60, 0}, {59, 0}, {52, 0}, {64, 0},
  {63, 0}
};
JH_HEAD Mirror_jh_head[2] = {
  {0, 1, 73, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {29, 19, 0, 0}, Mirror_jh_tbl},
  {0, 0, 0, 0, 0, 0, 0, {0, 0, 0, 0}, 0, 0, 0, 0, {0, 0, 0, 0}, 0}
};
ulong D_800EB958[2] = {
  0x00000000, 0x00000000
};
KAGE_TEX Kage_tex = {0, 0, 0, 0, 0, 0, 0};
ulong D_800EB97C[13] = {
  0x00000000, 0x00F000F0, 0x00FA01C2, 0x012C012C,
  0x00DC012C, 0x0190012C, 0x0190015E, 0x00B40154,
  0x00DC00F0, 0x00AF00F0, 0x013600F0, 0x0136012C,
  0x00FA00C8
};
Mtx Kage_mtx[50] BSS = {0};
short Kage_vtx[50][4][8] BSS = {0};
uchar D_80138690[0x10] BSS = {0};
uchar Kage_tex_buf[5040] BSS = {0};

static inline long Is_zero(long Flg) {
  return Flg == 0;
}

static inline long Neck_back_dir(short Sin_y, short Now_y, long Base_y) {
  long Dif;

  Dif = Now_y - Base_y;
  return Sin_y - Dif;
}

ulong Hani_ck(VECTOR *pV, short *pPxzhw) {
  if ((ulong)(pV->vx - pPxzhw[0]) > (ulong)pPxzhw[2] ||
      (ulong)(pV->vz - pPxzhw[1]) > (ulong)pPxzhw[3]) {
    return 0;
  }
  return 1;
}

void Add_speedXZ(ENEMY_WORK *pEm, long muki) {
  SVECTOR Sv;
  MATRIX M;

  Sv.vx = 0;
  Sv.vy = pEm->Cdir_y + muki;
  Sv.vz = 0;
  RotMatrix(&Sv, &M);
  ApplyMatrixSV(&M, (SVECTOR *)&pEm->Spd_x, &Sv);
  pEm->Pos_x += Sv.vx;
  pEm->Pos_z += Sv.vz;
}

void Add_speedXYZ(ENEMY_WORK *pEm, long muki_y, long muki_z) {
  SVECTOR Sv;
  MATRIX M;

  Sv.vx = 0;
  Sv.vy = pEm->Cdir_y + muki_y;
  Sv.vz = pEm->Cdir_z + muki_z;
  RotMatrix(&Sv, &M);
  ApplyMatrixSV(&M, (SVECTOR *)&pEm->Spd_x, &Sv);
  pEm->Pos_x += Sv.vx;
  pEm->Pos_y += Sv.vy;
  pEm->Pos_z += Sv.vz;
}

void Add_speedXYZsuper(ENEMY_WORK *pEm, long muki_y, long muki_z) {
  SVECTOR Sv;
  MATRIX M;
  MATRIX Tm;

  Sv.vx = 0;
  Sv.vy = pEm->Cdir_y + muki_y;
  Sv.vz = pEm->Cdir_z + muki_z;
  RotMatrix(&Sv, &M);
  CompM(pEm->pSuper, &M, &Tm);
  ApplyMatrixSV(&Tm, (SVECTOR *)&pEm->Spd_x, &Sv);
  pEm->Pos_x += Sv.vx;
  pEm->Pos_y += Sv.vy;
  pEm->Pos_z += Sv.vz;
}

short Direction_ck(short Hontai_x, short Hontai_z, short Target_x, short Target_z) {
  short Kakudo;
  long XX;
  long ZZ;

  XX = Target_x - Hontai_x;
  ZZ = Target_z - Hontai_z;
  Kakudo = 0x400;
  if (ZZ > 0) {
    Kakudo = 0xc00;
  }
  if (XX) {
    Kakudo = catan((ZZ * 4096) / XX);
    return ((XX < 0 ? 0x800 : 0x1000) - Kakudo) & 0xfff;
  }
  return Kakudo;
}

void Goto00(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir) {
  short Dir;
  ushort Sa;

  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, Vec_x, Vec_z);
  if (Add_dir & 0x8000) {
    Add_dir *= -1;
    Dir = (Dir + 0x800) & 0xfff;
  }
  Sa = (Add_dir + (Dir - pEm->Cdir_y)) & 0xfff;
  if (Sa < Add_dir * 2) {
    pEm->Cdir_y = Dir;
  } else {
    pEm->Cdir_y -= Add_dir;
    if (Sa <= 0x800) {
      pEm->Cdir_y += Add_dir << 1;
    }
  }
}

long Goto00_ck(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir) {
  ushort Sa;

  Sa = (Add_dir + (Direction_ck(pEm->Pos_x, pEm->Pos_z, Vec_x, Vec_z) - pEm->Cdir_y)) & 0xfff;
  if (Sa < Add_dir * 2) {
    return 0;
  }
  if (Sa > 0x800) {
    return -Add_dir;
  }
  return Add_dir;
}

void Goto01(ENEMY_WORK *pEm, short Dir, short Add_dir) {
  ushort Sa;

  if (Add_dir & 0x8000) {
    Add_dir *= -1;
    Dir = (Dir + 0x800) & 0xfff;
  }
  Sa = (Add_dir + (Dir - pEm->Cdir_y)) & 0xfff;
  if (Sa < Add_dir * 2) {
    pEm->Cdir_y = Dir;
  } else {
    pEm->Cdir_y -= Add_dir;
    if (Sa <= 0x800) {
      pEm->Cdir_y += Add_dir << 1;
    }
  }
}

long Goto01_ck(ENEMY_WORK *pEm, short Dir, short Add_dir) {
  ushort Sa;

  Sa = (Add_dir + (Dir - pEm->Cdir_y)) & 0xfff;
  if (Sa < Add_dir * 2) {
    return 0;
  }
  if (Sa <= 0x800) {
    return Add_dir;
  }
  return -Add_dir;
}

long Dir_pos_ck(VECTOR *pV, VECTOR *pP, short Hed_dir, short Hani_dir) {
  ulong Rot;
  long Dir;

  Dir = Direction_ck(pV->vx, pV->vz, pP->vx, pP->vz);
  Rot = Dir - Hed_dir + Hani_dir & 0xfff;
  if (Rot < Hani_dir * 2) {
    return 0;
  }
  return 1;
}

long L_pos_ckXZ(VECTOR *pV, VECTOR *pP, ulong Ll) {
  ulong x;
  ulong z;

  x = pV->vx - pP->vx;
  z = pV->vz - pP->vz;
  if (SquareRoot0(x * x + z * z) < Ll) {
    return 1;
  }
  return 0;
}

long L_pos_ckXZM(MATRIX *pM, VECTOR *pP, ulong Ll, SVECTOR *pSv) {
  ulong x;
  ulong z;
  SVECTOR Sv;
  VECTOR V;

  if (!pSv) {
    *(ulong *)&Sv.vx = 0;
    Sv.vz = 0;
  } else {
    *(ulong *)&Sv.vx = *(ulong *)&pSv->vx;
    Sv.vz = pSv->vz;
  }
  ApplyMatrix(pM, &Sv, &V);
  V.vx += pM->t[0];
  V.vy += pM->t[1];
  V.vz += pM->t[2];
  x = V.vx - pP->vx;
  z = V.vz - pP->vz;
  return SquareRoot0(x * x + z * z) < Ll;
}

uchar Cdir_ck(ENEMY_WORK *pEm, ENEMY_WORK *pT) {
  return ((pT->Cdir_y - pEm->Cdir_y) + 0x400 & 0xfff) < 0x800;
}

uchar Cdir_ck2(ENEMY_WORK *pEm, ENEMY_WORK *pT) {
  short Dir;

  Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pT->Pos_x, pT->Pos_z);
  return (pT->Cdir_y - Dir + 0x400 & 0xfff) < 0x800;
}

ulong Gacha_ch(void) {
  if ((G.Key_trg & KEY_MASH) || (Stick_trg & PAD_DIRS)) {
    return 1;
  }
  return 0;
}

void Set_base_pos(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg) {
  ENEMY_WORK *pE;
  MATRIX Tm;
  SVECTOR Sv;

  pE = G.pEm;
  get_null_pos(&Sv, R_flg, Kan, Seq);
  Tm = GsIDMATRIX;
  RotMatrixY(pE->Cdir_y, &Tm);
  ApplyMatrixSV(&Tm, &Sv, &Sv);
  pE->Base_pos_x = pE->Pos_x - Sv.vx;
  pE->Base_pos_y = pE->Pos_y - Sv.vy;
  pE->Base_pos_z = pE->Pos_z - Sv.vz;
  pEm->Base_pos_x = pE->Base_pos_x;
  pEm->Base_pos_y = pE->Base_pos_y;
  pEm->Base_pos_z = pE->Base_pos_z;
}

void Null_pos_set(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg) {
  MATRIX Tm;
  SVECTOR Sv;

  get_null_pos(&Sv, R_flg, Kan, Seq);
  Tm = GsIDMATRIX;
  RotMatrixY(pEm->Cdir_y, &Tm);
  ApplyMatrixSV(&Tm, &Sv, &Sv);
  pEm->Pos_x = pEm->Base_pos_x + Sv.vx;
  pEm->Pos_y = pEm->Base_pos_y + Sv.vy;
  pEm->Pos_z = pEm->Base_pos_z + Sv.vz;
}

void get_null_pos(SVECTOR *pSv, ulong R_flg, ulong Kan, ulong Seq) {
  ulong *pData_ptr;
  ulong *pSeq_ptr;
  ulong no;
  ulong f_num;
  ENEMY_WORK *pEm;

  pEm = G.pEm;
  pSeq_ptr = (ulong *)(Seq + pEm->Move_no * 4);
  f_num = SEQ_FRAMES(*pSeq_ptr);
  if (R_flg) {
    pSeq_ptr = (ulong *)(Seq + SEQ_OFS(*pSeq_ptr) + (f_num - pEm->Move_cnt - 1) * 4);
  } else {
    pSeq_ptr = (ulong *)(Seq + SEQ_OFS(*pSeq_ptr) + pEm->Move_cnt * 4);
  }
  pData_ptr = (ulong *)KAN_DATA(Kan);
  no = KAN_POSE_SIZE(Kan);
  while (*pSeq_ptr & 0x8000) {
    pSeq_ptr++;
  }
  pData_ptr = (ulong *)((uchar *)pData_ptr + (no >> 2) * SEQ_POSE(*pSeq_ptr) * 4);
  pSv->vx = ((short *)pData_ptr)[2];
  pSv->vy = pData_ptr[2];
  pSv->vz = ((short *)pData_ptr)[4];
}

void Spd_get(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg) {
  ulong *pData_ptr;
  ulong *pSeq_ptr;
  ulong f_num;
  ulong Size;
  short Spd_x;
  short Spd_y;
  short Spd_z;

  pSeq_ptr = (ulong *)(Seq + pEm->Move_no * 4);
  f_num = SEQ_FRAMES(*pSeq_ptr);
  if (R_flg) {
    pSeq_ptr = (ulong *)(Seq + SEQ_OFS(*pSeq_ptr) + (f_num - pEm->Move_cnt - 1) * 4);
  } else {
    pSeq_ptr = (ulong *)(Seq + SEQ_OFS(*pSeq_ptr) + pEm->Move_cnt * 4);
  }
  Size = KAN_POSE_WORDS(Kan);
  pData_ptr = (ulong *)KAN_DATA(Kan);
  pData_ptr = (ulong *)((uchar *)pData_ptr + Size * SEQ_POSE(*pSeq_ptr) * 4);
  Spd_x = pData_ptr[1] >> 16;
  Spd_y = pData_ptr[2];
  Spd_z = pData_ptr[2] >> 16;
  if (!pEm->Move_cnt) {
    *(ulong *)&pEm->Spd_base_x = 0;
    pEm->Spd_base_z = 0;
    if (R_flg) {
      pEm->Spd_base_x = Spd_x;
      pEm->Spd_base_y = Spd_y;
      pEm->Spd_base_z = Spd_z;
      pData_ptr = (ulong *)KAN_DATA(Kan);
      pData_ptr = (ulong *)((uchar *)pData_ptr + Size * SEQ_POSE(*(ulong *)(Seq + SEQ_OFS_AT(Seq, pEm->Move_no))) * 4);
      pEm->Spd_base_x += pData_ptr[1] >> 16;
      pEm->Spd_base_y += pData_ptr[2];
      pEm->Spd_base_z += pData_ptr[2] >> 16;
    }
  }
  pEm->Spd_x = Spd_x - pEm->Spd_base_x;
  pEm->Spd_y = Spd_y - pEm->Spd_base_y;
  pEm->Spd_z = Spd_z - pEm->Spd_base_z;
  pEm->Spd_base_x = Spd_x;
  pEm->Spd_base_y = Spd_y;
  pEm->Spd_base_z = Spd_z;
}

uchar Rnd(void) {
  SVECTOR Work0;
  ushort R;
  ulong h;
  ulong x;

  R = G.Random;
  h = (uchar)(R >> 7);
  x = (uchar)(R + h) | h << 8;
  G.Random = x;
  return x;
}

void Em_seq_sound(ENEMY_WORK *pEm) {
  ulong Seq;

  Seq = *pEm->pNow_seq;
  if (Seq & SEQF_EM_SE) {
    Snd_se_enem(SEQF_EM_SE_NO(Seq), pEm);
  }
}

void Foot_set_pl(ENEMY_WORK *pEm, ulong Mode, ulong Foot_no) {
  PARTS_W *pP_ptr;
  MATRIX M;
  long x;
  long z;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &M);
  CompM(&M, (MATRIX *)pP_ptr[1].M, &M);
  pP_ptr += Foot_no * 3 + 4;
  CompM(&M, (MATRIX *)pP_ptr[-2].M, &M);
  CompM(&M, (MATRIX *)pP_ptr[-1].M, &M);
  CompM(&M, (MATRIX *)pP_ptr->M, &M);
  if (!Mode) {
    pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
    pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
  } else {
    x = M.t[0] - pP_ptr->Workm.t[0];
    z = M.t[2] - pP_ptr->Workm.t[2];
    pEm->Spd_x = SquareRoot0(x * x + z * z);
  }
}

void Kage_work_init(void) {
  KAGE_WORK *pK;

  short (*pV)[8];
  ulong i;
  uchar *s;
  uchar *q;
  uchar *d;
  long n;
  ulong n1;
  ulong n2;

  File_read(0x1ec2, Kage_tex_buf, 1, "E64");
  Kage_tex = *(KAGE_TEX *)Kage_tex_buf;
  d = (uchar *)(((ulong)(Kage_tex_buf + 0x14) + 7) & ~7);
  s = Kage_tex_buf + 0x14;
  Kage_tex.pTex = d;
  n1 = Kage_tex.W * Kage_tex.H >> 1;
  n2 = Kage_tex.Cw * Kage_tex.Ch * 2;
  if (d != s) {
    n = n1 + n2;
    while (--n != -1) {
      *(d + n - 1) = *(s + n - 1);
    }
  }
  q = Kage_tex.pTex + n1;
  d = (uchar *)(((ulong)q + 7) & ~7);
  Kage_tex.pTlut = d;
  if (q != d) {
    n = n2;
    while (--n != -1) {
      *(d + n - 1) = *(q + n - 1);
    }
  }
  pK = G.Kage;
  pV = Kage_vtx[0];
  for (i = 50; i != 0; i--) {
    pK->Be_flg = 0;
    SET_RGBC(&pK->Prim[0], 0x80, 0x80, 0x80, 0);
    pV[0][4] = (Kage_tex.W - 1) << 6;
    pV[0][5] = (Kage_tex.H - 1) << 6;
    pV[1][4] = 0;
    pV[1][5] = (Kage_tex.H - 1) << 6;
    pV[2][4] = 0;
    pV[2][5] = 0;
    pV[3][4] = (Kage_tex.W - 1) << 6;
    pV[3][5] = 0;
    pV[0][1] = 0;
    pV[1][1] = 0;
    pV[2][1] = 0;
    pV[3][1] = 0;
    Memcpy(&pK->Prim[1], &pK->Prim[0], 0x28);
    pV += 4;
    pK++;
  }
}

void Kage_work_set(ulong *pK, ulong Off, ulong Half, ulong Color, VECTOR *pPos) {
  KAGE_WORK *pKw;
  ulong i;

  pKw = G.Kage;
  i = 50;
  while (pKw->Be_flg) {
    if (--i == 0) {
      break;
    }
    pKw++;
  }
  if (i == 0) {
    *pK = 0;
    return;
  }
  *pK = (ulong)pKw;
  pKw->Be_flg = KAGE_ON | KAGE_DISP;
  pKw->pPos = pPos;
  if (Color) {
    *(ulong *)&pKw->Prim[0].r0 = pKw->Prim[0].code | Color;
  } else {
    SET_RGBC(&pKw->Prim[0], 0x80, 0x80, 0x80, 0);
  }
  pKw->Off_x = Off;
  pKw->Off_z = Off >> 16;
  pKw->Half_x = Half;
  pKw->Half_z = Half >> 16;
}

void MulKage(KAGE_WORK *pKw, short Grand, short Dir_y, ulong Flg) {
  MATRIX Tm;
  SVECTOR P0;
  SVECTOR P1;

  if (pKw && pKw->Be_flg) {
    Tm = GsIDMATRIX;
    RotMatrixY(Dir_y, &Tm);
    *(long *)&P0.vx = pKw->Off_x;
    P0.vz = pKw->Off_z;
    ApplyMatrixSV(&Tm, &P0, &P1);
    pKw->Dir_y = Dir_y;
    pKw->Pos_x = P1.vx + pKw->pPos->vx;
    pKw->Pos_y = Grand;
    pKw->Pos_z = P1.vz + pKw->pPos->vz;
    pKw->Be_flg |= KAGE_DISP;
    if (Flg) {
      pKw->Be_flg &= ~KAGE_DISP;
    }
  }
}

void Kage_work_sort(void) {
  KAGE_WORK *p;
  Mtx *pMtx;
  short (*pV)[8];
  MATRIX M;
  MATRIX M2;
  VECTOR V;
  VCUT *pCut;
  long i;
  short x;
  ulong r;
  ulong g;
  ulong b;
  ulong col;
  ulong vcol;

  if ((G.Player.Be_flg & BE_NO_DRAW) && !(G.System_flg & SYS_EM_KILL)) {
    return;
  }
  i = 50;
  pMtx = Kage_mtx;
  pV = Kage_vtx[0];
  pCut = G.Cccut;
  gDPPipeSync(G.pOt1++);
  p = G.Kage;
  G.pOt1 = (ulong (*)[2])Gfx_3d_start((Gfx *)G.pOt1);
  gSPClearGeometryMode(G.pOt1++, G_LIGHTING);
  gDPSetDepthSource(G.pOt1++, G_ZS_PIXEL);
  gSPTexture(G.pOt1++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
  gDPSetRenderMode(G.pOt1++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
  gDPSetCombineMode(G.pOt1++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
  gDPSetTextureLUT(G.pOt1++, G_TT_NONE);
  gDPLoadTextureBlock(G.pOt1++, Kage_tex.pTex, G_IM_FMT_I, G_IM_SIZ_8b, Kage_tex.W,
                      Kage_tex.H, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                      G_TX_NOLOD, G_TX_NOLOD);
  do {
    if (!(p->Be_flg & KAGE_DISP)) {
      pMtx++;
      pV += 4;
      p++;
      continue;
    }
    if (p->Be_flg & KAGE_HIDE) {
      pMtx++;
      pV += 4;
      p++;
      continue;
    }
    M = GsIDMATRIX;
    RotMatrixX(Kage_rot_x, &M);
    RotMatrixY(Kage_rot_y, &M);
    RotMatrixZ(Kage_rot_z, &M);
    RotMatrixY(p->Dir_y, &M);
    M.t[0] = p->Pos_x;
    M.t[1] = p->Pos_y - 6;
    M.t[2] = p->Pos_z;
    x = p->Half_x;
    pV[0][0] = -x;
    pV[1][0] = x;
    pV[2][0] = x;
    pV[3][0] = -x;
    pV[0][2] = -p->Half_z;
    pV[1][2] = -p->Half_z;
    pV[2][2] = p->Half_z;
    pV[3][2] = p->Half_z;
    if (!p->Prim[0].code) {
      FX_COL(r, p->Prim[0].r0);
      FX_COL(g, p->Prim[0].g0);
      FX_COL(b, p->Prim[0].b0);
    } else {
      r = 200 - p->Prim[0].r0;
      g = 200 - p->Prim[0].g0;
      b = 200 - p->Prim[0].b0;
    }
    col = (r << 24) | ((g & 0xff) << 16) | ((b & 0xff) << 8);
    vcol = col | 0xff;
    if (!p->Prim[0].code) {
      gDPSetColor(G.pOt1++, G_SETPRIMCOLOR, col | 0x80);
    } else {
      gDPSetColor(G.pOt1++, G_SETPRIMCOLOR, col | p->Prim[0].r0);
    }
    *(ulong *)&pV[0][6] = vcol;
    *(ulong *)&pV[1][6] = vcol;
    *(ulong *)&pV[2][6] = vcol;
    *(ulong *)&pV[3][6] = vcol;
    V = *(VECTOR *)M.t;
    if (Hit_ck_point4(&V, pCut)) {
      SortGT3_neo(&M, pMtx);
      gSPMatrix(G.pOt1++, pMtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
      gSPVertex(G.pOt1++, (Vtx *)pV, 4, 0);
      gSP1Quadrangle(G.pOt1++, 0, 1, 2, 3, 0);
    }
    p++;
    pMtx++;
    pV += 4;
  } while (--i);
}

void Kage_work9_color_set(KAGE_WORK *pKw, ulong Color) {
  *(ulong *)&pKw->Prim[0].r0 = pKw->Prim[0].code | Color;
}

void Texture_Move(void) {
}

void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id) {
  UV_GROUP *pG;
  long nG;

  if (Id < 0) {
    return;
  }
  pG = (UV_GROUP *)((long *)pP->pModel)[1];
  nG = *(long *)pP->pModel;
  for (;;) {
    long n;
    UV_PRIM *p;

    if (--nG == -1) {
      break;
    }
    if (pG->pInfo[2] == Id) {
      n = pG->nPrim;
      p = (UV_PRIM *)pG->pPrim;
      while (--n != -1) {
        p->u += du << 8;
        p->v += dv << 8;
        p++;
      }
    }
    pG++;
  }
}

void Rot_neck(ENEMY_WORK *pPm, short Cdir_y) {
  PARTS_W *pP_ptr;
  PARTS_W *pEm_p_ptr;
  SVECTOR Rot;
  short Add_dir;
  short Hani;
  short Sin_y;
  short *pNow_rot;
  ENEMY_WORK *pEm;
  VECTOR V_point;

  if (!(pPm->Neck_flg & NECK_OFF)) {
    pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
    pEm = (ENEMY_WORK *)pPm->pEnemy_neck;
    Sin_y = pPm->pSin_parts_ptr->Cdir_y;
    pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    V_point = *(VECTOR *)pEm_p_ptr->Workm.t;
    if (pPm->Neck_flg & NECK_LOOK_POINT) {
      V_point.vy = pPm->Neck_point_y;
      V_point.vx = pPm->Neck_point_x;
      V_point.vz = pPm->Neck_point_z;
      if ((V_point.vy & 0xffff) == 0x8000) {
        pEm_p_ptr = &G.pEnemy[V_point.vx]->pSin_parts_ptr[G.pEnemy[V_point.vx]->Neck_no];
        if (V_point.vx == 21) {
          pEm_p_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
        }
        V_point = *(VECTOR *)pEm_p_ptr->Workm.t;
      }
    }
    Neck_Dir_ZY((VECTOR *)pP_ptr->Workm.t, &V_point, &Rot, (short)(Cdir_y + Sin_y));
    if (pPm->Neck_flg & NECK_SET_DIR) {
      Rot.vx = 0;
      Rot.vy = pPm->Neck_point_y + Cdir_y + Sin_y;
      Rot.vz = pPm->Neck_point_z;
    }
    if (pPm->Neck_flg & NECK_SHAKE) {
      if (pPm->Neck_point_z == 0) {
        pPm->Neck_point_z = 1;
        pPm->Neck_point_y = NECK_FP(pP_ptr)->L_rot_y + (short)(Cdir_y - 0x80) + Sin_y;
      }
      Rot.vy = pPm->Neck_point_y;
    }
    if (pPm->Neck_flg & NECK_NO_YAW) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
    }
    if (pPm->Neck_flg & NECK_NO_PITCH) {
      Rot.vz = pP_ptr->Cdir_z;
    }
    if (pPm == pEm && !(pPm->Neck_flg & NECK_SCE)) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
      Rot.vz = pP_ptr->Cdir_z;
    }
    Add_dir = NECK_FP(pP_ptr)->Add_dir_y;
    Hani = NECK_FP(pP_ptr)->L_rot_y;
    if (pPm->Neck_flg & NECK_SCE) {
      Add_dir = NECK_FP(pP_ptr)->Sce_add_dir_y;
    }
    if (((Rot.vy - Cdir_y - Sin_y + Hani) & 0xfff) > Hani * 2) {
      if ((Rot.vy - Cdir_y - Sin_y) & 0x800) {
        Rot.vy = Cdir_y + Sin_y - Hani;
      } else {
        Rot.vy = Hani + (Cdir_y + Sin_y);
      }
    }
    pNow_rot = &NECK_FP(pP_ptr)->N_rot_y;
    Hani = (Add_dir + (Rot.vy - (*pNow_rot + (Cdir_y + pP_ptr->Cdir_y + Sin_y)))) & 0xfff;
    *pNow_rot -= Add_dir;
    if (!(Hani & 0x800)) {
      *pNow_rot += Add_dir << 1;
    }
    if (Hani < Add_dir * 2) {
      *pNow_rot = Rot.vy - (Cdir_y + pP_ptr->Cdir_y + Sin_y);
      if (pPm->Neck_flg & NECK_SHAKE) {
        if (pPm->Neck_point_x-- == 1) {
          pPm->Neck_flg = NECK_FORWARD;
        }
        pPm->Neck_point_y = Sin_y + (Cdir_y + Neck_back_dir(Sin_y, pPm->Neck_point_y, Cdir_y + 0x80));
      }
    }
    pP_ptr->Cdir_y += *pNow_rot;
    if (pPm->Neck_flg & NECK_NOD) {
      if (pPm->Neck_point_z == 0) {
        pPm->Neck_point_z = 1;
        pPm->Neck_point_y = NECK_FP(pP_ptr)->L_rot_z;
      }
      Rot.vz = pPm->Neck_point_y;
    }
    Add_dir = NECK_FP(pP_ptr)->Add_dir_z;
    Hani = NECK_FP(pP_ptr)->L_rot_z;
    if (pPm->Neck_flg & NECK_SCE) {
      Add_dir = NECK_FP(pP_ptr)->Sce_add_dir_z;
    }
    if (((Rot.vz + Hani) & 0xfff) > Hani * 2) {
      if (Rot.vz & 0x800) {
        Rot.vz = -Hani;
      } else {
        Rot.vz = Hani;
      }
    }
    pNow_rot = &NECK_FP(pP_ptr)->N_rot_z;
    Hani = (Add_dir + (Rot.vz - (pP_ptr->Cdir_z + *pNow_rot))) & 0xfff;
    *pNow_rot -= Add_dir;
    if (!(Hani & 0x800)) {
      *pNow_rot += Add_dir << 1;
    }
    if (Hani < Add_dir * 2) {
      *pNow_rot = Rot.vz - pP_ptr->Cdir_z;
      if (pPm->Neck_flg & NECK_NOD) {
        if (Rot.vz != 0) {
          if (pPm->Neck_point_x-- == 1) {
            pPm->Neck_flg = NECK_FORWARD;
          }
          pPm->Neck_point_y = 0;
        }
        if ((pPm->Neck_flg & NECK_NOD) && Rot.vz == 0) {
          pPm->Neck_point_y = NECK_FP(pP_ptr)->L_rot_z;
        }
      }
    }
    pP_ptr->Cdir_z += *pNow_rot;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= NECK_FP(pP_ptr)->N_rot_y;
    pP_ptr->Cdir_z -= *pNow_rot;
  }
}

void Rot_neck_em(ENEMY_WORK *pPm, short Cdir_y) {
  PARTS_W *pP_ptr;
  PARTS_W *pEm_p_ptr;
  SVECTOR Rot;
  short Add_dir;
  short Hani;
  short Sin_y;
  ENEMY_WORK *pEm;
  VECTOR V_point;

  if (!(pPm->Neck_flg & NECK_OFF)) {
    pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
    pEm = pPm->pEnemy_ptr;
    Sin_y = pPm->pSin_parts_ptr->Cdir_y;
    pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    V_point = *(VECTOR *)pEm_p_ptr->Workm.t;
    Neck_Dir_ZY((VECTOR *)pP_ptr->Workm.t, &V_point, &Rot, (short)(Cdir_y + Sin_y));
    if (pPm->Neck_flg & NECK_NO_YAW) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
    }
    if (pPm == pEm) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
      Rot.vz = 0;
    }
    Add_dir = NECK_FP(pP_ptr)->Add_dir_y;
    Hani = NECK_FP(pP_ptr)->L_rot_y;
    if (pPm->Neck_flg & NECK_SCE) {
      Add_dir = NECK_FP(pP_ptr)->Sce_add_dir_y;
    }
    if (((Rot.vy - Cdir_y - Sin_y + Hani) & 0xfff) > Hani * 2) {
      if ((Rot.vy - Cdir_y - Sin_y) & 0x800) {
        Rot.vy = Cdir_y + Sin_y - Hani;
      } else {
        Rot.vy = Hani + (Cdir_y + Sin_y);
      }
    }
    Hani = (Add_dir + (Rot.vy - (NECK_FP(pP_ptr)->N_rot_y + (Cdir_y + pP_ptr->Cdir_y + Sin_y)))) & 0xfff;
    NECK_FP(pP_ptr)->N_rot_y -= Add_dir;
    if (!(Hani & 0x800)) {
      NECK_FP(pP_ptr)->N_rot_y += Add_dir << 1;
    }
    if (Hani < Add_dir * 2) {
      NECK_FP(pP_ptr)->N_rot_y = Rot.vy - (Cdir_y + pP_ptr->Cdir_y + Sin_y);
    }
    pP_ptr->Cdir_y += NECK_FP(pP_ptr)->N_rot_y;
    RotMatrix((SVECTOR *)&pP_ptr->Cdir_x, (MATRIX *)pP_ptr->M);
    pP_ptr->Cdir_y -= NECK_FP(pP_ptr)->N_rot_y;
  }
}

void Rot_neck_em_n(ENEMY_WORK *pPm, short Cdir_y, short *pDir) {
  PARTS_W *pP_ptr;
  PARTS_W *pEm_p_ptr;
  SVECTOR Rot;
  short Add_dir;
  short Hani;
  short Sin_y;
  ENEMY_WORK *pEm;
  VECTOR V_point;

  if (!(pPm->Neck_flg & NECK_OFF)) {
    pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
    pEm = pPm->pEnemy_ptr;
    Sin_y = pPm->pSin_parts_ptr->Cdir_y;
    pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    V_point = *(VECTOR *)pEm_p_ptr->Workm.t;
    Neck_Dir_ZY((VECTOR *)pP_ptr->Workm.t, &V_point, &Rot, (short)(Cdir_y + Sin_y));
    if (pPm->Neck_flg & NECK_NO_YAW) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
    }
    if (pPm == pEm) {
      Rot.vy = Cdir_y + pP_ptr->Cdir_y + Sin_y;
      Rot.vz = 0;
    }
    Add_dir = NECK_FP(pP_ptr)->Add_dir_y;
    Hani = NECK_FP(pP_ptr)->L_rot_y;
    if (pPm->Neck_flg & NECK_SCE) {
      Add_dir = NECK_FP(pP_ptr)->Sce_add_dir_y;
    }
    if (((Rot.vy - Cdir_y - Sin_y + Hani) & 0xfff) > Hani * 2) {
      if ((Rot.vy - Cdir_y - Sin_y) & 0x800) {
        Rot.vy = Cdir_y + Sin_y - Hani;
      } else {
        Rot.vy = Hani + (Cdir_y + Sin_y);
      }
    }
    Hani = (Add_dir + (Rot.vy - (NECK_FP(pP_ptr)->N_rot_y + (Cdir_y + pP_ptr->Cdir_y + Sin_y)))) & 0xfff;
    NECK_FP(pP_ptr)->N_rot_y -= Add_dir;
    if (!(Hani & 0x800)) {
      NECK_FP(pP_ptr)->N_rot_y += Add_dir << 1;
    }
    if (Hani < Add_dir * 2) {
      NECK_FP(pP_ptr)->N_rot_y = Rot.vy - (Cdir_y + pP_ptr->Cdir_y + Sin_y);
    }
    *pDir = NECK_FP(pP_ptr)->N_rot_y;
  }
}

void Neck_Dir_ZY(VECTOR *pSv0, VECTOR *pSv1, SVECTOR *pRot, short Front_dir_y) {
  long F2;
  long x;
  long y;
  long z;

  x = pSv1->vx - pSv0->vx;
  z = pSv1->vz - pSv0->vz;
  y = pSv0->vy - pSv1->vy;
  F2 = SquareRoot0(x * x + z * z);
  if (z) {
    pRot->vy = Is_zero(z & 0x80000000) * 0x800 + 0x400;
  }
  if (x) {
    pRot->vy = 0x1000 - catan((z << 12) / x);
    pRot->vy = (pRot->vy - (((ulong)x >> 20) & 0x800)) & 0xfff;
  }
  if (y) {
    pRot->vz = Is_zero(y & 0x80000000) * 0x800 + 0xc00;
  }
  if (F2) {
    pRot->vz = (0x1000 - catan((y << 12) / F2)) & 0xfff;
  }
}

void Op_PartsSort00(ENEMY_WORK *pEm) {
  MATRIX m_ls;
  MATRIX m_w;
  MATRIX tmp_m;
  PARTS_W *pP_ptr;
  VECTOR s_newpos;
  VECTOR j_newpos;
  PARTS_W *pP;
  short rot_y;

  pP_ptr = pEm->pSin_parts_ptr;
  pP = pP_ptr;
  pP_ptr += 9;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP->M, &m_w);
  rot_y = pEm->Cdir_y + pP->Cdir_y;
  pP->Cdir_z &= 0xfff;
  Kami_rot05(pP_ptr, &m_w, 400, 0, 40, 4, 0, 400, 0, 24, 4, 0, rot_y);
}

void Parts_aim_clamp(ENEMY_WORK *pEm, long Idx, short Rx) {
  EM_LOOK *pLk;
  PARTS_W *pPw;
  PARTS_W *pPr;
  PARTS_W *pKan;
  short Dir;
  MATRIX *pM;
  long *pT;
  long d;
  long a;
  VECTOR V0;
  VECTOR V;
  SVECTOR Sv;
  SVECTOR Sv0;
  MATRIX M;
  SVECTOR Sv2;
  VECTOR V2;
  SVECTOR Sv3;
  VECTOR V3;

  pLk = pParts_aim_tbl[Idx];
  pKan = pEm->pSin_parts_ptr;
  pPw = &pKan[Idx + 15];
  if (pLk->Flg == 0) {
    pPr = &pKan[8];
    Dir = pKan->Cdir_z + pPr->Cdir_z;
  } else {
    pPr = &pKan[Idx + 14];
    Dir = pPr->Cdir_z;
  }
  Sv2.vx = pLk->X << 4;
  Sv2.vy = pLk->Y << 4;
  Sv2.vz = 0;
  pM = &pPr->Workm;
  ApplyMatrix(&pPw->Workm, &Sv2, &V2);
  pT = pPw->Workm.t;
  V2.vx = (V2.vx >> 4) + pT[0];
  V2.vy = (V2.vy >> 4) + pT[1];
  V2.vz = (V2.vz >> 4) + pT[2];
  Sv.vx = pPw->Pos_x << 4;
  Sv.vy = pPw->Pos_y << 4;
  Sv.vz = pPw->Pos_z << 4;
  ApplyMatrix(pM, &Sv, &V);
  pT[0] = V.vx = (V.vx >> 4) + pM->t[0];
  pT[1] = V.vy = (V.vy >> 4) + pM->t[1];
  pT[2] = V.vz = (V.vz >> 4) + pM->t[2];
  Sv3.vx = (short)(V2.vx - V.vx) << 4;
  Sv3.vy = (short)(V2.vy - V.vy) << 4;
  Sv3.vz = (short)(V2.vz - V.vz) << 4;
  M = GsIDMATRIX;
  RotMatrixY(-Rx, &M);
  ApplyMatrix(&M, &Sv3, &V3);
  a = Fm_atan2_tab(V3.vy, V3.vx) * (2048 / 3.14159265358979f);
  d = (pLk->Base + Dir - a) & 0xfff;
  if (d > 0x800) {
    d -= 0x1000;
  }
  if (d > pLk->Max) {
    d = pLk->Max;
  }
  if (d < pLk->Min) {
    d = pLk->Min;
  }
  pPw->Cdir_z = Dir - d + (d >> 4);
  pPw->Cdir_x = 0;
  pPw->Cdir_y = Rx;
  RotMatrixYXZ((SVECTOR *)&pPw->Cdir_x, &pPw->Workm);
}

void Op_PartsSort05(ENEMY_WORK *pEm) {
  MATRIX m_ls;
  MATRIX m_w;
  MATRIX tmp_m;
  PARTS_W *pP_ptr;
  PARTS_W *o_ptr;
  VECTOR s_newpos;
  VECTOR j_newpos;
  short rot_y;
  PARTS_W *pP;

  pP_ptr = pEm->pSin_parts_ptr;
  pP = pP_ptr;
  o_ptr = pP_ptr + 8;
  pP_ptr += 15;
  if (!(pEm->Be_flg & 0x40000)) {
    RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
    o_ptr = pP_ptr;
    o_ptr -= 7;
  }
  CompM((MATRIX *)pEm->M, (MATRIX *)pP->M, &m_w);
  CompM(&m_w, (MATRIX *)o_ptr->M, &o_ptr->Workm);
  rot_y = o_ptr->Cdir_y + (pEm->Cdir_y + pP->Cdir_y);
  pP->Cdir_z &= 0xfff;
  if (!(pEm->Neck_flg & NECK_OFF)) {
    rot_y += NECK_FP(o_ptr)->N_rot_y;
  }
  Parts_aim_clamp(pEm, 0, rot_y);
  Parts_aim_clamp(pEm, 1, rot_y);
  Parts_aim_clamp(pEm, 2, rot_y);
  Parts_aim_clamp(pEm, 3, rot_y);
}

void Op_PartsSort06(ENEMY_WORK *pEm) {
  MATRIX m_ls;
  MATRIX m_w;
  MATRIX tmp_m;
  PARTS_W *pP_ptr;
  VECTOR s_newpos;
  VECTOR j_newpos;
  PARTS_W *pP;
  short rot_y;

  pP_ptr = pEm->pSin_parts_ptr;
  pP = pP_ptr;
  pP_ptr += 15;
  if (!(pEm->Be_flg & 0x40000)) {
    RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  }
  CompM((MATRIX *)pEm->M, (MATRIX *)pP->M, &pP->Workm);
  rot_y = pEm->Cdir_y + pP->Cdir_y;
  pP->Cdir_z &= 0xfff;
  Kami_rot05(pP_ptr, &pP->Workm, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, rot_y);
}

void Kami_rot05(PARTS_W *pP_ptr, MATRIX *opw, short jyu, short mg, short ow, short air_u, short z_under,
                short jyu_x, short mg_x, short ow_x, short air_u_x, short x_under, short now_y) {
  MATRIX m;
  SVECTOR sv;
  VECTOR v0;
  VECTOR v1;
  VECTOR v2;
  MATRIX mm;
  MATRIX m2;
  MATRIX *pW;
  MATRIX *pM;
  char *pE;
  long k;
  short new_z;
  short new_x;
  long q;
  long a;
  long t;

  *(long *)&sv = ((ushort)pP_ptr->Cdir_x + (ushort)KAMI_FP(pP_ptr)->Swing_x) << 16;
  sv.vz = pP_ptr->Cdir_z + KAMI_FP(pP_ptr)->Swing_z;
  RotMatrixYXZ(&sv, &m);
  RotMatrixY(pP_ptr->Cdir_y, &m);
  *(long *)&sv = (ushort)jyu;
  sv.vz = 0;
  pW = &pP_ptr->Workm;
  ApplyMatrix(&m, &sv, &v0);
  k = (short)(jyu_x - jyu);
  pM = &mm;
  v0.vx += pW->t[0];
  v1.vx = v0.vx + (k * m.m[0][1] >> 12);
  v0.vy += pW->t[1];
  v1.vy = v0.vy + mg_x + (k * m.m[1][1] >> 12);
  v0.vy += mg;
  v0.vz += pW->t[2];
  pE = (char *)G.Player.pSin_parts_ptr;
  sv.vy = jyu_x;
  v1.vz = v0.vz + (k * m.m[2][1] >> 12);
  CompM((MATRIX *)G.Player.M, (MATRIX *)(pE + 8), pM);
  CompM(pM, (MATRIX *)(pE + 0xbc8), (MATRIX *)(pE + 0xbf8));
  mm = GsIDMATRIX;
  mm.t[0] = v0.vx;
  mm.t[1] = v0.vy;
  mm.t[2] = v0.vz;
  MulLMatrix((MATRIX *)(pE + 0xbf8), pM, &m2);
  sv.vx = pP_ptr->Pos_x << 4;
  sv.vy = pP_ptr->Pos_y << 4;
  sv.vz = pP_ptr->Pos_z << 4;
  ApplyMatrix(opw, &sv, &v2);
  pW->t[0] = (v2.vx >> 4) + opw->t[0];
  pW->t[1] = (v2.vy >> 4) + opw->t[1];
  pW->t[2] = (v2.vz >> 4) + opw->t[2];
  m = GsIDMATRIX;
  RotMatrixY(-pP_ptr->Cdir_y, &m);
  sv.vx = (pW->t[0] - v0.vx) << 2;
  sv.vy = (pW->t[1] - v0.vy) << 2;
  sv.vz = (pW->t[2] - v0.vz) << 2;
  ApplyMatrix(&m, &sv, &v2);
  new_z = W_rot((short)v2.vx, (short)v2.vy);
  sv.vx = (pW->t[0] - v1.vx) << 2;
  sv.vx = (pW->t[1] - v1.vy) << 2;
  sv.vz = (pW->t[2] - v1.vz) << 2;
  RotMatrixZ(-(pP_ptr->Cdir_z + KAMI_FP(pP_ptr)->Swing_z), &m);
  ApplyMatrix(&m, &sv, &v2);
  t = -v2.vz;
  new_x = W_rot_x((short)t, (short)v2.vy);
  a = rsin(new_z - z_under);
  q = ow * a >> 12;
  a = (ushort)KAMI_FP(pP_ptr)->Swing_z - KAMI_FP(pP_ptr)->Swing_z / air_u - q;
  KAMI_FP(pP_ptr)->Swing_z = a & 0xfff;
  if (a & 0x800) {
    KAMI_FP(pP_ptr)->Swing_z = (a & 0xfff) - 0x1000;
  }
  a = rsin(new_x - x_under);
  q = KAMI_FP(pP_ptr)->Swing_x / air_u_x;
  a = (ushort)KAMI_FP(pP_ptr)->Swing_x - q - (ow_x * a >> 12);
  KAMI_FP(pP_ptr)->Swing_x = a & 0xfff;
  if (a & 0x800) {
    KAMI_FP(pP_ptr)->Swing_x = (a & 0xfff) - 0x1000;
  }
  pP_ptr->Cdir_z = new_z;
  *(long *)&pP_ptr->Cdir_x = new_x << 16;
  m = GsIDMATRIX;
  RotMatrixYXZ((SVECTOR *)&pP_ptr->Cdir_x, pW);
  pP_ptr->Cdir_y = now_y;
  RotMatrixY(now_y, pW);
}

short W_rot(short rxz, short ry) {
  long x;
  long y;
  short rot;

  x = rxz;
  y = -ry;
  rot = Is_zero(x & 0x80000000) * 0x800 + 0xc00;
  if (y) {
    rot = catan((x << 12) / y);
    if (y < 0) {
      rot += 0x800;
    }
  }
  return rot;
}

short W_rot_x(short rxz, short ry) {
  long x;
  long y;
  short rot;

  x = rxz;
  y = -ry;
  rot = Is_zero(x & 0x80000000) << 11 | 0x400;
  if (y) {
    rot = catan((x << 12) / y);
    if (y < 0) {
      rot *= -1;
    }
  }
  return rot;
}

void Rbj_load(void) {
  ushort **pTbl;

  if (G.Status_flg & STAT_CLAIRE) {
    pTbl = Room_rbj_ptr_b;
  } else {
    pTbl = Room_rbj_ptr_a;
  }
  if (pTbl[G.Stage_no][G.Room_no] != 0xffff) {
    G.pRoom->pRbj = (ulong *)G.pFree_work;
    G.pFree_work = Rbj_file_load(pTbl[G.Stage_no][G.Room_no], G.pFree_work);
  }
}

void Rbj_set(void) {
  uchar i;
  uchar j;
  ulong Top_p;
  ulong *Head;
  ulong *H;
  ulong Bit;

  Top_p = (ulong)G.pRoom->pRbj;
  j = 0;
  if (Top_p) {
    i = ((uchar *)Top_p)[7];
    Head = (ulong *)(Top_p + *(ulong *)Top_p);
    do {
      H = (ulong *)(Top_p + Head[0]);
      Bit = *H;
      if (G.Status_flg & STAT_SURVIVOR) {
        if (Bit & 0x80000000) {
          G.Player.pRoom_kan_t_ptr = H + 1;
          G.Player.pRoom_seq_t_ptr = (ulong *)(Top_p + Head[1]);
        }
      } else {
        if (Bit & 1) {
          G.Player.pRoom_kan_t_ptr = H + 1;
          G.Player.pRoom_seq_t_ptr = (ulong *)(Top_p + Head[1]);
        }
      }
      for (Bit >>= 1; Bit != 0; Bit >>= 1) {
        if ((Bit & 1) && (G.pEnemy[j + 1]->Be_flg & BE_ACTIVE)) {
          G.pEnemy[j + 1]->pRoom_kan_t_ptr = H + 1;
          G.pEnemy[j + 1]->pRoom_seq_t_ptr = (ulong *)(Top_p + Head[1]);
        }
        j++;
      }
      Head += 2;
      j = 0;
    } while (--i);
  }
}

void Em_dead_flg_on(ENEMY_WORK *pEm) {
  if (G.Stage_no >= 3) {
    Flg_on(G.Enemy_flg2, pEm->Em_set_flg);
  } else if (G.Status_flg & STAT_SURVIVOR) {
    Flg_on(G.Enemy_flg2, pEm->Em_set_flg);
  } else {
    Flg_on(G.Enemy_flg, pEm->Em_set_flg);
  }
}

ulong Aida_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh0_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh1_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh2_head, Mem_top);
  Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh4_head, Mem_top);
  return Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh5_head, Mem_top);
}

void Aida_Jh_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[1].M, &pP_ptr[1].Workm);
  CompM(&pP_ptr[1].Workm, (MATRIX *)pP_ptr[2].M, &pP_ptr[2].Workm);
  CompM(&pP_ptr[1].Workm, (MATRIX *)pP_ptr[5].M, &pP_ptr[5].Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[9].M, &pP_ptr[9].Workm);
  CompM(&pP_ptr->Workm, (MATRIX *)pP_ptr[12].M, &pP_ptr[12].Workm);
  MulJh(pEm, pP_ptr, Aida_jh0_head);
  MulJh(pEm, pP_ptr, Aida_jh1_head);
  MulJh(pEm, pP_ptr, Aida_jh2_head);
  MulJh(pEm, pP_ptr, Aida_jh4_head);
  MulJh(pEm, pP_ptr, Aida_jh5_head);
  Aida_Jh_sort(pEm);
}

ulong Kg_Jh_init(ENEMY_WORK *pEm, ulong Mem_top) {
  return Jh_set(pEm, pEm->pSin_parts_ptr + 2, Kg_jh0_head, Mem_top);
}

void Kg_Jh_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = pEm->pSin_parts_ptr;
  MulJh(pEm, pP_ptr + 2, Kg_jh0_head);
  Jh_sort(pEm, pP_ptr + 2);
}

long Mirror_Jh_init(long a, long b) {
  return b;
}

void Mirror_draw(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pTmp;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  MulJh(pEm, pP_ptr, Mirror_jh_head);
  Jh_sort(pEm, pP_ptr);
  if (G.Status_flg & STAT_MIRROR) {
    if (G.Mirror_flg != 2 && !Mirror_in_view(&G.pRoom->pRcut[G.Cut_no], G.Mirror_flg, &pEm->Pos_x)) {
      return;
    }
    Parts_work_copy(pEm);
    pTmp = pEm->pSin_parts_ptr;
    pEm->pSin_parts_ptr = pEm->pM_char_ptr;
    MulJh(pEm, pP_ptr, Mirror_jh_head);
    M = GsWSMATRIX;
    GsWSMATRIX = GsMWSMATRIX;
    Jh_sort(pEm, pEm->pSin_parts_ptr);
    GsWSMATRIX = M;
    pEm->pSin_parts_ptr = pTmp;
  }
}

ulong Jh_set(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh, ulong Mem_top) {
  ulong *pMd;
  uchar *pVtx[8];
  ulong *pSrc;
  ulong i;
  ulong Num;
  ulong *pMap;
  ulong *pRef;
  long j;
  ushort *pV;
  SVECTOR *pSv1;
  SVECTOR *pOff;
  JH_TBL *pJt;

  Num = pJhh->Vn_num;
  pJhh->p0Vec = (SVECTOR *)Mem_top;
  Mem_top += Num * sizeof(SVECTOR);
  pJhh->p0Nor = (SVECTOR *)Mem_top;
  Mem_top += Num * sizeof(SVECTOR);
  pJhh->p1Vec = (SVECTOR *)Mem_top;
  Mem_top += Num * sizeof(SVECTOR);
  pJhh->p1Nor = (SVECTOR *)Mem_top;
  Mem_top += Num * sizeof(SVECTOR);
  pMd = (ulong *)pH_parts->pModel;
  if (pMd[3]) {
    pRef = pMap = (ulong *)pMd[3];
    pSrc = (ulong *)pMd[1];
    for (i = 0; i < pMd[0]; i++) {
      pVtx[i] = (uchar *)*pSrc;
      pSrc += 4;
    }
    for (; i < 8; i++) {
      pVtx[i] = 0;
    }
    i = *pMap++;
    pRef += i + 1;

    pSv1 = (SVECTOR *)Mem_top;
    pOff = &pJhh->Parts0_off;
    pJt = pJhh->pJh;
    pJhh->p0Ovec = (SVECTOR *)Mem_top;
    i = Num;
    Mem_top += Num * sizeof(SVECTOR);
    do {
      j = ((short *)&pMap[pJt->Point])[1];
      pV = (ushort *)pVtx[((short *)&pRef[j])[0]];
      pV += ((short *)&pRef[j])[1] * 8;
      pJt++;
      pSv1->vx = pV[0] + pOff->vx;
      pSv1->vy = pV[1] + pOff->vy;
      pSv1->vz = pV[2] + pOff->vz;
      pSv1++;
    } while (--i);

    i = Num;
    pSv1 = (SVECTOR *)Mem_top;
    pOff = &pJhh->Parts1_off;
    pJhh->p1Ovec = (SVECTOR *)Mem_top;
    Mem_top += Num * sizeof(SVECTOR);
    pJt = pJhh->pJh;
    do {
      j = ((short *)&pMap[pJt->Point])[1];
      pV = (ushort *)pVtx[((short *)&pRef[j])[0]];
      pV += ((short *)&pRef[j])[1] * 8;
      pJt++;
      pSv1->vx = pV[0] + pOff->vx;
      pSv1->vy = pV[1] + pOff->vy;
      pSv1->vz = pV[2] + pOff->vz;
      pSv1++;
    } while (--i);

    i = Num;
    pSv1 = (SVECTOR *)Mem_top;
    pJhh->p0Onor = (SVECTOR *)Mem_top;
    Mem_top += Num * sizeof(SVECTOR);
    pJt = pJhh->pJh;
    do {
      j = ((short *)&pMap[pJt->Point])[1];
      pV = (ushort *)pVtx[((short *)&pRef[j])[0]];
      pV += ((short *)&pRef[j])[1] * 8;
      pJt++;
      pSv1->vx = pOff->vx + ((signed char *)pV)[12] * 256;
      pSv1->vy = pOff->vy + ((signed char *)pV)[13] * 256;
      pSv1->vz = pOff->vz + ((signed char *)pV)[14] * 256;
      pSv1++;
    } while (--i);
  }
  return Mem_top;
}

void MulJh(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh) {
  ulong *pMd;
  uchar *pVtx[8];
  ulong *pSrc;
  ulong i;
  ulong *pMap;
  ulong *pRef;
  SVECTOR V0;
  SVECTOR N0;
  SVECTOR V1;
  SVECTOR N1;
  SVECTOR *pOv0;
  SVECTOR *pOv1;
  SVECTOR *pOn;
  MATRIX *pWm0;
  MATRIX *pWm1;
  JH_TBL *pJt;
  ulong Per;
  ushort Per2;
  ulong P;
  short *pR;
  ushort *pP;
  ushort n;

  pMd = (ulong *)pH_parts->pModel;
  if (pMd[3]) {
    pRef = pMap = (ulong *)pMd[3];
    pSrc = (ulong *)pMd[1];
    for (i = 0; i < pMd[0]; i++) {
      pVtx[i] = (uchar *)*pSrc;
      pSrc += 4;
    }
    for (; i < 8; i++) {
      pVtx[i] = 0;
    }
    i = *pMap++;
    pRef += i + 1;
    pJt = pJhh->pJh;
    pOv0 = pJhh->p0Ovec;
    pOv1 = pJhh->p1Ovec;
    pOn = pJhh->p0Onor;
    pWm0 = &pEm->pSin_parts_ptr[pJhh->Parts0_no].Workm;
    pWm1 = &pEm->pSin_parts_ptr[pJhh->Parts1_no].Workm;
    i = pJhh->Vn_num;
  loop:
      Per = pJt->Per;
      P = (ushort)Per;
      if (P) {
        ApplyMatrixSV(pWm0, pOv0, &V0);
        ApplyMatrixSV(pWm0, pOn, &N0);
        V0.vx += pWm0->t[0];
        V0.vy += pWm0->t[1];
        V0.vz += pWm0->t[2];
        goto blend;
      }
      ApplyMatrixSV(pWm1, pOv1, &V0);
      ApplyMatrixSV(pWm1, pOn, &N0);
      V0.vx += pWm1->t[0];
      V0.vy += pWm1->t[1];
      V0.vz += pWm1->t[2];
      if (P) {
    blend:
        if (P < 0x1000) {
          ApplyMatrixSV(pWm1, pOv1, &V1);
          ApplyMatrixSV(pWm1, pOn, &N1);
          Per2 = 0x1000 - Per;
          V1.vx += pWm1->t[0];
          V1.vy += pWm1->t[1];
          V1.vz += pWm1->t[2];
          V0.vx = (V0.vx * (long)P + V1.vx * Per2) >> 12;
          V0.vy = (V0.vy * (long)P + V1.vy * Per2) >> 12;
          V0.vz = (V0.vz * (long)P + V1.vz * Per2) >> 12;
          N0.vx = (N0.vx * (long)P + N1.vx * Per2) >> 12;
          N0.vy = (N0.vy * (long)P + N1.vy * Per2) >> 12;
          N0.vz = (N0.vz * (long)P + N1.vz * Per2) >> 12;
        }
      }
      pR = (short *)(pJt->Point * 4 + (ulong)pMap);
      n = pR[0];
      pP = (ushort *)&pRef[pR[1]];
      for (;;) {
        VTX16 *pV;

        if (!n) {
          break;
        }
        pV = (VTX16 *)pVtx[*pP++];
        pV += *pP++;
        pV->x = V0.vx;
        pV->y = V0.vy;
        pV->z = V0.vz;
        pV->nx = (ushort)N0.vx >> 8;
        pV->ny = (ushort)N0.vy >> 8;
        pV->nz = (ushort)N0.vz >> 8;
        n--;
      }
      pOn++;
      pOv1++;
      pOv0++;
      i--;
      pJt++;
      if (i) {
        goto loop;
      }
  }
}

void Aida_Jh_sort(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  long Lc[16];

  pP = pEm->pSin_parts_ptr;
  Set_light((VECTOR *)pP->Workm.t);
  SetColorMatrix(&GsIDMATRIX, Lc);
  if (Hit_ck_point4((VECTOR *)&pEm->Pos_x, (VCUT *)G.Cccut) && !(pEm->Be_flg & BE_NO_DRAW)) {
    SortGT3_neo(&GsIDMATRIX, (long *)pP->Mtx1);
    SortGT4_neo(pP, &pEm->Gw, 0);
  }
}

void Jh_sort(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  MATRIX M;
  MATRIX M1;
  MATRIX M2;
  MATRIX M3;
  MATRIX M4;
  MATRIX M5;
  MATRIX M6;
  VECTOR V;

  if (pP_ptr->Be_flg & PARTS_ON) {
    Set_light((VECTOR *)pEm->pSin_parts_ptr->Workm.t);
    SetColorMatrix(&GsIDMATRIX, (long *)&M);
    if (pP_ptr->Be_flg & PARTS_SCALE) {
      M2 = pP_ptr->Workm;
      V.vx = pP_ptr->Size_x;
      V.vy = pP_ptr->Size_y;
      V.vz = pP_ptr->Size_z;
      ScaleMatrix(&M2, &V);
      TransposeMatrix(&pP_ptr->Workm, &M3);
      M3.t[0] = 0;
      M3.t[1] = 0;
      M3.t[2] = 0;
      M4 = GsIDMATRIX;
      M4.t[0] = -M2.t[0];
      M4.t[1] = -M2.t[1];
      M4.t[2] = -M2.t[2];
      CompM(&M3, &M4, &M3);
      CompM(&M2, &M3, &M2);
      SetColorMatrix(&M2, (long *)&M);
    }
    if (pP_ptr->Be_flg & PARTS_WSCALE) {
      M2 = GsIDMATRIX;
      M2.t[0] = pP_ptr->Workm.t[0];
      M2.t[1] = pP_ptr->Workm.t[1];
      M2.t[2] = pP_ptr->Workm.t[2];
      V.vx = pP_ptr->Size_x;
      V.vy = pP_ptr->Size_y;
      V.vz = pP_ptr->Size_z;
      ScaleMatrix(&M2, &V);
      M3 = GsIDMATRIX;
      M3.t[0] = -M2.t[0];
      M3.t[1] = -M2.t[1];
      M3.t[2] = -M2.t[2];
      CompM(&M2, &M3, &M2);
      SetColorMatrix(&M2, (long *)&M);
    }
    if (Hit_ck_point4((VECTOR *)&pEm->Pos_x, (VCUT *)G.Cccut) && !(pEm->Be_flg & BE_NO_DRAW)) {
      SortGT3_neo(&M, (long *)pP_ptr->Mtx1);
      SortGT4_neo(pP_ptr, &pEm->Gw, 0);
    }
  }
}
