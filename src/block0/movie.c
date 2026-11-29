#include "common/common.h"

#define MOVIE_PIX_SIZE (SCR_W * SCR_H)
#define MOVIE_CLUT_SIZE 0x200
#include "block0/n64gfx.h"

extern long pZbuf;

extern uchar *pRoom_bgm;

void Xa_stop(void);

void Snd_room_bgm_start(void);

void Bg_reset(void);

typedef struct {
  uchar Flg;
  uchar Attr;
  uchar unk_02;
  uchar Spr_no;
  short unk_04[2];
  long Rgb;
} MOVIE_ITEM;

#define MOVIE_ITEMF_SHOW 0x1
#define MOVIE_ITEMF_FADE_IN 0x4
#define MOVIE_ITEMF_FADE_OUT 0x8
#define MOVIE_ITEMF_GROW 0x20
#define MOVIE_ITEMF_SHRINK 0x40

extern uchar Fade_rtn;

void Fade_adjust2(long n, short Kido, ulong Rgb, ushort *pRect);

void Xa_play(ulong mode, ulong no);

void Bg_image_set(ushort Which, ushort Fmt, TEX_HDR *p);

void Snd_bgm_vol_set(uchar Vol, uchar b);

void Init_movie_work(ulong Id);

void Movie_item_set(long a, uchar Clear);
extern void (*Movie_fade_tbl[])(void);
extern void (*Movie_script_tbl[])(void);
void Snd_vo_tbl_set(void);
void Movie_setup(void);
void Movie_draw(void);
void Movie_fade_out(void);
void Movie_exit(void);
extern SND_BGM Seq_ctr[3];
void SetGeomScreen(long h);
void *memset(void *p, long c, ulong n);

typedef struct {
  ushort Tpage;
  uchar unk_02[2];
  uchar U;
  uchar V;
  uchar Du;
  uchar Dv;
  uchar W;
  uchar H;
} MOVIE_TEX;

void Movie_fade_in(void);
void Movie_item_update(void);
void Movie_script0(void);
void Movie_script1(void);
void Movie_script2(void);
void Movie_fade_none(void);

