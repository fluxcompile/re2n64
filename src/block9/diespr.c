#include "common/common.h"

#define DIE_SPR_OFS 0xC260 /* after the texture */
#include "block9/diedemo.h"

/* the GTE steps as calls */
void gte_ldv3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
void gte_stsxy3(short *sxy0, short *sxy1, short *sxy2); /* gte_rtpt, gte_stsxy3 */
void RotTransPers1(SVECTOR *v0);                           /* gte_ldv0 */
void gte_stsxy(short *sxy);                            /* gte_rtps, gte_stsxy */
struct Gfx_w *Gfx_poly_gt4(struct Gfx_w *pDl, void *pPrim);
void Gfx_sprite_reset(void); /* resets the cached draw state */
void Die_spr_move_main(void);
void Die_spr_move_hold(void);
void Die_spr_move_erase(void);

/* setUV4 for vertices 12 bytes apart */
void setUV4(void *p, ushort u0, ushort v0, ushort u1, ushort v1, ushort u2, ushort v2, ushort u3,
                   ushort v3);

struct Gfx_w {
  ulong w0;
  ulong w1;
};

extern struct Gfx_w *pDie_spr_gfx;

uchar Subpl_walk_8017E760[32][2] = {
  {20, 16}, {70, 48}, {20, 16}, {70, 48}, {60, 48}, {50, 48}, {60, 48}, {65, 48},
  {60, 48}, {65, 48}, {30, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {50, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {75, 48}, {70, 48}, {50, 48},
};

uchar Subpl_back_8017E7A0[32][2] = {
  {25, 16}, {55, 48}, {25, 16}, {55, 48}, {55, 48}, {35, 48}, {55, 48}, {55, 48},
  {55, 48}, {55, 48}, {25, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {35, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {70, 48}, {55, 48}, {35, 48},
};

uchar Subpl_dir_8017E7E0[32][2] = {
  {0, 32}, {0, 88}, {0, 32}, {0, 88}, {0, 88}, {0, 80}, {0, 88}, {0, 88},
  {0, 88}, {0, 88}, {0, 32}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 80},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 88}, {0, 80},
};

uchar Subpl_ato_8017E820[32][2] = {
  {10, 8}, {45, 48}, {10, 8}, {45, 48}, {40, 48}, {30, 40}, {40, 48}, {40, 40},
  {40, 40}, {40, 40}, {10, 8}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {30, 40},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {40, 48}, {45, 48}, {30, 40},
};

uchar Subpl_run_8017E860[32][2] = {
  {30, 30}, {220, 72}, {30, 30}, {220, 72}, {190, 72}, {120, 64}, {190, 72}, {170, 72},
  {160, 60}, {170, 72}, {30, 30}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {120, 64},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {200, 72}, {220, 72}, {120, 64},
};

uchar Em4a_zobiparts_tbl_8017E8A0[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};

RCUT Camera = {0, 0x683c, {240, 1008, 88}, {240, -792, 88}, 0};

void (*pDie_spr_tbl[4])() = {Die_spr_move_main, Die_spr_move_hold, Die_spr_move_erase, Die_spr_move_end};

DIESPR *pDiespr = 0;

ulong Die_tex_hdr[7] = {0};

ulong Die_bak_view = 0;

void Die_spr_init(void) {
  *(ushort *)&G.Ctpage = 0x1f15;
  pDiespr = (DIESPR *)(pWork_buf->Scr + DIE_SPR_OFS);
  pDiespr->Rno = 0;
  pDiespr->Ctr2 = 0;
  Die_spr_move_init();
  Die_blood_move_init();
}

void Die_spr_move(void) {
  extern struct Gfx_w *pZbuf;
  struct Gfx_w *_g;

  pDie_spr_gfx = pZbuf;
  Set_view(Camera.View_p, Camera.View_r);
  SetGeomScreen(208);
  SetRotMatrix(&GsWSMATRIX);
  SetTransMatrix(&GsWSMATRIX);
  if (G.System_flg & SYS_EM_KILL) {
    Die_blood_move_main();
  }
  pDie_spr_tbl[pDiespr->Rno]();
  _g = pDie_spr_gfx++;
  _g->w0 = 0xdf000000;
  _g->w1 = 0;
  _g = (struct Gfx_w *)G.pOt2++;
  _g->w0 = 0xde000000;
  _g->w1 = (ulong)pZbuf;
}

void Die_spr_move_init(void) {
  extern ulong Die_tex_hdr[7];
  short Ctr1;
  short Ctr2;
  short Ctr3;
  short Tx;
  short Ty;
  short Wx;
  short Wy;
  struct POLY_GT4 *pPgt4;

  for (Ctr3 = 0; Ctr3 < 2; Ctr3++) {
    Ty = 0;
    pPgt4 = pDiespr->Pgt4[Ctr3];
    for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
      Tx = 0;
      Ctr1 = 0;
      do {
        if (Ctr3) {
          pDiespr->Pos[Ctr1][Ctr2].vx = Ctr1 * 30;
          pDiespr->Pos[Ctr1][Ctr2].vz = Ctr2 * 11;
          pDiespr->Pos[Ctr1][Ctr2].vz += rcos(Ctr1 << 12) >> 9;
          Wx = 240 - Ctr1 * 30;
          Wy = 88 - pDiespr->Pos[Ctr1][Ctr2].vz;
          pDiespr->Pos[Ctr1][Ctr2].vy = 530;
          pDiespr->Dist[Ctr1][Ctr2] = SquareRoot0(Wx * Wx + Wy * Wy);
        }
        if (Ctr2 != 16 && Ctr1 != 16) {
          pPgt4->tpage = 181;
          pPgt4->clut = 0;
          pPgt4->pImg = Die_tex_hdr;
          SET_RGBC(pPgt4, 0x20, 0x20, 0x20, 2);
          Wx = Ctr1 == 15 ? 15 : 16;
          Wy = Ctr2 == 15 ? 3 : 4;
          setUV4(pPgt4, Tx, Ty, Wx + Tx, Ty, Tx, Wy + Ty, Wx + Tx, Wy + Ty);
          pPgt4++;
          Tx += 16;
        }
      } while (++Ctr1 < 17);
      Ty += 4;
    }
  }
  pDiespr->Ctr = 0;
  pDiespr->Free = 0;
  pDiespr->Addpos = 15;
  pDiespr->Addctr = 1;
  pDiespr->Move_start = (G.System_flg & SYS_EM_KILL) ? 52 : 22;
}

void Die_blood_move_init(void) {
  extern ulong Die_tex_hdr[7];
  short Ctr1;
  short Ctr2;
  short Ctr3;
  short Ctr4;
  short Tx;
  short Ty;
  short Wx;
  short Wy;
  struct POLY_GT4 *pBlood;

  for (Ctr4 = 0; Ctr4 < 3; Ctr4++) {
    for (Ctr3 = 0; Ctr3 < 2; Ctr3++) {
      Ty = 64;
      pBlood = pDiespr->Blood[Ctr4][Ctr3];
      for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
        Tx = 0;
        for (Ctr1 = 0; Ctr1 < 8; Ctr1++) {
          pBlood->tpage = 149;
          pBlood->pImg = Die_tex_hdr;
          pBlood->clut = 0;
          *(ulong *)&pBlood->r0 = 2;
          Wx = Ctr1 == 7 ? 31 : 32;
          Wy = Ctr2 == 15 ? 7 : 8;
          setUV4(pBlood, Tx, Ty, Wx + Tx, Ty, Tx, Wy + Ty, Wx + Tx, Wy + Ty);
          pBlood++;
          Tx += 32;
        }
        Ty += 8;
      }
    }
  }
}

