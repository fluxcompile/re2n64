#include "common/common.h"
#define F3DEX_GBI_2
#include <PR/mbi.h>

typedef struct {
  long Handle;
  void *pData;
  void *pList;
  void *pData2;
} TEX_SLOT;

typedef struct {
  long Gen;
  long Free;
  long Nodes;
  long unk_c;
  long Count;
  ulong Used[4];
  TEX_SLOT Slot[128];
} TEX_SLOTS;

typedef struct {
  MDL_SUB *pPrim;
  void *pNext;
  void *pWork;
  void *pMtx;
  void *pVtx;
  long Flg;
  long Arg;
} DRAW_NODE;

long Tex_slot_alloc(void *pData);

long Tex_slot_add(void *pData, long a);

typedef struct {
  ushort unk_0;
  ushort W;
  ushort H;
  ushort unk_6;
  ushort Fmt;
  ushort unk_a[3];
  uchar Pal[0x20];
  uchar Img[0x200];
} MD_TEX;

typedef struct {
  uchar Amb[8];
  Light L[3];
  long Num;
} MD_LIGHT;

typedef struct MD_NODE {
  MDL_SUB *pMat;
  struct MD_NODE *pNext;
  MD_LIGHT *pLight;
  uchar *pObj;
  ulong Seg;
  ulong Flags;
} MD_NODE;

typedef struct {
  MD_TEX *pTex0;
  MD_NODE *pHead;
  MD_TEX *pTex1;
  ulong unk_c;
} MD_SLOT;

#define MD_WORDSP(a, b)                                                                                                \
  {                                                                                                                    \
    Gfx *_g = (Gfx *)(pG->pOt0++);                                                                                     \
    _g->words.w0 = (a);                                                                                                \
    _g->words.w1 = (b);                                                                                                \
  }

#define MD_LIGHTS(PRE, MID, POST, NL)                                                                                  \
  if (pNode->pLight && pLast != pNode->pLight) {                                                                       \
    long i;                                                                                                            \
    MD_LIGHT *pL;                                                                                                      \
    long n;                                                                                                            \
    Light *q;                                                                                                          \
    pL = pNode->pLight;                                                                                                \
    n = pL->Num;                                                                                                       \
    i = 1;                                                                                                             \
    q = pL->L;                                                                                                         \
    PRE;                                                                                                               \
    for (;;) {                                                                                                         \
      long k;                                                                                                          \
      if (i > n) break;                                                                                                \
      gSPLight(pG->pOt0++, q, i);                                                                                      \
      i++;                                                                                                             \
      q++;                                                                                                             \
    }                                                                                                                  \
    gSPLight(pG->pOt0++, pL, n + 1);                                                                                   \
    MID;                                                                                                               \
    NL;                                                                                                                \
    POST;                                                                                                              \
  }

static const char Str_TM_RT[] = "TM_RT: Warning: %x vs %x\n";

