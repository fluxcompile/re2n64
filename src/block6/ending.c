#include "common/common.h"
#include "block6/ending.h"

void (*Ending_main_tbl[4])(void) = {
  Ending_fade_in, Ending_main,
  Ending_fade_out, Ending_exit,
};

B6_PIECE Ending_font_tbl[57] = {
  {0x000E, 0x01C0, 0x00, 0x00, 0x0D, 0x0E, 0x0D, 0x0E}, {0x000E, 0x01C0, 0x0F, 0x00, 0x0D, 0x0E, 0x0D, 0x0E},
  {0x000E, 0x01C0, 0x1D, 0x00, 0x0D, 0x0E, 0x0D, 0x0E}, {0x000E, 0x01C0, 0x2B, 0x00, 0x0D, 0x0E, 0x0D, 0x0E},
  {0x000E, 0x01C0, 0x3A, 0x00, 0x0B, 0x0E, 0x0B, 0x0E}, {0x000E, 0x01C0, 0x47, 0x00, 0x0B, 0x0E, 0x0B, 0x0E},
  {0x000E, 0x01C0, 0x54, 0x00, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x71, 0x20, 0x0C, 0x0E, 0x0C, 0x0E},
  {0x000E, 0x01C0, 0x66, 0x00, 0x06, 0x0E, 0x06, 0x0E}, {0x000E, 0x01C0, 0x70, 0x00, 0x0D, 0x0E, 0x0D, 0x0E},
  {0x000E, 0x01C0, 0x7F, 0x00, 0x0B, 0x0E, 0x0B, 0x0E}, {0x000E, 0x01C0, 0x8C, 0x00, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x9A, 0x00, 0x0D, 0x0E, 0x0D, 0x0E}, {0x000E, 0x01C0, 0xA8, 0x00, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0xB7, 0x00, 0x0B, 0x0E, 0x0B, 0x0E}, {0x000E, 0x01C0, 0xC5, 0x00, 0x0D, 0x0E, 0x0D, 0x0E},
  {0x000E, 0x01C0, 0xD4, 0x00, 0x0A, 0x0E, 0x0A, 0x0E}, {0x000E, 0x01C0, 0xE1, 0x00, 0x0C, 0x0E, 0x0C, 0x0E},
  {0x000E, 0x01C0, 0xEE, 0x00, 0x0D, 0x0E, 0x0D, 0x0E}, {0x000E, 0x01C0, 0x00, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x1C, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x2A, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x38, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x46, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x54, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x62, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x70, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x7E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0x8C, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0x9A, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0xA8, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0xB6, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E}, {0x000E, 0x01C0, 0xC4, 0x0E, 0x0A, 0x0E, 0x0A, 0x0E},
  {0x000E, 0x01C0, 0xD5, 0x0E, 0x08, 0x0E, 0x08, 0x0E}, {0x000E, 0x01C0, 0xE0, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E},
  {0x000E, 0x01C0, 0xF0, 0x0E, 0x0A, 0x0E, 0x0A, 0x0E}, {0x000E, 0x01C0, 0x98, 0x20, 0x0A, 0x0E, 0x0A, 0x0E},
  {0x000E, 0x01C0, 0x80, 0x20, 0x08, 0x0E, 0x08, 0x0E}, {0x000E, 0x01C0, 0x00, 0x20, 0x2A, 0x0E, 0x2A, 0x0E},
  {0x000E, 0x01C0, 0x38, 0x20, 0x2A, 0x0E, 0x2A, 0x0E}, {0x000E, 0x01C0, 0x00, 0x20, 0x38, 0x0E, 0x38, 0x0E},
  {0x000E, 0x01C0, 0x38, 0x20, 0x38, 0x0E, 0x38, 0x0E}, {0x000C, 0x0180, 0x00, 0x00, 0xFE, 0x30, 0xFE, 0x30},
  {0x000C, 0x0180, 0x00, 0x30, 0xFE, 0x20, 0xFE, 0x20}, {0x000C, 0x0180, 0x00, 0x50, 0xFE, 0x20, 0xFE, 0x20},
  {0x000C, 0x0180, 0x00, 0x70, 0xFE, 0x20, 0xFE, 0x20}, {0x000A, 0x0140, 0x00, 0xA0, 0xFE, 0x20, 0xFE, 0x20},
  {0x000A, 0x0140, 0x00, 0xC0, 0xFE, 0x20, 0xFE, 0x20}, {0x000A, 0x0140, 0x00, 0xE0, 0xFE, 0x1F, 0xFE, 0x1F},
  {0x000A, 0x0100, 0x00, 0x00, 0xFE, 0x40, 0xFE, 0x40}, {0x000A, 0x0100, 0x00, 0x40, 0xFE, 0x20, 0xFE, 0x20},
  {0x000A, 0x0100, 0x00, 0x60, 0xFE, 0x20, 0xFE, 0x20}, {0x000A, 0x0100, 0x00, 0x80, 0xFE, 0x20, 0xFE, 0x20},
  {0x0008, 0x0000, 0x00, 0x00, 0x70, 0x48, 0x54, 0x36}, {0x0008, 0x0040, 0x00, 0x48, 0x70, 0x48, 0x54, 0x36},
  {0x0008, 0x0080, 0x00, 0x90, 0x70, 0x48, 0x54, 0x36},
};

B6_ENT Ending_ent[31] = {
  {0x00, 0x00, 0x0A, 0x10, 32, 90, 0x00000000},
  {0x00, 0x00, 0x0A, 0x11, 32, 97, 0x00000000},
  {0x00, 0x20, 0x0A, 0x12, 32, 180, 0x80808000},
  {0x00, 0x20, 0x0A, 0x13, 32, 180, 0x80808000},
  {0x00, 0x00, 0x0A, 0x07, 240, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x08, 240, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x09, 240, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x0A, 240, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x0B, 240, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x02, 210, 108, 0x00000000},
  {0x00, 0x00, 0x0A, 0x03, 201, 108, 0x00000000},
  {0x00, 0x00, 0x0A, 0x04, 210, 108, 0x00000000},
  {0x00, 0x00, 0x0A, 0x05, 201, 108, 0x00000000},
  {0x00, 0x00, 0x0A, 0x00, 60, 25, 0x00000000},
  {0x00, 0x00, 0x0A, 0x06, 30, 76, 0x00000000},
  {0x00, 0x00, 0x0A, 0x01, 30, 108, 0x00000000},
  {0x00, 0x00, 0x0A, 0x0C, 30, 140, 0x00000000},
  {0x00, 0x00, 0x0A, 0x0D, 30, 172, 0x00000000},
  {0x00, 0x10, 0x0A, 0x1B, 122, 80, 0x00000000},
  {0x00, 0x11, 0x0A, 0x1C, 122, 80, 0x00000000},
  {0x00, 0x12, 0x0A, 0x1D, 122, 80, 0x00000000},
  {0x00, 0x00, 0x0A, 0x15, 32, 150, 0x80808000},
  {0x00, 0x20, 0x0A, 0x16, 32, 150, 0x80808000},
  {0x00, 0x00, 0x0A, 0x0E, 92, 30, 0x80808000},
  {0x00, 0x00, 0x0A, 0x0F, 71, 200, 0x80808000},
  {0x00, 0x20, 0x0A, 0x14, 32, 180, 0x80808000},
  {0x00, 0x20, 0x0A, 0x14, 32, 180, 0x80808000},
  {0x00, 0x00, 0x0A, 0x17, 32, 70, 0x00000000},
  {0x00, 0x00, 0x0A, 0x18, 32, 100, 0x00000000},
  {0x00, 0x20, 0x0A, 0x19, 32, 180, 0x80808000},
  {0x00, 0x20, 0x0A, 0x1A, 32, 180, 0x80808000},
};

