#include "common/common.h"
#include "block2/title.h"

/* message text and text layout tables that no function names */
ulong Title_mes_data[236] = {
  0xFA000000, 0x00000000, 0x00304441, 0x55005341,
  0x4E41004C, 0x3D4E5041, 0x40003E55, 0xFC000000,
  0x00000000, 0x3D4A0051, 0x4A414F3F, 0x3D4C3D3E,
  0x48410040, 0x414F5045, 0x4A5501FA, 0x01FD73FA,
  0x00000000, 0x00000030, 0x44454F00, 0x454F0046,
  0x514F5000, 0x50444100, 0x3E414345, 0x4A4A454A,
  0x43FC0000, 0x00000000, 0x4B420050, 0x4441454E,
  0x00534B4E, 0x4F50004A, 0x45434450, 0x493D4E41,
  0x01FA01FE, 0x73FA0000, 0x00000000, 0x00000000,
  0x001D5000, 0x50444100, 0x4F3D4941, 0x00504549,
  0x4118FC00, 0x00000000, 0x00000000, 0x003D5000,
  0x50444100, 0x4F3D4941, 0x004C483D, 0x3F4101FA,
  0x01FD5AFA, 0x00000000, 0x00000000, 0x0000354B,
  0x5100443D, 0x52410050, 0x4B004F51, 0x4E524552,
  0x41FC0000, 0x00000000, 0x00000050, 0x44454F00,
  0x4A454344, 0x50493D4E, 0x41FA01FD, 0x5AFA00FC,
  0x00000000, 0x00000000, 0x504B0047, 0x4A4B5300,
  0x50444100, 0x504E5141, 0x00414A40, 0x01FA01FE,
  0x32FA00FC, 0x00000000, 0x354B5100, 0x4B4A3F41,
  0x003D433D, 0x454A004F, 0x50414C4C, 0x41400045,
  0x4A504BFA, 0x01FD3CFA, 0x00FC0000, 0x00005044,
  0x4100534B, 0x4E484000, 0x4B42004F, 0x514E5245,
  0x523D4800, 0x444B4E4E, 0x4B4E01FA, 0x01FD3CFA,
  0x00FC0000, 0x00000000, 0x00000000, 0x00000000,
  0x234B4B40, 0x0048513F, 0x47010101, 0xFA01FE23,
  0xFA000000, 0x00000000, 0x00000000, 0x00224543,
  0x4450454A, 0x4300424B, 0x414F0045, 0x4FFC0000,
  0x00000000, 0x00000000, 0x004A4B50, 0x00504441,
  0x004B4A48, 0x5500533D, 0x55FA01FD, 0x73FA00FC,
  0x00000000, 0x00000000, 0x504B004F, 0x514E5245,
  0x52410050, 0x44454F00, 0x444B4E4E, 0x4B4E01FA,
  0x01FE73FA, 0x00FC0000, 0x00000000, 0x00000000,
  0x00002301, 0x01010023, 0x3B32454E, 0x514F0101,
  0x01FA01FD, 0x73FA0000, 0x00000000, 0x00000000,
  0x00002500, 0x443D5241, 0x00504B00, 0x3E4E454A,
  0x43004550, 0xFC000000, 0x00000000, 0x00000000,
  0x504B0031, 0x493E4E41, 0x48483D01, 0x0101FA01,
  0xFE730000, 0x00000085, 0x01210190, 0x01F30000,
  0x14104630, 0x14104630, 0x3C303230, 0x3C304130,
  0x3C304130, 0x1E100000, 0x00000000, 0x00003230,
  0x4B304630, 0x4B304630, 0x4B304630, 0x4B304630,
  0x4B304630, 0x4B304630, 0x4B304B30, 0x46303230,
  0x19103730, 0x19103730, 0x37302330, 0x37303730,
  0x37303730, 0x19100000, 0x00000000, 0x00002330,
  0x46304130, 0x46304130, 0x46304130, 0x46304130,
  0x46304130, 0x46304130, 0x46304630, 0x37302330,
  0x00200058, 0x00200058, 0x00580050, 0x00580058,
  0x00580058, 0x00200000, 0x00000000, 0x00000050,
  0x00600060, 0x00600060, 0x00600060, 0x00600060,
  0x00600060, 0x00600060, 0x00600060, 0x00580050,
  0x0A082D30, 0x0A082D30, 0x28301E28, 0x28302828,
  0x28282828, 0x0A080000, 0x00000000, 0x00001E28,
  0x28302D30, 0x28302D30, 0x28302D30, 0x28302D30,
  0x28302D30, 0x28302D30, 0x28302830, 0x2D301E28,
  0x1E1EDC48, 0x1E1EDC48, 0xBE487840, 0xBE48AA48,
  0xA03CAA48, 0x1E1E0000, 0x00000000, 0x00007840,
  0xC848D248, 0xC848D248, 0xC848D248, 0xC848D248,
  0xC848D248, 0xC848D248, 0xC848C848, 0xDC487840,
  0x08110C12, 0x0D0F0E13, 0x09140A15, 0x0B160000,
};

ulong Kage_rgb_tbl[3] = {0xBFBF1000, 0xBF10BF00, 0x10BFBF00};

ulong Blood_rgb_tbl[3] = {0x4040EF00, 0x40EF4000, 0xEF404000};

B2_ITEM2 Title_box_tbl[2] = {
  {{0x00, 0x00, 0x00, 0x00}, 0x00, 0x00, 0x00, 0x00, 0, 320, 40, 0,
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x40, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00}},
  {{0x00, 0x00, 0x00, 0x00}, 0x00, 0x00, 0x00, 0x00, 200, 320, 40, 0,
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0x01, 0x40, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00}}
};

