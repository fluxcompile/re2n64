#include "common/common.h"
#include "block0/st_work.h"
#include "block0/stage.h"
#include "block0/n64gfx.h"

extern TEX_HDR Status_parts_img;
extern TEX_HDR Status_img;

typedef struct ECG_POINT {
  uchar Y;
  uchar H;
} ECG_POINT;
extern uchar Item_img[];
extern short f_x;
extern short f_y;
extern short xx;
extern short yy;
extern TEX_HDR File_img;

extern MDL_GRP *pFile_tag_sel;
extern MDL_GRP *pFile_tag;

SPRT *print_num(SPRT *sp, ulong in, ulong pos, ulong mode);

/* setSemiTrans: the code byte 2 when on */
void setSemiTrans_line(void *p, ushort On);
void setRGB0_line(void *p, long r, long g, long b);

void setUVWH_sprt(void *p, long u, long v, long w, long h);
unsigned long (*Gfx_tile(unsigned long (*pDl)[2], void *pItem))[2];
unsigned long (*Gfx_sprite(unsigned long (*pDl)[2], void *pItem, ulong, ulong))[2];

extern ulong D_800DF6B0[];

typedef struct {
  uchar Col[3];
  uchar p1;
  uchar Colc[3];
  uchar p2;
  char Dir[3];
  uchar p3;
  long p4;
} ST_LIGHT;

typedef struct {
  uchar Col[3];
  uchar p1;
  uchar Colc[3];
  uchar p2;
  ST_LIGHT L[3];
  long Num;
} ST_LIGHTS;

typedef struct {
  ulong Attribute;
  short M[3][3];
  long Pos_x;
  long Pos_y;
  long Pos_z;
  short Old[6];
  ushort dummy00;
  MATRIX Workm;
  short Cdir_x;
  short Cdir_y;
  short Cdir_z;
  ushort dummy01;
  ulong Poly_rgb;
  MATRIX *pSuper;
  ulong unk_64;
  ST_LIGHTS Light;
  long unk_a4;
  ulong pTex;
  ulong pHandle;
  ulong pVtx;
  MDL_GRP *pTmd;
  ulong pPacket;
  ulong pTmd2;
  ulong pPacket2;
  short Tex_w;
  short Tex_h;
  MDL_ENT *pEnt;
  ulong Poly_rgba;
  uchar Mtx1[0x40];
} MD_WORK;

void model_disp(MD_WORK *pOm, ulong type, ulong no);

extern MATRIX COLORMATRIX;
void Model_draw_add(void *p);
void Set_light(VECTOR *p);

static const char Str_TM_RT_800BA180[] = "TM_RT: Warning: %x vs %x\n";
static const char Str_FixedList_SubMenuFxn_800BA19C[] = "cFixedList_ tSubMenuFxn add failed.\n";
static const char Str_FixedList_Vptr_800BA1C4[] = "cFixedList_ tVptr add failed.\n";
static const char Str_FixedList_Cptr_800BA1E4[] = "cFixedList_ tCptr add failed.\n";
static const char Str_DevMenuUI_Working_800BA204[] = "cDevMenuUI_State_Working";
static const char Str_DevMenuUI_Selecting_800BA220[] = "cDevMenuUI_State_Selecting";

