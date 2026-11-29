#include "common/common.h"
#include "block9/diedemo.h"

void Die_move_fade_out(void);
void Die_move_delay(void);
void Die_move_main(void);

uchar Subpl_walk_8017E3C0[32][2] = {
  {20, 16}, {70, 48}, {20, 16}, {70, 48}, {60, 48}, {50, 48}, {60, 48}, {65, 48},
  {60, 48}, {65, 48}, {30, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {50, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {75, 48}, {70, 48}, {50, 48},
};

uchar Subpl_back_8017E400[32][2] = {
  {25, 16}, {55, 48}, {25, 16}, {55, 48}, {55, 48}, {35, 48}, {55, 48}, {55, 48},
  {55, 48}, {55, 48}, {25, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {35, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {70, 48}, {55, 48}, {35, 48},
};

uchar Subpl_dir_8017E440[32][2] = {
  {0, 32}, {0, 88}, {0, 32}, {0, 88}, {0, 88}, {0, 80}, {0, 88}, {0, 88},
  {0, 88}, {0, 88}, {0, 32}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 80},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 88}, {0, 80},
};

uchar Subpl_ato_8017E480[32][2] = {
  {10, 8}, {45, 48}, {10, 8}, {45, 48}, {40, 48}, {30, 40}, {40, 48}, {40, 40},
  {40, 40}, {40, 40}, {10, 8}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {30, 40},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {40, 48}, {45, 48}, {30, 40},
};

uchar Subpl_run_8017E4C0[32][2] = {
  {30, 30}, {220, 72}, {30, 30}, {220, 72}, {190, 72}, {120, 64}, {190, 72}, {170, 72},
  {160, 60}, {170, 72}, {30, 30}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {120, 64},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {200, 72}, {220, 72}, {120, 64},
};

uchar Em4a_zobiparts_tbl_8017E500[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};

ushort Critical_wait[16] = {180, 95, 10, 90, 145, 145, 0, 84, 81, 0, 0, 90, 95, 100, 10, 0};

CUTINFO Cutinfo[15] = {
  {3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 0},
  {3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 35},
  {3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35},
  {3500, 10, 20, 4, 600, -4, 1500, -600, 86, 0, 2, 35},
  {3000, 8, 2, 4, 600, -4, 1500, -600, 150, 0, 1, 35},
  {3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 35},
  {3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 25},
  {3600, 8, 2, 4, 600, -4, 1500, -600, 86, 0, 0, 0},
  {3000, -6, 8, 8, 600, -8, 1500, -600, 82, 0, 0, 0},
  {4000, 8, -10, 12, 600, 12, 1500, -2000, 75, 0, 0, 0},
  {3000, 8, -10, 2, 600, 2, 1500, -600, 83, 0, 0, 35},
  {3000, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 35},
  {3500, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 0},
  {8600, 4, -10, 2, 2148, -2, 1948, 1800, 85, 1, 0, 0},
  {3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35},
};

uchar Critical_id[16] = {
  0x00, 0x10, 0x22, 0x20, 0x30, 0x27, 0x2e, 0x33, 0x31, 0x23, 0x2a, 0x2b, 0x34, 0x36, 0x24, 0xff,
};

void (*pDie_move_tbl[7])() = {Die_move_fade_out, Die_move_delay, Die_move_wait, Die_move_pause,
                              Die_move_main,     Die_move_out,  Die_move_end};

DIEDEMO Diedemo = {0};

VCUT Dievcut = {0};

struct Gfx_w *pDie_spr_gfx = 0;

uchar Die_pl_id = 0;

void Die_demo(void) {

  Diedemo.Rno = 0;
  Diedemo.Ctr = 0;
  Die_pl_id = G.Player.pEnemy_ptr->Id;
  if (G.Status_flg & STAT_SUB_PLAYER) {
    if (G.pEnemy[1]->Routine_0 == RT_DIE) {
      if (G.pEnemy[1]->Id & 4) {
        Die_pl_id = 15;
      } else {
        Die_pl_id = 14;
      }
    }
  } else {
    Die_pl_id = G.Player.Id;
  }
  if (!((G.Option_flg & OPT_VIOLENCE_MASK) >> 3) || Die_pl_id == 15) {
    G.System_flg &= ~SYS_EM_KILL;
  }
  do {
    Die_demo_move();
    Task_sleep(1);
  } while (1);
}

void Die_demo_move(void) {
  pDie_move_tbl[Diedemo.Rno]();
}

void Die_move_fade_out(void) {
  extern uchar Critical_id[16];
  extern ushort Critical_wait[];
  extern void *pVo_id;
  extern ushort Vo_id_a0[];
  uchar enem;
  uchar *tbl;
  ushort *tbl2;
  char i;

  i = 14;
  Diedemo.Free = 0x400;
  Diedemo.Addpos = 0;
  Diedemo.Ctr = 0;
  Diedemo.Free2 = 0;
  Diedemo.Daddpos = 0;
  Diedemo.S_trans_flg = 0;
  if (G.System_flg & SYS_EM_KILL) {
    enem = G.Player.pEnemy_ptr->Id;
    if (enem == 0x34 && !(G.Player.pEnemy_ptr->Type & 1)) {
      i = 15;
    } else if (enem < 0x20) {
      i = 1;
    } else {
      if (enem == 0x39) {
        enem = 0x2e;
      }
      tbl = Critical_id;
      while (*(uchar *)((long)i + (long)tbl) != enem && i > 0) {
        i--;
      }
    }
    tbl2 = Critical_wait;
    Diedemo.Wait_ctr = tbl2[i];
  }
  G.Stop_flg |= STOP_SCE;
  G.Status_flg |= STAT_CUT_LOCK | STAT_STATUS_LOCK;
  if (G.System_flg & SYS_TIME_UP) {
    pVo_id = Vo_id_a0;
    Xa_play(1, 0);
    G.Status_flg |= STAT_XA_PLAY;
    Rumble_pulse(5, 5);
    Rumble_pulse(5, 15);
    Rumble_pulse(10, 25);
    Rumble_ramp(40, 200, 250, 5);
  } else {
    G.Status_flg &= ~STAT_TIMER;
  }
  Diedemo.Rno += 2;
}

void Die_move_delay(void) {
  if (--Diedemo.Wait_ctr < 0) {
    Diedemo.Rno++;
  }
}

void Die_move_wait(void) {
  ulong Ctr;
  ulong Ctr2;

  if ((ushort)Diedemo.Free < 0x7fff) {
    Diedemo.Ctr += Diedemo.Addpos;
    if (G.System_flg & SYS_EM_KILL) {
      Diedemo.Addpos += 24;
    } else {
      Diedemo.Addpos += 2;
    }
    if (++Diedemo.Free2 < 3) {
      G.Stop_flg |= STOP_ALL;
    } else {
      Diedemo.Free2 = 0;
      G.Stop_flg ^= 0xfc000000;
      Snd_bgm_ctr(0x2000000);
      Snd_bgm_ctr(0x12000000);
      Snd_bgm_ctr(0x22000000);
    }
    Diedemo.Free += Diedemo.Ctr;
    if ((ushort)Diedemo.Free >= 0x7fff) {
      Diedemo.Free = 0x7fff;
      if (G.System_flg & SYS_TIME_UP) {
        if (G.Status_flg & STAT_XA_PLAY) {
          Rumble_set(1, 250, 0);
          Diedemo.Ctr = 1;
          Diedemo.Addpos = 0;
          Diedemo.Free = 0x7ffe;
        } else {
          Rumble_ramp(60, 250, 120, 0);
        }
      }
    }
    Fade_set(0x100, 0, 7, 3);
    Fade_adjust(0, Diedemo.Free, 0xffff, 0);
  } else {
    Diedemo.Free2 = 0;
    Die_spr_load();
    G.System_flg |= SYS_DIE_SPR;
    Bg_set_mode(4, 0);
    Zbuf_reset_set();
    Task_sleep(1);
    if (G.System_flg & SYS_TIME_UP || !((G.Option_flg & OPT_VIOLENCE_MASK) >> 3)) {
      Esp_all_clr();
    } else {
      Esp_die();
    }
    G.Player.Be_flg |= BE_NO_SCA;
    Ctr2 = G.pRoom->nOmodel;
    for (Ctr = 0; Ctr < Ctr2; Ctr++) {
      G.Ob_model[Ctr].Be_flg |= BE_NO_DRAW;
    }
    if (G.Player.pEnemy_ptr->Id == EM_ALLIGATOR && G.Ob_model[1].pSuper != &GsIDMATRIX) {
      G.Ob_model[1].Be_flg &= ~BE_NO_DRAW;
    }
    if (G.System_flg & SYS_EM_KILL) {
      Die_move_set_cut();
    } else {
      Die_move_set_cut_usual();
    }
    Task_sleep(1);
    Diedemo.Ctr = 0;
    Diedemo.Rno += G.System_flg & SYS_EM_KILL ? 1 : 2;
    G.Stop_flg &= 0x3ffffff;
    if (!(Diedemo.Free2 & 1)) {
      G.Stop_flg |= STOP_PARTNER;
    } else {
      G.Stop_flg |= STOP_PLAYER;
    }
    Fade_set(0x100, 0xf444, 7, 3);
  }
}

void Die_move_set_cut(void) {
  extern uchar Critical_id[16];
  MATRIX *pMx;
  CUTINFO *pCutinfo;
  uchar Enem_id;
  char Id_ctr;
  RCUT *pRcut;

  Diedemo.Ctr = 0;
  Diedemo.Prad = 0;
  Enem_id = G.Player.pEnemy_ptr->Id;
  Id_ctr = 14;
  if (Enem_id == 52 && !(G.Player.pEnemy_ptr->Type & 1)) {
    Enem_id = 51;
  }
  if (Enem_id == 0x39) {
    Enem_id = 0x2e;
  }
  while (Critical_id[Id_ctr] != Enem_id && Id_ctr > 0) {
    Id_ctr--;
  }
  pCutinfo = &Cutinfo[Id_ctr];
  Diedemo.pCutinfo = pCutinfo;
  Diedemo.Radius = pCutinfo->Radius;
  Diedemo.P_radius = pCutinfo->P_radius;
  Diedemo.Theta = G.Player.Cdir_y & 0xfff;
  if (Cdir_ck(&G.Player, G.Player.pEnemy_ptr)) {
    Diedemo.Theta += pCutinfo->P_theta;
    Diedemo.Prad = pCutinfo->Prad;
  } else {
    Diedemo.Theta += pCutinfo->M_theta;
    Diedemo.Prad = pCutinfo->Mrad;
  }
  switch (pCutinfo->R_obj) {
    case 0:
      if (!(Diedemo.Free2 & 1)) {
        pMx = &G.Player.pSin_parts_ptr[pCutinfo->R_ptr].Workm;
      } else {
        pMx = &G.pEnemy[1]->pSin_parts_ptr[pCutinfo->R_ptr].Workm;
      }
      break;
    case 1:
      pMx = &G.Player.pEnemy_ptr->pSin_parts_ptr[pCutinfo->R_ptr].Workm;
      break;
  }
  pRcut = &Diedemo.Rcut;
  pRcut->View_p[1] = pMx->t[1] + pCutinfo->P_viewp;
  Diedemo.Addpos = pCutinfo->Addpos;
  Diedemo.Daddpos = 0;
  pRcut->View_r[0] = pMx->t[0];
  pRcut->View_r[2] = pMx->t[2];
  pRcut->View_r[1] = pMx->t[1] - 300;
  Die_vcut_set();
  Die_enemy_set();
  Die_light_set();
  Spiral_move();
}

void Die_move_set_cut_usual(void) {
  MATRIX *pMx;
  RCUT *pRcut;

  Diedemo.Theta = G.Player.Cdir_y;
  pMx = &G.Player.pSin_parts_ptr->Workm;
  Diedemo.Radius = 3000;
  Diedemo.Ctr = 0;
  Diedemo.P_radius = 0;
  Diedemo.Addpos = 8;
  Diedemo.Daddpos = 1;
  Diedemo.Prad = 16;
  Diedemo.pCutinfo = Cutinfo;
  pRcut = &Diedemo.Rcut;
  pRcut->View_p[1] = pMx->t[1] - 1000;
  pRcut->View_r[0] = pMx->t[0];
  pRcut->View_r[2] = pMx->t[2];
  pRcut->View_r[1] = pMx->t[1] - 300;
  Die_vcut_set();
  Die_enemy_set();
  Die_light_set();
  Spiral_move();
}

void Die_enemy_set(void) {
  ENEMY_WORK *pEm;
  ENEMY_WORK **ppEm;
  ENEMY_WORK *pPl;
  long *pPos;

  if (G.System_flg & SYS_TIME_UP || !((G.Option_flg & OPT_VIOLENCE_MASK) >> 3) || Die_pl_id == 15) {
    for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
      pEm = *ppEm;
      if (pEm->Be_flg & BE_ACTIVE) {
        pEm->Be_flg |= BE_NO_DRAW;
      }
    }
    G.Player.Be_flg |= BE_NO_DRAW;
    return;
  }
  for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
    pEm = *ppEm;
    if (pEm->Be_flg & BE_ACTIVE) {
      if (pEm->Type & 0xc400) {
        pEm->Be_flg |= BE_NO_DRAW;
      } else if (!(Diedemo.Free2 & 1)) {
        pPos = &G.Player.Pos_x;
        if (SquareRoot0((pPos[0] - pEm->Pos_x) * (pPos[0] - pEm->Pos_x) +
                        (pPos[2] - pEm->Pos_z) * (pPos[2] - pEm->Pos_z)) > 7200) {
          if (pEm->Id != 41) {
            pEm->Be_flg |= BE_NO_DRAW;
          }
        } else {
          pEm->Be_flg |= BE_NO_SCA;
        }
      } else {
        pPl = G.pEnemy[1];
        if (SquareRoot0((pPl->Pos_x - pEm->Pos_x) * (pPl->Pos_x - pEm->Pos_x) +
                        (pPl->Pos_z - pEm->Pos_z) * (pPl->Pos_z - pEm->Pos_z)) > 7200) {
          if (pEm->Id != 41) {
            pEm->Be_flg |= BE_NO_DRAW;
          }
        } else {
          pEm->Be_flg |= BE_NO_SCA;
        }
      }
    }
  }
  if (!(Diedemo.Free2 & 1)) {
    G.Player.pEnemy_ptr->Be_flg &= ~BE_NO_DRAW;
    G.Player.pEnemy_ptr->Be_flg |= BE_NO_SCA;
  } else {
    ((ENEMY_WORK *)G.pEnemy[1])->pEnemy_ptr->Be_flg &= ~BE_NO_DRAW;
    ((ENEMY_WORK *)G.pEnemy[1])->pEnemy_ptr->Be_flg |= BE_NO_SCA;
    G.Player.Be_flg |= BE_NO_DRAW;
    G.pEnemy[1]->Be_flg &= ~BE_NO_DRAW;
  }
}

