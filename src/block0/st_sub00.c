#include "common/common.h"
#include "block0/st_work.h"
#include "block0/stage.h"
#include "block0/n64gfx.h"

typedef struct {
  uchar Key_no;
  uchar Map_no;
  uchar Uv;
  uchar Flg;
  short X;
  short Y;
} MAP_DOOR;

extern uchar bk_cut;
extern MAP_STAGE_INFO Map_info[];
extern void (*Status_direct_map_proc_tbl[])(void);
extern void (*Status_map_view_proc_tbl[])(void);
extern FILE_DATA File_data[25];
extern void (*Status_menu0_proc_tbl[])(void);
typedef struct {
  ulong Attribute;
  short M[3][3];
  long Pos_x;
  long Pos_y;
  long Pos_z;
  short Old_x;
  short Old_y;
  short Old_z;
  uchar unk_2a[0x2a];
  short Cdir_x;
  short Cdir_y;
  short Cdir_z;
  ulong Poly_rgb;
  MATRIX *pSuper;
  uchar unk_64[4];
  MODEL_GFX Gw;
} ST_FMODEL;
extern FILE_DATA File_data2[];
void St_init_disp_filesel(uchar *p);
void St_init_disp_file(uchar *p);
void St_disp_filesel(void);
void St_disp_file2(void);
void ST_Om_trans(void);
void File_page_load(void);
void View_points_get(long *pVp, long *pVr);

void St_disp_map_view(void);
void Mapping_tim_dummy(void *p);
void St_disp_ECG(ulong Life);
ulong Check_pl_life(void);
void St_disp_face(void);
void St_disp_menu0(void);
void St_init_map_door(void);
void St_com_mix(void);
void St_com_inspect(void);
void St_init_disp_map(void);
ulong Check_map_no(ulong stage, ulong room);
ulong Check_room_no(ulong map_no, ulong room);
unsigned long (*Gfx_sprite(unsigned long (*pDl)[2], void *pItem, ulong, ulong))[2];

#define ITEM_BUF ({ uchar *a = ST_WORK(ST_LIST); uchar *b = ST_WORK(ST_NUM_SPRT); if (b < a) { b = a; } b; })

void St_map_view_exit(void);
void St_menu0_file(void);
void St_menu0_item(void);
void St_menu0_map(void);
void St_menu0_select(void);
void St_menu1_map(void);
void St_tex_free(void);

TEX_HDR Status_parts_img = {0};
uchar Map_img[28] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
TEX_HDR File_img = {0};
ulong D_8012F5D8[2] = {0, 0};
ushort Item_img_id[390] = {
  0x1550, 0x1551, 0x1552, 0x1553, 0x1554, 0x1555, 0x1556, 0x1557, 0x1558, 0x1559, 0x155A, 0x155B, 0x155C, 0x155D,
  0x155E, 0x155F, 0x1560, 0x1561, 0x1562, 0x1563, 0x1564, 0x1565, 0x1566, 0x1567, 0x1568, 0x1569, 0x156A, 0x156B,
  0x156C, 0x156D, 0x156E, 0x156F, 0x1570, 0x1571, 0x1572, 0x1573, 0x1574, 0x1575, 0x1576, 0x1577, 0x1578, 0x1579,
  0x157A, 0x157B, 0x157C, 0x157D, 0x157E, 0x157F, 0x1580, 0x1581, 0x1582, 0x1583, 0x1584, 0x1585, 0x1586, 0x1587,
  0x1588, 0x1589, 0x158A, 0x158B, 0x158C, 0x158D, 0x158E, 0x158F, 0x1590, 0x1591, 0x1592, 0x1593, 0x1594, 0x1595,
  0x1596, 0x1597, 0x1598, 0x1599, 0x159A, 0x159B, 0x159C, 0x159D, 0x159E, 0x159F, 0x15A0, 0x15A1, 0x15A2, 0x15A3,
  0x15A4, 0x15A5, 0x15A6, 0x15A7, 0x15A8, 0x15A9, 0x15AA, 0x15AB, 0x15AC, 0x15AD, 0x15AE, 0x15AF, 0x15B0, 0x15B1,
  0x15B2, 0x15B3, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0,
  0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0xDA60,
  0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0,
  0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
  0, 0x5840, 0, 0x5840, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0,
  0x4840, 0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xC260, 0, 0x4040, 0, 0x4040,
  0, 0xBA60, 0, 0x3840, 0, 0x3840, 0, 0x3840, 0, 0xBA60, 0, 0x3840, 0, 0x3840, 0, 0x3840, 0, 0xBA60, 0, 0x3840, 0,
  0x3840, 0, 0x3840, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
  0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0,
  0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xBA60, 0, 0x3840, 0, 0x3840,
  0, 0x5040, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0,
  0x5840, 0, 0xD260, 0, 0x5040, 0, 0x5040, 0, 0x5040, 0, 0x5040, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
  0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0,
  0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840
};
ushort Map_img_id[20] = {
  0x15C4, 0x15C5, 0x15C6, 0x15C7, 0x15C8, 0x15C9, 0x15CA, 0x15CB, 0x15CC, 0x15CD, 0x15CE, 0x15CF, 0x15D0, 0x15D1,
  0x15D2, 0x15D3, 0x15D4, 0x15D5, 0x15D6, 0x15D7
};
void (*Status_menu0_proc_tbl[7])(void) = {St_fade_out_set, St_fade_out_wait, St_menu0_select, St_menu0_item,
                                          St_menu0_map, St_menu0_file, St_tex_free};
MDL_GRP *pFile_tag_sel = 0;
MDL_GRP *pFile_tag = 0;
long St_file_tmd[4] = {0x697, 0x69F, 0x6A7, 0x6AF};
uchar File_slide_tbl[12] = {1, 2, 4, 6, 8, 10, 16, 32, 48, 64, 96, 112};
uchar File_offset[28] = {
  0, 7, 14, 17, 21, 32, 43, 54, 62, 68, 76, 79, 83, 88, 92, 97, 107, 115, 126, 133, 136, 144, 151, 157, 174, 0, 0, 0
};
uchar map_up_floor[24] = {0, 0, 3, 4, 0, 2, 0, 0, 7, 0, 0, 0, 0, 0, 13, 14, 15, 16, 0, 0, 0, 0, 0, 0};
uchar map_down_floor[24] = {0, 0, 5, 2, 3, 0, 0, 8, 0, 0, 0, 0, 0, 14, 15, 16, 17, 0, 0, 0, 0, 0, 0, 0};
MAP_DOOR Map_door_tbl[14] = {
  {4, 2, 3, 1, 244, 135},
  {19, 2, 2, 1, 244, 91},
  {12, 2, 2, 0, 211, 122},
  {13, 2, 1, 0, 201, 82},
  {8, 2, 1, 0, 101, 108},
  {5, 2, 0, 0, 55, 140},
  {9, 3, 128, 0, 64, 159},
  {14, 5, 2, 1, 247, 137},
  {14, 5, 2, 1, 249, 137},
  {22, 13, 1, 0, 176, 123},
  {22, 13, 1, 0, 176, 125},
  {24, 16, 66, 0, 148, 53},
  {21, 16, 0, 1, 203, 172},
  {23, 17, 0, 0, 71, 60}
};
uchar Map_char_tbl[2][4] = {{0, 0, 96, 32}, {96, 0, 32, 48}};
void (*Status_direct_map_proc_tbl[3])(void) = {St_fade_out_set, St_fade_out_wait, St_menu1_map};
uchar Map_view_room_tbl[8] = {22, 10, 26, 7, 8, 0, 0, 0};
void (*Status_map_view_proc_tbl[3])(void) = {St_fade_out_set, St_fade_out_wait, St_map_view_exit};
uchar Item_img[28] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
TEX_HDR Map_door_img = {0};
long bk_v_p[3] = {0, 0, 0};
long bk_v_r[5] = {0, 0, 0, 0, 0};
uchar shot BSS = {0};
uchar D_8013A381 BSS = {0};
ushort D_8013A382 BSS = {0};
uchar *pSt_tex_top BSS = {0};
long bk_sub_thread BSS = {0};
uchar D_8013A38C[0x4] BSS = {0};

static inline ulong Pix_no(uchar n) {
  return (n >> 1) + n;
}

uchar *Item_img_load(uchar *p) {
  long i;

  for (i = 0; i < 106; i++) {
    p = (uchar *)(((ulong)p + 7) & ~7);
    p += File_read(Item_img_file[i], p, 0, "ITPS");
  }
  return p;
}

void St_init00(void) {
  STATUS *pSt;

  pSt = &St;
  pSt->Main_rtn = ST_RTN_MAIN;
  pSt->Sub_rtn0 = ST_MENU0_ITEM;
  pSt->Mixed_id = ITEM_NONE;
  pSt->Mixed_pix_no = 0;
  if (!(G.Status_flg & STAT_CLAIRE)) {
    if (G.Status_flg & STAT_ROOKIE) {
      File_data[23].Page_max = 2;
      if (Flg_ck(G.Common_flg, COM_LEON_CLAIRE_MET)) {
        File_data[23].Page_max = 3;
      }
      if (Flg_ck(G.Map_flg, MAP_R306)) {
        File_data[23].Page_max = 5;
      }
      if (Flg_ck(G.Map_flg, MAP_R302)) {
        File_data[23].Page_max = 6;
      }
      if (Flg_ck(G.Map_flg, MAP_R407)) {
        File_data[23].Page_max = 8;
      }
      if (Flg_ck(G.Map_flg, MAP_R501)) {
        File_data[23].Page_max = 9;
      }
      if (Flg_ck(G.Map_flg, MAP_R606)) {
        File_data[23].Page_max = 11;
      }
      if (Flg_ck(G.Item_flg2, IGET2_LAB_CARD_KEY)) {
        File_data[23].Page_max = 12;
      }
      if (Flg_ck(G.Scenario_flg, 36)) {
        File_data[23].Page_max = 14;
      }
    }
  } else if (G.Status_flg & STAT_ROOKIE) {
    File_data[24].Page_max = 2;
    if (Flg_ck(G.Common_flg, COM_HELI_FIRE_OUT)) {
      File_data[24].Page_max = 4;
    }
    if (Flg_ck(G.Map_flg, MAP_R306)) {
      File_data[24].Page_max = 6;
    }
    if (Flg_ck(G.Map_flg, MAP_R407)) {
      File_data[24].Page_max = 9;
    }
    if (Flg_ck(G.Item_flg2, IGET2_LAB_CARD_KEY)) {
      File_data[24].Page_max = 10;
    }
    if (Flg_ck(G.Scenario_flg, 67)) {
      File_data[24].Page_max = 14;
    }
  }
  Fade_set(0x200, -0x1800, 7, 1);
  do {
    Task_sleep(1);
    Gfx_sprite_reset();
    St_disp_message();
    St_disp_itemlist();
    St_disp_equip();
    St_disp_ECG(Check_pl_life());
    St_disp_face();
    St_disp_menu0();
    St_disp_name(16, 175, 2, G.Item_work[pSt->Icursol_main].Id);
    St_disp_num();
    St_disp_cursol0(G.Item_work[pSt->Icursol_main].Size);
  } while (!Fade_status(0));
  Sub_thread_mode_set(1);
}

