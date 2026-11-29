#include "common/common.h"
#include "block0/om.h"
#include "block0/n64gfx.h"

extern float Zbuf_depth_scale;
extern float Persp_z_scale;
extern float Persp_z_ofs;
ushort Zbuf_encode(ulong a);

typedef struct {
  long Fmt;
  long W;
  long H;
  long Cw;
  long Ch;
  uchar *pImg;
  uchar *pClut;
} ESP_TEX;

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
  ushort z;
  short x3, y3;
  uchar u3, v3;
  ushort pad;
  ESP_TEX *pTex;
} PSP_FT4;

typedef struct {
  short Id;
  ushort X;
  short Y;
  ushort Z;
  ushort W;
  ushort H;
} PSP_HEAD;

extern ESP_TEX Psp_tex;
extern long Psp_list_cnt;
extern PSP_HEAD *Psp_list[];
extern PSP_FT4 Psp_poly;
extern uchar Dbg_cnt_no;
extern long Col_chg_cnt;
extern ushort Snd_door_ready;
extern ushort *Room_rid_tbl[];
extern ushort *Room_flr_tbl[];
extern ushort *Room_sca_tbl[];
extern ushort *Room_rvd_tbl[];
extern ushort *Room_lit_tbl[];
extern ushort *Room_scdx_tbl[];
extern ushort *Room_scd_a_tbl[];
extern ushort *Room_scd_b_tbl[];
extern ushort **Room_pr2_tbl[];
extern ushort *Room_blk_tbl[];
extern uchar **Room_esp_tbl[];
extern ushort Esp_e64_file[50];
extern ESP_TEX Esp_tex[8];
extern ushort *Room_msg_tbl[];
extern ushort ***Room_om_tbl[2];
extern ushort Om_common_list[];
extern OM_LINK *pOm_common;
extern ushort *Room_edt_tbl[];
extern uchar *Room_reverb_tbl[];
extern long Free_work_left;
extern long Free_work_min;
extern ushort Psp_src_w;
extern ushort Psp_src_h;
extern float Psp_scale_x;
extern float Psp_scale_y;
extern ushort *pZbuf;
extern ulong Screen_w;
long Sprite_block_repack(uchar *p, long Size);
void memcpy16_rev(uchar *pDst, uchar *pSrc, long a2, long a3, long a4);
void Rbj_load(void);
void Em_set(void);
void Item_rnd_set(void);

#define TRACE() (Dbg_cnt[Dbg_cnt_no]++)
#define ALIGN8(p) if ((ulong)(p) & 7) { (p) = (uchar *)(((ulong)(p) + 7) & ~7); }
#define RTBL(t) (t)[pG->Stage_no][pG->Room_no]

static const char Str_FixedList_SubMenuFxn_800B9160[] = "cFixedList_ tSubMenuFxn add failed.\n";
static const char Str_FixedList_Vptr_800B9188[] = "cFixedList_ tVptr add failed.\n";
static const char Str_FixedList_Cptr_800B91A8[] = "cFixedList_ tCptr add failed.\n";
static const char Str_DevMenuUI_Working_800B91C8[] = "cDevMenuUI_State_Working";
static const char Str_DevMenuUI_Selecting_800B91E4[] = "cDevMenuUI_State_Selecting";

void Psp_trans(void) {
  uchar *pData;
  ulong *Flg;
  ESP_TEX *pTex;
  long i;
  float scale;

  Gfx_sprite_reset();
  scale = 1.0714285f;
  if (Psp_tex.pClut && (G.System_flg & SYS_GAME)) {
    pData = (uchar *)G.pRoom->pRcut[G.Cut_no].pSp;
    if ((long)pData != -1) {
      Flg = G.Pri_be_flg[G.Cut_no];
      i = 0;
      pTex = &Psp_tex;
      for (;; i++) {
        PSP_HEAD *p;
        ulong w;
        ulong t;

        if (i >= Psp_list_cnt) {
          break;
        }
        p = Psp_list[i];
        if (p == 0) {
          continue;
        }
        pData = (uchar *)(((ulong)p + 0x13) & ~7);
        if (!Flg_ck(Flg, p->Id & 0x7fff)) {
          continue;
        }
        pTex->pImg = pData;
        w = p->W;
        pTex->W = w;
        Psp_poly.u3 = w;
        Psp_poly.u1 = w;
        t = p->X;
        t += (uchar)w;
        Psp_poly.x3 = t;
        Psp_poly.x1 = t;
        t = p->H;
        pTex->H = t;
        Psp_poly.v3 = t;
        Psp_poly.v2 = t;
        Psp_poly.y3 = (ulong)((p->Y + (uchar)t) * scale);
        Psp_poly.y2 = Psp_poly.y3;
        Psp_poly.x0 = Psp_poly.x2 = p->X;
        Psp_poly.z = p->Z;
        Psp_poly.y0 = Psp_poly.y1 = (ulong)(p->Y * scale);
        G.pOt1 = Gfx_poly_ft4(G.pOt1, &Psp_poly, 1);
      }
    }
  }
}

ushort Zbuf_encode(ulong a) {
  ulong e;
  ulong m;

  e = 0;
  if (a < 0x20000) {
    m = a >> 6 & 0x7ff;
  } else if (e = 1, a < 0x30000) {
    m = a >> 5 & 0x7ff;
  } else if (e = 2, a < 0x38000) {
    m = a >> 4 & 0x7ff;
  } else if (e = 3, a < 0x3c000) {
    m = a >> 3 & 0x7ff;
  } else if (e = 4, a < 0x3e000) {
    m = a >> 2 & 0x7ff;
  } else if (e = 5, a < 0x3f000) {
    m = a >> 1 & 0x7ff;
  } else {
    e = 6;
    if (a >= 0x3f800) {
      e = 7;
    }
    m = a & 0x7ff;
  }
  e <<= 13;
  return m << 2 | e;
}

ushort Zbuf_depth(float z) {
  z *= Zbuf_depth_scale;
  if (z < 512.0) {
    z = 512.0f;
  }
  z = -z;
  return Zbuf_encode((short)((z * Persp_z_scale + Persp_z_ofs) / -z * 16352.0f + 16352.0f) << 3);
}

void Cut_sprite_set(uchar Mode) {
  uchar *pData;
  PSP_HEAD *p;
  ulong *Flg;
  long n;
  long f;
  ushort x;
  ushort y;
  ushort x0;
  ushort y0;
  ushort xe;
  ushort ye;
  ushort z;
  ushort ey;
  ushort xx;
  ushort yy;
  ulong c;

  if ((G.System_flg & (SYS_GAME | SYS_ENDING)) == SYS_GAME) {
    pData = (uchar *)G.pRoom->pRcut[G.Cut_no].pSp;
    if ((long)pData != -1) {
      Psp_src_w = *(ushort *)pData;
      pData += 2;
      Psp_src_h = *(ushort *)pData;
      pData += 2;
      n = *(ushort *)pData;
      pData += 2;
      Psp_list_cnt = n;
      Flg = G.Pri_be_flg[G.Cut_no];
      Psp_scale_x = (float)Screen_w / Psp_src_w;
      Psp_scale_y = (float)Screen_h / Psp_src_h;
      if (Mode) {
        while (1) {
          if (--n == -1) {
            break;
          }
          p = (PSP_HEAD *)pData;
          f = Flg_ck(Flg, p->Id & 0x7fff);
          pData += 12;
          if (p->Id & 0x8000) {
            pData = (uchar *)(((ulong)pData + 7) & ~7);
            pData += p->W * p->H;
          } else {
            Psp_list[n] = 0;
            x0 = p->X;
            if ((short)p->X < 0) {
              x0 = 0;
            }
            y0 = p->Y;
            x = x0;
            if (p->Y < 0) {
              y0 = 0;
            }
            y = y0;
            z = Zbuf_depth(p->Z) | 1;
            xe = p->W + x0;
            ye = p->H + y;
            for (;; x = x0, y++) {
              ushort *pz;

              if (y >= ye) {
                break;
              }
              for (;;) {
                ushort sx;
                ushort ex;

                if (x == xe) {
                  break;
                }
                c = *pData++;
                if (c & 0x80) {
                  c &= 0x7f;
                  x += c;
                  continue;
                }
                if (f) {
                  yy = y;
                  ex = x + c;
                  sx = x * Psp_scale_x;
                  xx = sx;
                  ex = ex * Psp_scale_x;
                  ey = (yy + 1) * Psp_scale_y;
                  yy = yy * Psp_scale_y;
                  while (yy++ < ey) {
                    pz = pZbuf + xx + yy * Screen_w;
                    do {
                      if (*pz > z) {
                        *pz = z;
                      }
                      pz++;
                    } while (xx++ < ex);
                    xx = sx;
                  }
                }
                x += c;
              }
            }
          }
          if ((ulong)pData & 1) {
            pData++;
          }
        }
      } else {
        Psp_tex.Cw = 0x100;
        Psp_tex.pClut = 0;
        Psp_tex.Ch = 1;
        Psp_tex.Fmt = 1;
        while (--n != -1) {
          p = (PSP_HEAD *)pData;
          Psp_list[n] = p;
          pData += 12;
          if (p->Id & 0x8000) {
            Psp_tex.pClut = (uchar *)1;
            pData = (uchar *)(((ulong)pData + 7) & ~7);
            pData += p->W * p->H;
          } else {
            Psp_list[n] = 0;
            x0 = p->X;
            if ((short)p->X < 0) {
              x0 = 0;
            }
            y0 = p->Y;
            x = x0;
            if (p->Y < 0) {
              y0 = 0;
            }
            y = y0;
            xe = p->W + x0;
            ye = p->H + y;
            for (; y < ye; y++, x = x0) {
              while (x != xe) {
                c = *pData++;
                if (c & 0x80) {
                  c &= 0x7f;
                  x += c;
                  continue;
                }
                x += c;
              }
            }
          }
          if ((ulong)pData & 1) {
            pData++;
          }
        }
        pData = (uchar *)(((ulong)pData + 7) & ~7);
        if (Psp_tex.pClut) {
          Psp_tex.pClut = pData;
        }
      }
    }
  }
}

long Sprite_block_repack(uchar *pSrc, long Size) {
  uchar *p;
  uchar *q;
  uchar *pDst;
  uchar *h;
  ushort *d;
  long n;
  ushort f;
  ushort x;
  ushort y;
  ushort x0;
  ushort y0;
  ushort xe;
  ushort ye;
  ushort w;
  ushort hh;
  ushort Pal;
  ushort t;
  long z;
  long i;
  float k;
  ulong c;

  Pal = 0;
  p = pSrc;
  pDst = (uchar *)(((ulong)p + Size + 7) & ~7);
  q = pDst;
  *(ushort *)q = *(ushort *)p;
  p += 2;
  q += 2;
  *(ushort *)q = *(ushort *)p;
  p += 2;
  q += 2;
  n = *(ushort *)p;
  p += 2;
  *(ushort *)q = n;
  q += 2;
  k = 16352.0f;
  while (1) {
    if (n-- == 0) {
      break;
    }
    h = p;
    p += 8;
    d = (ushort *)q;
    q += 12;
    f = *(ushort *)(h + 4);
    x0 = h[2] | (f & 0xc000) >> 6;
    x = x0;
    y0 = h[3] | (f & 0x2000) >> 5;
    y = y0;
    w = h[6];
    hh = h[7];
    xe = w + x0;
    d[0] = *(ushort *)h;
    t = f & 0x1fff;
    d[1] = x0;
    d[2] = y0;
    d[3] = t;
    d[4] = w;
    d[5] = hh;
    ye = hh + y0;
    if (*(short *)h & 0x8000) {
      z = d[3] << 5;
      Pal = 1;
      if (z < 512.0) {
        z = 512;
      }
      z = -z;
      d[3] = (long)((z * Persp_z_scale + Persp_z_ofs) / -z * k + k);
      q = (uchar *)(((ulong)q + 7) & ~7);
      for (; y < ye; y++, x = x0) {
        for (; x != xe; x++) {
          c = *p++;
          *q++ = c;
        }
      }
    } else {
      for (; y < ye; y++, x = x0) {
        for (; x != xe;) {
          c = *(volatile uchar *)p & 0x7f;
          *q++ = *p++;
          x += c;
        }
      }
    }
    if ((ulong)p & 1) {
      p++;
      q++;
    }
  }
  if (Pal) {
    Pal = 0x100;
    q = (uchar *)(((ulong)q + 7) & ~7);
    for (; Pal; Pal--) {
      *(ushort *)q = *(ushort *)p;
      p += 2;
      q += 2;
    }
  }
  Size = q - pDst;
  q = pDst;
  p = pSrc;
  for (i = Size; i--;) {
    *p++ = *q++;
  }
  return Size;
}