void Die_light_set(void) {
  LIGHT_CUT_DATA *pLc;
  MATRIX *pM;
  RCUT *pRcut;

  pRcut = &Diedemo.Rcut;
  pLc = &G.pRoom->pLight[G.Cut_no];
  pM = &G.Player.pSin_parts_ptr->Workm;
  pLc->Pos[2][0] = pRcut->View_r[0] + 500;
  pLc->Pos[2][1] = pRcut->View_r[1] + 3000;
  pLc->Pos[2][2] = pRcut->View_r[2] + 500;
  pLc->Col[2][0] = 132;
  pLc->Col[2][1] = 132;
  pLc->Col[2][2] = 132;
  pLc->L[2] = 8000;
  pLc->Pos[0][0] = pM->t[0];
  pLc->Pos[0][1] = pM->t[1] - 300;
  pLc->Pos[0][2] = pM->t[2];
  pLc->Col[0][0] = 120;
  pLc->Col[0][1] = 120;
  pLc->Col[0][2] = 120;
  pLc->L[0] = 4000;
  pLc->Mode[0] = 0;
  pLc->Col[1][0] = 0;
  pLc->Col[1][1] = 0;
  pLc->Col[1][2] = 0;
}

void Die_vcut_set(void) {
  VCUT *pVcut;
  short Ctr1;

  pVcut = &Dievcut;
  for (Ctr1 = 0; Ctr1 < 4; Ctr1++) {
    pVcut->Xz[Ctr1][0] = 0;
    pVcut->Xz[Ctr1][1] = 0;
  }
  G.Cccut = pVcut;
}