void St_main00(void) {
  Gfx_sprite_reset();
  St_disp_message();
  St_disp_itemlist();
  St_disp_equip();
  St_disp_ECG(Check_pl_life());
  St_disp_face();
  St_disp_menu0();
  St_disp_num();
  (*Status_menu0_proc_tbl[St.Sub_rtn0])();
}

void St_tex_free(void) {
  Tex_slot_free_range(ST_WORK(ST_TEX), ST_WORK(ST_TEX_END), 0);
  St.Sub_rtn0 = ST_MENU0_SELECT;
}

void St_menu0_select(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ulong c_old;

  pSt = &St;
  pG = &G;
  c_old = pSt->Mcursol0;
  pSt->Exit_flg = 1;
  if (pG->System_flg & SYS_PAD_REPEAT) {
    if ((pG->Padd1 & PAD_RIGHT) && pSt->Mcursol0 < ST_MENU_EXIT) {
      pSt->Mcursol0++;
    }
    if ((pG->Padd1 & PAD_LEFT) && pSt->Mcursol0) {
      pSt->Mcursol0--;
    }
    if (c_old != pSt->Mcursol0) {
      Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
    }
  }
  if (pG->Key_trg & KEY_CONFIRM) {
    switch (pSt->Mcursol0) {
      case ST_MENU_FILE:
      case ST_MENU_MAP:
      case ST_MENU_ITEM:
        pSt->Sub_rtn0 = ST_MENU0_FILE - pSt->Mcursol0;
        pSt->Sub_rtn1 = 0;
        pSt->Sub_rtn2 = 0;
        pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn6 = 0;
        pSt->Icursol_main = 0;
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        break;
      case ST_MENU_EXIT:
        pSt->Sub_rtn0 = ST_FADE_OUT_SET;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        break;
    }
  }
  if (pG->Key_trg & KEY_CANCEL) {
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
    pSt->Sub_rtn0 = ST_FADE_OUT_SET;
  }
  if ((G.Key_trg & KEY_STATUS) && St.Exit_flg == 1) {
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
    St.Sub_rtn0 = ST_FADE_OUT_SET;
  }
}

static const char Str_TM_RT_800B9EE0[] = "TM_RT: Warning: %x vs %x\n";

void St_menu0_item(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ulong c_old;
  ulong tmp;
  ulong flg;

  pSt = &St;
  pG = &G;
  switch (pSt->Sub_rtn1) {
    case ST_ITEM_SELECT:
      c_old = pSt->Icursol_main;
      pSt->Exit_flg = 1;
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
          if (pSt->Icursol_main == ST_SLOT_SPECIAL) {
            pSt->Sub_rtn0 = ST_MENU0_SELECT;
            Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
            goto name;
          } else if (pSt->Icursol_main >= 2) {
            pSt->Icursol_main -= 2;
          } else {
            pSt->Icursol_main = ST_SLOT_SPECIAL;
          }
        }
        if (c_old != pSt->Icursol_main) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if ((pG->Key_trg & KEY_CONFIRM) && pG->Item_work[pSt->Icursol_main].Id) {
        shot = 0;
        if (pG->Item_work[pSt->Icursol_main].Id < ITEM_WEAPON_END) {
          if (pG->Item_work[pSt->Icursol_main].Id == ITEM_CUSTOM_HANDGUN) {
            flg = Flg_ck(G.Common_flg, COM_CUSTOM_HANDGUN_MODE) != 0;
            St_init_disp_menu1(flg << 1 | 1, 1);
            shot = 1;
          } else {
            St_init_disp_menu1(1, 0);
          }
        } else {
          St_init_disp_menu1(0, 0);
        }
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        pSt->Sub_rtn1 = ST_ITEM_CMD_OPEN;
        pSt->Sub_rtn2 = 0;
        pSt->Menu1_pos_x += 65;
      } else if (pG->Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn0 = ST_MENU0_SELECT;
      } else if ((G.Key_trg & KEY_STATUS) && St.Exit_flg == 1) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        St.Sub_rtn0 = ST_FADE_OUT_SET;
      }
    name:
      St_disp_name(16, 175, 2, pG->Item_work[pSt->Icursol_main].Id);
      break;
    case ST_ITEM_CMD_SELECT:
      pSt->Exit_flg = 1;
      if (G.System_flg & SYS_PAD_REPEAT) {
        if (shot) {
          if (pG->Padd1 & PAD_DOWN) {
            if (pSt->Mcursol1 == ST_CMD_SHOT_MODE) {
              pSt->Mcursol1 = ST_CMD_USE;
            } else {
              pSt->Mcursol1--;
            }
          }
          if (pG->Padd1 & PAD_UP) {
            if (pSt->Mcursol1 == ST_CMD_USE) {
              pSt->Mcursol1 = ST_CMD_SHOT_MODE;
            } else {
              pSt->Mcursol1++;
            }
          }
        } else {
          if (pG->Padd1 & PAD_DOWN) {
            if (pSt->Mcursol1 == ST_CMD_COMBINE) {
              pSt->Mcursol1 = ST_CMD_USE;
            } else {
              pSt->Mcursol1--;
            }
          }
          if (pG->Padd1 & PAD_UP) {
            if (pSt->Mcursol1 == ST_CMD_USE) {
              pSt->Mcursol1 = ST_CMD_COMBINE;
            } else {
              pSt->Mcursol1++;
            }
          }
        }
        if (pG->Padd1 & (PAD_UP | PAD_DOWN)) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (pG->Key_trg & KEY_CONFIRM) {
        pSt->Sub_rtn1 = ST_ITEM_CMD_EXEC;
        pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn2 = pSt->Mcursol1;
        pSt->Icursol_sub = pSt->Icursol_main;
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      } else if (pG->Key_trg & KEY_CANCEL) {
        pSt->Sub_rtn1 = ST_ITEM_CMD_CLOSE;
        pSt->Sub_rtn2 = 0;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      }
      St_disp_menu1(shot);
      break;
    case ST_ITEM_CMD_EXEC:
      St_disp_menu1(shot);
      switch (pSt->Sub_rtn2) {
        case ST_CMD_SHOT_MODE:
          if (Flg_ck(G.Common_flg, COM_CUSTOM_HANDGUN_MODE)) {
            Flg_off(G.Common_flg, COM_CUSTOM_HANDGUN_MODE);
            tmp = 0;
          } else {
            Flg_on(G.Common_flg, COM_CUSTOM_HANDGUN_MODE);
            tmp = 2;
          }
          St_init_disp_menu1(tmp | 1, 1);
          pSt->Mcursol1 = ST_CMD_SHOT_MODE;
          pSt->Sub_rtn1 = ST_ITEM_CMD_SELECT;
          pSt->Sub_rtn2 = 0;
          break;
        case ST_CMD_COMBINE:
          St_com_mix();
          break;
        case ST_CMD_CHECK:
          St_com_inspect();
          break;
        case ST_CMD_USE:
          St_com_use_equip();
          break;
      }
      break;
    case ST_ITEM_CMD_OPEN:
      if (pSt->Sub_rtn2++ >= 4) {
        pSt->Sub_rtn1 = ST_ITEM_CMD_SELECT;
        pSt->Sub_rtn2 = 0;
      }
      pSt->Menu1_pos_x -= 13;
      St_disp_menu1(shot);
      break;
    case ST_ITEM_CMD_CLOSE:
      if (pSt->Sub_rtn2++ >= 4) {
        pSt->Sub_rtn1 = ST_ITEM_SELECT;
        pSt->Sub_rtn2 = 0;
      }
      pSt->Menu1_pos_x += 13;
      St_disp_menu1(shot);
      break;
  }
  St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
}

void St_com_use_equip(void) {
  STATUS *pSt;
  GLOBAL *pG;

  pSt = &St;
  pG = &G;
  pSt->Exit_flg = 0;
  if (pG->Item_work[pSt->Icursol_main].Id < ITEM_WEAPON_END) {
    pSt->Sub_rtn1 = ST_ITEM_CMD_CLOSE;
    pSt->Sub_rtn2 = 0;
    if (pSt->Equip_item_no == pSt->Icursol_main) {
      pSt->Equip_item_no = ST_EQUIP_NONE;
      pSt->Equip_item_id = ITEM_NONE;
    } else {
      pSt->Equip_item_no = pSt->Icursol_main;
      pSt->Equip_item_id = pG->Item_work[pSt->Icursol_main].Id;
    }
    return;
  }
  switch (pSt->Sub_rtn3) {
    case ST_USE_CHECK:
      if (pG->Item_work[pSt->Icursol_main].Id < ITEM_AMMO_END) {
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_AMMO_ALONE, 0);
        pSt->Sub_rtn3 = ST_USE_MESSAGE;
        break;
      }
      switch (pG->Item_work[pSt->Icursol_main].Id) {
        case ITEM_FIRST_AID_SPRAY:
          pG->Cure_cnt++;
          pSt->Add_life = pG->Player.Max_life;
        heal:
          pSt->Recover_type = 1;
          goto done;
        case ITEM_GREEN_HERB:
          pSt->Add_life = pG->Player.Max_life >> 2;
          goto heal;
        case ITEM_BLUE_HERB:
          pSt->Add_life = 0;
          pG->Player.Poison_timer = 0;
          pSt->Recover_type = 2;
          goto done;
        case ITEM_MIXED_HERB_GG:
          pSt->Add_life = pG->Player.Max_life >> 1;
          goto heal;
        case ITEM_MIXED_HERB_GR:
          pSt->Add_life = pG->Player.Max_life;
          goto heal;
        case ITEM_MIXED_HERB_GB:
          pSt->Add_life = pG->Player.Max_life >> 2;
          goto heal_cure;
        case ITEM_MIXED_HERB_GGG:
          pSt->Add_life = pG->Player.Max_life;
          goto heal;
        case ITEM_MIXED_HERB_GGB:
          pSt->Add_life = pG->Player.Max_life >> 1;
          goto heal_cure;
        case ITEM_MIXED_HERB_GRB:
          pSt->Add_life = pG->Player.Max_life;
        heal_cure:
          pG->Player.Poison_timer = 0;
          pSt->Recover_type = 3;
        done:
          pSt->Sub_rtn3 = ST_USE_RECOVER;
          break;
        default:
          if (Flg_ck(G.Use_flg, pG->Item_work[pSt->Icursol_main].Id)) {
            pSt->Sub_rtn3 = ST_USE_ITEM;
            break;
          }
          Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_NO_NEED, 0);
          pSt->Sub_rtn3 = ST_USE_MESSAGE;
          break;
      }
      break;
    case ST_USE_MESSAGE:
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        pSt->Sub_rtn1 = ST_ITEM_CMD_CLOSE;
        pSt->Sub_rtn2 = 0;
      }
      break;
    case ST_USE_CONSUME:
      Set_iwork(pSt->Icursol_main, 0, 0, 0);
      Pix_clear(Pix_no(pSt->Icursol_main));
      pSt->Sub_rtn2 = ST_CMD_COMBINE;
      pSt->Sub_rtn3 = ST_MIX_SORT;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      break;
    case ST_USE_ITEM:
      pG->Use_id = pG->Item_work[pSt->Icursol_main].Id;
      pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      break;
    case ST_USE_RECOVER:
      if (!pSt->Recover_type) {
        pSt->Sub_rtn3 = ST_USE_CONSUME;
        pG->Player.Status_flg &= ~ACT_LAST_HIT;
        pG->Player.Life += pSt->Add_life;
        if (pG->Player.Life >= pG->Player.Max_life) {
          pG->Player.Life = pG->Player.Max_life;
        }
      }
      break;
  }
}