void Die_spr_move_main(void) {
  short Ctr1;
  short Ctr2;
  short r0;
  SVECTOR p0;
  SVECTOR p1;
  SVECTOR p2;
  SVECTOR p3;
  struct POLY_GT4 *pPgt4;

  Gfx_sprite_reset();
  if (++pDiespr->Ctr < pDiespr->Move_start) {
    return;
  }
  for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
    Ctr1 = 0;
    do {
      if (pDiespr->Addpos) {
        pDiespr->Pos[Ctr1][Ctr2].vy += pDiespr->Addpos;
      }
    } while (++Ctr1 < 17);
  }
  if (--pDiespr->Addctr == 0) {
    switch (pDiespr->Addpos) {
      case 4:
        pDiespr->Addctr = 3;
        break;
      case 3:
        pDiespr->Addctr = 5;
        break;
      case 2:
        pDiespr->Addctr = 8;
        break;
      default:
        pDiespr->Addctr = 1;
        break;
    }
    pDiespr->Addpos -= pDiespr->Addpos != 0;
  }
  pPgt4 = pDiespr->Pgt4[0];
  for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
    for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
      p0 = (&pDiespr->Pos[Ctr1][Ctr2])[0];
      p1 = (&pDiespr->Pos[Ctr1][Ctr2])[17];
      p2 = (&pDiespr->Pos[Ctr1][1])[Ctr2];
      p3 = (&pDiespr->Pos[Ctr1 + 1][1])[Ctr2];
      gte_ldv3(&p0, &p1, &p2);
      r0 = pDiespr->Ctr - pDiespr->Move_start;
      gte_stsxy3(&pPgt4->x0, &pPgt4->x1, &pPgt4->x2);
      RotTransPers1(&p3);
      gte_stsxy(&pPgt4->x3);
      p0.vz += r0 * Ctr2 >> 1;
      p1.vz += r0 * Ctr2 >> 1;
      p2.vz += r0 * (Ctr2 + 1) >> 1;
      p3.vz += r0 * (Ctr2 + 1) >> 1;
      r0 = (255 - pDiespr->Dist[Ctr1][Ctr2]) / 28;
      r0 += pPgt4->r0;
      if (r0 > 250) {
        r0 = 250;
      }
      pPgt4->r0 = r0;
      pDie_spr_gfx = Gfx_poly_gt4(pDie_spr_gfx, pPgt4);
      pPgt4++;
    }
  }
  if (pDiespr->Ctr > pDiespr->Move_start + 48) {
    pDiespr->Ctr = 0;
    pDiespr->Rno++;
  }
}