T_MOJI_TBL Moji_work_tbl[52] = {
  {32, 148, 256, 16, 0x00, 0x00, 0x01, 0x01},
  {32, 149, 256, 16, 0x00, 0x00, 0x01, 0x02},
  {107, 132, 102, 16, 0x4A, 0x20, 0x01, 0x01},
  {107, 133, 102, 16, 0x4A, 0x20, 0x01, 0x02},
  {106, 152, 102, 16, 0x4A, 0x10, 0x01, 0x01},
  {106, 153, 102, 16, 0x4A, 0x10, 0x01, 0x02},
  {126, 172, 66, 16, 0x5E, 0x30, 0x01, 0x01},
  {126, 173, 66, 16, 0x5E, 0x30, 0x01, 0x02},
  {88, 152, 42, 16, 0x1D, 0x21, 0x01, 0x01},
  {88, 153, 42, 16, 0x1D, 0x21, 0x01, 0x02},
  {183, 151, 38, 16, 0xA9, 0xD0, 0x01, 0x01},
  {183, 152, 38, 16, 0xA9, 0xD0, 0x01, 0x02},
  {183, 151, 70, 16, 0x48, 0xAF, 0x01, 0x01},
  {183, 152, 70, 16, 0x48, 0xAF, 0x01, 0x02},
  {183, 152, 65, 16, 0xB4, 0x21, 0x01, 0x01},
  {183, 153, 65, 16, 0xB4, 0x21, 0x01, 0x02},
  {183, 151, 45, 16, 0x2B, 0xD0, 0x01, 0x01},
  {183, 152, 45, 16, 0x2B, 0xD0, 0x01, 0x02},
  {99, 154, 120, 12, 0x7E, 0xEF, 0x01, 0x01},
  {99, 155, 120, 12, 0x7E, 0xEF, 0x01, 0x02},
  {95, 154, 81, 12, 0x16, 0xEF, 0x01, 0x01},
  {95, 155, 81, 12, 0x16, 0xEF, 0x01, 0x02},
  {50, 154, 81, 12, 0x19, 0xE1, 0x01, 0x01},
  {50, 155, 81, 12, 0x19, 0xE1, 0x01, 0x02},
  {178, 154, 108, 12, 0x6D, 0xE1, 0x01, 0x01},
  {178, 155, 108, 12, 0x6D, 0xE1, 0x01, 0x02},
  {88, 152, 74, 16, 0x30, 0x90, 0x01, 0x01},
  {88, 153, 74, 16, 0x30, 0x90, 0x01, 0x02},
  {182, 152, 52, 16, 0x8E, 0x90, 0x01, 0x01},
  {182, 153, 52, 16, 0x8E, 0x90, 0x01, 0x02},
  {32, 172, 256, 16, 0x00, 0xA0, 0x01, 0x01},
  {32, 173, 256, 16, 0x00, 0xA0, 0x01, 0x02},
  {32, 152, 128, 16, 0x00, 0xC0, 0x01, 0x01},
  {32, 153, 128, 16, 0x00, 0xC0, 0x01, 0x02},
  {160, 152, 256, 16, 0x80, 0xC0, 0x01, 0x01},
  {160, 153, 256, 16, 0x80, 0xC0, 0x01, 0x02},
  {32, 172, 256, 16, 0x00, 0xD0, 0x01, 0x01},
  {32, 173, 256, 16, 0x00, 0xD0, 0x01, 0x02},
  {320, 102, 128, 24, 0x80, 0x70, 0x00, 0x00},
  {32, 172, 256, 16, 0x00, 0xC0, 0x01, 0x01},
  {32, 173, 256, 16, 0x00, 0xC0, 0x01, 0x02},
  {32, 192, 256, 16, 0x00, 0xA0, 0x01, 0x01},
  {32, 193, 256, 16, 0x00, 0xA0, 0x01, 0x02},
  {32, 198, 256, 24, 0x00, 0x58, 0x00, 0x00},
  {100, 40, 75, 40, 0x00, 0x00, 0x00, 0x01},
  {25, 80, 128, 56, 0x00, 0x28, 0x00, 0x01},
  {153, 80, 128, 56, 0x00, 0x60, 0x00, 0x01},
  {281, 80, 12, 56, 0x00, 0x98, 0x00, 0x01},
  {150, 20, 128, 200, 0x80, 0x00, 0x01, 0x01},
  {18, 76, 128, 80, 0x00, 0x00, 0x00, 0x02},
  {146, 76, 128, 80, 0x00, 0x50, 0x00, 0x02},
  {274, 76, 128, 80, 0x00, 0xA0, 0x00, 0x02},
};

void (*Title_rtn_tbl[5])(void) = {
  Capcom_logo, Title_init,
  Title_main, Survivor_title_init,
  Survivor_title_main,
};

void (*Title_main_tbl[6])(void) = {
  Title_main_wait, Title_main_select,
  Title_main_load, Title_main_game,
  Title_main_option, Title_main_reset,
};

ushort Pdemo_file_tbl[6] = {0x1F95, 0x1F98, 0x1F96, 0x1F99, 0x1F97, 0x1F9A};

void (*Survivor_title_tbl[2])(void) = {Survivor_title_fade_in, Survivor_title_sel};

B2_BOX Frame[8] = {
  {0x00000064, 0x64, 0x64, 0x00, 0x00, 24, 20, 195, 100},
  {0x00000064, 0x64, 0x00, 0x98, 0x18, 168, 195, 0, 0},
  {0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0},
  {0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0},
  {0x00000064, 0x64, 0x64, 0x00, 0x00, 24, 20, 195, 100},
  {0x00000064, 0x64, 0x00, 0x98, 0x18, 168, 195, 0, 0},
  {0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0},
  {0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0},
};

ushort Moji_player_tbl[4] = {0x0008, 0x000E, 0x001E, 0x0000};

ushort Moji_random_tbl[4] = {0x0016, 0x0018, 0x001E, 0x0000};

ushort Moji_violence_tbl[6] = {0x0014, 0x001E, 0x000A, 0x000C, 0x0010, 0x001E};

ushort Moji_blood_tbl[2] = {0x0012, 0x001E};

uchar File2_keep_flg = 0;
TITLE_WORK Ti = {0};
uchar Moji_tex2[28] = {0};
uchar Moji_tex[28] = {0};
uchar Blood_tex[28] = {0};
T_MOJI_TBL *pMoji_work_tbl = 0;
ulong D_801614D8[2] = {0};
ulong Title_mode_dir = 0;
ulong Rookie_flg_bak = 0;
ulong Title_player_dir = 0;
ulong D_801614EC = 0;
ulong Title_random_dir = 0;
ulong D_801614F4 = 0;
ulong Title_gore_dir = 0;
ulong D_801614FC = 0;
ulong Title_blood_dir = 0;
ulong D_80161504 = 0;
ulong Title_sound_dir = 0;
ulong Title_sel_val = 0;
uchar *pMoji_tex_end = 0;
ulong D_80161514[3] = {0};
uchar Blood_tex_buf[2000] = {0};

static inline float Round_f(float x) {
  float frac;

  frac = Fabs_f(x);
  frac -= (long)frac;
  if (frac > 0.5) {
    if (x > 0.0) {
      x = x + (1.0 - frac);
    } else {
      x = x - frac;
    }
  } else {
    if (x >= 0.0) {
      x = x - frac;
    } else {
      x = x - (1.0 - frac);
    }
  }
  return x;
}

void Title(void) {
  Bg_buf0_no = -1;
  Bg_buf1_no = -1;
  Pad_menu_flg = 1;
  Rumble_reset_flg = 1;
  Pad_rep_set(0x5000, 0xa02);
  Ti.Main_rtn = TI_RTN_LOGO;
  while (1) {
    if (Ti.Main_rtn >= TI_RTN_MAIN) {
      Title_lic_disp();
    }
    Title_rtn_tbl[Ti.Main_rtn]();
    Task_sleep(1);
  }
}

void Capcom_logo(void) {
  Snd_sys_init2();
  Snd_sys_core_set(0x11, 0);
  Main.Pollhost_flg = 2;
  Task_sleep(1);
  if (G.System_flg & SYS_OPENING_MOVIE) {
    Title_bg_load();
    while (Main.Pollhost_flg) {
      Task_sleep(1);
    }
    Title_bg_reload();
    Init_movie_work(0);
    while (G.System_flg & SYS_MOVIE) {
      Task_sleep(1);
    }
    if (Main.Pdemo_skip == 2) {
      G.System_flg &= ~SYS_OPENING_MOVIE;
    }
  } else {
    Title_bg_load();
    Title_bg_reload();
  }
  Main.Scrl_type = 1;
  if (G.System_flg & SYS_SURVIVOR) {
    Ti.Main_rtn = TI_RTN_SURVIVOR_INIT;
  } else {
    Ti.Main_rtn = TI_RTN_INIT;
  }
}

void Title_bg_load(void) {
  pMoji_tex_end = Tex_load_buf(pRoom_buf, Moji_tex, 0x14cc, 1);
}

void Title_bg_reload(void) {
  pMoji_tex_end = Tex_load_buf(pRoom_buf, Moji_tex, 0x14cc, 1);
  *(TEX_HDR *)Moji_tex2 = *(TEX_HDR *)Moji_tex;
  ((TEX_HDR *)Moji_tex2)->pImg += 0x100;
  View_fit(0);
  Bg_request(0x14ba);
}

