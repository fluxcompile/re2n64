#include "common/common.h"
#include "block4/config.h"

MODE Cnf_st[5] = {
  {0x00, 0x0C}, {0x0C, 0x1B}, {0x27, 0x10}, {0x37, 0x02}, {0x39, 0x06},
};

ulong Botan_offset[3] = {0xFFFC003F, 0xFFFC0FC0, 0xFFFFD000};

CNF_CHAR Cnf_char[72] = {
  {0, 0, 13, 14}, {15, 0, 13, 14}, {29, 0, 13, 14}, {43, 0, 13, 14},
  {58, 0, 11, 14}, {71, 0, 11, 14}, {84, 0, 14, 14}, {225, 14, 12, 14},
  {102, 0, 6, 14}, {112, 0, 13, 14}, {127, 0, 11, 14}, {140, 0, 14, 14},
  {154, 0, 13, 14}, {168, 0, 14, 14}, {183, 0, 11, 14}, {197, 0, 13, 14},
  {212, 0, 10, 14}, {225, 0, 12, 14}, {238, 0, 13, 14}, {0, 14, 14, 14},
  {14, 14, 14, 14}, {28, 14, 14, 14}, {42, 14, 14, 14}, {56, 14, 14, 14},
  {70, 14, 14, 14}, {84, 14, 14, 14}, {98, 14, 14, 14}, {112, 14, 14, 14},
  {126, 14, 14, 14}, {140, 14, 14, 14}, {154, 14, 14, 14}, {168, 14, 14, 14},
  {182, 14, 14, 14}, {198, 14, 8, 14}, {240, 14, 10, 14}, {32, 48, 14, 14},
  {240, 14, 10, 14}, {211, 15, 11, 14}, {164, 48, 90, 14}, {40, 32, 72, 16},
  {55, 48, 41, 16}, {112, 32, 72, 16}, {112, 48, 72, 16}, {0, 32, 14, 14},
  {14, 32, 14, 14}, {0, 48, 14, 14}, {14, 48, 14, 14}, {184, 32, 71, 16},
  {184, 48, 71, 16}, {148, 32, 2, 5}, {148, 32, 2, 1}, {148, 32, 2, 3},
  {28, 56, 64, 8}, {28, 56, 42, 8}, {28, 56, 20, 8}, {96, 48, 13, 14},
  {0, 64, 64, 48}, {0, 112, 64, 48}, {0, 160, 64, 48}, {64, 64, 64, 48},
  {64, 112, 64, 48}, {64, 160, 64, 48}, {128, 64, 64, 48}, {128, 112, 64, 48},
  {128, 160, 62, 46}, {0, 208, 62, 46}, {192, 112, 62, 46}, {64, 208, 62, 46},
  {192, 160, 62, 46}, {128, 208, 62, 46}, {192, 64, 62, 46}, {192, 208, 62, 46},
};

CNF_SPR Cnf_work[87] = {
  {39, 0x00, 0x0A, 0x11, 37, 80}, {5, 0x00, 0x0A, 0x12, 37, 100},
  {5, 0x00, 0x0A, 0x13, 37, 120}, {5, 0x00, 0x0A, 0x14, 37, 140},
  {5, 0x00, 0x0A, 0x15, 37, 167}, {64, 0x00, 0x0A, 0x1A, 206, 80},
  {64, 0x00, 0x0A, 0x1B, 206, 80}, {64, 0x00, 0x0A, 0x1C, 206, 80},
  {64, 0x00, 0x0A, 0x1D, 206, 80}, {64, 0x00, 0x0A, 0x16, 210, 100},
  {64, 0x00, 0x0A, 0x17, 176, 100}, {1, 0x00, 0x0A, 0x10, 125, 51},
  {64, 0x01, 0x0A, 0x1A, 195, 20}, {64, 0x01, 0x0A, 0x1B, 195, 20},
  {64, 0x01, 0x0A, 0x1C, 195, 20}, {64, 0x01, 0x0A, 0x1D, 195, 20},
  {5, 0x01, 0x0A, 0x15, 209, 37}, {0, 0x01, 0x0A, 0x29, 181, 20},
  {1, 0x01, 0x0B, 0x2A, 181, 20}, {0, 0x01, 0x0A, 0x2B, 270, 20},
  {1, 0x01, 0x0B, 0x2C, 270, 20}, {0, 0x01, 0x0A, 0x30, 123, 91},
  {0, 0x01, 0x0A, 0x2E, 31, 89}, {0, 0x01, 0x0A, 0x28, 239, 137},
  {0, 0x01, 0x0A, 0x27, 202, 157}, {0, 0x01, 0x0A, 0x25, 202, 117},
  {0, 0x01, 0x0A, 0x26, 181, 137}, {0, 0x01, 0x0A, 0x30, 123, 91},
  {0, 0x01, 0x0A, 0x2E, 31, 89}, {0, 0x01, 0x0A, 0x28, 239, 137},
  {0, 0x01, 0x0A, 0x27, 202, 157}, {0, 0x01, 0x0A, 0x25, 202, 117},
  {0, 0x01, 0x0A, 0x2D, 164, 137}, {0, 0x01, 0x0A, 0x2F, 136, 91},
  {0, 0x01, 0x0A, 0x31, 50, 91}, {0, 0x01, 0x0A, 0x28, 239, 137},
  {0, 0x01, 0x0A, 0x27, 202, 157}, {0, 0x01, 0x0A, 0x25, 202, 117},
  {0, 0x01, 0x0A, 0x26, 181, 137}, {5, 0x02, 0x0A, 0x16, 37, 83},
  {5, 0x02, 0x0A, 0x18, 37, 108}, {5, 0x02, 0x0A, 0x19, 37, 131},
  {5, 0x02, 0x0A, 0x15, 37, 167}, {5, 0x02, 0x0A, 0x17, 176, 83},
  {0, 0x02, 0x0A, 0x1F, 209, 108}, {0, 0x02, 0x0A, 0x1F, 209, 131},
  {0, 0x02, 0x0A, 0x29, 192, 108}, {1, 0x02, 0x0B, 0x2A, 192, 108},
  {0, 0x02, 0x0A, 0x2B, 248, 108}, {1, 0x02, 0x0B, 0x2C, 248, 108},
  {0, 0x02, 0x0A, 0x29, 192, 131}, {1, 0x02, 0x0B, 0x2A, 192, 131},
  {0, 0x02, 0x0A, 0x2B, 248, 131}, {1, 0x02, 0x0B, 0x2C, 248, 131},
  {1, 0x02, 0x0A, 0x12, 128, 51}, {5, 0x03, 0x0A, 0x15, 250, 202},
  {1, 0x03, 0x0A, 0x13, 75, 38}, {5, 0x04, 0x0A, 0x23, 180, 122},
  {5, 0x04, 0x0A, 0x21, 111, 122}, {1, 0x04, 0x0A, 0x37, 79, 94},
  {1, 0x04, 0x0A, 0x37, 79, 94}, {1, 0x04, 0x0A, 0x22, 154, 122},
  {1, 0x04, 0x0A, 0x22, 154, 122}, {1, 0x05, 0x14, 0x00, 32, 72},
  {1, 0x05, 0x14, 0x01, 32, 120}, {1, 0x05, 0x14, 0x02, 96, 72},
  {1, 0x05, 0x14, 0x03, 96, 120}, {1, 0x05, 0x14, 0x04, 160, 72},
  {1, 0x05, 0x14, 0x05, 160, 120}, {1, 0x05, 0x14, 0x06, 224, 72},
  {1, 0x05, 0x14, 0x07, 224, 120}, {1, 0x06, 0x14, 0x08, -120, 0},
  {1, 0x06, 0x14, 0x09, -60, 0}, {1, 0x06, 0x14, 0x0A, 0, 0},
  {1, 0x06, 0x14, 0x0B, 60, 0}, {1, 0x06, 0x14, 0x08, 120, 0},
  {1, 0x06, 0x14, 0x09, 180, 0}, {1, 0x06, 0x14, 0x0A, 240, 0},
  {1, 0x06, 0x14, 0x0B, 300, 0}, {1, 0x07, 0x14, 0x0C, -120, 191},
  {1, 0x07, 0x14, 0x0D, -60, 191}, {1, 0x07, 0x14, 0x0E, 0, 191},
  {1, 0x07, 0x14, 0x0F, 60, 191}, {1, 0x07, 0x14, 0x0C, 120, 191},
  {1, 0x07, 0x14, 0x0D, 180, 191}, {1, 0x07, 0x14, 0x0E, 240, 191},
  {1, 0x07, 0x14, 0x0F, 300, 191},
};