uchar Ending_str_tbl[168] = {
  0x02, 0x0D, 0x0C, 0x06, 0x0F, 0x00, 0x11, 0x12, 0x0A, 0x00, 0x11, 0x08, 0x0D, 0x0C, 0x10, 0x22,
  0x22, 0xFF, 0x02, 0x0A, 0x04, 0x00, 0x0F, 0x26, 0x06, 0x00, 0x0B, 0x04, 0xFF, 0x0A, 0x04, 0x0D,
  0x0C, 0x26, 0x00, 0xFF, 0x02, 0x0A, 0x00, 0x08, 0x0F, 0x04, 0x26, 0x00, 0xFF, 0x0A, 0x04, 0x0D,
  0x0C, 0x26, 0x01, 0xFF, 0x02, 0x0A, 0x00, 0x08, 0x0F, 0x04, 0x26, 0x01, 0xFF, 0x0F, 0x00, 0x0C,
  0x09, 0x08, 0x0C, 0x06, 0xFF, 0x00, 0xFF, 0x01, 0xFF, 0x02, 0xFF, 0x03, 0xFF, 0x04, 0xFF, 0x11,
  0x0D, 0x11, 0x00, 0x0A, 0x26, 0x11, 0x08, 0x0B, 0x04, 0xFF, 0x0C, 0x12, 0x0B, 0x01, 0x04, 0x0F,
  0x26, 0x0D, 0x05, 0x26, 0x10, 0x00, 0x13, 0x04, 0x10, 0xFF, 0x16, 0x0D, 0x12, 0x0F, 0x26, 0x0F,
  0x04, 0x14, 0x00, 0x0F, 0x03, 0xFF, 0x02, 0x07, 0x04, 0x02, 0x09, 0x26, 0x08, 0x11, 0x04, 0x0B,
  0x26, 0x01, 0x0D, 0x15, 0x22, 0x22, 0xFF, 0x2B, 0xFF, 0x2C, 0xFF, 0x2D, 0xFF, 0x2E, 0xFF, 0x2F,
  0xFF, 0x30, 0xFF, 0x31, 0xFF, 0x32, 0xFF, 0x33, 0xFF, 0x34, 0xFF, 0x35, 0xFF, 0x36, 0xFF, 0x37,
  0xFF, 0x38, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
};

TEX_HDR *Ending_tex_tbl[4] = {&Ending_tex0, &Ending_tex1, &Ending_tex2, &Ending_tex3};

ushort Ending_bg_tbl[6] = {0x14BE, 0x14BF, 0x14C0, 0x14C1, 0x14C2, 0x0000};

B6_FILE Staff_roll_tbl[9] = {
  {0x14C3, 0x73D, 0},
  {0x14C4, 0x3DF, 0},
  {0x0000, 0xC8, 2},
  {0x14C6, 0x70, 1},
  {0x0000, 0xC8, 2},
  {0x14C5, 0x27, 1},
  {0x0000, 0xC8, 2},
  {0x14C7, 0x4D, 1},
  {0x0000, 0x50, 2},
};

B6_PAIR Staff_roll_stop_tbl[3] = {{0xC94, 0x140}, {0xDA8, 0x140}, {0xEA7, 0x2D0}};

TEX_HDR Ending_tex0 = {0};
TEX_HDR Ending_tex1 = {0};
TEX_HDR Ending_tex2 = {0};
TEX_HDR Ending_tex3 = {0};
uchar Ending_rank_disp = 0;
uchar Ending_main_rtn = 0;
uchar Ending_bg_err_flg = 0;
uchar Ending_rtn = 0;
ushort Ending_rank = 0;
uchar Ending_time_pt = 0;
uchar Ending_save_pt = 0;
uchar Ending_cure_pt = 0;
uchar Ending_hour = 0;
uchar Ending_min = 0;
uchar Ending_sec = 0;
uchar Ending_save_cnt = 0;
ulong Ending_timer = 0;
ulong Ending_ent_mask = 0;
ulong Ending_rgb_add = 0;
ushort Ending_flg = 0;
ROOM_WORK Ending_room = {0};
B6_WORK Ending_work = {{0}};
uchar Ending_result_str[12] = {0};
ulong Staff_roll_no = 0;
ulong pStaff_roll = 0;

#define ROUND_F(x, frac)                  \
  {                                       \
    frac = Fabs_f(x);                     \
    frac -= (long)frac;                   \
    if (frac > 0.5) {                     \
      if (x > 0.0) {                      \
        x = x + (1.0 - frac);             \
      } else {                            \
        x = x - frac;                     \
      }                                   \
    } else {                              \
      if (x >= 0.0) {                     \
        x = x - frac;                     \
      } else {                            \
        x = x - (1.0 - frac);             \
      }                                   \
    }                                     \
  }

void Ending(void) {
  Ending_init();
  while (1) {
    (*Ending_main_tbl[Ending_main_rtn])();
    Ending_ent_disp();
    Task_sleep(1);
  }
}

void Ending_init(void) {
  VECTOR V;
  ulong Size;
  uchar *p;

  View_fit(0);
  Snd_bgm_vol_set(180, 24);
  Rumble_reset_flg = 1;
  G.Status_flg &= ~STAT_EVENT;
  Bg_set_mode(2, 1);
  Main.Bg_chg_flg = 0;
  Pad_rep_set(0xf01c, 0x803);
  SetGeomScreen(200);
  Main.Vloop = 0;
  Ending_bg_err_flg = 0;
  G.pFree_work = (uchar *)((ulong)(pRoom_buf + 0x10007) & ~7);
  G.pFree_work = (uchar *)(((ulong)Tex_load_buf(G.pFree_work, &Ending_tex0, 0x15be, 1) + 7) & ~7);
  G.pFree_work = (uchar *)(((ulong)Tex_load_buf(G.pFree_work, &Ending_tex1, 0x15bf, 1) + 7) & ~7);
  G.pFree_work = (uchar *)(((ulong)Tex_load_buf(G.pFree_work, &Ending_tex2, 0x15c0, 1) + 7) & ~7);
  G.pFree_work = (uchar *)(((ulong)Tex_load_buf(G.pFree_work, &Ending_tex3, 0x15c1, 1) + 7) & ~7);
  p = (uchar *)(((ulong)G.pFree_work + 7) & ~7);
  ((volatile GLOBAL *)&G)->pFree_work = p;
  G.Next_cut_no = 16;
  G.Ctpage = 8;
  Ending_tex3.pClut = Ending_tex0.pClut;
  Ending_tex2.pClut = Ending_tex0.pClut;
  Ending_tex1.pClut = Ending_tex0.pClut;
  Size = File_read(0x758, (ulong)p, 1, (ulong)"ROOM800_SND_LD");
  Ending_room.Reverb_lv = 0;
  G.pRoom = &Ending_room;
  Ending_room.pEdt0 = (ulong *)G.pFree_work;
  G.pFree_work += Size;
  Snd_sys_room_set();
  Ending_main_rtn = END_MAIN_RUN;
  if (G.Status_flg & STAT_SURVIVOR) {
    Ending_rtn = END_SURVIVOR_INIT;
  } else {
    Ending_rtn = END_MOVIE;
  }
  Ending_timer = 0;
  Ending_flg = ENDF_ENT_CLEAR;
  Ending_ent_mask = 0;
  Ending_work = *(B6_WORK *)G.Save_data_head;
  Ending_rank = 0;
  Ending_time_pt = 0;
  Ending_save_pt = 0;
  Ending_cure_pt = 0;
  Ending_result_set();
}