void Title_init(void) {
  View_fit(0);
  Tex_load_buf(Blood_tex_buf, Blood_tex, 0x14d7, 0);
  Main.Scrl_type = 1;
  Main.Vloop = 0;
  Ti.Lic_y = -46;
  Ti.Sel_mode = 0;
  Ti.Cur = 0;
  Ti.Disp_cnt = 0;
  Ti.Disp_add = 1;
  Ti.Sub_rtn0 = 0;
  Ti.Sub_rtn1 = 0;
  Ti.Sub_rtn2 = 0;
  Ti.Stereo_bak = 0;
  Ti.Timer = 0;
  Ti.Rookie_cnt = 0;
  Ti.Rookie_flg = 0;
  Ti.Box_kido = 0;
  Ti.Lic_drop = -1;
  if (G.System_flg & SYS_OPENING_MOVIE) {
    G.System_flg &= ~SYS_OPENING_MOVIE;
    Title_bg_reload();
    Fade_set(0x100, 0, 7, 1);
    Fade_adjust(0, 0x7f80, 0, 0);
    Ti.Lic_y = 0xf0;
    Ti.Sub_rtn0 = TI_MAIN_RESET;
  } else {
    Bg_set_mode(0, 0);
    Title_bg_reload();
    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, 0x7c00, 0, 0);
    Ti.Add = -0x400;
    Ti.Kido = 0x7c00;
    Ti.Sub_rtn0 = TI_MAIN_SELECT;
  }
  Moji_set_work();
  Ti.Main_rtn++;
}

void Title_main(void) {
  Gfx_sprite_reset();
  Title_main_tbl[Ti.Sub_rtn0]();
}

void Title_main_game(void) {
  Task_lchain(LD_TASK_GAME);
}

void Title_main_wait(void) {
  Ti.Kido += Ti.Add;
  Fade_set(0x200, 0, 7, 1);
  Fade_adjust(0, Ti.Kido, 0, 0);
  if (Fade_status(0)) {
    Ti.Add = 0;
    Ti.Kido = -1;
  }
  if ((G.Padd1_trg & PAD_BUTTONS) || Fade_status(0)) {
    if (G.Padd1_trg & PAD_BUTTONS) {
      Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
    }
    Ti.Add = -0x1000;
    Ti.Timer = 0;
    Ti.Sub_rtn0 = TI_MAIN_SELECT;
    Ti.Sub_rtn1 = TI_SEL_MENU;
    Ti.Sub_rtn2 = TI_STEP_INIT;
  }
  Moji_License();
}

void Title_main_reset(void) {
  switch (Ti.Sub_rtn1) {
    case 0:
      Bg_set_mode(0, 0);
      Ti.Box_kido = 0x36;
      Ti.Lic_drop = 0x16;
      Ti.Lic_y = 0;
      Ti.Sub_rtn1 = 1;
    case 1:
      Ti.Sub_rtn0 = TI_MAIN_SELECT;
      Ti.Sub_rtn1 = TI_SEL_MENU;
      break;
    case 2:
      Ti.Sub_rtn0 = TI_MAIN_SELECT;
      Ti.Sub_rtn1 = TI_SEL_MENU;
      break;
  }
  Title_box_disp();
}

void Title_main_select(void) {
  Ti.Kido += Ti.Add;
  Fade_set(0x200, 0, 7, 1);
  Fade_adjust(0, Ti.Kido, 0, 0);
  if (Fade_status(0)) {
    Ti.Add = 0;
    Ti.Kido = -1;
  }
  Ti.Timer++;
  if ((ushort)Ti.Timer >= 1800) {
    if ((ushort)Ti.Timer == 1800) {
      Ti.Add = 0x100;
      Ti.Kido = 0;
    } else if (Fade_status(0)) {
      Fade_set(0x200, 0, 7, 1);
      Fade_adjust(0, 0x7fff, 0, 0);
      G.System_flg |= SYS_DEMO;
      if (G.Dummy8[2] & 1) {
        G.Status_flg |= STAT_CLAIRE;
      } else {
        G.Status_flg &= ~STAT_CLAIRE;
      }
      File_read(Pdemo_file_tbl[G.Dummy8[2]], (ulong)&Game.Rs_stage_no, 0x80000000, (ulong)"PDEM_DAT");
      if (++G.Dummy8[2] >= 6) {
        G.Dummy8[2] = 0;
      }
      Ti.Sub_rtn0 = TI_MAIN_GAME;
    }
    if (G.Padd1_trg & PAD_BUTTONS) {
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      Ti.Timer = 0;
      Ti.Add = -0x1000;
      Ti.Sub_rtn2 = TI_STEP_INIT;
    }
  } else {
    if (G.Padd1_trg) {
      Ti.Timer = 0;
    }
    switch (Ti.Sub_rtn1) {
      case TI_SEL_MENU:
        Title_sel_menu();
        break;
      case TI_SEL_MODE:
        Title_sel_mode();
        break;
      case TI_SEL_SOUND:
        Title_sel_sound();
        break;
      case TI_SEL_PLAYER:
        Title_sel_player();
        break;
      case TI_SEL_GORE:
        Title_sel_gore();
        break;
      case TI_SEL_BLOOD:
        Title_sel_blood();
        break;
      case TI_SEL_START:
        Ti.Sub_rtn0 = Ti.Sel_mode + TI_MAIN_LOAD;
        if (Ti.Sub_rtn0 != TI_MAIN_OPTION) {
          Snd_se_stad(SE_BIT(SE_CORE, 0, 0), 0);
          Fade_set(0x100, -0x800, 7, 1);
          while (!Fade_status(0)) {
            Moji_Sel();
            Title_lic_disp();
            Task_sleep(1);
          }
          Fade_set(0x200, 0x800, 7, 1);
          Fade_adjust(0, 0x200, 0x1085, 0);
          while (!Fade_status(0)) {
            Moji_Sel();
            Title_lic_disp();
            Task_sleep(1);
          }
        } else {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Fade_set(0x200, 0x1800, 7, 1);
          Fade_adjust(0, 0x200, 0x1085, 0);
          while (!Fade_status(0)) {
            Title_lic_disp();
            Moji_Sel();
            Task_sleep(1);
          }
        }
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7fff, 0xffff, 0);
        Task_sleep(1);
      case TI_SEL_RANDOM:
        Title_sel_random();
        break;
    }
  }
  Moji_License();
}

void Moji_Sel(void) {
  Moji_License();
  if (Ti.Sel_mode == TI_ROW_NEW_GAME) {
    Moji_Game_mode(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1b, 0);
  } else {
    Moji_SelectMode(Ti.Cur, Ti.Cur, 0, 0);
  }
}

void Init_tbl_load(void) {
  GLOBAL *pG = &G;
  uchar *p;
  uchar *pBuf;
  uchar Flg;

  p = pRoom_buf;
  pG->pFree_work = p;
  pBuf = (uchar *)(((ulong)p + 7) & ~7);
  File_read(0x1f94, pBuf, 0, "Init tbl");
  Flg = pG->Option_flg;
  pBuf += pG->Dummy8[1] * sizeof(B2_SAVE);
  __builtin_memcpy(&pG->Card_head, pBuf, sizeof(B2_SAVE));
  G.Option_flg = Flg;
}

void Title_sel_menu(void) {
  G.System_flg &= ~SYS_EASY;
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Disp_cnt = 0;
      Ti.Sub_rtn2 = 1;
    case 1:
      if (G.System_flg & SYS_PAD_REPEAT) {
        if ((G.Padd1 & PAD_DOWN) && Ti.Cur < TI_ROW_OPTION) {
          Ti.Cur++;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1 & PAD_UP) && Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      Moji_SelectMode(Ti.Cur, 0, 0, 0);
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        switch (Ti.Cur) {
          case TI_ROW_LOAD:
            Ti.Sel_mode = TI_ROW_LOAD;
            Ti.Sub_rtn1 = TI_SEL_START;
            Ti.Sub_rtn2 = TI_STEP_INIT;
            Rumble_pulse(7, 0);
            Rumble_set(9, 0xff, 0);
            Rumble_ramp(4, 0xff, 0x3c, 10);
            break;
          case TI_ROW_NEW_GAME:
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            Ti.Cur = 0;
            Ti.Sub_rtn1 = TI_SEL_MODE;
            Ti.Sub_rtn2 = TI_STEP_INIT;
            Ti.Rookie_cnt = 0;
            break;
          case TI_ROW_OPTION:
            Ti.Sel_mode = TI_ROW_OPTION;
            Ti.Sub_rtn1 = TI_SEL_START;
            Ti.Sub_rtn2 = TI_STEP_INIT;
            break;
        }
      }
      break;
  }
}