long Model_draw_flg = 0;
long D_80124834 = -1;
ushort Tex_blend = 0x0000;
uchar D_8012483A = 0x00;
uchar Tex_blend_lod = 127;
long Model_mode = 2;
Lights1 Model_lights = {{{{128, 128, 128}, 0, {128, 128, 128}, 0}}, {{{{0, 0, 0}, 0, {0, 0, 0}, 0, {0, 0, 0}, 0}}}};
TEX_SLOTS Tex_slots = {0};
DRAW_NODE Draw_node[256] = {
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0}
};
ulong D_80126C7C = 0x00000000;
ushort Emd_file_tbl[1184] = {
  0xFFFF, 0x15D9, 0x15DA, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15DF, 0xFFFF, 0x15D9,
  0x15DA, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15E0, 0xFFFF, 0x15E1, 0x15E2, 0x15DB,
  0x15DC, 0x15DD, 0x15DE, 0x15E3, 0xFFFF, 0x15E4, 0x15E5, 0x15DB, 0x15DC, 0x15DD,
  0x15DE, 0x15E6, 0xFFFF, 0x15D9, 0x15DA, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15E7,
  0xFFFF, 0x15D9, 0x15DA, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15E8, 0xFFFF, 0x15E9,
  0x15EA, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15EB, 0xFFFF, 0x15EC, 0x15ED, 0x15DB,
  0x15DC, 0x15DD, 0x15DE, 0x15EE, 0xFFFF, 0x15D9, 0x15DA, 0x15DB, 0x15DC, 0x15DD,
  0x15DE, 0x15EF, 0xFFFF, 0x15EC, 0x15ED, 0x15DB, 0x15DC, 0x15DD, 0x15DE, 0x15EE,
  0xFFFF, 0x15F0, 0x15F1, 0xFFFF, 0xFFFF, 0x15F2, 0x15F3, 0x15F4, 0xFFFF, 0x15F5,
  0x15F6, 0xFFFF, 0xFFFF, 0x15F7, 0x15F8, 0x15F9, 0x0930, 0x15FA, 0x15FB, 0xFFFF,
  0xFFFF, 0x15FC, 0x15FD, 0x15FE, 0xFFFF, 0x15FF, 0x1600, 0xFFFF, 0xFFFF, 0x1601,
  0x1602, 0x1603, 0x0930, 0x1604, 0x1605, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1606,
  0xFFFF, 0x1607, 0x1608, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1609, 0xFFFF, 0x160A,
  0x160B, 0xFFFF, 0xFFFF, 0x160C, 0x160D, 0x160E, 0xFFFF, 0x160F, 0x1610, 0xFFFF,
  0xFFFF, 0x1611, 0x1612, 0x1613, 0x0931, 0x1614, 0x1615, 0xFFFF, 0xFFFF, 0x1616,
  0x1617, 0x1618, 0xFFFF, 0x1619, 0x161A, 0xFFFF, 0xFFFF, 0x15F7, 0x15F8, 0x161B,
  0xFFFF, 0x161C, 0x161D, 0x161E, 0x161F, 0x1620, 0x1621, 0x1622, 0x0932, 0x1623,
  0x1624, 0xFFFF, 0xFFFF, 0x1625, 0x1626, 0x1627, 0xFFFF, 0x1628, 0x1629, 0xFFFF,
  0xFFFF, 0x15F7, 0x15F8, 0x162A, 0xFFFF, 0x162B, 0x162C, 0xFFFF, 0xFFFF, 0x162D,
  0x162E, 0x162F, 0xFFFF, 0x1630, 0x1631, 0xFFFF, 0xFFFF, 0x1632, 0x1633, 0x1634,
  0xFFFF, 0x1635, 0x1636, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1637, 0x0933, 0x1638,
  0x1639, 0xFFFF, 0xFFFF, 0x163A, 0x163B, 0x163C, 0x0934, 0x163D, 0x163E, 0xFFFF,
  0xFFFF, 0x163F, 0x1640, 0x1641, 0x0935, 0x1642, 0x1643, 0xFFFF, 0xFFFF, 0x1644,
  0x1645, 0x1646, 0x0936, 0x1647, 0x1648, 0xFFFF, 0xFFFF, 0x1649, 0x164A, 0x164B,
  0x0937, 0x164C, 0x164D, 0xFFFF, 0xFFFF, 0x164E, 0x164F, 0x1650, 0xFFFF, 0x1651,
  0x1652, 0xFFFF, 0xFFFF, 0x1653, 0x1654, 0x1655, 0xFFFF, 0x1656, 0x1657, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0x1658, 0xFFFF, 0x1630, 0x1631, 0xFFFF, 0xFFFF, 0x1632,
  0x1633, 0x1634, 0xFFFF, 0x1659, 0x165A, 0xFFFF, 0xFFFF, 0x165B, 0x165C, 0x165D,
  0xFFFF, 0x165E, 0x165F, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1660, 0xFFFF, 0x1661,
  0x1662, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1663, 0xFFFF, 0x1664, 0x1665, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0x1666, 0x0938, 0x1667, 0x1668, 0x1669, 0x166A, 0xFFFF,
  0xFFFF, 0x166B, 0xFFFF, 0x166C, 0x166D, 0x166E, 0x166F, 0xFFFF, 0xFFFF, 0x1670,
  0x0938, 0x1667, 0x1668, 0x1669, 0x166A, 0xFFFF, 0xFFFF, 0x1671, 0xFFFF, 0x166C,
  0x166D, 0x166E, 0x166F, 0xFFFF, 0xFFFF, 0x1672, 0x0939, 0x1673, 0x1674, 0x1675,
  0x1676, 0xFFFF, 0xFFFF, 0x1677, 0xFFFF, 0x1678, 0x1679, 0x167A, 0x167B, 0xFFFF,
  0xFFFF, 0x167C, 0x0939, 0x1673, 0x1674, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x1677,
  0xFFFF, 0x167D, 0x167E, 0x167F, 0x1680, 0xFFFF, 0xFFFF, 0x1681, 0xFFFF, 0x1682,
  0x1683, 0x1684, 0x1685, 0xFFFF, 0xFFFF, 0x1686, 0xFFFF, 0x167D, 0x167E, 0x167F,
  0x1680, 0xFFFF, 0xFFFF, 0x1681, 0x092F, 0x1687, 0x1688, 0x15DB, 0x15DC, 0x15DD,
  0x15DE, 0x1689, 0x092F, 0x168A, 0x168B, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x168C,
  0xFFFF, 0x1678, 0x1679, 0x167A, 0x167B, 0xFFFF, 0xFFFF, 0x168D, 0xFFFF, 0x168E,
  0x168F, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x1690, 0xFFFF, 0x1691, 0x1692, 0x1693,
  0x1694, 0xFFFF, 0xFFFF, 0x1695, 0xFFFF, 0x168E, 0x168F, 0x1675, 0x1676, 0xFFFF,
  0xFFFF, 0x1696, 0xFFFF, 0x1691, 0x1692, 0x1693, 0x1694, 0xFFFF, 0xFFFF, 0x1697,
  0xFFFF, 0x168E, 0x168F, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x1698, 0xFFFF, 0x1691,
  0x1692, 0x1693, 0x1694, 0xFFFF, 0xFFFF, 0x1699, 0xFFFF, 0x168E, 0x168F, 0x1675,
  0x1676, 0xFFFF, 0xFFFF, 0x169A, 0xFFFF, 0x15D9, 0x15DA, 0x169B, 0x169C, 0x169D,
  0x169E, 0x15DF, 0xFFFF, 0x15D9, 0x15DA, 0x169B, 0x169C, 0x169D, 0x169E, 0x15E0,
  0xFFFF, 0x15E1, 0x15E2, 0x169B, 0x169C, 0x169D, 0x169E, 0x15E3, 0xFFFF, 0x15E4,
  0x15E5, 0x169B, 0x169C, 0x169D, 0x169E, 0x15E6, 0xFFFF, 0x15D9, 0x15DA, 0x169B,
  0x169C, 0x169D, 0x169E, 0x15E7, 0xFFFF, 0x15D9, 0x15DA, 0x169B, 0x169C, 0x169D,
  0x169E, 0x15E8, 0xFFFF, 0x15E9, 0x15EA, 0x169B, 0x169C, 0x169D, 0x169E, 0x15EB,
  0xFFFF, 0x15EC, 0x15ED, 0x169B, 0x169C, 0x169D, 0x169E, 0x15EE, 0xFFFF, 0x15D9,
  0x15DA, 0x169B, 0x169C, 0x169D, 0x169E, 0x15EF, 0xFFFF, 0x15EC, 0x15ED, 0x169B,
  0x169C, 0x169D, 0x169E, 0x15EE, 0xFFFF, 0x169F, 0x16A0, 0xFFFF, 0xFFFF, 0x16A1,
  0x16A2, 0x15F4, 0xFFFF, 0x15F5, 0x15F6, 0xFFFF, 0xFFFF, 0x16A3, 0x16A4, 0x15F9,
  0x0930, 0x15FA, 0x15FB, 0xFFFF, 0xFFFF, 0x16A5, 0x16A6, 0x15FE, 0xFFFF, 0x15FF,
  0x1600, 0xFFFF, 0xFFFF, 0x16A7, 0x16A8, 0x1603, 0x0930, 0x1604, 0x1605, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0x1606, 0xFFFF, 0x1607, 0x1608, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1609, 0xFFFF, 0x160A, 0x160B, 0xFFFF, 0xFFFF, 0x16A9, 0x16AA, 0x160E,
  0xFFFF, 0x160F, 0x1610, 0xFFFF, 0xFFFF, 0x16AB, 0x16AC, 0x1613, 0x0931, 0x1614,
  0x1615, 0xFFFF, 0xFFFF, 0x16AD, 0x16AE, 0x1618, 0xFFFF, 0x1619, 0x161A, 0xFFFF,
  0xFFFF, 0x16AF, 0x16B0, 0x161B, 0xFFFF, 0x161C, 0x161D, 0x161E, 0x161F, 0x16B1,
  0x16B2, 0x1622, 0x0932, 0x1623, 0x1624, 0xFFFF, 0xFFFF, 0x16B3, 0x16B4, 0x1627,
  0xFFFF, 0x1628, 0x1629, 0xFFFF, 0xFFFF, 0x16A3, 0x16A4, 0x162A, 0xFFFF, 0x162B,
  0x162C, 0xFFFF, 0xFFFF, 0x16B5, 0x16B6, 0x162F, 0xFFFF, 0x1630, 0x1631, 0xFFFF,
  0xFFFF, 0x16B7, 0x16B8, 0x1634, 0xFFFF, 0x1635, 0x1636, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1637, 0x0933, 0x1638, 0x1639, 0xFFFF, 0xFFFF, 0x16B9, 0x16BA, 0x163C,
  0x0934, 0x163D, 0x163E, 0xFFFF, 0xFFFF, 0x16BB, 0x16BC, 0x1641, 0x0935, 0x1642,
  0x1643, 0xFFFF, 0xFFFF, 0x16BD, 0x16BE, 0x1646, 0x0936, 0x1647, 0x1648, 0xFFFF,
  0xFFFF, 0x16BF, 0x16C0, 0x164B, 0x0937, 0x164C, 0x164D, 0xFFFF, 0xFFFF, 0x16C1,
  0x16C2, 0x1650, 0xFFFF, 0x1651, 0x1652, 0xFFFF, 0xFFFF, 0x16C3, 0x16C4, 0x1655,
  0xFFFF, 0x1656, 0x1657, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1658, 0xFFFF, 0x1630,
  0x1631, 0xFFFF, 0xFFFF, 0x16B7, 0x16B8, 0x1634, 0xFFFF, 0x1659, 0x165A, 0xFFFF,
  0xFFFF, 0x16C5, 0x16C6, 0x165D, 0xFFFF, 0x165E, 0x165F, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1660, 0xFFFF, 0x1661, 0x1662, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1663,
  0xFFFF, 0x1664, 0x1665, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1666, 0x0938, 0x1667,
  0x1668, 0x1669, 0x166A, 0xFFFF, 0xFFFF, 0x166B, 0x0938, 0x166C, 0x166D, 0x166E,
  0x166F, 0xFFFF, 0xFFFF, 0x1670, 0xFFFF, 0x1667, 0x1668, 0x1669, 0x166A, 0xFFFF,
  0xFFFF, 0x1671, 0x0938, 0x166C, 0x166D, 0x166E, 0x166F, 0xFFFF, 0xFFFF, 0x1672,
  0x0939, 0x1673, 0x1674, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x1677, 0xFFFF, 0x1678,
  0x1679, 0x167A, 0x167B, 0xFFFF, 0xFFFF, 0x167C, 0xFFFF, 0x167D, 0x167E, 0x167F,
  0x1680, 0xFFFF, 0xFFFF, 0x1681, 0xFFFF, 0x1682, 0x1683, 0x1684, 0x1685, 0xFFFF,
  0xFFFF, 0x16C7, 0xFFFF, 0x167D, 0x167E, 0x167F, 0x1680, 0xFFFF, 0xFFFF, 0x1681,
  0x092F, 0x1687, 0x1688, 0x169B, 0x169C, 0x169D, 0x169E, 0x1689, 0x092F, 0x168A,
  0x168B, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x168C, 0xFFFF, 0x1678, 0x1679, 0x167A,
  0x167B, 0xFFFF, 0xFFFF, 0x168D, 0xFFFF, 0x168E, 0x168F, 0x1675, 0x1676, 0xFFFF,
  0xFFFF, 0x1690, 0xFFFF, 0x1691, 0x1692, 0x1693, 0x1694, 0xFFFF, 0xFFFF, 0x1695,
  0xFFFF, 0x168E, 0x168F, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x1696, 0xFFFF, 0x1691,
  0x1692, 0x1693, 0x1694, 0xFFFF, 0xFFFF, 0x1697, 0xFFFF, 0x168E, 0x168F, 0x1675,
  0x1676, 0xFFFF, 0xFFFF, 0x1698, 0xFFFF, 0x1691, 0x1692, 0x1693, 0x1694, 0xFFFF,
  0xFFFF, 0x1699, 0xFFFF, 0x168E, 0x168F, 0x1675, 0x1676, 0xFFFF, 0xFFFF, 0x169A,
  0x168E, 0x168F, 0x1690, 0x0000, 0x1691, 0x1692, 0x1695, 0x0018, 0x168E, 0x168F,
  0x16C8, 0x0026, 0x1691, 0x1692, 0x16C9, 0x0040, 0x168E, 0x168F, 0x1696, 0x004E,
  0x1691, 0x1692, 0x1697, 0x0066, 0x168E, 0x168F, 0x16CA, 0x0075, 0x1691, 0x1692,
  0x16CB, 0x008F, 0x168E, 0x168F, 0x1698, 0x009E, 0x1691, 0x1692, 0x1699, 0x00AB,
  0x168E, 0x168F, 0x169A, 0x00B9, 0x168E, 0x168F, 0x16CC, 0x00D7, 0x168E, 0x168F,
  0x16CD, 0x0448, 0x166C, 0x166D, 0x16CE, 0x00C7, 0x1678, 0x1679, 0x16CF, 0x00E5,
  0x1675, 0x1676, 0x16D0, 0x044B, 0x16D1, 0x16D2, 0x16D3, 0x044E, 0x16D4, 0x16D5,
  0x16D6, 0x0452, 0xFFFF, 0xFFFF, 0x16D0, 0x044B, 0x16D7, 0x16D8, 0x16D9, 0x0456,
  0x16DA, 0x16DB, 0x16DC, 0x045A, 0x16DD, 0x16DE, 0x16DF, 0x045E, 0x16E0, 0x16E1,
  0x16E2, 0x0462, 0x16E3, 0x16E4, 0x16E5, 0x0466, 0xFFFF, 0xFFFF, 0x16D0, 0x044B,
  0xFFFF, 0xFFFF, 0x16D0, 0x044B, 0xFFFF, 0xFFFF, 0x16D0, 0x044B, 0xFFFF, 0xFFFF,
  0x16D0, 0x044B, 0x16D4, 0x16D5, 0x16E6, 0x047A, 0xFFFF, 0xFFFF, 0x16D0, 0x044B,
  0x16E7, 0x16E8, 0x16E9, 0x046A, 0x16EA, 0x16EB, 0x16EC, 0x046E, 0x16ED, 0x16EE,
  0x16EF, 0x0472, 0x16F0, 0x16F1, 0x16F2, 0x0476, 0x1693, 0x1694, 0x16F3, 0x047E,
  0x16F4, 0x16F5, 0x16F6, 0x0481, 0xFFFF, 0xFFFF, 0x16F3, 0x047E, 0x16F7, 0x16F8,
  0x16F9, 0x0485, 0xFFFF, 0xFFFF, 0x16F3, 0x047E, 0xFFFF, 0xFFFF, 0x16F3, 0x047E,
  0xFFFF, 0xFFFF, 0x16F3, 0x047E, 0xFFFF, 0xFFFF, 0x16F3, 0x047E, 0xFFFF, 0xFFFF,
  0x16F3, 0x047E, 0x16FA, 0x16FB, 0x16FC, 0x0489, 0x16FD, 0x16FE, 0x16FF, 0x04AA,
  0x1700, 0x1701, 0x1702, 0x048D, 0x1703, 0x1704, 0x1705, 0x0491, 0x1706, 0x1707,
  0x1708, 0x0496, 0x1709, 0x170A, 0x170B, 0x049A, 0x170C, 0x170D, 0x170E, 0x049E,
  0xFFFF, 0xFFFF, 0x16F3, 0x047E, 0x170F, 0x1710, 0x1711, 0x04A2, 0x1712, 0x1713,
  0x1714, 0x04A6, 0x1715, 0x1716, 0x16D6, 0x0452, 0x1675, 0x1676, 0x1717, 0x04B1,
  0x16D1, 0x16D2, 0x1718, 0x04B1, 0x16D4, 0x16D5, 0x1719, 0x04B5, 0x16D4, 0x16D5,
  0x1719, 0x04B5, 0x16D7, 0x16D8, 0x171A, 0x04BC, 0x16DA, 0x16DB, 0x171B, 0x04C1,
  0x16DD, 0x16DE, 0x171C, 0x04C5, 0x16E0, 0x16E1, 0x171D, 0x04C9, 0x16E3, 0x16E4,
  0x171E, 0x04CD, 0x166E, 0x166F, 0x171F, 0x04D3, 0x166E, 0x166F, 0x1720, 0x04D3,
  0x167A, 0x167B, 0x1721, 0x0485
};
ushort Emd_tex_tbl[2296] = {
  11, 2, 0x1722, 0x1723, 0x1724, 0x1725, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 0x1722, 0x172D, 0x172E,
  0x1725, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 12, 1, 0x172F, 0x1730, 0x1731, 0x1732, 0x1733, 0x1734,
  0x1735, 0x1736, 0x1737, 0x1738, 0x1739, 0x173A, 12, 2, 0x1722, 0x1723, 0x1724, 0x1725, 0x173B, 0x1726, 0x1727, 0x1728,
  0x1729, 0x172A, 0x172B, 0x172C, 0x1722, 0x172D, 0x172E, 0x1725, 0x173B, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A,
  0x172B, 0x172C, 12, 1, 0x172F, 0x1730, 0x1731, 0x1732, 0x173A, 0x1733, 0x1734, 0x1735, 0x1736, 0x1737, 0x1738, 0x1739,
  11, 2, 0x173C, 0x173D, 0x173E, 0x1725, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 0x1722, 0x172D, 0x172E,
  0x1725, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 13, 1, 0x173F, 0x1740, 0x1741, 0x1731, 0x1732, 0x1733,
  0x1734, 0x1735, 0x1736, 0x1737, 0x1738, 0x1739, 0x173A, 12, 2, 0x173C, 0x173D, 0x173E, 0x1725, 0x173B, 0x1726, 0x1727,
  0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 0x1722, 0x172D, 0x172E, 0x1725, 0x173B, 0x1726, 0x1727, 0x1728, 0x1729,
  0x172A, 0x172B, 0x172C, 13, 1, 0x173F, 0x1740, 0x1741, 0x1731, 0x1732, 0x173A, 0x1733, 0x1734, 0x1735, 0x1736, 0x1737,
  0x1738, 0x1739, 11, 1, 0x1742, 0x1743, 0x1744, 0x1745, 0x1746, 0x1747, 0x1748, 0x1749, 0x174A, 0x174B, 0x174C, 12, 1,
  0x174D, 0x174E, 0x174F, 0x1750, 0x173A, 0x1751, 0x1752, 0x1753, 0x1754, 0x1737, 0x1755, 0x1756, 12, 1, 0x1757, 0x1758,
  0x1759, 0x175A, 0x175B, 0x175C, 0x175D, 0x175E, 0x175F, 0x1760, 0x1761, 0x1762, 14, 1, 0x1763, 0x1764, 0x1765, 0x1766,
  0x1767, 0x1768, 0x1769, 0x176A, 0x176B, 0x176C, 0x176D, 0x176E, 0x176F, 0x1770, 12, 1, 0x1771, 0x1772, 0x1773, 0x1774,
  0x1775, 0x1776, 0x1777, 0x1778, 0x1779, 0x177A, 0x177B, 0x177C, 15, 1, 0x177D, 0x177E, 0x177F, 0x1780, 0x1781, 0x1782,
  0x1783, 0x1784, 0x1785, 0x1786, 0x1787, 0x1788, 0x1789, 0x178A, 0x1770, 13, 1, 0x178B, 0x178C, 0x178D, 0x178E, 0x178F,
  0x1790, 0x1791, 0x1792, 0x1793, 0x1794, 0x1795, 0x1796, 0x1797, 13, 1, 0x178B, 0x178C, 0x178D, 0x178E, 0x178F, 0x1790,
  0x1791, 0x1792, 0x1793, 0x1794, 0x1795, 0x1796, 0x1797, 13, 1, 0x1798, 0x1799, 0x179A, 0x179B, 0x179C, 0x179D, 0x179E,
  0x179F, 0x17A0, 0x17A1, 0x17A2, 0x17A3, 0x17A4, 13, 1, 0x17A5, 0x17A6, 0x17A7, 0x17A8, 0x17A9, 0x17AA, 0x17AB, 0x17AC,
  0x17AD, 0x17AE, 0x17AF, 0x17B0, 0x17B1, 10, 1, 0x17B2, 0x17B3, 0x17B4, 0x17B5, 0x17B6, 0x17B7, 0x17B8, 0x17B9, 0x17BA,
  0x17BB, 15, 1, 0x17BC, 0x17BD, 0x17BE, 0x17BF, 0x17C0, 0x17C1, 0x17C2, 0x17C3, 0x17C4, 0x17C5, 0x17C6, 0x17C7, 0x17C8,
  0x17C9, 0x17CA, 14, 1, 0x17CB, 0x17CC, 0x17CD, 0x17CE, 0x17CF, 0x17D0, 0x17D1, 0x17D2, 0x17D3, 0x17D4, 0x17D5, 0x17D6,
  0x17D7, 0x17D8, 10, 1, 0x17D9, 0x17DA, 0x17DB, 0x17DC, 0x17DD, 0x17DE, 0x17DF, 0x17E0, 0x17E1, 0x17E2, 9, 1, 0x17E3,
  0x17E4, 0x17E5, 0x17E6, 0x17E7, 0x17E8, 0x17E9, 0x17EA, 0x17EB, 10, 1, 0x17B2, 0x17B3, 0x17B4, 0x17B5, 0x17B6, 0x17B7,
  0x17B8, 0x17B9, 0x17BA, 0x17BB, 13, 1, 0x1798, 0x1799, 0x179A, 0x179B, 0x179C, 0x179D, 0x179E, 0x179F, 0x17A0, 0x17A1,
  0x17A2, 0x17A3, 0x17A4, 10, 3, 0x17B2, 0x17B3, 0x17B4, 0x17B5, 0x17B6, 0x17B7, 0x17B8, 0x17B9, 0x17BA, 0x17BB, 0x17EC,
  0x17ED, 0x17EE, 0x17EF, 0x17F0, 0x17F1, 0x17B8, 0x17B9, 0x17F2, 0x17BB, 0x17F3, 0x17F4, 0x17F5, 0x17F6, 0x17F7,
  0x17F8, 0x17B8, 0x17B9, 0x17F9, 0x17BB, 6, 1, 0x17FA, 0x17FB, 0x17FC, 0x17FD, 0x17FE, 0x17FF, 2, 1, 0x1800, 0x1801,
  13, 1, 0x1802, 0x1803, 0x1804, 0x1805, 0x1806, 0x1807, 0x1808, 0x1809, 0x180A, 0x180B, 0x180C, 0x180D, 0x180E, 12, 1,
  0x180F, 0x1810, 0x1811, 0x1812, 0x1813, 0x1814, 0x1815, 0x1816, 0x1817, 0x1818, 0x1819, 0x181A, 14, 1, 0x181B, 0x181C,
  0x181D, 0x181E, 0x181F, 0x1820, 0x1821, 0x1822, 0x1823, 0x1824, 0x1825, 0x1826, 0x1827, 0x1828, 4, 1, 0x1829, 0x182A,
  0x182B, 0x182C, 1, 1, 0x182D, 4, 1, 0x182E, 0x182F, 0x1830, 0x1831, 15, 1, 0x1832, 0x1833, 0x1834, 0x1835, 0x1836,
  0x1837, 0x1838, 0x1839, 0x183A, 0x183B, 0x183C, 0x183D, 0x183E, 0x183F, 0x1840, 2, 1, 0x1841, 0x1842, 10, 1, 0x1843,
  0x1844, 0x1845, 0x1846, 0x1847, 0x1848, 0x1849, 0x184A, 0x184B, 0x184C, 12, 1, 0x184D, 0x184E, 0x184F, 0x1850, 0x1851,
  0x1852, 0x1853, 0x1854, 0x1855, 0x1856, 0x1857, 0x1858, 3, 1, 0x1856, 0x1857, 0x1858, 4, 1, 0x1859, 0x185A, 0x185B,
  0x185C, 12, 1, 0x185D, 0x185E, 0x185F, 0x1860, 0x1861, 0x1862, 0x1863, 0x1864, 0x1865, 0x1866, 0x1867, 0x1868, 1, 1,
  0x1869, 22, 1, 0x186A, 0x186B, 0x186C, 0x186D, 0x186E, 0x186F, 0x1870, 0x1871, 0x1872, 0x1873, 0x1874, 0x1875, 0x1876,
  0x1835, 0x1877, 0x1878, 0x1879, 0x187A, 0x187B, 0x187C, 0x187D, 0x187E, 19, 1, 0x187F, 0x1880, 0x1881, 0x1882, 0x1883,
  0x1884, 0x1885, 0x1886, 0x1887, 0x1888, 0x1875, 0x1876, 0x1835, 0x1889, 0x188A, 0x188B, 0x188C, 0x188D, 0x188E, 19, 1,
  0x188F, 0x1890, 0x1891, 0x1892, 0x1893, 0x1894, 0x1895, 0x1835, 0x1896, 0x1897, 0x1898, 0x1899, 0x189A, 0x189B,
  0x189C, 0x189D, 0x189E, 0x189F, 0x18A0, 18, 1, 0x18A1, 0x18A2, 0x18A3, 0x18A4, 0x18A5, 0x1835, 0x18A6, 0x18A7, 0x18A8,
  0x18A9, 0x18AA, 0x18AB, 0x18AC, 0x18AD, 0x18AE, 0x18AF, 0x18B0, 0x18B1, 12, 1, 0x1835, 0x18B2, 0x18B3, 0x18B4, 0x18B5,
  0x18B6, 0x18B7, 0x18B8, 0x18B9, 0x18BA, 0x18BB, 0x18BC, 1, 1, 0x18BD, 1, 1, 0x18BE, 13, 1, 0x185D, 0x185E, 0x185F,
  0x1860, 0x1861, 0x18BF, 0x18C0, 0x18C1, 0x18C2, 0x18C3, 0x1866, 0x1867, 0x1868, 10, 1, 0x18C4, 0x18C5, 0x18C6, 0x18C7,
  0x18C8, 0x18C9, 0x18CA, 0x18CB, 0x18CC, 0x18CD, 3, 1, 0x18CE, 0x18CF, 0x18D0, 1, 1, 0x18D1, 6, 1, 0x18D2, 0x18D3,
  0x18D4, 0x18D5, 0x18D6, 0x18D7, 15, 2, 0x18D8, 0x18D9, 0x18DA, 0x18DB, 0x18DC, 0x18DD, 0x18DE, 0x18DF, 0x18E0, 0x18E1,
  0x18E2, 0x18E3, 0x18E4, 0x18E5, 0x18E6, 0x18E7, 0x18E8, 0x18E9, 0x18DB, 0x18DC, 0x18DD, 0x18DE, 0x18DF, 0x18E0,
  0x18EA, 0x18E2, 0x18EB, 0x18EC, 0x18E5, 0x18E6, 14, 1, 0x1763, 0x1764, 0x1765, 0x1766, 0x1767, 0x1768, 0x1769, 0x176A,
  0x176B, 0x176C, 0x176D, 0x176E, 0x176F, 0x1770, 15, 2, 0x18D8, 0x18D9, 0x18DA, 0x18DB, 0x18DC, 0x18E8, 0x18DD, 0x18DE,
  0x18DF, 0x18E0, 0x18E1, 0x18E2, 0x18E3, 0x18E4, 0x18E5, 0x18ED, 0x18EE, 0x18EF, 0x18F0, 0x18F1, 0x18E8, 0x18DD,
  0x18DE, 0x18DF, 0x18E0, 0x18EA, 0x18E2, 0x18F2, 0x18F3, 0x18E5, 16, 2, 0x1763, 0x1764, 0x1765, 0x1766, 0x18F4, 0x1767,
  0x1768, 0x1769, 0x176A, 0x176B, 0x176C, 0x176D, 0x176E, 0x176F, 0x18F5, 0x1770, 0x1763, 0x1764, 0x18F6, 0x1766,
  0x18F4, 0x1767, 0x1768, 0x1769, 0x176A, 0x176B, 0x176C, 0x176D, 0x176E, 0x176F, 0x18F5, 0x1770, 11, 2, 0x18F7, 0x18F8,
  0x18F9, 0x18FA, 0x18FB, 0x18FC, 0x18FD, 0x18FE, 0x18FF, 0x1900, 0x1901, 0x1902, 0x1903, 0x1904, 0x18FA, 0x18FB,
  0x18FC, 0x1905, 0x1906, 0x1907, 0x1900, 0x1901, 15, 1, 0x177D, 0x177E, 0x177F, 0x1780, 0x1781, 0x1782, 0x1783, 0x1784,
  0x1785, 0x1786, 0x1787, 0x1788, 0x1789, 0x178A, 0x1770, 11, 2, 0x18F7, 0x18F8, 0x18F9, 0x18FA, 0x18FB, 0x18FC, 0x18FD,
  0x18FE, 0x18FF, 0x1900, 0x1901, 0x1908, 0x1909, 0x190A, 0x18FA, 0x18FB, 0x18FC, 0x190B, 0x190C, 0x190D, 0x1900,
  0x1901, 15, 2, 0x190E, 0x190F, 0x1910, 0x1911, 0x1912, 0x1913, 0x1914, 0x1915, 0x1916, 0x1917, 0x1918, 0x1919, 0x191A,
  0x191B, 0x191C, 0x191D, 0x191E, 0x191F, 0x1911, 0x1912, 0x1913, 0x1914, 0x1915, 0x1920, 0x1917, 0x1921, 0x1919,
  0x1922, 0x191B, 0x191C, 15, 2, 0x190E, 0x190F, 0x1910, 0x1911, 0x1912, 0x1913, 0x1914, 0x1915, 0x1916, 0x1917, 0x1918,
  0x1919, 0x191A, 0x191B, 0x191C, 0x1923, 0x1924, 0x1910, 0x1925, 0x1926, 0x1927, 0x1914, 0x1915, 0x1928, 0x1917,
  0x1918, 0x1919, 0x1929, 0x191B, 0x191C, 11, 2, 0x192A, 0x192B, 0x192C, 0x192D, 0x192E, 0x192F, 0x1930, 0x1931, 0x1932,
  0x1933, 0x1934, 0x192A, 0x192B, 0x192C, 0x192D, 0x192E, 0x1935, 0x1936, 0x1931, 0x1937, 0x1938, 0x1934, 13, 1, 0x1939,
  0x193A, 0x193B, 0x193C, 0x193D, 0x193E, 0x193F, 0x1940, 0x1941, 0x1942, 0x1943, 0x1944, 0x1945, 15, 1, 0x1946, 0x1947,
  0x1780, 0x1781, 0x1782, 0x1783, 0x1784, 0x1785, 0x1786, 0x1787, 0x1788, 0x1789, 0x177F, 0x178A, 0x1770, 11, 1, 0x1722,
  0x1723, 0x1724, 0x1725, 0x1726, 0x1727, 0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 12, 1, 0x172F, 0x1730, 0x1731, 0x1732,
  0x1733, 0x1734, 0x1735, 0x1736, 0x1737, 0x1738, 0x1739, 0x173A, 11, 1, 0x1722, 0x172D, 0x172E, 0x1725, 0x1726, 0x1727,
  0x1728, 0x1729, 0x172A, 0x172B, 0x172C, 12, 1, 0x172F, 0x1730, 0x1731, 0x1732, 0x1733, 0x1734, 0x1735, 0x1736, 0x1737,
  0x1738, 0x1739, 0x173A, 12, 1, 0x174D, 0x174E, 0x174F, 0x1750, 0x173A, 0x1751, 0x1752, 0x1753, 0x1754, 0x1737, 0x1755,
  0x1756, 1, 1, 0x1948, 1, 1, 0x172C, 2, 1, 0x1949, 0x172C, 2, 1, 0x194A, 0x172C, 2, 1, 0x172C, 0x194B, 2, 1, 0x172C,
  0x194C, 2, 1, 0x172C, 0x194C, 2, 1, 0x172C, 0x194D, 2, 1, 0x194E, 0x172C, 2, 1, 0x172C, 0x194F, 2, 1, 0x1950, 0x172C,
  2, 1, 0x172C, 0x1951, 2, 1, 0x1952, 0x172C, 2, 1, 0x1953, 0x172C, 1, 1, 0x1954, 2, 1, 0x1955, 0x1954, 2, 1, 0x1954,
  0x1956, 2, 1, 0x1954, 0x1957, 2, 1, 0x1954, 0x1958, 3, 1, 0x1957, 0x1954, 0x1959, 2, 1, 0x195A, 0x1954, 2, 1, 0x195B,
  0x1954, 2, 1, 0x195C, 0x1954, 2, 1, 0x195D, 0x1954, 2, 1, 0x195E, 0x1954, 2, 1, 0x1954, 0x195F, 1, 1, 0x1960, 2, 1,
  0x1955, 0x1960, 2, 1, 0x1960, 0x1956, 1, 1, 0x1960, 3, 1, 0x1960, 0x194B, 0x1956, 2, 1, 0x1960, 0x194C, 2, 1, 0x1960,
  0x194C, 2, 1, 0x194D, 0x1960, 1, 1, 0x178A, 1, 1, 0x178A, 2, 1, 0x1961, 0x1956, 1, 1, 0x178A, 0, 1, 1, 1, 0x1962, 1,
  1, 0x1963, 4, 1, 0x1964, 0x1965, 0x1966, 0x1967, 1, 1, 0x1968, 5, 1, 0x1969, 0x196A, 0x196B, 0x196C, 0x196D, 5, 1,
  0x196E, 0x196F, 0x1970, 0x1971, 0x1972, 1, 1, 0x1973, 1, 1, 0x1974, 1, 1, 0x1975, 1, 1, 0x1976, 1, 1, 0x1977, 1, 1,
  0x1977, 1, 1, 0x1977, 1, 1, 0x1977, 4, 1, 0x1978, 0x1979, 0x197A, 0x197B, 3, 1, 0x197C, 0x197D, 0x197E, 3, 1, 0x197F,
  0x1980, 0x1981, 1, 1, 0x1982, 1, 1, 0x1982, 1, 1, 0x1983, 1, 1, 0x1984, 1, 1, 0x1985, 2, 1, 0x1986, 0x1987, 2, 1,
  0x1988, 0x1989, 3, 1, 0x198A, 0x198B, 0x198C, 1, 1, 0x198D, 1, 1, 0x198E, 6, 1, 0x1981, 0x198F, 0x1990, 0x1991,
  0x1992, 0x1993, 1, 1, 0x1994, 2, 1, 0x1995, 0x1996, 1, 1, 0x1997, 1, 1, 0x1998, 1, 1, 0x1999, 1, 1, 0x199A, 1, 1,
  0x199B, 1, 1, 0x199C, 1, 1, 0x199D, 3, 1, 0x199D, 0x199E, 0x199F, 1, 1, 0x19A0, 2, 1, 0x19A1, 0x19A2, 11, 1, 0x19A3,
  0x19A4, 0x19A5, 0x19A6, 0x19A7, 0x19A8, 0x19A9, 0x19AA, 0x19AB, 0x19AC, 0x19AD, 1, 1, 0x19AE, 1, 1, 0x19AF, 1, 1,
  0x19B0, 3, 1, 0x19B1, 0x19B2, 0x19B3, 4, 1, 0x19B4, 0x19B5, 0x19B6, 0x19B7, 3, 1, 0x19B8, 0x19B9, 0x19BA, 1, 1,
  0x19BB, 2, 1, 0x19A1, 0x19A2, 1, 1, 0x19BC, 1, 1, 0x19BD, 1, 1, 0x19BD, 2, 1, 0x19BE, 0x19BF, 7, 1, 0x19C0, 0x19C1,
  0x19C2, 0x19C3, 0x19C4, 0x19C5, 0x19C6, 3, 1, 0x19C7, 0x19C8, 0x19C9, 1, 1, 0x19CA, 1, 1, 0x19CB, 2, 1, 0x19CC,
  0x19CD, 1, 1, 0x19CE, 3, 1, 0x19CF, 0x19D0, 0x19D1, 1, 1, 0x19D2, 1, 1, 0x19D2, 1, 1, 0x19D2, 1, 1, 0x19D2, 2, 1,
  0x19D3, 0x19D4, 2, 1, 0x19D5, 0x19D6, 1, 1, 0x19D7, 3, 1, 0x19D8, 0x19D9, 0x19DA, 2, 1, 0x19DB, 0x19DC, 3, 1, 0x19DD,
  0x19DE, 0x19DF, 2, 1, 0x19E0, 0x19E1, 1, 1, 0x1962, 1, 1, 0x19E2, 1, 1, 0x19E3, 1, 1, 0x19E3, 1, 1, 0x19E3, 1, 1,
  0x19E4, 1, 1, 0x19E5, 1, 1, 0x19E6, 5, 1, 0x19E7, 0x19E8, 0x19E9, 0x19EA, 0x19EB, 1, 1, 0x19EC, 1, 1, 0x19ED, 3, 1,
  0x19EE, 0x19EF, 0x19F0, 2, 1, 0x19F1, 0x19F2, 1, 1, 0x19F3, 1, 1, 0x19F4, 1, 1, 0x19F5, 2, 1, 0x19F6, 0x19F7, 1, 1,
  0x19F8, 1, 1, 0x19F9, 2, 1, 0x19FA, 0x19FB, 1, 1, 0x19FC, 1, 1, 0x19FD, 1, 1, 0x1877, 3, 1, 0x199D, 0x19FE, 0x19FF, 1,
  1, 0x1959, 1, 1, 0x1959, 1, 1, 0x1A00, 1, 1, 0x1A01, 1, 1, 0x1A02, 1, 1, 0x1A03, 3, 1, 0x1A04, 0x1A05, 0x1A06, 1, 1,
  0x1A07, 1, 1, 0x1A08, 2, 1, 0x17B8, 0x17B9, 8, 1, 0x1A09, 0x1A0A, 0x1A0B, 0x1A0C, 0x1A0D, 0x1A0E, 0x1A0F, 0x1A10, 1,
  1, 0x1A11, 1, 1, 0x1999, 1, 4, 0x1A12, 0x1A13, 0x1A14, 0x1A15, 1, 1, 0x1A16, 2, 1, 0x1A17, 0x1A18, 1, 1, 0x1A19, 3, 1,
  0x1A1A, 0x1A1B, 0x1A1C, 1, 1, 0x1A1D, 1, 1, 0x1A1E, 0, 1, 6, 1, 0x1A1F, 0x1A20, 0x1A21, 0x1A22, 0x1A23, 0x1A24, 6, 1,
  0x1A25, 0x1A26, 0x1A27, 0x1A28, 0x1A23, 0x1A29, 6, 1, 0x1A2A, 0x1A2B, 0x1A2C, 0x1A2D, 0x1A23, 0x1A2E, 6, 1, 0x1A2F,
  0x1A30, 0x1A31, 0x1A32, 0x1A33, 0x1A34, 9, 1, 0x1A35, 0x1A36, 0x1A37, 0x1A38, 0x1A39, 0x1A3A, 0x1A3B, 0x1A3C, 0x1A3D,
  1, 1, 0x1A3E, 1, 1, 0x1A3E, 1, 1, 0x1A3E, 1, 1, 0x1A3E, 1, 1, 0x1A3F, 1, 1, 0x1A40, 1, 1, 0x1A3F, 1, 1, 0x1A40, 1, 1,
  0x1A40, 1, 1, 0x1A40, 1, 1, 0x1A41, 1, 1, 0x1A42, 1, 1, 0x1A40, 1, 1, 0x1A40, 1, 1, 0x1A40, 1, 1, 0x1A40, 1, 1,
  0x1A43, 1, 1, 0x1A44, 1, 1, 0x1A45, 1, 1, 0x1A46, 1, 1, 0x1A47, 1, 1, 0x1A48, 1, 1, 0x1A49, 1, 1, 0x1A4A, 1, 1,
  0x1A4B, 1, 1, 0x1A4C, 1, 1, 0x1A4D, 1, 1, 0x1A4E, 1, 1, 0x1A4F, 1, 1, 0x1A50, 1, 1, 0x1A51, 1, 1, 0x1A52, 1, 1,
  0x1A53, 1, 1, 0x1A54, 1, 1, 0x1A55, 1, 1, 0x1A56, 1, 1, 0x1A57, 1, 1, 0x1A58, 1, 1, 0x1A59, 1, 1, 0x1A5A, 1, 1,
  0x1A5B, 1, 1, 0x1A5C, 1, 1, 0x19CB, 1, 1, 0x1A5D, 1, 1, 0x1A5E, 1, 1, 0x1A5F, 1, 1, 0x1A60, 1, 1, 0x1A61, 1, 1,
  0x1A62, 1, 1, 0x1A63, 1, 1, 0x1A64, 1, 1, 0x1A65, 1, 1, 0x1A66, 1, 1, 0x1A67, 1, 1, 0x1A68, 1, 1, 0x1A69, 1, 1,
  0x1A6A, 1, 1, 0x1A6B, 1, 1, 0x1A6C, 2, 1, 0x1A6D, 0x1A6E, 2, 1, 0x1A6F, 0x1A6E, 2, 1, 0x1A70, 0x1A6E, 2, 1, 0x1A6D,
  0x1A6E, 2, 1, 0x1A6F, 0x1A6E, 2, 1, 0x1A70, 0x1A6E, 1, 1, 0x1A71, 1, 1, 0x1A72, 1, 1, 0x1A73, 1, 1, 0x1A74, 1, 1,
  0x1A75, 1, 1, 0x1A76, 1, 1, 0x1A77, 1, 1, 0x1A78, 1, 1, 0x1A79, 1, 1, 0x1A7A, 1, 1, 0x1A7B, 1, 1, 0x1A7C, 1, 1,
  0x1A7D, 1, 1, 0x1A7E, 1, 1, 0x1A7F, 1, 1, 0x1A80, 1, 1, 0x1A81, 1, 1, 0x1A82, 1, 1, 0x1A83, 1, 1, 0x1A84, 1, 1,
  0x1A85, 1, 1, 0x1A86, 1, 1, 0x1A87, 4, 1, 0x1A88, 0x1A89, 0x1A8A, 0x1A8B, 4, 1, 0x1A8C, 0x1A8D, 0x1A8E, 0x1A8B, 4, 1,
  0x1A8F, 0x1A90, 0x1A91, 0x1A92, 4, 1, 0x1A93, 0x1A94, 0x1A95, 0x1A8B, 4, 1, 0x1A96, 0x1A97, 0x1A98, 0x1A99, 4, 1,
  0x1A9A, 0x1A9B, 0x1A9C, 0x1A8B, 4, 1, 0x1A9D, 0x1A9E, 0x1A9F, 0x1AA0, 5, 1, 0x1AA1, 0x1AA2, 0x1AA3, 0x1AA4, 0x1AA5, 4,
  1, 0x1AA6, 0x1AA7, 0x1AA8, 0x1AA9, 4, 1, 0x1AAA, 0x1AAB, 0x1AAC, 0x1AAD, 4, 1, 0x1AAE, 0x1AAF, 0x1AB0, 0x1AB1, 4, 1,
  0x1AB2, 0x1AB3, 0x1AB4, 0x1AB5, 5, 1, 0x1AB6, 0x1AB7, 0x1AB8, 0x1AB9, 0x1A92, 4, 1, 0x1ABA, 0x1ABB, 0x1ABC, 0x1AA9, 5,
  1, 0x1ABD, 0x1ABE, 0x1ABF, 0x1AC0, 0x1AAD, 3, 1, 0x1AC1, 0x1AC2, 0x1AC3, 3, 1, 0x1AC4, 0x1AC5, 0x1AC6, 3, 1, 0x1AC7,
  0x1AC8, 0x1AC9, 3, 1, 0x1ACA, 0x1ACB, 0x1ACC, 4, 1, 0x1ACD, 0x1ACE, 0x1ACF, 0x1AD0, 2, 1, 0x1AD1, 0x1AD2, 7, 1,
  0x1AD3, 0x1AD4, 0x1AD5, 0x1AD6, 0x1AD7, 0x1AD8, 0x1AD9, 3, 1, 0x1ADA, 0x1ADB, 0x1ADC, 2, 1, 0x1ADD, 0x1ADE, 1, 1,
  0x1ADF, 4, 1, 0x1AE0, 0x1AE1, 0x1AE2, 0x1AB5, 2, 1, 0x1AE3, 0x1AE4, 3, 1, 0x1AE5, 0x1AE6, 0x1AE7, 5, 1, 0x1AE8,
  0x1AE9, 0x1AEA, 0x1AEB, 0x1AEC, 1, 1, 0x1AED, 4, 1, 0x1AEE, 0x1AEF, 0x1AF0, 0x1AF1, 4, 1, 0x1AF2, 0x1AF3, 0x1AF4,
  0x1AF5, 4, 1, 0x1AF6, 0x1AF7, 0x1AF8, 0x1AF9, 5, 1, 0x1AFA, 0x1AFB, 0x1AFC, 0x1AFD, 0x1AFE, 5, 1, 0x1AFF, 0x1B00,
  0x1B01, 0x1B02, 0x1B03, 5, 1, 0x1B04, 0x1B05, 0x1B06, 0x1B07, 0x1B08, 5, 1, 0x1B09, 0x1B0A, 0x1B0B, 0x1B0C, 0x1B0D, 4,
  1, 0x1B0E, 0x1B0F, 0x1B10, 0x1B11, 5, 1, 0x1B12, 0x1B13, 0x1B14, 0x1B15, 0x1B16, 4, 1, 0x1B17, 0x1B18, 0x1B19, 0x1B1A,
  7, 1, 0x1B1B, 0x1B1C, 0x1B1D, 0x1B1E, 0x1B1F, 0x1B20, 0x1AD9, 6, 1, 0x1B21, 0x1B22, 0x1B23, 0x1B24, 0x1B25, 0x1B26, 2,
  1, 0x19F8, 0x1B27, 5, 1, 0x1B28, 0x1B29, 0x1B2A, 0x1B08, 0x1B2B, 2, 1, 0x1B2C, 0x1B2D, 6, 1, 0x1B2E, 0x1B2F, 0x1B30,
  0x1B31, 0x1B32, 0x1B08, 10, 1, 0x1B33, 0x1B34, 0x1B35, 0x1B36, 0x1B37, 0x1B38, 0x1B39, 0x1B3A, 0x1B3B, 0x1B3C, 4, 1,
  0x1B3D, 0x1B3E, 0x1B3F, 0x1AF5, 0, 0, 0, 0
};

