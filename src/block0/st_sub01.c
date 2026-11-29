#include "common/common.h"
#include "block0/st_work.h"
#include "block0/n64gfx.h"

extern void (*St_itembox_proc_tbl[])(void);

void St_disp_message(void);
void St_disp_itemlist(void);
void St_disp_equip(void);
void St_disp_num(void);
void St_disp_itembox(void);
void Item_img_load(void *p);
void St_init_itembox(void);
extern TEX_HDR Ibox_img;
extern TEX_HDR Ibox_sub_img;
void setSemiTrans_line(void *p, ushort On);
void setRGB1(void *p, long r, long g, long b);
void setUVWH(void *p, long u, long v, long w, long h);
void SetSemiTrans(void *p, ushort On);
void setSemiTrans_ft4(void *p, ushort On);
void setRGB0_ft4(void *p, long r, long g, long b);
void setRGB0_line(void *p, long r, long g, long b);
extern TEX_HDR Status_img;
extern TEX_HDR Status_parts_img;
void setXYWH(void *p, long x, long y, long w, long h);
void setXY4(void *p, long x0, long y0, long x1, long y1, long x2, long y2, long x3, long y3);
void St_disp_name(long x, long y, ulong at, ulong id);
void *Gfx_tile(void *gp, void *p);
extern ulong *pGet_item_pix;
extern uchar *File_line[15];
extern uchar Ovl_area[];
extern uchar Item_img[];
extern ushort Item_img_id[];
ulong St_file_add(ulong n);
void St_init_disp_itp(ulong type);
void St_init_disp_frame(ulong type);
void St_init_disp_file(uchar *buf);
void St_disp_file(void);

typedef struct {
  uchar r0;
  uchar g0;
  uchar b0;
  uchar code;
  short x0;
  short y0;
  uchar u0;
  uchar v0;
  ushort clut;
  short x1;
  short y1;
  uchar u1;
  uchar v1;
  ushort pad1;
  short x2;
  short y2;
  uchar u2;
  uchar v2;
  ushort pad2;
  short x3;
  short y3;
  uchar u3;
  uchar v3;
  ushort pad3;
  void *pImg;
} ST_FT4;

typedef struct {
  ulong tag;
  uchar r0;
  uchar g0;
  uchar b0;
  uchar code;
  short x0;
  short y0;
  short w;
  short h;
} ST_TILE;

#define ITEM_BUF ({ uchar *a = ST_WORK(ST_LIST); uchar *b = ST_WORK(ST_NUM_SPRT); if (b < a) { b = a; } b; })

void St_select_item_m(void);
void St_select_menu_m(void);