uchar Mojiretu[240] = {
  0x38, 0xFF, 0x39, 0xFF, 0x3A, 0xFF, 0x3B, 0xFF, 0x3C, 0xFF, 0x3D, 0xFF, 0x3E, 0xFF, 0x3F, 0xFF,
  0x40, 0xFF, 0x41, 0xFF, 0x42, 0xFF, 0x43, 0xFF, 0x44, 0xFF, 0x45, 0xFF, 0x46, 0xFF, 0x47, 0xFF,
  0x0D, 0x0E, 0x11, 0x08, 0x0D, 0x0C, 0xFF, 0x01, 0x12, 0x11, 0x11, 0x0D, 0x0C, 0x37, 0x02, 0x0D,
  0x0C, 0x05, 0x08, 0x06, 0x21, 0xFF, 0x10, 0x0D, 0x12, 0x0C, 0x03, 0xFF, 0x0B, 0x0D, 0x0C, 0x08,
  0x11, 0x0D, 0x0F, 0x37, 0x00, 0x03, 0x22, 0x12, 0x10, 0x11, 0xFF, 0x04, 0x15, 0x08, 0x11, 0x37,
  0x06, 0x00, 0x0B, 0x04, 0xFF, 0x01, 0x00, 0x02, 0x09, 0xFF, 0x10, 0x11, 0x04, 0x0F, 0x04, 0x0D,
  0xFF, 0x0B, 0x0D, 0x0C, 0x00, 0x12, 0x0F, 0x00, 0x0A, 0xFF, 0x01, 0x06, 0x0B, 0x37, 0x13, 0x0D,
  0x0A, 0x21, 0xFF, 0x10, 0x04, 0x37, 0x13, 0x0D, 0x0A, 0x21, 0xFF, 0x11, 0x16, 0x0E, 0x04, 0x37,
  0x00, 0xFF, 0x11, 0x16, 0x0E, 0x04, 0x37, 0x01, 0xFF, 0x11, 0x16, 0x0E, 0x04, 0x37, 0x02, 0xFF,
  0x11, 0x16, 0x0E, 0x04, 0x37, 0x03, 0xFF, 0x0D, 0x09, 0xFF, 0x0D, 0x05, 0x05, 0xFF, 0x02, 0x00,
  0x0C, 0x02, 0x04, 0x0A, 0xFF, 0x16, 0x04, 0x10, 0xFF, 0x23, 0xFF, 0x0C, 0x0D, 0xFF, 0x06, 0xFF,
  0x27, 0xFF, 0x28, 0xFF, 0x29, 0xFF, 0x2A, 0xFF, 0x2B, 0xFF, 0x2C, 0xFF, 0x2D, 0xFF, 0x2E, 0xFF,
  0x2F, 0xFF, 0x30, 0xFF, 0x00, 0x12, 0x11, 0x0D, 0xFF, 0x0B, 0x00, 0x0C, 0x12, 0x00, 0x0A, 0xFF,
  0x00, 0x08, 0x0B, 0xFF, 0x34, 0xFF, 0x35, 0xFF, 0x36, 0xFF, 0x26, 0xFF, 0x07, 0xFF, 0x04, 0x15,
  0x08, 0x11, 0x37, 0x11, 0x07, 0x04, 0x37, 0x06, 0x00, 0x0B, 0x04, 0x25, 0xFF, 0x00, 0x00, 0x00,
};

