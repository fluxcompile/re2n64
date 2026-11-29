#include "common/common.h"
#include "block0/st_work.h"
#include "block0/stage.h"
#include "block0/sce.h"

extern void (*St_getitem_proc_tbl[5])();

extern FILE_DATA File_data[25];
extern FILE_DATA File_data2[];
void File_page_load(void);
void St_disp_file2(void);

unsigned long (*Gfx_sprite(unsigned long (*pDl)[2], void *pItem, ulong, ulong))[2];

void St_get_check(void);
void St_get_file(void);
void St_get_item(void);

uchar File2_flg = 0;
uchar D_8012FE05 = 0x00;
ushort D_8012FE06 = 0x0000;
void (*St_getitem_proc_tbl[5])() = {St_fade_out_set, St_fade_out_wait, St_get_check, St_get_item, St_get_file};
char move_tbl[11][4] = {
  {16, 8, -1, 13},
  {14, 9, -1, 15},
  {16, 11, 1, 13},
  {14, 11, 1, 15},
  {17, 15, 3, 13},
  {14, 10, 3, 15},
  {18, 8, 6, 13},
  {14, 10, 5, 15},
  {17, 11, 8, 13},
  {14, 10, 7, 15},
  {14, 2, -3, 15}
};
uchar add_8012FE48[12] = {1, 2, 4, 6, 8, 10, 16, 32, 48, 64, 96, 112};
short f_x = 0;
short f_y = 0;
short xx = 0;
short yy = 0;
long add_y = 0;
ulong D_8012FE60 = 0x00000000;
ulong *pGet_item_pix BSS = {0};
uchar D_8013A394[0xC] BSS = {0};
uchar *File_line[15] BSS = {0};
uchar D_8013A3DC[0x4] BSS = {0};

void St_main02(void) {
  St_getitem_proc_tbl[St.Sub_rtn0]();
  if (St.File_flg == 0) {
    St_disp_message();
    St_disp_itemlist();
    St_disp_equip();
    St_disp_ECG(Check_pl_life());
    St_disp_face();
    St_disp_frame(0);
    St_disp_menu0();
    St_disp_num();
    St_disp_itp(1);
  }
}

void St_get_check(void) {
  long num;
  SCE_AOT *pAot;
  ushort *pData;
  ulong i;
  ulong Key_id;

  num = Search_item(1);
  i = 0;
  pAot = G.pAot_data;
  if (pAot->Type & SAT_4P) {
    pData = (ushort *)pAot + 10;
  } else {
    pData = pAot->Data;
  }
  Key_id = (G.Status_flg & STAT_CLAIRE) == 0 ? ITEM_G_VIRUS : ITEM_VACCINE;
  if (G.Get_item_id == Key_id) {
    St.Sub_rtn0 = ST_GET_ITEM;
    St.Sub_rtn1 = ST_GETI_SPECIAL_WAIT;
    St.Sub_rtn2 = 0;
    return;
  }
  if (G.Get_item_id >= ITEM_WEAPON_END && G.Get_item_id <= ITEM_SMALL_KEY) {
    do {
      if (G.Get_item_id == G.Item_work[i].Id &&
          G.Item_work[i].Num <= Item_data_tbl[G.Item_work[i].Id].Item_max - pData[1]) {
        St.Same_id_work_no = i;
        St.Sub_rtn2 = 1;
        goto full;
      }
    } while (++i < G.Max_item_num);
  }
  if (num > 0) {
    if (num == 1 && Check_item_space(G.Get_item_id)) {
      Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_NEED_TWO_SPACES, 0);
    } else {
    full:
      Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_TAKE_ASK, 0);
      St.Sub_rtn1 = ST_GETI_ASK;
    }
  } else {
    Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_CANT_CARRY, 0);
  }
  St.Sub_rtn0 = ST_GET_ITEM;
}