void Tex_slot_init(void) {
  long i;

  for (i = 0; i < 128; i++) {
    Tex_slots.Slot[i].Handle = 0;
    Tex_slots.Slot[i].pData = (void *)(i + 1);
    Tex_slots.Slot[i].pList = 0;
  }
  Tex_slots.Slot[0].pData = 0;
  Tex_slots.Used[0] = 1;
  for (i = 1; i < 4; i++) {
    Tex_slots.Used[i] = 0;
  }
  Tex_slots.Count = 0;
  Tex_slots.Slot[127].pData = 0;
  Tex_slots.Gen = 0;
  Tex_slots.Free = 1;
}

long Tex_slot_alloc(void *pData) {
  TEX_SLOTS *t;
  long n;
  ulong Mask;

  Mask = __osDisableInt();
  t = &Tex_slots;
  n = t->Free;
  if (n >= 0) {
    t->Free = (long)t->Slot[n].pData;
  }
  __osRestoreInt(Mask);
  t->Used[n >> 5] |= 1 << (n & 0x1f);
  t->Slot[n].pData = pData;
  t->Slot[n].pData2 = 0;
  t->Slot[n].pList = 0;
  t->Slot[n].Handle = n | (t->Gen++ << 8);
  t->Count++;
  return t->Slot[n].Handle;
}