void Die_spr_move_hold(void) {
  short Ctr1;
  short Ctr2;
  short Ctr3;
  SVECTOR p0;
  SVECTOR p1;
  SVECTOR p2;
  SVECTOR p3;
  struct POLY_GT4 *pPgt4;

  Gfx_sprite_reset();
  pPgt4 = pDiespr->Pgt4[0];
  for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
    Ctr1 = 0;
    do {
      if (Ctr2 == 15 && (Ctr1 & 1)) {
        pDiespr->Pos[Ctr1][Ctr2].vz += Rnd() & 1;
      }
      if (Ctr2 == 12 && !(Ctr1 & 1) && (pDiespr->Ctr & 1)) {
        for (Ctr3 = Ctr2; Ctr3 < 17; Ctr3++) {
          pDiespr->Pos[Ctr1][Ctr3].vz += Rnd() & 1;
        }
      }
    } while (++Ctr1 < 17);
  }
  for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
    for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
      p0 = (&pDiespr->Pos[Ctr1][Ctr2])[0];
      p1 = (&pDiespr->Pos[Ctr1][Ctr2])[17];
      p2 = (&pDiespr->Pos[Ctr1][1])[Ctr2];
      p3 = (&pDiespr->Pos[Ctr1 + 1][1])[Ctr2];
      gte_ldv3(&p0, &p1, &p2);
      gte_stsxy3(&pPgt4->x0, &pPgt4->x1, &pPgt4->x2);
      RotTransPers1(&p3);
      gte_stsxy(&pPgt4->x3);
      pDie_spr_gfx = Gfx_poly_gt4(pDie_spr_gfx, pPgt4);
      pPgt4++;
    }
  }
  if (++pDiespr->Ctr > 60) {
    pDiespr->Ctr = 0;
    pDiespr->Rno++;
  }
}