void (*Movie_fade_tbl[4])(void) = {Movie_fade_in, Movie_fade_none, Movie_fade_out, Movie_exit};
void (*Movie_script_tbl[5])(void) = {Movie_script0, Movie_script0, Movie_script1, Movie_script2, Movie_item_update};
MOVIE_TEX Movie_spr_tbl[36] = {
  {5, {120, 0}, 0, 0, 160, 160, 160, 160},
  {6, {120, 0}, 32, 0, 159, 160, 160, 160},
  {7, {120, 0}, 64, 0, 160, 160, 160, 160},
  {8, {120, 0}, 96, 0, 159, 160, 160, 160},
  {21, {120, 192}, 0, 0, 189, 190, 200, 200},
  {10, {120, 64}, 0, 0, 160, 160, 160, 160},
  {10, {120, 64}, 0, 160, 159, 80, 160, 160},
  {11, {120, 64}, 32, 0, 160, 160, 160, 160},
  {11, {120, 64}, 32, 160, 159, 80, 160, 80},
  {22, {121, 0}, 0, 0, 189, 190, 20, 20},
  {12, {120, 128}, 64, 0, 160, 160, 160, 160},
  {12, {120, 128}, 64, 160, 160, 80, 160, 80},
  {13, {120, 128}, 96, 0, 159, 160, 160, 160},
  {13, {120, 128}, 96, 160, 159, 80, 160, 80},
  {24, {121, 64}, 0, 0, 255, 32, 255, 32},
  {24, {121, 64}, 0, 32, 255, 32, 255, 32},
  {24, {121, 64}, 0, 64, 255, 32, 255, 32},
  {24, {121, 64}, 0, 96, 255, 32, 255, 32},
  {24, {121, 64}, 0, 128, 255, 32, 255, 32},
  {24, {121, 64}, 0, 160, 255, 32, 255, 32},
  {24, {121, 64}, 0, 192, 255, 32, 255, 32},
  {25, {121, 64}, 0, 0, 255, 32, 255, 32},
  {25, {121, 64}, 0, 32, 255, 32, 255, 32},
  {25, {121, 64}, 0, 64, 255, 32, 255, 32},
  {25, {121, 64}, 0, 96, 255, 32, 255, 32},
  {25, {121, 64}, 0, 128, 255, 32, 255, 32},
  {25, {121, 64}, 0, 160, 255, 32, 255, 32},
  {25, {121, 64}, 0, 0, 255, 32, 255, 32},
  {25, {121, 64}, 0, 32, 255, 32, 255, 32},
  {25, {121, 64}, 0, 64, 255, 16, 255, 16},
  {25, {121, 64}, 0, 80, 255, 32, 255, 32},
  {25, {121, 64}, 0, 112, 255, 16, 255, 16},
  {25, {121, 64}, 0, 128, 255, 32, 255, 32},
  {25, {121, 64}, 0, 160, 255, 32, 255, 32},
  {25, {121, 64}, 0, 192, 255, 16, 255, 16},
  {25, {121, 64}, 0, 208, 255, 16, 255, 16}
};
MOVIE_ITEM Movie_item0[28] = {
  {6, 16, 16, 0, {32, 180}, 0x000000},
  {6, 16, 16, 0, {32, 180}, 0x000000},
  {0, 0, 32, 0, {0, 10}, 0x000000},
  {0, 0, 32, 1, {160, 10}, 0x000000},
  {0, 0, 32, 2, {0, 170}, 0x000000},
  {0, 0, 32, 3, {160, 170}, 0x000000},
  {6, 17, 16, 1, {32, 180}, 0x000000},
  {6, 17, 16, 1, {32, 180}, 0x000000},
  {6, 18, 16, 2, {32, 180}, 0x000000},
  {6, 18, 16, 2, {32, 180}, 0x000000},
  {0, 32, 21, 4, {160, 120}, 0x000000},
  {0, 1, 32, 5, {0, 0}, 0x000000},
  {0, 1, 32, 6, {0, 160}, 0x000000},
  {0, 1, 32, 7, {160, 0}, 0x000000},
  {0, 1, 32, 8, {160, 160}, 0x000000},
  {6, 19, 16, 3, {32, 180}, 0x000000},
  {6, 19, 16, 3, {32, 180}, 0x000000},
  {6, 20, 16, 4, {32, 180}, 0x000000},
  {6, 20, 16, 4, {32, 180}, 0x000000},
  {0, 32, 21, 9, {160, 120}, 0x000000},
  {0, 2, 32, 10, {0, 0}, 0x000000},
  {0, 2, 32, 11, {0, 160}, 0x000000},
  {0, 2, 32, 12, {160, 0}, 0x000000},
  {0, 2, 32, 13, {160, 160}, 0x000000},
  {6, 21, 16, 5, {32, 180}, 0x000000},
  {6, 21, 16, 5, {32, 180}, 0x000000},
  {6, 22, 16, 6, {32, 180}, 0x000000},
  {6, 22, 16, 6, {32, 180}, 0x000000}
};
MOVIE_ITEM Movie_item1[12] = {
  {6, 16, 16, 7, {32, 180}, 0x000000},
  {6, 16, 16, 7, {32, 180}, 0x000000},
  {6, 17, 16, 8, {32, 180}, 0x000000},
  {6, 17, 16, 8, {32, 180}, 0x000000},
  {6, 18, 16, 9, {32, 180}, 0x000000},
  {6, 18, 16, 9, {32, 180}, 0x000000},
  {6, 19, 16, 10, {32, 180}, 0x000000},
  {6, 19, 16, 10, {32, 180}, 0x000000},
  {6, 20, 16, 11, {32, 180}, 0x000000},
  {6, 20, 16, 11, {32, 180}, 0x000000},
  {6, 21, 16, 12, {32, 180}, 0x000000},
  {6, 21, 16, 12, {32, 180}, 0x000000}
};
MOVIE_ITEM Movie_item2[18] = {
  {6, 16, 16, 13, {32, 180}, 0x000000},
  {6, 16, 16, 13, {32, 180}, 0x000000},
  {6, 17, 16, 14, {32, 180}, 0x000000},
  {6, 17, 16, 14, {32, 180}, 0x000000},
  {6, 18, 16, 15, {32, 196}, 0x000000},
  {6, 18, 16, 15, {32, 196}, 0x000000},
  {6, 19, 16, 16, {32, 180}, 0x000000},
  {6, 19, 16, 16, {32, 180}, 0x000000},
  {6, 20, 16, 17, {32, 196}, 0x000000},
  {6, 20, 16, 17, {32, 196}, 0x000000},
  {6, 21, 16, 18, {32, 180}, 0x000000},
  {6, 21, 16, 18, {32, 180}, 0x000000},
  {6, 22, 16, 19, {32, 180}, 0x000000},
  {6, 22, 16, 19, {32, 180}, 0x000000},
  {6, 23, 16, 20, {32, 196}, 0x000000},
  {6, 23, 16, 20, {32, 196}, 0x000000},
  {6, 24, 16, 21, {32, 196}, 0x000000},
  {6, 24, 16, 21, {32, 196}, 0x000000}
};
ushort Movie_tex_file[10] = {0x15B4, 0x15B5, 0x15B6, 0x15B7, 0x15B8, 0x15B4, 0x15B5, 0x15B9, 0x15BA, 0x15BB};
TEX_HDR Movie_black_img = {0};
TEX_HDR Movie_img0 = {0};
TEX_HDR Movie_img1 = {0};
TEX_HDR Movie_img2 = {0};
TEX_HDR Movie_img3 = {0};
TEX_HDR Movie_img4 = {0};
TEX_HDR Movie_spr_img1 = {0};
TEX_HDR Movie_spr_img0 = {0};
TEX_HDR Movie_spr_img = {0};
ulong D_80132724 = 0x00000000;
uchar Movie_fade_flg = 0;
uchar Movie_skip_ok = 0;
uchar Movie_fade_st = 0;
uchar Movie_fade_no = 0;
uchar Movie_skip_st = 0;
uchar D_8013272D = 0x00;
ushort Movie_step = 0;
ushort Movie_blink_cnt = 0;
short Movie_blink = 0;
ushort Movie_zoom_cnt = 0;
short Movie_zoom_step = 0;
short Movie_item_num = 0;
ushort Movie_frame = 0;
ushort Movie_state = 0;
ushort Movie_state_bak = 0;
ulong Movie_item_mask = 0;
ulong Movie_skip_cnt = 0;
MOVIE_ITEM *pMovie_item = 0;
GFX_FT4 Movie_ft4[2][32] = {{{0}}};
ulong D_8013314C = 0x00000000;
void *Movie_view_bak BSS = {0};
uchar D_8013A444[0x3C] BSS = {0};