extern MAP_DATA Map_stage1_0[];
extern MAP_DATA Map_stage1_1[];
extern MAP_DATA Map_stage1_2[];
extern MAP_DATA Map_stage1_3[];
extern MAP_DATA Map_stage2_0[];
extern MAP_DATA Map_stage2_1[];
extern MAP_DATA Map_stage3_0[];
extern MAP_DATA Map_stage4_0[];
extern MAP_DATA Map_stage4_1[];
extern MAP_DATA Map_stage5_0[];
extern MAP_DATA Map_stage5_1[];
extern MAP_DATA Map_stage5_2[];
extern MAP_DATA Map_stage5_3[];
extern MAP_DATA Map_stage6_0[];
extern MAP_DATA Map_stage6_1[];
extern MAP_DATA Map_stage6_4[];
extern MAP_DATA Map_stage6_2[];
extern MAP_DATA Map_stage6_3[];
extern MAP_DATA Map_stage7_0[];
extern MAP_DATA Map_stage7_1[];
extern ulong Ecg_caution0_tbl[];
extern ulong Ecg_caution1_tbl[];
extern ulong Ecg_danger_tbl[];
extern ulong Ecg_normal_tbl[];
extern ulong Ecg_poison_tbl[];
unsigned char timer = 0;
uchar D_8012FE65 = 0x00;
ushort D_8012FE66 = 0x0000;
ulong D_8012FE68[2] = {
  0x00000000, 0x00000000
};
ulong Mix_nodata = 0x00000000;
ulong Mix_beretta[2] = {
  0x140502FF, 0x20040400
};
ulong Mix_magnam[2] = {
  0x160505FF, 0x21040601
};
ulong Mix_shotgun[2] = {
  0x150507FF, 0x22040802
};
ulong Mix_machinegun = 0x1B050FFF;
ulong Mix_fire = 0x170510FF;
ulong Mix_bowgun = 0x1D050CFF;
ulong Mix_g_n[3] = {
  0x180509FF, 0x19070903, 0x1A070903
};
ulong Mix_g_f[3] = {
  0x19050AFF, 0x18070A04, 0x1A070A04
};
ulong Mix_g_a[3] = {
  0x1A050BFF, 0x18070B05, 0x19070B05
};
ulong Mix_spark = 0x1C050EFF;
ulong Mix_bullet[5] = {
  0x020602FF, 0x030603FF, 0x040604FF, 0x0D060DFF,
  0x140514FF
};
ulong Mix_dot380[2] = {
  0x0F060FFF, 0x1B051BFF
};
ulong Mix_shot_dan[3] = {
  0x070607FF, 0x080608FF, 0x150515FF
};
ulong Mix_arrow[2] = {
  0x0C060CFF, 0x1D051DFF
};
ulong Mix_mag_dan[3] = {
  0x050605FF, 0x060606FF, 0x160516FF
};
ulong Mix_nen[2] = {
  0x100610FF, 0x170517FF
};
ulong Mix_battley[2] = {
  0x0E060EFF, 0x1C051CFF
};
ulong Mix_g_normal[6] = {
  0x090609FF, 0x0A080904, 0x0B080905, 0x180518FF,
  0x24090A04, 0x25090B05
};
ulong Mix_g_fire[4] = {
  0x0A060AFF, 0x09080A03, 0x0B080A05, 0x190519FF
};
ulong Mix_g_acid[4] = {
  0x0B060BFF, 0x09080B03, 0x0A080B04, 0x1A051AFF
};
ulong Mix_ink_ribbon = 0x1E051EFF;
ulong Mix_parts_c = 0x02040400;
ulong Mix_parts_b = 0x05040601;
ulong Mix_parts_a = 0x07040802;
ulong Mix_m_a = 0x180A1904;
ulong Mix_m_b = 0x180A1A05;
ulong Mix_g[5] = {
  0x270B2A08, 0x260B2909, 0x280B2B0A, 0x290B2C0B,
  0x2B0B2D0C
};
ulong Mix_r[2] = {
  0x260B2A08, 0x2B0B2E0D
};
ulong Mix_b[3] = {
  0x260B2B0A, 0x2A0B2E0D, 0x290B2D0C
};
ulong Mix_gr = 0x280B2E0D;
ulong Mix_gg[2] = {
  0x280B2D0C, 0x260B2C0B
};
ulong Mix_gb[2] = {
  0x270B2E0D, 0x260B2D0C
};
ulong Mix_p_bomb = 0x40044206;
ulong Mix_fuse = 0x41044206;
ulong Mix_Jaguar_a = 0x39043707;
ulong Mix_Jaguar_b = 0x38043707;
ITEM_DATA Item_data_tbl[101] = {
  {0, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {18, 0, 0, 2, Mix_beretta},
  {13, 0, 0, 1, Mix_beretta},
  {18, 0, 0, 1, Mix_beretta},
  {8, 0, 0, 2, Mix_magnam},
  {8, 0, 0, 1, Mix_magnam},
  {5, 0, 0, 2, Mix_shotgun},
  {7, 0, 0, 1, Mix_shotgun},
  {250, 0, 3, 3, Mix_g_n},
  {250, 0, 1, 3, Mix_g_f},
  {250, 0, 2, 3, Mix_g_a},
  {18, 0, 0, 1, &Mix_bowgun},
  {6, 0, 0, 1, Mix_beretta},
  {100, 0, 128, 1, &Mix_spark},
  {100, 0, 128, 1, &Mix_machinegun},
  {100, 0, 129, 1, &Mix_fire},
  {4, 0, 0, 0, &Mix_nodata},
  {100, 0, 128, 0, &Mix_nodata},
  {100, 0, 128, 0, &Mix_nodata},
  {250, 0, 3, 5, Mix_bullet},
  {250, 0, 3, 3, Mix_shot_dan},
  {250, 0, 3, 3, Mix_mag_dan},
  {100, 0, 129, 2, Mix_nen},
  {250, 0, 3, 6, Mix_g_normal},
  {250, 0, 1, 4, Mix_g_fire},
  {250, 0, 2, 4, Mix_g_acid},
  {100, 0, 131, 2, Mix_dot380},
  {100, 0, 131, 2, Mix_battley},
  {240, 0, 3, 2, Mix_arrow},
  {250, 0, 0, 1, &Mix_ink_ribbon},
  {250, 0, 0, 0, &Mix_nodata},
  {1, 0, 4, 1, &Mix_parts_c},
  {1, 0, 4, 1, &Mix_parts_b},
  {1, 0, 4, 1, &Mix_parts_a},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 1, &Mix_m_a},
  {1, 0, 4, 1, &Mix_m_b},
  {1, 0, 4, 5, Mix_g},
  {1, 0, 4, 2, Mix_r},
  {1, 0, 4, 3, Mix_b},
  {1, 0, 4, 2, Mix_gg},
  {1, 0, 4, 1, &Mix_gr},
  {1, 0, 4, 2, Mix_gb},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 6, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 1, &Mix_Jaguar_a},
  {1, 0, 4, 1, &Mix_Jaguar_b},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 1, &Mix_fuse},
  {1, 0, 4, 1, &Mix_p_bomb},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 7, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 10, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 1, 4, 0, &Mix_nodata},
  {1, 2, 4, 0, &Mix_nodata},
  {1, 4, 4, 0, &Mix_nodata},
  {1, 5, 4, 0, &Mix_nodata},
  {1, 8, 4, 0, &Mix_nodata},
  {1, 9, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata},
  {1, 0, 4, 0, &Mix_nodata}
};
FILE_DATA File_data[25] = {
  {5, 112},
  {5, 80},
  {1, 80},
  {2, 80},
  {9, 80},
  {9, 80},
  {9, 80},
  {6, 112},
  {4, 112},
  {4, 80},
  {1, 128},
  {1, 144},
  {2, 144},
  {1, 144},
  {3, 112},
  {8, 80},
  {6, 80},
  {9, 80},
  {5, 80},
  {0, 144},
  {6, 80},
  {5, 80},
  {4, 80},
  {2, 80},
  {2, 80}
};
FILE_DATA File_data2[16] = {
  {3, 112},
  {3, 112},
  {2, 112},
  {3, 112},
  {4, 112},
  {5, 112},
  {4, 112},
  {3, 112},
  {4, 112},
  {2, 112},
  {3, 112},
  {2, 112},
  {3, 112},
  {8, 112},
  {5, 112},
  {3, 80}
};
MAP_DATA Map_stage1_0[8] = {
  {0, 48, 109, 86, 105, 27, 86, 99, 0, 0, 0, 0},
  {168, 128, 25, 33, 81, 79, 71, 112, 1, 0, 0, 0},
  {144, 16, 38, 80, 81, 112, 75, 216, 2, 0, 0, 0},
  {0, 144, 125, 41, 169, 164, 165, 201, 3, 0, 0, 0},
  {152, 168, 43, 73, 40, 119, 33, 189, 24, 0, 0, 0},
  {0, 200, 66, 26, 43, 191, -2, 216, 25, 0, 0, 0},
  {200, 128, 48, 12, 91, 191, 45, 252, 26, 0, 0, 0},
  {72, 200, 72, 28, 120, 191, 85, 215, 27, 0, 0, 0},
};
MAP_DATA Map_stage1_1[4] = {
  {0, 72, 126, 30, 61, 67, 54, 91, 4, 0, 0, 0},
  {0, 32, 93, 38, 107, 95, 85, 128, 5, 0, 0, 0},
  {128, 16, 24, 20, 199, 95, 193, 166, 6, 0, 0, 0},
  {160, 16, 49, 74, 223, 95, 192, 164, 7, 0, 0, 0},
};
MAP_DATA Map_stage1_2[15] = {
  {144, 56, 54, 57, 227, 75, 219, 130, 8, 0, 0, 0},
  {128, 120, 61, 61, 216, 108, 209, 165, 9, 0, 0, 0},
  {200, 104, 33, 99, 207, 70, 201, 163, 10, 1, 0, 0},
  {128, 16, 24, 32, 216, 128, 208, 157, 11, 0, 0, 0},
  {0, 88, 80, 45, 41, 73, 34, 135, 12, 0, 0, 0},
  {40, 32, 41, 40, 180, 104, 173, 141, 13, 0, 1, 0},
  {232, 56, 22, 32, 186, 112, 179, 139, 14, 0, 1, 0},
  {208, 16, 29, 26, 179, 143, 173, 164, 15, 0, 0, 0},
  {40, 136, 84, 90, 100, 77, 113, 163, 16, 0, 0, 0},
  {88, 56, 48, 37, 72, 106, 65, 138, 18, 0, 0, 0},
  {160, 192, 33, 61, 64, 106, 59, 162, 19, 0, 0, 0},
  {0, 136, 35, 58, 31, 109, 28, 162, 20, 0, 0, 0},
  {200, 56, 24, 40, 42, 118, 34, 154, 21, 0, 0, 0},
  {128, 192, 31, 18, 248, 151, 242, 165, 129, 0, 0, 0},
  {160, 16, 48, 29, 179, 75, 172, 100, 57, 2, 1, 0},
};
MAP_DATA Map_stage1_3[3] = {
  {0, 32, 7, 90, 168, 75, 161, 161, 23, 0, 0, 0},
  {64, 32, 20, 31, 150, 139, 144, 160, 17, 0, 0, 0},
  {8, 32, 51, 38, 120, 102, 114, 135, 128, 0, 0, 0},
};
MAP_DATA Map_stage2_0[18] = {
  {0, 112, 92, 90, 127, 92, 118, 169, 30, 0, 0, 0},
  {24, 80, 32, 25, 99, 139, 92, 160, 31, 0, 0, 0},
  {128, 16, 52, 38, 79, 115, 72, 152, 32, 0, 0, 0},
  {64, 64, 22, 30, 57, 123, 50, 151, 33, 0, 0, 0},
  {168, 80, 53, 49, 46, 115, 21, 180, 34, 0, 0, 0},
  {96, 112, 57, 45, 46, 70, 40, 111, 35, 0, 0, 0},
  {128, 56, 32, 46, 53, 77, 50, 120, 36, 0, 0, 0},
  {32, 32, 30, 45, 102, 70, 95, 112, 37, 0, 0, 0},
  {64, 32, 21, 28, 111, 87, 94, 112, 38, 0, 0, 0},
  {192, 136, 24, 18, 79, 97, 71, 111, 39, 0, 0, 0},
  {184, 16, 64, 57, 179, 117, 152, 189, 40, 0, 0, 0},
  {96, 160, 61, 38, 191, 136, 184, 169, 41, 0, 0, 0},
  {88, 48, 40, 49, 203, 80, 196, 125, 42, 0, 0, 0},
  {0, 32, 28, 38, 209, 91, 206, 125, 43, 0, 0, 0},
  {224, 80, 25, 37, 178, 80, 172, 113, 44, 8, 0, 0},
  {160, 136, 25, 58, 243, 80, 236, 132, 45, 0, 0, 0},
  {0, 72, 18, 32, 243, 93, 235, 121, 46, 0, 0, 0},
  {192, 160, 19, 18, 251, 156, 232, 170, 130, 0, 0, 0},
};
MAP_DATA Map_stage2_1[11] = {
  {80, 96, 22, 30, 140, 74, 113, 120, 58, 0, 3, 3},
  {0, 144, 30, 30, 33, 147, 27, 169, 59, 0, 0, 1},
  {32, 144, 49, 38, 152, 66, 125, 120, 66, 0, 3, 3},
  {128, 16, 90, 77, 184, 87, 178, 159, 47, 0, 0, 0},
  {152, 96, 42, 43, 232, 78, 226, 117, 48, 0, 0, 0},
  {88, 48, 33, 45, 200, 86, 194, 127, 49, 0, 0, 0},
  {128, 144, 17, 29, 184, 102, 158, 147, 50, 0, 0, 0},
  {112, 96, 30, 39, 240, 139, 234, 174, 51, 0, 0, 0},
  {0, 32, 79, 74, 106, 114, 88, 207, 52, 13, 0, 0},
  {0, 112, 73, 26, 33, 138, 28, 170, 55, 0, 0, 1},
  {88, 144, 31, 37, 75, 118, 47, 172, 56, 0, 0, 1},
};
MAP_DATA Map_stage3_0[11] = {
  {96, 48, 26, 67, 85, 135, 57, 216, 60, 0, 0, 1},
  {48, 32, 47, 32, 95, 71, 96, 99, 61, 0, 0, 1},
  {128, 64, 58, 21, 103, 50, 97, 68, 62, 0, 0, 1},
  {128, 16, 76, 42, 142, 70, 135, 107, 63, 0, 0, 0},
  {0, 88, 32, 21, 158, 50, 152, 68, 64, 0, 0, 0},
  {104, 120, 40, 62, 216, 102, 190, 179, 65, 0, 0, 0},
  {0, 32, 28, 49, 134, 139, 109, 203, 67, 0, 1, 0},
  {128, 88, 58, 18, 134, 122, 108, 155, 68, 0, 1, 0},
  {48, 72, 40, 33, 103, 103, 77, 151, 69, 4, 0, 0},
  {200, 88, 13, 14, 91, 114, 65, 143, 70, 0, 0, 1},
  {224, 88, 13, 13, 236, 135, 209, 163, 71, 0, 0, 0},
};
MAP_DATA Map_stage3_0_claire[11] = {
  {96, 48, 26, 67, 85, 135, 57, 216, 60, 0, 0, 1},
  {48, 32, 47, 32, 95, 71, 96, 99, 61, 0, 0, 1},
  {128, 64, 58, 21, 103, 50, 97, 68, 62, 0, 0, 1},
  {128, 16, 76, 42, 142, 70, 135, 107, 63, 0, 0, 0},
  {0, 88, 32, 21, 158, 50, 152, 68, 64, 0, 0, 0},
  {208, 16, 40, 62, 216, 102, 190, 179, 65, 3, 0, 0},
  {0, 32, 28, 49, 134, 139, 109, 203, 67, 0, 1, 0},
  {128, 88, 58, 18, 134, 122, 108, 155, 68, 0, 1, 0},
  {40, 120, 20, 18, 123, 102, 77, 151, 69, 4, 0, 0},
  {200, 88, 13, 14, 91, 114, 65, 143, 70, 0, 0, 1},
  {224, 88, 13, 13, 236, 135, 209, 163, 71, 0, 0, 0},
};
MAP_DATA Map_stage4_0[6] = {
  {176, 56, 46, 29, 232, 190, 226, 214, 72, 0, 3, 0},
  {176, 16, 38, 34, 220, 166, 213, 196, 131, 0, 3, 0},
  {56, 32, 29, 50, 259, 94, 252, 139, 74, 0, 0, 3},
  {128, 16, 38, 34, 242, 78, 240, 108, 133, 0, 0, 3},
  {0, 32, 50, 50, 109, 122, 69, 209, 81, 0, 0, 0},
  {120, 64, 45, 10, 158, 145, 151, 150, 83, 0, 3, 3},
};
MAP_DATA Map_stage4_1[13] = {
  {176, 56, 40, 22, 238, 190, 226, 216, 72, 0, 3, 0},
  {176, 16, 38, 34, 220, 166, 213, 196, 132, 10, 3, 0},
  {128, 16, 38, 34, 242, 78, 240, 108, 134, 0, 0, 3},
  {208, 88, 37, 64, 217, 107, 210, 167, 76, 0, 0, 0},
  {0, 80, 45, 62, 177, 102, 170, 159, 77, 0, 0, 0},
  {56, 104, 57, 21, 120, 102, 113, 119, 79, 0, 0, 0},
  {0, 32, 49, 36, 109, 122, 68, 209, 80, 0, 0, 0},
  {120, 104, 78, 66, 66, 144, 59, 205, 82, 0, 0, 0},
  {224, 16, 25, 22, 153, 164, 155, 181, 84, 0, 3, 3},
  {56, 136, 45, 31, 76, 82, 71, 108, 85, 0, 0, 0},
  {56, 48, 62, 46, 74, 37, 69, 79, 86, 0, 0, 0},
  {0, 152, 44, 10, 177, 170, 170, 176, 87, 0, 3, 3},
  {128, 56, 34, 36, 120, 162, 60, 205, 88, 0, 0, 0},
};
MAP_DATA Map_stage5_0[4] = {
  {64, 32, 29, 13, 85, 113, 79, 121, 89, 0, 0, 0},
  {64, 56, 42, 26, 85, 100, -3, 122, 90, 0, 0, 0},
  {0, 32, 49, 55, 126, 95, 119, 145, 91, 0, 0, 0},
  {128, 16, 55, 63, 173, 87, 166, 145, 97, 0, 0, 0},
};
MAP_DATA Map_stage5_1[3] = {
  {0, 32, 26, 19, 138, 125, 132, 139, 92, 0, 0, 0},
  {128, 16, 96, 48, 120, 90, 113, 133, 93, 0, 0, 0},
  {40, 32, 28, 10, 182, 109, 167, 114, 94, 0, 0, 0},
};
MAP_DATA Map_stage5_2[3] = {
  {0, 32, 26, 19, 143, 113, 137, 127, 92, 0, 0, 0},
  {128, 16, 69, 36, 125, 90, 118, 121, 95, 0, 0, 0},
  {40, 32, 24, 41, 169, 123, 163, 163, 96, 0, 0, 0},
};
MAP_DATA Map_stage5_3[2] = {
  {176, 16, 96, 48, 120, 90, 66, 133, 98, 0, 0, 0},
  {40, 32, 28, 10, 135, 109, 120, 115, 94, 0, 0, 0},
};
MAP_DATA Map_stage6_0[6] = {
  {120, 80, 63, 48, 130, 49, 90, 92, 99, 0, 0, 0},
  {96, 48, 16, 16, 91, 67, 83, 79, 100, 0, 0, 0},
  {192, 16, 25, 53, 106, 69, 82, 129, 101, 0, 0, 0},
  {128, 16, 58, 58, 121, 121, 113, 174, 135, 0, 0, 0},
  {0, 32, 78, 52, 177, 106, 168, 153, 103, 0, 0, 0},
  {0, 88, 28, 10, 159, 68, 144, 73, 94, 0, 0, 0},
};
MAP_DATA Map_stage6_1[1] = {
  {128, 16, 66, 58, 92, 106, 87, 159, 136, 0, 0, 0},
};
MAP_DATA Map_stage6_4[1] = {
  {0, 32, 78, 52, 128, 90, 124, 137, 104, 0, 0, 0},
};
MAP_DATA Map_stage6_2[13] = {
  {128, 16, 87, 49, 126, 39, 110, 82, 105, 0, 0, 0},
  {96, 48, 22, 27, 135, 35, 126, 60, 106, 0, 0, 0},
  {0, 32, 82, 82, 117, 87, 111, 164, 107, 0, 0, 0},
  {136, 136, 24, 29, 63, 136, 36, 181, 108, 0, 0, 0},
  {104, 120, 30, 24, 69, 113, 42, 152, 109, 0, 0, 0},
  {136, 72, 52, 57, 86, 136, 79, 189, 110, 5, 0, 0},
  {200, 72, 53, 56, 178, 136, 102, 189, 111, 6, 0, 0},
  {96, 80, 30, 34, 205, 115, 199, 144, 112, 0, 0, 0},
  {224, 16, 21, 38, 137, 171, 131, 194, 137, 0, 0, 0},
  {0, 120, 46, 42, 157, 171, 150, 211, 114, 0, 0, 0},
  {56, 120, 40, 34, 203, 171, 198, 199, 115, 0, 0, 0},
  {168, 136, 16, 16, 111, 59, 104, 71, 100, 0, 1, 1},
  {0, 168, 28, 10, 179, 58, 164, 63, 94, 0, 0, 0},
};
MAP_DATA Map_stage6_3[7] = {
  {128, 16, 54, 54, 130, 68, 121, 118, 117, 0, 0, 0},
  {80, 48, 37, 26, 73, 58, 66, 81, 118, 0, 0, 0},
  {0, 88, 69, 66, 62, 58, 56, 119, 119, 0, 0, 0},
  {0, 32, 66, 44, 78, 104, 71, 144, 120, 0, 0, 0},
  {80, 88, 95, 71, 126, 120, 120, 186, 121, 7, 0, 0},
  {192, 16, 46, 58, 191, 97, 177, 150, 122, 0, 2, 2},
  {192, 88, 23, 37, 132, 147, 126, 212, 138, 0, 0, 0},
};
MAP_DATA Map_stage7_0[6] = {
  {120, 80, 57, 90, 188, 33, 133, 154, 123, 0, 0, 0},
  {0, 32, 58, 58, 131, 101, 132, 154, 124, 0, 0, 0},
  {64, 56, 42, 41, 99, 138, 93, 173, 125, 0, 0, 0},
  {192, 88, 63, 17, 174, 122, 166, 134, 126, 0, 0, 0},
  {128, 16, 107, 18, 67, 121, 61, 134, 127, 0, 0, 0},
  {64, 32, 16, 15, 187, 95, 80, 121, 100, 0, 0, 0},
};
MAP_DATA Map_stage7_1[2] = {
  {192, 88, 63, 18, 174, 121, 166, 134, 126, 0, 0, 0},
  {128, 16, 107, 18, 67, 121, 61, 134, 127, 0, 0, 0},
};
MAP_STAGE_INFO Map_info[20] = {
  {Map_stage1_0, 8, 0, 0},
  {Map_stage1_1, 4, 1, 1},
  {Map_stage2_0, 18, 2, 4},
  {Map_stage1_2, 15, 3, 2},
  {Map_stage1_3, 3, 4, 3},
  {Map_stage2_1, 11, 5, 5},
  {Map_stage3_0, 11, 6, 6},
  {Map_stage4_0, 6, 8, 7},
  {Map_stage4_1, 13, 7, 8},
  {Map_stage5_0, 4, 9, 9},
  {Map_stage5_1, 3, 10, 10},
  {Map_stage5_2, 3, 11, 11},
  {Map_stage5_3, 2, 12, 12},
  {Map_stage6_0, 6, 13, 13},
  {Map_stage6_1, 1, 14, 14},
  {Map_stage6_4, 1, 15, 15},
  {Map_stage6_2, 13, 16, 16},
  {Map_stage6_3, 7, 17, 17},
  {Map_stage7_0, 6, 18, 18},
  {Map_stage7_1, 2, 19, 19},
};
ulong Ecg_normal_tbl[40] = {
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000E00, 0x0D000C00,
  0x0C000D02, 0x0F031202, 0x14001004, 0x08080503,
  0x04000503, 0x08070F04, 0x13051803, 0x1B001902,
  0x15041005, 0x0E020D00, 0x0E021003, 0x13001300,
  0x12001002, 0x0E020D00, 0x0C000D00, 0x0E010F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00
};
ulong Ecg_caution0_tbl[40] = {
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0E000D00, 0x0C000C00,
  0x0E000D02, 0x0F031202, 0x14001004, 0x08080602,
  0x05000602, 0x08050D02, 0x0F001004, 0x14021600,
  0x15001005, 0x0F000E00, 0x0E000D00, 0x0D000E00,
  0x0F000F00, 0x0F000E00, 0x0E000E00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00
};
ulong Ecg_caution1_tbl[40] = {
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x10001000, 0x11001100,
  0x11001000, 0x0F000E00, 0x0E000E00, 0x0F000F00,
  0x0F000E00, 0x0B030A00, 0x09000A04, 0x0D031003,
  0x13001400, 0x13001200, 0x10020E02, 0x0D000C00,
  0x0C000C00, 0x0D000E00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00
};
ulong Ecg_danger_tbl[40] = {
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000E00, 0x0E000D00, 0x0D000E00,
  0x0F000F00, 0x0F001000, 0x11021100, 0x11000E03,
  0x0A040900, 0x0A020C03, 0x0F001000, 0x10001000,
  0x10000F00, 0x0E000D00, 0x0D000E00, 0x0E000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00
};
ulong Ecg_poison_tbl[40] = {
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0E010D01, 0x0C010C01, 0x0D020F03, 0x12021401,
  0x10040808, 0x05030401, 0x05030807, 0x0F041305,
  0x18021A01, 0x19010F0A, 0x0E010F01, 0x10021201,
  0x11010A07, 0x09010A02, 0x0C041001, 0x11011201,
  0x12011201, 0x11011001, 0x0F010F01, 0x0F010F01,
  0x0F010C03, 0x0A020901, 0x0A061003, 0x13011301,
  0x11020F00, 0x0F000F00, 0x0F000F00, 0x0F000F00,
  0x0F000F00, 0x0F000F00, 0x0F000F00, 0x0F000F00
};
ulong D_80131074[3] = {
  0x00000000, 0x00000000, 0x00000000
};
ushort File_tex_no[26] = {
  0x1542, 0x1543, 0x1544, 0x1545, 0x1545, 0x1543, 0x1544, 0x1546, 0x1547, 0x1545, 0x1548, 0x1549, 0x154A, 0x154B,
  0x154C, 0x154D, 0x154E, 0x154D, 0x1543, 0x154F, 0x1543, 0x1543, 0x1543, 0x1543, 0x1543, 0
};
short N_pos[18][2] = {
  {6, 24},
  {46, 24},
  {6, 54},
  {46, 54},
  {6, 84},
  {46, 84},
  {6, 114},
  {46, 114},
  {6, 144},
  {46, 144},
  {46, -14},
  {-46, -15},
  {-67, -18},
  {-67, -18},
  {-67, 2},
  {-67, 22},
  {-67, 42},
  {-67, 62}
};
uchar Cursol0_char_tbl[3][4] = {{208, 0, 22, 34}, {210, 0, 40, 34}, {230, 0, 22, 34}};
short Cursol0_pos_tbl[9][2] = {{3, 1}, {3, 1}, {25, 1}, {3, 1}, {25, 1}, {65, 1}, {-37, 1}, {-15, 1}, {25, 1}};
uchar Cursol1_char_tbl[3][4] = {{160, 0, 22, 30}, {180, 0, 22, 30}, {236, 36, 20, 20}};
short Cursol1_pos_tbl[9][2] = {{5, 3}, {25, 3}, {15, 8}, {5, 3}, {65, 3}, {35, 8}, {-35, 3}, {25, 3}, {-5, 8}};
uchar Face_char_tbl[13][4] = {
  {128, 200, 39, 10},
  {128, 214, 39, 20},
  {128, 235, 39, 20},
  {184, 164, 39, 4},
  {184, 168, 39, 2},
  {184, 171, 39, 4},
  {234, 92, 4, 59},
  {234, 152, 4, 59},
  {235, 242, 16, 14},
  {235, 242, 16, 14},
  {235, 242, 16, 14},
  {184, 178, 7, 7},
  {184, 178, 7, 7}
};
uchar Face_subchar_tbl[10][4] = {
  {44, 200, 39, 10},
  {44, 214, 39, 40},
  {184, 164, 39, 4},
  {184, 168, 39, 2},
  {184, 171, 39, 4},
  {234, 92, 4, 59},
  {234, 152, 4, 59},
  {235, 242, 16, 14},
  {235, 242, 16, 14},
  {235, 242, 16, 14}
};
short Face_pos_tbl[13][2] = {
  {4, 4},
  {4, 15},
  {4, 35},
  {4, 0},
  {4, 14},
  {4, 55},
  {0, 0},
  {42, 0},
  {-16, 0},
  {-16, 16},
  {-16, 32},
  {46, 16},
  {46, 44}
};
short Face_subpos_tbl[10][2] = {{4, 101}, {4, 59}, {4, 56}, {4, 99}, {4, 111}, {0, 56}, {42, 56}, {-16, 74}, {-16, 88},
                                {-16, 102}};