void Die_move_pause(void) {
  if (!Diedemo.S_trans_flg) {
    Die_snd_trans(0xc68);
    Diedemo.S_trans_flg = 1;
  }
  Spiral_move();
  if (++Diedemo.Ctr > Diedemo.pCutinfo->Wait_ctr) {
    Diedemo.P_radius = 0;
    Diedemo.Prad = 0;
    Diedemo.Addpos = 0;
    Diedemo.Ctr = 0;
    Diedemo.Rno++;
  }
}

void Die_move_main(void) {
  extern ulong Die_bak_view;
  LIGHT_CUT_DATA *pLc;

  pLc = &G.pRoom->pLight[G.Cut_no];
  if (G.System_flg & SYS_EM_KILL) {
    if (Diedemo.Ctr >= 6 && Diedemo.Ctr < 10) {
      pLc->Col[2][0] = 255;
      pLc->Col[2][1] = 0;
      pLc->Col[2][2] = 0;
      pLc->L[2] = 20000;
    } else if (Diedemo.Ctr >= 10 && Diedemo.Ctr < 21) {
      pLc->Col[2][0] -= 12;
      pLc->Col[2][1] += 13;
      pLc->Col[2][2] += 13;
      pLc->L[2] -= 1200;
    }
  }
  if (!Diedemo.Ctr) {
    if ((G.System_flg & SYS_EM_KILL) && !Diedemo.S_trans_flg) {
      Die_snd_trans(0xc68);
      Diedemo.S_trans_flg = 1;
    }
    Die_spr_init();
  }
  Die_bak_view = View_get();
  View_fit(0);
  Die_spr_move();
  Spiral_move();
  if (++Diedemo.Ctr == 170) {
    Diedemo.Addpos = 10;
    Diedemo.Daddpos = 2;
    Diedemo.Prad = 16;
    Diedemo.Ctr = 0;
    Diedemo.Rno++;
  }
  pDiespr->Free = 1;
  pLc->Col[0][0] = 60;
  pLc->Col[0][1] = 60;
  pLc->Col[0][2] = 60;
}