void St_com_mix(void) {
  STATUS *pSt;
  GLOBAL *pG;
  ulong id_m;
  ulong id_s;
  ulong limit;
  long sort_no;
  long tmp;
  ulong c_old;

  pSt = &St;
  pG = &G;
  id_m = pG->Item_work[pSt->Icursol_main].Id;
  id_s = pG->Item_work[pSt->Icursol_sub].Id;
  limit = pG->Item_work[pSt->Icursol_main].Num + pG->Item_work[pSt->Icursol_sub].Num;
  pSt->Exit_flg = 0;
  switch (pSt->Sub_rtn3) {
    case ST_MIX_SELECT:
      c_old = pSt->Icursol_sub;
      if (G.System_flg & SYS_PAD_REPEAT) {
        if ((pG->Padd1 & PAD_RIGHT) && pSt->Icursol_sub < pG->Max_item_num - 1) {
          if (pG->Item_work[pSt->Icursol_sub].Size == 1) {
            pSt->Icursol_sub++;
          }
          pSt->Icursol_sub++;
        }
        if ((pG->Padd1 & PAD_LEFT) && pSt->Icursol_sub != 0 && pSt->Icursol_sub != ST_SLOT_SPECIAL) {
          if (pG->Item_work[pSt->Icursol_sub].Size == 2) {
            if (pSt->Icursol_sub == 1) {
              pSt->Icursol_sub++;
            } else {
              pSt->Icursol_sub--;
            }
          }
          pSt->Icursol_sub--;
        }
        if (pG->Padd1 & PAD_DOWN) {
          if (pSt->Icursol_sub < pG->Max_item_num - 2) {
            pSt->Icursol_sub += 2;
          } else if (pSt->Icursol_sub == ST_SLOT_SPECIAL) {
            pSt->Icursol_sub = 1;
          }
        }
        if ((pG->Padd1 & PAD_UP) && pSt->Icursol_sub != ST_SLOT_SPECIAL) {
          if (pSt->Icursol_sub >= 2) {
            pSt->Icursol_sub -= 2;
          } else {
            pSt->Icursol_sub = ST_SLOT_SPECIAL;
          }
        }
        if (c_old != pSt->Icursol_sub) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (pG->Key_trg & KEY_CONFIRM) {
        pSt->Sub_rtn3 = Check_item_mix();
        if (pSt->Sub_rtn3) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        } else {
          Snd_se_stad(SE_BIT(SE_CORE, 7, 0), 0);
        }
      } else if (pG->Key_trg & KEY_CANCEL) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn1 = ST_ITEM_CMD_SELECT;
        pSt->Sub_rtn2 = 0;
        pSt->Sub_rtn3 = 0;
      }
      St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
      St_disp_name(16, 175, 2, pG->Item_work[pSt->Icursol_sub].Id);
      break;
    case ST_MIX_CURSOR_MOVE:
      if (pSt->Sub_rtn4++ < 10) {
        pSt->X0 += pSt->Add_cp_x0;
        pSt->Y0 += pSt->Add_cp_y0;
        pSt->X1 += pSt->Add_cp_x1;
        pSt->Y1 += pSt->Add_cp_y1;
        St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
      } else {
        if (pSt->Sub_rtn5) {
          pSt->Icursol_main = pSt->Icursol_sub;
        }
        pSt->Y1 = 0;
        pSt->X1 = 0;
        pSt->Y0 = 0;
        pSt->X0 = 0;
        pSt->Add_cp_y1 = 0;
        pSt->Add_cp_x1 = 0;
        pSt->Add_cp_y0 = 0;
        pSt->Add_cp_x0 = 0;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn3++;
      }
      break;
    case ST_MIX_SORT:
      if (++pSt->Sub_rtn4 >= 4) {
        sort_no = Search_item(0);
        if (sort_no < 0 || sort_no >= 9 || sort_no >= pG->Max_item_num - Search_item(1)) {
          pSt->Sub_rtn1 = ST_ITEM_CMD_CLOSE;
          pSt->Sub_rtn5 = 0;
          pSt->Sub_rtn4 = 0;
          pSt->Sub_rtn3 = 0;
          pSt->Sub_rtn2 = 0;
          break;
        }
        Pix_move((sort_no + 1) / 2 + (sort_no + 1), sort_no / 2 + sort_no);
        pG->Item_work[sort_no].Id = pG->Item_work[sort_no + 1].Id;
        pG->Item_work[sort_no].Num = pG->Item_work[sort_no + 1].Num;
        pG->Item_work[sort_no].Size = pG->Item_work[sort_no + 1].Size;
        pSt->Sub_rtn4 = 0;
        if (pSt->Equip_item_no == sort_no + 1) {
          pSt->Equip_item_no--;
        }
        Pix_clear((sort_no + 1) / 2 + (sort_no + 1));
        Set_iwork(sort_no + 1, 0, 0, 0);
      }
      if (pSt->Sub_rtn5) {
        pSt->Sub_rtn1 = ST_ITEM_CMD_CLOSE;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn2 = 0;
      }
      break;
    case ST_MIX_FULL:
      if (++pSt->Sub_rtn4 == 1) {
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_FULLY_LOADED, 0);
      } else if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn2 = 0;
        pSt->Sub_rtn1 = ST_ITEM_SELECT;
      }
      break;
    case ST_MIX_COMBINE:
      File_read(0x14d6, ST_WORK(ST_TEX), 0, "MIX ITP");
      Pix_trans(Pix_no(pSt->Icursol_main), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      pG->Item_work[pSt->Icursol_main].Id = pSt->Mixed_id;
      pG->Item_work[pSt->Icursol_main].Num = Item_data_tbl[pSt->Mixed_id].Item_max;
      if (pSt->Icursol_main == pSt->Equip_item_no) {
        pSt->Equip_item_id = pSt->Mixed_id;
      }
      if (pSt->Icursol_sub == pSt->Equip_item_no) {
        pSt->Equip_item_no = pSt->Icursol_main;
        pSt->Equip_item_id = pSt->Mixed_id;
      }
      Set_iwork(pSt->Icursol_sub, 0, 0, 0);
      Pix_clear(Pix_no(pSt->Icursol_sub));
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      Check_cursol_distance(0);
      break;
    case ST_MIX_RELOAD_MAIN:
      if (pG->Item_work[pSt->Icursol_main].Num == Item_data_tbl[id_m].Item_max &&
          pG->Item_work[pSt->Icursol_main].Id < ITEM_WEAPON_END) {
        pSt->Sub_rtn3 = ST_MIX_FULL;
        pSt->Sub_rtn4 = 0;
        break;
      }
      if (pG->Item_work[pSt->Icursol_main].Id == ITEM_SUB_MACHINE_GUN && pG->Item_work[pSt->Icursol_main].Num == 255) {
        pSt->Sub_rtn3 = ST_MIX_FULL;
        pSt->Sub_rtn4 = 0;
        break;
      }
      if (limit <= Item_data_tbl[id_m].Item_max) {
        Set_iwork_num(pSt->Icursol_main, limit);
        Set_iwork(pSt->Icursol_sub, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_sub));
      } else {
        Set_iwork_num(pSt->Icursol_main, Item_data_tbl[id_m].Item_max);
        pG->Item_work[pSt->Icursol_sub].Num = limit - Item_data_tbl[id_m].Item_max;
      }
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      Check_cursol_distance(0);
      break;
    case ST_MIX_RELOAD_SUB:
      if (pG->Item_work[pSt->Icursol_sub].Num == Item_data_tbl[id_s].Item_max &&
          pG->Item_work[pSt->Icursol_sub].Id < ITEM_WEAPON_END) {
        pSt->Sub_rtn3 = ST_MIX_FULL;
        pSt->Sub_rtn4 = 0;
        break;
      }
      if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_SUB_MACHINE_GUN && pG->Item_work[pSt->Icursol_sub].Num == 255) {
        pSt->Sub_rtn3 = ST_MIX_FULL;
        pSt->Sub_rtn4 = 0;
        break;
      }
      if (limit <= Item_data_tbl[id_s].Item_max) {
        Set_iwork_num(pSt->Icursol_sub, limit);
        Set_iwork(pSt->Icursol_main, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_main));
      } else {
        Set_iwork_num(pSt->Icursol_sub, Item_data_tbl[id_s].Item_max);
        pG->Item_work[pSt->Icursol_main].Num = limit - Item_data_tbl[id_s].Item_max;
      }
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn4 = 0;
      pSt->Sub_rtn5 = 1;
      Check_cursol_distance(1);
      break;
    case ST_MIX_SWAP_MAIN:
      File_read(0x14d6, ST_WORK(ST_TEX), 0, "MIX ITP");
      tmp = pG->Item_work[pSt->Icursol_main].Id;
      pG->Item_work[pSt->Icursol_main].Id = pG->Item_work[pSt->Icursol_sub].Id - 15;
      if (pSt->Equip_item_no == pSt->Icursol_main) {
        pSt->Equip_item_id = pG->Item_work[pSt->Icursol_main].Id;
      }
      pG->Item_work[pSt->Icursol_sub].Id = tmp + 15;
      tmp = pG->Item_work[pSt->Icursol_main].Num;
      pG->Item_work[pSt->Icursol_main].Num = pG->Item_work[pSt->Icursol_sub].Num;
      pG->Item_work[pSt->Icursol_sub].Num = tmp;
      if (pG->Item_work[pSt->Icursol_sub].Num) {
        Pix_trans(Pix_no(pSt->Icursol_sub), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      } else {
        Set_iwork(pSt->Icursol_sub, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_sub));
      }
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      Check_cursol_distance(0);
      break;
    case ST_MIX_SWAP_SUB:
      File_read(0x14d6, ST_WORK(ST_TEX), 0, "MIX ITP");
      Pix_trans(Pix_no(pSt->Icursol_main), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      tmp = pG->Item_work[pSt->Icursol_sub].Id;
      pG->Item_work[pSt->Icursol_sub].Id = pG->Item_work[pSt->Icursol_main].Id - 15;
      if (pSt->Equip_item_no == pSt->Icursol_sub) {
        pSt->Equip_item_id = pG->Item_work[pSt->Icursol_sub].Id;
      }
      pG->Item_work[pSt->Icursol_main].Id = tmp + 15;
      tmp = pG->Item_work[pSt->Icursol_main].Num;
      pG->Item_work[pSt->Icursol_main].Num = pG->Item_work[pSt->Icursol_sub].Num;
      pG->Item_work[pSt->Icursol_sub].Num = tmp;
      if (pG->Item_work[pSt->Icursol_main].Num) {
        Pix_trans(Pix_no(pSt->Icursol_main), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      } else {
        Set_iwork(pSt->Icursol_main, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_main));
      }
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      Check_cursol_distance(1);
      break;
    case ST_MIX_CHEMICAL_MAIN:
      File_read(0x14d6, ST_WORK(ST_TEX), 0, "MIX ITP");
      if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_CHEMICAL_FR_W09) {
        tmp = 25;
      }
      if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_CHEMICAL_AC_W24) {
        tmp = 26;
      }
      if (pG->Item_work[pSt->Icursol_main].Num < 7) {
        pG->Item_work[pSt->Icursol_main].Id = tmp;
        Pix_trans(Pix_no(pSt->Icursol_main), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
        Set_iwork(pSt->Icursol_sub, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_sub));
      } else {
        pG->Item_work[pSt->Icursol_main].Num -= 6;
        pG->Item_work[pSt->Icursol_sub].Id = tmp;
        pG->Item_work[pSt->Icursol_sub].Num = 6;
        Pix_trans(Pix_no(pSt->Icursol_sub), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      }
      Check_cursol_distance(0);
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      break;
    case ST_MIX_CHEMICAL_SUB:
      File_read(0x14d6, ST_WORK(ST_TEX), 0, "MIX ITP");
      if (pG->Item_work[pSt->Icursol_main].Id == ITEM_CHEMICAL_FR_W09) {
        tmp = 25;
      }
      if (pG->Item_work[pSt->Icursol_main].Id == ITEM_CHEMICAL_AC_W24) {
        tmp = 26;
      }
      if (pG->Item_work[pSt->Icursol_sub].Num < 7) {
        pG->Item_work[pSt->Icursol_sub].Id = tmp;
        Pix_trans(Pix_no(pSt->Icursol_sub), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
        Set_iwork(pSt->Icursol_main, 0, 0, 0);
        Pix_clear(Pix_no(pSt->Icursol_main));
      } else {
        pG->Item_work[pSt->Icursol_sub].Num -= 6;
        pG->Item_work[pSt->Icursol_main].Id = tmp;
        pG->Item_work[pSt->Icursol_main].Num = 6;
        Pix_trans(Pix_no(pSt->Icursol_main), (ulong *)(ST_WORK(ST_TEX) + pSt->Mixed_pix_no * 1200));
      }
      Check_cursol_distance(0);
      pSt->Sub_rtn3 = ST_MIX_CURSOR_MOVE;
      pSt->Sub_rtn5 = 0;
      pSt->Sub_rtn4 = 0;
      break;
    case ST_MIX_CONFIRM:
      if (pSt->Sub_rtn4 == 0) {
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, SMES_MIX_HERB_ASK, 0);
        pSt->Sub_rtn4++;
      } else if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        if (!(Moji.Mess_flg & MESSF_SEL_NO)) {
          pSt->Sub_rtn3 = ST_MIX_COMBINE;
        } else {
          pSt->Sub_rtn5 = 0;
          pSt->Sub_rtn4 = 0;
          pSt->Sub_rtn3 = ST_MIX_SELECT;
        }
      }
      St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
      break;
  }
}