void Ending_exit(void) {
  long i;

  for (i = 60; i != 0;) {
    i--;
    Bg_set_mode(2, 1);
    Task_sleep(1);
  }
  Game_state_clr();
  Bg_set_mode(2, 1);
  Task_lchain(LD_TASK_TITLE);
}

void Ending_fade_in(void) {
  if (Ending_flg & ENDF_FADE_IN) {
    if (Fade_status(0)) {
      Ending_main_rtn = END_MAIN_RUN;
      Ending_flg ^= ENDF_FADE_IN;
    }
  } else {
    Fade_set(0x200, -0x100, 7, 1);
    Ending_main_rtn = END_MAIN_FADE_IN;
    Ending_flg |= ENDF_FADE_IN;
    if (Ending_flg & ENDF_BG_ON) {
      Bg_set_mode(0, 0);
      Ending_flg ^= ENDF_BG_ON;
    } else {
      Bg_set_mode(2, 1);
    }
    if (Ending_flg & ENDF_ENT_SHOW) {
      Ending_ent_set(Ending_ent_mask, B6_ENTF_SHOW, 0);
      Ending_ent_mask = 0;
      Ending_flg ^= ENDF_ENT_SHOW;
    }
  }
}

void Ending_fade_out(void) {
  if (Ending_flg & ENDF_FADE_OUT) {
    if (Main.Fade[0].Kido < 0 || Main.Fade[0].Kido == 0x7fff) {
      Ending_flg ^= ENDF_FADE_OUT;
      if (Ending_flg & ENDF_FADE_EXIT) {
        Ending_flg ^= ENDF_FADE_EXIT;
        Ending_main_rtn = END_MAIN_EXIT;
      } else if (Ending_flg & ENDF_FADE_MAIN) {
        Ending_flg ^= ENDF_FADE_MAIN;
        Ending_main_rtn = END_MAIN_RUN;
      } else {
        Ending_main_rtn = END_MAIN_FADE_IN;
      }
      if (Ending_flg & ENDF_ENT_CLEAR) {
        Ending_flg ^= ENDF_ENT_CLEAR;
        Ending_ent_set(-1, 0, 1);
      }
      Bg_set_mode(2, 1);
    }
  } else {
    Fade_set(0x200, 0x100, 7, 1);
    Ending_main_rtn = END_MAIN_FADE_OUT;
    Ending_flg |= ENDF_FADE_OUT;
  }
}