long Tex_slot_add(void *pData, long a) {
  TEX_SLOTS *t;
  long n;
  ulong Mask;

  Mask = __osDisableInt();
  t = &Tex_slots;
  n = t->Free;
  if (n >= 0) {
    t->Free = (long)t->Slot[n].pData;
  }
  __osRestoreInt(Mask);
  t->Used[n >> 5] |= 1 << (n & 0x1f);
  t->Slot[n].pData = pData;
  t->Slot[n].pData2 = a;
  t->Slot[n].pList = 0;
  t->Slot[n].Handle = n | (t->Gen++ << 8);
  t->Count++;
  return t->Slot[n].Handle;
}

void Tex_slot_free(long Handle) {
  TEX_SLOTS *t;
  TEX_SLOT *pS;
  ulong n;
  ulong Mask;

  n = Handle & 0x7f;
  t = &Tex_slots;
  pS = &t->Slot[n];
  if (pS->Handle == Handle) {
    t->Used[n >> 5] &= ~(1 << (Handle & 0x1f));
    Mask = __osDisableInt();
    pS->pData = (void *)t->Free;
    t->Free = n;
    t->Count--;
    __osRestoreInt(Mask);
  }
}

void Tex_slot_free_range(void *pLo, void *pHi, long a2) {
  TEX_SLOTS *t;
  TEX_SLOT *s;
  TEX_SLOT *pLast;
  long Head;
  long i;
  ulong Mask;
  ulong Nb;

  t = &Tex_slots;
  s = t->Slot;
  pLast = 0;
  Head = -1;
  for (i = 0; i < 128; i++, s++) {
    if ((t->Used[i >> 5] & (1 << (i & 0x1f))) | ((ushort)(1 << (i & 0x1f)) >> 16)) {
      if (s->pData >= pLo) {
        Nb = ~(1 << (i & 0x1f));
        if (s->pData < pHi) {
          Mask = s->Handle;
          s->pData = (void *)Head;
          Head = i;
          do { } while (0);
          s->Handle = Mask | 0xff;
          t->Used[i >> 5] &= Nb;
          if (!pLast) {
            pLast = s;
          }
          Tex_slots.Count--;
        }
      }
    }
  }
  if (Head >= 0) {
    Mask = __osDisableInt();
    pLast->pData = (void *)t->Free;
    t->Free = Head;
    __osRestoreInt(Mask);
  }
}