void St_com_inspect(void) {
  STATUS *pSt;
  ulong id;
  ulong mess_no;

  pSt = &St;
  id = G.Item_work[pSt->Icursol_main].Id;
  pSt->Exit_flg = 0;
  mess_no = id + SMES_ITEM_DESC;
  switch (pSt->Sub_rtn3) {
    case 0:
      Tex_load_buf(ST_WORK(ST_TEX), Item_img, Item_img_id[id], 1);
      *(ushort *)&G.Ctpage = 0x817;
      Mapping_tim_dummy(ST_WORK(ST_TEX));
      St_init_disp_frame(0);
      St_init_disp_itp(0);
      pSt->Frame_pos_y = 258;
      pSt->Sub_rtn4 = 0;
      pSt->Sub_rtn3++;
    case 1:
      pSt->Message_pos_x -= 12;
    case 2:
      if (++pSt->Sub_rtn4 >= 5) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Message_pos_x += 6;
      pSt->Message_pos_y += 8;
      pSt->Menu1_pos_x += 8;
      pSt->Sub_pos_x -= 6;
      break;
    case 3:
      if (++pSt->Sub_rtn4 >= 7) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Frame_pos_y -= 15;
      break;
    case 4:
      pSt->Frame_pos_y -= 15;
      pSt->Message_pos_x -= 12;
    case 5:
      if (++pSt->Sub_rtn4 >= 5) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Message_pos_x += 6;
      pSt->Message_pos_y -= 8;
      break;
    case 6:
      if (++pSt->Sub_rtn4 >= 9) {
        Mess_set(0xaf0010, MESA_FAST | MESA_PROP | MESA_SE | MESA_SRC_SUB, mess_no, 0);
        pSt->Sub_rtn3++;
      }
      break;
    case 7:
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Flg_on(G.Item_c_flg, Item_data_tbl[id].Item_attribute);
        pSt->Sub_rtn3 = 8;
        pSt->Sub_rtn4 = 0;
      }
      break;
    case 8:
      pSt->Message_pos_x -= 12;
    case 9:
      if (++pSt->Sub_rtn4 >= 5) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Message_pos_x += 6;
      pSt->Message_pos_y += 8;
      break;
    case 10:
      if (++pSt->Sub_rtn4 >= 7) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Frame_pos_y += 15;
      break;
    case 11:
      pSt->Frame_pos_y += 15;
      pSt->Message_pos_x -= 12;
    case 12:
      if (++pSt->Sub_rtn4 >= 5) {
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
      }
      pSt->Message_pos_x += 6;
      pSt->Message_pos_y -= 8;
      pSt->Sub_pos_x += 6;
      break;
    case 13:
      pSt->Sub_rtn3 = 0;
      pSt->Sub_rtn2 = 0;
      pSt->Sub_rtn1 = ST_ITEM_SELECT;
      pSt->Sub_rtn4 = 0;
      break;
  }
  St_disp_itp(0);
  St_disp_frame(0);
}

static inline uchar file2_ok(STATUS *p) {
  uchar r;

  r = (ushort)(long)p >> 16;
  if (G.File2_num != 0xff) {
    if (p->F_sel_file < G.File2_num) {
      r = 1;
    }
  }
  return r;
}