extern ulong Brad_note_pages[];
extern ulong Chief_diary_pages[];
extern ulong Chris_diary_pages[];
extern ulong Chris_report_pages[];
extern ulong Dario_note_pages[];
extern ulong David_letter_pages[];
extern ulong Film_a_pages;
extern ulong Film_b_pages[];
extern ulong Film_c_pages;
extern ulong Internal_report_pages[];
extern ulong Jill_note_pages[];
extern ulong Jill_report_pages[];
extern ulong Journalist_note_pages[];
extern ulong Lab_security_manual_pages[];
extern ulong Ma121_progress_report_pages[];
extern ulong Mail_to_chief_pages[];
extern ulong Memo_to_leon_pages;
extern ulong Mercenary_log_pages[];
extern ulong Mother_virus_report_pages[];
extern ulong Operation_instructions_pages[];
extern ulong Operation_report2_pages[];
extern ulong Operation_report_pages[];
extern ulong P_epsilon_report_pages[];
extern ulong Pamphlet_pages[];
extern ulong Patrol_report_pages[];
extern ulong Police_memo_pages[];
extern ulong Rebecca_report_pages[];
extern ulong Recruit_pages;
extern ulong Robert_note_pages[];
extern ulong Rookie_hints_a_pages[];
extern ulong Rookie_hints_b_pages[];
extern ulong Secretary_diary_a_pages[];
extern ulong Secretary_diary_b_pages[];
extern ulong Sewer_manager_diary_pages[];
extern ulong Sewer_manager_fax_pages[];
extern ulong Synthesis_pages[];
extern ulong Umbrella_memo_pages[];
extern ulong User_registration_pages;
extern ulong Want_ad_pages[];
extern ulong Watchman_diary_pages[];
void (*St_itembox_proc_tbl[4])(void) = {St_fade_out_set, St_fade_out_wait, St_select_menu_m, St_select_item_m};
uchar Ibox_char_tbl[25][4] = {
  {128, 248, 128, 4},
  {128, 252, 128, 3},
  {128, 240, 77, 4},
  {128, 244, 77, 3},
  {140, 60, 3, 152},
  {143, 60, 3, 152},
  {128, 227, 39, 12},
  {128, 0, 128, 19},
  {128, 20, 128, 19},
  {128, 40, 62, 19},
  {190, 40, 62, 19},
  {136, 60, 2, 142},
  {138, 60, 2, 142},
  {128, 59, 8, 130},
  {128, 201, 8, 6},
  {128, 213, 8, 6},
  {128, 190, 6, 2},
  {128, 190, 6, 2},
  {128, 190, 6, 2},
  {128, 190, 6, 2},
  {128, 190, 6, 2},
  {148, 78, 20, 20},
  {148, 116, 20, 20},
  {128, 164, 55, 12},
  {144, 46, 47, 10}
};
uchar f4_tbl[2][4] = {{25, 96, 96, 96}, {87, 96, 96, 96}};
short Ibox_pos_tbl[25][2] = {
  {3, 0},
  {3, 149},
  {131, 0},
  {131, 149},
  {0, 0},
  {208, 0},
  {211, 0},
  {6, 6},
  {6, 128},
  {134, 6},
  {134, 128},
  {4, 6},
  {196, 6},
  {199, 12},
  {199, 5},
  {199, 143},
  {200, 13},
  {200, 13},
  {200, 13},
  {200, 13},
  {200, 13},
  {94, 5},
  {94, 127},
  {248, 0},
  {252, 1}
};
short Move_x = 0;
ushort Move_sw = 0;
ulong D_8012FB74[3] = {
  0x00000000, 0x00000000, 0x00000000
};
ulong Chris_diary_pages[3] = {
  0x084F0850, 0x08510852, 0x08530854
};
ulong Internal_report_pages[3] = {
  0x08550856, 0x08570858, 0x0859085A
};
ulong Memo_to_leon_pages = 0x085B085C;
ulong Police_memo_pages[2] = {
  0x085D085E, 0x085F0000
};
ulong Operation_report_pages[5] = {
  0x08600861, 0x08620863, 0x08640865, 0x08660867,
  0x08680869
};
ulong Mail_to_chief_pages[5] = {
  0x086A086B, 0x086C086D, 0x086E086F, 0x08700871,
  0x08720873
};
ulong Secretary_diary_a_pages[4] = {
  0x08760877, 0x08780879, 0x087A087B, 0x087C0000
};
ulong Secretary_diary_b_pages[3] = {
  0x087D087E, 0x087F0880, 0x08810000
};
ulong Operation_report2_pages[3] = {
  0x08820883, 0x08840885, 0x08860000
};
ulong User_registration_pages = 0x08870888;
ulong Film_a_pages = 0x0889088A;
ulong Film_b_pages[2] = {
  0x088B088C, 0x088D0000
};
ulong Film_c_pages = 0x088E088F;
ulong Patrol_report_pages[2] = {
  0x08900891, 0x08920893
};
ulong Watchman_diary_pages[5] = {
  0x08940895, 0x08960897, 0x08980899, 0x089A089B,
  0x089C0000
};
ulong Chief_diary_pages[4] = {
  0x089D089E, 0x089F08A0, 0x08A108A2, 0x08A30000
};
ulong Sewer_manager_diary_pages[5] = {
  0x08A408A5, 0x08A608A7, 0x08A808A9, 0x08AA08AB,
  0x08AC08AD
};
ulong Sewer_manager_fax_pages[3] = {
  0x08AE08AF, 0x08B008B1, 0x08B208B3
};
ulong Recruit_pages = 0x08B40000;
ulong Synthesis_pages[4] = {
  0x08B508B6, 0x08B708B8, 0x08B908BA, 0x08BB0000
};
ulong Lab_security_manual_pages[3] = {
  0x08BC08BD, 0x08BE08BF, 0x08C008C1
};
ulong P_epsilon_report_pages[3] = {
  0x08C208C3, 0x08C408C5, 0x08C60000
};
ulong Rookie_hints_a_pages[8] = {
  0x08C708C8, 0x08C908CA, 0x08CB08CC, 0x08CD08CE,
  0x08CF08D0, 0x08D108D2, 0x08D308D4, 0x08D508D6
};
ulong Rookie_hints_b_pages[8] = {
  0x08D708D8, 0x08D908DA, 0x08DB08DC, 0x08DD08DE,
  0x08DF08E0, 0x08E108E2, 0x08E308E4, 0x08E50000
};
ushort *File_page_tbl[25] = {
  (void *)&Chris_diary_pages, (void *)&Internal_report_pages, (void *)&Memo_to_leon_pages, (void *)&Police_memo_pages,
  (void *)&Operation_report_pages, (void *)&Mail_to_chief_pages, (void *)&Mail_to_chief_pages,
  (void *)&Secretary_diary_a_pages, (void *)&Secretary_diary_b_pages, (void *)&Operation_report2_pages,
  (void *)&User_registration_pages, (void *)&Film_a_pages, (void *)&Film_b_pages, (void *)&Film_c_pages,
  (void *)&Patrol_report_pages, (void *)&Watchman_diary_pages, (void *)&Chief_diary_pages,
  (void *)&Sewer_manager_diary_pages, (void *)&Sewer_manager_fax_pages, (void *)&Recruit_pages,
  (void *)&Synthesis_pages, (void *)&Lab_security_manual_pages, (void *)&P_epsilon_report_pages,
  (void *)&Rookie_hints_a_pages, (void *)&Rookie_hints_b_pages
};
ulong Jill_report_pages[2] = {
  0x08E608E7, 0x08E808E9
};
ulong Ma121_progress_report_pages[2] = {
  0x08EA08EB, 0x08EC08ED
};
ulong Operation_instructions_pages[2] = {
  0x08EE08EF, 0x08F00000
};
ulong Robert_note_pages[2] = {
  0x08F108F2, 0x08F308F4
};
ulong Dario_note_pages[3] = {
  0x08F508F6, 0x08F708F8, 0x08F90000
};
ulong Mercenary_log_pages[3] = {
  0x08FA08FB, 0x08FC08FD, 0x08FE08FF
};
ulong David_letter_pages[3] = {
  0x09000901, 0x09020903, 0x09040000
};
ulong Jill_note_pages[2] = {
  0x09050906, 0x09070908
};
ulong Rebecca_report_pages[3] = {
  0x0909090A, 0x090B090C, 0x090D0000
};
ulong Brad_note_pages[2] = {
  0x090E090F, 0x09100000
};
ulong Umbrella_memo_pages[2] = {
  0x09110912, 0x09130914
};
ulong Journalist_note_pages[2] = {
  0x09150916, 0x09170000
};
ulong Mother_virus_report_pages[2] = {
  0x09180919, 0x091A091B
};
ulong Chris_report_pages[5] = {
  0x091C091D, 0x091E091F, 0x09200921, 0x09220923,
  0x09240000
};
ulong Want_ad_pages[3] = {
  0x09250926, 0x09270928, 0x0929092A
};
ulong Pamphlet_pages[2] = {
  0x092B092C, 0x092D092E
};
ushort *File_page_tbl2[16] = {
  (void *)&Jill_report_pages, (void *)&Ma121_progress_report_pages, (void *)&Operation_instructions_pages,
  (void *)&Robert_note_pages, (void *)&Dario_note_pages, (void *)&Mercenary_log_pages, (void *)&David_letter_pages,
  (void *)&Jill_note_pages, (void *)&Rebecca_report_pages, (void *)&Brad_note_pages, (void *)&Umbrella_memo_pages,
  (void *)&Journalist_note_pages, (void *)&Mother_virus_report_pages, (void *)&Chris_report_pages,
  (void *)&Want_ad_pages, (void *)&Pamphlet_pages
};