void St_get_item(void) {
  STATUS *pSt;
  ulong w_no;
  SCE_AOT *pAot;
  ushort *pData;
  ulong D0;
  ulong Om_no;

  pSt = &St;
  switch (pSt->Sub_rtn1) {
    case ST_GETI_MESS_WAIT:
      if (Moji.Mess_flg & MESSF_ACTIVE) {
        break;
      }
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      break;
    case ST_GETI_ASK:
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        if (!(Moji.Mess_flg & MESSF_SEL_NO)) {
          if (pSt->Sub_rtn2) {
            w_no = pSt->Same_id_work_no;
          } else {
            w_no = Search_item(0);
          }
          if (!(G.Status_flg & STAT_CLAIRE)) {
            if (G.Get_item_id == ITEM_G_VIRUS) {
              Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
              w_no = 10;
            }
          } else if (G.Get_item_id == ITEM_VACCINE) {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            w_no = 10;
          }
          f_x = move_tbl[w_no][0];
          f_y = move_tbl[w_no][1];
          add_y = move_tbl[w_no][2];
          pSt->Sub_rtn3 = move_tbl[w_no][3];
          pSt->Sub_rtn1 = ST_GETI_FLY;
        } else {
          pSt->Sub_rtn1 = ST_GETI_REFUSE;
        }
      }
      break;
    case ST_GETI_FLY:
      if (pSt->Sub_rtn3) {
        f_x += pSt->Sub_rtn3 + 8;
        f_y += add_y;
        xx -= 6;
        if (xx < 46) {
          xx = 45;
        }
        yy -= 4;
        if (yy < 31) {
          yy = 30;
        }
        pSt->Sub_rtn3--;
      }
      if (++timer == 18) {
        pSt->Sub_rtn1++;
      }
      break;
    case ST_GETI_TAKE:
      pAot = G.pAot_data;
      pAot->Id = AOT_ID_NOTHING;
      if (pAot->Type & SAT_4P) {
        pData = &pAot->Data[4];
      } else {
        pData = pAot->Data;
      }
      if (pSt->Sub_rtn2) {
        G.Item_work[pSt->Same_id_work_no].Num += pData[1];
      } else if (!(G.Status_flg & STAT_CLAIRE)) {
        if (G.Get_item_id == ITEM_G_VIRUS) {
          Set_iwork(10, ITEM_G_VIRUS, 1, 0);
        } else {
          Set_item(G.Get_item_id, pData[1], pGet_item_pix);
        }
      } else if (G.Get_item_id == ITEM_VACCINE) {
        Set_iwork(10, ITEM_VACCINE, 1, 0);
      } else {
        Set_item(G.Get_item_id, pData[1], pGet_item_pix);
      }
      G.Get_id = pData[0];
      if (G.Stage_no >= 4) {
        Flg_on(G.Item_flg2, pData[2]);
      } else {
        Flg_on(G.Item_flg, pData[2]);
      }
      Om_no = ((uchar *)pData)[6];
      if (Om_no < 32) {
        G.Ob_model[Om_no].Be_flg = 0;
      }
      D0 = ((uchar *)pData)[7];
      if (D0 & 0x80) {
        D0 = (D0 & 0x60) >> 5;
        if (D0 == 0) {
          D0 = 1;
        }
        D0 = (D0 << 3) + 7;
        Esp_kill(ESP_FIRE, D0, (MATRIX *)G.Ob_model[Om_no].M);
      }
      Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_TAKEN, 0);
      pSt->Sub_rtn1 = ST_GETI_MESS_WAIT;
      break;
    case ST_GETI_REFUSE_END:
      Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      break;
    case ST_GETI_SPECIAL_WAIT:
      if (St.Sub_rtn2++ < 51) {
        break;
      }
    case ST_GETI_REFUSE ... ST_GETI_REFUSE_END - 1:
      pSt->Sub_rtn1++;
      break;
    case ST_GETI_SPECIAL_FLY:
      pSt->Sub_rtn1 = ST_GETI_FLY;
      pSt->Sub_rtn2 = 0;
      f_x = move_tbl[10][0];
      f_y = move_tbl[10][1];
      add_y = move_tbl[10][2];
      pSt->Sub_rtn3 = move_tbl[10][3];
      Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      break;
  }
}