static const char Str_TM_RT_800B9240[] = "TM_RT: Warning: %x vs %x\n";

void Set_room(void) {
  GLOBAL *pG;
  ENEMY_WORK **ppEm;
  ENEMY_WORK *pEm;
  ulong i;
  long k;
  long k2;
  long n3;
  uchar *pBuf;
  long Size;
  ulong Old_id;
  ulong Ret;
  struct RCUT *pCut;
  ROOM_WORK *pR;
  struct VCUT *pV;
  ushort *pList;
  OM_LINK *pOm;
  uchar *pSrc;
  uchar *pDst;
  ulong Sv_tex;
  ulong Sv_handle;
  ushort Last_tim;
  ulong Last_adr;

  pG = &G;
  Dbg_cnt_no = 0;
  Dbg_cnt[0] = 0;
  Dbg_cnt[1] = 0;
  Dbg_cnt[2] = 0;
  Dbg_cnt[3] = 0;
  Dbg_cnt[4] = 0;
  Dbg_cnt[5] = 0;
  TRACE();
  pEm = &pG->Player;
  pG->Rbj_set_flg = 0;
  pEm->pOn_om = 0;
  TRACE();
  pG->Status_flg &= 0xfff00000;
  pEm->Status_flg &= ~0x600;
  Tex_slot_free_range(pRoom_buf, pRoom_buf + ROOM_BUF_SIZE, "room");
  Col_chg_cnt = 0;
  pG->pFree_work = pG->pFree_work_head;
  pG->pRoom = (ROOM_WORK *)pG->pFree_work_head;
  TRACE();
  Dbg_cnt_no++;
  if (pG->System_flg & SYS_DOOR) {
    while (!Snd_door_ready) {
      Task_sleep(1);
    }
  }
  Snd_bgm_set();
  Dbg_cnt_no--;
  TRACE();
  pG->ppEnemy_end = &pG->pEnemy[2];
  ppEm = &pG->pEnemy[1];
  pG->Enemy_num = 0;
  for (i = 33; i != 0; i--) {
    *ppEm++ = (ENEMY_WORK *)&pG->Em_default;
  }
  pG->Em_bin_info[0].Use = 0;
  pG->Em_bin_info[1].Use = 0;
  pG->pObj_work_end = pG->Ob_model;
  for (i = 0; i < 32; i++) {
    pG->Ob_model[i].Be_flg = 0;
  }
  TRACE();
  if (pEm->Id != pG->Change_player) {
    if (pG->Change_player < PL_HUNK) {
      if (pG->Change_player & 1) {
        if (Flg_ck(pG->Zapping_flg, ZAP_CLAIRE_COSTUME)) {
          pG->Change_player = 9;
        }
      } else {
        if (Flg_ck(pG->Zapping_flg, ZAP_LEON_COSTUME1)) {
          pG->Change_player = 8;
        }
        if (Flg_ck(pG->Zapping_flg, ZAP_LEON_COSTUME2)) {
          pG->Change_player = 10;
        }
      }
    }
    Old_id = pEm->Id;
    pEm->Id = pG->Change_player;
    St_chenge_pl(pG->Change_player);
    Player_set(pEm);
    SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
    if (pG->Change_player == PL_ADA || pG->Change_player == PL_SHERRY) {
      pG->Pl_life = pG->Player.Life;
      pG->Pl_poison_down = pG->Player.Poison_down;
      pG->Pl_poison_timer = pG->Player.Poison_timer;
      pG->Player.Poison_down = 0;
      pG->Player.Poison_timer = 0;
      pG->Player.Life = pG->Player.Max_life;
    } else if (Old_id >= PL_HUNK) {
      pG->Player.Life = pG->Pl_life;
      pG->Player.Poison_down = pG->Pl_poison_down;
      pG->Player.Poison_timer = pG->Pl_poison_timer;
    }
    St.Pl_chenge_flg = 1;
    Snd_sys_core_set((uchar)pG->Change_player, 1);
  }
  TRACE();
  Game.Set_room_wait = 0;
  Ret = ((ulong (*)(ulong))Task_sleep)(1);
  if (((uchar)Ret & 0x10000) && ((ushort)Ret & 0x10000)) {
    Task_sleep(2);
  } else {
    *(ushort *)&G.Ctpage = 0xd05;
  }
  TRACE();
  pBuf = pG->pFree_work;
  Memclr(pG->pRoom, 0x19);
  pG->pRoom->pRcut = pG->pRoom->Cut;
  for (i = 0; i < 30; i++) {
  }
  pG->pRoom->pRcut[i].end_flg = 0;
  TRACE();
  Size = File_read(RTBL(Room_rid_tbl), pG->pRoom->Cut, 1, "RID");
  if (Size <= 0) {
    pR = (ROOM_WORK *)pBuf;
    pCut = pG->pRoom->Cut;
    Memclr(pBuf, 0x19);
    pG->pRoom->nCut = 0;
    while (pG->pRoom->nCut < 16) {
      if (pG->pBs_size[pG->Room_no][pG->pRoom->nCut] == 8) {
        break;
      }
      pG->pRoom->nCut++;
    }
    pR->nCut = pG->pRoom->nCut;
    for (i = 0; i < pG->pRoom->nCut; pCut++, i++) {
      pCut->end_flg = 0;
      pCut->ViewR = 0x683c;
      for (n3 = 0; n3 < 3; n3++) {
        pCut->View_p[n3] = 1000;
        pCut->View_r[n3] = 100;
      }
    }
    pCut[-1].end_flg = 1;
    pBuf += pR->nCut * 32 + 100;
  } else {
    pG->pRoom->nCut = ((uchar *)pG->pRoom)[Size + 0x67];
    pBuf += Size + 0x60;
  }
  for (i = 0; pG->pRoom->pRcut[i].end_flg != 1; i++) {
  }
  if (i != pG->pRoom->nCut - 1) {
    return;
  }
  ALIGN8(pBuf);
  TRACE();
  Size = File_read(RTBL(Room_flr_tbl), pBuf, 1, "FLR");
  pG->pRoom->pFloor = (short *)pBuf;
  if (Size >= 0) {
    pBuf += Size;
  }
  ALIGN8(pBuf);
  TRACE();
  Size = File_read(RTBL(Room_sca_tbl), pBuf, 1, "SCA");
  pG->pRoom->pSca = (SCA_DATA *)pBuf;
  if (Size > 0) {
    pBuf += Size;
  } else {
    pBuf += 4;
    *(long *)pBuf = 1;
    pBuf += 12;
  }
  TRACE();
  ALIGN8(pBuf);
  Size = File_read(RTBL(Room_rvd_tbl), pBuf, 1, "RVD");
  pG->pRoom->pVcut = (struct VCUT *)pBuf;
  if (Size <= 0) {
    Size = 0;
    i = 0;
    pV = pG->pRoom->pVcut;
    for (;; i++) {
      ulong j;

      if (i >= pG->pRoom->nCut) {
        break;
      }
      for (j = 0; j < 2; j++) {
        pV->Be_flg = 1;
        pV->nFloor = 0xff;
        pV->Fcut = i;
        pV->Tcut = j;
        pV->Xz[0][0] = -25000;
        pV->Xz[0][1] = -25000;
        pV->Xz[1][0] = -25000;
        pV->Xz[1][1] = -21000;
        pV->Xz[2][0] = -21000;
        pV->Xz[2][1] = -21000;
        pV->Xz[3][0] = -21000;
        pV->Xz[3][1] = -25000;
        pV++;
        Size += 20;
      }
    }
    *(long *)pV = -1;
    Size += 4;
  }
  pBuf += Size;
  pG->pRoom->pLight = (struct LIGHT_CUT_DATA *)pBuf;
  TRACE();
  Size = File_read(RTBL(Room_lit_tbl), pBuf, 1, "LIT");
  if (Size <= 0) {
    pG->pRoom->pLight = (struct LIGHT_CUT_DATA *)pBuf;
    for (i = 0;; i++) {
      ulong m;

      if (i >= pG->pRoom->nCut) {
        break;
      }
      pG->pRoom->pLight[i].Mag = 1;
      for (m = 0; m < 3; m++) {
        pG->pRoom->pLight[i].Mode[m] = 1;
        pG->pRoom->pLight[i].Col[m][0] = 0x80;
        pG->pRoom->pLight[i].Col[m][1] = 0x80;
        pG->pRoom->pLight[i].Col[m][2] = 0x80;
        pG->pRoom->pLight[i].Pos[m][0] = 1500;
        pG->pRoom->pLight[i].Pos[m][1] = 1500;
        pG->pRoom->pLight[i].Pos[m][2] = 1500;
        pG->pRoom->pLight[i].Ambient[m] = 0x3f;
        pG->pRoom->pLight[i].L[m] = 2000;
      }
      pBuf += 0x28;
    }
  } else {
    pBuf += Size;
  }
  ALIGN8(pBuf);
  pG->pRoom->pScdx = (short *)pBuf;
  TRACE();
  Size = File_read(RTBL(Room_scdx_tbl), pBuf, 1, "SCD (X)");
  if (Size > 0) {
    pBuf += Size;
  } else {
    ((ulong *)pBuf)[0] = 0x60004;
    ((ulong *)pBuf)[1] = 0x10001;
    pBuf += 8;
  }
  ALIGN8(pBuf);
  TRACE();
  pG->pRoom->pScd = (uchar *)pBuf;
  Size = File_read(!(G.Status_flg & STAT_CLAIRE) ? RTBL(Room_scd_a_tbl) : RTBL(Room_scd_b_tbl), pBuf, 1, "SCD");
  if (Size > 0) {
    pBuf += Size;
  } else {
    ((ulong *)pBuf)[0] = 0x60004;
    ((ulong *)pBuf)[1] = 0x10001;
    pBuf += 8;
  }
  ALIGN8(pBuf);
  TRACE();
  for (i = 0;; i++) {
    ushort *pIds;

    if (i >= pG->pRoom->nCut) {
      break;
    }
    pIds = Room_pr2_tbl[pG->Stage_no][pG->Room_no];
    if (pIds[i] != FILE_NONE) {
      Size = File_read(pIds[i], pBuf, 0x80000000, "PR2");
      pG->pRoom->pRcut[i].pSp = (ulong *)pBuf;
      Size = Sprite_block_repack(pBuf, Size);
      pBuf = (uchar *)((ulong)(pBuf + (Size + 7)) & ~7);
    } else {
      pG->pRoom->pRcut[i].pSp = (ulong *)-1;
    }
  }
  TRACE();
  Size = File_read(RTBL(Room_blk_tbl), pBuf, 1, "BLK");
  TRACE();
  pG->pRoom->pBlock = (short *)pBuf;
  if (Size > 0) {
    pBuf += Size;
  }
  ALIGN8(pBuf);
  if (RTBL(Room_esp_tbl)) {
    pG->pRoom->pEsp_hed = (ulong *)RTBL(Room_esp_tbl);
  } else {
    *(long *)pBuf = -1;
    pG->pRoom->pEsp_hed = (ulong *)pBuf;
    pBuf += 8;
  }
  ALIGN8(pBuf);
  TRACE();
  for (i = 0;; i++) {
    ulong Half;
    ulong Clut;

    if (i >= 8) {
      break;
    }
    if (Esp_e64_file[i] != FILE_NONE) {
      Size = File_read(Esp_e64_file[i], pBuf, 0x80000000, "E64");
      Esp_tex[i] = *(ESP_TEX *)pBuf;
      Half = (ulong)(Esp_tex[i].W * Esp_tex[i].H) >> 1;
      Clut = Esp_tex[i].Cw * Esp_tex[i].Ch * 2;
      pDst = (uchar *)(((ulong)pBuf + 0x1b) & ~7);
      Esp_tex[i].pImg = pDst;
      pSrc = pBuf + 0x14;
      if (pSrc != pDst) {
        k = Half + Clut;
        while (k--) {
          pDst[k] = pSrc[k];
        }
      }
      pSrc = Esp_tex[i].pImg;
      pSrc += Half;
      pDst = (uchar *)(((ulong)pSrc + 7) & ~7);
      Esp_tex[i].pClut = pDst;
      memcpy16_rev(pDst, pSrc, Esp_tex[i].Cw * 2, Clut, i);
      pBuf = Esp_tex[i].pClut + Clut;
    }
    ALIGN8(pBuf);
  }
  TRACE();
  if (RTBL(Room_esp_tbl)) {
    for (k2 = 0;; k2++) {
      ESP_TEX *pE;

      if (k2 >= 8) {
        break;
      }
      i = RTBL(Room_esp_tbl)[k2];
      if (i == 0xff) {
        break;
      }
      Size = File_read(Esp_e64_file[i], pBuf, 0x80000000, "E64");
      if (Size >= 0) {
        uchar *pS2;
        long Clut2;
        ulong Half2;

        pS2 = pBuf + 0x14;
        Esp_tex[i] = *(ESP_TEX *)pBuf;
        Half2 = (ulong)(Esp_tex[i].W * Esp_tex[i].H) >> 1;
        Clut2 = Esp_tex[i].Cw * Esp_tex[i].Ch * 2;
        pDst = (uchar *)(((ulong)pBuf + 0x1b) & ~7);
        Esp_tex[i].pImg = pDst;
        if (pS2 != pDst) {
          k = Half2 + Clut2;
          while (k--) {
            pDst[k] = pS2[k];
          }
        }
        pE = &Esp_tex[i];
        pSrc = pE->pImg;
        pSrc += Half2;
        pDst = (uchar *)(((ulong)pSrc + 7) & ~7);
        pE->pClut = pDst;
        memcpy16_rev(pDst, pSrc, pE->Cw * 2, Clut2, i);
        pBuf = pE->pClut + Clut2;
      }
      ALIGN8(pBuf);
    }
  }
  TRACE();
  if (RTBL(Room_msg_tbl) != FILE_NONE) {
    Size = File_read(RTBL(Room_msg_tbl), pBuf, 1, "MSG");
    pG->pRoom->pMessage = pBuf;
  }
  TRACE();
  if (Size >= 0) {
    pBuf += Size;
  }
  pList = Room_om_tbl[(G.Status_flg & STAT_CLAIRE) != 0][pG->Stage_no][pG->Room_no];
  pG->pRoom->nOmodel = ((uchar *)pList)[1];
  TRACE();
  if (pG->pRoom->nOmodel) {
    ushort Nid = FILE_NONE;

    pList++;
    pOm = (OM_LINK *)pBuf;
    Sv_tex = 0;
    Sv_handle = 0;
    Last_tim = FILE_NONE;
    Last_adr = 0;
    pG->pRoom->pOmodel = (struct MODEL_LINK_INFO *)pBuf;
    pBuf += pG->pRoom->nOmodel * sizeof(OM_LINK);
    for (i = 0;; pOm++, i++) {
      ushort Tim_id;
      ushort Tmd_id;

      if (i >= pG->pRoom->nOmodel) {
        break;
      }
      Tim_id = *pList++;
      Tmd_id = *pList++;
      if (Tim_id > FILE_ID_MAX) {
        pOm->Gw.pTmd = 0;
      } else if (Tim_id == Last_tim) {
        pOm->Gw.pTmd = Last_adr;
      } else {
        pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
        pOm->Gw.pTmd = (ulong)pBuf;
        Size = File_read(Tim_id, pBuf, 1, "OMD");
        if (Size > 0) {
          Last_tim = Tim_id;
          Mapping_tim((ulong *)pOm->Gw.pTmd);
          if (Tmd_id >> 16) {
            Mapping_tmd(&pOm->Gw, 0);
          }
          pBuf += Size;
          Last_adr = pOm->Gw.pTmd;
        } else {
          pOm->Gw.pTmd = 0;
        }
      }
      if (Tmd_id <= FILE_ID_MAX) {
        if (Tmd_id == Nid) {
          pOm->Gw.pTex = Sv_tex;
          pOm->Gw.pHandle = Sv_handle;
        } else {
          if (pOm->Gw.pTmd) {
            Mapping_tmd(&pOm->Gw, Tmd_id);
          }
          pBuf = PresetObjectGT3_neo(pBuf, (void ***)&pOm->Gw.pTex, (long **)&pOm->Gw.pHandle, Tmd_id, &pOm->Gw);
          Sv_tex = pOm->Gw.pTex;
          Sv_handle = pOm->Gw.pHandle;
        }
      } else {
        pOm->Gw.pTex = 0;
        pOm->Gw.pHandle = 0;
      }
      pOm->Tim_adr = 0;
      pOm->Gw.Poly_rgba = -1;
    }
  } else {
    pG->pRoom->pOmodel = 0;
  }
  TRACE();
  {
    uchar n;
    ulong Sv_tex2;
    ulong Sv_handle2;
    ushort Last_tim2;
    ulong Last_adr2;

    pList = Om_common_list;
    n = ((uchar *)pList)[1];
    pList++;
    if (n) {
      ushort Nid = FILE_NONE;

      pOm_common = (OM_LINK *)pBuf;
      pOm = pOm_common;
      pBuf += n * sizeof(OM_LINK);
      Sv_tex2 = 0;
      Sv_handle2 = 0;
      Last_tim2 = FILE_NONE;
      Last_adr2 = 0;
      for (i = 0;; pOm++, i++) {
        ushort Tim_id2;
        ushort Tmd_id2;

        if (i >= n) {
          break;
        }
        Tim_id2 = *pList++;
        Tmd_id2 = *pList++;
        pOm->Gw.Poly_rgba = -1;
        if (Tim_id2 > FILE_ID_MAX) {
          pOm->Gw.pTmd = 0;
        } else if (Tim_id2 == Last_tim2) {
          pOm->Gw.pTmd = Last_adr2;
        } else {
          pBuf = (uchar *)(((ulong)pBuf + 7) & ~7);
          pOm->Gw.pTmd = (ulong)pBuf;
          Size = File_read(Tim_id2, pBuf, 1, "OMD");
          if (Size > 0) {
            Last_tim2 = Tim_id2;
            Mapping_tim((ulong *)pOm->Gw.pTmd);
            if (Tmd_id2 >> 16) {
              Mapping_tmd(&pOm->Gw, 0);
            }
            pBuf += Size;
            Last_adr2 = pOm->Gw.pTmd;
          } else {
            pOm->Gw.pTmd = 0;
          }
        }
        if (Tmd_id2 <= FILE_ID_MAX) {
          if (Tmd_id2 == Nid) {
            pOm->Gw.pTex = Sv_tex2;
            pOm->Gw.pHandle = Sv_handle2;
          } else {
            if (pOm->Gw.pTmd) {
              Mapping_tmd(&pOm->Gw, Tmd_id2);
            }
            pBuf = PresetObjectGT3_neo(pBuf, (void ***)&pOm->Gw.pTex, (long **)&pOm->Gw.pHandle, Tmd_id2, &pOm->Gw);
            Sv_tex2 = pOm->Gw.pTex;
            Sv_handle2 = pOm->Gw.pHandle;
          }
        } else {
          pOm->Gw.pTex = 0;
          pOm->Gw.pHandle = 0;
        }
        pOm->Tim_adr = 0;
      }
    } else {
      pOm_common = 0;
    }
  }
  TRACE();
  ALIGN8(pBuf);
  pG->pRoom->pEdt0 = (ulong *)pBuf;
  Size = File_read(RTBL(Room_edt_tbl), pBuf, 1, "EDT");
  pBuf += Size;
  pG->pFree_work = pBuf;
  TRACE();
  Rbj_load();
  TRACE();
  if (!(G.System_flg & SYS_DOOR)) {
    Cut_change(pG->Cut_no);
  }
  TRACE();
  Esp_init_R();
  TRACE();
  pG->pRoom->Reverb_lv = Room_reverb_tbl[pG->Stage_no][pG->Room_no];
  Snd_sys_room_set();
  TRACE();
  Sce_model_init();
  TRACE();
  TRACE();
  Snd_bgm_play_ck();
  TRACE();
  if (pG->pRoom->pVb0) {
    pG->pFree_work = (uchar *)pG->pRoom->pVb0;
  }
  TRACE();
  pG->pEm = (ENEMY_WORK *)&pG->Player;
  SET_ROUTINE(&pG->Player, RT_INIT, 0, 0, 0);
  Player_move((ENEMY_WORK *)&pG->Player);
  TRACE();
  Sce_scheduler_set();
  TRACE();
  Snd_sys_enem_set();
  TRACE();
  Rbj_set();
  TRACE();
  Em_set();
  TRACE();
  Em_init_move();
  TRACE();
  while (Game.Set_room_wait) {
    Task_sleep(1);
  }
  TRACE();
  St_room_set();
  TRACE();
  if (G.Option_flg & OPT_RANDOM_MASK) {
    Item_rnd_set();
  }
  TRACE();
  Free_work_left = (pRoom_buf + ROOM_BUF_SIZE) - pG->pFree_work;
  if (Free_work_left > 0) {
    if (Free_work_left < Free_work_min) {
      Free_work_min = Free_work_left;
    }
  } else {
    Free_work_min = Free_work_left;
  }
}