void Ending_main(void) {
  ushort Tbl[2] = { 600, 1200 };
  ushort Bgm;

  switch (Ending_rtn) {
    case END_MOVIE:
      if (Fade_rtn) {
        break;
      }
      if (G.Status_flg & STAT_SCENARIO_B) {
        Init_movie_work(14);
      }
      Bgm = 0x26ff;
      pRoom_bgm = (uchar *)&Bgm;
      Seq_ctr[0].Stop = 0;
      Seq_ctr[0].L = 100;
      Seq_ctr[0].R = 100;
      Snd_room_bgm_start();
      Snd_bgm_ctr(0x1000000);
      Ending_rtn = END_STAFF_ROLL;
      Ending_timer = 0;
      break;
    case END_STAFF_ROLL:
      if (Ending_timer == 300) {
        Staff_roll();
        Ending_rtn = END_MOVIE_WAIT;
        Ending_timer = 0;
      }
      break;
    case END_IDLE:
      break;
    case END_MOVIE_WAIT:
      if (G.System_flg & SYS_MOVIE) {
        break;
      }
      if (!(G.Status_flg & STAT_SCENARIO_B)) {
        Ending_flg |= ENDF_BG_ON;
        Snd_bgm_vol_set(180, 24);
      }
      Ending_rtn = END_RESULT_INIT;
      Ending_timer = 0;
      break;
    case END_RESULT_INIT:
      if (Fade_rtn) {
        break;
      }
      if (!(G.Status_flg & STAT_SCENARIO_B)) {
        Bgm = 0xffff;
        pRoom_bgm = (uchar *)&Bgm;
        Seq_ctr[0].Stop = 0;
        Seq_ctr[0].L = 100;
        Seq_ctr[0].R = 100;
        Snd_room_bgm_start();
      }
      if (G.Status_flg & STAT_CLAIRE) {
        Ending_bg_set(1);
      } else {
        Ending_bg_set(0);
      }
      Ending_fade_adjust(0, 0, 1, 0);
      Ending_flg |= ENDF_BG_ON;
      Ending_fade_in();
      Bgm = 0x26ff;
      pRoom_bgm = (uchar *)&Bgm;
      Seq_ctr[0].Stop = 0;
      Seq_ctr[0].L = 100;
      Seq_ctr[0].R = 100;
      Snd_room_bgm_start();
      Snd_bgm_ctr(0x1000000);
      Ending_rtn = END_RESULT;
      Ending_timer = 0;
      Ending_rank_disp = 0;
      break;
    case END_RESULT:
      if (G.Padd1 & PAD_PSX_START) {
        if (Ending_timer < 300) {
          if (!Ending_rank_disp) {
            Ending_timer = 480;
          }
        } else {
          if (!Ending_rank_disp) {
            Ending_timer = 480;
          }
          if (Ending_rank_disp == 1) {
            Ending_timer = 1201;
          }
        }
      }
      if (Ending_timer == 480 && !Ending_rank_disp) {
        Ending_ent[Ending_rank + END_ENT_RANK].Flg = (B6_ENTF_SHOW | B6_ENTF_FADE_IN);
        if (G.Status_flg & STAT_SCENARIO_B) {
          if (G.Status_flg & STAT_CLAIRE) {
            Ending_ent[END_ENT_CLAIRE_B].Flg = (B6_ENTF_SHOW | B6_ENTF_FADE_IN);
          } else {
            Ending_ent[END_ENT_LEON_B].Flg = (B6_ENTF_SHOW | B6_ENTF_FADE_IN);
          }
        } else {
          if (G.Status_flg & STAT_CLAIRE) {
            Ending_ent[END_ENT_CLAIRE_A].Flg = (B6_ENTF_SHOW | B6_ENTF_FADE_IN);
          } else {
            Ending_ent[END_ENT_LEON_A].Flg = (B6_ENTF_SHOW | B6_ENTF_FADE_IN);
          }
        }
        Ending_ent_set(END_MASK_RESULT, (B6_ENTF_SHOW | B6_ENTF_FADE_IN), 0);
        Ending_rgb_add = 0x10101000;
        Ending_rank_disp = 1;
        Ending_timer = 0;
      }
      if (Ending_timer > 1200) {
        if (Ending_flg & ENDF_NEW_WEAPON) {
          Ending_flg |= (ENDF_ENT_SHOW | ENDF_ENT_CLEAR);
          Ending_ent_mask = END_MASK_REWARD;
          Ending_rtn = END_REWARD;
        } else {
          Snd_bgm_vol_set(180, 24);
          Ending_rtn = END_SAVE;
          Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        }
        Ending_fade_out();
        Ending_timer = 0;
      }
      break;
    case END_REWARD:
      if (Ending_timer > 300 && (G.Padd1 & PAD_PSX_START)) {
        Ending_timer = 901;
      }
      if (Ending_timer > 900) {
        Snd_bgm_vol_set(180, 24);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
        Ending_rtn = END_SAVE;
        Ending_timer = 0;
      }
      break;
    case END_SAVE:
      if (Fade_rtn) {
        break;
      }
      if (G.Status_flg & STAT_SCENARIO_B) {
        G.Status_flg &= ~STAT_SCENARIO_B;
        Sram_word_set(pZbuf, Sram_word_get(pZbuf) | SRAM_FLG_B_CLEAR);
      } else {
        G.Status_flg |= STAT_SCENARIO_B;
      }
      if (G.Status_flg & STAT_CLAIRE) {
        G.Status_flg &= ~STAT_CLAIRE;
      } else {
        G.Status_flg |= STAT_CLAIRE;
      }
      Ending_clear_data_set();
      G.System_flg &= ~SYS_SAVE;
      Task_lexecute(1, LD_TASK_MEM_CARD);
      Task_sleep(1);
      if (G.Status_flg & STAT_SCENARIO_B) {
        G.Status_flg &= ~STAT_SCENARIO_B;
      } else {
        G.Status_flg |= STAT_SCENARIO_B;
      }
      if (G.Status_flg & STAT_CLAIRE) {
        G.Status_flg &= ~STAT_CLAIRE;
      } else {
        G.Status_flg |= STAT_CLAIRE;
      }
      if (!(G.Status_flg & STAT_SCENARIO_B)) {
        Ending_exit();
        break;
      }
      Bgm = 0xffff;
      pRoom_bgm = (uchar *)&Bgm;
      Seq_ctr[0].Stop = 0;
      Seq_ctr[0].L = 100;
      Seq_ctr[0].R = 100;
      Snd_room_bgm_start();
      Bgm = 0xff33;
      pRoom_bgm = (uchar *)&Bgm;
      Seq_ctr[1].Stop = 0;
      Seq_ctr[1].L = 100;
      Seq_ctr[1].R = 100;
      Seq_ctr[2].Stop = 0;
      Seq_ctr[2].L = 100;
      Seq_ctr[2].R = 100;
      Snd_room_bgm_start();
      Snd_room_bgm_start2();
      Ending_rtn = END_HUNK_INIT;
      Ending_timer = 0;
      break;
    case END_HUNK_INIT:
      if (Ending_flg & ENDF_UNLOCK_HUNK) {
        Ending_bg_set(2);
        Ending_fade_adjust(0, 0, 1, 0);
        Ending_flg |= ENDF_BG_ON;
        Ending_fade_in();
        Snd_bgm_ctr(0x11000000);
        Ending_rtn = END_HUNK;
      } else {
        Ending_rtn = END_TOFU_INIT;
      }
      Ending_timer = 0;
      Ending_rank_disp = 1;
      break;
    case END_HUNK:
      if (G.Padd1 & PAD_PSX_START) {
        if (Ending_timer > 180 && Ending_rank_disp == 1) {
          Ending_timer = 341;
        }
      }
      if (Ending_timer == 40 && !Ending_rank_disp) {
        Ending_ent_set(0x2000000, B6_ENTF_SHOW, 0);
        Ending_rank_disp = 1;
      }
      if (Ending_timer > 340) {
        Ending_ent_set(0x2000000, 0, 0);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
        Ending_rtn = END_HUNK_SAVE;
        Ending_timer = 0;
      }
      break;
    case END_HUNK_SAVE:
      if (Ending_timer == 60) {
        *(B6_WORK *)G.Save_data_head = Ending_work;
        G.System_flg |= SYS_SURVIVOR;
        Ending_clear_data_set();
        G.System_flg &= ~SYS_SAVE;
        Task_lexecute(1, LD_TASK_MEM_CARD);
        Task_sleep(1);
        Ending_rtn = END_TOFU_INIT;
        Ending_timer = 0;
        G.System_flg &= ~SYS_SURVIVOR;
      }
      break;
    case END_TOFU_INIT:
      if (Ending_flg & ENDF_UNLOCK_TOFU) {
        Ending_bg_set(4);
        Ending_fade_adjust(0, 0, 1, 0);
        Ending_flg |= ENDF_BG_ON;
        Ending_fade_in();
        Snd_bgm_ctr(0x11000000);
        Ending_rtn = END_TOFU;
      } else {
        Ending_rtn = END_KEY_INIT;
      }
      Ending_timer = 0;
      Ending_rank_disp = 1;
      break;
    case END_TOFU:
      if (G.Padd1 & PAD_PSX_START) {
        if (Ending_timer > 180 && Ending_rank_disp == 1) {
          Ending_timer = 341;
        }
      }
      if (Ending_timer == 40 && !Ending_rank_disp) {
        Ending_ent_set(0x4000000, B6_ENTF_SHOW, 0);
        Ending_rank_disp = 1;
        Ending_timer = 0;
      }
      if (Ending_timer > 340) {
        Ending_ent_set(0x4000000, 0, 0);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
        Ending_rtn = END_TOFU_SAVE;
        Ending_timer = 0;
      }
      break;
    case END_TOFU_SAVE:
      if (Ending_timer == 60) {
        *(B6_WORK *)G.Save_data_head = Ending_work;
        G.System_flg |= (SYS_SURVIVOR | SYS_TOFU);
        Ending_clear_data_set();
        G.System_flg &= ~SYS_SAVE;
        Task_lexecute(1, LD_TASK_MEM_CARD);
        Task_sleep(1);
        Ending_rtn = END_KEY_INIT;
        Ending_timer = 0;
        G.System_flg &= ~SYS_SURVIVOR;
        G.System_flg &= ~SYS_TOFU;
      }
      break;
    case END_KEY_INIT:
      if (Ending_flg & ENDF_NO_SPECIAL_KEY) {
        Ending_bg_set(3);
        Ending_fade_adjust(0, 0, 1, 0);
        Ending_flg |= ENDF_BG_ON;
        Ending_fade_in();
        Snd_bgm_ctr(0x21000000);
        Ending_rtn = END_KEY;
        Ending_timer = 0;
        Ending_rank_disp = 1;
      } else {
        Ending_exit();
      }
      break;
    case END_KEY:
      if (Ending_timer == 40 && !Ending_rank_disp) {
        Ending_ent_set(0x8000000, (B6_ENTF_SHOW | B6_ENTF_FADE_IN), 0);
      }
      if (Ending_timer == 60) {
        Ending_ent_set(0x20000000, B6_ENTF_SHOW, 0);
      }
      if (Ending_timer == 240) {
        Ending_ent_set(0x28000000, 0, 0);
        Ending_ent_set(0x10000000, (B6_ENTF_SHOW | B6_ENTF_FADE_IN), 0);
      }
      if (Ending_timer == 260) {
        Ending_ent_set(0x40000000, B6_ENTF_SHOW, 0);
      }
      if (Ending_timer > 440) {
        Ending_ent_set(0x40000000, 0, 0);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
        Ending_rtn = END_KEY_EXIT;
        Ending_timer = 0;
      }
      break;
    case END_KEY_EXIT:
      if (Ending_timer == 30) {
        Ending_ent_set(0x50000000, 0, 0);
        Ending_exit();
      }
      break;
    case END_SURVIVOR_INIT:
      if (Fade_rtn) {
        break;
      }
      Bgm = 0x30ff;
      pRoom_bgm = (uchar *)&Bgm;
      Seq_ctr[0].Stop = 0;
      Seq_ctr[0].L = 100;
      Seq_ctr[0].R = 100;
      Snd_room_bgm_start();
      Snd_bgm_ctr(0x1000000);
      Ending_fade_in();
      Ending_rgb_add = 0x10101000;
      Ending_rtn = END_SURVIVOR;
      Ending_timer = 0;
      break;
    case END_SURVIVOR:
      if (Ending_timer == 180) {
        Ending_ent_set(1, (B6_ENTF_SHOW | B6_ENTF_FADE_IN), 0);
      }
      if (Ending_timer == 200) {
        Ending_ent_set(4, B6_ENTF_SHOW, 0);
      }
      if (Ending_timer == 500) {
        Ending_ent_set(4, 0, 0);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
      }
      if (Ending_timer == 640) {
        Ending_ent_set(2, (B6_ENTF_SHOW | B6_ENTF_FADE_IN), 0);
      }
      if (Ending_timer == 660) {
        Ending_ent_set(8, B6_ENTF_SHOW, 0);
      }
      if (Ending_timer == 1060) {
        Ending_ent_set(8, 0, 0);
        Ending_flg |= (ENDF_FADE_MAIN | ENDF_ENT_CLEAR);
        Ending_fade_out();
        Snd_bgm_vol_set(180, 24);
      }
      if (Ending_timer == 1200) {
        Ending_exit();
      }
      break;
  }
  Ending_timer++;
}