void St_menu0_file(void) {
  ST_FMODEL *pOm;
  GLOBAL *pG;
  STATUS *pSt;
  uchar *p;
  ulong page_max;
  long old_file;
  long i;
  long j;
  ulong col;

  pSt = &St;
  pG = &G;
  pSt->Exit_flg = 0;
  switch (pSt->Sub_rtn1) {
    case ST_FILE_INIT:
      Sub_thread_mode_set(0);
      Tex_slot_free_range(ST_WORK(ST_TEX), ST_WORK(ST_TEX_END), 0);
      i = 4;
      col = 0x808080;
      pSt_tex_top = ST_WORK(ST_TEX);
      pSt_tex_top = (uchar *)(((ulong)pSt_tex_top + 7) & ~7);
      p = pSt_tex_top;
      pSt_tex_top = (uchar *)(((ulong)pSt_tex_top + File_read(0x1f5e, p, 0, "FILEM") + 7) & ~7);
      Mapping_tim(p);
      do {
        i--;
        pOm = &((ST_FMODEL *)St.Fmodel)[i * 10];
        pOm->Gw.Poly_rgba = -1;
        pOm->Gw.pTmd = (ulong)p;
        pOm->Poly_rgb = col;
        pOm->Cdir_y = 0xc00;
        pOm->pSuper = &GsIDMATRIX;
        pOm->Pos_x = 0;
        pOm->Old_x = 0;
        pOm->Pos_y = 0;
        pOm->Old_y = 0;
        pOm->Pos_z = 0;
        pOm->Old_z = 0;
        pOm->Cdir_x = 0;
        pOm->Cdir_z = 0;
        *(MATRIX *)pOm->M = GsIDMATRIX;
        pSt_tex_top = PresetObjectGT3_neo(pSt_tex_top, (void ***)&pOm->Gw.pTex, (long **)&pOm->Gw.pHandle,
                                          St_file_tmd[i],
                                         &pOm->Gw);
        if (i == 3) {
          j = 16;
        } else {
          j = 8;
        }
        do {
          j--;
          pOm = &((ST_FMODEL *)St.Fmodel)[i * 10 + j + 1];
          pOm->Gw.Poly_rgba = -1;
          pOm->Poly_rgb = col;
          pOm->Pos_x = 0;
          pOm->Old_x = 0;
          pOm->Cdir_x = 0;
          pOm->Pos_y = 0;
          pOm->Old_y = 0;
          pOm->Cdir_y = 0;
          pOm->Pos_z = 0;
          pOm->Old_z = 0;
          pOm->Cdir_z = 0;
          pOm->pSuper = ((ST_FMODEL *)St.Fmodel)[i * 10].M;
          *(MATRIX *)pOm->M = GsIDMATRIX;
        } while (j != 0);
      } while (i != 0);
      pFile_tag_sel = (MDL_GRP *)pSt_tex_top;
      pSt_tex_top = (uchar *)(((ulong)pSt_tex_top + File_read(0x1f5a, pFile_tag_sel, 0, "TAG") + 7) & ~7);
      Mapping_tim((ulong *)pFile_tag_sel);
      pFile_tag_sel->pEnt->pSub->pCol->Prim[0] = 0xb0;
      pFile_tag_sel->pEnt->pSub->pCol->Prim[1] = 0xc8;
      pFile_tag_sel->pEnt->pSub->pCol->Prim[2] = 0x78;
      pFile_tag_sel->pEnt->pSub->pCol->Prim[3] = 0;
      pFile_tag = (MDL_GRP *)pSt_tex_top;
      pSt_tex_top = (uchar *)(((ulong)pSt_tex_top + File_read(0x1f5a, pFile_tag, 0, "TAG") + 7) & ~7);
      Mapping_tim((ulong *)pFile_tag);
      pFile_tag->pEnt->pSub->pCol->Prim[0] = 0;
      pFile_tag->pEnt->pSub->pCol->Prim[1] = 0;
      pFile_tag->pEnt->pSub->pCol->Prim[2] = 0;
      pFile_tag->pEnt->pSub->pCol->Prim[3] = 0;
      St_init_disp_frame(1);
      St_init_disp_filesel(pSt_tex_top);
      pSt->F_sel_book = 0;
      pSt->Frame_pos_y = 286;
      pSt->F_move_x = 1024;
      pSt->F_sel_file = 0;
      pSt->Goffset_add = 0;
      if (pSt->F_sel_book != ST_BOOK_FILE2) {
        if (G.File_tag_bk[pSt->F_sel_book * 8] == 0xff) {
          move_file_tag(0);
        } else {
          pSt->F_sel_file = 0;
        }
      } else if (G.File2_num != 0xff) {
        pSt->F_sel_file = 0;
      } else {
        move_file_tag(0);
      }
      View_points_get(bk_v_p, bk_v_r);
      pSt->Sub_rtn1 = ST_FILE_OPEN;
      pSt->Sub_rtn2 = 0;
    case ST_FILE_OPEN:
      if (pSt->Sub_rtn2++ >= 12) {
        pSt->Sub_rtn1 = ST_FILE_BOOK_SELECT;
        pSt->Sub_rtn2 = 0;
      }
      pSt->Message_pos_y += (pSt->Sub_rtn2 + 1) * 2;
      pSt->Frame_pos_y -= (pSt->Sub_rtn2 + 2) * 2;
      pSt->Sub_pos_x -= 6;
      St_disp_filesel();
      ST_Om_trans();
      break;
    case ST_FILE_CLOSE:
      if (pSt->Sub_rtn2++ >= 12) {
        pSt->Sub_rtn0 = ST_MENU0_TEX_FREE;
        pSt->Sub_rtn1 = 0;
      }
      pSt->Message_pos_y -= 14;
      pSt->Frame_pos_y += 13;
      pSt->Sub_pos_x += 6;
      St_disp_filesel();
      ST_Om_trans();
      if (pSt->Sub_rtn2 >= 13) {
        pSt->Sub_rtn2 = 0;
        Set_view(bk_v_p, bk_v_r);
      }
      break;
    case ST_FILE_BOOK_SELECT:
      Sub_thread_mode_set(1);
      if (G.System_flg & SYS_PAD_REPEAT) {
        if (pG->Padd1 & PAD_LEFT) {
          pSt->Sub_rtn1 = ST_FILE_BOOK_LEFT;
          Snd_se_stad(SE_BIT(SE_CORE, 10, 0), 0);
        }
        if (pG->Padd1 & PAD_RIGHT) {
          pSt->Sub_rtn1 = ST_FILE_BOOK_RIGHT;
          Snd_se_stad(SE_BIT(SE_CORE, 10, 0), 0);
        }
      }
      if ((pG->Key_trg & KEY_CONFIRM) && pSt->F_sel_book != ST_BOOK_FILE2 &&
          G.File_tag_bk[pSt->F_sel_book * 8] != 0xff) {
        pSt->F_page_no = 0;
        pSt->Sub_rtn1 = ST_FILE_BOOK_ZOOM_IN;
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      } else if ((pG->Key_trg & KEY_CONFIRM) && pSt->F_sel_book == ST_BOOK_FILE2 && G.File2_num != 0xff) {
        pSt->F_page_no = 0;
        pSt->Sub_rtn1 = ST_FILE_BOOK_ZOOM_IN;
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      } else if (pG->Key_trg & KEY_CANCEL) {
        pSt->Sub_rtn1 = ST_FILE_CLOSE;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
      }
      St_disp_filesel();
      ST_Om_trans();
      break;
    case ST_FILE_BOOK_LEFT:
    case ST_FILE_BOOK_RIGHT:
      if (pSt->Sub_rtn2++ >= 10) {
        if (pSt->Sub_rtn1 == ST_FILE_BOOK_LEFT) {
          if (--pSt->F_sel_book < 0) {
            pSt->F_sel_book = ST_BOOK_FILE2;
          }
        } else if (++pSt->F_sel_book >= 4) {
          pSt->F_sel_book = 0;
        }
        if (pSt->F_sel_book != ST_BOOK_FILE2) {
          if (G.File_tag_bk[pSt->F_sel_book * 8] == 0xff) {
            move_file_tag(0);
          } else {
            pSt->F_sel_file = 0;
          }
        } else if (G.File2_num != 0xff) {
          pSt->F_sel_file = 0;
        } else {
          move_file_tag(0);
        }
        pSt->F_move_x = 1024;
        pSt->F_move_y = 0;
        pSt->Sub_rtn1 = ST_FILE_BOOK_SELECT;
        pSt->Sub_rtn2 = 0;
        pSt->Sub_rtn3 = 0;
        if (pG->Padd1 & PAD_LEFT) {
          pSt->Sub_rtn1 = ST_FILE_BOOK_LEFT;
          Snd_se_stad(SE_BIT(SE_CORE, 10, 0), 0);
        }
        if (pG->Padd1 & PAD_RIGHT) {
          pSt->Sub_rtn1 = ST_FILE_BOOK_RIGHT;
          Snd_se_stad(SE_BIT(SE_CORE, 10, 0), 0);
        }
      } else if (pSt->Sub_rtn1 == ST_FILE_BOOK_LEFT) {
        pSt->F_move_x -= pSt->Sub_rtn2 * 16;
      } else {
        pSt->F_move_x += pSt->Sub_rtn2 * 16;
      }
      St_disp_filesel();
      ST_Om_trans();
      break;
    case ST_FILE_BOOK_ZOOM_IN:
      if (pSt->Sub_rtn2++ >= 11) {
        pSt->Sub_rtn1 = ST_FILE_BOOK_OPEN;
        pSt->Sub_rtn2 = 0;
      } else {
        pSt->Goffset_add += (short)(pSt->Sub_rtn2 * 4 + 20);
      }
      ST_Om_trans();
      break;
    case ST_FILE_BOOK_ZOOM_OUT:
      if (pSt->Sub_rtn2++ >= 11) {
        pSt->Sub_rtn1 = ST_FILE_BOOK_SELECT;
        pSt->Sub_rtn2 = 0;
      } else {
        pSt->Goffset_add -= (short)(pSt->Sub_rtn2 * 4 + 20);
      }
      ST_Om_trans();
      break;
    case ST_FILE_BOOK_OPEN:
    case ST_FILE_BOOK_CLOSE:
      if (pSt->Sub_rtn2++ >= 11) {
        if (pSt->Sub_rtn1 == ST_FILE_BOOK_OPEN) {
          pSt->Sub_rtn1 = ST_FILE_SELECT;
        } else {
          pSt->Sub_rtn1 = ST_FILE_BOOK_ZOOM_OUT;
        }
        pSt->Sub_rtn2 = 0;
      }
      ST_Om_trans();
      break;
    case ST_FILE_SELECT:
      old_file = pSt->F_sel_file;
      if (G.System_flg & SYS_PAD_REPEAT) {
        if (pG->Padd1 & PAD_UP) {
          move_file_tag(1);
        }
        if (pG->Padd1 & PAD_DOWN) {
          move_file_tag(0);
        }
        if (old_file != pSt->F_sel_file) {
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if ((pG->Key_trg & KEY_CONFIRM) && pSt->F_sel_book != ST_BOOK_FILE2 &&
          G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] != 0xff) {
        pSt->Sub_rtn1 = ST_FILE_PAGE_OPEN;
        pSt->F_page_no = 0;
        File2_flg = 0;
        File_page_load();
        St_init_disp_file(pSt_tex_top);
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
      } else {
        if ((pG->Key_trg & KEY_CONFIRM) && pSt->F_sel_book == ST_BOOK_FILE2 && file2_ok(pSt)) {
          pSt->Sub_rtn1 = ST_FILE_PAGE_OPEN;
          pSt->F_page_no = 0;
          File2_flg = 1;
          File_page_load();
          St_init_disp_file(pSt_tex_top);
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        } else if (pG->Key_trg & KEY_CANCEL) {
          pSt->Sub_rtn1 = ST_FILE_BOOK_CLOSE;
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        }
      }
      if (pSt->F_sel_book != ST_BOOK_FILE2) {
        St_disp_name(16, 203, 2, G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] + 104);
      } else {
        uchar q8, r8;

        q8 = pSt->F_sel_file / 2;
        r8 = pSt->F_sel_file % 2;
        if (!r8) {
          St_disp_name(16, 203, 2, (G.File2_tag[q8] >> 4) + 129);
        } else {
          St_disp_name(16, 203, 2, (G.File2_tag[q8] & 0xf) + 129);
        }
      }
      ST_Om_trans();
      break;
    case ST_FILE_PAGE_OPEN:
      if (pSt->Sub_rtn2++ >= 14) {
        pSt->Sub_rtn1 = ST_FILE_PAGE_NEXT_IN;
        pSt->Sub_rtn2 = 0;
        pSt->File_pos_x = 312;
        Snd_se_stad(SE_BIT(SE_CORE, 8, 0), 0);
        Bg_set_mode(4, 1);
        break;
      }
      pSt->Frame_pos_y += 22;
      pSt->Status_pos_x -= 22;
      pSt->Menu0_pos_y -= 19;
      pSt->Itemlist_pos_x += 21;
      pSt->Message_pos_y += 21;
      ST_Om_trans();
      break;
    case ST_FILE_PAGE_CLOSE:
    RTN_12:
      if (pSt->Sub_rtn2++ >= 13) {
        Bg_set_mode(4, 13);
        pSt->Sub_rtn1 = ST_FILE_SELECT;
        pSt->Sub_rtn2 = 0;
        pSt->Frame_pos_y -= 22;
        pSt->Status_pos_x += 22;
        pSt->Menu0_pos_y += 19;
        pSt->Itemlist_pos_x -= 21;
        pSt->Message_pos_y -= 21;
        St_init_disp_filesel(pSt_tex_top);
      } else {
        pSt->Frame_pos_y -= 22;
        pSt->Status_pos_x += 22;
        pSt->Menu0_pos_y += 19;
        pSt->Itemlist_pos_x -= 21;
        pSt->Message_pos_y -= 21;
      }
      ST_Om_trans();
      break;
    case ST_FILE_PAGE_READ:
      if (St.F_sel_book != ST_BOOK_FILE2) {
        page_max = File_data[G.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file]].Page_max;
      } else {
        uchar q8, r8;

        q8 = St.F_sel_file / 2;
        r8 = St.F_sel_file % 2;
        if (!r8) {
          page_max = File_data2[G.File2_tag[q8] >> 4].Page_max;
        } else {
          page_max = File_data2[G.File2_tag[q8] & 0xf].Page_max;
        }
      }
      if (pSt->blink_sw0) {
        if (pSt->blink_timer0 < 10) {
          pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 4;
      } else {
        if (pSt->blink_timer0 > 50) {
          pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 4;
      }
      if (pG->Key_trg & KEY_CANCEL) {
        pSt->Sub_rtn1 = ST_FILE_PAGE_CLOSE;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        goto RTN_12;
      }
      if ((G.System_flg & SYS_PAD_REPEAT) && (pG->Padd1 & (PAD_RIGHT | PAD_LEFT))) {
        if (pG->Padd1 & PAD_RIGHT) {
          if (pSt->F_page_no < page_max) {
            pSt->F_page_no++;
            pSt->Sub_rtn1 = ST_FILE_PAGE_NEXT_OUT;
            goto page;
          }
          pSt->Sub_rtn1 = ST_FILE_PAGE_LAST;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
        if ((pG->Padd1 & PAD_LEFT) && pSt->F_page_no) {
          pSt->F_page_no--;
          pSt->Sub_rtn1 = ST_FILE_PAGE_PREV_OUT;
        page:
          Snd_se_stad(SE_BIT(SE_CORE, 8, 0), 0);
        }
      }
      St_disp_file2();
      break;
    case ST_FILE_PAGE_LAST:
      if (pG->Key_trg & (KEY_CONFIRM | KEY_CANCEL)) {
        *(ushort *)&G.Ctpage = 0x917;
        Mapping_tim_dummy(ST_WORK(ST_TEX));
        pSt->Sub_rtn1 = ST_FILE_PAGE_CLOSE;
        Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
        goto RTN_12;
      }
      if ((G.System_flg & SYS_PAD_REPEAT) && (pG->Padd1 & PAD_LEFT)) {
        pSt->Sub_rtn1 = ST_FILE_PAGE_READ;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 4;
      }
      St_disp_file2();
      break;
    case ST_FILE_PAGE_NEXT_OUT:
    case ST_FILE_PAGE_NEXT_IN:
      if (pSt->Sub_rtn2++ >= 11) {
        if (pSt->Sub_rtn1 == ST_FILE_PAGE_NEXT_OUT) {
          File_page_load();
          pSt->File_pos_x = 312;
          pSt->Sub_rtn1 = ST_FILE_PAGE_NEXT_IN;
        } else {
          pSt->Sub_rtn1 = ST_FILE_PAGE_READ;
        }
        pSt->Sub_rtn2 = 0;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 4;
      } else if (pSt->Sub_rtn1 == ST_FILE_PAGE_NEXT_OUT) {
        pSt->File_pos_x -= File_slide_tbl[pSt->Sub_rtn2];
      } else {
        pSt->File_pos_x -= File_slide_tbl[11 - pSt->Sub_rtn2];
      }
      St_disp_file2();
      break;
    case ST_FILE_PAGE_PREV_OUT:
    case ST_FILE_PAGE_PREV_IN:
      if (pSt->Sub_rtn2++ >= 11) {
        if (pSt->Sub_rtn1 == ST_FILE_PAGE_PREV_OUT) {
          File_page_load();
          pSt->File_pos_x = -262;
          pSt->Sub_rtn1 = ST_FILE_PAGE_PREV_IN;
        } else {
          pSt->Sub_rtn1 = ST_FILE_PAGE_READ;
        }
        pSt->Sub_rtn2 = 0;
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 4;
      } else if (pSt->Sub_rtn1 == ST_FILE_PAGE_PREV_OUT) {
        pSt->File_pos_x += File_slide_tbl[pSt->Sub_rtn2];
      } else {
        pSt->File_pos_x += File_slide_tbl[11 - pSt->Sub_rtn2];
      }
      St_disp_file2();
      break;
  }
  St_disp_frame(1);
}

void file_moji_load(void) {
  long n;

  if (St.F_sel_book == ST_BOOK_FILE2) {
    n = St.F_sel_file;
    switch (n % 2) {
      case 0:
        Task_exit();
        break;
      case 1:
        Task_exit();
        break;
      default:
        Task_exit();
        break;
    }
  } else {
    Task_exit();
  }
}

void move_file_tag(ulong type) {
  STATUS *pSt;
  ulong i;
  ulong cnt;
  ulong book_no;

  pSt = &St;
  i = 8;
  cnt = 0;
  book_no = pSt->F_sel_book * 8;
  if (pSt->F_sel_book != ST_BOOK_FILE2) {
    while (i != 0) {
      i--;
      if (G.File_tag_bk[book_no + i] != 0xff) {
        cnt++;
      }
    }
    if (cnt) {
      if (type) {
      prev:
        pSt->F_sel_file--;
        if (pSt->F_sel_file < 0) {
          pSt->F_sel_file = 7;
        }
        if (G.File_tag_bk[book_no + pSt->F_sel_file] == 0xff) {
          goto prev;
        }
      } else {
      next:
        pSt->F_sel_file++;
        if (pSt->F_sel_file >= 8) {
          pSt->F_sel_file = 0;
        }
        if (G.File_tag_bk[book_no + pSt->F_sel_file] == 0xff) {
          goto next;
        }
      }
    }
  } else if (G.File2_num != 0xff) {
    if (type) {
      pSt->F_sel_file--;
      if (pSt->F_sel_file < 0) {
        pSt->F_sel_file = G.File2_num - 1;
      }
    } else {
      pSt->F_sel_file++;
      if (pSt->F_sel_file > G.File2_num - 1) {
        pSt->F_sel_file = 0;
      }
    }
  }
}

void St_menu0_map(void) {
  RECT rect;
  STATUS *pSt;
  GLOBAL *pG;
  ulong old_map_no;
  ulong file_no;

  pSt = &St;
  pG = &G;
  pSt->Exit_flg = 0;
  switch (pSt->Sub_rtn1) {
    case ST_MAP_INIT:
      bk_sub_thread = Sub_thread_hold;
      Sub_thread_mode_set(0);
      pSt->Map_no = Check_map_no(G.Stage_no, G.Room_no);
      file_no = Map_img_id[Map_info[pSt->Map_no].File_no];
      Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x7)) & ~7), Map_img, file_no, 1);
      rect.x = 448;
      rect.y = 256;
      rect.w = 64;
      rect.h = 256;
      pSt->Sub_rtn1 = ST_MAP_OPEN;
      pSt->Sub_rtn2 = 0;
      pSt->Map_offset_x = 0;
      pSt->Map_offset_y = 0;
      St_init_disp_map();
      break;
    case ST_MAP_OPEN:
      if (pSt->Sub_rtn2++ >= 13) {
        pSt->Sub_rtn1 = ST_MAP_SELECT;
        pSt->Sub_rtn2 = 0;
        Snd_se_stad(SE_BIT(SE_CORE, 9, 0), 0);
      }
      pSt->Status_pos_x -= 22;
      pSt->Menu0_pos_y -= 19;
      pSt->Itemlist_pos_x += 21;
      pSt->Message_pos_y += 21;
      break;
    case ST_MAP_CLOSE:
      if (pSt->Sub_rtn2++ >= 13) {
        pSt->Sub_rtn0 = ST_MENU0_SELECT;
        pSt->Sub_rtn1 = 0;
        pSt->Sub_rtn2 = 0;
      }
      pSt->Status_pos_x += 22;
      pSt->Menu0_pos_y += 19;
      pSt->Itemlist_pos_x -= 21;
      pSt->Message_pos_y -= 21;
      break;
    case ST_MAP_SELECT:
      old_map_no = pSt->Map_no;
      if (pSt->blink_sw0) {
        if (pSt->blink_timer0 < 10) {
          pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 4;
      } else {
        if (pSt->blink_timer0 > 80) {
          pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 4;
      }
      if ((G.System_flg & SYS_PAD_REPEAT) && pSt->Map_no >= 2) {
        if ((pG->Padd1 & PAD_UP) && map_up_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_up_floor[pSt->Map_no])) {
          pSt->Map_no = map_up_floor[pSt->Map_no];
        }
        if ((pG->Padd1 & PAD_DOWN) && map_down_floor[pSt->Map_no] >= 2 &&
            Flg_ck(&G.Map_o_flg, map_down_floor[pSt->Map_no])) {
          pSt->Map_no = map_down_floor[pSt->Map_no];
        }
        if (old_map_no != pSt->Map_no) {
          pSt->Sub_rtn1 = ST_MAP_FLOOR_CHANGE;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
        }
      }
      if (pG->Key_trg & KEY_CANCEL) {
        pSt->Sub_rtn1 = ST_MAP_CLOSE;
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        Sub_thread_mode_set(bk_sub_thread);
      }
      if (pSt->Sub_rtn1 == ST_MAP_SELECT) {
        St_disp_map();
      }
      break;
    case ST_MAP_FLOOR_CHANGE:
      file_no = Map_img_id[Map_info[pSt->Map_no].File_no];
      Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x7)) & ~7), Map_img, file_no, 1);
      rect.x = 448;
      rect.y = 256;
      rect.w = 64;
      rect.h = 256;
      St_init_disp_map();
      pSt->blink_timer0 = 4;
      pSt->blink_sw0 = 0;
      pSt->Sub_rtn1 = ST_MAP_SELECT;
      break;
  }
  St_disp_wall();
}