uchar Message_char_tbl[17][4] = {
  {128, 147, 83, 4},
  {128, 88, 128, 4},
  {128, 151, 83, 4},
  {128, 84, 128, 4},
  {251, 92, 5, 26},
  {251, 151, 5, 23},
  {251, 174, 5, 26},
  {251, 233, 5, 23},
  {235, 242, 8, 14},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9}
};
short Message_pos_tbl[17][2] = {
  {0, 0},
  {83, 0},
  {0, 53},
  {83, 53},
  {0, 4},
  {0, 30},
  {206, 4},
  {206, 30},
  {211, 40},
  {219, 42},
  {235, 42},
  {251, 42},
  {0x10B, 42},
  {0x11B, 42},
  {0x12B, 42},
  {0x13B, 42},
  {0x14B, 42}
};
uchar Frame_char_tbl[17][4] = {
  {128, 147, 83, 4},
  {128, 72, 128, 12},
  {128, 151, 83, 4},
  {128, 84, 128, 4},
  {251, 92, 5, 82},
  {251, 174, 5, 82},
  {251, 92, 5, 59},
  {251, 174, 5, 59},
  {235, 242, 8, 14},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9},
  {208, 155, 16, 9}
};
short Frame_pos_tbl[17][2] = {
  {0, 0},
  {83, -8},
  {0, 85},
  {83, 85},
  {0, 4},
  {206, 4},
  {0, 86},
  {206, 86},
  {211, 132},
  {219, 134},
  {235, 134},
  {251, 134},
  {0x10B, 134},
  {0x11B, 134},
  {0x12B, 134},
  {0x13B, 134},
  {0x14B, 134}
};
uchar Menu0_char_tbl[8][4] = {
  {0, 46, 47, 10},
  {48, 46, 47, 10},
  {96, 46, 47, 10},
  {144, 46, 47, 10},
  {128, 164, 52, 12},
  {131, 164, 49, 12},
  {131, 164, 49, 12},
  {131, 164, 52, 12}
};
short Menu0_pos_tbl[8][2] = {{53, 1}, {102, 1}, {151, 1}, {200, 1}, {49, 0}, {101, 0}, {150, 0}, {199, 0}};
uchar Menu1_char_tbl[9][4] = {
  {192, 56, 48, 16},
  {144, 56, 48, 16},
  {96, 56, 48, 16},
  {48, 56, 48, 16},
  {128, 176, 56, 13},
  {128, 189, 56, 21},
  {128, 189, 56, 21},
  {128, 189, 56, 21},
  {128, 189, 56, 21}
};
short Menu1_pos_tbl[9][2] = {{4, 77}, {4, 56}, {4, 35}, {4, 14}, {0, 0}, {0, 13}, {0, 34}, {0, 55}, {0, 76}};
uchar Itemlist_char_tbl[7][4] = {
  {80, 30, 40, 30},
  {0, 0, 80, 60},
  {128, 211, 50, 41},
  {128, 140, 90, 3},
  {128, 143, 90, 4},
  {241, 92, 5, 150},
  {246, 92, 5, 150}
};
short Itemlist_pos_tbl[7][2] = {{45, -35}, {5, 3}, {40, -41}, {0, 0}, {0, 153}, {0, 3}, {85, 3}};
uchar Equip_char_tbl[7][4] = {
  {0, 0, 40, 30},
  {0, 150, 80, 30},
  {128, 155, 80, 3},
  {128, 158, 80, 6},
  {219, 164, 5, 39},
  {224, 164, 5, 39},
  {178, 211, 11, 39}
};
short Equip_pos_tbl[7][2] = {{5, 6}, {5, 6}, {5, 36}, {5, 0}, {0, 0}, {85, 0}, {-7, 0}};
uchar Ecg_col_tbl[5][6] = {
  {32, 255, 32, 1, 8, 1},
  {255, 255, 32, 8, 8, 1},
  {255, 128, 32, 8, 4, 1},
  {255, 32, 32, 8, 1, 1},
  {255, 32, 255, 8, 1, 8}
};
ushort D_8013143A = 0x0000;
ECG_POINT *Ecg_line_tbl[5] = {
  (void *)&Ecg_normal_tbl, (void *)&Ecg_caution0_tbl, (void *)&Ecg_caution1_tbl, (void *)&Ecg_danger_tbl,
  (void *)&Ecg_poison_tbl
};
uchar ECG_char_tbl[2][4] = {{128, 92, 99, 46}, {128, 0, 46, 11}};
uchar Itemget_char[8][4] = {
  {62, 201, 27, 20},
  {62, 221, 27, 20},
  {90, 218, 7, 19},
  {90, 218, 7, 19},
  {90, 218, 7, 19},
  {90, 218, 7, 19},
  {90, 218, 7, 19},
  {98, 218, 12, 19}
};
ulong Itemget_pos_tbl[8] = {
  0x0094005A, 0x00AF005A, 0x00960082, 0x009E0082,
  0x00A60082, 0x00AE0082, 0x00B60082, 0x00BE0082
};
long v_p[3] = {0, 0x21C, 0x640};
long v_r[5] = {0, -10, 0, 0, 0};
uchar Print_num_buf[4] BSS = {0};
uchar D_8013A3E4[0xC] BSS = {0};