void Ending_ent_disp(void) {
  GFX_FT4 Pr;
  GFX_FT4 *pPr;
  B6_ENT *pE;
  B6_PIECE *pPc;
  uchar *pStr;
  ulong Attr;
  ulong n;
  ushort u1;
  ushort v3;
  ulong x3;
  ulong y3;
  ulong Ox;
  ulong Oy;
  ulong X;
  ulong Y;
  long i;
  ushort Tp;

  pPr = &Pr;
  pPr->z = 0;
  pE = Ending_ent;
  i = 31;
  Tp = 0x80;
  do {
    i--;
    if (pE->Attr & B6_ENTA_OFF) {
      pE->Flg = 0;
    }
    if (pE->Flg & B6_ENTF_SHOW) {
      pStr = Ending_str_tbl;
      for (n = 0; pE->Str_no != n; pStr++) {
        if (*pStr == 0xff) {
          n++;
        }
      }
      Attr = 0x2c;
      if (pE->Flg & B6_ENTF_FADE_OUT) {
        Attr = 0x2e;
        pE->Rgb -= Ending_rgb_add;
        if (pE->Rgb > 0x80807fff) {
          pE->Flg = 0;
          pE->Rgb = 0;
        }
      }
      if (pE->Flg & B6_ENTF_FADE_IN) {
        Attr = 0x2e;
        pE->Rgb += Ending_rgb_add;
        if (pE->Rgb > 0x80807fff) {
          pE->Flg &= ~B6_ENTF_FADE_IN;
          pE->Rgb = RGBC(0x80, 0x80, 0x80, 0);
          Attr = 0x2c;
        }
      }
      Attr += pE->Rgb;
      X = pE->X;
      Y = pE->Y;
      while (*pStr != 0xff) {
        Gfx_sprite_reset();
        pPc = &Ending_font_tbl[*pStr];
        Ox = pPc->Ox;
        x3 = X + Ox;
        Oy = pPc->Oy;
        y3 = Y + Oy;
        u1 = pPc->U + pPc->W;
        v3 = pPc->V + pPc->H;
        *(ulong *)pPr = Attr;
        if (pPr->b0 != 0) {
          pPr->b0 = (pPr->b0 - 1) << 1;
        }
        pPr->x0 = X;
        pPr->y0 = Y;
        pPr->u0 = pPc->U;
        pPr->v0 = pPc->V;
        pPr->clut = pPc->Clut << 3;
        pPr->x1 = x3;
        pPr->y1 = Y;
        pPr->u1 = u1;
        pPr->v1 = pPc->V;
        pPr->tpage = Tp + pPc->Tpage;
        pStr++;
        pPr->x2 = X;
        pPr->y2 = y3;
        pPr->u2 = pPc->U;
        pPr->v2 = v3;
        pPr->x3 = x3;
        pPr->y3 = y3;
        pPr->u3 = u1;
        pPr->v3 = v3;
        pPr->pTex = Ending_tex_tbl[(pPr->tpage - 0x88) >> 1];
        pPr->code = 4;
        G.pOt1 = Gfx_poly_ft4(G.pOt1, pPr, 0);
        X += pPc->Ox;
      }
    }
    pE++;
  } while (i);
  if (Ending_ent[END_ENT_TITLE].Flg & B6_ENTF_SHOW) {
    Ending_result_disp();
  }
}