SPRT Cnf_key_sprt[4][7] = {
  {
    {0xFF, 0xFF, 0xFF, 0x00, 231, 14, 0x02, 0x27, 0x0020, Cnf_key_img, 43, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 157, 57, 0x02, 0x10, 0x0000, Cnf_key_img, 18, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 161, 45, 0x02, 0xAB, 0x0000, Cnf_key_img, 53, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 216, 126, 0x02, 0x97, 0x0000, Cnf_key_img, 58, 18},
    {0xFF, 0xFF, 0xFF, 0x00, 241, 25, 0x02, 0x1B, 0x0000, Cnf_key_img, 25, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 217, 15, 0x02, 0x59, 0x0000, Cnf_key_img, 10, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 275, 15, 0x02, 0x6F, 0x0000, Cnf_key_img, 10, 11},
  },
  {
    {0xFF, 0xFF, 0xFF, 0x00, 231, 14, 0x02, 0x34, 0x0020, Cnf_key_img, 43, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 157, 57, 0x02, 0x10, 0x0000, Cnf_key_img, 18, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 161, 45, 0x02, 0xB7, 0x0000, Cnf_key_img, 32, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 216, 126, 0x02, 0x83, 0x0000, Cnf_key_img, 58, 18},
    {0xFF, 0xFF, 0xFF, 0x00, 241, 25, 0x02, 0x1B, 0x0000, Cnf_key_img, 25, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 217, 15, 0x02, 0x59, 0x0000, Cnf_key_img, 10, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 275, 15, 0x02, 0x6F, 0x0000, Cnf_key_img, 10, 11},
  },
  {
    {0xFF, 0xFF, 0xFF, 0x00, 231, 14, 0x02, 0x41, 0x0020, Cnf_key_img, 43, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 157, 57, 0x02, 0x04, 0x0000, Cnf_key_img, 18, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 161, 45, 0x02, 0xAB, 0x0000, Cnf_key_img, 53, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 216, 126, 0x02, 0x97, 0x0000, Cnf_key_img, 58, 18},
    {0xFF, 0xFF, 0xFF, 0x00, 241, 25, 0x02, 0x1B, 0x0000, Cnf_key_img, 25, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 217, 15, 0x02, 0x59, 0x0000, Cnf_key_img, 10, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 275, 15, 0x02, 0x6F, 0x0000, Cnf_key_img, 10, 11},
  },
  {
    {0xFF, 0xFF, 0xFF, 0x00, 231, 14, 0x02, 0x4D, 0x0020, Cnf_key_img, 43, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 157, 57, 0x02, 0x04, 0x0000, Cnf_key_img, 18, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 161, 45, 0x02, 0xB7, 0x0000, Cnf_key_img, 32, 9},
    {0xFF, 0xFF, 0xFF, 0x00, 216, 126, 0x02, 0x83, 0x0000, Cnf_key_img, 58, 18},
    {0xFF, 0xFF, 0xFF, 0x00, 241, 25, 0x02, 0x1B, 0x0000, Cnf_key_img, 25, 10},
    {0xFF, 0xFF, 0xFF, 0x00, 217, 15, 0x02, 0x59, 0x0000, Cnf_key_img, 10, 11},
    {0xFF, 0xFF, 0xFF, 0x00, 275, 15, 0x02, 0x6F, 0x0000, Cnf_key_img, 10, 11},
  },
};

void (*Config_tblj[6])(void) = {
  Config_fade_in_wait, Config_main, Config_fade_out_set,
  Config_fade_out_wait, Config_exit, Config_lrgb,
};

void (*Config_padd[5])() = {
  Config_padd_opt, Config_padd_con, Config_padd_snd,
  Config_padd_clr, Config_padd_res,
};

uchar Cnf_img[56] = {0};
uchar Cnf_key_img[28] = {0};
ulong Cnf_tex_end = 0;
ulong Cnf_bak_view = 0;
ulong Cnf_bak_bg_no = 0;
uchar Cnf_bg_idx = 0;
uchar Cnf_key_idx = 0;
unsigned char Cnf_debug = 0;
unsigned char Cnf_status = 0;
uchar D_8017E5C0 = 0;
uchar Cnf_vol_step = 0;
uchar Cnf_out_wait = 0;
uchar Cnf_vol_cnt = 0;
unsigned char Cnf_cur[5] = {0};
unsigned char Cnf_r_no = CNF_R_FADE_IN_WAIT;
unsigned char Cnf_kido = 0;
uchar Cnf_bak_scrl_type = 0;
unsigned char Cnf_mode_naw = 0;
unsigned char Cnf_mode_next = 0;
unsigned char Bak_cut = 0;
ulong B_rgb = 0;
LIGHT_CUT_DATA *pBak_light = 0;
CNF_FT4 *pOprim = 0;
uchar Suuji[6] = {0};
ushort Cnf_eclt[512] = {0};
uchar Cnf_Oprim[2][0xe10] = {0};

void Config_key_hilite(void) {
  Cnf_key_sprt[3][5].clut = 0;
  Cnf_key_sprt[2][5].clut = 0;
  Cnf_key_sprt[1][5].clut = 0;
  Cnf_key_sprt[0][5].clut = 0;
  Cnf_key_sprt[3][6].clut = 0;
  Cnf_key_sprt[2][6].clut = 0;
  Cnf_key_sprt[1][6].clut = 0;
  Cnf_key_sprt[0][6].clut = 0;
  if (Cnf_cur[Cnf_mode_naw] == CNF_CON_BACK) {
    Cnf_key_sprt[3][0].clut = 0;
    Cnf_key_sprt[2][0].clut = 0;
    Cnf_key_sprt[1][0].clut = 0;
    Cnf_key_sprt[0][0].clut = 0;
    Cnf_key_sprt[3][4].clut = 0x20;
    Cnf_key_sprt[2][4].clut = 0x20;
    Cnf_key_sprt[1][4].clut = 0x20;
    Cnf_key_sprt[0][4].clut = 0x20;
  } else {
    Cnf_key_sprt[3][0].clut = 0x20;
    Cnf_key_sprt[2][0].clut = 0x20;
    Cnf_key_sprt[1][0].clut = 0x20;
    Cnf_key_sprt[0][0].clut = 0x20;
    Cnf_key_sprt[3][4].clut = 0;
    Cnf_key_sprt[2][4].clut = 0;
    Cnf_key_sprt[1][4].clut = 0;
    Cnf_key_sprt[0][4].clut = 0;
  }
}