void Die_spr_move_erase(void) {
  short Ctr1;
  short Ctr2;
  short r0;
  long Tvy;
  short Dist;
  SVECTOR p0;
  SVECTOR p1;
  SVECTOR p2;
  SVECTOR p3;
  struct POLY_GT4 *pPgt4;

  Gfx_sprite_reset();
  for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
    for (Ctr1 = 0; Ctr1 < 17; Ctr1++) {
      pDiespr->Pos[Ctr1][Ctr2].vy = 0;
      Dist = pDiespr->Dist[Ctr1][Ctr2];
      Tvy = rsin((Dist << 6) - (pDiespr->Ctr << 7)) >> 6;
      Tvy *= pDiespr->Ctr;
      Tvy = Tvy / (Dist * 20 / 255 + 80) + 671;
      pDiespr->Pos[Ctr1][Ctr2].vy += Tvy;
    }
  }
  pPgt4 = pDiespr->Pgt4[0];
  for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
    for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
      p0 = (&pDiespr->Pos[Ctr1][Ctr2])[0];
      p1 = (&pDiespr->Pos[Ctr1][Ctr2])[17];
      p2 = (&pDiespr->Pos[Ctr1][1])[Ctr2];
      p3 = (&pDiespr->Pos[Ctr1 + 1][1])[Ctr2];
      gte_ldv3(&p0, &p1, &p2);
      gte_stsxy3(&pPgt4->x0, &pPgt4->x1, &pPgt4->x2);
      RotTransPers1(&p3);
      gte_stsxy(&pPgt4->x3);
      r0 = pPgt4->r0;
      r0 -= (255 - pDiespr->Dist[Ctr1][Ctr2]) >> 5;
      if (r0 < 40) {
        r0 = 40;
      }
      pPgt4->r0 = r0;
      pDie_spr_gfx = Gfx_poly_gt4(pDie_spr_gfx, pPgt4);
      pPgt4++;
    }
  }
  if (++pDiespr->Ctr > 200) {
    pDiespr->Ctr = 0;
    pDiespr->Rno++;
  }
}

void Die_spr_move_end(void) {
  if (++pDiespr->Ctr > 180) {
    pDiespr->Ctr = 0;
    pDiespr->Rno = 0;
  }
}