extern uchar Room_esp_100[];
extern uchar Room_esp_101[];
extern uchar Room_esp_102[];
extern uchar Room_esp_103[];
extern uchar Room_esp_104[];
extern uchar Room_esp_105[];
extern uchar Room_esp_106[];
extern uchar Room_esp_107[];
extern uchar Room_esp_108[];
extern uchar Room_esp_109[];
extern uchar Room_esp_10A[];
extern uchar Room_esp_10B[];
extern uchar Room_esp_10F[];
extern uchar Room_esp_110[];
extern uchar Room_esp_111[];
extern uchar Room_esp_112[];
extern uchar Room_esp_113[];
extern uchar Room_esp_114[];
extern uchar Room_esp_115[];
extern uchar Room_esp_116[];
extern uchar Room_esp_117[];
extern uchar Room_esp_118[];
extern uchar Room_esp_119[];
extern uchar Room_esp_11A[];
extern uchar Room_esp_11B[];
extern uchar Room_esp_11C[];
extern uchar Room_esp_200[];
extern uchar Room_esp_201[];
extern uchar Room_esp_202[];
extern uchar Room_esp_204[];
extern uchar Room_esp_205[];
extern uchar Room_esp_206[];
extern uchar Room_esp_207[];
extern uchar Room_esp_208[];
extern uchar Room_esp_209[];
extern uchar Room_esp_20A[];
extern uchar Room_esp_20B[];
extern uchar Room_esp_20C[];
extern uchar Room_esp_20D[];
extern uchar Room_esp_20E[];
extern uchar Room_esp_20F[];
extern uchar Room_esp_210[];
extern uchar Room_esp_211[];
extern uchar Room_esp_212[];
extern uchar Room_esp_213[];
extern uchar Room_esp_215[];
extern uchar Room_esp_216[];
extern uchar Room_esp_219[];
extern uchar Room_esp_21A[];
extern uchar Room_esp_302[];
extern uchar Room_esp_303[];
extern uchar Room_esp_304[];
extern uchar Room_esp_305[];
extern uchar Room_esp_306[];
extern uchar Room_esp_309[];
extern uchar Room_esp_30A[];
extern uchar Room_esp_30B[];
extern uchar Room_esp_400[];
extern uchar Room_esp_401[];
extern uchar Room_esp_402[];
extern uchar Room_esp_403[];
extern uchar Room_esp_404[];
extern uchar Room_esp_405[];
extern uchar Room_esp_407[];
extern uchar Room_esp_408[];
extern uchar Room_esp_409[];
extern uchar Room_esp_40A[];
extern uchar Room_esp_40C[];
extern uchar Room_esp_40D[];
extern uchar Room_esp_40E[];
extern uchar Room_esp_410[];
extern uchar Room_esp_500[];
extern uchar Room_esp_501[];
extern uchar Room_esp_502[];
extern uchar Room_esp_503[];
extern uchar Room_esp_504[];
extern uchar Room_esp_505[];
extern uchar Room_esp_507[];
extern uchar Room_esp_508[];
extern uchar Room_esp_601[];
extern uchar Room_esp_602[];
extern uchar Room_esp_603[];
extern uchar Room_esp_604[];
extern uchar Room_esp_605[];
extern uchar Room_esp_606[];
extern uchar Room_esp_609[];
extern uchar Room_esp_60A[];
extern uchar Room_esp_60B[];
extern uchar Room_esp_60C[];
extern uchar Room_esp_60D[];
extern uchar Room_esp_60E[];
extern uchar Room_esp_60F[];
extern uchar Room_esp_610[];
extern uchar Room_esp_611[];
extern uchar Room_esp_612[];
extern uchar Room_esp_613[];
extern uchar Room_esp_614[];
extern uchar Room_esp_615[];
extern uchar Room_esp_616[];
extern uchar Room_esp_617[];
extern uchar Room_esp_700[];
extern uchar Room_esp_701[];
extern uchar Room_esp_702[];
extern uchar Room_esp_703[];
extern uchar Room_esp_704[];
extern uchar *Room_esp_st1[];
extern uchar *Room_esp_st2[];
extern uchar *Room_esp_st3[];
extern uchar *Room_esp_st4[];
extern uchar *Room_esp_st5[];
extern uchar *Room_esp_st6[];
extern uchar *Room_esp_st7[];
extern ushort Room_pr2_100[];
extern ushort Room_pr2_101[];
extern ushort Room_pr2_102[];
extern ushort Room_pr2_103[];
extern ushort Room_pr2_104[];
extern ushort Room_pr2_105[];
extern ushort Room_pr2_106[];
extern ushort Room_pr2_107[];
extern ushort Room_pr2_108[];
extern ushort Room_pr2_109[];
extern ushort Room_pr2_10A[];
extern ushort Room_pr2_10B[];
extern ushort Room_pr2_10C[];
extern ushort Room_pr2_10D[];
extern ushort Room_pr2_10E[];
extern ushort Room_pr2_10F[];
extern ushort Room_pr2_110[];
extern ushort Room_pr2_111[];
extern ushort Room_pr2_112[];
extern ushort Room_pr2_113[];
extern ushort Room_pr2_114[];
extern ushort Room_pr2_115[];
extern ushort Room_pr2_116[];
extern ushort Room_pr2_117[];
extern ushort Room_pr2_118[];
extern ushort Room_pr2_119[];
extern ushort Room_pr2_11A[];
extern ushort Room_pr2_11B[];
extern ushort Room_pr2_11C[];
extern ushort Room_pr2_11D[];
extern ushort Room_pr2_200[];
extern ushort Room_pr2_201[];
extern ushort Room_pr2_202[];
extern ushort Room_pr2_203[];
extern ushort Room_pr2_204[];
extern ushort Room_pr2_205[];
extern ushort Room_pr2_206[];
extern ushort Room_pr2_207[];
extern ushort Room_pr2_208[];
extern ushort Room_pr2_209[];
extern ushort Room_pr2_20A[];
extern ushort Room_pr2_20B[];
extern ushort Room_pr2_20C[];
extern ushort Room_pr2_20D[];
extern ushort Room_pr2_20E[];
extern ushort Room_pr2_20F[];
extern ushort Room_pr2_210[];
extern ushort Room_pr2_211[];
extern ushort Room_pr2_212[];
extern ushort Room_pr2_213[];
extern ushort Room_pr2_214[];
extern ushort Room_pr2_215[];
extern ushort Room_pr2_216[];
extern ushort Room_pr2_219[];
extern ushort Room_pr2_21A[];
extern ushort Room_pr2_21B[];
extern ushort Room_pr2_300[];
extern ushort Room_pr2_301[];
extern ushort Room_pr2_302[];
extern ushort Room_pr2_303[];
extern ushort Room_pr2_304[];
extern ushort Room_pr2_305[];
extern ushort Room_pr2_306[];
extern ushort Room_pr2_307[];
extern ushort Room_pr2_308[];
extern ushort Room_pr2_309[];
extern ushort Room_pr2_30A[];
extern ushort Room_pr2_30B[];
extern ushort Room_pr2_30C[];
extern ushort Room_pr2_30D[];
extern ushort Room_pr2_400[];
extern ushort Room_pr2_401[];
extern ushort Room_pr2_402[];
extern ushort Room_pr2_403[];
extern ushort Room_pr2_404[];
extern ushort Room_pr2_405[];
extern ushort Room_pr2_407[];
extern ushort Room_pr2_408[];
extern ushort Room_pr2_409[];
extern ushort Room_pr2_40A[];
extern ushort Room_pr2_40B[];
extern ushort Room_pr2_40C[];
extern ushort Room_pr2_40D[];
extern ushort Room_pr2_40E[];
extern ushort Room_pr2_40F[];
extern ushort Room_pr2_410[];
extern ushort Room_pr2_500[];
extern ushort Room_pr2_501[];
extern ushort Room_pr2_502[];
extern ushort Room_pr2_503[];
extern ushort Room_pr2_504[];
extern ushort Room_pr2_505[];
extern ushort Room_pr2_506[];
extern ushort Room_pr2_507[];
extern ushort Room_pr2_508[];
extern ushort Room_pr2_509[];
extern ushort Room_pr2_600[];
extern ushort Room_pr2_601[];
extern ushort Room_pr2_602[];
extern ushort Room_pr2_603[];
extern ushort Room_pr2_604[];
extern ushort Room_pr2_605[];
extern ushort Room_pr2_606[];
extern ushort Room_pr2_607[];
extern ushort Room_pr2_608[];
extern ushort Room_pr2_609[];
extern ushort Room_pr2_60A[];
extern ushort Room_pr2_60B[];
extern ushort Room_pr2_60C[];
extern ushort Room_pr2_60D[];
extern ushort Room_pr2_60E[];
extern ushort Room_pr2_60F[];
extern ushort Room_pr2_610[];
extern ushort Room_pr2_611[];
extern ushort Room_pr2_612[];
extern ushort Room_pr2_613[];
extern ushort Room_pr2_614[];
extern ushort Room_pr2_615[];
extern ushort Room_pr2_616[];
extern ushort Room_pr2_617[];
extern ushort Room_pr2_700[];
extern ushort Room_pr2_701[];
extern ushort Room_pr2_702[];
extern ushort Room_pr2_703[];
extern ushort Room_pr2_704[];
extern ushort *Room_pr2_st1[];
extern ushort *Room_pr2_st2[];
extern ushort *Room_pr2_st3[];
extern ushort *Room_pr2_st4[];
extern ushort *Room_pr2_st5[];
extern ushort *Room_pr2_st6[];
extern ushort *Room_pr2_st7[];
extern ushort Room_edt_st1[];
extern ushort Room_edt_st2[];
extern ushort Room_edt_st3[];
extern ushort Room_edt_st4[];
extern ushort Room_edt_st5[];
extern ushort Room_edt_st6[];
extern ushort Room_edt_st7[];
extern ushort Room_edt_st8[];
extern uchar Room_reverb_st1[];
extern uchar Room_reverb_st2[];
extern uchar Room_reverb_st3[];
extern uchar Room_reverb_st4[];
extern uchar Room_reverb_st5[];
extern uchar Room_reverb_st6[];
extern uchar Room_reverb_st7[];
ulong Wep_parts_num = 0;
ulong D_80111164[3] = {
  0x00000000, 0x00000000, 0x00000000
};
PSP_FT4 Psp_poly = {255, 255, 255, 0, 79, 42, 0, 0, 0, 238, 42, 159, 0, 0, 79, 133, 0, 91, 0xFFFF, 238, 133, 159, 91, 0,
                    &Psp_tex};