void St_disp_file2(void) {
  SPRT *sp;
  STATUS *pSt;
  ulong page_max;
  ulong i;
  ushort y;
  char q;
  long r;

  sp = (SPRT *)ST_WORK(ST_FILE_SPRT);
  i = 0;
  pSt = &St;
  if (!File2_flg) {
    page_max = File_data[G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file]].Page_max;
  } else {
    r = pSt->F_sel_file;
    q = r / 2;
    r -= q * 2;
    if (!(uchar)r) {
      page_max = File_data2[G.File2_tag[(uchar)q] >> 4].Page_max;
    } else {
      page_max = File_data2[G.File2_tag[(uchar)q] & 0xf].Page_max;
    }
  }
  for (y = pSt->File_pos_y; i < 15; i++, y += 17) {
    if (File_line[i] && *File_line[i]) {
      Print8(pSt->File_pos_x, y, 0, 0x4000, File_line[i]);
    }
  }
  sp += 2;
  setXY0(sp, 100, 60);
  G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  sp += 2;
  if (pSt->F_page_no == page_max) {
    setWH(sp, 42, 14);
    setUV0(sp, 56, 12);
    setXY0(sp, 280, 110);
    sp->clut = 0;
    if (pSt->Sub_rtn1 == ST_GETF_LAST || pSt->Sub_rtn1 == ST_FILE_PAGE_LAST) {
      setRGB0(sp, 128, 128, 128);
    } else {
      setRGB0(sp, 48, 48, 48);
    }
  } else {
    setWH(sp, 12, 13);
    setUV0(sp, 42, 12);
    setXY0(sp, pSt->blink_sw0 * 3 + 282, 110);
    sp->clut = 0x40;
    setRGB0(sp, 128, 128, 128);
  }
  if (pSt->Sub_rtn1 < ST_GETF_NEXT_OUT ||
      (pSt->Sub_rtn1 >= ST_FILE_PAGE_READ && pSt->Sub_rtn1 < ST_FILE_PAGE_NEXT_OUT)) {
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  }
  sp += 2;
  setRGB0(sp, 128, 128, 128);
  setXY0(sp, 12 - pSt->blink_sw0 * 3, 110);
  if (pSt->Sub_rtn1 == ST_GETF_READ && pSt->F_page_no) {
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  }
  if (pSt->Sub_rtn1 == ST_FILE_PAGE_READ && pSt->F_page_no) {
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  }
}