void Movie_task(void) {
  short Stage_no;

  Stage_no = G.Stage_no;
  Movie_view_bak = (void *)View_get();
  G.Stage_no = -1;
  Snd_vo_tbl_set();
  G.Stage_no = Stage_no;
  Movie_setup();
  Sub_thread_mode_set(1);
  while (1) {
    if (Movie_skip_cnt > 400 && Movie_skip_ok && (G.Padd1 & PAD_START)) {
      if (!Movie_skip_st) {
        Movie_skip_st = 1;
        if (G.Status_flg & STAT_XA_PLAY) {
          Xa_stop();
        }
        Snd_bgm_vol_set(0x5a, 0x18);
        Movie_fade_flg = 8;
        Main.Fade[3].Add = 1;
        Movie_fade_no = 0;
        Movie_fade_flg = 0;
        Movie_fade_out();
        Movie_fade_no = 3;
        Movie_fade_flg = 0;
        Movie_fade_out();
        Movie_frame = 0;
        Movie_state_bak = Movie_state;
        switch (Movie_state) {
          case 0:
          case 1:
            Movie_step = 6;
            break;
          case 2:
            Movie_step = 7;
            break;
          case 3:
            Movie_step = 10;
            break;
        }
        Movie_state = 4;
      }
      if (Movie_skip_st == 2) {
        Movie_state = Movie_state_bak = 4;
        Movie_skip_st = 3;
        Movie_fade_st = 3;
      }
    }
    Movie_fade_tbl[Movie_fade_st]();
    Movie_script_tbl[Movie_state]();
    Movie_draw();
    if (++Movie_skip_cnt == -1) {
      Movie_skip_cnt = 401;
    }
    Task_sleep(1);
  }
}

void Movie_item_update(void) {
  MOVIE_ITEM *p = pMovie_item;
  ulong i = 0;

  do {
    if (p->Attr & 0x10) {
      p->Flg = 0;
    }
    i++;
    p++;
  } while (i < Movie_item_num);
  if (Movie_skip_st == 1) {
    Movie_skip_cnt = 0;
    if (!Fade_rtn && (Fade_status(0) || Main.Fade[0].Kido == 0x7fff)) {
      Movie_item_mask = 0;
      Movie_item_set(0, 1);
      Movie_skip_st = 2;
      Movie_frame = 0x5a;
      Movie_state = Movie_state_bak;
    }
  }
}