void St_init_disp_num(void) {
  SPRT *sp;
  ulong i;
  uchar *a;

  a = ST_WORK(ST_LIST);

  sp = (SPRT *)ST_WORK(ST_NUM_SPRT);
  if ((uchar *)sp < a) {
    sp = (SPRT *)a;
  }
  i = 80;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setWH(sp, 8, 9);
    sp->pImg = &Status_parts_img;
    sp++;
  } while (i != 0);
}

void St_disp_num(void) {
  SPRT *sp;
  STATUS *pSt;
  ITEM_WORK *i_work;
  ITEM_DATA *i_data;
  ulong i;
  ulong pps;
  ulong per;
  long add;
  uchar *a;

  a = ST_WORK(ST_LIST);

  sp = (SPRT *)ST_WORK(ST_NUM_SPRT);
  if ((uchar *)sp < a) {
    sp = (SPRT *)a;
  }
  pSt = &St;
  i_data = Item_data_tbl;
  i = 13;
  pps = 0;
  do {
    i--;
    i_work = &G.Item_work[i];
    per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
    if (i_work->Size == 2 || i >= G.Max_item_num) {
      sp += 4;
    } else {
      sp = print_num(sp, i_work->Num, ((N_pos[i][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i][1] + pSt->Itemlist_pos_y,
                     per << 16 | i_data[i_work->Id].Item_num_col);
    }
  } while (i != 0);
  i_work = &G.Item_work[pSt->Equip_item_no];
  if (pSt->Equip_item_no != ST_EQUIP_NONE) {
    per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
    if (i_work->Size == 0) {
      pps = 20;
    }
    if (pSt->St_type == ST_TYPE_ITEMBOX) {
      pps += 54;
    }
    sp = print_num(sp, i_work->Num,
                   ((N_pos[11][0] + pSt->Itemlist_pos_x + pps) << 16) + (N_pos[11][1] + pSt->Itemlist_pos_y),
                   per << 16 | i_data[i_work->Id].Item_num_col);
  } else {
    sp += 4;
  }
  if (pSt->St_type == ST_TYPE_ITEMBOX) {
    if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_DOWN) {
      add = 82;
      i_work = &G.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f];
    }
    if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_UP) {
      add = -38;
      i_work = &G.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f];
    }
    per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
    if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_UP || pSt->Sub_rtn1 == ST_IBOX_SCROLL_DOWN) {
      sp = print_num(sp, i_work->Num,
                     ((N_pos[i + 12][0] + pSt->Itemlist_pos_x) << 16) + (pSt->Itemlist_pos_y + pSt->Ibox_moxe + add),
                     per << 16 | i_data[i_work->Id].Item_num_col);
    }
    i = 5;
    do {
      i--;
      i_work = &G.Item_boxwork[(pSt->Ibox_sel + i) & 0x3f];
      per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
      sp = print_num(sp, i_work->Num,
                     ((N_pos[i + 13][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + pSt->Itemlist_pos_y +
                         pSt->Ibox_moxe,
                     per << 16 | i_data[i_work->Id].Item_num_col);
    } while (i != 0);
  }
}

SPRT *print_num(SPRT *sp, ulong in, ulong pos, ulong mode) {
  ulong j;
  ulong offset_x;

  offset_x = 0;
  if ((mode & 0x7f) == 4) {
    return sp + 4;
  }
  if (in != 255) {
    Print_num_buf[3] = in / 100;
    Print_num_buf[0] = mode >> 16;
    Print_num_buf[2] = in % 100 / 10;
    Print_num_buf[1] = in % 100 % 10;
  }
  if (in == 255 || (mode & 0x10)) {
    j = 2;
    do {
      j--;
      setXY0(sp, (pos >> 16) + offset_x, pos);
      setUV0(sp, 96 - j * 8, 26);
      sp->clut = ((mode & 0xf) + 2) * 32;
      G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
      offset_x += 7;
      sp++;
    } while (j != 0);
    sp += 2;
  } else {
    j = 4;
    do {
      j--;
      if ((Print_num_buf[3] || (j != 3 && (Print_num_buf[2] || j != 2))) && (Print_num_buf[0] || j != 0)) {
        setXY0(sp, (pos >> 16) + offset_x, pos);
        setUV0(sp, Print_num_buf[j] << 3, 26);
        sp->clut = ((mode & 0xf) + 2) * 32;
        G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
        offset_x += 7;
      }
      sp++;
    } while (j != 0);
  }
  return sp;
}

void St_init_disp_cursol0(void) {
  SPRT *sp;
  STATUS *pSt;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0xa00);
  pSt = &St;
  i = 3;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Cursol0_char_tbl[i][0], Cursol0_char_tbl[i][1]);
    setWH(sp, Cursol0_char_tbl[i][2], Cursol0_char_tbl[i][3]);
    sp->pImg = &Status_parts_img;
    sp->clut = 0x20;
    sp++;
  } while (i != 0);
  pSt->Mcursol0 = ST_MENU_FILE;
  pSt->blink_sw0 = 0;
  pSt->blink_timer0 = 50;
  pSt->Add_cp_y0 = 0;
  pSt->Add_cp_x0 = 0;
  pSt->Y0 = 0;
  pSt->X0 = 0;
}