void SortGT4_neo(PARTS_W *pP, MODEL_GFX *pW, long Arg) {
  MDL_ENT *pMd;
  long n;
  TEX_SLOTS *t;
  MDL_SUB *pPrim;
  TEX_SLOT *pS;
  DRAW_NODE *pN;
  long i;
  ulong h;

  t = &Tex_slots;
  pMd = (MDL_ENT *)pP->pModel;
  n = pMd->Num;
  if ((pP->Be_flg & PARTS_BOMB) && pMd->pSub2 && pW->pVtx) {
    pPrim = pMd->pSub2;
  } else {
    pPrim = ((MDL_ENT *)pP->pModel)->pSub;
  }
  while (1) {
    if (--n == -1) {
      break;
    }
    i = pPrim->pCol->Tex_no;
    pS = &t->Slot[0];
    if (i >= 0 && pP->pHandle) {
      h = ((ulong *)pP->pHandle)[i];
      pS = &t->Slot[h & 0x7f];
      if (h != pS->Handle) {
        __asm__ volatile("break 0");
      }
    }
    pN = &Draw_node[t->Nodes++];
    pN->pNext = pS->pList;
    pS->pList = pN;
    pN->pPrim = pPrim;
    pN->pWork = pW;
    pN->pMtx = pP->Mtx0;
    if ((pP->Be_flg & PARTS_BOMB) && ((MDL_ENT *)pP->pModel)->pSub2 && pW->pVtx) {
      pN->pVtx = (uchar *)pW->pVtx + pPrim->Vtx * 16;
    } else {
      pN->pVtx = 0;
    }
    if (pP->Poly_rgba > 0 && pP->Poly_rgba < 0xffffffff) {
      pN->Flg = Model_draw_flg | MDRAWF_POLY_RGBA;
    } else {
      pN->Flg = Model_draw_flg;
    }
    pN->Arg = Arg;
    pPrim++;
  }
}