void St_init01(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ulong i;

  pSt = &St;
  pG = &G;
  Item_img_load(ITEM_BUF + 0xa64);
  St.Main_rtn = ST_RTN_MAIN;
  St.Sub_rtn0 = ST_IBOX0_SELECT_ITEM;
  St.Ibox_moxe = 0;
  St.Ibox_sel = 0;
  St_init_itembox();
  Pix_trans_pl(7, pG->Item_boxwork[pSt->Ibox_sel].Id,
               (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[pSt->Ibox_sel].Id * 1200));
  i = 5;
  Move_x = 1;
  Move_sw = 0;
  do {
    i--;
    Pix_trans_pl(i * 3 + 10, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id,
                 (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id * 1200));
  } while (i != 0);
  Fade_set(512, -6144, 7, 1);
  do {
    Task_sleep(1);
    Gfx_sprite_reset();
    St_disp_message();
    St_disp_itemlist();
    St_disp_equip();
    St_disp_name(16, 175, 2, pG->Item_work[pSt->Icursol_main].Id);
    St_disp_itembox();
    St_disp_num();
    St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
  } while (Fade_status(0) == 0);
  Sub_thread_mode_set(1);
}

void St_main01(void) {
  STATUS *pSt;
  GLOBAL *pG;

  pSt = &St;
  pG = &G;
  pSt->Exit_flg = 1;
  Gfx_sprite_reset();
  St_disp_message();
  St_disp_itemlist();
  St_disp_equip();
  (*St_itembox_proc_tbl[pSt->Sub_rtn0])();
  St_disp_itembox();
  St_disp_num();
  St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
}

void St_select_menu_m(void) {
  if (G.Padd1 & PAD_DOWN) {
    St.Sub_rtn0++;
    St.Icursol_main = 1;
    Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
  } else if (G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) {
    Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
    St.Sub_rtn0 = ST_FADE_OUT_SET;
  }
}