void Ending_result_disp(void) {
  GFX_FT4 Pr;
  GFX_FT4 *pPr;
  B6_ENT *pE;
  B6_POS10 X = {{0xc3, 0xd1, 0xdf, 0xe9, 0xf7, 0x105, 0x10f, 0x11d, 0xe9, 0xf7}};
  B6_POS10 Y = {{0x8c, 0x8c, 0x8c, 0x8c, 0x8c, 0x8c, 0x8c, 0x8c, 0xac, 0xac}};
  B6_PIECE *pPc;
  ulong Attr;
  ulong i;
  ushort u1;
  ushort v3;
  ulong x3;
  ulong y3;
  ulong Ox;
  ulong Oy;

  pE = Ending_ent;
  Attr = pE[END_ENT_TITLE].Rgb;
  pPr = &Pr;
  if (pE[END_ENT_TITLE].Flg & (B6_ENTF_FADE_IN | B6_ENTF_FADE_OUT)) {
    Attr |= 0x2e;
  } else {
    Attr |= 0x2c;
  }
  i = 10;
  pPr->z = 0;
  do {
    i--;
    Gfx_sprite_reset();
    pPc = &Ending_font_tbl[Ending_result_str[i]];
    Ox = pPc->Ox;
    x3 = X.v[i] + Ox;
    Oy = pPc->Oy;
    y3 = Y.v[i] + Oy;
    u1 = pPc->U + pPc->W;
    v3 = pPc->V + pPc->H;
    *(ulong *)pPr = Attr;
    if (pPr->b0 != 0) {
      pPr->b0 = (pPr->b0 - 1) << 1;
    }
    pPr->x0 = X.v[i];
    pPr->y0 = Y.v[i];
    pPr->u0 = pPc->U;
    pPr->v0 = pPc->V;
    pPr->clut = pPc->Clut << 3;
    pPr->x1 = x3;
    pPr->y1 = Y.v[i];
    pPr->u1 = u1;
    pPr->v1 = pPc->V;
    pPr->tpage = pPc->Tpage + 0x80;
    pPr->x2 = X.v[i];
    pPr->y2 = y3;
    pPr->u2 = pPc->U;
    pPr->v2 = v3;
    pPr->x3 = x3;
    pPr->y3 = y3;
    pPr->u3 = u1;
    pPr->v3 = v3;
    pPr->pTex = Ending_tex_tbl[(pPr->tpage - 0x88) >> 1];
    pPr->code = 4;
    G.pOt1 = Gfx_poly_ft4(G.pOt1, pPr, 0);
  } while (i);
}

void Ending_ent_set(ulong Mask, uchar Val, uchar Clr) {
  B6_ENT *p = Ending_ent;
  ulong i;

  for (i = 0; i < 31; i++, p++) {
    if ((Mask >> i) & 1) {
      p->Flg = Val;
    } else if (Clr) {
      p->Flg = 0;
    }
    if (p->Attr & B6_ENTA_OFF) {
      p->Flg = 0;
    }
  }
}

void Ending_result_set(void) {
  ushort Tbl[5] = { 269, 199, 144, 99, 0 };

  ulong t, i, r;
  GLOBAL *pG = &G;

  t = pG->Game_play_time + VSync(-1) - pG->Game_time_offset;
  Ending_hour = t / 216000;
  if (Ending_hour) {
    if (Ending_hour >= 99) {
      Ending_result_str[0] = 0x20;
      Ending_result_str[1] = 0x20;
    } else {
      Ending_result_str[0] = Ending_hour / 10 + 0x17;
      Ending_result_str[1] = Ending_hour % 10 + 0x17;
    }
  } else {
    Ending_result_str[0] = 0x17;
    Ending_result_str[1] = 0x17;
  }
  Ending_result_str[2] = 0x24;
  Ending_result_str[5] = 0x24;
  r = t % 216000;
  Ending_min = r / 3600;
  r = t % 3600;
  Ending_sec = r / 60;
  Ending_result_str[3] = Ending_min / 10 + 0x17;
  Ending_save_cnt = Ending_work.Save_cnt;
  Ending_result_str[4] = Ending_min % 10 + 0x17;
  Ending_result_str[6] = Ending_sec / 10 + 0x17;
  Ending_result_str[7] = Ending_sec % 10 + 0x17;
  if (Ending_save_cnt >= 99) {
    Ending_result_str[8] = 0x20;
    Ending_result_str[9] = 0x20;
  } else {
    Ending_result_str[8] = Ending_save_cnt / 10 + 0x17;
    Ending_result_str[9] = Ending_save_cnt % 10 + 0x17;
  }
  i = 0;
  r = 540000;
  while (r < t) {
    i++;
    r += 216000;
    if (i >= 10) {
      i = 10;
      break;
    }
  }
  Ending_time_pt = 100 - i * 10;
  if (Ending_work.Save_cnt >= 20) {
    Ending_save_pt = 0;
  } else {
    Ending_save_pt = 100 - Ending_work.Save_cnt * 5;
  }
  if (Ending_work.Cure_cnt >= 6) {
    Ending_cure_pt = 0;
  } else {
    Ending_cure_pt = 100 - Ending_work.Cure_cnt * 15;
  }
  Ending_rank = Ending_time_pt + Ending_save_pt + Ending_cure_pt;
  if (G.Status_flg & STAT_MUGEN_USED) {
    if (Ending_rank >= 50) {
      Ending_rank -= 50;
    } else {
      Ending_rank = 0;
    }
  }
  i = 0;
  while (Ending_rank < Tbl[i]) {
    i++;
  }
  Ending_rank = i;
  if (!(G.Status_flg & STAT_ROOKIE)) {
    if (Ending_time_pt == 100 && Ending_rank < 2) {
      if (!Ending_item_search(ITEM_ROCKET_LAUNCHER)) {
        Ending_ent[END_ENT_ROCKET].Rgb = RGBC(0, 0x80, 0x80, 0x80);
        Ending_flg |= (ENDF_GET_ROCKET | ENDF_NEW_WEAPON);
      } else {
        Ending_ent[END_ENT_ROCKET].Rgb = 0;
        Ending_flg |= ENDF_GET_ROCKET;
      }
    } else if (Ending_item_search(ITEM_ROCKET_LAUNCHER)) {
      Ending_ent[END_ENT_ROCKET].Rgb = 0;
      Ending_flg |= ENDF_GET_ROCKET;
    }
    if (G.Status_flg & STAT_SCENARIO_B) {
      if (Ending_cure_pt == 100 && Ending_rank < 2) {
        if (!Ending_item_search(ITEM_SUB_MACHINE_GUN)) {
          Ending_ent[END_ENT_SMG].Rgb = RGBC(0, 0x80, 0x80, 0x80);
          Ending_flg |= (ENDF_GET_SMG | ENDF_NEW_WEAPON);
        } else {
          Ending_ent[END_ENT_SMG].Rgb = 0;
          Ending_flg |= ENDF_GET_SMG;
        }
      } else if (Ending_item_search(ITEM_SUB_MACHINE_GUN)) {
        Ending_ent[END_ENT_SMG].Rgb = 0;
        Ending_flg |= ENDF_GET_SMG;
      }
      if (Ending_save_pt == 100 && Ending_rank < 2) {
        if (!Ending_item_search(ITEM_GATLING_GUN)) {
          Ending_ent[END_ENT_GATLING].Rgb = RGBC(0, 0x80, 0x80, 0x80);
          Ending_flg |= (ENDF_GET_GATLING | ENDF_NEW_WEAPON);
        } else {
          Ending_ent[END_ENT_GATLING].Rgb = 0;
          Ending_flg |= ENDF_GET_GATLING;
        }
      } else if (Ending_item_search(ITEM_GATLING_GUN)) {
        Ending_ent[END_ENT_GATLING].Rgb = 0;
        Ending_flg |= ENDF_GET_GATLING;
      }
      if (Flg_ck(Ending_work.Zapping_flg, ZAP_HUNK)) {
        if (!Flg_ck(Ending_work.Zapping_flg, ZAP_TOFU) && Ending_work.Tail[0x1a] >= 2) {
          Flg_on(Ending_work.Zapping_flg, ZAP_TOFU);
          Ending_flg |= ENDF_UNLOCK_TOFU;
        }
      } else if (Ending_rank == 0) {
        Flg_on(Ending_work.Zapping_flg, ZAP_HUNK);
        Ending_flg |= ENDF_UNLOCK_HUNK;
      }
      if (!Flg_ck(Ending_work.Item_flg, IGET_SPECIAL_KEY) && Flg_ck(Ending_work.Zapping_flg, 0x12)) {
        Ending_flg |= ENDF_NO_SPECIAL_KEY;
      }
    } else {
      if (Ending_item_search(ITEM_SUB_MACHINE_GUN)) {
        Ending_ent[END_ENT_SMG].Rgb = 0;
        Ending_flg |= ENDF_GET_SMG;
      }
      if (Ending_item_search(ITEM_GATLING_GUN)) {
        Ending_ent[END_ENT_GATLING].Rgb = 0;
        Ending_flg |= ENDF_GET_GATLING;
      }
      if (!Flg_ck(Ending_work.Item_flg, IGET_SPECIAL_KEY)) {
        Flg_on(Ending_work.Zapping_flg, 0x12);
      }
    }
  }
}