ulong D_80111198 = 0;
float Zbuf_depth_scale = 32.0f;
ulong D_801111A0[12] = {
  0x00000000, 0xF8017801, 0x3801FFC1, 0x7BC139C1,
  0x003F001F, 0x000FF83F, 0xF81FF80F, 0x07C103C1,
  0x01C1780F, 0x00000000, 0x00000000, 0x00000000
};
uchar Esp_core_list[12] = {
  3, 5, 0, 1, 2, 6, 7, 4, 48, 0, 0, 0
};
uchar Room_esp_100[8] = {
  13, 9, 14, 8, 10, 255, 0, 0
};
uchar Room_esp_101[12] = {
  9, 8, 17, 18, 19, 20, 10, 24, 11, 0, 0, 0
};
uchar Room_esp_102[8] = {
  13, 9, 14, 8, 10, 255, 0, 0
};
uchar Room_esp_103[4] = {
  8, 9, 10, 255
};
uchar Room_esp_104[8] = {
  13, 9, 14, 8, 10, 255, 0, 0
};
uchar Room_esp_105[4] = {
  8, 9, 10, 255
};
uchar Room_esp_106[4] = {
  8, 9, 10, 255
};
uchar Room_esp_107[4] = {
  8, 9, 10, 255
};
uchar Room_esp_108[8] = {
  26, 13, 14, 35, 36, 255, 0, 0
};
uchar Room_esp_109[12] = {
  41, 16, 17, 18, 19, 20, 12, 25, 12, 0, 0, 0
};
uchar Room_esp_10A[8] = {
  13, 9, 14, 8, 10, 25, 11, 255
};
uchar Room_esp_10B[8] = {
  16, 17, 18, 19, 20, 11, 255, 0
};
uchar Room_esp_10F[4] = {
  8, 9, 10, 255
};
uchar Room_esp_110[8] = {
  8, 9, 10, 11, 29, 255, 0, 0
};
uchar Room_esp_111[4] = {
  25, 255, 0, 0
};
uchar Room_esp_112[8] = {
  22, 25, 24, 9, 11, 255, 0, 0
};
uchar Room_esp_113[8] = {
  21, 8, 9, 10, 11, 255, 0, 0
};
uchar Room_esp_114[4] = {
  8, 9, 10, 255
};
uchar Room_esp_115[4] = {
  22, 24, 255, 0
};
uchar Room_esp_116[4] = {
  9, 11, 255, 0
};
uchar Room_esp_117[4] = {
  11, 255, 0, 0
};
uchar Room_esp_118[4] = {
  8, 9, 10, 255
};
uchar Room_esp_119[4] = {
  8, 9, 10, 255
};
uchar Room_esp_11A[4] = {
  8, 9, 10, 255
};
uchar Room_esp_11B[8] = {
  13, 9, 14, 8, 10, 255, 0, 0
};
uchar Room_esp_11C[4] = {
  39, 255, 0, 0
};
uchar Room_esp_200[4] = {
  21, 255, 0, 0
};
uchar Room_esp_201[8] = {
  8, 9, 10, 11, 29, 255, 0, 0
};
uchar Room_esp_202[4] = {
  8, 9, 10, 255
};
uchar Room_esp_204[8] = {
  11, 25, 24, 8, 9, 10, 22, 255
};
uchar Room_esp_205[8] = {
  21, 8, 9, 10, 29, 255, 0, 0
};
uchar Room_esp_206[4] = {
  23, 255, 0, 0
};
uchar Room_esp_207[8] = {
  21, 8, 9, 10, 29, 255, 0, 0
};
uchar Room_esp_208[4] = {
  9, 11, 255, 0
};
uchar Room_esp_209[4] = {
  8, 9, 10, 255
};
uchar Room_esp_20A[4] = {
  8, 9, 10, 255
};
uchar Room_esp_20B[4] = {
  8, 9, 10, 255
};
uchar Room_esp_20C[8] = {
  47, 25, 10, 8, 9, 255, 0, 0
};
uchar Room_esp_20D[8] = {
  42, 11, 30, 25, 255, 0, 0, 0
};
uchar Room_esp_20E[8] = {
  16, 17, 18, 19, 20, 11, 255, 0
};
uchar Room_esp_20F[8] = {
  8, 9, 10, 11, 22, 255, 0, 0
};
uchar Room_esp_210[8] = {
  8, 9, 10, 11, 255, 0, 0, 0
};
uchar Room_esp_211[8] = {
  8, 9, 10, 11, 22, 12, 255, 0
};
uchar Room_esp_212[4] = {
  9, 11, 34, 255
};
uchar Room_esp_213[4] = {
  22, 255, 0, 0
};
uchar Room_esp_215[8] = {
  8, 9, 10, 11, 255, 0, 0, 0
};
uchar Room_esp_216[4] = {
  24, 9, 11, 255
};
uchar Room_esp_219[8] = {
  8, 9, 10, 11, 255, 0, 0, 0
};
uchar Room_esp_21A[4] = {
  9, 11, 255, 0
};
uchar Room_esp_302[8] = {
  26, 28, 9, 10, 29, 255, 0, 0
};
uchar Room_esp_303[8] = {
  31, 22, 8, 9, 10, 255, 0, 0
};
uchar Room_esp_304[4] = {
  26, 28, 25, 255
};
uchar Room_esp_305[8] = {
  26, 28, 8, 9, 10, 11, 255, 0
};
uchar Room_esp_306[4] = {
  22, 255, 0, 0
};
uchar Room_esp_309[4] = {
  31, 255, 0, 0
};
uchar Room_esp_30A[4] = {
  26, 28, 25, 255
};
uchar Room_esp_30B[4] = {
  8, 9, 10, 255
};
uchar Room_esp_400[8] = {
  26, 28, 8, 9, 10, 34, 255, 0
};
uchar Room_esp_401[8] = {
  22, 24, 8, 9, 10, 255, 0, 0
};
uchar Room_esp_402[8] = {
  26, 28, 8, 9, 10, 34, 255, 0
};
uchar Room_esp_403[8] = {
  22, 30, 8, 9, 10, 255, 0, 0
};
uchar Room_esp_404[4] = {
  24, 255, 0, 0
};
uchar Room_esp_405[8] = {
  29, 9, 26, 28, 8, 10, 255, 0
};
uchar Room_esp_407[8] = {
  40, 29, 9, 26, 22, 8, 10, 255
};
uchar Room_esp_408[4] = {
  26, 28, 22, 255
};
uchar Room_esp_409[8] = {
  26, 28, 22, 24, 255, 0, 0, 0
};
uchar Room_esp_40A[8] = {
  22, 25, 8, 9, 38, 26, 24, 255
};
uchar Room_esp_40C[4] = {
  22, 26, 28, 255
};
uchar Room_esp_40D[4] = {
  25, 255, 0, 0
};
uchar Room_esp_40E[4] = {
  21, 22, 255, 0
};
uchar Room_esp_410[8] = {
  26, 28, 8, 9, 10, 25, 255, 0
};
uchar Room_esp_500[4] = {
  22, 25, 24, 255
};
uchar Room_esp_501[4] = {
  39, 255, 0, 0
};
uchar Room_esp_502[4] = {
  8, 9, 10, 255
};
uchar Room_esp_503[4] = {
  21, 22, 255, 0
};
uchar Room_esp_504[4] = {
  22, 255, 0, 0
};
uchar Room_esp_505[4] = {
  22, 25, 255, 0
};
uchar Room_esp_507[4] = {
  21, 22, 255, 0
};
uchar Room_esp_508[4] = {
  8, 9, 10, 255
};
uchar Room_esp_601[8] = {
  21, 22, 44, 45, 255, 0, 0, 0
};
uchar Room_esp_602[4] = {
  24, 25, 255, 0
};
uchar Room_esp_603[4] = {
  15, 22, 255, 0
};
uchar Room_esp_604[8] = {
  24, 15, 26, 25, 255, 0, 0, 0
};
uchar Room_esp_605[4] = {
  22, 15, 11, 255
};
uchar Room_esp_606[4] = {
  8, 9, 10, 255
};
uchar Room_esp_609[4] = {
  11, 255, 0, 0
};
uchar Room_esp_60A[8] = {
  13, 14, 8, 9, 10, 21, 22, 255
};
uchar Room_esp_60B[8] = {
  29, 22, 8, 9, 10, 255, 0, 0
};
uchar Room_esp_60C[4] = {
  29, 22, 25, 255
};
uchar Room_esp_60D[4] = {
  22, 255, 0, 0
};
uchar Room_esp_60E[4] = {
  29, 255, 0, 0
};
uchar Room_esp_60F[4] = {
  8, 9, 10, 255
};
uchar Room_esp_610[8] = {
  29, 8, 9, 10, 22, 21, 255, 0
};
uchar Room_esp_611[4] = {
  29, 22, 255, 0
};
uchar Room_esp_612[4] = {
  22, 48, 255, 0
};
uchar Room_esp_613[8] = {
  21, 32, 33, 43, 255, 0, 0, 0
};
uchar Room_esp_614[4] = {
  32, 33, 43, 255
};
uchar Room_esp_615[8] = {
  22, 8, 9, 10, 255, 0, 0, 0
};
uchar Room_esp_616[8] = {
  23, 22, 21, 11, 8, 9, 10, 255
};
uchar Room_esp_617[4] = {
  22, 25, 255, 0
};
uchar Room_esp_700[8] = {
  22, 8, 9, 10, 255, 0, 0, 0
};
uchar Room_esp_701[4] = {
  22, 255, 0, 0
};
uchar Room_esp_702[8] = {
  22, 39, 21, 26, 255, 0, 0, 0
};
uchar Room_esp_703[4] = {
  22, 255, 0, 0
};
uchar Room_esp_704[4] = {
  25, 255, 0, 0
};
uchar *Room_esp_st1[30] = {
  Room_esp_100, Room_esp_101, Room_esp_102, Room_esp_103, Room_esp_104, Room_esp_105, Room_esp_106, Room_esp_107,
  Room_esp_108, Room_esp_109, Room_esp_10A, Room_esp_10B, 0, 0, 0, Room_esp_10F, Room_esp_110, Room_esp_111,
  Room_esp_112, Room_esp_113, Room_esp_114, Room_esp_115, Room_esp_116, Room_esp_117, Room_esp_118, Room_esp_119,
  Room_esp_11A, Room_esp_11B, Room_esp_11C, 0
};
uchar *Room_esp_st2[28] = {
  Room_esp_200, Room_esp_201, Room_esp_202, 0, Room_esp_204, Room_esp_205, Room_esp_206, Room_esp_207, Room_esp_208,
  Room_esp_209, Room_esp_20A, Room_esp_20B, Room_esp_20C, Room_esp_20D, Room_esp_20E, Room_esp_20F, Room_esp_210,
  Room_esp_211, Room_esp_212, Room_esp_213, 0, Room_esp_215, Room_esp_216, 0, 0, Room_esp_219, Room_esp_21A, 0
};
uchar *Room_esp_st3[16] = {
  0, 0, Room_esp_302, Room_esp_303, Room_esp_304, Room_esp_305, Room_esp_306, 0, 0, Room_esp_309, Room_esp_30A,
  Room_esp_30B, 0, 0, 0, 0
};
uchar *Room_esp_st4[20] = {
  Room_esp_400, Room_esp_401, Room_esp_402, Room_esp_403, Room_esp_404, Room_esp_405, 0, Room_esp_407, Room_esp_408,
  Room_esp_409, Room_esp_40A, 0, Room_esp_40C, Room_esp_40D, Room_esp_40E, 0, Room_esp_410, 0, 0, 0
};
uchar *Room_esp_st5[12] = {
  Room_esp_500, Room_esp_501, Room_esp_502, Room_esp_503, Room_esp_504, Room_esp_505, 0, Room_esp_507, Room_esp_508,
  0, 0, 0
};
uchar *Room_esp_st6[24] = {
  0, Room_esp_601, Room_esp_602, Room_esp_603, Room_esp_604, Room_esp_605, Room_esp_606, 0, 0, Room_esp_609,
  Room_esp_60A, Room_esp_60B, Room_esp_60C, Room_esp_60D, Room_esp_60E, Room_esp_60F, Room_esp_610, Room_esp_611,
  Room_esp_612, Room_esp_613, Room_esp_614, Room_esp_615, Room_esp_616, Room_esp_617
};
uchar *Room_esp_st7[8] = {
  Room_esp_700, Room_esp_701, Room_esp_702, Room_esp_703, Room_esp_704, 0, 0, 0
};
uchar **Room_esp_tbl[7] = {
  (void *)&Room_esp_st1, (void *)&Room_esp_st2, (void *)&Room_esp_st3, (void *)&Room_esp_st4, (void *)&Room_esp_st5,
  (void *)&Room_esp_st6, (void *)&Room_esp_st7
};
ushort Room_pr2_100[10] = {
  0x1B40, 0x1B41, 0x1B42, 0x1B43, 0x1B44, 0x1B45, 0x1B46, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_101[14] = {
  0x1B47, 0x1B48, 0x1B49, 0x1B4A, 0x1B4B, 0xFFFF, 0xFFFF, 0x1B4C, 0x1B4D, 0xFFFF,
  0xFFFF, 0x1B4E, 0xFFFF, 0x0000
};
ushort Room_pr2_102[8] = {
  0x1B4F, 0x1B50, 0x1B51, 0x1B52, 0x1B53, 0xFFFF, 0x1B54, 0x1B55
};
ushort Room_pr2_103[16] = {
  0x1B56, 0x1B57, 0x1B58, 0x1B59, 0x1B5A, 0xFFFF, 0x1B5B, 0x1B5C, 0x1B5D, 0x1B5E,
  0x1B5F, 0x1B60, 0x1B61, 0x1B62, 0x1B63, 0x1B64
};
ushort Room_pr2_104[8] = {
  0x1B65, 0x1B66, 0x1B67, 0x1B68, 0x1B69, 0x1B6A, 0xFFFF, 0x0000
};
ushort Room_pr2_105[8] = {
  0x1B6B, 0x1B6C, 0x1B6D, 0x1B6E, 0x1B6F, 0xFFFF, 0x1B70, 0x0000
};
ushort Room_pr2_106[6] = {
  0x1B71, 0x1B72, 0x1B73, 0x1B74, 0xFFFF, 0xFFFF
};
ushort Room_pr2_107[8] = {
  0xFFFF, 0x1B75, 0x1B76, 0x1B77, 0xFFFF, 0xFFFF, 0xFFFF, 0x1B78
};
ushort Room_pr2_108[16] = {
  0x1B79, 0x1B7A, 0x1B7B, 0x1B7C, 0x1B7D, 0x1B7E, 0xFFFF, 0xFFFF, 0x1B7F, 0x1B80,
  0x1B81, 0x1B82, 0x1B83, 0x1B84, 0x1B85, 0xFFFF
};
ushort Room_pr2_109[16] = {
  0x1B86, 0x1B87, 0x1B88, 0x1B89, 0x1B8A, 0x1B8B, 0x1B8C, 0x1B8D, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF, 0x1B86, 0xFFFF, 0x1B86, 0xFFFF
};
ushort Room_pr2_10A[16] = {
  0x1B8E, 0x1B8F, 0x1B90, 0x1B91, 0xFFFF, 0xFFFF, 0x1B92, 0x1B93, 0x1B94, 0x1B95,
  0x1B96, 0x1B97, 0x1B98, 0x1B99, 0xFFFF, 0xFFFF
};
ushort Room_pr2_10B[16] = {
  0xFFFF, 0x1B9A, 0x1B9B, 0x1B9C, 0x1B9D, 0x1B9B, 0xFFFF, 0x1B9A, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1B9E, 0x1B9B, 0x1B9C, 0x1B9D, 0x1B9B
};
ushort Room_pr2_10C[10] = {
  0x1B9F, 0x1BA0, 0x1BA1, 0x1BA2, 0xFFFF, 0x1BA3, 0x1BA4, 0x1BA5, 0x1BA6, 0xFFFF
};
ushort Room_pr2_10D[6] = {
  0x1BA7, 0x1BA8, 0x1BA9, 0x1BAA, 0xFFFF, 0x0000
};
ushort Room_pr2_10E[14] = {
  0x1BAB, 0x1BAC, 0x1BAD, 0x1BAE, 0x1BAF, 0x1BB0, 0xFFFF, 0xFFFF, 0x1BB1, 0x1BB2,
  0x1BB3, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_10F[4] = {
  0x1BB4, 0x1BB5, 0xFFFF, 0xFFFF
};
ushort Room_pr2_110[16] = {
  0xFFFF, 0x1BB6, 0x1BB7, 0x1BB8, 0x1BB9, 0x1BBA, 0x1BBB, 0x1BBC, 0x1BBD, 0x1BBE,
  0x1BBF, 0x1BC0, 0x1BC1, 0x1BC2, 0x1BC3, 0x0000
};
ushort Room_pr2_111[12] = {
  0x1BC4, 0x1BC5, 0xFFFF, 0x1BC6, 0x1BC7, 0x1BC8, 0x1BC9, 0x1BCA, 0xFFFF, 0x1BCB,
  0xFFFF, 0x0000
};
ushort Room_pr2_112[16] = {
  0x1BCC, 0x1BCD, 0x1BCE, 0x1BCF, 0x1BD0, 0x1BD1, 0x1BD2, 0x1BD3, 0x1BD4, 0x1BD5,
  0x1BD6, 0x1BD7, 0x1BD8, 0x1BD9, 0x1BDA, 0x1BDB
};
ushort Room_pr2_113[8] = {
  0x1BDC, 0x1BDD, 0x1BDE, 0x1BDF, 0xFFFF, 0x1BE0, 0xFFFF, 0xFFFF
};
ushort Room_pr2_114[8] = {
  0xFFFF, 0x1BE1, 0x1BE2, 0x1BE3, 0x1BE4, 0x1BE5, 0xFFFF, 0x0000
};
ushort Room_pr2_115[14] = {
  0x1BE6, 0x1BE7, 0x1BE8, 0x1BE9, 0x1BEA, 0x1BEB, 0xFFFF, 0x1BEC, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_116[4] = {
  0x1BED, 0x1BEE, 0x1BEF, 0x0000
};
ushort Room_pr2_117[8] = {
  0x1BF0, 0x1BF1, 0x1BF2, 0x1BF3, 0x1BF4, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_118[12] = {
  0x1BF5, 0x1BF6, 0x1BF7, 0x1BF8, 0x1BF9, 0x1BFA, 0xFFFF, 0x1BFB, 0x1BFC, 0x1BFD,
  0xFFFF, 0xFFFF
};
ushort Room_pr2_119[6] = {
  0x1BFE, 0x1BFF, 0x1C00, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_11A[4] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0x1C01
};
ushort Room_pr2_11B[6] = {
  0x1C02, 0x1C03, 0x1C04, 0x1C05, 0xFFFF, 0x0000
};
ushort Room_pr2_11C[14] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1C06, 0xFFFF, 0x1C07,
  0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_11D[12] = {
  0x1C08, 0x1C09, 0x1C0A, 0x1C0B, 0x1C0C, 0x1C0D, 0x1C0E, 0x1C0F, 0x1C10, 0x1C11,
  0xFFFF, 0x0000
};
ushort Room_pr2_200[16] = {
  0x1C12, 0x1C13, 0x1C14, 0x1C15, 0x1C16, 0x1C17, 0x1C18, 0x1C19, 0x1C1A, 0x1C1B,
  0x1C1C, 0xFFFF, 0xFFFF, 0xFFFF, 0x1C1D, 0xFFFF
};
ushort Room_pr2_201[8] = {
  0x1C1E, 0x1C1F, 0x1C20, 0xFFFF, 0x1C21, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_202[12] = {
  0x1C22, 0x1C23, 0x1C24, 0x1C25, 0x1C26, 0x1C27, 0x1C28, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF
};
ushort Room_pr2_203[6] = {
  0x1C29, 0x1C2A, 0x1C2B, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_204[10] = {
  0xFFFF, 0x1C2C, 0x1C2D, 0x1C2E, 0x1C2F, 0x1C30, 0x1C31, 0xFFFF, 0x1C32, 0x1C33
};
ushort Room_pr2_205[12] = {
  0x1C34, 0x1C35, 0x1C36, 0x1C37, 0x1C38, 0x1C39, 0x1C3A, 0x1C3B, 0xFFFF, 0x1C3C,
  0x1C3D, 0x0000
};
ushort Room_pr2_206[14] = {
  0x1C3E, 0x1C3F, 0x1C40, 0x1C41, 0x1C42, 0x1C43, 0x1C44, 0xFFFF, 0xFFFF, 0x1C45,
  0x1C46, 0x1C47, 0xFFFF, 0x0000
};
ushort Room_pr2_207[6] = {
  0x1C48, 0x1C49, 0x1C4A, 0x1C4B, 0x1C4C, 0xFFFF
};
ushort Room_pr2_208[12] = {
  0x1C4D, 0x1C4E, 0x1C4F, 0x1C50, 0x1C51, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0x0000
};
ushort Room_pr2_209[8] = {
  0x1C52, 0x1C53, 0xFFFF, 0x1C54, 0xFFFF, 0xFFFF, 0xFFFF, 0x1C55
};
ushort Room_pr2_20A[8] = {
  0xFFFF, 0x1C56, 0x1C57, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_20B[16] = {
  0x1C58, 0x1C59, 0xFFFF, 0x1C5A, 0x1C5B, 0x1C5C, 0x1C5D, 0x1C5E, 0x1C5F, 0xFFFF,
  0x1C60, 0x1C61, 0x1C62, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_20C[12] = {
  0xFFFF, 0xFFFF, 0x1C63, 0x1C64, 0x1C65, 0x1C66, 0x1C67, 0xFFFF, 0x1C68, 0x1C69,
  0x1C6A, 0xFFFF
};
ushort Room_pr2_20D[8] = {
  0x1C6B, 0x1C6C, 0x1C6D, 0xFFFF, 0x1C6E, 0x1C6D, 0x1C6F, 0x1C70
};
ushort Room_pr2_20E[8] = {
  0x1C71, 0x1C72, 0x1C73, 0x1C74, 0x1C75, 0x1C76, 0x1C77, 0x0000
};
ushort Room_pr2_20F[10] = {
  0x1C78, 0x1C79, 0x1C7A, 0x1C7B, 0x1C7C, 0x1C7D, 0x1C7E, 0x1C7F, 0x1C80, 0x0000
};
ushort Room_pr2_210[6] = {
  0x1C81, 0x1C82, 0x1C83, 0x1C84, 0xFFFF, 0x0000
};
ushort Room_pr2_211[14] = {
  0xFFFF, 0x1C85, 0x1C86, 0x1C87, 0x1C88, 0x1C89, 0x1C8A, 0x1C8B, 0x1C8C, 0x1C8D,
  0x1C8E, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_212[6] = {
  0xFFFF, 0x1C8F, 0x1C90, 0x1C91, 0xFFFF, 0x0000
};
ushort Room_pr2_213[10] = {
  0x1C92, 0x1C93, 0x1C94, 0x1C95, 0x1C96, 0x1C97, 0xFFFF, 0x1C98, 0xFFFF, 0x0000
};
ushort Room_pr2_214[6] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_215[8] = {
  0x1C99, 0x1C9A, 0x1C9B, 0xFFFF, 0x1C9C, 0x1C9D, 0xFFFF, 0x0000
};
ushort Room_pr2_216[12] = {
  0xFFFF, 0x1C9E, 0x1C9F, 0x1CA0, 0x1CA1, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF
};
ushort Room_pr2_219[10] = {
  0xFFFF, 0x1CA2, 0x1CA3, 0x1CA4, 0x1CA5, 0x1CA6, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_21A[8] = {
  0x1CA7, 0x1CA8, 0x1CA9, 0x1CAA, 0x1CAB, 0x1CAC, 0x1CAD, 0x1CAE
};
ushort Room_pr2_21B[16] = {
  0x1CAF, 0x1CB0, 0x1CB1, 0x1CB2, 0x1CB3, 0x1CB4, 0xFFFF, 0x1CB5, 0x1CB6, 0x1CB7,
  0x1CB8, 0x1CB9, 0xFFFF, 0x1CBA, 0xFFFF, 0xFFFF
};
ushort Room_pr2_300[12] = {
  0x1CBB, 0x1CBC, 0x1CBD, 0x1CBE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1CBF,
  0x1CC0, 0x1CC1
};
ushort Room_pr2_301[16] = {
  0x1CC2, 0x1CC3, 0x1CC4, 0x1CC5, 0x1CC6, 0x1CC7, 0x1CC8, 0x1CC9, 0x1CCA, 0x1CCB,
  0xFFFF, 0x1CCC, 0x1CCD, 0xFFFF, 0x1CCE, 0x0000
};
ushort Room_pr2_302[6] = {
  0xFFFF, 0x1CCF, 0x1CD0, 0x1CD1, 0x1CD2, 0x1CD3
};
ushort Room_pr2_303[10] = {
  0x1CD4, 0x1CD5, 0x1CD6, 0x1CD7, 0x1CD8, 0x1CD9, 0x1CDA, 0x1CDB, 0x1CDC, 0xFFFF
};
ushort Room_pr2_304[8] = {
  0x1CDD, 0x1CDE, 0x1CDF, 0xFFFF, 0xFFFF, 0x1CE0, 0xFFFF, 0xFFFF
};
ushort Room_pr2_305[6] = {
  0x1CE1, 0x1CE2, 0x1CE3, 0x1CE4, 0x1CE5, 0x1CE6
};
ushort Room_pr2_306[10] = {
  0x1CE7, 0x1CE8, 0x1CE9, 0x1CEA, 0xFFFF, 0x1CEB, 0x1CEC, 0x1CED, 0x1CEE, 0x1CEF
};
ushort Room_pr2_307[10] = {
  0xFFFF, 0x1CF0, 0x1CF1, 0x1CF2, 0x1CF3, 0x1CF4, 0x1CF5, 0xFFFF, 0x1CF6, 0x1CF7
};
ushort Room_pr2_308[10] = {
  0xFFFF, 0x1CF8, 0x1CF9, 0x1CFA, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_309[8] = {
  0x1CFB, 0x1CFC, 0x1CFD, 0x1CFE, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_30A[8] = {
  0x1CFF, 0xFFFF, 0x1D00, 0x1D01, 0x1D02, 0x1D03, 0x1D04, 0x1D05
};
ushort Room_pr2_30B[10] = {
  0x1D06, 0xFFFF, 0x1D07, 0x1D08, 0xFFFF, 0x1D09, 0x1D0A, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_30C[18] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_30D[2] = {
  0xFFFF, 0xFFFF
};
ushort Room_pr2_400[12] = {
  0x1D0B, 0x1D0C, 0x1D0D, 0x1D0E, 0xFFFF, 0x1D0F, 0xFFFF, 0x1D10, 0xFFFF, 0xFFFF,
  0x1D11, 0x0000
};
ushort Room_pr2_401[12] = {
  0x1D12, 0x1D13, 0x1D14, 0x1D15, 0x1D16, 0x1D17, 0x1D18, 0x1D19, 0x1D1A, 0x1D1B,
  0x1D1C, 0x0000
};
ushort Room_pr2_402[6] = {
  0xFFFF, 0x1D1D, 0x1D1E, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_403[16] = {
  0x1D1F, 0x1D20, 0x1D21, 0x1D22, 0x1D23, 0x1D24, 0x1D25, 0x1D26, 0x1D27, 0x1D28,
  0x1D29, 0x1D2A, 0xFFFF, 0x1D2B, 0x1D2C, 0x0000
};
ushort Room_pr2_404[12] = {
  0xFFFF, 0x1D2D, 0xFFFF, 0xFFFF, 0x1D2E, 0xFFFF, 0xFFFF, 0xFFFF, 0x1D2F, 0x1D30,
  0xFFFF, 0x0000
};
ushort Room_pr2_405[10] = {
  0xFFFF, 0xFFFF, 0x1D31, 0xFFFF, 0x1D32, 0x1D33, 0xFFFF, 0x1D34, 0xFFFF, 0x1D35
};
ushort Room_pr2_407[8] = {
  0x1D36, 0x1D37, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1D38, 0x0000
};
ushort Room_pr2_408[16] = {
  0x1D39, 0x1D3A, 0x1D3B, 0x1D3C, 0x1D3D, 0x1D3E, 0x1D3F, 0x1D40, 0x1D41, 0x1D42,
  0x1D43, 0x1D44, 0xFFFF, 0x1D45, 0x1D46, 0x1D47
};
ushort Room_pr2_409[16] = {
  0x1D48, 0x1D49, 0x1D4A, 0x1D4B, 0x1D4C, 0x1D4D, 0xFFFF, 0x1D4E, 0x1D4F, 0xFFFF,
  0x1D50, 0xFFFF, 0xFFFF, 0x1D51, 0x1D52, 0xFFFF
};
ushort Room_pr2_40A[16] = {
  0x1D53, 0x1D54, 0x1D55, 0x1D56, 0x1D57, 0x1D58, 0x1D59, 0x1D5A, 0xFFFF, 0x1D5B,
  0x1D5C, 0x1D5D, 0xFFFF, 0x1D59, 0x1D5A, 0x0000
};
ushort Room_pr2_40B[4] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_40C[4] = {
  0x1D5E, 0x1D5F, 0x1D60, 0x1D61
};
ushort Room_pr2_40D[6] = {
  0x1D62, 0x1D63, 0x1D64, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_40E[16] = {
  0x1D65, 0x1D66, 0x1D67, 0x1D6A, 0x1D68, 0x1D69, 0x1D66, 0x1D67, 0x1D6A, 0x1D68,
  0x1D69, 0x1D6B, 0x1D68, 0x1D6C, 0xFFFF, 0xFFFF
};
ushort Room_pr2_40F[4] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_410[8] = {
  0x1D6D, 0x1D6E, 0x1D6F, 0x1D70, 0x1D71, 0x1D72, 0x1D73, 0xFFFF
};
ushort Room_pr2_500[10] = {
  0x1D74, 0x1D75, 0x1D76, 0x1D76, 0x1D76, 0x1D76, 0x1D77, 0x1D78, 0xFFFF, 0x1D6B
};
ushort Room_pr2_501[14] = {
  0x1D79, 0x1D7A, 0x1D7B, 0xFFFF, 0x1D7C, 0x1D7D, 0x1D7B, 0xFFFF, 0x1D7E, 0xFFFF,
  0xFFFF, 0x1D7F, 0x1D7F, 0x0000
};
ushort Room_pr2_502[14] = {
  0xFFFF, 0x1D80, 0x1D81, 0x1D82, 0x1D83, 0xFFFF, 0x1D84, 0xFFFF, 0xFFFF, 0x1D80,
  0x1D81, 0xFFFF, 0x1D82, 0x0000
};
ushort Room_pr2_503[4] = {
  0x1D85, 0x1D86, 0x1D87, 0x0000
};
ushort Room_pr2_504[10] = {
  0x1D88, 0x1D89, 0x1D8A, 0x1D8B, 0x1D8C, 0x1D8D, 0x1D8E, 0x1D8F, 0xFFFF, 0x1D90
};
ushort Room_pr2_505[14] = {
  0x1D91, 0x1D92, 0xFFFF, 0x1D93, 0x1D94, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1D95, 0xFFFF, 0xFFFF
};
ushort Room_pr2_506[8] = {
  0xFFFF, 0x1D96, 0x1D97, 0x1D98, 0x1D99, 0x1D9A, 0xFFFF, 0x0000
};
ushort Room_pr2_507[10] = {
  0x1D9B, 0x1D9C, 0x1D9D, 0x1D9E, 0x1D9F, 0x1DA0, 0x1DA1, 0x1DA2, 0x1DA3, 0x0000
};
ushort Room_pr2_508[14] = {
  0xFFFF, 0x1DA4, 0x1DA5, 0x1DA6, 0x1DA7, 0xFFFF, 0xFFFF, 0x1DA8, 0xFFFF, 0xFFFF,
  0x1DA5, 0x1DA6, 0xFFFF, 0x0000
};
ushort Room_pr2_509[10] = {
  0x1DA9, 0x1DAA, 0x1DAB, 0x1DAC, 0x1DAD, 0x1D8F, 0x1DAE, 0xFFFF, 0x1DAF, 0x0000
};
ushort Room_pr2_600[10] = {
  0x1DB0, 0x1DB1, 0x1DB2, 0x1DB3, 0x1DB4, 0x1D8F, 0x1DB5, 0x1DB6, 0xFFFF, 0x0000
};
ushort Room_pr2_601[6] = {
  0x1DB7, 0x1DB8, 0x1DB9, 0x1DBA, 0xFFFF, 0xFFFF
};
ushort Room_pr2_602[10] = {
  0xFFFF, 0xFFFF, 0x1DBB, 0x1DBC, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_603[16] = {
  0xFFFF, 0x1DBD, 0x1DBE, 0x1DBF, 0x1DC0, 0x1DC1, 0x1DC2, 0x1DC3, 0x1DC4, 0x1DC5,
  0x1DC6, 0x1DC7, 0xFFFF, 0xFFFF, 0xFFFF, 0x1DC8
};
ushort Room_pr2_604[16] = {
  0x1DC9, 0x1DCA, 0x1DCB, 0x1DCC, 0x1DCD, 0xFFFF, 0x1DCE, 0x1DCF, 0xFFFF, 0xFFFF,
  0x1DD0, 0x1DD1, 0x1DD2, 0x1DD3, 0x1DD4, 0x1DD5
};
ushort Room_pr2_605[10] = {
  0x1DD6, 0x1DD7, 0x1DD8, 0x1DD9, 0x1DDA, 0x1DDB, 0x1DDC, 0x1DDD, 0x1DD5, 0x1DDE
};
ushort Room_pr2_606[10] = {
  0x1DDF, 0x1DE0, 0x1DE1, 0x1DE2, 0xFFFF, 0x1DE3, 0xFFFF, 0xFFFF, 0x1DE4, 0xFFFF
};
ushort Room_pr2_607[14] = {
  0x1DE5, 0x1DE6, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1DE7, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_608[16] = {
  0x1DE8, 0x1DE9, 0x1DEA, 0xFFFF, 0x1DE9, 0x1DEA, 0xFFFF, 0x1DEB, 0x1DEC, 0x1DED,
  0x1DEE, 0x1DEF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_609[4] = {
  0x1DF0, 0x1DF1, 0xFFFF, 0xFFFF
};
ushort Room_pr2_60A[4] = {
  0x1DF2, 0x1DF3, 0x1DF4, 0x0000
};
ushort Room_pr2_60B[10] = {
  0xFFFF, 0x1DF5, 0x1DF6, 0xFFFF, 0xFFFF, 0x1DF7, 0xFFFF, 0x1DF7, 0x1DF8, 0x0000
};
ushort Room_pr2_60C[10] = {
  0xFFFF, 0x1DF9, 0x1DFA, 0x1DFB, 0xFFFF, 0x1DFC, 0xFFFF, 0x1DFC, 0xFFFF, 0xFFFF
};
ushort Room_pr2_60D[6] = {
  0xFFFF, 0x1DFD, 0x1DFE, 0x1DFF, 0x1E00, 0xFFFF
};
ushort Room_pr2_60E[2] = {
  0x1E01, 0x1E02
};
ushort Room_pr2_60F[6] = {
  0xFFFF, 0xFFFF, 0x1E03, 0x1E04, 0xFFFF, 0x0000
};
ushort Room_pr2_610[12] = {
  0xFFFF, 0x1E05, 0x1E06, 0xFFFF, 0xFFFF, 0xFFFF, 0x1E05, 0x1E06, 0xFFFF, 0x1E05,
  0x1E06, 0x0000
};
ushort Room_pr2_611[16] = {
  0x1E07, 0x1DE9, 0x1DEA, 0x1E08, 0x1DE9, 0x1DEA, 0x1E09, 0x1DEB, 0x1DEC, 0x1DED,
  0x1DEE, 0x1DEF, 0xFFFF, 0xFFFF, 0x1E0A, 0xFFFF
};
ushort Room_pr2_612[12] = {
  0x1E0B, 0x1E0C, 0x1E0D, 0x1E0E, 0x1E0F, 0x1E10, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0x1E11, 0x1E11
};
ushort Room_pr2_613[8] = {
  0x1E12, 0x1E13, 0x1E14, 0x1E15, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort Room_pr2_614[14] = {
  0xFFFF, 0xFFFF, 0x1E16, 0x1E17, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
ushort Room_pr2_615[14] = {
  0x1E18, 0x1E19, 0x1E1A, 0x1E1B, 0x1E1C, 0x1E1D, 0x1E1E, 0x1E1F, 0x1E20, 0x1E21,
  0x1E22, 0x1E23, 0x1E24, 0xFFFF
};
ushort Room_pr2_616[12] = {
  0xFFFF, 0x1E25, 0x1E26, 0x1E27, 0x1E28, 0xFFFF, 0xFFFF, 0x1E29, 0x1E2A, 0xFFFF,
  0xFFFF, 0x1E2B
};
ushort Room_pr2_617[16] = {
  0x1E2C, 0x1E2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x1E32, 0x1E33, 0x1E34, 0x1E35,
  0x1E36, 0x1E37, 0xFFFF, 0x1E38, 0x1E39, 0x1E3A
};
ushort Room_pr2_700[10] = {
  0x1E3B, 0x1E3C, 0x1E3D, 0x1E3E, 0xFFFF, 0xFFFF, 0x1E3F, 0x1E40, 0x1E41, 0xFFFF
};
ushort Room_pr2_701[12] = {
  0x1E42, 0x1E43, 0x1E44, 0x1E45, 0x1E46, 0x1E47, 0x1E48, 0x1E49, 0x1E4A, 0x1E4B,
  0xFFFF, 0xFFFF
};
ushort Room_pr2_702[16] = {
  0xFFFF, 0x1E4C, 0x1E4D, 0x1E4E, 0x1E4F, 0x1E50, 0xFFFF, 0x1E51, 0xFFFF, 0xFFFF,
  0xFFFF, 0x1E52, 0xFFFF, 0x1E53, 0x1E54, 0xFFFF
};
ushort Room_pr2_703[14] = {
  0xFFFF, 0x1E55, 0x1E56, 0x1E57, 0x1E58, 0x1E59, 0x1E5A, 0x1E5A, 0x1E5B, 0xFFFF,
  0x1E5C, 0x1E5D, 0xFFFF, 0xFFFF
};
ushort Room_pr2_704[16] = {
  0xFFFF, 0xFFFF, 0xFFFF, 0x1E5E, 0x1E5F, 0x1E60, 0x1E61, 0xFFFF, 0x1E62, 0x1E63,
  0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000
};
ushort *Room_pr2_st1[30] = {
  Room_pr2_100, Room_pr2_101, Room_pr2_102, Room_pr2_103, Room_pr2_104, Room_pr2_105, Room_pr2_106, Room_pr2_107,
  Room_pr2_108, Room_pr2_109, Room_pr2_10A, Room_pr2_10B, Room_pr2_10C, Room_pr2_10D, Room_pr2_10E, Room_pr2_10F,
  Room_pr2_110, Room_pr2_111, Room_pr2_112, Room_pr2_113, Room_pr2_114, Room_pr2_115, Room_pr2_116, Room_pr2_117,
  Room_pr2_118, Room_pr2_119, Room_pr2_11A, Room_pr2_11B, Room_pr2_11C, Room_pr2_11D
};
ushort *Room_pr2_st2[28] = {
  Room_pr2_200, Room_pr2_201, Room_pr2_202, Room_pr2_203, Room_pr2_204, Room_pr2_205, Room_pr2_206, Room_pr2_207,
  Room_pr2_208, Room_pr2_209, Room_pr2_20A, Room_pr2_20B, Room_pr2_20C, Room_pr2_20D, Room_pr2_20E, Room_pr2_20F,
  Room_pr2_210, Room_pr2_211, Room_pr2_212, Room_pr2_213, Room_pr2_214, Room_pr2_215, Room_pr2_216, (ushort *)-1,
  (ushort *)-1, Room_pr2_219, Room_pr2_21A, Room_pr2_21B
};
ushort *Room_pr2_st3[16] = {
  Room_pr2_300, Room_pr2_301, Room_pr2_302, Room_pr2_303, Room_pr2_304, Room_pr2_305, Room_pr2_306, Room_pr2_307,
  Room_pr2_308, Room_pr2_309, Room_pr2_30A, Room_pr2_30B, Room_pr2_30C, Room_pr2_30D, (ushort *)-1, (ushort *)-1
};
ushort *Room_pr2_st4[20] = {
  Room_pr2_400, Room_pr2_401, Room_pr2_402, Room_pr2_403, Room_pr2_404, Room_pr2_405, (ushort *)-1, Room_pr2_407,
  Room_pr2_408, Room_pr2_409, Room_pr2_40A, Room_pr2_40B, Room_pr2_40C, Room_pr2_40D, Room_pr2_40E, Room_pr2_40F,
  Room_pr2_410, (ushort *)-1, (ushort *)-1, (ushort *)-1
};
ushort *Room_pr2_st5[12] = {
  Room_pr2_500, Room_pr2_501, Room_pr2_502, Room_pr2_503, Room_pr2_504, Room_pr2_505, Room_pr2_506, Room_pr2_507,
  Room_pr2_508, Room_pr2_509, (ushort *)-1, (ushort *)-1
};
ushort *Room_pr2_st6[24] = {
  Room_pr2_600, Room_pr2_601, Room_pr2_602, Room_pr2_603, Room_pr2_604, Room_pr2_605, Room_pr2_606, Room_pr2_607,
  Room_pr2_608, Room_pr2_609, Room_pr2_60A, Room_pr2_60B, Room_pr2_60C, Room_pr2_60D, Room_pr2_60E, Room_pr2_60F,
  Room_pr2_610, Room_pr2_611, Room_pr2_612, Room_pr2_613, Room_pr2_614, Room_pr2_615, Room_pr2_616, Room_pr2_617
};
ushort *Room_pr2_st7[8] = {
  Room_pr2_700, Room_pr2_701, Room_pr2_702, Room_pr2_703, Room_pr2_704, (ushort *)-1, (ushort *)-1, (ushort *)-1
};
ushort **Room_pr2_tbl[7] = {
  (void *)&Room_pr2_st1, (void *)&Room_pr2_st2, (void *)&Room_pr2_st3, (void *)&Room_pr2_st4, (void *)&Room_pr2_st5,
  (void *)&Room_pr2_st6, (void *)&Room_pr2_st7
};
ushort Room_edt_st1[30] = {
  0x06DC, 0x06DD, 0x06DE, 0x06DF, 0x06E0, 0x06E1, 0x06E2, 0x06E3, 0x06E4, 0x06E5,
  0x06E6, 0x06E7, 0x06E8, 0x06E9, 0x06EA, 0x06EB, 0x06EC, 0x06ED, 0x06EE, 0x06EF,
  0x06F0, 0x06F1, 0x06F2, 0x06F3, 0x06F4, 0x06F5, 0x06F6, 0x06F7, 0x06F8, 0x0000
};
ushort Room_edt_st2[28] = {
  0x06F9, 0x06FA, 0x06FB, 0x06FC, 0x06FD, 0x06FE, 0x06FF, 0x0700, 0x0701, 0x0702,
  0x0703, 0x0704, 0x0705, 0x0706, 0x0707, 0x0708, 0x0709, 0x070A, 0x070B, 0x070C,
  0x070D, 0x070E, 0x070F, 0x070F, 0x070F, 0x0710, 0x0711, 0x0712
};
ushort Room_edt_st3[14] = {
  0x0713, 0x0714, 0x0715, 0x0716, 0x0717, 0x0718, 0x0719, 0x071A, 0x071B, 0x071C,
  0x071D, 0x071E, 0x071F, 0x0720
};
ushort Room_edt_st4[18] = {
  0x0721, 0x0722, 0x0723, 0x0724, 0x0725, 0x0726, 0x0726, 0x0727, 0x0728, 0x0729,
  0x072A, 0x072B, 0x072C, 0x072D, 0x072E, 0x072F, 0x0730, 0x0000
};
ushort Room_edt_st5[10] = {
  0x0731, 0x0732, 0x0733, 0x0734, 0x0735, 0x0736, 0x0737, 0x0738, 0x0739, 0x073A
};
ushort Room_edt_st6[24] = {
  0x073B, 0x073C, 0x073D, 0x073E, 0x073F, 0x0740, 0x0741, 0x0742, 0x0743, 0x0744,
  0x0745, 0x0746, 0x0747, 0x0748, 0x0749, 0x074A, 0x074B, 0x074C, 0x074D, 0x074E,
  0x074F, 0x0750, 0x0751, 0x0752
};
ushort Room_edt_st7[6] = {
  0x0753, 0x0754, 0x0755, 0x0756, 0x0757, 0x0000
};
ushort Room_edt_st8[2] = {
  0x0758, 0x0000
};
ushort *Room_edt_tbl[8] = {
  (void *)&Room_edt_st1, (void *)&Room_edt_st2, (void *)&Room_edt_st3, (void *)&Room_edt_st4, (void *)&Room_edt_st5,
  (void *)&Room_edt_st6, (void *)&Room_edt_st7, (void *)&Room_edt_st8
};
uchar Room_reverb_st1[32] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0
};
uchar Room_reverb_st2[28] = {
  1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
uchar Room_reverb_st3[16] = {
  0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0
};
uchar Room_reverb_st4[20] = {
  1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1,
  1, 0, 0, 0
};
uchar Room_reverb_st5[12] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
uchar Room_reverb_st6[24] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0
};
uchar Room_reverb_st7[8] = {
  0, 0, 0, 0, 0, 0, 0, 0
};
uchar *Room_reverb_tbl[7] = {
  (void *)&Room_reverb_st1, (void *)&Room_reverb_st2, (void *)&Room_reverb_st3, (void *)&Room_reverb_st4,
  (void *)&Room_reverb_st5, (void *)&Room_reverb_st6, (void *)&Room_reverb_st7
};
long Free_work_left = 0;
ushort Esp_e64_file[50] = {
  0x1E67, 0x1E68, 0x1E69, 0x1E6A, 0x1E6A, 0x1E6B, 0x1E6C, 0x1E6D, 0x1E6E, 0x1E6F,
  0x1E70, 0x1E71, 0x1E72, 0x1E73, 0x1E74, 0x1E75, 0x1E76, 0x1E77, 0x1E78, 0x1E79,
  0x1E7A, 0x1E7B, 0x1E7C, 0x1E7D, 0x1E7E, 0x1E7F, 0x1E80, 0xFFFF, 0x1E81, 0x1E82,
  0x1E83, 0x1E84, 0x1E85, 0x1E86, 0x1E87, 0x1E88, 0x1E89, 0xFFFF, 0x1E8A, 0x1E8B,
  0x1E8C, 0x1E8D, 0x1E8E, 0x1E8F, 0x1E90, 0x1E91, 0xFFFF, 0x1E92, 0x1E93, 0
};
long Free_work_min = 0x7FFFFFFF;
uchar Dbg_cnt[25] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
uchar Dbg_cnt_no = 0;
ushort D_80112556 = 0x0000;
ulong D_80112558[2] = {
  0x00000000, 0x00000000
};
PSP_HEAD *Psp_list[128] BSS = {0};
ushort Psp_src_w BSS = {0};
ushort Psp_src_h BSS = {0};
float Psp_scale_x BSS = {0};
float Psp_scale_y BSS = {0};
long Psp_list_cnt BSS = {0};
ESP_TEX Psp_tex BSS = {0};
uchar D_80139E1C[0x14] BSS = {0};