void Config(void) {
  Config_init();
  while (1) {
    pOprim = (CNF_FT4 *)Cnf_Oprim[G.Cbuf_id];
    (*Config_tblj[Cnf_r_no])();
    Config_move();
    if (Cnf_mode_naw != CNF_MODE_CON) {
      Config_main_trans();
    } else {
      Config_key_trans();
    }
    Task_sleep(1);
  }
}

void Config_main(void) {
  Config_padd_main();
}

void Config_fade_in_wait(void) {
  RECT Rect;

  if (Fade_status(0)) {
    Fade_set(0x200, 0, 7, 1);
    Cnf_status &= ~CNF_ST_PAGE;
    Cnf_r_no = CNF_R_MAIN;
    Sub_thread_mode_set(1);
  }
}

void Config_fade_out_set(void) {
  RECT Rect;

  Sub_thread_mode_set(0);
  if (Cnf_status & CNF_ST_PAGE) {
    Fade_set(0x200, 0xc00, 7, 1);
    if (Cnf_mode_next == CNF_MODE_CLR || Cnf_mode_naw == CNF_MODE_CLR || Cnf_mode_next == CNF_MODE_CON ||
        Cnf_mode_naw == CNF_MODE_CON) {
      Fade_adjust(0, 0, 0xffff, 0);
    } else {
      *(ulong *)&Rect.x = 0x3000;
      *(ulong *)&Rect.w = 0x40018f00;
      Fade_adjust(0, 0, 0xffff, &Rect);
    }
  } else {
    Fade_set(0x200, 0x1800, 7, 1);
    Fade_adjust(0, 0, 0xffff, 0);
  }
  if (Cnf_out_wait) {
    Cnf_r_no = CNF_R_FADE_OUT_WAIT;
    Cnf_out_wait = 0;
  } else {
    Cnf_out_wait = 1;
  }
}

void Config_fade_out_wait(void) {
  RECT Rect;

  if (Fade_status(0)) {
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
    if (Cnf_status & CNF_ST_PAGE) {
      Fade_set(0x200, -0xc00, 7, 1);
      if (Cnf_mode_next == CNF_MODE_CLR || Cnf_mode_naw == CNF_MODE_CLR || Cnf_mode_next == CNF_MODE_CON ||
          Cnf_mode_naw == CNF_MODE_CON) {
        if (Cnf_mode_next == CNF_MODE_CLR || Cnf_mode_next == CNF_MODE_CON) {
          Bg_set_mode(4, 1);
          Cnf_status |= CNF_ST_BG;
          Bg_set_mode(3, 0);
          if (Cnf_mode_next == CNF_MODE_CLR) {
            Cnf_bg_idx = 1;
          } else {
            Cnf_bg_idx = 0;
          }
          Cnf_r_no = CNF_R_LRGB;
        } else {
          Bg_set_mode(4, 1);
          Cnf_r_no = CNF_R_FADE_IN_WAIT;
          Cnf_status &= ~CNF_ST_BG;
        }
        Fade_adjust(0, 0x7fff, 0xffff, 0);
      } else {
        *(ulong *)&Rect.x = 0x3000;
        *(ulong *)&Rect.w = 0x40018f00;
        Fade_adjust(0, 0x7fff, 0xffff, &Rect);
        Cnf_r_no = CNF_R_FADE_IN_WAIT;
      }
      Cnf_mode_naw = Cnf_mode_next;
    } else {
      Fade_set(0x200, 0, 7, 1);
      Fade_adjust(0, 0x7fff, 1, 0);
      Cnf_r_no = CNF_R_EXIT;
    }
  }
}

void Config_init(void) {
  RECT rect0;
  RECT rect1;
  uchar Cbuf_id;

  Cnf_debug = 0;
  Pad_menu_flg = Pad_menu_flg << 1 | 1;
  Task_suspend(0);
  Cnf_bak_bg_no = Main_bg_cur_no;
  Cnf_bak_view = View_get();
  View_fit(0);
  Bg_set_mode(4, 1);
  Cbuf_id = G.Cbuf_id;
  G.Cbuf_id = 0;
  Fade_adjust(0, 0x7fff, 1, 0);
  G.Cbuf_id = 1;
  Fade_adjust(0, 0x7fff, 1, 0);
  G.Cbuf_id = Cbuf_id;
  Cnf_bak_scrl_type = Main.Scrl_type;
  Main.Scrl_type = 0;
  Pad_rep_set(0xf00c, 0xc04);
  Main.Vloop = 0;
  Bak_cut = G.Cut_no;
  if (G.pRoom) {
    pBak_light = G.pRoom->pLight;
  }
  Cnf_r_no = CNF_R_FADE_IN_WAIT;
  Cnf_kido = 0;
  B_rgb = 0x2c808080;
  Cnf_status = 0;
  Cnf_bg_idx = 0;
  Cnf_key_idx = 0;
  Cnf_mode_next = CNF_MODE_OPT;
  Cnf_mode_naw = CNF_MODE_OPT;
  Cnf_cur[0] = 0;
  Cnf_cur[1] = 0;
  Cnf_cur[2] = 0;
  Cnf_cur[3] = 0;
  Cnf_cur[4] = 0;
  Cnf_out_wait = 0;
  D_8017E5C0 = 0;
  Cnf_vol_step = 0;
  Cnf_tex_end = Tex_load_buf(pWork_buf->Scr, Cnf_img, 0x14c8, 1);
  Fade_set(0x200, -0x1800, 7, 1);
}

void Config_exit(void) {
  RECT rect0;

  Main.Scrl_type = Cnf_bak_scrl_type;
  if (Cnf_status & CNF_ST_RESET) {
    G.System_flg |= SYS_RESET;
  }
  if (!(G.System_flg & SYS_CONFIG)) {
    if (G.pRoom) {
      G.pRoom->pLight = pBak_light;
    }
    Main.Vloop = 2;
    G.Cut_no = Bak_cut;
    Bg_set_mode(0, 0);
  }
  Task_signal(0);
  View_fit(Cnf_bak_view);
  Bg_buf1_no = -1;
  Bg_buf0_no = -1;
  Pad_menu_flg >>= 1;
  Bg_request(Cnf_bak_bg_no);
  Zbuf_clear_set();
  Task_exit();
}