void Title_sel_mode(void) {
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_mode_dir = 0;
      Rookie_flg_bak = Ti.Rookie_flg;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && Ti.Rookie_flg == 1) {
          Ti.Rookie_flg = 0;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && !Ti.Rookie_flg) {
          Ti.Rookie_flg = 1;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
        Ti.Rookie_flg = Rookie_flg_bak;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        if (Ti.Cur == 1) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Sub_rtn2 = TI_STEP_CLOSE;
          Ti.Rookie_flg = 0;
        } else {
          if (Ti.Rookie_flg == 1) {
            G.System_flg |= SYS_EASY;
          }
          Ti.Sel_mode = TI_ROW_NEW_GAME;
          Ti.Sub_rtn1 = TI_SEL_PLAYER;
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Rumble_pulse(7, 0);
          Rumble_set(9, 0xff, 0);
          Rumble_ramp(4, 0xff, 0x3c, 10);
        }
      }
      break;
    case TI_STEP_CLOSE:
      Title_mode_dir = 1;
      Ti.Disp_cnt = 0;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_NEW_GAME;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Rookie(Ti.Cur);
  Moji_SelectMode(1, 1, 0x1b, Title_mode_dir);
}

void Title_sel_player(void) {
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Title_sel_val = 0;
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_player_dir = 0;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && Title_sel_val) {
          Title_sel_val--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && !Title_sel_val) {
          Title_sel_val = 1;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        if (Ti.Cur == 1) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Sub_rtn2 = TI_STEP_CLOSE;
          Ti.Rookie_flg = 0;
        } else {
          Ti.Sel_mode = TI_ROW_NEW_GAME;
          if (Sram_word_get(pZbuf) & SRAM_FLG_B_CLEAR) {
            Ti.Sub_rtn1 = TI_SEL_RANDOM;
          } else {
            Ti.Sub_rtn1 = TI_SEL_GORE;
          }
          if (Title_sel_val & 1) {
            G.Status_flg |= STAT_CLAIRE;
          } else {
            G.Status_flg &= ~STAT_CLAIRE;
          }
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        }
      }
      break;
    case TI_STEP_CLOSE:
      Title_player_dir = 1;
      Ti.Disp_cnt = 0;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_NEW_GAME;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Player(Ti.Cur);
  Moji_SelectMode(1, 1, 0x1b, Title_player_dir);
}

void Title_sel_random(void) {
  float x;
  long n;

  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Title_sel_val = 0;
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_random_dir = 0;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && Title_sel_val) {
          Title_sel_val--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && !Title_sel_val) {
          Title_sel_val = 1;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        if (Ti.Cur == 1) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Sub_rtn2 = TI_STEP_CLOSE;
          Ti.Rookie_flg = 0;
        } else {
          Ti.Sel_mode = TI_ROW_NEW_GAME;
          Ti.Sub_rtn1 = TI_SEL_GORE;
          G.Option_flg &= (OPT_BLOOD_MASK | OPT_VIOLENCE_MASK);
          if (Title_sel_val & 1) {
            Rand_seed = osGetCount() * 1103515245 + 12345;
            x = (double)(((Rand_seed >> 16) & 0x7fff) % 32767) / 32767.0 * 14.0 + 1.0;
            n = Round_f(x);
            G.Option_flg |= n << OPT_RANDOM_SHIFT;
          }
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        }
      }
      break;
    case TI_STEP_CLOSE:
      Title_random_dir = 1;
      Ti.Disp_cnt = 0;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_NEW_GAME;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Random(Ti.Cur);
  Moji_SelectMode(1, 1, 0x1b, Title_random_dir);
}

void Title_sel_gore(void) {
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_gore_dir = 0;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
      G.Option_flg &= ~OPT_VIOLENCE_MASK;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && (G.Option_flg & OPT_VIOLENCE_MASK)) {
          G.Option_flg = (G.Option_flg & ~OPT_VIOLENCE_MASK) |
              ((G.Option_flg & OPT_VIOLENCE_MASK) - (1 << OPT_VIOLENCE_SHIFT));
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && ((G.Option_flg & OPT_VIOLENCE_MASK) >> OPT_VIOLENCE_SHIFT) < 2) {
          G.Option_flg = (G.Option_flg & ~OPT_VIOLENCE_MASK) |
              ((((G.Option_flg & OPT_VIOLENCE_MASK) >> OPT_VIOLENCE_SHIFT) + 1) << OPT_VIOLENCE_SHIFT);
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        if (Ti.Cur == 1) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Sub_rtn2 = TI_STEP_CLOSE;
          Ti.Rookie_flg = 0;
        } else {
          Ti.Sel_mode = TI_ROW_NEW_GAME;
          Ti.Sub_rtn1 = TI_SEL_BLOOD;
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        }
      }
      break;
    case TI_STEP_CLOSE:
      Title_gore_dir = 1;
      Ti.Disp_cnt = 0;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_NEW_GAME;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Gore(Ti.Cur);
  Moji_SelectMode(1, 1, 0x1b, Title_gore_dir);
}

void Title_sel_blood(void) {
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_blood_dir = 0;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
      G.Option_flg &= ~OPT_BLOOD_MASK;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && (G.Option_flg & OPT_BLOOD_MASK)) {
          G.Option_flg = (G.Option_flg & ~OPT_BLOOD_MASK) | ((G.Option_flg & OPT_BLOOD_MASK) - 1);
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && (G.Option_flg & OPT_BLOOD_MASK) < 2) {
          G.Option_flg = (G.Option_flg & ~OPT_BLOOD_MASK) | ((G.Option_flg & OPT_BLOOD_MASK) + 1);
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        if (Ti.Cur == 1) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Sub_rtn2 = TI_STEP_CLOSE;
          Ti.Rookie_flg = 0;
        } else {
          G.System_flg |= SYS_NEW_GAME;
          if (Ti.Rookie_flg == 1) {
            G.System_flg |= SYS_EASY;
          }
          Ti.Sel_mode = TI_ROW_NEW_GAME;
          Ti.Sub_rtn1 = TI_SEL_START;
          G.Kage_rgb = Kage_rgb_tbl[G.Option_flg & OPT_BLOOD_MASK];
          G.Blood_rgb = Blood_rgb_tbl[G.Option_flg & OPT_BLOOD_MASK];
        }
      }
      break;
    case TI_STEP_CLOSE:
      Title_blood_dir = 1;
      Ti.Disp_cnt = 0;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_NEW_GAME;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Game_mode(Ti.Cur);
  Moji_SelectMode(1, 1, 0x1b, Title_blood_dir);
}