void Die_blood_move_main(void) {
  short Ctr;
  short Ctr1;
  short Ctr2;
  short Ctr3;
  short Tvy;
  short D;
  long Mul;
  SVECTOR p0;
  SVECTOR p1;
  SVECTOR p2;
  SVECTOR p3;
  struct POLY_GT4 *pBlood;

  Gfx_sprite_reset();
  Ctr = 100 - pDiespr->Ctr2;
  if (Ctr == 100) {
    Snd_se_stad(SE_BIT(SE_ARMS, 0, 0), 0);
  }
  if (Ctr < 0) {
    return;
  }
  for (Ctr3 = 0; Ctr3 < 3; Ctr3++) {
    pBlood = pDiespr->Blood[Ctr3][0];
    for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
      for (Ctr1 = 0; Ctr1 < 16; Ctr1 += 2) {
        p0 = (&pDiespr->Pos[Ctr1][Ctr2])[0];
        p1 = (&pDiespr->Pos[Ctr1][Ctr2])[34];
        p2 = (&pDiespr->Pos[Ctr1][1])[Ctr2];
        p3 = (&pDiespr->Pos[Ctr1 + 2][1])[Ctr2];
        switch (Ctr3) {
          case 0:
            if (pDiespr->Ctr2 < 5) {
              pBlood->r0 = pDiespr->Ctr2 * 40;
              Tvy = pDiespr->Ctr2 * pDiespr->Ctr2 * 14 + 360;
            } else {
              pBlood->r0 = 200;
              Tvy = 600;
            }
            p0.vx += 90;
            p1.vx += 90;
            p2.vx += 90;
            p3.vx += 90;
            break;
          case 1:
            D = pDiespr->Ctr2 - 4;
            if (D < 0) {
              break;
            }
            if (D < 5) {
              pBlood->r0 = D * 40;
              Tvy = D * D * 14 + 200;
            } else {
              pBlood->r0 = 200;
              Tvy = 440;
            }
            p0.vx += 260;
            p1.vx += 260;
            p2.vx += 260;
            p3.vx += 260;
            p0.vz -= 112;
            p1.vz -= 112;
            p2.vz -= 112;
            p3.vz -= 112;
            break;
          case 2:
            D = pDiespr->Ctr2 - 9;
            if (D < 0) {
              break;
            }
            if (D < 3) {
              pBlood->r0 = D * 40;
              Tvy = D * D * 10 + 160;
            } else {
              pBlood->r0 = 200;
              Tvy = 320;
            }
            p0.vx -= 270;
            p1.vx -= 270;
            p2.vx -= 270;
            p3.vx -= 270;
            p0.vz -= 84;
            p1.vz -= 84;
            p2.vz -= 84;
            p3.vz -= 84;
            break;
        }
        if (pBlood->r0) {
          p0.vy = Tvy;
          p1.vy = Tvy;
          p2.vy = Tvy;
          p3.vy = Tvy;
          p0.vz *= 2;
          p1.vz *= 2;
          p2.vz *= 2;
          p3.vz *= 2;
          if (pDiespr->Ctr2 > 20) {
            Mul = rcos((Ctr3 << 16) + (Ctr1 << 6)) + 4096 + rcos((Ctr3 * 7 + Ctr1) << 8);
            Mul /= 320;
            Mul *= pDiespr->Ctr2 - 20;
            switch ((Ctr1 >> 1) & 3) {
              case 0:
              case 3:
                p0.vz += Mul * (Ctr2 + 1) / 40 >> 4;
                p1.vz += Mul * (Ctr2 + 1) / 40 >> 4;
                p2.vz += Mul * (Ctr2 + 2) / 40 >> 4;
                p3.vz += Mul * (Ctr2 + 2) / 40 >> 4;
                break;
              case 1:
                p0.vz += Mul * (Ctr2 + 1) / 40 >> 4;
                p1.vz += Mul * (Ctr2 + 1) / 40 >> 3;
                p2.vz += Mul * (Ctr2 + 2) / 40 >> 4;
                p3.vz += Mul * (Ctr2 + 2) / 40 >> 3;
                break;
              case 2:
                p0.vz += Mul * (Ctr2 + 1) / 40 >> 3;
                p1.vz += Mul * (Ctr2 + 1) / 40 >> 4;
                p2.vz += Mul * (Ctr2 + 2) / 40 >> 3;
                p3.vz += Mul * (Ctr2 + 2) / 40 >> 4;
                break;
            }
            if (Ctr2 == 15) {
              p2.vz += Mul >> 4;
              p3.vz += Mul >> 4;
            }
          }
          gte_ldv3(&p0, &p1, &p2);
          gte_stsxy3(&pBlood->x0, &pBlood->x1, &pBlood->x2);
          RotTransPers1(&p3);
          if (Ctr < 41) {
            pBlood->r0 = Ctr * 6;
            if (Ctr < 20) {
              pDiespr->Free = 1;
              pBlood->tpage = 181;
              pBlood->r0 = Ctr * 3;
            }
          }
          gte_stsxy(&pBlood->x3);
          pDie_spr_gfx = Gfx_poly_gt4(pDie_spr_gfx, pBlood);
        }
        pBlood++;
      }
    }
  }
  pDiespr->Ctr2++;
}

void Die_spr_load(void) {
  extern ulong Die_tex_hdr[7];

  if (!(G.System_flg & SYS_EM_KILL) && G.Status_flg & STAT_SUB_PLAYER && G.pEnemy[1]->Routine_0 == RT_DIE) {
    Diedemo.Free2 = 1;
  }
  Tex_load_buf(pWork_buf->Scr, Die_tex_hdr, 0x14cf, 0);
  Blood_color_conv(Die_tex_hdr[6] + 0x200, Die_tex_hdr[6] + 0x200, 0x100);
  Die_snd_trans(0xc68);
}

void Die_snd_trans(ulong Size) {
  extern long pSe_id_tbl[];
  extern ulong Die_arms_se_id[6];
  ulong no;

  switch (G.Player.Id) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
      Pl_set_packet(0x19d, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[1];
      no = 0x658;
      break;
    case 14:
      Pl_set_packet(0x19e, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[4];
      no = 0x65b;
      break;
    case 15:
      Pl_set_packet(0x19f, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[5];
      no = 0x65c;
      break;
    case 12:
      Pl_set_packet(0x1a0, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[2];
      no = 0x659;
      break;
    case 13:
      Pl_set_packet(0x1a1, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[3];
      no = 0x65a;
      break;
    case 0:
    default:
      Pl_set_packet(0x19c, 8, 1);
      pSe_id_tbl[1] = (long)&Die_arms_se_id[0];
      no = 0x657;
      break;
  }
  File_read(no, pWork_buf->Snd_arms_bank, 1, "DIE EDH");
}