void Model_draw_add(uchar *pM) {
  TEX_SLOTS *t;
  MDL_ENT *pTmd;
  MDL_SUB *pPart;
  long n;
  long Flg;
  long Flg2;

  t = &Tex_slots;
  Flg = Model_draw_flg;
  Flg2 = Flg | MDRAWF_POLY_RGBA;
  pTmd = *(MDL_ENT **)(pM + 0x60);
  n = pTmd->Num;
  pPart = pTmd->pSub;
  for (;;) {
    DRAW_NODE *e;
    long Idx;
    TEX_SLOT *s;

    if (--n == -1) {
      break;
    }
    Idx = pPart->pCol->Tex_no;
    s = t->Slot;
    if (Idx >= 0 && *(ulong **)(pM + 0x44)) {
      s = &t->Slot[(*(ulong **)(pM + 0x44))[Idx] & 0x7f];
    }
    e = &Draw_node[t->Nodes++];
    e->pNext = s->pList;
    s->pList = e;
    e->pPrim = pPart;
    e->pWork = pM;
    e->pMtx = pM;
    e->pVtx = 0;
    if ((ulong)(*(long *)(pM + 0x64) - 1) < 0xfffffffe) {
      e->Flg = Flg2;
    } else {
      e->Flg = Flg;
    }
    pPart++;
  }
}