void Title_sel_sound(void) {
  switch (Ti.Sub_rtn2) {
    case TI_STEP_INIT:
      Ti.Moji_kido = 0x80;
      Ti.Disp_add = 2;
      Ti.Moji_move_cnt = 0;
      Ti.Moji_kido2 = 0;
      Ti.Disp_cnt = 0;
      Title_sound_dir = 0;
      Ti.Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
      Ti.Moji_kido -= 0x10;
      Ti.Moji_kido2 += 0x10;
      if (++Ti.Moji_move_cnt == 8) {
        Ti.Moji_kido = 0;
        Ti.Moji_kido2 = 0x80;
        Ti.Sub_rtn2++;
      }
      break;
    case TI_STEP_INPUT:
      if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
        Ti.Cur++;
        Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
      }
      if (G.Padd1_trg & PAD_UP) {
        if (Ti.Cur) {
          Ti.Cur--;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (!Ti.Cur) {
        if ((G.Padd1_trg & PAD_LEFT) && G.Sound_mode) {
          G.Sound_mode = SOUND_STEREO;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((G.Padd1_trg & PAD_RIGHT) && !G.Sound_mode) {
          G.Sound_mode = SOUND_MONO;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      Ti.Disp_cnt += Ti.Disp_add;
      if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
        Ti.Disp_add *= -1;
      }
      if (G.Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
        G.Sound_mode = Ti.Stereo_bak;
      }
      if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
        Snd_set_mono(G.Sound_mode);
        if (!Ti.Cur) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        } else {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        }
        Ti.Sub_rtn2 = TI_STEP_CLOSE;
      }
      break;
    case TI_STEP_CLOSE:
      Ti.Disp_cnt = 0;
      Title_sound_dir = 1;
      Ti.Moji_kido += 0x10;
      Ti.Moji_kido2 -= 0x10;
      if (--Ti.Moji_move_cnt == 0) {
        Ti.Moji_kido = 0x80;
        Ti.Moji_kido2 = 0;
        Ti.Cur = TI_ROW_OPTION;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        Ti.Sub_rtn2 = TI_STEP_INIT;
      }
      break;
  }
  Moji_Sound(Ti.Cur);
  Moji_SelectMode(2, 2, 0x2f, Title_sound_dir);
}

void Title_main_load(void) {
  G.System_flg |= SYS_CARD_LOAD;
  Main.Scrl_type = 0;
  Task_lexecute(1, LD_TASK_MEM_CARD);
  Task_sleep(1);
  Main.Scrl_type = 1;
  G.Kage_rgb = Kage_rgb_tbl[G.Option_flg & OPT_BLOOD_MASK];
  G.Blood_rgb = Blood_rgb_tbl[G.Option_flg & OPT_BLOOD_MASK];
  if (G.System_flg & SYS_CARD_LOAD) {
    G.System_flg &= ~SYS_CARD_LOAD;
    if (G.System_flg & SYS_SURVIVOR) {
      Ti.Main_rtn = TI_RTN_SURVIVOR_INIT;
    } else {
      Title_bg_reload();
      Ti.Main_rtn = TI_RTN_INIT;
    }
  } else {
    G.System_flg &= ~SYS_NEW_GAME;
    Ti.Sub_rtn0 = TI_MAIN_GAME;
  }
}

void Title_main_option(void) {
  G.System_flg |= SYS_CONFIG;
  Task_lexecute(1, LD_TASK_CONFIG);
  Task_sleep(1);
  Main.Scrl_type = 1;
  G.System_flg &= ~SYS_CONFIG;
  Title_bg_reload();
  Ti.Main_rtn = TI_RTN_INIT;
}

void Title_main_information(void) {
}

void Survivor_title_init(void) {
  Main.Vloop = 0;
  if (G.System_flg & SYS_TOFU) {
    Snd_sys_core_set(0x13, 0);
    Tex_load_buf(pMoji_tex_end, Moji_tex2, 0x14cd, 1);
  } else {
    Snd_sys_core_set(0x12, 0);
    Tex_load_buf(pMoji_tex_end, Moji_tex2, 0x14ce, 1);
  }
  Main.Scrl_type = 1;
  Fade_set(0x203, 0, 7, 0);
  Fade_adjust(3, 0x7c00, 0, 0);
  View_fit(0);
  Bg_request((G.System_flg & SYS_TOFU) ? 0x14bc : 0x14bb);
  Moji_set_work();
  Ti.Disp_add = 2;
  Ti.Cur = 0;
  Ti.Add = 0;
  Ti.Kido = 0;
  Ti.Disp_cnt = 0;
  Ti.Sub_rtn0 = TI_SURV_FADE_IN;
  Ti.Sub_rtn1 = 0;
  Ti.Sub_rtn2 = 0;
  Ti.Moji_kido = 0;
  Ti.Moji_kido2 = 0;
  Ti.Lic_y = 0xf0;
  Ti.Box_kido = 0;
  Ti.Lic_drop = -1;
  Ti.Main_rtn++;
  Bg_set_mode(0, 0);
  Fade_off(0);
}

void Survivor_title_main(void) {
  Survivor_title_tbl[Ti.Sub_rtn0]();
}

void Survivor_title_fade_in(void) {
  Fade_adjust(3, 0x7c00, 0, 0);
  switch (Ti.Sub_rtn1) {
    case 0:
      Ti.Moji_kido += 2;
      Moji_Survivor_title(0, Ti.Moji_kido, 0);
      if ((char)Ti.Moji_kido < 0) {
        Ti.Moji_kido = 0x80;
        Ti.Sub_rtn1++;
      }
      break;
    case 1:
      Ti.Moji_kido2++;
      Moji_Survivor_title(Ti.Moji_kido2, 0x80, 0);
      if ((char)Ti.Moji_kido2 < 0) {
        Ti.Moji_kido2 = 0x80;
        Ti.Add = -0x100;
        Ti.Kido = 0x5a00;
        Ti.Sub_rtn1++;
      }
      break;
    case 2:
      Moji_Survivor_title(0x80, 0x80, 0);
      Ti.Kido += Ti.Add;
      Fade_adjust(3, Ti.Kido, 0, 0);
      if (Fade_status(3)) {
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        Ti.Add = 0;
        Ti.Kido = -1;
        Ti.Sub_rtn0 = TI_SURV_SEL;
      }
      break;
  }
  if (G.Padd1_trg & PAD_BUTTONS) {
    Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
    Ti.Add = -0x1000;
    Ti.Sub_rtn0++;
    if (Ti.Kido == 0) {
      Ti.Kido = 0x5a00;
    }
  }
}

void Survivor_title_sel(void) {
  Ti.Kido += Ti.Add;
  Fade_adjust(3, Ti.Kido, 0, 0);
  if (Fade_status(3)) {
    Ti.Add = 0;
    Ti.Kido = -1;
  }
  if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
    if (Fade_status(3)) {
      if (!Ti.Cur) {
        Ti.Main_rtn = TI_RTN_MAIN;
        Ti.Sub_rtn0 = TI_MAIN_GAME;
        G.System_flg |= SYS_NEW_GAME;
        Snd_se_stad(SE_BIT(SE_CORE, 0, 0), 0);
        Fade_set(0x100, -0x800, 7, 1);
        while (!Fade_status(0)) {
          Moji_Survivor_title(0x80, 0x80, 1);
          Moji_Survivor_sel();
          Task_sleep(1);
        }
        Fade_set(0x200, 0x80, 7, 1);
      } else {
        Ti.Main_rtn = TI_RTN_INIT;
        G.Option_flg = 0;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        G.System_flg &= ~SYS_SURVIVOR;
        G.System_flg &= ~SYS_TOFU;
        Fade_set(0x200, 0x1800, 7, 1);
      }
      Fade_adjust(0, 0x200, 0x1085, 0);
      while (!Fade_status(0)) {
        Moji_Survivor_title(0x80, 0x80, 1);
        Moji_Survivor_sel();
        Task_sleep(1);
      }
      Fade_set(0x200, 0, 7, 1);
      Fade_adjust(0, 0x7fff, 0xffff, 0);
      Task_sleep(1);
      if (Ti.Cur) {
        Snd_sys_core_set(0x11, 0);
      }
      Title_bg_reload();
      return;
    }
    Ti.Add = -0x1000;
  }
  Ti.Disp_cnt += Ti.Disp_add;
  if (Ti.Disp_cnt == 0 || Ti.Disp_cnt > 48) {
    Ti.Disp_add *= -1;
  }
  if ((G.Padd1_trg & PAD_UP) && Ti.Cur == 1) {
    Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
    Ti.Cur = 0;
  }
  if ((G.Padd1_trg & PAD_DOWN) && !Ti.Cur) {
    Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
    Ti.Cur = 1;
  }
  Ti.Moji_kido += 0x10;
  if ((char)Ti.Moji_kido < 0) {
    Ti.Moji_kido = 0x80;
  }
  Ti.Moji_kido2 += 0x10;
  if ((char)Ti.Moji_kido2 < 0) {
    Ti.Moji_kido2 = 0x80;
  }
  Moji_Survivor_title(Ti.Moji_kido2, Ti.Moji_kido, 0);
  Moji_Survivor_sel();
}