void St_init_map_door(void) {
  SPRT *sp;
  ulong i;
  ulong j;

  Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x8807)) & ~7), &Map_door_img, 0x15c3, 1);
  sp = (SPRT *)(ITEM_BUF + 0xa64);
  j = 14;
  do {
    j--;
    for (i = 2; i != 0; i--) {
      setSemiTrans(sp, 0);
      setRGB0(sp, 128, 128, 128);
      if (Map_door_tbl[j].Flg) {
        setUV0(sp, (Map_door_tbl[j].Uv & 3) << 3, 0);
      } else {
        setUV0(sp, ((Map_door_tbl[j].Uv & 3) << 3) | 0x20, 0);
      }
      setXY0(sp, Map_door_tbl[j].X, Map_door_tbl[j].Y);
      setWH(sp, 8, 8);
      sp->pImg = &Map_door_img;
      sp->clut = 0;
      sp->code = 0;
      sp++;
    }
  } while (j != 0);
}

void St_map_door_disp(void) {
  SPRT *sp;
  MAP_DOOR *p;
  MAP_DOOR *pT;
  ulong i;
  uchar *q;

  Gfx_sprite_reset();
  q = ITEM_BUF;
  sp = (SPRT *)(q + 0xa64);
  i = 14;
  do {
    i--;
    p = &Map_door_tbl[i];
    if (St.blink_sw0) {
      setRGB0(sp, 0x80, 0x80, 0x80);
    } else {
      setRGB0(sp, 0x50, 0x50, 0x50);
    }
    if (Flg_ck(&G.Map_i_flg, St.Map_no)) {
      pT = p;
      if (pT->Map_no == St.Map_no && !Flg_ck(G.Key_flg, pT->Key_no)) {
        if (!(G.Status_flg & STAT_SCENARIO_B)) {
          if (!(pT->Uv & 0x40)) {
            G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
          }
        } else {
          do { } while (0);
          if (G.Status_flg & STAT_CLAIRE) {
            pT = p;
            if (pT->Uv & 0x40) {
              goto next;
            }
          }
          if (!(p->Uv & 0x80)) {
            G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
          }
        }
      }
    }
  next:
    sp += 2;
    pT = 0;
  } while (i != 0);
}