void Movie_setup(void) {
  uchar *p;
  uchar *pBak;
  ushort Bgm;
  char Cut;

  p = pWork_buf->Scr;
  pUnzip_heap = Cfb_draw;
  Task_sleep(1);
  p = (uchar *)(((ulong)p + 15) & ~15);
  Movie_black_img.pImg = p;
  while (p < pWork_buf->Scr + MOVIE_PIX_SIZE) {
    *p++ = 0;
  }
  p = (uchar *)(((ulong)p + 15) & ~15);
  Movie_black_img.pClut = p;
  while (p < pWork_buf->Scr + MOVIE_PIX_SIZE + MOVIE_CLUT_SIZE) {
    *p++ = 0;
  }
  Movie_black_img.H = 320;
  Movie_black_img.W = 320;
  Movie_black_img.Pw = 240;
  Movie_black_img.Ph = 1;
  {
    uchar Work[16];
    uchar Buf[5] = {0};
    uchar Ctpage_tbl[5] = {5, 10, 21, 24, 24};

    Task_suspend(0);
    Bg_set_mode(2, 1);
    Rumble_reset_flg = 1;
    G.Status_flg |= STAT_EVENT;
    SetGeomScreen(0xd0);
    Main.Vloop = 0;
    Movie_skip_ok = 1;
    Movie_fade_no = 0;
    Movie_fade_st = 1;
    Movie_step = 0;
    Movie_frame = 0;
    Movie_item_mask = 0;
    Movie_blink_cnt = 0;
    Movie_zoom_cnt = 0;
    Movie_skip_st = 0;
    Movie_skip_cnt = 0;
    Movie_fade_flg = 0;
    View_fit(0);
    Task_sleep(1);
    if (G.System_flg & SYS_NEW_GAME) {
      if (!(G.System_flg & SYS_SURVIVOR)) {
        if (G.Status_flg & STAT_CLAIRE) {
          if (G.Status_flg & STAT_SCENARIO_B) {
            Movie_state = 3;
          } else {
            Movie_state = 1;
          }
        } else {
          if (G.Status_flg & STAT_SCENARIO_B) {
            Movie_state = 2;
          } else {
            Movie_state = 0;
          }
        }
      } else {
        Movie_fade_st = 3;
        Movie_state = 4;
      }
    } else if (G.System_flg & SYS_SURVIVOR) {
      Movie_fade_st = 3;
      Movie_state = 4;
    } else {
      Bgm = G.Save_area - 15;
      switch (Bgm) {
        case 0:
          if (G.Status_flg & STAT_CLAIRE) {
            Movie_state = 1;
          } else {
            Movie_state = 0;
          }
          break;
        case 1:
          if (G.Status_flg & STAT_CLAIRE) {
            Movie_state = 3;
          } else {
            Movie_state = 2;
          }
          break;
        default:
          Movie_exit();
          break;
      }
    }
    G.Next_cut_no = 0;
    Bgm = 0;
    switch (Movie_state) {
      case 0:
      case 1:
        pBak = G.pFree_work;
        Bgm = 0x2bff;
        pRoom_bgm = (uchar *)&Bgm;
        Seq_ctr[0].Stop = 0;
        Seq_ctr[0].L = 100;
        Seq_ctr[0].R = 100;
        G.pFree_work = pRoom_buf + 0x52c38;
        Snd_room_bgm_start();
        G.pFree_work = pBak;
        Movie_item_num = 0x1c;
        pMovie_item = Movie_item0;
        Tex_load_buf(pRoom_buf, &Movie_img0, Movie_tex_file[0], 0);
        Tex_load_buf(pRoom_buf + 0xf230, &Movie_img1, Movie_tex_file[1], 0);
        Tex_load_buf(pRoom_buf + 0x255a8, &Movie_img2, Movie_tex_file[2], 0);
        Tex_load_buf(pRoom_buf + 0x347d8, &Movie_img3, Movie_tex_file[3], 0);
        Tex_load_buf(pRoom_buf + 0x43a08, &Movie_img4, Movie_tex_file[4], 0);
        break;
      case 2:
        pBak = G.pFree_work;
        Bgm = 0x2cff;
        pRoom_bgm = (uchar *)&Bgm;
        Seq_ctr[0].Stop = 0;
        Seq_ctr[0].L = 100;
        Seq_ctr[0].R = 100;
        G.pFree_work = pRoom_buf;
        Snd_room_bgm_start();
        G.pFree_work = pBak;
        Movie_item_num = 0xc;
        pMovie_item = Movie_item1;
        Tex_load_buf(pRoom_buf, &Movie_img0, Movie_tex_file[8], 0);
        Tex_load_buf(pRoom_buf + 0xf230, &Movie_img1, Movie_tex_file[9], 0);
        break;
      case 3:
        Cut = -1;
        G.Next_cut_no = Cut;
        G.Ctpage = Ctpage_tbl[4];
        Task_sleep(1);
        pBak = G.pFree_work;
        Bgm = 0x2cff;
        pRoom_bgm = (uchar *)&Bgm;
        Seq_ctr[0].Stop = 0;
        Seq_ctr[0].L = 100;
        Seq_ctr[0].R = 100;
        G.pFree_work = pRoom_buf + 0x52c38;
        Snd_room_bgm_start();
        G.pFree_work = pBak;
        Movie_item_num = 0x12;
        pMovie_item = Movie_item2;
        Tex_load_buf(pRoom_buf, &Movie_img0, Movie_tex_file[7], 0);
        Tex_load_buf(pRoom_buf + 0xf230, &Movie_img1, Movie_tex_file[9], 0);
        break;
    }
    Tex_load_buf((void *)(((ulong)Tex_load_buf(pWork_buf->Scr, &Movie_spr_img0, 0x15bc, 1) + 7) & ~7), &Movie_spr_img1,
                 0x15bd, 1);
    Movie_spr_img = Movie_spr_img0;
    pUnzip_heap = 0;
    Movie_img0.pImg -= 0x1e00;
    Movie_img1.pImg -= 0x1e00;
    Movie_img2.pImg -= 0x1e00;
    Movie_img3.pImg -= 0x1e00;
    Movie_img4.pImg -= 0x1e00;
  }
}

void Movie_exit(void) {
  ushort none;
  long wait;

  pUnzip_heap = pZbuf;
  while (1) {
    wait = 0;
    if (!Fade_status(wait) && Main.Fade[0].Kido != 0x7fff) {
      wait = !Fade_status(3);
    }
    if (!wait) {
      break;
    }
    Task_sleep(1);
  }
  Sub_thread_mode_set(0);
  Task_sleep(1);
  if (G.Status_flg & STAT_XA_PLAY) {
    Xa_stop();
  }
  none = 0xffff;
  pRoom_bgm = (uchar *)&none;
  Snd_room_bgm_start();
  Snd_sys_Allvoff();
  Rumble_reset_flg = 1;
  G.Status_flg &= ~STAT_EVENT;
  Bg_set_mode(2, 1);
  Bg_reset();
  View_fit(12);
  Main.Fade[3].Add = 0;
  Main.Fade[3].Kido = -1;
  Snd_bgm_ctr(0x1007800);
  Cd_vol = 0x78;
  Task_signal(0);
  Task_exit();
}

