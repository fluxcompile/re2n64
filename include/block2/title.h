#ifndef BLOCK2_TITLE_H
#define BLOCK2_TITLE_H
#include "block0/n64gfx.h"

/* a 0x20-byte item passed to Gfx_fill_box */
typedef struct {
  uchar tag[4];
  uchar r0, g0, b0, code;
  short x0, y0, w, h;
  uchar unk_10[0x10];
} B2_ITEM2;

/* a title sprite: where it goes, its size and texture position, and its blending */
typedef struct {
  short x, y, w, h;
  uchar u, v;
  uchar flg; /* passed to setSemiTrans */
  uchar rate;
} T_MOJI_TBL;

/* TITLE_WORK, with 8 more bytes before the sprites */
typedef struct {
  uchar Main_rtn, Sub_rtn0, Sub_rtn1, Sub_rtn2;
  uchar Stereo_bak, Sel_mode, Cur, Disp_cnt;
  uchar Disp_add, Moji_move_cnt, Moji_kido, Moji_kido2;
  uchar Rookie_cnt, Rookie_flg;
  short Timer, Kido, Add;
  short Box_kido, Lic_y;
  long Lic_drop;
  SPRT Moji[53][2]; /* 0x1C: both buffers */
} TITLE_WORK;

extern uchar *pRoom_buf;
void Bg_request(long a);
void setSemiTrans(void *p, ushort On);
void View_fit(long n);
void Moji_set_work(void);
extern long Bg_buf0_no, Bg_buf1_no, Rumble_reset_flg;
void Snd_sys_core_set(ulong, ulong);
void Init_movie_work(ulong);
void Title_bg_load(void);
void Title_lic_disp(void);

void Gfx_sprite_reset(void);
unsigned long (*Gfx_sprite(unsigned long (*pDl)[2], void *pItem, ulong, ulong))[2];
void Title_bg_reload(void);
void Moji_SelectMode(ulong, ulong, ulong, ulong);
void Moji_Game_mode(ulong);
void Moji_License(void);
void Moji_Sample(void);
void Title_box_disp(void);
void Moji_Survivor_title(ulong c, ulong c2, ulong Flg);

extern ulong pZbuf;
ulong Sram_word_get(ulong a);
extern long Rand_seed;
ulong osGetCount(void);
/* a 0x10-byte box passed to Gfx_fill_box */
typedef struct {
  ulong Tag;
  uchar r, g, b, Code;
  short x, y, w, h;
} B2_BOX;
/* a save as it sits in G from Card_head on: the card header and the save data */
typedef struct {
  struct _CARD Head;
  SAVE_DATA Save_data;
} B2_SAVE;

void Init_tbl_load(void);
void St_reset(void);
void Esp_init_C(void);
void Spl_set(void);

typedef struct {
  ulong w[11];
} B2_ITEM_WORKS;

extern ulong Title_mes_data[236];
extern ulong Kage_rgb_tbl[3];
extern ulong Blood_rgb_tbl[3];
extern B2_ITEM2 Title_box_tbl[2];
extern T_MOJI_TBL Moji_work_tbl[52];
extern void (*Title_rtn_tbl[5])(void);
extern void (*Title_main_tbl[6])(void);
extern ushort Pdemo_file_tbl[6];
extern void (*Survivor_title_tbl[2])(void);
extern B2_BOX Frame[8];
extern ushort Moji_player_tbl[4];
extern ushort Moji_random_tbl[4];
extern ushort Moji_violence_tbl[6];
extern ushort Moji_blood_tbl[2];
extern uchar File2_keep_flg;
extern TITLE_WORK Ti;
extern uchar Moji_tex2[28];
extern uchar Moji_tex[28];
extern uchar Blood_tex[28];
extern T_MOJI_TBL *pMoji_work_tbl;
extern ulong D_801614D8[2];
extern ulong Title_mode_dir;
extern ulong Rookie_flg_bak;
extern ulong Title_player_dir;
extern ulong D_801614EC;
extern ulong Title_random_dir;
extern ulong D_801614F4;
extern ulong Title_gore_dir;
extern ulong D_801614FC;
extern ulong Title_blood_dir;
extern ulong D_80161504;
extern ulong Title_sound_dir;
extern ulong Title_sel_val;
extern uchar *pMoji_tex_end;
extern ulong D_80161514[3];
extern uchar Blood_tex_buf[2000];

void Title(void);
void Capcom_logo(void);
void Title_init(void);
void Title_main(void);
void Title_main_game(void);
void Title_main_wait(void);
void Title_main_reset(void);
void Title_main_select(void);
void Moji_Sel(void);
void Title_sel_menu(void);
void Title_sel_mode(void);
void Title_sel_player(void);
void Title_sel_random(void);
void Title_sel_gore(void);
void Title_sel_blood(void);
void Title_sel_sound(void);
void Title_main_load(void);
void Title_main_option(void);
void Title_main_information(void);
void Survivor_title_init(void);
void Survivor_title_main(void);
void Survivor_title_fade_in(void);
void Survivor_title_sel(void);
void Title_info_sel(void);
void Moji_Rookie(ulong Flg);
void Moji_Player(ulong Flg);
void Moji_Random(ulong Flg);
void Moji_Gore(ulong Flg);
void Moji_Sound(ulong Flg);
void Moji_Survivor_sel(void);
void Moji_PressAnyKey(ulong c);
void Title_game_init(void);

#define TI_RTN_LOGO 0
#define TI_RTN_INIT 1
#define TI_RTN_MAIN 2
#define TI_RTN_SURVIVOR_INIT 3
#define TI_RTN_SURVIVOR_MAIN 4

#define TI_MAIN_WAIT 0
#define TI_MAIN_SELECT 1
#define TI_MAIN_LOAD 2
#define TI_MAIN_GAME 3
#define TI_MAIN_OPTION 4
#define TI_MAIN_RESET 5

#define TI_SURV_FADE_IN 0
#define TI_SURV_SEL 1

#define TI_SEL_MENU 0
#define TI_SEL_MODE 1
#define TI_SEL_SOUND 2
#define TI_SEL_PLAYER 3
#define TI_SEL_GORE 4
#define TI_SEL_BLOOD 5
#define TI_SEL_START 6
#define TI_SEL_RANDOM 7

#define TI_STEP_INIT 0
#define TI_STEP_OPEN 1
#define TI_STEP_INPUT 2
#define TI_STEP_CLOSE 3

#define TI_ROW_LOAD 0
#define TI_ROW_NEW_GAME 1
#define TI_ROW_OPTION 2

#endif