void St_init_disp_map(void) {
  SPRT *sp;
  ulong i;
  ulong j;
  MAP_DATA *pMap_data;
  ulong no;

  no = St.Map_no;
  sp = (SPRT *)ST_WORK(ST_MAP_SPRT);
  for (i = 2; i != 0; i--) {
    setSemiTrans(sp, 0);
    setRGB0(sp, 128, 128, 128);
    setUV0(sp, 0, 0);
    setWH(sp, 12, 12);
    sp->pImg = &Status_parts_img;
    sp->clut = 0x20;
    sp++;
  }
  for (j = 2; j != 0;) {
    j--;
    for (i = 2; i != 0; i--) {
      setSemiTrans(sp, 1);
      setRGB0(sp, 128, 128, 128);
      setUV0(sp, j * 14, 12);
      setWH(sp, 14, 12);
      sp->pImg = &Status_parts_img;
      sp->clut = 0x40;
      sp++;
    }
  }
  for (j = 2; j != 0;) {
    j--;
    for (i = 2; i != 0; i--) {
      setSemiTrans(sp, 1);
      setRGB0(sp, 128, 128, 128);
      setUV0(sp, Map_char_tbl[j][0], Map_char_tbl[j][1]);
      setWH(sp, Map_char_tbl[j][2], Map_char_tbl[j][3]);
      sp->pImg = Map_img;
      sp->clut = 0;
      sp++;
    }
  }
  j = Map_info[no].Room_num;
  pMap_data = Map_info[no].pMap_data;
  do {
    j--;
    for (i = 2; i != 0; i--) {
      setSemiTrans(sp, 1);
      setRGB0(sp, 128, 128, 128);
      setUV0(sp, pMap_data[j].U, pMap_data[j].V);
      setWH(sp, pMap_data[j].W, pMap_data[j].H);
      sp->pImg = Map_img;
      sp->clut = 0x20;
      sp++;
    }
  } while (j != 0);
  St_init_map_door();
}

void St_disp_map(void) {
  ulong now_room;
  ulong now_map;
  SPRT *sp;
  ulong col;
  ulong i;
  STATUS *pSt;
  MAP_DATA *pMap_data;
  uchar *pFloor;
  ulong *pC;
  ulong tmp;

  Gfx_sprite_reset();
  sp = (SPRT *)ST_WORK(ST_MAP_SPRT);
  i = 2;
  col = 64;
  pSt = &St;
  now_map = Check_map_no(G.Stage_no, G.Room_no);
  sp += 2;
  now_room = Check_room_no(pSt->Map_no, G.Room_no);
  pMap_data = Map_info[pSt->Map_no].pMap_data;
  if (pSt->Map_no >= 2) {
    do {
      i--;
      setXY0(sp, 152, i * 194 + 20);
      if (pSt->blink_sw0) {
        setRGB0(sp, 64, 64, 64);
      } else {
        setRGB0(sp, 128, 128, 128);
      }
      if (i) {
        pFloor = &map_down_floor[pSt->Map_no];
        if (*pFloor >= 2 && Flg_ck(&G.Map_o_flg, *pFloor)) {
          G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
        }
      } else {
        pFloor = &map_up_floor[pSt->Map_no];
        if (*pFloor >= 2 && Flg_ck(&G.Map_o_flg, *pFloor)) {
          G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
        }
      }
      sp += 2;
    } while (i != 0);
  } else {
    sp += 4;
  }
  i = 2;
  do {
    i--;
    setXY0(sp, i * 240 + 10, i * 5 + 16);
    G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
    sp += 2;
  } while (i != 0);
  i = Map_info[pSt->Map_no].Room_num;
  do {
    pC = &G.Map_c_flg[1];
    i--;
    setXY0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
    if (pSt->Map_no == 2 && i == 14) {
      if (G.Room_no == i) {
        if (Flg_ck(pC, 8)) {
          if (Flg_ck(pC, 12)) {
            setUV0(sp, pMap_data[14].U, 80);
            col = 0x120;
          } else {
            setUV0(sp, pMap_data[14].U, 152);
            col = 0xa0;
          }
        }
        if (Flg_ck(pC, 9)) {
          if (Flg_ck(pC, 11)) {
            setUV0(sp, pMap_data[i].U, 152);
            col = 0x120;
          } else {
            setUV0(sp, pMap_data[i].U, 80);
            col = 0xa0;
          }
        }
      } else {
        if (!Flg_ck(G.Map_flg, MAP_R20E) && !Flg_ck(&G.Map_i_flg, Map_info[pSt->Map_no].Map)) {
          goto next;
        }
        if (Flg_ck(pC, 11)) {
          setUV0(sp, pMap_data[14].U, 152);
          col = 0x80;
          if (Flg_ck(pC, 12)) {
            col = 0x80;
          }
        } else {
          setUV0(sp, pMap_data[14].U, 80);
          col = 0x20;
          if (Flg_ck(pC, 12)) {
            col = 0x80;
          }
        }
      }
      sp->clut = col;
      G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
      goto next;
    } else {
      if (Flg_ck(&G.Map_c_flg[1], pMap_data[i].Change_flag)) {
        col = 0x120;
      } else {
        col = 0x80;
      }
      if (pSt->Map_no == now_map && i == now_room) {
        col += 0x20;
      }
      if (Flg_ck(&G.Map_i_flg, Map_info[pSt->Map_no].Map)) {
        if (!Flg_ck(G.Map_flg, pMap_data[i].Map_flg)) {
          if (G.Player.Id & 1) {
            tmp = pMap_data[i].Pl1_flg;
          } else {
            tmp = pMap_data[i].Pl0_flg;
          }
          if ((tmp & 1) && !(G.Status_flg & STAT_SCENARIO_B)) {
            goto next;
          }
          if ((tmp & 2) && (G.Status_flg & STAT_SCENARIO_B)) {
            goto next;
          }
          if (Flg_ck(&G.Map_c_flg[1], pMap_data[i].Change_flag)) {
            col = 0xc0;
          } else {
            col = 0x20;
          }
          sp->clut = col;
          G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
          goto next;
        }
      } else if (!Flg_ck(G.Map_flg, pMap_data[i].Map_flg)) {
        goto next;
      }
    }
    sp->clut = col;
    G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
  next:
    sp += 2;
  } while (i != 0);
  sp = (SPRT *)ST_WORK(ST_MAP_SPRT);
  now_room = Check_room_no(pSt->Map_no, G.Room_no);
  pMap_data = Map_info[pSt->Map_no].pMap_data;
  if (pSt->Map_no == now_map) {
    pSt->Map_pos_x = (G.Player.Pos_x + 28000) / 450;
    pSt->Map_pos_y = -((G.Player.Pos_z + 28000) / 450);
    pSt->Map_pos_x += pSt->Map_offset_x;
    pSt->Map_pos_y += pSt->Map_offset_y;
    i = ((G.Player.Cdir_y + 256) >> 9) & 7;
    setUV0(sp, i * 12, 0);
    i = pSt->blink_timer0 + 40;
    setRGB0(sp, (uchar)i, (uchar)i, (uchar)i);
    setXY0(sp, St.Map_pos_x + pMap_data[now_room].B_pos_x, St.Map_pos_y + pMap_data[now_room].B_pos_y);
    G.pOt2 = Gfx_sprite(G.pOt2, sp, 0, 0);
  }
  if (!(G.Status_flg & STAT_SURVIVOR)) {
    St_map_door_disp();
  }
}

ulong Check_map_no(ulong stage, ulong room) {
  ulong floor;

  floor = G.Player.nFloor;
  switch (stage) {
    case 0:
      if (room == 17 || room == 23 || (room == 18 && floor == 3)) {
        return 4;
      }
      if (room < 4) {
        return 0;
      }
      if (room < 8) {
        return 1;
      }
      if (room < 22) {
        return 3;
      }
      if (room == 22) {
        if (floor == 4) {
          return 3;
        }
        return 2;
      }
      break;
    case 1:
      if (room == 27) {
        return 3;
      }
      if (room >= 17) {
        return 5;
      }
      return 2;
    case 2:
      if (room < 2 || room == 8) {
        return 5;
      }
      return 6;
    case 3:
      if (room == 0 && floor > 3) {
        return 7;
      }
      if (room == 1 && floor > 3) {
        return 7;
      }
      if (room == 3 && floor > 3) {
        return 7;
      }
      if (room == 11 || room == 2 || room == 9) {
        return 7;
      }
      return 8;
    case 4:
      if (room < 3 || room == 8) {
        return 9;
      }
      if (G.Status_flg & STAT_SCENARIO_B && room == 3) {
        if (Flg_ck(G.Common_flg, COM_UP_KEY_USED)) {
          return 10;
        }
        return 11;
      }
      if (room == 5) {
        if (G.Status_flg & STAT_SCENARIO_B) {
          if (Flg_ck(G.Common_flg, COM_TURNTABLE_DOWN)) {
            return 13;
          }
        } else if (Flg_ck(G.Common_flg, COM_TURNTABLE_DOWN)) {
          return 16;
        }
        if (Flg_ck(G.Common_flg, COM_TURNTABLE_ON)) {
          return 12;
        }
      }
      if (room < 6) {
        return 10;
      }
      if (room == 9) {
        return 12;
      }
      return 11;
    case 5:
      if (room == 1) {
        if (G.Room_no_old == 0x602) {
          return 13;
        }
        return 16;
      }
      if (room == 3 && floor < 3) {
        return 14;
      }
      if (room == 14 && bk_cut == 1) {
        return 17;
      }
      if (room < 5) {
        return 13;
      }
      if (room == 5) {
        return 15;
      }
      if (room < 18) {
        return 16;
      }
      return 17;
    case 6:
      if (Flg_ck(G.Common_flg, COM_TRAIN_STARTED)) {
        return 19;
      }
      return 18;
  }
  return 0;
}