void Movie_fade_in(void) {
  if (Movie_fade_flg & 1) {
    if (Fade_status(Movie_fade_no)) {
      Movie_fade_st = 1;
      Movie_fade_flg ^= 1;
    }
  } else {
    Fade_set(Movie_fade_no | 0x200, -256, 7, 1);
    Movie_fade_st = 0;
    Movie_fade_flg |= 1;
    Bg_set_mode(5, 0);
  }
}

void Movie_fade_out(void) {
  uchar f;

  if (Main.Fade[Movie_fade_no].Kido == 0x7fff || (ushort)Main.Fade[Movie_fade_no].Kido == 0x8000 ||
      Main.Fade[Movie_fade_no].Add == 0x100) {
    return;
  }
  if (Movie_fade_flg & 2) {
    if (Fade_status(Movie_fade_no)) {
      f = Movie_fade_flg;
      Movie_fade_flg = f & ~2;
      if (f & 4) {
        Movie_fade_st = 3;
        Movie_item_mask = 0;
        Movie_item_set(0, 1);
      } else {
        if (f & 8) {
          Movie_fade_st = 1;
        } else {
          Movie_fade_st = 0;
        }
        Movie_fade_flg &= ~8;
      }
      Bg_set_mode(5, 0);
    }
  } else {
    Fade_set(Movie_fade_no | 0x200, 0x100, 7, 1);
    Movie_fade_st = 2;
    Movie_fade_flg |= 2;
  }
}

void Movie_fade_none(void) {
}

void Movie_script0(void) {
  switch (Movie_step) {
    case 0:
      Fade_adjust2(3, 0, 0xffff, 0);
      Snd_bgm_ctr(0x1006b00);
      Cd_vol = 0x6b;
      Movie_frame = 0;
      Movie_step = 1;
      Movie_fade_no = 3;
      break;
    case 1:
      if (Movie_frame == 0xf0) {
        Bg_image_set(1, 2, &Movie_img0);
        Bg_image_set(0, 2, &Movie_black_img);
        Movie_fade_in();
      }
      if (Movie_frame == 0x1a4) {
        Xa_play(1, 1);
      }
      if (Movie_frame == 0x1ae) {
        Movie_item_mask = 3;
        Movie_item_set(7, 1);
      }
      if (Movie_frame == 0x319) {
        Movie_item_mask = 3;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x337) {
        Movie_img0.pImg = pRoom_buf + 0xf230;
        Bg_image_set(0, 2, &Movie_img0);
        Movie_fade_out();
        Movie_fade_no = 0;
        Movie_fade_in();
        Movie_fade_flg = 8;
        Movie_item_mask = 0x3c;
        Movie_item_set(0x17, 0);
        Movie_step = 2;
        Movie_frame = 0;
      }
      break;
    case 2:
      if (!(Movie_frame & 0xf)) {
        Movie_img1.pImg += 0x140;
        Bg_image_set(0, 2, &Movie_img1);
      }
      if (Movie_frame == 0x40) {
        Xa_play(1, 2);
      }
      if (Movie_frame == 0x4a) {
        Movie_item_mask = 0xc0;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x15d) {
        Movie_item_mask = 0xc0;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x167) {
        Movie_item_mask = 0x300;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x36b) {
        Movie_item_mask = 0x300;
        Movie_item_set(11, 0);
        Movie_fade_out();
      }
      if (Movie_frame == 0x389) {
        Movie_item_mask = 0x3c;
        Movie_item_set(0x1b, 0);
        Movie_item_mask = 0x400;
        Movie_item_set(0x47, 0);
        Movie_step = 3;
        Movie_frame = 0;
      }
      break;
    case 3:
      if (Movie_frame == 0x5e) {
        Bg_image_set(1, 2, &Movie_img2);
        Movie_fade_no = 3;
        Movie_fade_in();
        Movie_item_mask = 0x7800;
        Movie_item_set(7, 0);
        Xa_play(1, 3);
      }
      if (Movie_frame == 0x68) {
        Movie_item_mask = 0x18000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0xcc) {
        Movie_item_mask = 0x400;
        Movie_item_set(0x4b, 0);
      }
      if (Movie_frame == 0x17d) {
        Movie_item_mask = 0x18000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x19b) {
        Bg_image_set(0, 2, &Movie_img3);
        Movie_fade_no = 3;
        Movie_fade_flg = 0;
        Movie_fade_out();
        Movie_fade_no = 0;
        Movie_fade_in();
        Movie_item_mask = 0x7800;
        Movie_item_set(11, 0);
        Movie_step = 4;
        Movie_frame = 0;
      }
      break;
    case 4:
      if (Movie_frame == 0x5e) {
        Movie_item_mask = 0;
        Movie_item_set(0, 1);
        Xa_play(1, 4);
      }
      if (Movie_frame == 0x68) {
        Movie_item_mask = 0x60000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x226) {
        Movie_spr_img = Movie_spr_img1;
        Movie_fade_flg ^= 2;
        Movie_fade_out();
        Movie_item_mask = 0x60000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x244) {
        Movie_fade_flg = 8;
        Movie_item_mask = 0x80000;
        Movie_item_set(0x27, 0);
        Movie_step = 5;
        Movie_frame = 0;
      }
      break;
    case 5:
      if (Movie_frame == 0x60) {
        Bg_image_set(1, 2, &Movie_img4);
        Movie_fade_no = 3;
        Movie_fade_flg = 0;
        Movie_fade_in();
        Movie_item_mask = 0xf00000;
        Movie_item_set(7, 0);
        Xa_play(1, 5);
      }
      if (Movie_frame == 0x6a) {
        Movie_item_mask = 0x3000000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0xc9) {
        Movie_item_mask = 0x3000000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0xd3) {
        Movie_item_mask = 0xc000000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x105) {
        Movie_item_mask = 0x80000;
        Movie_item_set(0x2b, 0);
      }
      if (Movie_frame == 0x145) {
        Movie_item_mask = 0xc000000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x1bd) {
        Snd_bgm_vol_set(0x5a, 0x18);
        Movie_fade_flg = 8;
        Movie_skip_ok = 0;
        Movie_skip_st = 2;
        Movie_fade_out();
      }
      if (Movie_frame >= 0x1be && Fade_status(Movie_fade_no)) {
        Movie_skip_ok = 1;
        Movie_item_mask = 0;
        Movie_item_set(0, 1);
        Movie_step = 6;
        Movie_frame = 0;
      }
      break;
    case 6:
      if (Movie_frame == 100 && !Fade_rtn) {
        Rumble_reset_flg = 1;
        G.Status_flg &= ~STAT_EVENT;
        Sub_thread_mode_set(0);
        Init_movie_work(3);
        Movie_step = 7;
        Movie_frame = 0;
      }
      break;
    case 7:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 8;
        Movie_frame = 0;
      }
      break;
    case 8:
      if (Movie_frame == 1) {
        Sub_thread_mode_set(0);
        Init_movie_work(0xf);
        Movie_step = 9;
        Movie_frame = 0;
      }
      break;
    case 9:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 10;
        Movie_frame = 0;
      }
      break;
    case 10:
      if (Movie_frame == 10) {
        Movie_fade_st = 3;
        Movie_state = 4;
      }
      break;
  }
  Movie_frame++;
}