ulong Ending_item_search(uchar Id) {
  ulong i;

  for (i = 11; i != 0;) {
    i--;
    if (Ending_work.A[i].Id == Id) {
      if ((Id != 0x11 && Id != 0xf) || Ending_work.A[i].Sub == 0xff) {
        return ++i;
      }
    }
  }
  for (i = 64; i != 0;) {
    i--;
    if (Ending_work.B[i].Id == Id) {
      if ((Id != 0x11 && Id != 0xf) || Ending_work.B[i].Sub == 0xff) {
        return ++i << 16;
      }
    }
  }
  return 0;
}

void Ending_clear_data_set(void) {
  uchar Area[5] = { 0x0f, 0x10, 0x0f, 0x10, 0x11 };

  float x, y, frac;
  uchar n, old;
  long i;
  GLOBAL *pG = &G;

  if (pG->System_flg & SYS_SURVIVOR) {
    pG->Dummy8[1] = SCENARIO_SURVIVOR;
  } else if (pG->Status_flg & STAT_SCENARIO_B) {
    pG->Dummy8[1] = SCENARIO_LEON_B;
    if (pG->Status_flg & STAT_CLAIRE) {
      pG->Dummy8[1] = SCENARIO_CLAIRE_B;
    }
  } else {
    pG->Dummy8[1] = SCENARIO_LEON_A;
    if (pG->Status_flg & STAT_CLAIRE) {
      pG->Dummy8[1] = SCENARIO_CLAIRE_A;
    }
  }
  if (pG->Option_flg & OPT_RANDOM_MASK) {
    Rand_seed = osGetCount();
    old = pG->Option_flg >> OPT_RANDOM_SHIFT;
    Rand_seed = Rand_seed * 1103515245 + 12345;
    x = (double)(((Rand_seed >> 16) & 0x7fff) % 32767) / 32767.0 * 14.0 + 1.0;
    ROUND_F(x, frac);
    n = (long)x;
    while (1) {
      if (old != n) {
        break;
      }
      Rand_seed = Rand_seed * 1103515245 + 12345;
      y = (double)(((Rand_seed >> 16) & 0x7fff) % 32767) / 32767.0 * 14.0 + 1.0;
      ROUND_F(y, frac);
      n = (long)y;
    }
    pG->Option_flg = (pG->Option_flg & (OPT_BLOOD_MASK | OPT_VIOLENCE_MASK)) | (n << OPT_RANDOM_SHIFT);
  }
  Init_tbl_load();
  if (G.System_flg & SYS_SURVIVOR) {
    pG->Stage_no = 2;
    pG->Room_no = 4;
    pG->Cut_no = 3;
    pG->Player.Pos_x = -0x1cff;
    pG->Player.Pos_y = 0;
    pG->Player.Pos_z = -0x5fac;
    pG->Player.Cdir_y = 0x800;
    if (G.System_flg & SYS_TOFU) {
      pG->Player.Id = 13;
      pG->Pl_id = 13;
      pG->Partner_life = pG->Player.Life = pG->Pl_life = pG->Player_life = 400;
    } else {
      pG->Player.Id = 12;
      pG->Pl_id = 12;
      pG->Partner_life = pG->Player.Life = pG->Pl_life = pG->Player_life = 200;
    }
  } else {
    if (G.Status_flg & STAT_SCENARIO_B) {
      pG->Room_no = 4;
      pG->Stage_no = 0;
      pG->Cut_no = 0;
      pG->Player.Pos_x = -0x4600;
      pG->Player.Pos_y = 0;
      pG->Player.Pos_z = -0x54da;
      pG->Player.Cdir_y = 400;
    } else {
      pG->Stage_no = 0;
      pG->Room_no = 0;
      pG->Cut_no = 0;
      pG->Player.Pos_x = 0x4972;
      pG->Player.Pos_y = 0;
      pG->Player.Pos_z = -0xc5c;
      pG->Player.Cdir_y = 0x800;
    }
    pG->Player.Id = 0;
    pG->Pl_id = 0;
    if (G.Status_flg & STAT_CLAIRE) {
      pG->Player.Id = 1;
      pG->Pl_id = 1;
    }
    pG->Partner_life = pG->Player.Life = pG->Pl_life = pG->Player_life = 200;
    pG->Partner_poison = 0;
  }
  File2_keep_flg = 1;
  Status_init();
  St_reset();
  File2_keep_flg = 0;
  pG->Game_play_time = 0;
  pG->Max_item_num = 8;
  pG->Stereo = pG->Sound_mode;
  pG->Save_area = Area[G.Dummy8[1]];
  pG->Vol_Se = Volume_Se;
  pG->Vol_Bgm = Volume_Bgm;
  pG->Key_idx = Main.Key_idx;
  pG->Pl_poison_down = 0;
  pG->Player.Poison_down = 0;
  pG->Pl_poison_timer = 0;
  pG->Player.Poison_timer = 0;
  pG->Dummy16 = Ending_work.Save_cnt;
  pG->Status_bak = pG->Status_flg & (STAT_CLAIRE | STAT_SCENARIO_B | STAT_ROOKIE);
  pG->Status_flg = pG->Status_bak;
  if (G.System_flg & SYS_SURVIVOR) {
    Flg_on(&pG->Status_flg, 6);
    Flg_on(&pG->Status_bak, 6);
  }
  if (G.System_flg & SYS_TOFU) {
    Flg_on(&pG->Status_flg, 6);
    Flg_on(&pG->Status_bak, 6);
  }
  pG->Cure_cnt = 0;
  pG->Save_cnt = 0xffff;
  if (!(G.System_flg & SYS_SURVIVOR)) {
    pG->Zonbi_cnt = Ending_work.Zonbi_cnt;
    if (G.Status_flg & STAT_SCENARIO_B) {
      pG->Front_play_time = 0;
      pG->Clear_cnt = Ending_work.Tail[0x1a];
      pG->Zapping_flg[0] = Ending_work.Zapping_flg[0];
      pG->Zapping_flg[1] = Ending_work.Zapping_flg[1];
    } else {
      pG->Front_play_time = 0;
      pG->Clear_cnt = Ending_work.Tail[0x1a] + 1;
      if (Flg_ck(Ending_work.Zapping_flg, ZAP_TOFU)) {
        Flg_on(pG->Zapping_flg, ZAP_TOFU);
      }
      if (Flg_ck(Ending_work.Zapping_flg, ZAP_HUNK)) {
        Flg_on(pG->Zapping_flg, ZAP_HUNK);
      }
    }
    i = 2;
    pG->Weapon_mugen = Ending_work.Weapon_mugen & 1;
    if (Ending_flg & ENDF_GET_SMG) {
      pG->Item_boxwork[i].Id = ITEM_SUB_MACHINE_GUN;
      pG->Item_boxwork[i].Num = 0xff;
      pG->Item_boxwork[i].Size = 1;
      i++;
    }
    if (Ending_flg & ENDF_GET_ROCKET) {
      pG->Item_boxwork[i].Id = ITEM_ROCKET_LAUNCHER;
      pG->Item_boxwork[i].Num = 0xff;
      pG->Item_boxwork[i].Size = 1;
      i++;
    }
    if (Ending_flg & ENDF_GET_GATLING) {
      Flg_on(&pG->Weapon_mugen, ITEM_GATLING_GUN);
      pG->Item_boxwork[i].Id = ITEM_GATLING_GUN;
      pG->Item_boxwork[i].Num = 1;
      pG->Item_boxwork[i].Size = 1;
    }
  }
}