void Config_padd_main(void) {
  if (!(Cnf_status & (CNF_ST_EXIT | CNF_ST_PAGE))) {
    if (G.Padd1_trg & PAD_C_UP) {
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      Cnf_r_no = CNF_R_FADE_OUT_SET;
    } else {
      Config_padd[Cnf_mode_naw]();
    }
  }
}

void Config_padd_opt(void) {
  Config_key_hilite();
  if (G.Key_trg & KEY_CANCEL) {
    Cnf_status |= CNF_ST_EXIT;
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  } else if (G.Key_trg & KEY_CONFIRM) {
    if (Cnf_cur[Cnf_mode_naw] == CNF_OPT_BACK) {
      Cnf_status |= CNF_ST_EXIT;
      Cnf_r_no = CNF_R_FADE_OUT_SET;
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
    } else {
      Cnf_status |= CNF_ST_PAGE;
      Cnf_r_no = CNF_R_FADE_OUT_SET;
      Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      Cnf_mode_next = Cnf_cur[Cnf_mode_naw] + 1;
      switch (Cnf_mode_next) {
        case CNF_MODE_OPT:
          break;
        case CNF_MODE_CON:
          Cnf_cur[CNF_MODE_CON] = G.Key_idx;
          Cnf_key_idx = G.Key_idx;
          break;
        case CNF_MODE_SND:
          Cnf_vol_step = 1;
          Cnf_vol_cnt = 0;
          Config_suuji(0, Volume_Bgm, Cnf_mode_next);
          Config_suuji(3, Volume_Se, Cnf_mode_next);
          if (G.Sound_mode) {
            Cnf_cur[Cnf_mode_next] = CNF_SND_MONAURAL;
          } else {
            Cnf_cur[Cnf_mode_next] = CNF_SND_STEREO;
          }
          break;
        case CNF_MODE_CLR:
        case CNF_MODE_RES:
          Cnf_cur[Cnf_mode_next] = 0;
          break;
      }
    }
  } else if (G.System_flg & SYS_PAD_REPEAT) {
    if (G.Padd1 & PAD_UP) {
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
      Cnf_cur[Cnf_mode_naw]--;
      if (Cnf_cur[Cnf_mode_naw] == 0xff) {
        Cnf_cur[Cnf_mode_naw] = 0;
      } else {
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
    }
    if (G.Padd1 & PAD_DOWN) {
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
      Cnf_cur[Cnf_mode_naw]++;
      if (Cnf_cur[Cnf_mode_naw] == 5) {
        Cnf_cur[Cnf_mode_naw] = CNF_OPT_BACK;
      } else {
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
    }
  }
}

void Config_key_trans(void) {
  uchar *p;
  ulong i;

  p = (uchar *)Cnf_key_sprt;
  i = 7;
  p += Cnf_key_idx * 140;
  do {
    G.pOt1 = Gfx_sprite(G.pOt1, p, 0, 0);
    p += 20;
  } while (--i);
}

void Config_padd_con(void) {
  if (G.Key_trg & KEY_CANCEL) {
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Cnf_kido = 0;
    B_rgb = 0x2c808080;
    Cnf_mode_next = CNF_MODE_OPT;
    Cnf_status |= CNF_ST_PAGE;
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  } else if (G.Key_trg & KEY_CONFIRM && Cnf_cur[Cnf_mode_naw] == CNF_CON_BACK) {
    if (Cnf_key_idx & 1) {
      G.Weapon_mugen &= ~1;
    } else {
      G.Weapon_mugen |= 1;
    }
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Cnf_kido = 0;
    B_rgb = 0x2c808080;
    Cnf_mode_next = CNF_MODE_OPT;
    Cnf_status |= CNF_ST_PAGE;
    G.Key_idx = Cnf_key_idx;
    Main.Key_idx = Cnf_key_idx;
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  } else {
    Config_key_hilite();
    if (G.System_flg & SYS_PAD_REPEAT) {
      if (G.Padd1 & PAD_UP) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        if (Cnf_cur[Cnf_mode_naw] == CNF_CON_BACK) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        Cnf_cur[Cnf_mode_naw] = Cnf_key_idx;
      }
      if (G.Padd1 & PAD_DOWN) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        if (Cnf_cur[Cnf_mode_naw] != CNF_CON_BACK) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        Cnf_cur[Cnf_mode_naw] = CNF_CON_BACK;
      }
      if (G.Padd1 & PAD_LEFT && Cnf_cur[Cnf_mode_naw] != CNF_CON_BACK) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        if (--Cnf_key_idx == 0xff) {
          Cnf_key_idx = 3;
        }
        Cnf_cur[Cnf_mode_naw] = Cnf_key_idx;
      }
      if (G.Padd1 & PAD_RIGHT && Cnf_cur[Cnf_mode_naw] != CNF_CON_BACK) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        if (++Cnf_key_idx == 4) {
          Cnf_key_idx = 0;
        }
        Cnf_cur[Cnf_mode_naw] = Cnf_key_idx;
      }
    }
    if (G.Padd1 & PAD_LEFT && Cnf_cur[Cnf_mode_naw] != CNF_CON_BACK) {
      Cnf_key_sprt[3][5].clut = 0x20;
      Cnf_key_sprt[2][5].clut = 0x20;
      Cnf_key_sprt[1][5].clut = 0x20;
      Cnf_key_sprt[0][5].clut = 0x20;
    }
    if (G.Padd1 & PAD_RIGHT && Cnf_cur[Cnf_mode_naw] != CNF_CON_BACK) {
      Cnf_key_sprt[3][6].clut = 0x20;
      Cnf_key_sprt[2][6].clut = 0x20;
      Cnf_key_sprt[1][6].clut = 0x20;
      Cnf_key_sprt[0][6].clut = 0x20;
    }
    Config_key_trans();
  }
}