void Title_info_sel(void) {
  long Rtn, Cur, Y, Sel, Cnt, i;
  B2_BOX *p;

  Task_suspend(0);
  Fade_set(0x200, 0x555, 7, 0);
  Fade_adjust(0, 0, 0, 0);
  while (!Fade_status(0)) {
    Task_sleep(1);
  }
restart:
  Fade_set(0x200, -0x554, 7, 0);
  Fade_adjust(0, 0, 0, 0);
  Cur = 0;
  Y = 0;
  Rtn = 0;
  Sel = 0;
  while (1) {
    switch (Rtn) {
      case 0:
        if (Fade_status(0)) {
          Rtn = 1;
        }
        break;
      case 1:
        Cnt = 8;
        if (!Cur && (G.Padd1_trg & PAD_RIGHT)) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          Rtn = 2;
        }
        if (Cur == 1 && (G.Padd1_trg & PAD_LEFT)) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          Rtn = 3;
        }
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          if (!Cur) {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            Sel = 1;
          } else {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            Sel = 2;
          }
          Rtn = 4;
        }
        if (G.Key_trg & KEY_CANCEL) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Ti.Main_rtn = TI_RTN_INIT;
          Rtn = 4;
        }
        break;
      case 2:
        Cur = 1;
        Y = 0x94 - Cnt * 0x94 * Cnt * Cnt * Cnt / 4096;
        if (--Cnt < 0) {
          Rtn = 0;
        }
        break;
      case 3:
        Cur = 0;
        Y = Cnt * 0x94 * Cnt * Cnt * Cnt / 4096;
        if (--Cnt < 0) {
          Rtn = 0;
        }
        break;
      case 4:
        Fade_set(0x200, 0x555, 7, 0);
        Fade_adjust(0, 0, 0, 0);
        Rtn = 5;
      case 5:
        if (Fade_status(0)) {
          Bg_set_mode(2, 1);
          switch (Sel) {
            case 1:
              Rtn = 6;
              break;
            case 2:
              G.System_flg |= SYS_SURVIVOR;
            case 0:
              Task_signal(0);
              Task_exit();
              break;
          }
        }
        break;
      case 6:
        while (G.System_flg & SYS_MOVIE) {
          Task_sleep(1);
        }
        Bg_set_mode(0, 0);
        Fade_adjust(0, 0x7fff, 0xffff, 0);
        goto restart;
    }
    Frame[0].w = Y + 0x14;
    Frame[1].x = Y + 0x98;
    Frame[1].w = 0xa8 - Y;
    for (i = 0, p = Frame; i < 2; i++) {
      G.pOt1 = Gfx_fill_box(G.pOt1, p++);
    }
    Task_sleep(1);
  }
}

void Moji_set_work(void) {
  ulong j, i;
  SPRT *p;

  pMoji_work_tbl = Moji_work_tbl;
  for (j = 0; j < 2; j++) {
    for (i = 0; i < 52; i++) {
      p = &Ti.Moji[i][j];
      SET_RGBC(p, 0, 0x80, 0x80, 0x80);
      p->code = 0;
      p->pImg = Moji_tex;
      p->x0 = pMoji_work_tbl[i].x;
      p->y0 = pMoji_work_tbl[i].y;
      p->w = pMoji_work_tbl[i].w;
      p->h = pMoji_work_tbl[i].h;
      p->u0 = pMoji_work_tbl[i].u;
      p->v0 = pMoji_work_tbl[i].v;
      if (i < 44) {
        p->clut = 0;
      } else if (i == 48) {
        p->clut = 0x140;
      } else if (i >= 49) {
        p->pImg = Moji_tex2;
        p->clut = 0;
      } else {
        p->clut = 0x100;
      }
      setSemiTrans(p, pMoji_work_tbl[i].flg);
    }
  }
  if (G.System_flg & SYS_TOFU) {
    Ti.Moji[48][0].x0 += 16;
    Ti.Moji[48][1].x0 += 16;
    Ti.Moji[48][0].y0 -= 4;
    Ti.Moji[48][1].y0 -= 4;
  }
}