void Init_tbl_load(void) {
  GLOBAL *pG = &G;
  uchar *pBuf;
  uchar Tmp[9];
  uchar Flg;
  long i;

  pG->pFree_work = pRoom_buf;
  pBuf = (uchar *)(((ulong)pRoom_buf + 7) & ~7);
  File_read(0x1f94, (ulong)pBuf, 0, (ulong)"Init tbl");
  Flg = pG->Option_flg;
  pBuf += pG->Dummy8[1] * sizeof(B6_SAVE);
  for (i = 0; i < 8; i++) {
    Tmp[i] = G.File2_tag[i];
  }
  Tmp[8] = G.File2_num;
  *(B6_SAVE *)&pG->Card_head = *(B6_SAVE *)pBuf;
  G.Option_flg = Flg;
  if (G.Status_flg & STAT_SCENARIO_B) {
    for (i = 0; i < 8; i++) {
      G.File2_tag[i] = Tmp[i];
    }
    G.File2_num = Tmp[8];
  } else {
    G.File2_num = 0xff;
  }
}

void Ending_bg_set(uchar No) {
  long Ret;

  Bg_request(Ending_bg_tbl[No]);
  if (Ret == -1) {
    Ending_bg_err_flg |= 1;
  }
}

void Ending_fade_adjust(long i, short Val, ulong a2, ulong a3) {
  FADE *p = &Main.Fade[i];

  p->Kido = Val;
}

void Staff_roll_text_line(ushort **ppDst, uchar **ppSrc) {
  ushort *pD;
  uchar *pS;
  ulong i;
  ulong j;

  pD = *ppDst;
  pS = *ppSrc;
  for (i = 0; i < 40; i++) {
    for (j = 0; j < 8; j++) {
      *pD++ = (pS[i] >> j) & 1 ? 0xffff : 1;
    }
  }
  pS += 40;
  *ppSrc = pS;
  *ppDst = pD;
}

void Staff_roll_rgb_line(ushort **pDst, uchar **pSrc) {
  ushort *d = *pDst;
  uchar *s = *pSrc;
  ulong i;

  for (i = 0; i < 320; i++) {
    *d++ = (s[2] >> 3 << 1) + (s[1] >> 3 << 6) + (s[0] >> 3 << 11) | 1;
    s += 3;
  }
  *pDst = d;
  *pSrc = s;
}

void Staff_roll_blank_line(ushort **pDst) {
  ushort *d = *pDst;
  ulong i;

  for (i = 0; i < 320; i++) {
    *d++ = 0;
  }
  *pDst = d;
}

long Staff_roll_load(ulong Ofs) {
  ulong Base = 0;
  ulong i;

  for (i = 0; i < 9; i++) {
    if (Ofs >= Base && Ofs < Base + Staff_roll_tbl[i].Size) {
      if (Staff_roll_no != i && Staff_roll_tbl[i].Type != 2) {
        pStaff_roll = Staff_roll_tbl[i].Type ? Cfb_draw + 0x17700 : Cfb_draw;
        File_read(Staff_roll_tbl[i].Id, pStaff_roll, 0, 0);
        Staff_roll_no = i;
      }
      return Staff_roll_tbl[i].Type;
    }
    Base += Staff_roll_tbl[i].Size;
  }
  return -1;
}

void Staff_roll_stop(ulong Cnt) {
  long Flg = !Fb_cur;

  while (--Cnt) {
    Fb_cur = Flg;
    Task_sleep(1);
  }
}

void Staff_roll_stop_ck(ulong Key) {
  B6_PAIR *p;
  ulong i;

  for (i = 0, p = Staff_roll_stop_tbl; i < 3; i++, p++) {
    if (Key == p->Key) {
      Staff_roll_stop(p->Cnt);
    }
  }
}

void Staff_roll(void) {
  ulong Total;
  ulong i;
  ulong j;
  ulong n;
  ushort *pSrc;
  ushort *pBuf;
  ushort *pDst;
  B6_Q *s;
  B6_Q *d;

  Staff_roll_no = -1;
  Total = 0;
  Bg_set_mode(1, 0);
  for (i = 0; i < 9; i++) {
    Total += Staff_roll_tbl[i].Size;
  }
  i = 0;
  while (1) {
    if (i >= Total) {
      break;
    }
    pSrc = !Fb_cur ? pFrame_buf : pFrame_buf2;
    pBuf = !Fb_cur ? pFrame_buf2 : pFrame_buf;
    s = (B6_Q *)(pSrc + Screen_w);
    d = (B6_Q *)pBuf;
    n = Screen_w * (Screen_h - 1);
    if (n >> 2) {
      j = 0;
      do {
        d[j] = s[j];
        d[j + 1] = s[j + 1];
        d[j + 2] = s[j + 2];
        d[j + 3] = s[j + 3];
        j += 4;
      } while (j < n >> 2);
    }
    pDst = pBuf + (Screen_w * Screen_h - Screen_w);
    switch ((ulong)Staff_roll_load(i)) {
      case 0:
        Staff_roll_text_line(&pDst, (uchar **)&pStaff_roll);
        break;
      case 1:
        Staff_roll_rgb_line(&pDst, (uchar **)&pStaff_roll);
        break;
      case 2:
        Staff_roll_blank_line(&pDst);
        break;
    }
    Task_sleep(1);
    Staff_roll_stop_ck(i);
    i++;
  }
  G.pOt0 = Gfx_fb_clear(G.pOt0);
  Task_sleep(1);
}