void Config_padd_snd(void) {
  Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
  Config_suuji(3, Volume_Se, Cnf_mode_naw);
  if (G.Key_trg & KEY_CANCEL || (G.Key_trg & KEY_CONFIRM && Cnf_cur[Cnf_mode_naw] == CNF_SND_BACK)) {
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Cnf_kido = 0;
    B_rgb = 0x2c808080;
    Cnf_mode_next = CNF_MODE_OPT;
    Cnf_status |= CNF_ST_PAGE;
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  } else if (!(G.Key_trg & KEY_CONFIRM)) {
    if (G.Padd1 & (PAD_RIGHT | PAD_LEFT)) {
      if (Cnf_vol_cnt >= 10) {
        Cnf_vol_cnt--;
        Cnf_vol_step = 10;
      }
    } else {
      Cnf_vol_step = 1;
      Cnf_vol_cnt = 0;
    }
    if (G.System_flg & SYS_PAD_REPEAT) {
      if (G.Padd1 & PAD_UP) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
        if (Cnf_cur[Cnf_mode_naw] < CNF_SND_MONAURAL) {
          Cnf_cur[Cnf_mode_naw]--;
          if (Cnf_cur[Cnf_mode_naw] == 0xff) {
            Cnf_cur[Cnf_mode_naw] = 0;
          } else {
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
        }
      }
      if (G.Padd1 & PAD_DOWN) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        if (Cnf_cur[Cnf_mode_naw] == CNF_SND_STEREO || Cnf_cur[Cnf_mode_naw] == CNF_SND_MONAURAL) {
          Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_SHOW;
        } else {
          Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
        }
        if (Cnf_cur[Cnf_mode_naw] < CNF_SND_MONAURAL) {
          Cnf_cur[Cnf_mode_naw]++;
          if (Cnf_cur[Cnf_mode_naw] == 4) {
            Cnf_cur[Cnf_mode_naw] = CNF_SND_BACK;
          } else {
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
        } else {
          Cnf_cur[Cnf_mode_naw] = CNF_SND_BGM;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (G.Padd1 & PAD_LEFT) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        switch (Cnf_cur[Cnf_mode_naw]) {
          case CNF_SND_STEREO:
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
            Cnf_cur[Cnf_mode_naw] = CNF_SND_MONAURAL;
            G.Sound_mode = SOUND_MONO;
            Snd_set_mono(1);
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            break;
          case CNF_SND_BGM:
            Cnf_vol_cnt++;
            Volume_Bgm -= Cnf_vol_step;
            if (Volume_Bgm > 100) {
              Volume_Bgm = 0;
            } else {
              Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            }
            Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 7].Be_flg = CNF_SPR_SHOW;
            SsSeqSetVol(Seq_ctr[0].Seq, Seq_ctr[0].L, Seq_ctr[0].R);
            SsSeqSetVol(Seq_ctr[1].Seq, Seq_ctr[1].L, Seq_ctr[1].R);
            SsSeqSetVol(Seq_ctr[2].Seq, Seq_ctr[2].L, Seq_ctr[2].R);
            Snd_master_vol_apply(1);
            break;
          case CNF_SND_SE:
            Cnf_vol_cnt++;
            Volume_Se -= Cnf_vol_step;
            if (Volume_Se > 100) {
              Volume_Se = 0;
            } else {
              Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            }
            Config_suuji(3, Volume_Se, Cnf_mode_naw);
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 11].Be_flg = CNF_SPR_SHOW;
            Snd_master_vol_apply(1);
            break;
          case CNF_SND_MONAURAL:
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
            Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
            G.Sound_mode = SOUND_STEREO;
            Snd_set_mono(0);
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            break;
        }
      }
      if (G.Padd1 & PAD_RIGHT) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        switch (Cnf_cur[Cnf_mode_naw]) {
          case CNF_SND_STEREO:
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
            Cnf_cur[Cnf_mode_naw] = CNF_SND_MONAURAL;
            G.Sound_mode = SOUND_MONO;
            Snd_set_mono(1);
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            break;
          case CNF_SND_BGM:
            Cnf_vol_cnt++;
            Volume_Bgm += Cnf_vol_step;
            if (Volume_Bgm > 100) {
              Volume_Bgm = 100;
            } else {
              Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            }
            Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 9].Be_flg = CNF_SPR_SHOW;
            SsSeqSetVol(Seq_ctr[0].Seq, Seq_ctr[0].L, Seq_ctr[0].R);
            SsSeqSetVol(Seq_ctr[1].Seq, Seq_ctr[1].L, Seq_ctr[1].R);
            SsSeqSetVol(Seq_ctr[2].Seq, Seq_ctr[2].L, Seq_ctr[2].R);
            Snd_master_vol_apply(1);
            break;
          case CNF_SND_SE:
            Cnf_vol_cnt++;
            Volume_Se += Cnf_vol_step;
            if (Volume_Se > 100) {
              Volume_Se = 100;
            } else {
              Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            }
            Config_suuji(3, Volume_Se, Cnf_mode_naw);
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 13].Be_flg = CNF_SPR_SHOW;
            Snd_master_vol_apply(1);
            break;
          case CNF_SND_MONAURAL:
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
            Cnf_cur[Cnf_mode_naw] = CNF_SND_STEREO;
            G.Sound_mode = SOUND_STEREO;
            Snd_set_mono(0);
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
            break;
        }
      }
    }
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 7].Be_flg = 0;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 8].Be_flg = CNF_SPR_SHOW;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 9].Be_flg = 0;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 10].Be_flg = CNF_SPR_SHOW;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 11].Be_flg = 0;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 12].Be_flg = CNF_SPR_SHOW;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 13].Be_flg = 0;
    Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 14].Be_flg = CNF_SPR_SHOW;
    if (G.Padd1 & PAD_LEFT) {
      if (Cnf_cur[Cnf_mode_naw] == CNF_SND_BGM) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 7].Be_flg = CNF_SPR_SHOW;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 8].Be_flg = 0;
      }
      if (Cnf_cur[Cnf_mode_naw] == CNF_SND_SE) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 11].Be_flg = CNF_SPR_SHOW;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 12].Be_flg = 0;
      }
    }
    if (G.Padd1 & PAD_RIGHT) {
      if (Cnf_cur[Cnf_mode_naw] == CNF_SND_BGM) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 9].Be_flg = CNF_SPR_SHOW;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 10].Be_flg = 0;
      }
      if (Cnf_cur[Cnf_mode_naw] == CNF_SND_SE) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 13].Be_flg = CNF_SPR_SHOW;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + 14].Be_flg = 0;
      }
    }
  }
}