void St_select_item_m(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ulong c_old;
  long i;

  pSt = &St;
  pG = &G;
  switch (pSt->Sub_rtn1) {
    case ST_IBOX_ITEM_SEL:
      c_old = pSt->Icursol_main;
      if (G.System_flg & SYS_PAD_REPEAT) {
        if ((pG->Padd1 & PAD_RIGHT) && pSt->Icursol_main < pG->Max_item_num - 1) {
          if (pG->Item_work[pSt->Icursol_main].Size == 1) {
            pSt->Icursol_main++;
          }
          pSt->Icursol_main++;
        }
        if ((pG->Padd1 & PAD_LEFT) && pSt->Icursol_main != 0 && pSt->Icursol_main != ST_SLOT_SPECIAL) {
          if (pG->Item_work[pSt->Icursol_main].Size == 2) {
            if (pSt->Icursol_main == 1) {
              pSt->Icursol_main++;
            } else {
              pSt->Icursol_main--;
            }
          }
          pSt->Icursol_main--;
        }
        if (pG->Padd1 & PAD_DOWN) {
          if (pSt->Icursol_main < pG->Max_item_num - 2) {
            pSt->Icursol_main += 2;
          } else if (pSt->Icursol_main == ST_SLOT_SPECIAL) {
            pSt->Icursol_main = 1;
          }
        }
        if (pG->Padd1 & PAD_UP) {
          if (pSt->Icursol_main >= 2 && pSt->Icursol_main != ST_SLOT_SPECIAL) {
            pSt->Icursol_main -= 2;
          } else {
            pSt->Sub_rtn0--;
            c_old = 10;
          }
        }
        if (c_old != pSt->Icursol_main) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (pG->Key_trg & KEY_CONFIRM) {
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        pSt->Sub_rtn1 = ST_IBOX_BOX_SEL;
      } else if (pG->Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      } else if ((G.Key_trg & KEY_STATUS) && St.Exit_flg == 1) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        St.Sub_rtn0 = ST_FADE_OUT_WAIT;
      }
      break;
    case ST_IBOX_BOX_SEL:
      if (G.System_flg & SYS_PAD_REPEAT) {
        if (pG->Padd1 & PAD_UP) {
          Snd_se_stad(SE_BIT(SE_ROOM, 20, 0), 0);
          pSt->Sub_rtn1 = ST_IBOX_SCROLL_UP;
          Pix_trans_pl(7, pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id,
                       (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id * 1200));
          break;
        } else if (pG->Padd1 & PAD_DOWN) {
          Snd_se_stad(SE_BIT(SE_ROOM, 20, 0), 0);
          pSt->Sub_rtn1 = ST_IBOX_SCROLL_DOWN;
          Pix_trans_pl(7, pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id,
                       (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id * 1200));
          break;
        } else if (pG->Padd1 & PAD_C_DOWN) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          pSt->Ibox_sel = (pSt->Ibox_sel - 5) & 0x3f;
          goto reload;
        } else if (pG->Padd1 & PAD_R) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          pSt->Ibox_sel = (pSt->Ibox_sel + 5) & 0x3f;
          goto reload;
        }
      }
      if (pG->Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn1 = ST_IBOX_ITEM_SEL;
      } else if (pG->Key_trg & KEY_CONFIRM) {
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        pSt->Sub_rtn1 = ST_IBOX_EXCHANGE;
      }
      break;
    case ST_IBOX_SCROLL_UP:
      pSt->Exit_flg = 0;
      if (pSt->Sub_rtn2++ >= 6) {
        if (!(pG->Padd1 & PAD_UP)) {
          pSt->Sub_rtn1 = ST_IBOX_BOX_SEL;
        } else {
          Snd_se_stad(SE_BIT(SE_ROOM, 20, 0), 0);
        }
        pSt->Ibox_moxe = 0;
        pSt->Sub_rtn2 = 0;
        pSt->Ibox_sel = (pSt->Ibox_sel - 1) & 0x3f;
      reload:
        Pix_trans_pl(7, pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id,
                     (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id * 1200));
        for (i = 0; i < 5; i++) {
          Pix_trans_pl(i * 3 + 10, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id,
                       (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id * 1200));
        }
      } else {
        pSt->Ibox_moxe += 3;
      }
      if (pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id) {
        St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 9 + St.Ibox_moxe, 6,
                     pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f].Id);
      } else {
        St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 9 + St.Ibox_moxe, 6, 100);
      }
      break;
    case ST_IBOX_SCROLL_DOWN:
      pSt->Exit_flg = 0;
      if (pSt->Sub_rtn2++ >= 6) {
        if (!(pG->Padd1 & PAD_DOWN)) {
          pSt->Sub_rtn1 = ST_IBOX_BOX_SEL;
        } else {
          Snd_se_stad(SE_BIT(SE_ROOM, 20, 0), 0);
        }
        pSt->Ibox_moxe = 0;
        pSt->Sub_rtn2 = 0;
        pSt->Ibox_sel = (pSt->Ibox_sel + 1) & 0x3f;
        Pix_trans_pl(7, pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id,
                     (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id * 1200));
        for (i = 0; i < 5; i++) {
          Pix_trans_pl(i * 3 + 10, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id,
                       (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Id * 1200));
        }
      } else {
        pSt->Ibox_moxe -= 3;
      }
      if (pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id) {
        St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 129 + St.Ibox_moxe, 6,
                     pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f].Id);
      } else {
        St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 129 + St.Ibox_moxe, 6, 100);
      }
      break;
    case ST_IBOX_EXCHANGE:
      pSt->Exit_flg = 0;
      pSt->Sub_rtn1 = ST_IBOX_ITEM_SEL;
      Exchange_item();
      break;
    case ST_IBOX_FULL_WAIT:
      pSt->Exit_flg = 0;
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        pSt->Sub_rtn1 = ST_IBOX_BOX_SEL;
      }
      return;
  }
  St_disp_name(16, 175, 6, pG->Item_work[pSt->Icursol_main].Id);
}