void St_get_file(void) {
  GLOBAL *pG;
  STATUS *pSt;
  ulong page_max;
  SCE_AOT *pAot;
  ushort *pData;
  ulong D0;
  ulong Om_no;
  uchar i;
  long n;
  char q;

  pG = &G;
  pSt = &St;
  switch (pSt->Sub_rtn1) {
    case ST_GETF_READ:
      if (!File2_flg) {
        page_max = File_data[G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file]].Page_max;
      } else {
        n = pSt->F_sel_file;
        q = n / 2;
        n -= q * 2;
        if (!(uchar)n) {
          page_max = File_data2[G.File2_tag[(uchar)q] >> 4].Page_max;
        } else {
          page_max = File_data2[G.File2_tag[(uchar)q] & 0xf].Page_max;
        }
      }
      if (pSt->blink_sw0) {
        if (pSt->blink_timer0 < 10) {
          pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 2;
      } else {
        if (pSt->blink_timer0 > 80) {
          pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 2;
      }
      if (pG->Key_trg & KEY_CANCEL) {
        pSt->Sub_rtn1 = ST_GETF_EXIT;
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_FILED, 0);
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      } else if ((G.System_flg & SYS_PAD_REPEAT) && (pG->Padd1 & (PAD_RIGHT | PAD_LEFT))) {
        if (pG->Padd1 & PAD_RIGHT) {
          if (pSt->F_page_no < page_max) {
            pSt->F_page_no++;
            pSt->Sub_rtn1 = ST_GETF_NEXT_OUT;
            goto turn;
          }
          pSt->Sub_rtn1 = ST_GETF_LAST;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((pG->Padd1 & PAD_LEFT) && pSt->F_page_no) {
          pSt->F_page_no--;
          pSt->Sub_rtn1 = ST_GETF_PREV_OUT;
        turn:
          Snd_se_stad(SE_BIT(SE_CORE, 8, 0), 0);
        }
      }
      St_disp_file2();
      break;
    case ST_GETF_LAST:
      if ((G.System_flg & SYS_PAD_REPEAT) && (pG->Padd1 & PAD_LEFT)) {
        pSt->Sub_rtn1 = ST_GETF_READ;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 2;
      }
      if (pG->Key_trg & (KEY_CONFIRM | KEY_CANCEL)) {
        pSt->Sub_rtn1 = ST_GETF_EXIT;
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_FILED, 0);
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      }
      St_disp_file2();
      break;
    case ST_GETF_NEXT_OUT:
    case ST_GETF_NEXT_IN:
      if (pSt->Sub_rtn2++ >= 11) {
        if (pSt->Sub_rtn1 == ST_GETF_NEXT_OUT) {
          File_page_load();
          pSt->File_pos_x = 312;
          pSt->Sub_rtn1 = ST_GETF_NEXT_IN;
        } else {
          pSt->Sub_rtn1 = ST_GETF_READ;
        }
        pSt->Sub_rtn2 = 0;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 2;
      } else if (pSt->Sub_rtn1 == ST_GETF_NEXT_OUT) {
        pSt->File_pos_x -= add_8012FE48[pSt->Sub_rtn2];
      } else {
        pSt->File_pos_x -= add_8012FE48[11 - pSt->Sub_rtn2];
      }
      St_disp_file2();
      break;
    case ST_GETF_PREV_OUT:
    case ST_GETF_PREV_IN:
      if (pSt->Sub_rtn2++ >= 11) {
        if (pSt->Sub_rtn1 == ST_GETF_PREV_OUT) {
          File_page_load();
          pSt->File_pos_x = -262;
          pSt->Sub_rtn1 = ST_GETF_PREV_IN;
        } else {
          pSt->Sub_rtn1 = ST_GETF_READ;
        }
        pSt->Sub_rtn2 = 0;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 2;
      } else if (pSt->Sub_rtn1 == ST_GETF_PREV_OUT) {
        pSt->File_pos_x += add_8012FE48[pSt->Sub_rtn2];
      } else {
        pSt->File_pos_x += add_8012FE48[11 - pSt->Sub_rtn2];
      }
      St_disp_file2();
      break;
    case ST_GETF_EXIT:
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        pAot = G.pAot_data;
        pAot->Id = AOT_ID_NOTHING;
        if (pAot->Type & SAT_4P) {
          pData = &pAot->Data[4];
        } else {
          pData = pAot->Data;
        }
        pG->Get_id = pData[0];
        if (G.Stage_no >= 4) {
          Flg_on(G.Item_flg2, pData[2]);
        } else {
          Flg_on(G.Item_flg, pData[2]);
        }
        Om_no = ((uchar *)pData)[6];
        if (Om_no < 32) {
          pG->Ob_model[Om_no].Be_flg = 0;
        }
        D0 = ((uchar *)pData)[7];
        if (D0 & 0x80) {
          Esp_kill(ESP_FIRE, ((D0 & 0x60) >> 5) << 3 | 7, (MATRIX *)G.Ob_model[Om_no].M);
        }
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      }
      File2_flg = 0;
      break;
  }
}
