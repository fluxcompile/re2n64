#ifndef BLOCK4_CONFIG_H
#define BLOCK4_CONFIG_H

#define CNF_MODE_OPT 0
#define CNF_MODE_CON 1
#define CNF_MODE_SND 2
#define CNF_MODE_CLR 3
#define CNF_MODE_RES 4

#define CNF_R_FADE_IN_WAIT 0
#define CNF_R_MAIN 1
#define CNF_R_FADE_OUT_SET 2
#define CNF_R_FADE_OUT_WAIT 3
#define CNF_R_EXIT 4
#define CNF_R_LRGB 5

#define CNF_OPT_BUTTON 0
#define CNF_OPT_SOUND 1
#define CNF_OPT_MONITOR 2
#define CNF_OPT_EXIT 3
#define CNF_OPT_BACK 4
#define CNF_CON_BACK 4
#define CNF_SND_STEREO 0
#define CNF_SND_BGM 1
#define CNF_SND_SE 2
#define CNF_SND_BACK 3
#define CNF_SND_MONAURAL 4
#define CNF_RES_NO 0
#define CNF_RES_YES 1

#define CNF_SPR_SHOW 0x1
#define CNF_SPR_ITEM 0x4
#define CNF_SPR_CURSOR 0x20
#define CNF_SPR_VALUE 0x40

#define CNF_ST_BG 0x1
#define CNF_ST_EXIT 0x4
#define CNF_ST_PAGE 0x8
#define CNF_ST_RESET 0x10
#include "block0/n64gfx.h"

unsigned long (*Gfx_sprite(unsigned long (*pDl)[2], void *pItem, ulong, ulong))[2];

void SsSeqSetVol(short Seq, short l, short r);
void Snd_master_vol_apply(ushort Save);
void Snd_set_mono(uchar Mono);
typedef struct {
  uchar r0, g0, b0, code;
  short x0, y0;
  uchar u0, v0;
  ushort clut;
  short x1, y1;
  uchar u1, v1;
  ushort tpage;
  short x2, y2;
  uchar u2, v2;
  ushort pad1;
  short x3, y3;
  uchar u3, v3;
  ushort pad2;
  void *pImg;
} CNF_FT4;

typedef struct {
  uchar Hot_x, Hot_y, W, H;
} CNF_CHAR;

typedef struct {
  short v[6];
} CNF_POS6;

void Gfx_sprite_reset(void);

void Config_padd_opt(void);
void Config_padd_con(void);
void Config_padd_snd(void);
void Config_padd_res(void);
void Config_lrgb(void);

extern unsigned char Cnf_status;

extern unsigned char Cnf_r_no;

extern unsigned char Cnf_debug;

extern unsigned char Cnf_mode_naw;

extern unsigned char Cnf_kido;

extern ulong B_rgb;

extern void (*Config_padd[])();

extern unsigned char Cnf_mode_next;

extern unsigned char Cnf_cur[5];

extern MODE Cnf_st[5];

extern CNF_SPR Cnf_work[87];

extern unsigned char Bak_cut;

extern LIGHT_CUT_DATA *pBak_light;

extern unsigned short Cnf_eclt[512];

void Config_main(void);

void Config_fade_in_wait(void);

void Config_fade_out_set(void);

void Config_fade_out_wait(void);

void Config_init(void);

void Config_exit(void);

void Config_padd_main(void);

void Config_padd_clr(void);

void Config_move(void);

void Config_key_hilite(void);

void Config_suuji(ulong id, ulong vol, ulong mode);

void Config_main_trans(void);

void Config_key_trans(void);

extern ulong Pad_menu_flg;
extern long Main_bg_cur_no;
extern long Bg_buf0_no;
extern long Bg_buf1_no;
extern SND_BGM Seq_ctr[3];
extern ulong pBg_buf0;

extern ulong Botan_offset[3];
extern CNF_CHAR Cnf_char[72];
extern uchar Mojiretu[240];
extern SPRT Cnf_key_sprt[4][7];
extern void (*Config_tblj[6])(void);
extern uchar Cnf_img[56];
extern uchar Cnf_key_img[28];
extern ulong Cnf_tex_end;
extern ulong Cnf_bak_view;
extern ulong Cnf_bak_bg_no;
extern uchar Cnf_bg_idx;
extern uchar Cnf_key_idx;
extern uchar D_8017E5C0;
extern uchar Cnf_vol_step;
extern uchar Cnf_out_wait;
extern uchar Cnf_vol_cnt;
extern uchar Cnf_bak_scrl_type;
extern CNF_FT4 *pOprim;
extern uchar Suuji[6];
extern uchar Cnf_Oprim[2][0xe10];

void Config(void);
void Config_suuji_trans(void);

#endif