void Movie_script1(void) {
  switch (Movie_step) {
    case 0:
      Fade_adjust2(3, 0, 0xffff, 0);
      Snd_bgm_ctr(0x1006b00);
      Cd_vol = 0x6b;
      Movie_frame = 0;
      Movie_step = 1;
      Movie_fade_no = 3;
      break;
    case 1:
      if (Movie_frame == 0xf0) {
        Xa_play(1, 6);
      }
      if (Movie_frame == 0xfa) {
        Movie_item_mask = 3;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x20b) {
        Movie_item_mask = 3;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 2;
      }
      break;
    case 2:
      if (Movie_frame == 1) {
        Xa_play(1, 7);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0xc;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0xbe) {
        Xa_play(1, 8);
      }
      if (Movie_frame == 0x184) {
        Movie_item_mask = 0xc;
        Movie_item_set(11, 0);
        Bg_image_set(0, 2, &Movie_black_img);
        Bg_image_set(1, 2, &Movie_img0);
        Movie_fade_in();
        Movie_frame = 0;
        Movie_step = 3;
      }
      break;
    case 3:
      if (Movie_frame == 0x80) {
        Xa_play(1, 9);
      }
      if (Movie_frame == 0x8a) {
        Movie_item_mask = 0x30;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x150) {
        Movie_item_mask = 0x30;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x18c) {
        Movie_fade_out();
        Movie_fade_flg = 8;
        Movie_frame = 0;
        Movie_step = 4;
      }
      break;
    case 4:
      if (Movie_frame == 0x3c) {
        Xa_play(1, 10);
      }
      if (Movie_frame == 0x46) {
        Movie_item_mask = 0xc0;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x112) {
        Movie_item_mask = 0xc0;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 5;
      }
      break;
    case 5:
      if (Movie_frame == 1) {
        Xa_play(1, 11);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0x300;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0xfd) {
        Movie_item_mask = 0x300;
        Movie_item_set(11, 0);
        Bg_image_set(1, 2, &Movie_img1);
        Movie_fade_in();
        Movie_frame = 0;
        Movie_step = 6;
      }
      break;
    case 6:
      if (Movie_frame == 0x80) {
        Xa_play(1, 12);
      }
      if (Movie_frame == 0x8a) {
        Movie_item_mask = 0xc00;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x133) {
        Movie_item_mask = 0xc00;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x205) {
        Snd_bgm_vol_set(0x5a, 0x18);
        Movie_fade_flg = 8;
        Movie_fade_out();
        Movie_skip_ok = 0;
        Movie_skip_st = 2;
      }
      if (Movie_frame >= 0x206 && Fade_status(Movie_fade_no)) {
        Movie_item_mask = 0;
        Movie_item_set(0, 1);
        Movie_skip_ok = 1;
        Movie_step = 7;
        Movie_frame = 0;
      }
      break;
    case 7:
      if (Movie_frame == 100 && !Fade_rtn) {
        Rumble_reset_flg = 1;
        G.Status_flg &= ~STAT_EVENT;
        Sub_thread_mode_set(0);
        Init_movie_work(3);
        Movie_step = 8;
        Movie_frame = 0;
      }
      break;
    case 8:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 9;
        Movie_frame = 0;
      }
      break;
    case 9:
      if (Movie_frame == 1) {
        Sub_thread_mode_set(0);
        Init_movie_work(0x10);
        Movie_step = 10;
        Movie_frame = 0;
      }
      break;
    case 10:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 11;
        Movie_frame = 0;
      }
      break;
    case 11:
      if (Movie_frame == 10) {
        Movie_fade_st = 3;
        Movie_state = 4;
      }
      break;
  }
  Movie_frame++;
}