void Exchange_item(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ITEM_WORK bk_work;
  long space_num;
  ulong sel;
  ulong main;
  ulong type;
  ulong sel_id;
  ulong sel_num;
  ulong i;
  ITEM_DATA *pT;
  pSt = &St;
  pG = &G;
  main = pSt->Icursol_main;
  bk_work.Id = pG->Item_work[main].Id;
  bk_work.Num = pG->Item_work[main].Num;
  sel = (pSt->Ibox_sel + 2) & 0x3f;
  bk_work.Size = pG->Item_work[main].Size;
  type = (pG->Item_work[main].Size != 0) * 2;
  if (pG->Item_boxwork[sel].Size) {
    type++;
  }
  sel_id = pG->Item_boxwork[sel].Id;
  sel_num = pG->Item_boxwork[sel].Num;
  if (sel_id - 20 < 12) {
    if (sel_id == pG->Item_work[main].Id) {
      pT = &Item_data_tbl[sel_id];
      if (pG->Item_work[main].Num == pT->Item_max) {
        i = pG->Item_work[main].Num;
        pG->Item_work[main].Num = sel_num;
        pG->Item_boxwork[sel].Num = i;
        return;
      }
      i = pG->Item_work[main].Num + sel_num;
      if (pT->Item_max < i) {
        pG->Item_work[main].Num = pT->Item_max;
        pG->Item_boxwork[sel].Num = i - pT->Item_max;
        return;
      }
      goto add;
    }
    if (pG->Item_work[main].Id == ITEM_NONE) {
      i = 0;
      do {
        if (sel_id == pG->Item_work[i].Id && pG->Item_work[i].Num <= Item_data_tbl[sel_id].Item_max - sel_num) {
          main = i;
        add:
          pG->Item_work[main].Num += sel_num;
          pG->Item_boxwork[sel].Id = ITEM_NONE;
          pG->Item_boxwork[sel].Num = 0;
          pG->Item_boxwork[sel].Size = 0;
          Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + (pG->Item_boxwork[sel].Id) * 1200));
          return;
        }
      } while (++i < pG->Max_item_num);
    }
  }
  switch (type) {
    case 0:
      if (pSt->Equip_item_no == main) {
        pSt->Equip_item_no = ST_EQUIP_NONE;
        pSt->Equip_item_id = ITEM_NONE;
      }
      space_num = Search_item(0);
      if (space_num < main) {
        main = space_num;
      }
      pG->Item_work[main].Id = pG->Item_boxwork[sel].Id;
      pG->Item_work[main].Num = pG->Item_boxwork[sel].Num;
      pG->Item_work[main].Size = pG->Item_boxwork[sel].Size;
      pG->Item_boxwork[sel].Id = bk_work.Id;
      pG->Item_boxwork[sel].Num = bk_work.Num;
      pG->Item_boxwork[sel].Size = bk_work.Size;
      Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[sel].Id * 1200));
      Pix_trans((main >> 1) + main, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_work[main].Id * 1200));
      Sort_item();
      break;
    case 1:
      space_num = Search_item(1);
      if (space_num == 1 && pG->Item_work[main].Id == ITEM_NONE) {
      full:
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_NEED_SPACE, 0);
        pSt->Sub_rtn1 = ST_IBOX_FULL_WAIT;
        break;
      }
      if (space_num == 0) {
        goto full;
      }
      if (pSt->Equip_item_no == main) {
        pSt->Equip_item_no = ST_EQUIP_NONE;
        pSt->Equip_item_id = ITEM_NONE;
      }
      pG->Item_work[main].Id = ITEM_NONE;
      Sort_item();
      Shift_item(1);
      pG->Item_work[0].Id = pG->Item_work[1].Id = pG->Item_boxwork[sel].Id;
      pG->Item_work[0].Num = pG->Item_work[1].Num = pG->Item_boxwork[sel].Num;
      pG->Item_work[0].Size = 1;
      pG->Item_work[1].Size = 2;
      pG->Item_boxwork[sel].Id = bk_work.Id;
      pG->Item_boxwork[sel].Num = bk_work.Num;
      pG->Item_boxwork[sel].Size = bk_work.Size;
      Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[sel].Id * 1200));
      Pix_trans(0, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_work[0].Id * 1200));
      Pix_trans(1, (ulong *)(ITEM_BUF + 0xa64 + ((pG->Item_work[0].Id + 86)) * 1200));
      break;
    case 2:
      if (pG->Item_work[main].Size == 2) {
        if (pSt->Equip_item_no == main || pSt->Equip_item_no == main - 1) {
          pSt->Equip_item_no = ST_EQUIP_NONE;
          pSt->Equip_item_id = ITEM_NONE;
        }
        pG->Item_work[main].Id = ITEM_NONE;
        Sort_item();
        pG->Item_work[main - 1].Id = ITEM_NONE;
        Sort_item();
      } else if (pG->Item_work[main].Size == 1) {
        if (pSt->Equip_item_no == main || pSt->Equip_item_no == main + 1) {
          pSt->Equip_item_no = ST_EQUIP_NONE;
          pSt->Equip_item_id = ITEM_NONE;
        }
        pG->Item_work[main].Id = ITEM_NONE;
        Sort_item();
        pG->Item_work[main].Id = ITEM_NONE;
        Sort_item();
      }
      space_num = Search_item(0);
      pG->Item_work[space_num].Id = pG->Item_boxwork[sel].Id;
      pG->Item_work[space_num].Num = pG->Item_boxwork[sel].Num;
      pG->Item_work[space_num].Size = pG->Item_boxwork[sel].Size;
      pG->Item_boxwork[sel].Id = bk_work.Id;
      pG->Item_boxwork[sel].Num = bk_work.Num;
      pG->Item_boxwork[sel].Size = 3;
      Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[sel].Id * 1200));
      Pix_trans(space_num / 2 + space_num, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_work[space_num].Id * 1200));
      break;
    case 3:
      if (pG->Item_work[main].Size == 1) {
        if (pSt->Equip_item_no == main || pSt->Equip_item_no == main + 1) {
          pSt->Equip_item_no = ST_EQUIP_NONE;
          pSt->Equip_item_id = ITEM_NONE;
        }
        pG->Item_work[main].Id = pG->Item_work[main + 1].Id = pG->Item_boxwork[sel].Id;
        pG->Item_work[main].Num = pG->Item_work[main + 1].Num = pG->Item_boxwork[sel].Num;
        pG->Item_work[main].Size = 1;
        pG->Item_work[main + 1].Size = 2;
        pG->Item_boxwork[sel].Id = bk_work.Id;
        pG->Item_boxwork[sel].Num = bk_work.Num;
        pG->Item_boxwork[sel].Size = 3;
        Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[sel].Id * 1200));
        Pix_trans((main >> 1) + main, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_work[main].Id * 1200));
        Pix_trans(((main + 1) >> 1) + main + 1, (ulong *)(ITEM_BUF + 0xa64 + ((pG->Item_work[main].Id + 86)) * 1200));
      } else {
        if (pSt->Equip_item_no == main || pSt->Equip_item_no == main - 1) {
          pSt->Equip_item_no = ST_EQUIP_NONE;
          pSt->Equip_item_id = ITEM_NONE;
        }
        pG->Item_work[main].Id = pG->Item_work[main - 1].Id = pG->Item_boxwork[sel].Id;
        pG->Item_work[main].Num = pG->Item_work[main - 1].Num = pG->Item_boxwork[sel].Num;
        pG->Item_work[main].Size = 2;
        pG->Item_work[main - 1].Size = 1;
        pG->Item_boxwork[sel].Id = bk_work.Id;
        pG->Item_boxwork[sel].Num = bk_work.Num;
        pG->Item_boxwork[sel].Size = 3;
        Pix_trans_pl(16, pG->Item_boxwork[sel].Id, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_boxwork[sel].Id * 1200));
        Pix_trans((main >> 1) + main, (ulong *)(ITEM_BUF + 0xa64 + ((pG->Item_work[main].Id + 86)) * 1200));
        Pix_trans(((main - 1) >> 1) + main - 1, (ulong *)(ITEM_BUF + 0xa64 + pG->Item_work[main].Id * 1200));
      }
      break;
  }
}