void St_disp_cursol0(ulong type) {
  SPRT *sp;
  STATUS *pSt;
  ulong x;
  ulong y;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0xa00);
  pSt = &St;
  x = pSt->Itemlist_pos_x + pSt->X0;
  y = pSt->Itemlist_pos_y + pSt->Y0;
  i = 3;
  type *= 3;
  if (pSt->Sub_rtn1) {
    pSt->blink_timer0 = 60;
  } else if (St.blink_sw0) {
    if (St.blink_timer0 < 50) {
      St.blink_sw0 = 0;
    }
    St.blink_timer0 -= 3;
  } else {
    if (St.blink_timer0 > 120) {
      St.blink_sw0 = 1;
    }
    St.blink_timer0 += 3;
  }
  if (pSt->Icursol_main == ST_SLOT_SPECIAL) {
    x += 40;
    y -= 38;
  } else {
    x += (pSt->Icursol_main % 2) * 40;
    y += (pSt->Icursol_main / 2) * 30;
  }
  do {
    i--;
    setXY0(sp, Cursol0_pos_tbl[i + type][0] + x, Cursol0_pos_tbl[i + type][1] + y);
    setRGB0(sp, pSt->blink_timer0, pSt->blink_timer0, pSt->blink_timer0);
    Gfx_sprite_reset();
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i != 0);
}

void St_init_disp_cursol1(void) {
  SPRT *sp;
  STATUS *pSt;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0xa3c);
  pSt = &St;
  i = 2;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Cursol1_char_tbl[i][0], Cursol1_char_tbl[i][1]);
    setWH(sp, Cursol1_char_tbl[i][2], Cursol1_char_tbl[i][3]);
    sp->pImg = &Status_parts_img;
    sp->clut = 0x20;
    sp++;
  } while (i != 0);
  pSt->blink_sw1 = 0;
  pSt->blink_timer1 = 80;
  pSt->Add_cp_y1 = 0;
  pSt->Add_cp_x1 = 0;
  pSt->Y1 = 0;
  pSt->X1 = 0;
  pSt->Mcursol1 = pSt->Mcursol0;
}

void St_disp_cursol1(ulong type) {
  SPRT *sp;
  STATUS *pSt;
  ulong x;
  ulong y;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0xa3c);
  pSt = &St;
  x = pSt->Itemlist_pos_x + pSt->X1;
  y = pSt->Itemlist_pos_y + pSt->Y1;
  i = 2;
  type *= 3;
  if (pSt->blink_sw1) {
    if (pSt->blink_timer1 < 70) {
      pSt->blink_sw1 = 0;
    }
    pSt->blink_timer1 -= 3;
  } else {
    if (St.blink_timer1 > 124) {
      St.blink_sw1 = 1;
    }
    St.blink_timer1 += 3;
  }
  if (pSt->Icursol_sub == ST_SLOT_SPECIAL) {
    x += 40;
    y -= 38;
  } else {
    x += (pSt->Icursol_sub % 2) * 40;
    y += (pSt->Icursol_sub / 2) * 30;
  }
  do {
    i--;
    setXY0(sp, Cursol1_pos_tbl[i + type][0] + x, Cursol1_pos_tbl[i + type][1] + y);
    setRGB0(sp, pSt->blink_timer1, pSt->blink_timer1, pSt->blink_timer1);
    Gfx_sprite_reset();
    G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
    sp++;
  } while (i != 0);
}

void St_init_disp_face(void) {
  SPRT *sp;
  ulong i;

  sp = (SPRT *)ST_WORK(ST_FACE_SPRT);
  i = 13;
  if (G.Player.Id == PL_TOFU) {
    Face_char_tbl[0][0] = 42;
    Face_char_tbl[2][0] = 0;
    Face_char_tbl[1][0] = 0;
    Face_char_tbl[2][1] = 180;
    Face_char_tbl[1][1] = 180;
    Face_char_tbl[0][1] = 180;
  } else {
    if (G.Player.Id >= PL_ADA) {
      Face_char_tbl[2][0] = 44;
      Face_char_tbl[1][0] = 44;
      Face_char_tbl[0][0] = 44;
    } else if (G.Player.Id == PL_HUNK) {
      Face_char_tbl[2][0] = 88;
      Face_char_tbl[1][0] = 88;
      Face_char_tbl[0][0] = 88;
    } else {
      Face_char_tbl[2][0] = 0;
      Face_char_tbl[1][0] = 0;
      Face_char_tbl[0][0] = 0;
    }
    Face_char_tbl[0][1] = 200;
    Face_char_tbl[1][1] = 214;
    Face_char_tbl[2][1] = 235;
  }
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Face_char_tbl[i][0], Face_char_tbl[i][1]);
    setWH(sp, Face_char_tbl[i][2], Face_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  sp = (SPRT *)ST_WORK(ST_FACE_SPRT2);
  i = 10;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Face_subchar_tbl[i][0], Face_subchar_tbl[i][1]);
    setWH(sp, Face_subchar_tbl[i][2], Face_subchar_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
}

void St_disp_face(void) {
  SPRT *sp;
  SPRT *sps;
  ulong x;
  ulong y;
  ulong x1;
  ulong y1;
  ulong i;
  ulong j;

  sp = (SPRT *)ST_WORK(ST_FACE_SPRT);
  sps = (SPRT *)ST_WORK(ST_FACE_SPRT2);
  i = 13;
  j = 10;
  x = St.Status_pos_x - 51;
  y = St.Status_pos_y - 13;
  x1 = St.Sub_pos_x + x;
  y1 = St.Sub_pos_y + y + 6;
  do {
    i--;
    setXY0(sp, Face_pos_tbl[i][0] + x, Face_pos_tbl[i][1] + y);
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i >= 4);
  if (St.St_type == ST_TYPE_MENU && (G.Status_flg & STAT_SUB_PLAYER)) {
    do {
      j--;
      setXY0(sps, Face_subpos_tbl[j][0] + x1, Face_subpos_tbl[j][1] + y1);
      G.pOt1 = Gfx_sprite(G.pOt1, sps, 0, 0);
      sps++;
    } while (j >= 3);
  }
  do {
    i--;
    setXY0(sp, Face_pos_tbl[i][0] + x, Face_pos_tbl[i][1] + y);
    sp->pImg = &Status_img;
    sp->clut = 0x400;
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i != 0);
  if (St.St_type == ST_TYPE_MENU && (G.Status_flg & STAT_SUB_PLAYER)) {
    do {
      j--;
      setXY0(sps, Face_subpos_tbl[j][0] + x1, Face_subpos_tbl[j][1] + y1);
      sps->pImg = &Status_img;
      sps->clut = 0x400;
      G.pOt1 = Gfx_sprite(G.pOt1, sps, 0, 0);
      sps++;
    } while (j != 0);
  }
}