void Config_padd_clr(void) {
  ulong Trg;

  Trg = G.Key_trg;
  if (Trg & (KEY_CONFIRM | KEY_CANCEL)) {
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Cnf_kido = 0;
    B_rgb = 0x2c808080;
    Cnf_mode_next = CNF_MODE_OPT;
    Cnf_status |= CNF_ST_PAGE;
    Main.Scrl_type = Main.Scrl_type;
    if (Trg & KEY_CONFIRM) {
      Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
    } else {
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
    }
  }
}

void Config_padd_res(void) {
  if (G.Key_trg & KEY_CANCEL) {
    Cnf_r_no = CNF_R_FADE_OUT_SET;
    Cnf_kido = 0;
    B_rgb = 0x2c808080;
    Cnf_mode_next = CNF_MODE_OPT;
    Cnf_status |= CNF_ST_PAGE;
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  } else if (G.Key_trg & KEY_CONFIRM) {
    Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
    if (Cnf_cur[Cnf_mode_naw] == CNF_RES_YES) {
      Cnf_status |= CNF_ST_RESET;
      Cnf_r_no = CNF_R_FADE_OUT_SET;
    } else {
      Cnf_r_no = CNF_R_FADE_OUT_SET;
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      Cnf_mode_next = CNF_MODE_OPT;
      Cnf_status |= CNF_ST_PAGE;
    }
  } else if (G.System_flg & SYS_PAD_REPEAT) {
    if (G.Padd1 & PAD_UP) {
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      if (Cnf_cur[Cnf_mode_naw] == 2) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
        if (Cnf_cur[Cnf_mode_naw]) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        Cnf_cur[Cnf_mode_naw] = CNF_RES_NO;
      }
    }
    if (G.Padd1 & PAD_DOWN) {
      Cnf_kido = 0;
      B_rgb = 0x2c808080;
      Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
      if (Cnf_cur[Cnf_mode_naw] != 2) {
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      Cnf_cur[Cnf_mode_naw] = 2;
    }
    if (Cnf_cur[Cnf_mode_naw] != 2) {
      if (G.Padd1 & PAD_LEFT) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
        if (Cnf_cur[Cnf_mode_naw] != CNF_RES_YES) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        Cnf_cur[Cnf_mode_naw] = CNF_RES_YES;
      }
      if (G.Padd1 & PAD_RIGHT) {
        Cnf_kido = 0;
        B_rgb = 0x2c808080;
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_SPR_ITEM | CNF_SPR_SHOW;
        if (Cnf_cur[Cnf_mode_naw]) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        Cnf_cur[Cnf_mode_naw] = CNF_RES_NO;
      }
    }
  }
}

void Config_move(void) {
  ulong cnt0;
  ulong r0;

  switch (Cnf_mode_naw) {
    case CNF_MODE_OPT:
      Cnf_work[5].Be_flg = CNF_SPR_VALUE;
      Cnf_work[6].Be_flg = CNF_SPR_VALUE;
      Cnf_work[7].Be_flg = CNF_SPR_VALUE;
      Cnf_work[8].Be_flg = CNF_SPR_VALUE;
      Cnf_work[G.Key_idx + 5].Be_flg = CNF_SPR_VALUE | CNF_SPR_SHOW;
      Cnf_work[9].Be_flg = CNF_SPR_VALUE;
      Cnf_work[10].Be_flg = CNF_SPR_VALUE;
      Cnf_work[G.Sound_mode + 9].Be_flg = CNF_SPR_VALUE | CNF_SPR_SHOW;
      break;
    case CNF_MODE_CON:
      r0 = Cnf_st[CNF_MODE_CON].Moji_tbl_top + 8;
      for (cnt0 = 18; cnt0 != 0;) {
        cnt0--;
        Cnf_work[r0 + cnt0].Be_flg = 0;
        Cnf_work[r0 + cnt0].Be_flg = Botan_offset[Cnf_key_idx] >> cnt0 & 1;
      }
      break;
    case CNF_MODE_SND:
      if (!Cnf_cur[CNF_MODE_SND]) {
        if (G.Sound_mode) {
          Cnf_cur[CNF_MODE_SND] = CNF_SND_MONAURAL;
        } else {
          Cnf_cur[CNF_MODE_SND] = CNF_SND_STEREO;
        }
      }
      Config_suuji_trans();
      break;
  }
}