void St_init_itembox(void) {
  SPRT *sp;
  ST_FT4 *ft4;
  LINE_F2 *lg2;
  LINE_F2 *lf2;
  ulong i;
  ushort j;

  lg2 = (LINE_F2 *)ST_WORK(ST_ITEMBOX_TILE);
  lf2 = (LINE_F2 *)ST_WORK(ST_ITEMBOX_LINE);
  ft4 = (ST_FT4 *)ST_WORK(ST_ITEMBOX_FT4);
  sp = (SPRT *)ST_WORK(ST_ITEMBOX_SPRT);
  j = 0;
  i = 25;
  do {
    i--;
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, Ibox_char_tbl[i][0], Ibox_char_tbl[i][1]);
    setWH(sp, Ibox_char_tbl[i][2], Ibox_char_tbl[i][3]);
    sp->clut = j;
    sp->pImg = &Ibox_img;
    sp++;
  } while (i != 0);
  j = 30;
  i = 6;
  do {
    i--;
    setUVWH(ft4, 40, (ushort)(i * 30 + 30), 40, j);
    ft4->pImg = &Ibox_sub_img;
    ft4->clut = 0x200;
    setSemiTrans_ft4(ft4, 0);
    setRGB0_ft4(ft4, 128, 128, 128);
    ft4++;
  } while (i != 0);
  i = 2;
  do {
    i--;
    SetSemiTrans(lg2, 0);
    setRGB1(lg2, 32, 32, 64);
    lg2++;
  } while (i != 0);
  i = 6;
  do {
    i--;
    setRGB0_line(lf2, 128, 32, 32);
    setSemiTrans_line(lf2, 0);
    lf2->code = 0;
    lf2++;
  } while (i != 0);
  St.Ibox_pos_x = 7;
  St.Ibox_pos_y = 14;
}