void St_init_disp_message(void) {
  SPRT *sp;
  STATUS *pSt;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x758);
  pSt = &St;
  i = 17;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Message_char_tbl[i][0], Message_char_tbl[i][1]);
    setWH(sp, Message_char_tbl[i][2], Message_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  pSt->Message_pos_x = 7;
  pSt->Message_pos_y = 170;
}

void St_disp_message(void) {
  SPRT *sp;
  ulong x;
  ulong y;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x758);
  x = St.Message_pos_x;
  y = St.Message_pos_y;
  i = 17;
  do {
    i--;
    setXY0(sp, Message_pos_tbl[i][0] + x, Message_pos_tbl[i][1] + y);
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i != 0);
}

void St_init_disp_frame(ulong type) {
  SPRT *sp;
  STATUS *pSt;
  ulong i;

  sp = (SPRT *)ST_WORK(ST_FRAME_SPRT);
  pSt = &St;
  i = 6;
  if (type) {
    i = 17;
  }
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Frame_char_tbl[i][0], Frame_char_tbl[i][1]);
    setWH(sp, Frame_char_tbl[i][2], Frame_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  pSt->Frame_pos_x = 7;
  pSt->Frame_pos_y = 78;
}

void St_disp_frame(ulong type) {
  SPRT *sp;
  ulong x;
  ulong y;
  ulong i;

  Gfx_sprite_reset();
  sp = (SPRT *)ST_WORK(ST_FRAME_SPRT);
  i = 6;
  x = St.Frame_pos_x;
  y = St.Frame_pos_y;
  if (type) {
    i = 17;
    Frame_pos_tbl[3][1] = 145;
    Frame_pos_tbl[2][1] = 145;
  } else {
    Frame_pos_tbl[3][1] = 85;
    Frame_pos_tbl[2][1] = 85;
  }
  do {
    i--;
    setXY0(sp, Frame_pos_tbl[i][0] + x, Frame_pos_tbl[i][1] + y);
    G.pOt0 = Gfx_sprite(G.pOt0, sp, 0, 0);
    sp++;
  } while (i != 0);
}

void St_init_disp_menu0(void) {
  SPRT *sp;
  STATUS *pSt;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x8ac);
  pSt = &St;
  i = 8;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Menu0_char_tbl[i][0], Menu0_char_tbl[i][1]);
    setWH(sp, Menu0_char_tbl[i][2], Menu0_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  pSt->Menu0_pos_x = 59;
  pSt->Menu0_pos_y = 16;
  pSt->Mcursol0 = ST_MENU_ITEM;
}

void St_disp_menu0(void) {
  SPRT *sp;
  SPRT *top;
  ulong x;
  ulong y;
  ulong i;
  uchar *a;
  uchar *b;
  uchar *a2;
  uchar *b2;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x8ac);
  i = 8;
  x = St.Menu0_pos_x;
  y = St.Menu0_pos_y;
  do {
    i--;
    setXY0(sp, Menu0_pos_tbl[i][0] + x, Menu0_pos_tbl[i][1] + y);
    sp++;
  } while (i >= 5);
  do {
    i--;
    if (St.St_type == ST_TYPE_MENU) {
      if (St.Mcursol0 != i) {
        setRGB0(sp, 40, 40, 40);
      } else if (St.Sub_rtn0 > ST_MENU0_SELECT) {
        setRGB0(sp, 128, 64, 64);
      } else {
        setRGB0(sp, 128, 128, 128);
      }
    } else {
      setRGB0(sp, 40, 40, 40);
    }
    setXY0(sp, Menu0_pos_tbl[i][0] + x, Menu0_pos_tbl[i][1] + y);
    sp->pImg = &Status_parts_img;
    sp->clut = 0xc0;
    sp++;
  } while (i != 0);
  do {
    sp--;
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    a2 = ST_WORK(ST_LIST);
    b2 = ST_WORK(ST_NUM_SPRT);

    if (b2 < a2) {
      b2 = a2;
    }
    top = (SPRT *)(b2 + 0x8ac);
  } while (top < sp);
}

void St_init_disp_menu1(ulong ctype, ulong wtype) {
  SPRT *sp;
  ulong clut;
  STATUS *pSt;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x94c);
  clut = 0;
  pSt = &St;
  i = 8;
  if (wtype) {
    i = 9;
  }
  if (ctype & 1) {
    Menu1_char_tbl[3][0] = 0;
  } else {
    Menu1_char_tbl[3][0] = 48;
  }
  if (ctype & 2) {
    Menu1_char_tbl[0][0] = 104;
    Menu1_char_tbl[0][1] = 19;
  } else {
    Menu1_char_tbl[0][0] = 192;
    Menu1_char_tbl[0][1] = 56;
  }
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Menu1_char_tbl[i][0], Menu1_char_tbl[i][1]);
    setWH(sp, Menu1_char_tbl[i][2], Menu1_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = clut;
    sp++;
  } while (i >= 5);
  clut = 0;
  do {
    i--;
    setSemiTrans(sp, 0);
    if (i == pSt->Mcursol1) {
      setRGB0(sp, 64, 64, 128);
    } else {
      setRGB0(sp, 128, 128, 128);
    }
    setUV0(sp, Menu1_char_tbl[i][0], Menu1_char_tbl[i][1]);
    setWH(sp, Menu1_char_tbl[i][2], Menu1_char_tbl[i][3]);
    sp->pImg = &Status_parts_img;
    sp->clut = clut;
    sp++;
  } while (i != 0);
  pSt->Menu1_pos_x = 162;
  pSt->Menu1_pos_y = 70;
  pSt->Mcursol1 = ST_CMD_USE;
}

void St_disp_menu1(ulong wtype) {
  SPRT *sp;
  SPRT *top;
  ulong x;
  ulong y;
  ulong cursol;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x94c);
  x = St.Menu1_pos_x;
  y = St.Menu1_pos_y;
  cursol = St.Mcursol1;
  Gfx_sprite_reset();
  if (wtype) {
    Menu1_pos_tbl[0][1] = 77;
    i = 9;
  } else {
    Menu1_pos_tbl[0][1] = 56;
    i = 8;
  }
  do {
    i--;
    setXY0(sp, Menu1_pos_tbl[i][0] + x, Menu1_pos_tbl[i][1] + y);
    sp++;
  } while (i >= 5);
  do {
    i--;
    if (i == cursol) {
      setRGB0(sp, 64, 64, 128);
    } else {
      setRGB0(sp, 128, 128, 128);
    }
    setXY0(sp, Menu1_pos_tbl[i][0] + x, Menu1_pos_tbl[i][1] + y);
    sp->pImg = &Status_parts_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  do {
    sp--;
    G.pOt0 = Gfx_sprite(G.pOt0, sp, 0, 0);
    {
      uchar *a = ST_WORK(ST_LIST);
      uchar *b = ST_WORK(ST_NUM_SPRT);

      if (b < a) {
        b = a;
      }
      top = (SPRT *)(b + 0x94c);
    }
  } while (top < sp);
}

void St_init_disp_itemlist(void) {
  SPRT *sp;
  STATUS *pSt;
  long i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x6cc);
  pSt = &St;
  i = 7;
  if (G.Player.Id >= PL_ADA) {
    Itemlist_char_tbl[0][1] = 60;
  } else {
    Itemlist_char_tbl[0][1] = 30;
  }
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Itemlist_char_tbl[i][0], Itemlist_char_tbl[i][1]);
    setWH(sp, Itemlist_char_tbl[i][2], Itemlist_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  pSt->Itemlist_pos_x = 220;
  pSt->Itemlist_pos_y = 70;
}

void St_disp_itemlist(void) {
  SPRT *sp;
  ulong x;
  ulong y;
  ulong max;
  ulong i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x6cc);
  i = 7;
  x = St.Itemlist_pos_x;
  y = St.Itemlist_pos_y;
  max = G.Max_item_num;
  Itemlist_pos_tbl[4][1] = (max - 6) * 15 + 93;
  do {
    i--;
    setWH(sp, 5, (max >> 1) * 30);
    setXY0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
    Gfx_sprite_reset();
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i >= 6);
  do {
    i--;
    setXY0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
    if (St.St_type != ST_TYPE_ITEMBOX || i != 2) {
      G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    }
    sp++;
  } while (i >= 3);
  do {
    i--;
    setXY0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
    if (i) {
      setWH(sp, 80, (max >> 1) * 30);
    } else {
      if (G.Item_work[ST_SLOT_SPECIAL].Id == ITEM_VACCINE) {
        setUV0(sp, 80, 90);
      }
      if (G.Item_work[ST_SLOT_SPECIAL].Id == ITEM_G_VIRUS) {
        setUV0(sp, 80, 120);
      }
    }
    sp->pImg = &Status_img;
    sp->clut = 0x200;
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp++;
  } while (i != 0);
}

void St_init_disp_equip(void) {
  SPRT *sp;
  long i;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x640);
  i = 7;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Equip_char_tbl[i][0], Equip_char_tbl[i][1]);
    setWH(sp, Equip_char_tbl[i][2], Equip_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
}