void Movie_script2(void) {
  switch (Movie_step) {
    case 0:
      Fade_adjust2(3, 0, 0xffff, 0);
      Snd_bgm_ctr(0x1006b00);
      Cd_vol = 0x6b;
      Movie_frame = 0;
      Movie_step = 1;
      Movie_fade_no = 3;
      break;
    case 1:
      if (Movie_frame == 0xf0) {
        Xa_play(1, 6);
      }
      if (Movie_frame == 0xfa) {
        Movie_item_mask = 3;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x20b) {
        Movie_item_mask = 3;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 2;
      }
      break;
    case 2:
      if (Movie_frame == 1) {
        Xa_play(1, 7);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0xc;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x1b6) {
        Movie_item_mask = 0xc;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 3;
      }
      break;
    case 3:
      if (Movie_frame == 10) {
        Xa_play(1, 8);
      }
      if (Movie_frame == 20) {
        Movie_item_mask = 0x30;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x8c) {
        Movie_item_mask = 0x30;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 4;
      }
      break;
    case 4:
      if (Movie_frame == 1) {
        Xa_play(1, 9);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0xc0;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x142) {
        Movie_item_mask = 0xc0;
        Movie_item_set(11, 0);
        Bg_image_set(0, 2, &Movie_black_img);
        Bg_image_set(1, 2, &Movie_img0);
        Movie_fade_in();
        Movie_frame = 0;
        Movie_step = 5;
      }
      break;
    case 5:
      if (Movie_frame == 0x80) {
        Xa_play(1, 14);
      }
      if (Movie_frame == 0x151) {
        Movie_fade_out();
        Movie_fade_flg = 8;
        Movie_frame = 0;
        Movie_step = 6;
      }
      break;
    case 6:
      if (Movie_frame == 0x5a) {
        Xa_play(1, 10);
      }
      if (Movie_frame == 100) {
        Movie_item_mask = 0x300;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x150) {
        Movie_item_mask = 0x300;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 7;
      }
      break;
    case 7:
      if (Movie_frame == 1) {
        Xa_play(1, 11);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0xc00;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x10a) {
        Movie_item_mask = 0xc00;
        Movie_item_set(11, 0);
        Movie_frame = 0;
        Movie_step = 8;
      }
      break;
    case 8:
      if (Movie_frame == 1) {
        Xa_play(1, 12);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0x3000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x1b9) {
        Movie_item_mask = 0x3000;
        Movie_item_set(11, 0);
        Bg_image_set(1, 2, &Movie_img1);
        Movie_fade_in();
      }
      if (Movie_frame == 0x1c3) {
        Movie_item_mask = 0xc000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x2e2) {
        Movie_item_mask = 0xc000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x300) {
        Movie_frame = 0;
        Movie_step = 9;
      }
      break;
    case 9:
      if (Movie_frame == 1) {
        Xa_play(1, 13);
      }
      if (Movie_frame == 11) {
        Movie_item_mask = 0x30000;
        Movie_item_set(7, 0);
      }
      if (Movie_frame == 0x181) {
        Movie_item_mask = 0x30000;
        Movie_item_set(11, 0);
      }
      if (Movie_frame == 0x253) {
        Snd_bgm_vol_set(0x5a, 0x18);
        Movie_fade_flg = 8;
        Movie_fade_out();
        Movie_skip_ok = 0;
        Movie_skip_st = 2;
      }
      if (Movie_frame >= 0x254 && Fade_status(Movie_fade_no)) {
        Movie_item_mask = 0;
        Movie_item_set(0, 1);
        Movie_skip_ok = 1;
        Movie_step = 10;
        Movie_frame = 0;
      }
      break;
    case 10:
      if (Movie_frame == 100 && !Fade_rtn) {
        Rumble_reset_flg = 1;
        G.Status_flg &= ~STAT_EVENT;
        Sub_thread_mode_set(0);
        Init_movie_work(3);
        Movie_step = 11;
        Movie_frame = 0;
      }
      break;
    case 11:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 12;
        Movie_frame = 0;
      }
      break;
    case 12:
      if (Movie_frame == 1) {
        Sub_thread_mode_set(0);
        Init_movie_work(0x10);
        Movie_step = 13;
        Movie_frame = 0;
      }
      break;
    case 13:
      if (!(G.System_flg & SYS_MOVIE)) {
        Sub_thread_mode_set(1);
        Movie_step = 14;
        Movie_frame = 0;
      }
      break;
    case 14:
      if (Movie_frame == 10) {
        Movie_fade_st = 3;
        Movie_state = 4;
      }
      break;
  }
  Movie_frame++;
}