void St_disp_itembox(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ST_FT4 *pft4;
  ST_TILE *pt;
  ST_FT4 *pft4s;
  LINE_F2 *lf2;
  SPRT *sp;
  long x;
  long y;
  ulong i;
  long add_x;
  long add_y;
  long sel;

  pt = (ST_TILE *)ST_WORK(ST_ITEMBOX_TILE);
  lf2 = (LINE_F2 *)ST_WORK(ST_ITEMBOX_LINE);
  pft4 = (ST_FT4 *)ST_WORK(ST_ITEMBOX_FT4);
  pft4s = pft4;
  sp = (SPRT *)ST_WORK(ST_ITEMBOX_SPRT);
  pSt = &St;
  pG = &G;
  x = pSt->Ibox_pos_x;
  y = pSt->Ibox_pos_y;
  if (Move_sw) {
    Move_x -= 2;
  } else {
    Move_x += 2;
  }
  if (Move_x > 62) {
    Move_x = 63;
    Move_sw = 1;
  }
  if (Move_x <= 0) {
    Move_x = 0;
    Move_sw = 0;
  }
  i = 2;
  do {
    i--;
    pt->x0 = x + 6;
    pt->y0 = f4_tbl[i][0] + y;
    pt->w = 191;
    pt->h = 41;
    setRGB1(pt, f4_tbl[i][1], f4_tbl[i][2], f4_tbl[i][3]);
    pt++;
  } while (i != 0);
  setXY0(sp, Ibox_pos_tbl[24][0] + x, Ibox_pos_tbl[24][1] + y);
  sp->pImg = &Status_parts_img;
  sp->clut = 0xc0;
  if (pSt->Sub_rtn0 == ST_IBOX0_SELECT_MENU) {
    setRGB0(sp, 128, 128, 128);
  } else {
    setRGB0(sp, 64, 64, 64);
  }
  sp++;
  setXY0(sp, Ibox_pos_tbl[23][0] + x, Ibox_pos_tbl[23][1] + y);
  sp->pImg = &Status_img;
  sp->clut = 0;
  sp++;
  setXY0(sp, Ibox_pos_tbl[22][0] + x, Ibox_pos_tbl[22][1] + y);
  if ((pG->Padd1 & (PAD_DOWN | PAD_R)) && pSt->Sub_rtn1) {
    setUV0(sp, 18, 100);
  } else {
    setUV0(sp, 18, 120);
  }
  sp++;
  setXY0(sp, Ibox_pos_tbl[21][0] + x, Ibox_pos_tbl[21][1] + y);
  if ((pG->Padd1 & (PAD_UP | PAD_C_DOWN)) && pSt->Sub_rtn1) {
    setUV0(sp, 18, 60);
  } else {
    setUV0(sp, 18, 80);
  }
  sp++;
  i = 5;
  do {
    i--;
    setXY0(sp, Ibox_pos_tbl[20 - i][0] + x, Ibox_pos_tbl[20 - i][1] + y + ((pSt->Ibox_sel + i) & 0x3f) * 2);
    sp++;
  } while (i != 0);
  i = 16;
  do {
    i--;
    setXY0(sp, Ibox_pos_tbl[i][0] + x, Ibox_pos_tbl[i][1] + y);
    sp++;
  } while (i != 0);
  if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_UP || pSt->Sub_rtn1 == ST_IBOX_SCROLL_DOWN) {
    if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_UP) {
      add_y = -20;
      sel = -1;
    }
    if (pSt->Sub_rtn1 == ST_IBOX_SCROLL_DOWN) {
      add_y = 100;
      sel = 5;
    }
    if (pG->Item_boxwork[(pSt->Ibox_sel + sel) & 0x3f].Size) {
      setUVWH(pft4, 40, 0, 80, 30);
      add_x = 48;
    } else {
      setUVWH(pft4, 40, 0, 40, 30);
      add_x = 24;
    }
    setXY4(pft4, (ushort)(pSt->Ibox_pos_x + 146), (ushort)(pSt->Ibox_pos_y + 27 + add_y + pSt->Ibox_moxe),
           (ushort)(pSt->Ibox_pos_x + add_x + 147), (ushort)(pSt->Ibox_pos_y + 27 + add_y + pSt->Ibox_moxe),
           (ushort)(pSt->Ibox_pos_x + 146), (ushort)(pSt->Ibox_pos_y + 46 + add_y + pSt->Ibox_moxe),
           (ushort)(pSt->Ibox_pos_x + add_x + 147), (ushort)(pSt->Ibox_pos_y + 46 + add_y + pSt->Ibox_moxe));
  } else {
    pft4s++;
  }
  pft4++;
  i = 5;
  do {
    i--;
    if (pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3f].Size) {
      setUVWH(pft4, 40, (ushort)(i * 30 + 30), 80, 30);
      add_x = 48;
    } else {
      setUVWH(pft4, 40, (ushort)(i * 30 + 30), 40, 30);
      add_x = 24;
    }
    setXY4(pft4, (ushort)(x + 146), (ushort)(y + 27 + i * 20 + pSt->Ibox_moxe), (ushort)(x + add_x + 147),
           (ushort)(y + 27 + i * 20 + pSt->Ibox_moxe), (ushort)(x + 146), (ushort)(y + 46 + i * 20 + pSt->Ibox_moxe),
           (ushort)(x + add_x + 147), (ushort)(y + 46 + i * 20 + pSt->Ibox_moxe));
    pft4++;
    if (pG->Item_boxwork[(i + pSt->Ibox_sel) & 0x3f].Id) {
      St_disp_name(x + 7, i * 20 + 29 + y + pSt->Ibox_moxe, 6, pG->Item_boxwork[(i + pSt->Ibox_sel) & 0x3f].Id);
    } else {
      St_disp_name(x + 7, i * 20 + 29 + y + pSt->Ibox_moxe, 6, 100);
    }
  } while (i != 0);
  setXYWH(lf2, (ushort)(x + 5), (ushort)(y + 7 + (63 - ((pSt->Ibox_sel - 4) & 0x3f)) * 20 + pSt->Ibox_moxe),
          (ushort)(x + 196), (ushort)(y + 7 + (63 - ((pSt->Ibox_sel - 4) & 0x3f)) * 20 + pSt->Ibox_moxe));
  if (((pSt->Ibox_sel + 2) & 0x3fU) < 5 || ((pSt->Ibox_sel + 2) & 0x3fU) == 63) {
    lf2++;
  }
  i = 2;
  do {
    i--;
    setXYWH(lf2, (ushort)(x + 5), (ushort)(y + 66 + i * 20), (ushort)(x + 196), (ushort)(y + 66 + i * 20));
    if (pSt->Sub_rtn1) {
      setRGB0_line(lf2, (uchar)(Move_x + 80), (uchar)(Move_x + 64), (uchar)Move_x & 0x1f);
    } else {
      setRGB0_line(lf2, 48, 32, 8);
    }
    lf2++;
  } while (i != 0);
  Gfx_sprite_reset();
  do {
    pft4--;
    G.pOt1 = Gfx_poly_ft4(G.pOt1, pft4, 0);
  } while (pft4s < pft4);
  do {
    Gfx_sprite_reset();
    sp--;
    G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
  } while ((SPRT *)ST_WORK(ST_ITEMBOX_SPRT) < sp);
  do {
    lf2--;
    G.pOt1 = Gfx_tile(G.pOt1, lf2);
  } while ((LINE_F2 *)ST_WORK(ST_ITEMBOX_LINE) < lf2);
  Gfx_sprite_reset();
  do {
    pt--;
    pt->code = 0x60;
    G.pOt2 = Gfx_fill_box(G.pOt2, pt);
  } while ((ST_TILE *)ST_WORK(ST_ITEMBOX_TILE) < pt);
}