void Moji_SelectMode(ulong Sel, ulong Hi, ulong Amp, ulong Dir) {
  ulong t, t3, Ofs, Rest;
  ulong k, i;
  SPRT *p;

  Gfx_sprite_reset();
  if (Dir) {
    t = Ti.Moji_move_cnt;
  } else {
    t = 8 - Ti.Moji_move_cnt;
  }
  t3 = Amp * t * t * t;
  for (k = 0; k < 3; k++) {
    Ofs = 0;
    Ofs = (t3 * t) >> 12;
    Rest = Amp - Ofs;
    for (i = 0; i < 1; i++) {
      p = &Ti.Moji[(k + 1) * 2 + i][0];
      p->y0 = pMoji_work_tbl[k * 2 + 2 + i].y;
      p->r0 = p->g0 = p->b0 = 0x80;
      if (Ti.Moji_move_cnt) {
        if (k == Hi) {
          if (Dir) {
            p->y0 -= Ofs;
          } else {
            p->y0 -= Rest;
          }
        } else {
          p->r0 = p->g0 = p->b0 = Ti.Moji_kido;
        }
      }
      if (k == Sel) {
        if (Ti.Moji_move_cnt == 8) {
          if (i == 0) {
            Ti.Moji[(k + 1) * 2][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[2 + k * 2 + i][G.Cbuf_id].clut = 0;
          }
        } else {
          if (i == 0) {
            Ti.Moji[(k + 1) * 2][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[2 + k * 2 + i][G.Cbuf_id].clut = 0;
          }
          p->r0 = p->g0 = p->b0 = Ti.Disp_cnt + 0x80;
        }
      } else {
        Ti.Moji[2 + k * 2 + i][G.Cbuf_id].clut = 0x100;
      }
      G.pOt1 = Gfx_sprite(G.pOt1, p, 0, 0);
    }
  }
}

void Moji_Rookie(ulong Flg) {
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[(j + 13) * 2 + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      if (Ti.Rookie_flg == 1) {
        Ti.Moji[26 + i][G.Cbuf_id].clut = 0x100;
        if (i == 0) {
          Ti.Moji[28][G.Cbuf_id].clut = 0;
        } else {
          Ti.Moji[28 + i][G.Cbuf_id].clut = 0;
        }
        Sel = 1;
      } else {
        Ti.Moji[28 + i][G.Cbuf_id].clut = 0x100;
        if (i == 0) {
          Ti.Moji[26][G.Cbuf_id].clut = 0;
        } else {
          Ti.Moji[26 + i][G.Cbuf_id].clut = 0;
        }
        Sel = 0;
      }
      Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
    } else {
      Ti.Moji[26 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[28 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[30][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 2;
    }
  }
  pM = &Ti.Moji[Sel * 2 + 26][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[(j + 13) * 2 + i][0], 0, 0);
    }
  }
}

void Moji_Player(ulong Flg) {
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[Moji_player_tbl[j] + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      switch (Title_sel_val) {
        case 0:
          Ti.Moji[14 + i][G.Cbuf_id].clut = 0x100;
          if (i == 0) {
            Ti.Moji[8][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[8 + i][G.Cbuf_id].clut = 0;
          }
          Sel = 0;
          break;
        case 1:
          Ti.Moji[8 + i][G.Cbuf_id].clut = 0x100;
          if (i == 0) {
            Ti.Moji[14][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[14 + i][G.Cbuf_id].clut = 0;
          }
          Sel = 2;
          break;
      }
      Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
    } else {
      Ti.Moji[8 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[14 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[30][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 4;
    }
  }
  pM = &Ti.Moji[Moji_player_tbl[Sel / 2]][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[Moji_player_tbl[j] + i][0], 0, 0);
    }
  }
}

void Moji_Random(ulong Flg) {
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[Moji_random_tbl[j] + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      switch (Title_sel_val) {
        case 0:
          Ti.Moji[24 + i][G.Cbuf_id].clut = 0x100;
          if (i == 0) {
            Ti.Moji[22][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[22 + i][G.Cbuf_id].clut = 0;
          }
          Sel = 0;
          break;
        case 1:
          Ti.Moji[22 + i][G.Cbuf_id].clut = 0x100;
          if (i == 0) {
            Ti.Moji[24][G.Cbuf_id].clut = 0;
          } else {
            Ti.Moji[24 + i][G.Cbuf_id].clut = 0;
          }
          Sel = 2;
          break;
      }
      Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
    } else {
      Ti.Moji[22 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[24 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[30][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 4;
    }
  }
  pM = &Ti.Moji[Moji_random_tbl[Sel / 2]][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[Moji_random_tbl[j] + i][0], 0, 0);
    }
  }
}

void Moji_Gore(ulong Flg) {
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 5; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[Moji_violence_tbl[j] + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      Ti.Moji[20 + i][G.Cbuf_id].clut = 0;
      Ti.Moji[16 + i][G.Cbuf_id].clut = 0;
      Ti.Moji[12 + i][G.Cbuf_id].clut = 0;
      Ti.Moji[10 + i][G.Cbuf_id].clut = 0;
      Sel = (G.Option_flg >> OPT_VIOLENCE_SHIFT) & 3;
    } else {
      Ti.Moji[20 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[16 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[12 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[10 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[30][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 3;
    }
  }
  pM = &Ti.Moji[Moji_violence_tbl[(ushort)(Sel + 2)]][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 2; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[Moji_violence_tbl[j] + i][0], 0, 0);
    }
  }
  for (i = 0; i < 1; i++) {
    G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[Moji_violence_tbl[((G.Option_flg >> OPT_VIOLENCE_SHIFT) & 3) + 2] + i][0], 0,
                        0);
  }
}

void Moji_Game_mode(ulong Flg) {
  SPRT Spr = {0, 0, 0, 0, 0xd9, 0x90, 0, 0, 0, Blood_tex, 0x20, 0x20};
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 4; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[Moji_blood_tbl[j] + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      Sel = 0;
      Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[18][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[18 + i][G.Cbuf_id].clut = 0x100;
      }
    } else {
      Ti.Moji[18 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[30][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[30 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 1;
    }
  }
  pM = &Ti.Moji[Moji_blood_tbl[Sel]][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 2; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[Moji_blood_tbl[j] + i][0], 0, 0);
    }
  }
  Spr.clut = (G.Option_flg & OPT_BLOOD_MASK) << 5;
  G.pOt1 = Gfx_sprite(G.pOt1, &Spr, 0, 0);
}

void Moji_Sound(ulong Flg) {
  ulong i;
  ulong j;
  ulong Sel;
  SPRT *pM;

  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[(j + 16) * 2 + i][0];
      pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2;
    }
  }
  for (i = 0; i < 1; i++) {
    if (Flg == 0) {
      if (G.Sound_mode) {
        Ti.Moji[32 + i][G.Cbuf_id].clut = 0x100;
        if (i == 0) {
          Ti.Moji[34][G.Cbuf_id].clut = 0;
        } else {
          Ti.Moji[34 + i][G.Cbuf_id].clut = 0;
        }
        Sel = 1;
      } else {
        if (i == 0) {
          Ti.Moji[32][G.Cbuf_id].clut = 0;
        } else {
          Ti.Moji[32 + i][G.Cbuf_id].clut = 0;
        }
        Ti.Moji[34 + i][G.Cbuf_id].clut = 0x100;
        Sel = 0;
      }
      Ti.Moji[36 + i][G.Cbuf_id].clut = 0x100;
    } else {
      Ti.Moji[32 + i][G.Cbuf_id].clut = 0x100;
      Ti.Moji[34 + i][G.Cbuf_id].clut = 0x100;
      if (i == 0) {
        Ti.Moji[36][G.Cbuf_id].clut = 0;
      } else {
        Ti.Moji[36 + i][G.Cbuf_id].clut = 0x100;
      }
      Sel = 2;
    }
  }
  pM = &Ti.Moji[Sel * 2 + 32][0];
  pM->r0 = pM->g0 = pM->b0 = Ti.Moji_kido2 + Ti.Disp_cnt;
  for (j = 0; j < 3; j++) {
    for (i = 0; i < 1; i++) {
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[(j + 16) * 2 + i][0], 0, 0);
    }
  }
}

void Moji_Survivor_sel(void) {
  ulong i;
  ulong j;
  SPRT *pM;
  uchar c;

  for (j = 0; j < 2; j++) {
    for (i = 0; i < 1; i++) {
    }
  }
  for (j = 0; j < 2; j++) {
    for (i = 0; i < 1; i++) {
      pM = &Ti.Moji[i + 39 + j * 2][0];
      pM->b0 = 0x80;
      pM->g0 = 0x80;
      pM->r0 = 0x80;
      if (j == Ti.Cur) {
        if (i == 0) {
          Ti.Moji[j * 2 + 39][G.Cbuf_id].clut = 0;
        } else {
          Ti.Moji[j * 2 + 39 + i][G.Cbuf_id].clut = 0;
        }
        c = Ti.Disp_cnt + 0x80;
        pM->b0 = c;
        pM->g0 = c;
        pM->r0 = c;
      } else {
        Ti.Moji[j * 2 + 39 + i][G.Cbuf_id].clut = 0x100;
      }
      G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[i + 39 + j * 2][0], 0, 0);
    }
  }
}

void Moji_Survivor_title(ulong c, ulong c2, ulong Flg) {
  ulong i;

  for (i = 0; i < 4; i++) {
    Ti.Moji[i + 44][0].pImg = Moji_tex2;
    Ti.Moji[i + 44][0].clut = 0;
    Ti.Moji[i + 44][0].b0 = c;
    Ti.Moji[i + 44][0].g0 = c;
    Ti.Moji[i + 44][0].r0 = c;
    if (Flg) {
      setSemiTrans(&Ti.Moji[i + 44][0], 0);
    } else {
      setSemiTrans(&Ti.Moji[i + 44][0], 1);
    }
    G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[i + 44][0], 0, 0);
  }
  Ti.Moji[48][0].pImg = Moji_tex2;
  Ti.Moji[48][0].clut = 0x200;
  Ti.Moji[48][0].b0 = c2;
  Ti.Moji[48][0].g0 = c2;
  Ti.Moji[48][0].r0 = c2;
  G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[48][0], 0, 0);
}

void Moji_PressAnyKey(ulong c) {
  ulong i;

  for (i = 0; i < 1; i++) {
    Ti.Moji[i][0].b0 = c;
    Ti.Moji[i][0].g0 = c;
    Ti.Moji[i][0].r0 = c;
    G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[i][0], 0, 0);
  }
}

void Moji_License(void) {
  G.pOt1 = Gfx_sprite(G.pOt1, Ti.Moji[43], 0, 0);
  Moji_Sample();
}

void Title_lic_disp(void) {
  long t;
  short y;

  if (Ti.Box_kido) {
    Ti.Box_kido -= 2;
  }
  if (Ti.Lic_drop >= 0) {
    Ti.Lic_drop--;
    t = Ti.Lic_drop;
    Ti.Lic_y = t * 46 * t / 484 - 46;
  }
  y = Ti.Lic_y + 0x4c;
  Ti.Moji[49][0].y0 = y;
  Ti.Moji[50][0].y0 = y;
  Ti.Moji[51][0].y0 = y;
  G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[49][0], 0, 0);
  G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[50][0], 0, 0);
  G.pOt1 = Gfx_sprite(G.pOt1, &Ti.Moji[51][0], 0, 0);
}