void Movie_draw(void) {
  MOVIE_ITEM *pI;
  MOVIE_TEX *pT;
  GFX_FT4 *pP;
  long n;
  long Col;
  short x;
  short y;
  short w;
  short h;
  short y2;
  short x2;
  long u;
  long v;
  long du;
  uchar s;
  long t;
  long dv;

  Gfx_sprite_reset();
  if (Movie_blink_cnt) {
    Movie_blink_cnt--;
    Movie_blink = 0;
  } else {
    Movie_blink_cnt = 10;
    Movie_blink = -1;
  }
  if (Movie_zoom_cnt) {
    Movie_zoom_cnt--;
    Movie_zoom_step = 0;
  } else {
    Movie_zoom_cnt = 3;
    Movie_zoom_step = -1;
  }
  pI = pMovie_item;
  n = Movie_item_num;
  pP = Movie_ft4[G.Cbuf_id];
  do {
    n--;
    if (pI->Attr & 0x10) {
      pI->Flg = 0;
    }
    if ((pI->Flg & MOVIE_ITEMF_SHOW) && (pI->Attr >> 4) == 2) {
      pT = &Movie_spr_tbl[pI->Spr_no];
      if (pI->Flg & MOVIE_ITEMF_FADE_IN) {
        pI->Rgb += 0x20202;
        if (pI->Rgb > 0x60605f) {
          pI->Rgb = 0x606060;
          pI->Flg &= ~0x6;
        }
      }
      if (pI->Flg & MOVIE_ITEMF_FADE_OUT) {
        pI->Rgb -= 0x10101;
        if (pI->Rgb <= 0) {
          pI->Rgb = 0;
          pI->Flg &= ~MOVIE_ITEMF_FADE_OUT;
        }
      }
      Col = pI->Rgb + 0x2e000000;
      if (pI->Flg & MOVIE_ITEMF_GROW) {
        pT->W -= Movie_zoom_step * 2;
        pT->H -= Movie_zoom_step * 2;
      }
      if (pI->Flg & MOVIE_ITEMF_SHRINK) {
        pT->W += Movie_zoom_step * 2;
        pT->H += Movie_zoom_step * 2;
      }
      x = (320 - pT->W) / 2;
      y = (240 - pT->H) / 2;
      w = pT->W;
      h = pT->H;
      u = pT->U;
      du = pT->Du;
      v = pT->V;
      dv = pT->Dv;
      *(long *)&pP->r0 = Col;
      t = u + du;
      s = t;
      t = v + dv;
      pP->x0 = x;
      pP->y0 = y;
      pP->u0 = pT->U;
      pP->v0 = pT->V;
      pP->clut = 0;
      x2 = x + w;
      pP->x1 = x2;
      pP->y1 = y;
      pP->u1 = s;
      pP->v1 = pT->V;
      pP->tpage = pT->Tpage + 0xa0;
      y2 = y + h;
      pP->x2 = x;
      pP->y2 = y2;
      pP->u2 = pT->U;
      pP->v2 = t;
      pP->x3 = x2;
      pP->y3 = y2;
      pP->u3 = s;
      pP->v3 = t;
      pP->pTex = &Movie_spr_img;
      pP->code = 4;
      G.pOt1 = Gfx_poly_ft4(G.pOt1, pP, 0);
      pP++;
    }
    pI++;
  } while (n);
}

void Movie_item_set(long a, uchar Clear) {
  MOVIE_ITEM *p = pMovie_item;
  ulong i = 0;

  do {
    if ((Movie_item_mask >> i) & 1) {
      p->Flg = a;
    } else if (Clear) {
      p->Flg = 0;
    }
    if (p->Attr & 0x10) {
      p->Flg = 0;
    }
    i++;
    p++;
  } while (i < Movie_item_num);
}

void Fade_adjust2(long n, short Kido, ulong Rgb, ushort *pRect) {
  FADE *p;

  p = &Main.Fade[n];
  p->Kido = Kido;
  *(ulong *)&p->T[0].r0 = Rgb | p->T[0].code << 24;
  if (pRect) {
    p->T[0].x0 = pRect[0];
    p->T[0].y0 = pRect[1];
    p->T[0].w = pRect[2];
    p->T[0].h = pRect[3];
  } else {
    *(ulong *)&p->T[0].x0 = 0;
    *(ulong *)&p->T[0].w = 0x14000f0;
  }
}