void File_page_load(void) {
  STATUS *pSt = &St;
  long i;
  ushort *pTbl;
  uchar *p;
  uchar *pEnd;
  long n;
  uchar h;
  uchar r;

  for (i = 14; i >= 0; i--) {
    File_line[i] = 0;
  }
  if (!File2_flg) {
    n = G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file];
    pTbl = File_page_tbl[n];
  } else {
    h = pSt->F_sel_file / 2;
    r = pSt->F_sel_file % 2;
    if (r == 0) {
      n = G.File2_tag[h] >> 4;
    } else {
      n = G.File2_tag[h] & 0xf;
    }
    pTbl = File_page_tbl2[n];
  }
  pEnd = Ovl_area + (ushort)File_read(pTbl[pSt->F_page_no], Ovl_area, 0, "FILE TXT");
  p = Ovl_area;
  i = 0;
  while (p < pEnd) {
    File_line[i++] = p;
    while (p < pEnd && *p != 13) {
      p++;
    }
    if (p >= pEnd) {
      break;
    }
    if (*p == 13) {
      *p = 0;
      p += 2;
    }
  }
  if (i >= 15) {
    Task_exit();
  }
  *p = 0;
}

void St_init02(void) {
  STATUS *pSt = &St;
  ulong n;
  ulong t;
  uchar *p;
  uchar *q;

  if (G.Get_item_id < ITEM_FILE_START) {
    St.Main_rtn = ST_RTN_MAIN;
    pSt->Sub_rtn0 = ST_GET_CHECK;
    pSt->File_flg = 0;
    pGet_item_pix = Tex_load_buf(ST_WORK(ST_TEX), Item_img, Item_img_id[G.Get_item_id], 1);
    File_read(Item_img_file[G.Get_item_id], pGet_item_pix, 0, "ITP");
    if (G.Get_item_id >= ITEM_SPARKSHOT && G.Get_item_id < ITEM_WEAPON_END) {
      File_read(Item_img_file[G.Get_item_id + 0x56], pGet_item_pix + 0x12c, 0, "ITP");
    }
    St_init_disp_itp(1);
    St_init_disp_frame(0);
    Fade_set(0x200, -0x1800, 7, 1);
    do {
      Task_sleep(1);
      St_disp_message();
      St_disp_itemlist();
      St_disp_equip();
      St_disp_ECG(Check_pl_life());
      St_disp_face();
      St_disp_frame(0);
      St_disp_menu0();
      St_disp_num();
      St_disp_itp(1);
    } while (!Fade_status(0));
  } else {
    n = St_file_add(G.Get_item_id - ITEM_FILE_START);
    pSt->F_sel_book = n >> 3;
    pSt->F_sel_file = n & 7;
    pSt->F_page_no = 0;
    pSt->File_flg = 1;
    if (G.Get_item_id >= 0x81 && G.Get_item_id < 0x91) {
      pSt->F_sel_book = ST_BOOK_FILE2;
      pSt->F_sel_file = n;
      t = 1;
      File2_flg = t;
    } else {
      File2_flg = 0;
    }
    File_page_load();
    Bg_set_mode(2, 1);
    q = ST_WORK(ST_LIST);
    p = ST_WORK(ST_NUM_SPRT);
    if (p < q) {
      p = q;
    }
    St_init_disp_file(p + 0xa64);
    pSt->File_pos_x = 0x138;
    pSt->Main_rtn = ST_RTN_MAIN;
    pSt->Sub_rtn0 = ST_GET_FILE;
    pSt->Sub_rtn1 = ST_GETF_NEXT_IN;
    Fade_set(0x200, -0x1800, 7, 1);
    do {
      Task_sleep(1);
      St_disp_file();
    } while (!Fade_status(0));
    Snd_se_stad(SE_BIT(SE_CORE, 8, 0), 0);
  }
  Sub_thread_mode_set(1);
}
