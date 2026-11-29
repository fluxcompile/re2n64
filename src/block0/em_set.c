#include "common/common.h"

extern void *pZbuf;
ulong *Table0_entry(ulong File_no);
ulong Em_bin_unpack(void *pA, void *pB);
void Vram_clr(long a, void *b, long c);
void Init_Parts_work(ENEMY_WORK *pEm);
ulong Model_copy(ENEMY_WORK *pMoto, ENEMY_WORK *pEm, ulong Mem_top);
void Sa_dat_set(ENEMY_WORK *pEm, ulong *pSa_dat);
void Em12a();
void Em12b();
void Em124();
void Em122();
void Em22a();
void Em22b();
void Em224();
void Em222();
void Em110();
void Em120();
void Em121();
void Em123();
void Em125();
void Em126();
void Em127();
void Em128();
void Em129();
void Em12c();
void Em12d();
void Em12e();
void Em12f();
void Em130();
void Em131();
void Em133();
void Em134();
void Em136();
void Em137();
void Em138();
void Em13a();
void Em13b();
void Em13e();
void Em13f();
void Em210();
void Em220();
void Em221();
void Em223();
void Em225();
void Em226();
void Em227();
void Em228();
void Em229();
void Em22c();
void Em22d();
void Em22e();
void Em22f();
void Em230();
void Em231();
void Em233();
void Em234();
void Em236();
void Em237();
void Em238();
void Em23a();
void Em23b();
void Em23e();
void Em23f();
extern ushort Emd_set_tbl_a[];
extern ushort Emd_set_tbl_a_pl14[];
extern ushort Emd_set_tbl_b[];
extern ushort Emd_set_tbl_bonus[];
extern ushort Emd_file_tbl[];
typedef struct {
  short Pos_x;
  short Pos_y;
  short Pos_z;
  short Cdir_y;
  short Type;
  uchar Work_no;
  uchar Id;
  uchar nFloor;
  uchar Sound_flg;
  uchar Model_type;
} ROOM_ENEMY_TBL;

typedef struct {
  ulong Num;
  ROOM_ENEMY_TBL *pAdr;
} SET_EM_JMP;

uchar *Emd_tex_load(uchar *pBuf, void ***ppTex, long **ppHandle, long Id, MODEL_GFX *pW);
long File_read_sabun(ushort Id, ulong pDst, long n, char *pName);

void Unzip_init_heap(void *pWork, void *p);
void Unzip_inflate(void *pWork, long Pos, void *pDst, long Size);
void Unzip_end(void *pWork, long a);

static const char Str_TM_RT_800B8660[] = "TM_RT: Warning: %x vs %x\n";