void St_disp_equip(void) {
  SPRT *sp;
  SPRT *p;
  ulong x;
  ulong y;
  ulong equip_no;
  ulong size;
  ulong i;
  ushort j;
  STATUS *pSt;
  uchar *a;
  uchar *b;

  a = ST_WORK(ST_LIST);
  b = ST_WORK(ST_NUM_SPRT);

  if (b < a) {
    b = a;
  }
  sp = (SPRT *)(b + 0x640);
  i = 7;
  pSt = &St;
  equip_no = St.Equip_item_no;
  y = St.Itemlist_pos_y - 41;
  size = G.Item_work[equip_no].Size;
  x = St.Itemlist_pos_x - 52;
  if (St.St_type == ST_TYPE_ITEMBOX) {
    i = 6;
    x = St.Itemlist_pos_x;
    sp = (SPRT *)(b + 0x654);
  }
  j = i;
  do {
    i--;
    setXY0(sp, Equip_pos_tbl[i][0] + x, Equip_pos_tbl[i][1] + y);
    sp++;
  } while (i >= 3);
  p = sp;
  do {
    j--;
    p--;
    G.pOt1 = Gfx_sprite(G.pOt1, p, 0, 0);
  } while (j >= 3);
  setXY0(sp, Equip_pos_tbl[1][0] + x, Equip_pos_tbl[1][1] + y);
  sp->pImg = &Status_img;
  sp->clut = 0x200;
  G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  sp++;
  if (size) {
    setXY0(sp, Equip_pos_tbl[0][0] + x, Equip_pos_tbl[0][1] + y);
    setWH(sp, 80, 30);
    if (size == 2) {
      equip_no--;
    }
  } else {
    setXY0(sp, Equip_pos_tbl[0][0] + x + 20, Equip_pos_tbl[0][1] + y);
    setWH(sp, 40, 30);
  }
  setUV0(sp, (equip_no & 1) * 40, (equip_no >> 1) * 30);
  sp->pImg = &Status_img;
  sp->clut = 0x200;
  if (pSt->Equip_item_no != ST_EQUIP_NONE) {
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  }
}

void St_init_disp_wall(void) {
  SPRT *pSp;
  long i;

  pSp = (SPRT *)ST_WORK(ST_WALL_SPRT);
  for (i = 35; i != 0;) {
    i--;
    setSemiTrans(pSp, 0);
    setRGB0(pSp, 128, 128, 128);
    setUV0(pSp, 0x50, 0x96);
    setWH(pSp, 0x30, 0x30);
    pSp->pImg = &Status_img;
    pSp->clut = 0x200;
    pSp++;
  }
}

void St_disp_wall(void) {
  SPRT *p;
  ulong *pW;
  long i;
  long j;
  long x;
  long y;

  p = (SPRT *)ST_WORK(ST_WALL_SPRT);
  pW = D_800DF6B0;
  i = 5;
  y = 0xf0;
  while (i != 0) {
    y -= 0x30;
    i--;
    j = 7;
    x = 0x150;
    while (j != 0) {
      x -= 0x30;
      j--;
      setXY0(p, x, y);
      pW[0x81] = (ulong)Gfx_sprite((void *)pW[0x81], p, 0, 0);
      p++;
    }
  }
}

void St_init_disp_ECG(void) {
  SPRT *sp;
  LINE_F2 *lf2;
  STATUS *pSt;
  ulong i;

  sp = (SPRT *)ST_WORK(ST_ECG_SPRT);
  pSt = &St;
  lf2 = (LINE_F2 *)ST_WORK(ST_ECG_LINE);
  i = 2;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, ECG_char_tbl[i][0], ECG_char_tbl[i][1]);
    setWH(sp, ECG_char_tbl[i][2], ECG_char_tbl[i][3]);
    sp->pImg = &Status_img;
    sp->clut = 0;
    sp++;
  } while (i != 0);
  for (i = 32; i != 0; i--) {
    setSemiTrans_line(lf2, 1);
    setRGB0_line(lf2, 128, 128, 128);
    lf2->code = 4;
    lf2++;
  }
  pSt->Heal_x = 10;
  pSt->Cure_y = 70;
  pSt->Status_pos_x = 58;
  pSt->Ecg_x = 0;
  pSt->Ecg_rtn = 0;
  pSt->Recover_type = 0;
  pSt->Status_pos_y = 29;
}

void St_disp_ECG(ulong type) {
  SPRT *sp;
  ECG_POINT *pTbl;
  LINE_F2 *lf2;
  STATUS *pSt;
  ulong i;
  ulong tbl;

  i = 32;
  sp = (SPRT *)ST_WORK(ST_ECG_SPRT);
  lf2 = (LINE_F2 *)ST_WORK(ST_ECG_LINE);
  pSt = &St;
  pTbl = Ecg_line_tbl[type];
  pSt->Ecg_x = (pSt->Ecg_x + 1) & 0x7f;
  switch (pSt->Recover_type) {
    case 0:
      do {
        i--;
        tbl = pSt->Ecg_x - i;
        if (tbl < 80) {
          lf2->r0 = Ecg_col_tbl[type][0] - Ecg_col_tbl[type][3] * i;
          lf2->g0 = Ecg_col_tbl[type][1] - Ecg_col_tbl[type][4] * i;
          lf2->b0 = Ecg_col_tbl[type][2] - Ecg_col_tbl[type][5] * i;
          lf2->x1 = lf2->x0 = pSt->Status_pos_x + 12 + tbl;
          lf2->y0 = (ushort)pSt->Status_pos_y + 2 + pTbl[tbl].Y;
          lf2->y1 = lf2->y0 + pTbl[tbl].H;
          lf2++;
        }
      } while (i != 0);
      break;
    case 1:
      if (pSt->Ecg_rtn) {
        pSt->Heal_x = 10;
        pSt->Recover_type = 0;
        pSt->Ecg_rtn = 0;
        pSt->Ecg_x = 0;
        break;
      }
      pSt->Heal_x += 3;
      do {
        i--;
        tbl = pSt->Heal_x - i;
        if (tbl >= 11 && tbl < 93) {
          lf2->r0 = 16;
          lf2->g0 = -1 - (i << 3);
          lf2->b0 = 16;
          lf2->x0 = lf2->x1 = pSt->Status_pos_x + tbl;
          lf2->y0 = pSt->Status_pos_y + 4;
          lf2->y1 = pSt->Status_pos_y + 35;
          lf2++;
        }
      } while (i != 0);
      if (pSt->Heal_x > 128) {
        pSt->Ecg_rtn = 1;
      }
      break;
    case 2:
      if (pSt->Ecg_rtn) {
        pSt->Cure_y = 70;
        pSt->Recover_type = 0;
        pSt->Ecg_rtn = 0;
        pSt->Ecg_x = 0;
        break;
      }
      pSt->Cure_y -= 3;
      do {
        i--;
        tbl = pSt->Cure_y - i;
        if (tbl >= 3 && tbl < 36) {
          lf2->g0 = 16;
          lf2->r0 = 16;
          lf2->b0 = i * 8;
          lf2->x0 = pSt->Status_pos_x + 11;
          lf2->x1 = pSt->Status_pos_x + 92;
          lf2->y0 = lf2->y1 = pSt->Status_pos_y + tbl;
          lf2++;
        }
      } while (i != 0);
      if (pSt->Cure_y < -20) {
        pSt->Ecg_rtn = 1;
      }
      break;
    case 3:
      if (pSt->Ecg_rtn) {
        pSt->Heal_x = 10;
        pSt->Recover_type = 0;
        pSt->Ecg_rtn = 0;
        pSt->Ecg_x = 0;
        break;
      }
      pSt->Heal_x += 3;
      do {
        i--;
        tbl = pSt->Heal_x - i;
        if (tbl >= 11 && tbl < 93) {
          lf2->g0 = lf2->r0 = -1 - (i << 3);
          lf2->b0 = 16;
          lf2->x0 = lf2->x1 = pSt->Status_pos_x + tbl;
          lf2->y0 = pSt->Status_pos_y + 4;
          lf2->y1 = pSt->Status_pos_y + 35;
          lf2++;
        }
      } while (i != 0);
      if (pSt->Heal_x > 128) {
        pSt->Ecg_rtn = 1;
      }
      break;
  }
  setUV0(sp, type * 46, 35);
  setXY0(sp, pSt->Status_pos_x + 47, pSt->Status_pos_y + 25);
  sp->pImg = &Status_parts_img;
  sp->clut = 0x20;
  G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  sp++;
  setXY0(sp, pSt->Status_pos_x + 2, pSt->Status_pos_y);
  G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  do {
    sp--;
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  } while ((SPRT *)ST_WORK(ST_ECG_SPRT) + 1 < sp);
  while ((LINE_F2 *)ST_WORK(ST_ECG_LINE) < lf2) {
    lf2--;
    G.pOt1 = Gfx_tile(G.pOt1, lf2);
  }
}

void St_init_disp_itp(ulong type) {
  SPRT *sp;
  SPRT *pft4;
  long i;
  long j;

  sp = (SPRT *)ST_WORK(ST_ITP_SPRT2);
  pft4 = (SPRT *)ST_WORK(ST_ITP_SPRT);
  i = 2;
  j = 2;
  do {
    j--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, 0, 0);
    setWH(sp, 112, 72);
    sp->clut = 0;
    sp->pImg = Item_img;
    sp++;
  } while (j != 0);
  if (type) {
    do {
      setSemiTrans(pft4, 1);
      setUVWH_sprt(pft4, 0, 0, 112, 72);
      setRGB0(pft4, 128, 128, 128);
      pft4->clut = 0;
      pft4->pImg = Item_img;
      pft4++;
      i--;
    } while (i != 0);
    i = 8;
    do {
      i--;
      for (j = 2; j != 0; j--) {
        setSemiTrans(sp, 0);
        setRGB0(sp, 128, 128, 128);
        setUV0(sp, Itemget_char[i][0], Itemget_char[i][1]);
        setWH(sp, Itemget_char[i][2], Itemget_char[i][3]);
        sp->pImg = &Status_img;
        sp->clut = 0;
        sp++;
      }
    } while (i != 0);
    f_x = 16;
    f_y = 10;
    xx = 112;
    yy = 72;
    timer = 0;
  }
}