ulong Check_room_no(ulong map_no, ulong room) {
  switch (map_no) {
    case 0:
      if (room >= 24) {
        return room - 20;
      }
      return room;
    case 2:
      if (room == 22) {
        return 17;
      }
      return room;
    case 3:
      if (room == 27) {
        return 14;
      }
      if (room >= 18) {
        room--;
      }
      return room - 8;
    case 4:
      if (room == 23) {
        room = 16;
      }
      return room - 16;
    case 5:
      if (room == 8) {
        return 2;
      }
      if (room >= 25) {
        return room - 16;
      }
      if (room < 17) {
        return room;
      }
      return room - 14;
    case 6:
      if (room >= 9) {
        return room - 3;
      }
      return room - 2;
    case 7:
      if (room == 9) {
        return 4;
      }
      if (room == 11) {
        return 5;
      }
      return room;
    case 8:
      if (room < 2) {
    case 13:
    case 18:
        return room;
      }
      if (room < 6) {
        return room - 1;
      }
      if (room < 9) {
        return room - 2;
      }
      if (room < 11) {
        return room - 3;
      }
      if (room >= 17) {
        return room;
      }
    case 1:
      return room - 4;
    case 9:
      if (room == 8) {
        return 3;
      }
      return room;
    case 10:
      return room - 3;
    case 11:
      if (room == 3) {
        return 0;
      }
      return room - 5;
    case 12:
      return room != 9;
    case 14:
    case 15:
      return 0;
    case 16:
      if (room == 5) {
        return 12;
      }
      if (room == 1) {
        return 11;
      }
      if (room == 17) {
        return 2;
      }
      return room - 6;
    case 17:
      if (room == 14) {
        return 6;
      }
      return room - 18;
    case 19:
      return room != 3;
  }
  return 0;
}

void St_menu1_map(void) {
  RECT rect;
  STATUS *pSt;
  GLOBAL *pG;
  ulong old_map_no;

  pSt = &St;
  pG = &G;
  switch (pSt->Sub_rtn1) {
    case ST_DMAP_SELECT:
      old_map_no = St.Map_no;
      if (St.blink_sw0) {
        if (St.blink_timer0 < 10) {
          St.blink_sw0 = 0;
        }
        St.blink_timer0 -= 4;
      } else {
        if (St.blink_timer0 > 80) {
          St.blink_sw0 = 1;
        }
        St.blink_timer0 += 4;
      }
      if ((G.System_flg & SYS_PAD_REPEAT) && pSt->Map_no >= 2) {
        if ((pG->Padd1 & PAD_UP) && map_up_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_up_floor[pSt->Map_no])) {
          pSt->Map_no = map_up_floor[pSt->Map_no];
        }
        if ((pG->Padd1 & PAD_DOWN) && map_down_floor[pSt->Map_no] >= 2 &&
            Flg_ck(&G.Map_o_flg, map_down_floor[pSt->Map_no])) {
          pSt->Map_no = map_down_floor[pSt->Map_no];
        }
        if (old_map_no != pSt->Map_no) {
          pSt->Sub_rtn1 = ST_DMAP_FLOOR_CHANGE;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          break;
        }
      }
      if ((G.Key_trg & KEY_STATUS) || (pG->Key_trg & (KEY_CANCEL | KEY_STATUS))) {
        Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
        pSt->Sub_rtn0 = ST_FADE_OUT_SET;
      }
      break;
    case ST_DMAP_FLOOR_CHANGE:
      Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x7)) & ~7), Map_img, Map_img_id[Map_info[St.Map_no].File_no], 1);
      rect.x = 448;
      rect.y = 256;
      rect.w = 64;
      rect.h = 256;
      St_init_disp_map();
      St.blink_sw0 = 0;
      St.blink_timer0 = 4;
      St.Sub_rtn1 = ST_DMAP_SELECT;
      break;
  }
}

void St_init03(void) {
  ulong file_no;
  RECT rect;

  St.Main_rtn = ST_RTN_MAIN;
  St.Sub_rtn0 = ST_MENU1_MAP;
  St.Map_no = Check_map_no(G.Stage_no, G.Room_no);
  file_no = Map_img_id[Map_info[St.Map_no].File_no];
  Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x7)) & ~7), Map_img, file_no, 1);
  rect.x = 448;
  rect.y = 256;
  rect.w = 64;
  rect.h = 256;
  St.Map_offset_x = 0;
  St.Map_offset_y = 0;
  St_init_disp_map();
  Fade_set(0x200, -0x1800, 7, 1);
  do {
    Task_sleep(1);
    St_disp_wall();
    St_disp_map();
  } while (!Fade_status(0));
  Snd_se_stad(SE_BIT(SE_CORE, 9, 0), 0);
}

void St_main03(void) {
  (*Status_direct_map_proc_tbl[St.Sub_rtn0])();
  St_disp_wall();
  if (St.Sub_rtn1 == ST_DMAP_SELECT) {
    St_disp_map();
  }
}

void St_disp_map_view(void) {
  SPRT *sp;
  STATUS *pSt;
  MAP_DATA *pMap_data;
  MAP_DATA *pMap;
  ulong now_room;
  ulong col;
  ulong tmp;
  ulong i;
  ulong *pC;
  ulong *pM;

  sp = (SPRT *)ST_WORK(ST_MAP_SPRT);
  pSt = &St;
  col = 64;
  if (pSt->blink_sw0) {
    if (pSt->blink_timer0 < 10) {
      Snd_se_stad(SE_BIT(SE_ROOM, 43, 0), 0);
      pSt->blink_sw0 = 0;
    }
    pSt->blink_timer0 -= 4;
  } else {
    if (pSt->blink_timer0 > 80) {
      pSt->blink_sw0 = 1;
    }
    pSt->blink_timer0 += 4;
  }
  sp += 6;
  now_room = Check_room_no(pSt->Map_no, Map_view_room_tbl[pSt->Map_view_no]);
  pMap_data = Map_info[pSt->Map_no].pMap_data;
  i = 2;
  do {
    i--;
    setXY0(sp, i * 240 + 10, i * 5 + 16);
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
    sp += 2;
  } while (i != 0);
  i = Map_info[pSt->Map_no].Room_num;
  do {
    pC = &G.Map_c_flg[1];
    pM = G.Map_flg;
    i--;
    setXY0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
    if (pSt->Map_no == 2 && i == 14) {
      if (G.Room_no == i) {
        if (Flg_ck(pC, 8)) {
          if (Flg_ck(pC, 12)) {
            setUV0(sp, pMap_data[14].U, 80);
            col = 0x120;
          } else {
            setUV0(sp, pMap_data[14].U, 152);
            col = 0x1a0;
          }
        }
        if (Flg_ck(pC, 9)) {
          if (Flg_ck(pC, 11)) {
            setUV0(sp, pMap_data[i].U, 152);
            col = 0x120;
          } else {
            setUV0(sp, pMap_data[i].U, 80);
            col = 0x1a0;
          }
        }
      } else {
        if (!Flg_ck(pM, MAP_R20E)) {
          goto next;
        }
        if (Flg_ck(pC, 11)) {
          setUV0(sp, pMap_data[14].U, 152);
          col = 0x180;
          if (Flg_ck(pC, 12)) {
            col = 0x80;
          }
        } else {
          setUV0(sp, pMap_data[14].U, 80);
          col = 0x20;
          if (Flg_ck(pC, 12)) {
            col = 0x180;
          }
        }
      }
      sp->clut = col;
      G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
      goto next;
    } else {
      pMap = &pMap_data[i];
      if (Flg_ck(pC, pMap->Change_flag)) {
        col = 0x120;
      } else {
        col = 0x80;
      }
      if (i == now_room) {
        if (pSt->blink_sw0) {
          if (Flg_ck(pC, pMap->Change_flag)) {
            col = 0xc0;
          } else {
            col = 0x20;
          }
        } else {
          col += 0x20;
        }
      } else if (Flg_ck(pC + 1, Map_info[pSt->Map_no].Map)) {
        if (!Flg_ck(pC - 5, pMap->Map_flg)) {
          if (G.Player.Id & 1) {
            tmp = pMap->Pl1_flg;
          } else {
            tmp = pMap->Pl0_flg;
          }
          if ((tmp & 1) && !(G.Status_flg & STAT_SCENARIO_B)) {
            goto next;
          }
          if ((tmp & 2) && (G.Status_flg & STAT_SCENARIO_B)) {
            goto next;
          }
          if (Flg_ck(&G.Map_c_flg[1], pMap_data[i].Change_flag)) {
            col = 0xc0;
          } else {
            col = 0x20;
          }
        }
      } else if (!Flg_ck(pC - 5, pMap_data[i].Map_flg)) {
        goto next;
      }
    }
    sp->clut = col;
    G.pOt1 = Gfx_sprite(G.pOt1, sp, 0, 0);
  next:
    sp += 2;
  } while (i != 0);
  if (!(G.Status_flg & STAT_SURVIVOR)) {
    St_map_door_disp();
  }
}

void St_init_map_view(void) {
  RECT rect;
  STATUS *pSt;
  ulong file_no;

  pSt = &St;
  pSt->Main_rtn = ST_RTN_MAIN;
  pSt->blink_sw0 = 1;
  pSt->Sub_rtn0 = ST_MAP_VIEW_EXIT;
  pSt->Map_offset_x = 0;
  pSt->Map_offset_y = 0;
  pSt->blink_timer0 = 10;
  switch (pSt->Map_view_no) {
    case 0:
      pSt->Map_no = 5;
      break;
    case 2:
      pSt->Map_no = 5;
      break;
    case 3:
      pSt->Map_no = 16;
      break;
    case 1:
    case 4:
      pSt->Map_no = 3;
      break;
  }
  file_no = Map_img_id[Map_info[pSt->Map_no].File_no];
  Tex_load_buf((void *)((ulong)(ST_WORK(ST_TEX + 0x7)) & ~7), Map_img, file_no, 1);
  rect.x = 448;
  rect.y = 256;
  rect.w = 64;
  rect.h = 256;
  St_init_disp_map();
  Fade_set(0x200, -0x1800, 7, 1);
  do {
    Task_sleep(1);
    St_disp_wall();
    St_disp_map_view();
  } while (!Fade_status(0));
  Snd_se_stad(SE_BIT(SE_CORE, 9, 0), 0);
  Sub_thread_mode_set(1);
}

void St_map_view_exit(void) {
  if (G.Key_trg & (KEY_CANCEL | KEY_STATUS)) {
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
    St.Sub_rtn0 = ST_FADE_OUT_SET;
  }
}

void St_main_map_view(void) {
  (*Status_map_view_proc_tbl[St.Sub_rtn0])();
  St_disp_wall();
  St_disp_map_view();
}