void Model_draw_clear(void) {
  uchar *p = (uchar *)&Tex_slots;
  uchar *q;
  long i;

  q = p + 0x24;
  Model_mode = 2;
  *(long *)(p + 8) = 0;
  for (i = 127; i != -1; i--) {
    *(long *)(q + 8) = 0;
    q += 0x10;
  }
  Model_draw_flg = 0;
  D_80124834 = -1;
}

void Model_draw_flush(void) {
  GLOBAL *pG;
  TEX_SLOTS *t;
  GEOM *pV;
  long Cnt;
  MD_LIGHT *pLast;
  ulong Cull;
  ulong Soft;
  long Pass;
  long Tile;
  long Mode;
  long Used;
  MD_NODE *pNode;
  MD_TEX *p;
  long Ms;
  long Mt;
  long Cm;
  long v;
  ulong w;

  pG = &G;
  pLast = NULL;
  Cull = 0;
  t = &Tex_slots;
  pV = &Geom;
  pNode = t->Slot[0].pList;
  gSPSetLights1(pG->pOt0++, Model_lights);
  gSPClipRatio(pG->pOt0++, FRUSTRATIO_6);
  if (pNode) {
    gDPPipeSync(pG->pOt0++);
    gSPClearGeometryMode(pG->pOt0++,
                         G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                         G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gSPTexture(pG->pOt0++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetCombineLERP(pG->pOt0++, PRIMITIVE, ENVIRONMENT, SHADE, ENVIRONMENT, 0, 0, 0, ENVIRONMENT, PRIMITIVE,
                      ENVIRONMENT, SHADE, ENVIRONMENT, 0, 0, 0, ENVIRONMENT);
    gSPClearGeometryMode(pG->pOt0++,
                         G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                         G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    if (pV->Zbuf) {
      gSPSetGeometryMode(pG->pOt0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
      gDPSetRenderMode(pG->pOt0++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    } else {
      gSPSetGeometryMode(pG->pOt0++, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
      gDPSetRenderMode(pG->pOt0++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    }
    gDPSetCycleType(pG->pOt0++, G_CYC_1CYCLE);
    while (1) {
      MDL_COL *pCol;

      if (!pNode) {
        break;
      }
      pCol = pNode->pMat->pCol;
      gDPPipeSync(pG->pOt0++);
      MD_LIGHTS((void)0, pLast = pNode->pLight, (void)0, gSPNumLights(pG->pOt0++, n));
      gDPSetPrimColor(pG->pOt0++, 0, 0, pCol->Prim[0], pCol->Prim[1], pCol->Prim[2], pCol->Prim[3]);
      gDPSetEnvColor(pG->pOt0++, pCol->Env[0], pCol->Env[1], pCol->Env[2], pCol->Env[3]);
      gSPMatrix(pG->pOt0++, ((MODEL_GFX *)pNode->pObj)->Mtx1, G_MTX_PUSH);
      if (pNode->Seg) {
        gSPSegment(pG->pOt0++, 2, pNode->Seg);
      } else {
        gSPSegment(pG->pOt0++, 2, pNode->pMat->pVtx);
      }
      gSPDisplayList(pG->pOt0++, pNode->pMat->pDl);
      gSPPopMatrix(pG->pOt0++, G_MTX_MODELVIEW);
      pNode = pNode->pNext;
    }
  }
  gDPPipeSync(pG->pOt0++);
  gSPTexture(pG->pOt0++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
  gDPSetTexturePersp(pG->pOt0++, G_TP_PERSP);
  gDPSetAlphaCompare(pG->pOt0++, G_AC_NONE);
  gDPSetTextureFilter(pG->pOt0++, G_TF_BILERP);
  gDPSetTextureDetail(pG->pOt0++, G_TD_CLAMP);
  gDPSetTextureConvert(pG->pOt0++, G_TC_FILT);
  gDPSetTextureLOD(pG->pOt0++, G_TL_TILE);
  gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
  gDPSetCycleType(pG->pOt0++, G_CYC_1CYCLE);
  Mode = 0;
  w = 0xdb020000;
  Pass = 0;
  while (1) {
    long Cnt2;
    if (Pass >= 2) {
      break;
    }
    Soft ^= 0xf3000000;
    gSPClearGeometryMode(pG->pOt0++,
                         G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                         G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    if (Pass == 0) {
      if (pV->Alt) {
        gDPSetCombineLERP(pG->pOt0++, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
      } else {
        gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
      }
      if (pV->Zbuf) {
        gSPSetGeometryMode(pG->pOt0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        gDPSetRenderMode(pG->pOt0++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
      } else {
        gSPSetGeometryMode(pG->pOt0++, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        gDPSetRenderMode(pG->pOt0++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
      }
    } else {
      if (pV->Alt) {
        gDPSetCombineLERP(pG->pOt0++, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
      } else {
        gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
      }
      if (pV->Zbuf) {
        gSPSetGeometryMode(pG->pOt0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
      } else {
        gSPSetGeometryMode(pG->pOt0++, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
      }
    }
    {
    ulong *pBits;
    ulong Word;
    ulong Mask;
    MD_SLOT *pSlot;
    Soft = 1;
    Cnt = 0x7e;
    Word = t->Used[0];
    pBits = &t->Used[1];
    Mask = 2;
    pSlot = (MD_SLOT *)&t->Slot[1].pData;
    while (1) {
      long Cnt3;
      if (--Cnt == -1) {
        break;
      }
      if (!Mask) {
        Mask = 1;
        Word = *pBits++;
      }
      if (Word & Mask) {
        pNode = pSlot->pHead;
        if (pNode) {
          if (pNode->Flags & MDRAWF_TEX_WRAP) {
            Cm = (ushort)(long)pNode >> 16;
          } else {
            Cm = 2;
          }
          if (Pass == 1) {
            MD_WORDSP(0xe200001c, 0x404a70);
          }
          if (pNode->Flags & MDRAWF_POINT_FILTER) {
            gDPSetTextureFilter(pG->pOt0++, G_TF_POINT);
          } else {
            gDPSetTextureFilter(pG->pOt0++, G_TF_BILERP);
          }
          p = pSlot->pTex0;
          Used = 0;
          if ((Pass == 0 && p->Fmt < 5) || (Pass == 1 && p->Fmt >= 5)) {
            Tile = 0;
            while (1) {
              long Tm;
              if (Tile >= 2) {
                break;
              }
              Tm = Tile << 7;
              if (Tile) {
                p = pSlot->pTex1;
              } else {
                p = pSlot->pTex0;
              }
              if (!p) {
                goto next_tile;
              }
              Used++;
              Ms = 0;
              for (v = p->W, v >>= 1; v; v >>= 1) {
                Ms++;
              }
              Mt = 0;
              for (v = p->H, v >>= 1; v; v >>= 1) {
                Mt++;
              }
              gDPPipeSync(pG->pOt0++);
              if (p->Fmt == 1 || p->Fmt == 7) {
                gDPSetTextureLUT(pG->pOt0++, G_TT_RGBA16);
                gDPLoadTLUT_pal16(pG->pOt0++, Tile, p->Pal);
                gDPLoadMultiBlock_4b(pG->pOt0++, p->Pal + 0x20, Tm, Tile, G_IM_FMT_CI, p->W, p->H, Tile, Cm, Cm, Ms, Mt,
                                     8 - Ms,
                                     8 - Mt);
              } else if (p->Fmt == 2 || p->Fmt == 8) {
                gDPSetTextureLUT(pG->pOt0++, G_TT_RGBA16);
                gDPLoadTLUT_pal256(pG->pOt0++, p->Pal);
                gDPLoadMultiBlock(pG->pOt0++, p->Pal + 0x200, Tm, Tile, G_IM_FMT_CI, G_IM_SIZ_8b, p->W, p->H, 0, Cm, Cm,
                                  Ms, Mt,
                                  8 - Ms, 8 - Mt);
              } else if (p->Fmt == 6) {
                gDPSetTextureLUT(pG->pOt0++, G_TT_NONE);
                gDPLoadMultiBlock_4b(pG->pOt0++, p->Pal, Tm, Tile, G_IM_FMT_IA, p->W, p->H, 0, Cm, Cm, Ms, Mt, 8 - Ms,
                                     8 - Mt);
              } else if (p->Fmt == 9) {
                gDPSetTextureLUT(pG->pOt0++, G_TT_NONE);
                gDPLoadMultiBlock(pG->pOt0++, p->Pal, Tm, Tile, G_IM_FMT_IA, G_IM_SIZ_8b, p->W, p->H, 0, Cm, Cm, Ms, Mt,
                                  8 - Ms,
                                  8 - Mt);
              } else if (p->Fmt == 5) {
                gDPSetTextureLUT(pG->pOt0++, G_TT_NONE);
                gDPLoadMultiBlock(pG->pOt0++, p->Pal, Tm, Tile, G_IM_FMT_RGBA, G_IM_SIZ_32b, p->W, p->H, 0, Cm, Cm, Ms,
                                  Mt, 8 - Ms,
                                  8 - Mt);
              } else {
                gDPSetTextureLUT(pG->pOt0++, G_TT_NONE);
                gDPLoadMultiBlock(pG->pOt0++, p->Pal, Tm, Tile, G_IM_FMT_RGBA, G_IM_SIZ_16b, p->W, p->H, 0, Cm, Cm, Ms,
                                  Mt, 8 - Ms,
                                  8 - Mt);
              }
            next_tile:
              Tile++;
            }
            if (Used == 2) {
              gDPSetCycleType(pG->pOt0++, G_CYC_2CYCLE);
              gDPSetCombineLERP(pG->pOt0++, TEXEL0, TEXEL1, PRIM_LOD_FRAC, TEXEL1, 0, 0, 0, 0, COMBINED, 0, SHADE, 0,
                                0, 0, 0, TEXEL0);
              gDPSetRenderMode(pG->pOt0++, G_RM_PASS, G_RM_ZB_OPA_SURF2);
              gSPTexture(pG->pOt0++, 0x8000, 0x8000, 1, G_TX_RENDERTILE, G_ON);
            }
            while (1) {
              ulong c, d;
              if (!pNode) {
                break;
              }
              c = pNode->Flags & MDRAWF_MIRROR;
              if (Cull != c) {
                Cull = c;
                gSPMatrix(G.pOt0++, pV->Persp, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                if (Cull) {
                  gSPClearGeometryMode(G.pOt0++, G_CULL_BACK);
                  gSPSetGeometryMode(pG->pOt0++, G_CULL_FRONT);
                  gSPMatrix(G.pOt0++, Geom.Mws_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
                } else {
                  gSPClearGeometryMode(G.pOt0++, G_CULL_FRONT);
                  gSPSetGeometryMode(pG->pOt0++, G_CULL_BACK);
                  gSPMatrix(G.pOt0++, Geom.Ws_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
                }
              }
              if (pNode->Flags & MDRAWF_POLY_RGBA) {
                if (Mode != 3) {
                  MD_WORDSP(0xfa0000ff, ((MODEL_GFX *)pNode->pObj)->Poly_rgba);
                }
              } else if (Used == 2) {
                if (Mode != Used) {
                  gDPSetPrimColor(pG->pOt0++, 0, Tex_blend_lod, Tex_blend_lod, Tex_blend_lod, Tex_blend_lod,
                                  Tex_blend_lod);
                }
              } else {
                if (Mode != 1) {
                  gDPSetPrimColor(pG->pOt0++, 0, 255, 0xff, 0xff, 0xff, 0xff);
                }
              }
              d = !(pNode->Flags & (MDRAWF_TEX_WRAP | MDRAWF_NO_LIGHT | MDRAWF_POLY_RGBA));
              if (Soft != d) {
                Soft = d;
                if (Soft) {
                  gSPSetGeometryMode(pG->pOt0++, G_LIGHTING);
                  if (pV->Alt) {
                    gDPSetCombineLERP(pG->pOt0++, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
                  } else {
                    gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                  }
                } else {
                  gSPClearGeometryMode(pG->pOt0++, G_LIGHTING);
                  gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
                }
              }
              gDPPipeSync(pG->pOt0++);
              MD_LIGHTS(MD_WORDSP(w, n*24), (void)0, pLast = pNode->pLight, MD_WORDSP(w, n*24));
              gSPMatrix(pG->pOt0++, ((MODEL_GFX *)pNode->pObj)->Mtx1, G_MTX_PUSH);
              if (pNode->Seg) {
                gSPSegment(pG->pOt0++, 2, pNode->Seg);
              } else {
                gSPSegment(pG->pOt0++, 2, pNode->pMat->pVtx);
              }
              gSPDisplayList(pG->pOt0++, pNode->pMat->pDl);
              gSPPopMatrix(pG->pOt0++, G_MTX_MODELVIEW);
              pNode = pNode->pNext;
            }
            if (Used == 2) {
              gDPPipeSync(pG->pOt0++);
              gDPSetCycleType(pG->pOt0++, G_CYC_1CYCLE);
              if (pV->Alt) {
                gDPSetCombineLERP(pG->pOt0++, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
              } else {
                gDPSetCombineMode(pG->pOt0++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
              }
              gSPTexture(pG->pOt0++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
            }
          }
        }
      }
      pSlot++;
      Mask <<= 1;
    }
    }
    do {
      Pass++;
    } while (0);
  }
}

uchar *PresetObjectGT3_neo(uchar *pBuf, void ***ppTex, long **ppHandle, long Id, MODEL_GFX *pW) {
  ushort *p;
  ushort W;
  ushort H;
  void **pTex;
  long *pHandle;
  long x;
  long y;
  long k;
  long n;
  ushort c;

  pBuf = (uchar *)(((ulong)pBuf + 3) & ~3);
  if (Id < 0) {
    goto none;
  }
  p = &Emd_tex_tbl[Id];
  W = *p++;
  H = *p++;
  if (pW) {
    pW->Tex_w = W;
    pW->Tex_h = H;
  }
  if (!W) {
  none:
    *ppTex = 0;
    *ppHandle = 0;
    return pBuf;
  }
  pTex = (void **)pBuf;
  *ppTex = pTex;
  n = W * H;
  pBuf += n * 4;
  pHandle = (long *)pBuf;
  *ppHandle = pHandle;
  pBuf += n * 4;
  y = 0;
  while (1) {
    if (y >= H) {
      break;
    }
    x = 0;
    while (1) {
      if (x >= W) {
        break;
      }
      c = *p;
      if (c == 0x1835) {
        Me_tex_no = x;
      }
      if (y > 0) {
        k = 0;
        while (1) {
          if (k >= y) {
            break;
          }
          if (c == *(p - W * (k + 1))) {
            *pTex = pTex[-(W * (k + 1))];
            *pHandle = pHandle[-(W * (k + 1))];
            goto next;
          }
          k++;
        }
      }
      pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
      *pTex = pBuf;
      pBuf += File_read(*p, pBuf, 1, "T64");
      *pHandle = Tex_slot_alloc(*pTex);
    next:
      p++;
      pTex++;
      pHandle++;
      x++;
    }
    y++;
  }
  return (uchar *)(((ulong)pBuf + 7) & ~7);
}

uchar *Emd_tex_load(uchar *pBuf, void ***ppTex, long **ppHandle, long Id, MODEL_GFX *pW) {
  ushort *p;
  ushort *q;
  ushort W;
  ushort H;
  void **pTex;
  long *pHandle;
  long x;
  uchar *pSub;

  pBuf = (uchar *)(((ulong)pBuf + 3) & ~3);
  if (Id < 0) {
    goto none;
  }
  p = &Emd_tex_tbl[Id];
  W = *p++;
  H = *p++;
  if (H != 2) {
    return PresetObjectGT3_neo(pBuf, ppTex, ppHandle, Id, pW);
  }
  if (pW) {
    pW->Tex_w = W;
    pW->Tex_h = H;
  }
  if (!W) {
  none:
    *ppTex = 0;
    *ppHandle = 0;
    return pBuf;
  }
  pTex = (void **)pBuf;
  *ppTex = pTex;
  pBuf += W * 4;
  pHandle = (long *)pBuf;
  *ppHandle = pHandle;
  pBuf += W * 4;
  q = p + W;
  x = 0;
  while (1) {
    if (x >= W) {
      break;
    }
    if (*p == *q) {
      pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
      *pTex = pBuf;
      pBuf += File_read(*p, pBuf, 1, "T64");
      *pHandle = Tex_slot_alloc(*pTex);
    } else {
      pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
      *pTex = pBuf;
      pBuf += File_read(*p, pBuf, 1, "T64");
      pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
      pSub = pBuf;
      pBuf += File_read(*q, pBuf, 1, "T64");
      *pHandle = Tex_slot_add(*pTex, (long)pSub);
    }
    p++;
    q++;
    pTex++;
    pHandle++;
    x++;
  }
  return (uchar *)(((ulong)pBuf + 7) & ~7);
}

long Mapping_tmd(MODEL_GFX *pGw, long Clut) {
  long Max;
  long Count;
  long nGroup;
  MDL_ENT *pGroup;
  long Limit;
  long n;
  MDL_SUB *pObj;
  MDL_COL *pInfo;
  long k;

  Max = 0;
  nGroup = ((MDL_GRP *)pGw->pTmd)->Num;
  pGroup = ((MDL_GRP *)pGw->pTmd)->pEnt;
  Count = 0;
  if (Clut < 0) {
    Limit = -1;
  } else {
    k = Clut * 2;
    Limit = *(ushort *)((uchar *)Emd_tex_tbl + k);
  }
  while (1) {
    if (--nGroup == -1) {
      break;
    }
    pObj = pGroup->pSub;
    n = pGroup->Num;
    while (1) {
      if (--n == -1) {
        break;
      }
      pInfo = pObj->pCol;
      if (pInfo->Tex_no >= Limit) {
        Count++;
        pInfo->Tex_no = -1;
      }
      if (Max < pInfo->Tex_no) {
        Max = pInfo->Tex_no;
      }
      pObj++;
    }
    pGroup++;
  }
  return Count;
}

void Om_tex_tbl_set(MODEL_GFX *pGw, PARTS_W *pP, long n) {
  if (n < pGw->Tex_h) {
    pP->pTex = (ulong)((long *)pGw->pTex + n * pGw->Tex_w);
    pP->pHandle = (ulong)((long *)pGw->pHandle + n * pGw->Tex_w);
  }
}

void Tex_tbl_set(ENEMY_WORK *pEm, PARTS_W *pP, long n) {
  if (n < pEm->Gw.Tex_h) {
    pP->pTex = (ulong)((long *)pEm->Gw.pTex + n * pEm->Gw.Tex_w);
    pP->pHandle = (ulong)((long *)pEm->Gw.pHandle + n * pEm->Gw.Tex_w);
  }
}