void Config_main_trans(void) {
  ushort flg;

  short mw, mh, w, h;
  short pos_x, pos_y;
  ulong rgb_code;
  ulong cnt0;
  uchar *pChars;
  CNF_CHAR *pCnf_char;
  CNF_SPR *pCnf_work;
  CNF_FT4 *pPoly;

  pCnf_work = &Cnf_work[87];
  if (Cnf_kido & 0x20) {
    B_rgb += 0x20202;
  } else {
    B_rgb -= 0x20202;
  }
  Cnf_kido++;
  Gfx_sprite_reset();
  do {
    pCnf_work--;
    if (pCnf_work->Be_flg & CNF_SPR_SHOW) {
      flg = 0;
      if (pCnf_work->Id == Cnf_mode_naw) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg |= CNF_SPR_CURSOR | 2;
        rgb_code = 0x2c808080;
        if (pCnf_work->Be_flg & CNF_SPR_ITEM) {
          rgb_code = 0x2ea07070;
        }
        if (pCnf_work->Be_flg & CNF_SPR_CURSOR) {
          rgb_code = B_rgb;
        }
        if (pCnf_work->Be_flg & CNF_SPR_VALUE) {
          rgb_code = 0x2eff5858;
        }
        flg = Cnf_status & 2 ? 0 : 0x8000;
      } else {
        if (pCnf_work->Id >= 5) {
          rgb_code = 0x2c606060;
          flg = 0x200;
          if (G.Cbuf_id) {
            if (pCnf_work->Id == 6) {
              pCnf_work->Ofs_x++;
              if (pCnf_work->Ofs_x > 360) {
                pCnf_work->Ofs_x = -119;
              }
            }
            if (pCnf_work->Id == 7) {
              pCnf_work->Ofs_x--;
              if (pCnf_work->Ofs_x < -120) {
                pCnf_work->Ofs_x = 359;
              }
            }
          }
        }
        if (Cnf_status & CNF_ST_BG) {
          flg = 0;
        }
      }
      if (flg) {
        pChars = Mojiretu;
        cnt0 = 0;
        while (pCnf_work->Chars != cnt0) {
          if (*pChars == 0xff) {
            cnt0++;
          }
          pChars++;
        }
        pos_x = pCnf_work->Ofs_x;
        pos_y = pCnf_work->Ofs_y;
        while (*pChars != 0xff) {
          pCnf_char = &Cnf_char[*pChars];
          pPoly = pOprim;
          w = pCnf_char->Hot_x + pCnf_char->W;
          h = pCnf_char->Hot_y + pCnf_char->H;
          mw = pCnf_char->W + pos_x;
          mh = pCnf_char->H + pos_y;
          *(ulong *)&pPoly->r0 = Swap32(rgb_code);
          pPoly->x0 = pos_x;
          pPoly->y0 = pos_y;
          pPoly->u0 = pCnf_char->Hot_x;
          pPoly->v0 = pCnf_char->Hot_y;
          pPoly->clut = 0;
          pPoly->x1 = mw;
          pPoly->y1 = pos_y;
          pPoly->u1 = w;
          pPoly->v1 = pCnf_char->Hot_y;
          pPoly->tpage = 0x9e;
          pPoly->x2 = pos_x;
          pPoly->y2 = mh;
          pPoly->u2 = pCnf_char->Hot_x;
          pPoly->v2 = h;
          pPoly->x3 = mw;
          pPoly->y3 = mh;
          pPoly->u3 = w;
          pPoly->v3 = h;
          pPoly->code = 0;
          pPoly->pad1 = 0;
          if (pCnf_work < &Cnf_work[63]) {
            pPoly->pImg = Cnf_img;
          } else {
            pPoly->pImg = Cnf_img;
          }
          G.pOt0 = Gfx_poly_ft4(G.pOt0, pPoly, 0);
          pos_x += pCnf_char->W;
          pOprim++;
          pChars++;
        }
      }
    }
  } while (pCnf_work != Cnf_work);
}

void Config_suuji_trans(void) {
  short mw, mh, w, h;
  CNF_CHAR *pCnf_char;
  CNF_FT4 *pPoly;
  ulong cnt0 = 6;
  CNF_POS6 pos_x = {{0xed, 0xdf, 0xd1, 0xed, 0xdf, 0xd1}};
  CNF_POS6 pos_y = {{0x6c, 0x6c, 0x6c, 0x83, 0x83, 0x83}};

  Gfx_sprite_reset();
  do {
    cnt0--;
    if (Suuji[cnt0] == 0xff) {
      cnt0 -= 2;
      continue;
    }
    pCnf_char = &Cnf_char[Suuji[cnt0]];
    pPoly = pOprim;
    w = pCnf_char->Hot_x + pCnf_char->W;
    h = pCnf_char->Hot_y + pCnf_char->H;
    mw = pCnf_char->W + pos_x.v[cnt0];
    mh = pCnf_char->H + pos_y.v[cnt0];
    SET_RGBC(pPoly, 0x2C, 0x58, 0xA0, 0x58);
    pPoly->x0 = pos_x.v[cnt0];
    pPoly->y0 = pos_y.v[cnt0];
    pPoly->u0 = pCnf_char->Hot_x;
    pPoly->v0 = pCnf_char->Hot_y;
    pPoly->clut = 0;
    pPoly->x1 = mw;
    pPoly->y1 = pos_y.v[cnt0];
    pPoly->u1 = w;
    pPoly->v1 = pCnf_char->Hot_y;
    pPoly->tpage = 0x9e;
    pPoly->x2 = pos_x.v[cnt0];
    pPoly->y2 = mh;
    pPoly->u2 = pCnf_char->Hot_x;
    pPoly->v2 = h;
    pPoly->x3 = mw;
    pPoly->y3 = mh;
    pPoly->u3 = w;
    pPoly->v3 = h;
    pPoly->code = 0;
    pPoly->pImg = Cnf_img;
    pPoly->pad1 = 0;
    G.pOt1 = Gfx_poly_ft4(G.pOt1, pPoly, 0);
    pOprim++;
  } while (cnt0);
}

void Config_lrgb(void) {
  ushort Id[2] = { 0x14ca, 0x14c9 };
  long Ret;

  Ret = File_read(Id[Cnf_bg_idx], pBg_buf0, 0x80000000, "CONF_LD");
  Bg_pos_set(pBg_buf0);
  if (!Cnf_bg_idx) {
    Ret = Tex_load_buf(Cnf_tex_end, Cnf_key_img, 0x14cb, 1);
  }
  if (Ret == -1) {
    Cnf_debug |= 1;
  }
  Cnf_r_no = CNF_R_FADE_IN_WAIT;
}

void Config_suuji(ulong id, ulong vol, ulong mode) {
  ulong r0;

  if (vol) {
    if (vol >= 100) {
      Suuji[id] = 23;
      Suuji[id + 1] = 23;
      Suuji[id + 2] = 24;
    } else {
      r0 = vol / 10;
      if (r0) {
        Suuji[id + 1] = r0 + 23;
      } else {
        Suuji[id + 1] = 55;
      }
      Suuji[id] = vol % 10 + 23;
      Suuji[id + 2] = 55;
    }
    if (id) {
      Cnf_work[Cnf_st[mode].Moji_tbl_top + 6].Be_flg = 0;
    } else {
      Cnf_work[Cnf_st[mode].Moji_tbl_top + 5].Be_flg = 0;
    }
  } else {
    Suuji[id] = 0xff;
    Suuji[id + 1] = 0xff;
    Suuji[id + 2] = 0xff;
    if (id) {
      Cnf_work[Cnf_st[mode].Moji_tbl_top + 6].Be_flg = CNF_SPR_SHOW;
    } else {
      Cnf_work[Cnf_st[mode].Moji_tbl_top + 5].Be_flg = CNF_SPR_SHOW;
    }
  }
}
