#ifndef BLOCK6_ENDING_H
#define BLOCK6_ENDING_H
#include "block0/n64gfx.h"

typedef struct {
  uchar Flg;
  uchar Attr;
  uchar unk_2;
  uchar Str_no;
  ushort X;
  ushort Y;
  ulong Rgb;
} B6_ENT;

#define B6_ENTF_SHOW 0x1
#define B6_ENTF_FADE_IN 0x4
#define B6_ENTF_FADE_OUT 0x8
#define B6_ENTA_OFF 0x20

#define END_MAIN_FADE_IN 0
#define END_MAIN_RUN 1
#define END_MAIN_FADE_OUT 2
#define END_MAIN_EXIT 3

#define END_MOVIE 0
#define END_STAFF_ROLL 1
#define END_IDLE 2
#define END_MOVIE_WAIT 3
#define END_RESULT_INIT 4
#define END_RESULT 5
#define END_REWARD 6
#define END_SAVE 7
#define END_HUNK_INIT 8
#define END_HUNK 9
#define END_HUNK_SAVE 10
#define END_TOFU_INIT 11
#define END_TOFU 12
#define END_TOFU_SAVE 13
#define END_KEY_INIT 14
#define END_KEY 15
#define END_KEY_EXIT 16
#define END_SURVIVOR_INIT 17
#define END_SURVIVOR 18

#define END_ENT_RANK 4
#define END_ENT_LEON_A 9
#define END_ENT_CLAIRE_A 10
#define END_ENT_LEON_B 11
#define END_ENT_CLAIRE_B 12
#define END_ENT_TITLE 13
#define END_ENT_SMG 18
#define END_ENT_ROCKET 19
#define END_ENT_GATLING 20

#define END_MASK_RESULT 0x3e000
#define END_MASK_REWARD 0x1bc0000

typedef struct {
  ulong Id;
  ulong Size;
  ulong Type;
} B6_FILE;

typedef struct {
  ulong Key;
  ulong Cnt;
} B6_PAIR;

typedef struct {
  uchar Id;
  uchar Sub;
  uchar Pad[2];
} B6_SLOT;

typedef struct {
  uchar Pad0[0x1c];
  ushort Zonbi_cnt, Cure_cnt, Save_cnt;
  uchar Pad1[6];
  ulong Weapon_mugen;
  uchar Pad2[0x1ec];
  ulong Item_flg[8];
  uchar Pad3[0x150];
  ulong Zapping_flg[2];
  uchar Pad4[8];
  B6_SLOT A[11];
  B6_SLOT B[64];
  uchar Tail[0x28];
} B6_WORK;

extern uchar Fb_cur;
extern ulong Cfb_draw;

extern long Rumble_reset_flg;
extern uchar *pRoom_buf;

extern uchar Fade_rtn;
extern ulong pZbuf;
extern SND_BGM Seq_ctr[3];
extern uchar *pRoom_bgm;

typedef struct { ushort v[10]; } B6_POS10;
typedef struct { ushort Tpage; ushort Clut; uchar U, V, W, H; uchar Ox, Oy; } B6_PIECE;
extern long Rand_seed;
extern uchar File2_keep_flg;

typedef struct { uchar Data[0x6EC]; } B6_SAVE;

void Bg_request(long a);
void Game_state_clr(void);
void Task_lchain(ulong);
ulong Fade_status(ulong);
void Init_movie_work(ulong Id);
void Snd_room_bgm_start(void);
void Snd_room_bgm_start2(void);
ulong Sram_word_get(ulong Adr);
void Sram_word_set(ulong Adr, ulong Val);
void Gfx_sprite_reset(void);
ulong osGetCount(void);
void Status_init(void);
void St_reset(void);

void Ending_init(void);
void Ending_ent_disp(void);
void Ending_ent_set(ulong Mask, uchar Val, uchar Clr);
ulong Ending_item_search(uchar Id);
void Init_tbl_load(void);
void Ending_bg_set(uchar No);
void Ending_fade_adjust(long i, short Val, ulong a2, ulong a3);
void Staff_roll_stop(ulong Cnt);
void Staff_roll(void);

void Ending_fade_in(void);
void Ending_main(void);
void Ending_fade_out(void);
void Ending_exit(void);

typedef unsigned long long B6_Q;
extern ushort *pFrame_buf;
extern ushort *pFrame_buf2;
extern ulong Screen_w;
extern ulong Screen_h;
unsigned long (*Gfx_fb_clear(unsigned long (*pDl)[2]))[2];

extern void (*Ending_main_tbl[4])(void);
extern B6_PIECE Ending_font_tbl[57];
extern B6_ENT Ending_ent[31];
extern uchar Ending_str_tbl[168];
extern TEX_HDR *Ending_tex_tbl[4];
extern ushort Ending_bg_tbl[6];
extern B6_FILE Staff_roll_tbl[9];
extern B6_PAIR Staff_roll_stop_tbl[3];
extern TEX_HDR Ending_tex0;
extern TEX_HDR Ending_tex1;
extern TEX_HDR Ending_tex2;
extern TEX_HDR Ending_tex3;
extern uchar Ending_rank_disp;
extern uchar Ending_main_rtn;
extern uchar Ending_bg_err_flg;
extern uchar Ending_rtn;
extern ushort Ending_rank;
extern uchar Ending_time_pt;
extern uchar Ending_save_pt;
extern uchar Ending_cure_pt;
extern uchar Ending_hour;
extern uchar Ending_min;
extern uchar Ending_sec;
extern uchar Ending_save_cnt;
extern ulong Ending_timer;
extern ulong Ending_ent_mask;
extern ulong Ending_rgb_add;
extern ushort Ending_flg;

#define ENDF_FADE_IN 0x1
#define ENDF_FADE_OUT 0x2
#define ENDF_FADE_EXIT 0x4
#define ENDF_FADE_MAIN 0x8

#define ENDF_GET_SMG 0x10
#define ENDF_GET_ROCKET 0x20
#define ENDF_GET_GATLING 0x40
#define ENDF_NEW_WEAPON 0x80

#define ENDF_UNLOCK_HUNK 0x100
#define ENDF_UNLOCK_TOFU 0x200
#define ENDF_NO_SPECIAL_KEY 0x400

#define ENDF_BG_ON 0x800
#define ENDF_ENT_SHOW 0x1000
#define ENDF_ENT_CLEAR 0x2000

extern ROOM_WORK Ending_room;
extern B6_WORK Ending_work;
extern uchar Ending_result_str[12];
extern ulong Staff_roll_no;
extern ulong pStaff_roll;

void Ending(void);
void Ending_result_disp(void);
void Ending_result_set(void);
void Ending_clear_data_set(void);
void Staff_roll_text_line(ushort **ppDst, uchar **ppSrc);
void Staff_roll_rgb_line(ushort **pDst, uchar **pSrc);
void Staff_roll_blank_line(ushort **pDst);
long Staff_roll_load(ulong Ofs);
void Staff_roll_stop_ck(ulong Key);

#endif