void Moji_Sample(void) {
  G.pOt1 = Gfx_sprite(G.pOt1, Ti.Moji[38], 0, 0);
}

void Title_box_disp(void) {
  B2_ITEM2 *p = Title_box_tbl;
  uchar c = Ti.Box_kido;

  p[1].r0 = c;
  p[1].g0 = c;
  p[1].b0 = c;
  p[0].r0 = c;
  p[0].g0 = c;
  p[0].b0 = c;
  if (Ti.Box_kido > 0) {
    G.pOt1 = Gfx_fill_box(G.pOt1, p);
    p++;
    G.pOt1 = Gfx_fill_box(G.pOt1, p);
  }
}

void Title_game_init(void) {
  GLOBAL *pG;

  Game.Doordemo_flg = DOORDEMO_ENTER;
  Main.Scrl_type = 0;
  pG = &G;
  Bg_set_mode(2, 1);
  if (pG->Status_flg & STAT_CLAIRE) {
    pG->Dummy8[1] = SCENARIO_CLAIRE_A;
  } else {
    pG->Dummy8[1] = SCENARIO_LEON_A;
  }
  if (G.Status_flg & STAT_SCENARIO_B) {
    G.Dummy8[1]++;
  }
  if (G.System_flg & SYS_SURVIVOR) {
    G.Status_flg |= STAT_SURVIVOR;
    G.Dummy8[1] = SCENARIO_SURVIVOR;
  }
  if (!(G.System_flg & (SYS_DEMO | SYS_SURVIVOR))) {
    Task_lexecute(1, LD_TASK_MOVIE);
    Task_sleep(1);
  }
  G.Status_flg |= STAT_STATUS_LOCK;
  if (G.System_flg & SYS_NEW_GAME) {
    if (G.System_flg & SYS_EASY) {
      G.Status_flg |= STAT_ROOKIE;
    }
    Init_tbl_load();
    if (G.System_flg & SYS_SURVIVOR) {
      pG->Stage_no = 2;
      pG->Room_no = 4;
      pG->Player.Sca_old_x = -0x1cff;
      pG->Player.Old_x = -0x1cff;
      pG->Player.Pos_x = -0x1cff;
      pG->Player.Sca_old_z = -0x5fac;
      pG->Player.Old_z = -0x5fac;
      pG->Player.Pos_z = -0x5fac;
      pG->Player.Cdir_y = 0x800;
      pG->Player.Ground = 0;
      pG->Player.Pos_y = 0;
      pG->Player.nFloor = 0;
      pG->Cut_no = 3;
      if (G.System_flg & SYS_TOFU) {
        pG->Player.Id = 13;
        pG->Player.Life = 400;
      } else {
        pG->Player.Id = 12;
        pG->Player.Life = 200;
      }
    } else {
      if (!(G.Status_flg & STAT_SCENARIO_B)) {
        pG->Stage_no = 0;
        pG->Room_no = 0;
        pG->Player.Sca_old_x = 0x4972;
        pG->Player.Old_x = 0x4972;
        pG->Player.Pos_x = 0x4972;
        pG->Player.Sca_old_z = -0xc5c;
        pG->Player.Old_z = -0xc5c;
        pG->Player.Pos_z = -0xc5c;
        pG->Player.Ground = 0;
        pG->Player.Pos_y = 0;
        pG->Player.Cdir_y = 0x800;
        pG->Player.nFloor = 0;
        pG->Cut_no = 0;
        pG->Partner_life = 200;
        pG->Partner_poison = 0;
      } else {
        pG->Room_no = 4;
        pG->Stage_no = 0;
        pG->Player.Sca_old_x = -0x4600;
        pG->Player.Old_x = -0x4600;
        pG->Player.Pos_x = -0x4600;
        pG->Player.Sca_old_x = -0x54da;
        pG->Player.Old_z = -0x54da;
        pG->Player.Pos_z = -0x54da;
        pG->Player.Ground = 0;
        pG->Player.Pos_y = 0;
        pG->Player.Cdir_y = 400;
        pG->Player.nFloor = 0;
        pG->Cut_no = 0;
        pG->Partner_life = 200;
        pG->Partner_poison = 0;
      }
      pG->Player.Id = 0;
      if (G.Status_flg & STAT_CLAIRE) {
        pG->Player.Id = 1;
      }
      G.Pl_life = 200;
      pG->Player.Life = 200;
    }
    pG->Player.Poison_timer = 0;
    pG->Player.Poison_down = 0;
    File2_keep_flg = 0;
    G.Key_idx = Main.Key_idx;
    Status_init();
  } else {
    if (G.System_flg & SYS_DEMO) {
      G.System_flg &= ~SYS_EASY;
      G.Status_flg &= ~STAT_ROOKIE;
      pG->Stage_no = Game.Rs_stage_no;
      pG->Room_no = Game.Rs_room_no;
      pG->Cut_no = Game.Rs_cut_no;
      pG->Equip_id = Game.Rs_equip_id;
      St.Equip_item_id = pG->Equip_id;
      pG->Equip_no = Game.Rs_equip_no;
      St.Equip_item_no = pG->Equip_no;
      pG->Player.Id = Game.Rs_pl_id;
      pG->Player.Pos_x = Game.Rs_pos_x;
      pG->Player.Pos_y = Game.Rs_pos_y;
      pG->Player.Pos_z = Game.Rs_pos_z;
      pG->Player.Cdir_y = Game.Rs_cdir_y;
      pG->Player.nFloor = Game.Rs_pos_y / -1800;
      pG->Max_item_num = 8;
      *(B2_ITEM_WORKS *)G.Item_work = *(B2_ITEM_WORKS *)Game.Rs_item_work;
      Game.Key_idx_save = G.Key_idx;
      G.Key_idx = Game.Rs_key_idx;
      G.Pl_life = 200;
      pG->Player.Life = 200;
      Main.Pdemo_skip = 0;
    } else {
      pG->Player.Id = pG->Pl_id;
      pG->Player.Pos_x = pG->Pl_pos_x;
      pG->Player.Pos_y = pG->Pl_pos_y;
      pG->Player.Pos_z = pG->Pl_pos_z;
      pG->Player.Cdir_y = pG->Pl_dir;
      pG->Player.nFloor = pG->Pl_pos_y / -1800;
      pG->Player.Life = pG->Pl_life;
    }
    G.Room_no_old = 0xff;
  }
  St_reset();
  switch (G.Dummy8[1]) {
    case SCENARIO_LEON_A:
    case SCENARIO_LEON_B:
      Snd_sys_core_set(0, 0);
      break;
    case SCENARIO_CLAIRE_A:
    case SCENARIO_CLAIRE_B:
      Snd_sys_core_set(1, 0);
      break;
    case SCENARIO_SURVIVOR:
      Snd_sys_core_set((G.System_flg & SYS_TOFU) ? 13 : 12, 0);
      break;
  }
  Snd_sys_init_sub2();
  Esp_init_C();
  Em_move_tbl_set();
  Set_stage();
  pG->pEnemy[0] = (ENEMY_WORK *)&pG->Player;
  pG->Player.Be_flg = 1;
  pG->pFree_work = pG->pFree_work_head;
  Player_set((ENEMY_WORK *)&pG->Player);
  Spl_set();
  Kage_work_init();
  Sce_test_init();
  Set_room();
  G.System_flg |= SYS_GAME;
  pG->Game_time_offset = VSync(-1);
  Main.Vloop = 2;
  Bg_set_mode(0, 0);
  Main.Bg_chg_flg = 1;
  Cut_change(pG->Cut_no);
  Cut_check(1);
}