void Die_move_out(void) {
  LIGHT_CUT_DATA *pLc;

  pLc = &G.pRoom->pLight[G.Cut_no];
  Die_spr_move();
  Spiral_move();
  if (++Diedemo.Ctr == 110) {
    Fade_set(0x200, 0x200, 7, 3);
  }
  if (Diedemo.Ctr > 162) {
    Diedemo.Rno++;
  }
  pLc->Col[0][0] -= pLc->Col[0][0] != 0;
  pLc->Col[0][1] -= pLc->Col[0][1] != 0;
  pLc->Col[0][2] -= pLc->Col[0][2] != 0;
  pLc->L[0] -= pLc->L[0] > 100 ? 100 : 0;
}

void Die_move_end(void) {
  extern ulong Die_bak_view;

  Diedemo.Rno = 0;
  G.System_flg &= ~SYS_EM_KILL;
  G.System_flg &= ~SYS_DIE_SPR;
  G.System_flg &= ~SYS_GAME;
  View_fit(Die_bak_view);
  Snd_sys_init2();
  Task_exit();
}

void Spiral_move(void) {
  RCUT *pRcut;
  DIEDEMO *pDiedemo;
  MATRIX *pMx;

  pDiedemo = &Diedemo;
  pRcut = &pDiedemo->Rcut;
  pDiedemo->Radius -= pDiedemo->P_radius;
  switch (pDiedemo->pCutinfo->R_obj) {
    case 0:
      if (!(pDiedemo->Free2 & 1)) {
        pMx = &G.Player.pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
      } else {
        pMx = &G.pEnemy[1]->pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
      }
      break;
    case 1:
      pMx = &G.Player.pEnemy_ptr->pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
      break;
  }
  pRcut->View_p[1] -= pDiedemo->Addpos;
  pDiedemo->Addpos += pDiedemo->Daddpos;
  pRcut->View_p[0] = pMx->t[0] + (pDiedemo->Radius * rcos(pDiedemo->Theta) >> 12);
  pRcut->View_p[2] = pMx->t[2] - (pDiedemo->Radius * rsin(pDiedemo->Theta) >> 12);
  pDiedemo->Theta = (pDiedemo->Theta - pDiedemo->Prad) & 0xfff;
  pRcut->View_r[0] += (pMx->t[0] - pRcut->View_r[0]) / 30;
  pRcut->View_r[2] += (pMx->t[2] - pRcut->View_r[2]) / 30;
  pRcut->View_r[1] += (-(pRcut->View_r[1] + 300) + pMx->t[1]) / 5;
  Set_view(pRcut->View_p, pRcut->View_r);
  SetGeomScreen(208);
  SetRotMatrix(&GsWSMATRIX);
  SetTransMatrix(&GsWSMATRIX);
}