extern ulong Em_bin_blk0[];
extern ulong Em_bin_blk1[];
ROOM_ENEMY_TBL Room_100[2] = {
  {11686, 0, 2760, 0x400, 0x0, 1, 0x10, 0, 0x0, 0x0},
  {13374, 0, -547, 0x400, 0x0, 2, 0x10, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_102[1] = {
  {-13918, -3600, -9937, 0x400, 0x101, 2, 0x22, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_101[1] = {
  {-23456, 0, -14444, 0x0, 0x0, 2, 0x48, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_202[1] = {
  {-7356, 0, -16264, 0xc00, 0x0, 2, 0x4a, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_109[1] = {
  {-14650, 0, -21020, 0xc00, 0x0, 2, 0x10, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_10B[1] = {
  {-21660, -7200, -21216, 0x8a0, 0x502, 1, 0x22, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_110[4] = {
  {-1788, 0, -6596, 0x400, 0x0, 2, 0x10, 0, 0x0, 0x0},
  {-25848, 0, -18646, 0xc00, 0x0, 3, 0x10, 0, 0x0, 0x0},
  {-26188, 0, -3646, 0xc00, 0x0, 4, 0x10, 0, 0x0, 0x0},
  {-13728, -9000, 14854, 0xc00, 0x0, 5, 0x22, 5, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_117[7] = {
  {2800, -7200, -1900, 0x0, 0x0, 2, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 3, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 4, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 5, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 6, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 7, 0x10, 4, 0x0, 0x0},
  {2800, -7200, -2000, 0x0, 0x0, 8, 0x10, 4, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_700[2] = {
  {-15910, 0, -3033, 0x400, 0x0, 2, 0x22, 0, 0x0, 0x0},
  {-15000, 0, -8900, 0x0, 0x0, 3, 0x22, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_702[2] = {
  {-15000, 0, -19000, 0x0, 0x0, 2, 0x10, 0, 0x0, 0x0},
  {-20000, 0, -18000, 0x0, 0x0, 3, 0x10, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_703[2] = {
  {-2800, 0, -25000, 0x0, 0x0, 2, 0x10, 0, 0x0, 0x0},
  {-16000, 0, -25000, 0x0, 0x0, 3, 0x10, 0, 0x0, 0x0},
};
ROOM_ENEMY_TBL Room_705[5] = {
  {15159, 0, 8971, 0x800, 0x0, 2, 0x10, 0, 0x0, 0x0},
  {15469, 0, 6339, 0x800, 0x0, 3, 0x10, 0, 0x0, 0x0},
  {17607, 0, 4836, 0x800, 0x0, 4, 0x10, 0, 0x0, 0x0},
  {17571, 0, 7100, 0x800, 0x0, 5, 0x10, 0, 0x0, 0x0},
  {17722, 0, 9434, 0x800, 0x0, 6, 0x10, 0, 0x0, 0x0},
};
SET_EM_JMP Em_stbl_st1[28] = {
  {2, Room_100}, {1, Room_101}, {1, Room_102}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {1, Room_109}, {0, 0}, {1, Room_10B},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {4, Room_110}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, Room_117},
  {0, 0}, {0, 0}, {0, 0}, {0, 0}
};
SET_EM_JMP Em_stbl_st2[30] = {
  {0, 0}, {0, 0}, {1, Room_202}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}, {0, 0}, {0, 0},
  {0, 0}, {0, 0}
};
SET_EM_JMP Em_stbl_st7[6] = {
  {1, Room_700}, {0, 0}, {2, Room_702}, {2, Room_703},
  {0, 0}, {5, Room_705}
};
SET_EM_JMP *Room_Enemy_tbl[8] = {Em_stbl_st1, Em_stbl_st2, 0, 0, 0, 0, Em_stbl_st7, 0};
ulong D_800EAE58[224] = {
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EE15EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x168615EE, 0x15EE15EE, 0x15EE15EE, 0x15EE15EE,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15EC15EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x168215EC, 0x15EC15EC, 0x15EC15EC, 0x15EC15EC,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15ED15ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x168315ED, 0x15ED15ED, 0x15ED15ED, 0x15ED15ED,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DB15DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x168415DB, 0x15DB15DB, 0x15DB15DB, 0x15DB15DB,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DC15DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x168515DC, 0x15DC15DC, 0x15DC15DC, 0x15DC15DC,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DD15DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x000015DD, 0x15DD15DD, 0x15DD15DD, 0x15DD15DD,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x15DE15DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE,
  0x000015DE, 0x15DE15DE, 0x15DE15DE, 0x15DE15DE
};
uchar Sabun_em_tbl[16] = {16, 34, 36, 40, 43, 48, 49, 51, 52, 54, 64, 66, 68, 70, 255, 0};
ushort Sabun_file_tbl[14] = {0x92F, 0x930, 0x930, 0x931, 0x932, 0x933, 0x934, 0x935, 0x936, 0x937, 0x938, 0x938, 0x939,
                             0x939};
ulong Em_bin_blk0[12] = {
  0x0B000000, 0x00000000, 0x00000000, 0x00000000,
  0x0C0D0E0F, 0x10111213, 0x14151617, 0x18191A1B,
  0x1C1D001E, 0x1F002021, 0x22002324, 0x00002526
};
ulong Em_bin_blk1[12] = {
  0x27000000, 0x00000000, 0x00000000, 0x00000000,
  0x28292A2B, 0x2C2D2E2F, 0x30313233, 0x34353637,
  0x3839003A, 0x3B003C3D, 0x3E003F40, 0x00004142
};
uchar *pEm_bin_blk_tbl[2] = {(void *)&Em_bin_blk0, (void *)&Em_bin_blk1};
char Em_bin_name[36] = "d:/bio2/prog/em00_0.bin";
long Me_tex_no = -2;

void Enemy_work_set(void) {
  GLOBAL *pG;
  ulong Mem_top;
  ulong Em_num;
  ulong i;
  ulong Size;

  Size = 0x300;
  pG = &G;
  Em_num = G.Enemy_num;
  i = -1;
  Mem_top = (ulong)G.pFree_work;
  G.pFree_work += Em_num * Size;
  do {
    Mem_top = (Mem_top + 8) & ~7;
    pG->pEnemy[i + 2] = (ENEMY_WORK *)Mem_top;
    *(ulong *)Mem_top = 0;
    Mem_top += Size;
    i++;
  } while (--Em_num != 0);
  pG->ppEnemy_end = &pG->pEnemy[i + 2];
}

void Em_set(void) {
}

ulong Model_vtx_alloc(MODEL_GFX *p, ulong pBuf) {
  long Total = 0;
  long Ofs = 0;
  MDL_GRP *pHead = (MDL_GRP *)p->pTmd;
  long i = pHead->Num;
  MDL_ENT *pG = pHead->pEnt;
  MDL_SUB *pI;
  MDL_SUB *pJ;
  long j;

  while (1) {
    if (--i == -1) {
      break;
    }
    pI = pG->pSub2;
    if (pI) {
      j = pG->Num;
      for (pJ = pI; --j != -1; pJ++) {
        pJ->Vtx = Ofs;
        Total += pJ->Num;
        Ofs += pJ->Num;
      }
    }
    pG++;
  }
  if (Total > 0) {
    pBuf = (pBuf + 7) & ~7;
    p->pVtx = pBuf;
    pBuf += Total << 4;
  } else {
    p->pVtx = 0;
  }
  return pBuf;
}

ulong Emd_load(ulong Id, ENEMY_WORK *pEm, ulong Mem_top) {
  ulong Chg_id;
  ulong nEm;
  ushort *pTbl;
  long Tmd;
  ulong File;
  ushort i;

  Chg_id = pEm->Id;
  if (Chg_id >= SPL_LEON && Chg_id <= SPL_LEON_COSTUME2) {
    if (Chg_id & 1) {
      if (Flg_ck(G.Zapping_flg, ZAP_CLAIRE_COSTUME)) {
        Chg_id = SPL_CLAIRE_COSTUME;
      }
    } else {
      if (Flg_ck(G.Zapping_flg, ZAP_LEON_COSTUME1)) {
        Chg_id = SPL_LEON_COSTUME1;
      }
      if (Flg_ck(G.Zapping_flg, ZAP_LEON_COSTUME2)) {
        Chg_id = SPL_LEON_COSTUME2;
      }
    }
  }
  nEm = (Chg_id - 0x10) * 4 + 2;
  if (!(G.Status_flg & STAT_CLAIRE)) {
    if (G.Player.Id == PL_ADA) {
      pTbl = Emd_set_tbl_a_pl14;
    } else {
      pTbl = Emd_set_tbl_a;
    }
  } else if (G.Player.Id == PL_HUNK || G.Player.Id == PL_TOFU) {
    pTbl = Emd_set_tbl_bonus;
  } else {
    pTbl = Emd_set_tbl_b;
  }
  Mem_top = (Mem_top + 7) & ~7;
  Tmd = pTbl[nEm];
  File = pTbl[nEm + 1];
  pEm->Gw.pTmd = Mem_top;
  Mem_top += File_read(Emd_file_tbl[File + 7], (void *)Mem_top, 0, "EMD");
  Mapping_tim((ulong *)pEm->Gw.pTmd);
  Mem_top = Model_vtx_alloc(&pEm->Gw, Mem_top);
  Mapping_tmd(&pEm->Gw, Tmd);
  if (Id == EM_ZOMBIE + 12 || Id == EM_ZOMBIE_MALE || Id == EM_ZOMBIE_COP || Id == EM_CROW || Id == EM_LICKER ||
      Id == EM_LICKER2) {
    Me_tex_no = -2;
  }
  if (Tmd >= 0) {
    if (Id == SPL_MARVIN) {
      Mem_top = (ulong)Emd_tex_load((uchar *)Mem_top, (void ***)&pEm->Gw.pTex, (long **)&pEm->Gw.pHandle,
                                     Tmd, &pEm->Gw);
    } else {
      Mem_top = (ulong)PresetObjectGT3_neo((uchar *)Mem_top, (void ***)&pEm->Gw.pTex,
                                           (long **)&pEm->Gw.pHandle, Tmd, &pEm->Gw);
    }
  } else {
    pEm->Gw.pTex = 0;
    pEm->Gw.pHandle = 0;
    pEm->Gw.Tex_w = 0;
    pEm->Gw.Tex_h = 0;
  }
  Mem_top = (Mem_top + 7) & ~7;
  pEm->Gw.Poly_rgba = -1;
  pEm->pSeq_t_ptr = (ulong *)Mem_top;
  Mem_top = (Seq_load(Emd_file_tbl[File + 1], Mem_top) + 7) & ~7;
  pEm->pKan_t_ptr = (ulong *)Mem_top;
  Mem_top = (Kan_load(Emd_file_tbl[File + 2], Mem_top) + 7) & ~7;
  pEm->pSub0_seq_t_ptr = (ulong *)Mem_top;
  Mem_top = (Seq_load(Emd_file_tbl[File + 3], Mem_top) + 7) & ~7;
  pEm->pSub0_kan_t_ptr = (ulong *)Mem_top;
  Mem_top = (Kan_load(Emd_file_tbl[File + 4], Mem_top) + 7) & ~7;
  pEm->pSub1_seq_t_ptr = (ulong *)Mem_top;
  Mem_top = (Seq_load(Emd_file_tbl[File + 5], Mem_top) + 7) & ~7;
  pEm->pSub1_kan_t_ptr = (ulong *)Mem_top;
  Mem_top = (Kan_load(Emd_file_tbl[File + 6], Mem_top) + 7) & ~7;
  for (i = 0; Sabun_em_tbl[i] != 0xff; i++) {
    if (pEm->Id == Sabun_em_tbl[i]) {
      break;
    }
  }
  if (Sabun_em_tbl[i] != 0xff) {
    pEm->pSa_dat = (ulong *)Mem_top;
    Mem_top += File_read_sabun(Sabun_file_tbl[i], Mem_top, 0, "SABUN");
    Mem_top = (Mem_top + 7) & ~7;
  } else {
    pEm->pSa_dat = 0;
  }
  return Mem_top;
}

ENEMY_WORK *Set_enemy_work(uchar Id) {
  long i;
  ENEMY_WORK *pEm;
  ENEMY_WORK *pMoto;
  ENEMY_WORK **ppEm;
  GLOBAL *pG;
  ulong Mem_top;
  long m;
  long n;
  short *pd;
  short *ps;
  short *d;
  short *s;

  pMoto = 0;
  pG = &G;
  ppEm = pG->pEnemy;
  do {
    pEm = *ppEm;
    if (pEm->Id == Id) {
      pMoto = pEm;
      if (!(pEm->Be_flg & BE_ACTIVE)) {
        SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
        Init_Parts_work(pEm);
        pEm->Be_flg |= BE_ACTIVE;
        pG->Enemy_num++;
        return pEm;
      }
    }
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  if (!pMoto) {
    return 0;
  }
  i = 32;
  pEm = 0;
  ppEm = &pG->pEnemy[2];
  do {
    if (!((*ppEm)->Be_flg & BE_ACTIVE)) {
      pEm = *ppEm;
      break;
    }
    ppEm++;
  } while (--i != 0);
  if (!pEm) {
    return 0;
  }
  if (ppEm >= pG->ppEnemy_end) {
    pG->ppEnemy_end = ppEm + 1;
  }
  Mem_top = (ulong)pG->pFree_work;
  *ppEm = (ENEMY_WORK *)Mem_top;
  pG->Enemy_num++;
  pEm = (ENEMY_WORK *)Mem_top;
  pEm->pSa_dat = pMoto->pSa_dat;
  pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
  pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
  pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
  pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
  pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
  pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
  pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
  pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
  pEm->Gw.pTmd = pMoto->Gw.pTmd;
  pEm->Poly_rgb = 0x808080;
  pEm->Model_type = pMoto->Model_type;
  pEm->Clut = pMoto->Clut;
  pEm->Tpage = pMoto->Tpage;
  pEm->Gw.pTmd2 = pEm->Gw.pTmd + 0x1c;
  pEm->Id = pMoto->Id;
  pEm->Type = pMoto->Type;
  pEm->nFloor = pMoto->nFloor;
  pEm->Ground = pMoto->Ground;
  pEm->pTbefore_func = pMoto->pTbefore_func;
  pEm->pTafter_func = pMoto->pTafter_func;
  pEm->Sc_id = pMoto->Sc_id;
  pEm->Atd[0] = pMoto->Atd[0];
  pEm->Atd[1] = pMoto->Atd[1];
  pEm->Atd[2] = pMoto->Atd[2];
  pEm->Super_matrix = pMoto->Super_matrix;
  pEm->Super_vector = pMoto->Super_vector;
  pEm->pSuper = pMoto->pSuper;
  pEm->Old_x = pMoto->Old_x;
  pEm->Old_y = pMoto->Old_y;
  pEm->Old_z = pMoto->Old_z;
  pEm->Size = pMoto->Size;
  pEm->Em_set_flg = pMoto->Em_set_flg;
  pEm->nOba = pMoto->nOba;
  Mem_top = Model_copy(pMoto, pEm, Mem_top + 0x300);
  pEm->Pos_x = pMoto->Pos_x;
  pEm->Pos_y = pMoto->Pos_y;
  pEm->Pos_z = pMoto->Pos_z;
  pEm->Cdir_x = 0;
  pEm->Cdir_y = 0;
  pEm->Cdir_z = 0;
  pd = pEm->M[0];
  m = 2;
  ps = Ident_rot[0];
  for (; m != -1; m--) {
    d = pd;
    n = 2;
    s = ps;
    for (; n != -1; n--) {
      *d++ = *s++;
    }
    pd += 3;
    ps += 3;
  }
  pEm->Be_flg = BE_ACTIVE;
  pEm->Work_no = i;
  SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
  pEm->Damage_flg = 0;
  pEm->Damage_cnt = 0;
  pEm->Status_flg = 0;
  pEm->In_screen = 0;
  pEm->Sce_flg = 0;
  pEm->Spl_flg = 0;
  pEm->Parts0_pos_y = 0x1000;
  pEm->Sce_free0 = 0;
  pEm->Sce_free1 = 0;
  pEm->Sce_free2 = 0;
  pEm->Sce_free3 = 0;
  pEm->Timer0 = 0;
  pEm->Timer1 = 0;
  pEm->Root_ck_cnt = pG->Enemy_num & 7;
  pEm->pTbefore_func = 0;
  pEm->pTafter_func = 0;
  pEm->pOn_om = 0;
  Mem_top = PartsWork_set(pEm, Mem_top);
  Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
  Sa_dat_set(pEm, pEm->pSa_dat);
  pG->pFree_work = (uchar *)Mem_top;
  return pEm;
}

void Kill_enemy_work(ENEMY_WORK *pEm) {
  pEm->Be_flg = 0;
  SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
  G.Enemy_num--;
}

void Em_move_tbl_set(void) {
  G.Em_bin_info[0].Id = 0xff;
  G.Em_bin_info[1].Id = 0xff;
  G.Em_ov_mtbl[0][0] = Em110;
  G.Em_ov_mtbl[0][1] = Em110;
  G.Em_ov_mtbl[0][2] = Em110;
  G.Em_ov_mtbl[0][3] = Em110;
  G.Em_ov_mtbl[0][4] = Em110;
  G.Em_ov_mtbl[0][5] = Em110;
  G.Em_ov_mtbl[0][6] = Em110;
  G.Em_ov_mtbl[0][7] = Em110;
  G.Em_ov_mtbl[0][8] = Em110;
  G.Em_ov_mtbl[0][9] = Em110;
  G.Em_ov_mtbl[0][10] = Em110;
  G.Em_ov_mtbl[0][11] = Em110;
  G.Em_ov_mtbl[0][12] = Em110;
  G.Em_ov_mtbl[0][13] = Em110;
  G.Em_ov_mtbl[0][14] = Em110;
  G.Em_ov_mtbl[0][15] = Em110;
  G.Em_ov_mtbl[0][16] = Em120;
  G.Em_ov_mtbl[0][17] = Em121;
  G.Em_ov_mtbl[0][18] = Em122;
  G.Em_ov_mtbl[0][19] = Em123;
  G.Em_ov_mtbl[0][20] = Em124;
  G.Em_ov_mtbl[0][21] = Em125;
  G.Em_ov_mtbl[0][22] = Em126;
  G.Em_ov_mtbl[0][23] = Em127;
  G.Em_ov_mtbl[0][24] = Em128;
  G.Em_ov_mtbl[0][25] = Em129;
  G.Em_ov_mtbl[0][26] = Em12a;
  G.Em_ov_mtbl[0][27] = Em12b;
  G.Em_ov_mtbl[0][28] = Em12c;
  G.Em_ov_mtbl[0][29] = Em12d;
  G.Em_ov_mtbl[0][30] = Em12e;
  G.Em_ov_mtbl[0][31] = Em12f;
  G.Em_ov_mtbl[0][32] = Em130;
  G.Em_ov_mtbl[0][33] = Em131;
  G.Em_ov_mtbl[0][35] = Em133;
  G.Em_ov_mtbl[0][36] = Em134;
  G.Em_ov_mtbl[0][38] = Em136;
  G.Em_ov_mtbl[0][39] = Em137;
  G.Em_ov_mtbl[0][40] = Em138;
  G.Em_ov_mtbl[0][42] = Em13a;
  G.Em_ov_mtbl[0][43] = Em13b;
  G.Em_ov_mtbl[0][46] = Em13e;
  G.Em_ov_mtbl[0][47] = Em13f;
  G.Em_ov_mtbl[1][0] = Em210;
  G.Em_ov_mtbl[1][1] = Em210;
  G.Em_ov_mtbl[1][2] = Em210;
  G.Em_ov_mtbl[1][3] = Em210;
  G.Em_ov_mtbl[1][4] = Em210;
  G.Em_ov_mtbl[1][5] = Em210;
  G.Em_ov_mtbl[1][6] = Em210;
  G.Em_ov_mtbl[1][7] = Em210;
  G.Em_ov_mtbl[1][8] = Em210;
  G.Em_ov_mtbl[1][9] = Em210;
  G.Em_ov_mtbl[1][10] = Em210;
  G.Em_ov_mtbl[1][11] = Em210;
  G.Em_ov_mtbl[1][12] = Em210;
  G.Em_ov_mtbl[1][13] = Em210;
  G.Em_ov_mtbl[1][14] = Em210;
  G.Em_ov_mtbl[1][15] = Em210;
  G.Em_ov_mtbl[1][16] = Em220;
  G.Em_ov_mtbl[1][17] = Em221;
  G.Em_ov_mtbl[1][18] = Em222;
  G.Em_ov_mtbl[1][19] = Em223;
  G.Em_ov_mtbl[1][20] = Em224;
  G.Em_ov_mtbl[0][41] = Em12e;
  G.Em_ov_mtbl[1][21] = Em225;
  G.Em_ov_mtbl[1][22] = Em226;
  G.Em_ov_mtbl[1][23] = Em227;
  G.Em_ov_mtbl[1][24] = Em228;
  G.Em_ov_mtbl[1][25] = Em229;
  G.Em_ov_mtbl[1][26] = Em22a;
  G.Em_ov_mtbl[1][27] = Em22b;
  G.Em_ov_mtbl[1][28] = Em22c;
  G.Em_ov_mtbl[1][29] = Em22d;
  G.Em_ov_mtbl[1][30] = Em22e;
  G.Em_ov_mtbl[1][31] = Em22f;
  G.Em_ov_mtbl[1][32] = Em230;
  G.Em_ov_mtbl[1][33] = Em231;
  G.Em_ov_mtbl[1][35] = Em233;
  G.Em_ov_mtbl[1][36] = Em234;
  G.Em_ov_mtbl[1][38] = Em236;
  G.Em_ov_mtbl[1][39] = Em237;
  G.Em_ov_mtbl[1][40] = Em238;
  G.Em_ov_mtbl[1][42] = Em23a;
  G.Em_ov_mtbl[1][43] = Em23b;
  G.Em_ov_mtbl[1][46] = Em23e;
  G.Em_ov_mtbl[1][41] = Em22e;
  G.Em_ov_mtbl[1][47] = Em23f;
}

ulong Em_bin_unpack(void *pA, void *pB) {
  long *p = pA;
  long *q = pB;
  long Work[0x16];
  ulong n;

  if (p[1]) {
    if (p[1] != p[3] - p[2]) {
      Unzip_init_heap(Work, pZbuf);
      Unzip_inflate(Work, p[0], (void *)q[2], p[1]);
      n = Work[5];
      Unzip_end(Work, 2);
      return n;
    }
    Vram_clr(p[0], (void *)p[2], p[1]);
  }
  return 0;
}

void Em_bin_load(long Id) {
  long n;
  long k;
  long i;
  long Pos;
  long Num;
  ulong *p;
  ulong *q;
  uchar *pRec;
  GLOBAL *pG = &G;

  if (!pG->Em_ov_mtbl[0][Id - 16]) {
    return;
  }
  k = Id;
  if (Id >= 16 && Id < 32) {
    k = 16;
  }
  if (k == 16) {
    for (n = 1; n >= 0; n--) {
      if (pG->Em_bin_info[n].Id == k) {
        pG->Em_bin_info[n].Use = 1;
        pG->Em_move_tbl[Id - 16] = pG->Em_ov_mtbl[n][Id - 16];
        return;
      }
    }
    if (!pG->Em_bin_info[1].Use) {
      n = 1;
    } else if (!pG->Em_bin_info[0].Use) {
      n = 0;
    }
  } else {
    for (n = 0; n < 2; n++) {
      if (pG->Em_bin_info[n].Id == k) {
        pG->Em_bin_info[n].Use = 1;
        return;
      }
    }
    if (!pG->Em_bin_info[0].Use) {
      n = 0;
    } else if (!pG->Em_bin_info[1].Use) {
      n = 1;
    }
  }
  pG->Em_bin_info[n].Use = 1;
  pG->Em_bin_info[n].Id = k;
  pG->Em_move_tbl[Id - 16] = pG->Em_ov_mtbl[n][Id - 16];
  if (k == 0x39) {
    k = 0x2e;
  }
  p = Table0_entry(pEm_bin_blk_tbl[0][k - 16]);
  if (!n) {
    Em_bin_unpack(p, p);
    return;
  }
  q = Table0_entry(pEm_bin_blk_tbl[n][k - 16]);
  if (q[3] != q[2]) {
    Em_bin_unpack(p, q);
    Vram_clr(q[0], pZbuf, q[1]);
    Pos = 0;
    Num = q[1] >> 2;
    pRec = pZbuf;
    for (i = 0; i < Num; i++) {
      Pos += *(ushort *)&pRec[i * 4];
      ((uchar *)q[2])[Pos] = pRec[i * 4 + 2];
    }
  }
}