void St_disp_itp(ulong type) {
  SPRT *sp;
  SPRT *pft4;
  ulong x;
  ulong y;

  sp = (SPRT *)ST_WORK(ST_ITP_SPRT2);
  pft4 = (SPRT *)ST_WORK(ST_ITP_SPRT);
  x = St.Frame_pos_x + f_x;
  y = St.Frame_pos_y + f_y;
  if (G.Cbuf_id) {
    sp++;
  }
  if (type) {
    setXY0(sp, St.Frame_pos_x + 16, St.Frame_pos_y + 10);
  } else {
    setXY0(sp, St.Frame_pos_x + 50, St.Frame_pos_y + 10);
  }
  G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  if (type) {
    if (G.Cbuf_id) {
      pft4++;
    }
    setXY0(pft4, x, y);
    setWH(pft4, xx, yy);
    if (St.Sub_rtn1 == ST_GETI_FLY) {
      G.pOt1 = Gfx_sprite(G.pOt1, pft4, 112, 72);
    }
  }
}

void St_init_disp_filesel(uchar *buf) {
  SPRT *sp;
  ulong i;
  ulong j;

  if (Sub_thread_hold) {
    Sub_thread_mode_set(0);
  }
  sp = (SPRT *)ST_WORK(ST_ITP_SPRT);
  i = 2;
  Tex_load_buf((void *)(((ulong)buf + 7) & ~7), &File_img, 0x15c2, 0);
  do {
    i--;
    for (j = 2; j != 0; j--) {
      setRGB0(sp, 128, 128, 128);
      setUV0(sp, i * 8 + 48, 0);
      setWH(sp, 8, 8);
      sp->clut = 0;
      sp->code = 0;
      sp->pImg = &File_img;
      sp++;
    }
  } while (i != 0);
}

void St_disp_filesel(void) {
  SPRT *sp;
  ulong i;

  Gfx_sprite_reset();
  sp = (SPRT *)ST_WORK(ST_ITP_SPRT);
  i = 2;
  do {
    i--;
    if (St.Sub_rtn1 == ST_FILE_BOOK_LEFT + i) {
      setUV0(sp, i * 16 + 16, 8);
    } else {
      setUV0(sp, i * 16 + 24, 8);
    }
    setXY0(sp, St.Frame_pos_x + 19 + i * 186 - 10, St.Frame_pos_y + 54);
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp += 2;
  } while (i != 0);
}

void St_init_disp_file(uchar *buf) {
  SPRT *sp;
  ulong h;
  ulong i;
  ulong j;
  char q;
  long r;

  Sub_thread_mode_set(0);
  buf = (uchar *)(((ulong)buf + 7) & ~7);
  sp = (SPRT *)ST_WORK(ST_FILE_SPRT);
  i = 2;
  if (File2_flg == 0) {
    j = G.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file];
    h = File_data[j].Back_h;
  } else {
    r = St.F_sel_file;
    q = r / 2;
    r -= q * 2;
    if (!(uchar)r) {
      j = G.File2_tag[(uchar)q] >> 4;
    } else {
      j = G.File2_tag[(uchar)q] & 0xf;
    }
    h = File_data2[j].Back_h;
    if (j >= 11 && j <= 13) {
      j = 1;
    }
  }
  Tex_load_buf(buf, &File_img, File_tex_no[j], 1);
  do {
    setSemiTrans(sp, 1);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, 0, 0);
    setWH(sp, 256, 256 - h);
    sp->clut = 0;
    sp->pImg = &File_img;
    sp++;
  } while (--i != 0);
  for (i = 2; i != 0; i--) {
    setSemiTrans(sp, 1);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, 0, 256 - h);
    setWH(sp, 128, h);
    sp->clut = 0;
    sp->pImg = &File_img;
    sp++;
  }
  i = 2;
  do {
    i--;
    for (j = 2; j != 0; j--) {
      setSemiTrans(sp, 1);
      setRGB0(sp, 128, 128, 128);
      setUV0(sp, i * 14 + 28, 12);
      setWH(sp, 12, 13);
      sp->pImg = &Status_parts_img;
      sp->clut = 0x40;
      sp++;
    }
  } while (i != 0);
  St.File_pos_x = 25;
  St.File_pos_y = 30;
}

void St_disp_file(void) {
}

void ST_Om_trans(void) {
  ulong i;
  ulong j;
  MD_WORK *pM;

  i = 4;
  Geom.Vtrans[0] = 114 << 2;
  Geom.Vtrans[1] = (St.Frame_pos_y + 70) << 2;
  SetGeomScreen(207);
  Set_view(v_p, v_r);
  v_p[1] = 540 - St.Goffset_add;
  do {
    i--;
    Gfx_3d_start(0);
    model_disp((MD_WORK *)St.Fmodel[0][i * 10], 0, i);
    j = 16;
    if (i != 3) {
      j = 8;
    }
    do {
      j--;
      pM = (MD_WORK *)St.Fmodel[0][i * 10 + j + 1];
      if (i == St.F_sel_book && j == St.F_sel_file) {
        pM->pTmd = pFile_tag_sel;
      } else {
        pM->pTmd = pFile_tag;
      }
      if (i != 3) {
        if (G.File_tag_bk[i * 8 + j] != 255) {
          model_disp(pM, 1, j);
        }
      } else if (G.File2_num != 255 && j < G.File2_num) {
        model_disp(pM, 2, j);
      }
    } while (j != 0);
    Model_flush();
  } while (i != 0);
}

void model_disp(MD_WORK *pOm, ulong type, ulong no) {
  MATRIX Mx;
  MATRIX M2;
  SVECTOR sv;
  SVECTOR rot;
  VECTOR v;
  STATUS *pSt;
  ST_LIGHTS *pL;
  long i;
  long j;
  long b0;
  long t;

  Mx = GsIDMATRIX;
  if (type == 1) {
    sv.vx = 0;
    rot.vx = 0;
    sv.vy = 0;
    rot.vy = 0;
    sv.vz = 0;
    rot.vz = 0;
    RotMatrix(&rot, &Mx);
    ApplyMatrix(&Mx, &sv, &v);
    t = sv.vx - 23;
    t -= no;
    pOm->Pos_x = t;
    pOm->Pos_y = sv.vy + no * 62 - 222;
    pOm->Pos_z = sv.vz + 233;
  } else if (type == 2) {
    short s;

    sv.vx = 0;
    rot.vx = 0;
    sv.vy = 0;
    rot.vy = 0;
    sv.vz = 0;
    rot.vz = 0;
    RotMatrix(&rot, &Mx);
    ApplyMatrix(&Mx, &sv, &v);
    {
    short o[3] = {0, 0, 233};

    s = no;
    if (no >= 8) {
      s = no - 8;
      o[0] = -10;
      o[1] = 12;
      o[2] = 255;
    }
    t = sv.vx - 23;
    pOm->Pos_x = t - s + o[0];
    pOm->Pos_y = sv.vy + s * 62 - 222 + o[1];
    pOm->Pos_z = sv.vz + o[2];
    }
  } else {
    pSt = &St;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    b0 = pSt->F_sel_book;
    rot.vy = -(pSt->F_move_x + ((b0 - no) << 10));
    RotMatrix(&rot, &Mx);
    sv.vx = 430;
    sv.vy = 0;
    sv.vz = 0;
    ApplyMatrix(&Mx, &sv, &v);
    pOm->Pos_x = v.vx;
    pOm->Pos_y = v.vy;
    pOm->Pos_z = v.vz;
    if (pSt->Sub_rtn1 == ST_FILE_BOOK_OPEN) {
      pOm->Cdir_y += 38;
    }
    if (pSt->Sub_rtn1 == ST_FILE_BOOK_CLOSE) {
      pOm->Cdir_y -= 38;
    }
    if (pSt->Sub_rtn1 == ST_FILE_PAGE_OPEN) {
      pOm->Pos_y += 38;
    }
    if (pSt->Sub_rtn1 == ST_FILE_PAGE_CLOSE) {
      pOm->Pos_y -= 38;
    }
    if (pSt->Sub_rtn1 < ST_FILE_BOOK_CLOSE) {
      if (pOm->Pos_x >= 0) {
        pOm->Pos_x -= (pSt->Goffset_add + 2) * 2;
        if (pOm->Pos_x > 0) {
          goto moved;
        }
        pOm->Pos_x = 0;
      }
      pOm->Pos_x += (pSt->Goffset_add + 2) * 2;
      if (pOm->Pos_x >= 0) {
        pOm->Pos_x = 0;
      }
    } else {
      pOm->Pos_x = 0;
    }
  }
moved:
  RotMatrix((SVECTOR *)&pOm->Cdir_x, (MATRIX *)pOm->M);
  CompM(pOm->pSuper, (MATRIX *)pOm->M, &pOm->Workm);
  SortGT3_neo(&pOm->Workm, (long *)pOm->Mtx1);
  pL = &pOm->Light;
  i = 0;
  for (;;) {
    float x;
    float y;
    float z;
    float Len;

    if (i >= 3) {
      break;
    }
    for (j = 0; j < 3; j++) {
      pL->L[i].Dir[j] = LIGHTMATRIX.m[j][i] >> 8;
      pL->L[i].Col[j] = COLORMATRIX.m[j][i] >> 4;
      pL->L[i].Colc[j] = COLORMATRIX.m[j][i] >> 4;
    }
    x = LIGHTMATRIX.m[0][i];
    y = LIGHTMATRIX.m[1][i];
    z = LIGHTMATRIX.m[2][i];
    Len = sqrtf(x * x + y * y + z * z);
    if (Len > 1.0f) {
      Len = 120.0f / Len;
    } else {
      Len = 0.0f;
    }
    pL->L[i].Dir[0] = Len * x;
    pL->L[i].Dir[1] = Len * y;
    pL->L[i].Dir[2] = Len * z;
    pL->Col[i] = 0x7d;
    pL->Colc[i] = 0x7d;
    i++;
  }
  pL->Num = 3;
  Set_light((VECTOR *)pOm->Workm.t);
  pOm->pEnt = pOm->pTmd->pEnt;
  Model_draw_add(&pOm->Light);
}
