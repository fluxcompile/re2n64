#include "common/common.h"
#include "block0/pl_wep.h"

extern char Stick_th_p, Stick_th_m;
extern const GUN_AT_MOT_T Gun_at_mot_init;
extern void (*pl_mv05_t2_init[19])();
extern uchar Pl_weapon_kyan[19][3];
extern void (*pl_mv05_t2_spr[19])();
extern ATTACK_WEAPON_TBL Pl_weapon_tbl[18][3];
extern char Stick2_th_p, Stick2_th_m;
extern void (*Pl_wep_proc_tbl[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void Pl_gun_flare(ENEMY_WORK *pEm, PARTS_W *pP);

extern BOW_HIT_PARTS Pl_bow_hit_parts[];
extern long Ceiling;
ulong Bow_goto_parts_no(ENEMY_WORK *pTa, MATRIX *pM, BOW_HIT_PARTS *pBow_t);
ulong Pos_em_at_ck(VECTOR *pP, short Cdir_y, ATTACK_WORK *pAtw, ulong W_no);
uchar Tama_reload_ck(void);
void RotMatrix(SVECTOR *r, MATRIX *m);
void MulMatrix(MATRIX *m0, MATRIX *m1);
void MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);

void pl_mv05_w1_t3(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w1_t4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w1_t5(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w2_t1(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w2_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w2_t4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w3_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w4_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_mv05_w5_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);
void pl_w01_t2_init(void);
void pl_w09_t2_move(ENEMY_WORK *pEm);
void pl_w0a_t2_move(ENEMY_WORK *pEm);
void pl_w0b_t2_move(ENEMY_WORK *pEm);
void pl_w0d_t2_move(ENEMY_WORK *pEm);
void pl_w0e_t2_init(void);
void pl_w0e_t2_move(void);
void pl_w0f_t2_init(void);
void pl_w0f_t2_move(ENEMY_WORK *pEm);
void pl_w10_t2_init(void);
void pl_w10_t2_move(ENEMY_WORK *pEm);
void pl_w12_t2_move(ENEMY_WORK *pEm);

void pl_mv05_w0_t2();
void pl_mv05_w1_t0();
void pl_mv05_w1_t1();
void pl_mv05_w1_t2();
uchar Pl_weapon_rumble_tbl[18][6] = {
  {3, 5, 250, 0, 0, 0},
  {3, 5, 250, 0, 0, 0},
  {2, 1, 250, 180, 0, 15},
  {5, 7, 250, 250, 0, 11},
  {8, 8, 250, 200, 0, 16},
  {4, 9, 230, 230, 0, 8},
  {10, 8, 230, 180, 0, 20},
  {5, 7, 230, 200, 0, 7},
  {5, 7, 230, 200, 0, 7},
  {5, 7, 230, 200, 0, 7},
  {2, 4, 230, 0, 0, 0},
  {3, 6, 200, 0, 0, 0},
  {10, 8, 250, 200, 0, 15},
  {2, 1, 200, 150, 0, 20},
  {1, 5, 200, 200, 100, 20},
  {15, 15, 250, 250, 0, 20},
  {2, 1, 250, 200, 0, 40},
  {3, 5, 250, 0, 0, 0}
};
void (*Pl_wep_proc_tbl[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) = {
  pl_mv05_w0, pl_mv05_w1, pl_mv05_w1, pl_mv05_w4, pl_mv05_w1, pl_mv05_w1, pl_mv05_w1, pl_mv05_w1, pl_mv05_w1,
  pl_mv05_w1, pl_mv05_w1, pl_mv05_w1, pl_mv05_w1, pl_mv05_w3, pl_mv05_w2, pl_mv05_w2, pl_mv05_w1, pl_mv05_w5, pl_mv05_w1
};
uchar Gun_jtg_bit[5] = {255, 0, 1, 255, 2};
void (*pl_mv05_t2_init[19])() = {
  pl_w01_t2_init, pl_w02_t2_init, pl_w03_t2_init, pl_w04_t2_init, pl_w05_t2_init, pl_w06_t2_init, pl_w07_t2_init,
  pl_w08_t2_init, pl_w09_t2_init, pl_w0a_t2_init, pl_w0b_t2_init, pl_w0c_t2_init, pl_w0d_t2_init, pl_w0e_t2_init,
  pl_w0f_t2_init, pl_w10_t2_init, pl_w11_t2_init, pl_w12_t2_init, pl_w12_t2_init
};
void (*pl_mv05_t2_spr[19])() = {
  pl_w01_t2_move, pl_w02_t2_move, pl_w03_t2_move, pl_w04_t2_move, pl_w05_t2_move, pl_w06_t2_move, pl_w07_t2_move,
  pl_w08_t2_move, pl_w0b_t2_move, pl_w09_t2_move, pl_w0a_t2_move, pl_w0c_t2_move, pl_w0d_t2_move, pl_w0e_t2_move,
  pl_w0f_t2_move, pl_w10_t2_move, pl_w11_t2_move, pl_w12_t2_move, pl_w12_t2_move
};
void (*pl_mv05_w0_tbl[7])() = {pl_mv05_w1_t0, pl_mv05_w1_t1, pl_mv05_w0_t2, pl_mv05_w1_t3, pl_mv05_w2_t4, pl_mv05_w1_t5,
                               pl_mv05_w0_t6};
void (*pl_mv05_w1_tbl[6])() = {pl_mv05_w1_t0, pl_mv05_w1_t1, pl_mv05_w1_t2, pl_mv05_w1_t3, pl_mv05_w2_t4,
                               pl_mv05_w1_t5};
short Bow_Room509[4] = {-0x2260, -0x7148, 0x67E8, 0x64C8};
void (*pl_mv05_w2_tbl[6])() = {pl_mv05_w1_t0, pl_mv05_w2_t1, pl_mv05_w2_t2, pl_mv05_w1_t3, pl_mv05_w1_t4,
                               pl_mv05_w1_t5};
void (*pl_mv05_w3_tbl[6])() = {pl_mv05_w1_t0, pl_mv05_w2_t1, pl_mv05_w3_t2, pl_mv05_w1_t3, pl_mv05_w2_t4,
                               pl_mv05_w1_t5};
void (*pl_mv05_w4_tbl[6])() = {pl_mv05_w1_t0, pl_mv05_w1_t1, pl_mv05_w4_t2, pl_mv05_w1_t3, pl_mv05_w2_t4,
                               pl_mv05_w1_t5};
void (*pl_mv05_w5_tbl[6])() = {pl_mv05_w1_t0, pl_mv05_w2_t1, pl_mv05_w5_t2, pl_mv05_w1_t3, pl_mv05_w2_t4,
                               pl_mv05_w1_t5};

static inline void Ident_rot_set(short (*pM)[3]) {
  short *pd, *ps, *d, *s;
  long i, j;

  pd = pM[0];
  i = 2;
  ps = Ident_rot[0];
  do {
    d = pd;
    j = 2;
    s = ps;
    do {
      *d++ = *s++;
    } while (--j != -1);
    pd += 3;
    ps += 3;
  } while (--i != -1);
}

void Pl_weapon_rumble(ENEMY_WORK *pEm) {
  uchar *p = Pl_weapon_rumble_tbl[(uchar)(pEm->Type - 2)];

  Rumble_pulse(p[0], 0);
  Rumble_set(p[1], Pl_weapon_rumble_tbl[pEm->Type - 2][2], 0);
  Rumble_ramp(p[5], p[3], p[4], p[1]);
}

void pl_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.Status_flg |= STAT_PL_BUSY | STAT_STATUS_LOCK;
  Pl_wep_proc_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1](pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr,
                                                  G.Key);
  if (!pEm->Spd_x && (pEm->Routine_2 || !pEm->Hokan_flg)) {
    Foot_set_pl(pEm, 0, Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][pEm->Id & 1] >> 7);
  }
}

void pl_w01_t2_init(void) {
}

void pl_w02_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w03_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w04_t2_init(ENEMY_WORK *pEm) {
}

void pl_w05_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w06_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w07_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w08_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w09_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w0a_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w0b_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w0c_t2_init(ENEMY_WORK *pEm) {
  G.Room_player_flg &= ~ROOM_PL_SHOT;
  pl_bow_init(pEm, 0);
  pl_bow_init(pEm, 1);
  pl_bow_init(pEm, 2);
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w0d_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w0e_t2_init(void) {
}

void pl_w0f_t2_init(void) {
}

void pl_w10_t2_init(void) {
}

void pl_w11_t2_init(ENEMY_WORK *pEm) {
  Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
}

void pl_w12_t2_init(ENEMY_WORK *pEm) {
}

void pl_w01_t2_move(ENEMY_WORK *pEm) {
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w02_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 138;
    svec.vy = 615;
    svec.vz = 8;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0xe00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0xe00), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 3) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 350;
    svec.vy = 40;
    svec.vz = -15;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x0, 0x700), G.Player.Cdir_y + 0x514, pmat, &svec);
  }
}

void pl_w03_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 138;
    svec.vy = 615;
    svec.vz = 8;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0xe00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0xe00), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 3) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 160;
    svec.vy = 200;
    svec.vz = 60;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x0, 0x700), G.Player.Cdir_y + 0x514, pmat, &svec);
  }
}

void pl_w04_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1 || pEm->Move_cnt == 4 || pEm->Move_cnt == 7) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 120;
    svec.vy = 600;
    svec.vz = -138;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0xd00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0xd00), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 3 || pEm->Move_cnt == 6 || pEm->Move_cnt == 10) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 160;
    svec.vy = 200;
    svec.vz = 60;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x0, 0x700), G.Player.Cdir_y + 0x514, pmat, &svec);
  }
}

void pl_w05_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 110;
    svec.vy = 670;
    svec.vz = -10;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0x1400), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x1d00), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 4) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 330;
    svec.vy = 50;
    svec.vz = 0;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x0, 0x900), G.Player.Cdir_y + 0x694, pmat, &svec);
  }
}

void pl_w06_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 130;
    svec.vy = 900;
    svec.vz = -10;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0x1800), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2000), 0, pmat, &svec);
    svec.vy = 1100;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x2, 0x3000), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 4) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 330;
    svec.vy = 50;
    svec.vz = 0;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x0, 0x900), G.Player.Cdir_y + 0x694, pmat, &svec);
  }
  G.Status_flg &= ~STAT_PL_BUSY;
}

void pl_w07_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  MATRIX *pmat;
  PARTS_W *pParts;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 150;
    svec.vy = 1300;
    svec.vz = 0;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x1d00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x4, 0x1000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0x1800), 0, pmat, &svec);
    svec.vy = 1800;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xe, 0x1000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x2, 0x5000), 0, pmat, &svec);
    svec.vy = 2300;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xe, 0x1d00), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 26) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 184;
    svec.vy = 558;
    svec.vz = -80;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0xd00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x2, 0x900), G.Player.Cdir_y + 1300, pmat, &svec);
  }
  if (pEm->Move_cnt == 27) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 184;
    svec.vy = 538;
    svec.vz = -80;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0xd00), 0, &pParts[11].Workm, &svec);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w08_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  MATRIX *pmat;
  PARTS_W *pParts;

  if (pEm->Move_cnt == 1) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 780;
    svec.vy = 1330;
    svec.vz = 0;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x4, 0x1600), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x5, 0x4000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0x1600), 0, pmat, &svec);
    svec.vx = 959;
    svec.vy = 1630;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xe, 0xe00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x4, 0x1800), 0, pmat, &svec);
    svec.vx = 1253;
    svec.vy = 2130;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xe, 0x1600), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x3, 0x5900), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x4, 0x1a00), 0, pmat, &svec);
    svec.vx = 1606;
    svec.vy = 2730;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xe, 0x2000), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 5) {
    pmat = (MATRIX *)pEm->pSin_parts_ptr;
    svec.vx = 184;
    svec.vy = 558;
    svec.vz = -80;
    pmat = &((PARTS_W *)pmat)[11].Workm;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0xd00), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0x2, 0x900), G.Player.Cdir_y + 1300, pmat, &svec);
  }
  if (pEm->Move_cnt == 6) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 184;
    svec.vy = 538;
    svec.vz = -80;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0xd00), 0, &pParts[11].Workm, &svec);
  }
  G.Status_flg &= ~STAT_PL_BUSY;
}

void pl_w0b_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  short Spd[2][3] = {{0, -120, -240}, {250, 200, 150}};
  MATRIX *pmat;
  PARTS_W *pParts;
  uchar k;
  uchar n;
  ulong c;

  if (pEm->Move_cnt == 1) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 120;
    svec.vy = 1200;
    svec.vz = 0;
    k = G.Player.Status_flg >> 15;
    pmat = &pParts[11].Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2000), 0, pmat, &svec);
    n = Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0xa00), pEm->Cdir_y, pmat, &svec);
    if (n < 0xff) {
      Esp[n].Add_x = -10;
      Esp[n].Speed_x = Spd[k][0];
      Esp[n].Speed_y = 600;
      Esp[n].Speed_z = 0;
    }
    n = Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0xa00), pEm->Cdir_y, pmat, &svec);
    if (n < 0xff) {
      Esp[n].Add_x = -20;
      Esp[n].Speed_x = Spd[k][1];
      Esp[n].Speed_y = 400;
      Esp[n].Speed_z = 100;
    }
    n = Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0xa00), pEm->Cdir_y, pmat, &svec);
    if (n < 0xff) {
      Esp[n].Add_x = -20;
      Esp[n].Speed_x = Spd[k][1];
      Esp[n].Speed_y = 400;
      Esp[n].Speed_z = -100;
    }
    n = Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0xa00), pEm->Cdir_y, pmat, &svec);
    if (n < 0xff) {
      Esp[n].Add_x = -40;
      Esp[n].Speed_x = Spd[k][2];
      Esp[n].Speed_y = 250;
      Esp[n].Speed_z = 50;
    }
    n = Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0xa00), pEm->Cdir_y, pmat, &svec);
    if (n < 0xff) {
      Esp[n].Add_x = -40;
      Esp[n].Speed_x = Spd[k][2];
      Esp[n].Speed_y = 250;
      Esp[n].Speed_z = -50;
    }
  }
  if (pEm->Move_cnt == 8 && !Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  c = pEm->Move_no == PL_GUN_MOT_FIRE_UP ? 9 : 10;
  if (pEm->Move_cnt == c) {
    G_rot_st(pEm);
    Rumble_pulse(3, 0);
    Rumble_set(5, 150, 17);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w09_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  MATRIX *pmat;
  PARTS_W *pParts;
  ulong Cnt;

  if (pEm->Move_cnt == 1) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 120;
    svec.vy = 1200;
    svec.vz = 0;
    pmat = &pParts[11].Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0x1000), pEm->Cdir_y, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x1200), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 8 && !Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  if (pEm->Move_no == PL_GUN_MOT_FIRE_UP) {
    Cnt = 9;
  } else {
    Cnt = 10;
  }
  if (pEm->Move_cnt == Cnt) {
    G_rot_st(pEm);
    Rumble_pulse(3, 0);
    Rumble_set(5, 150, 17);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w0a_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  MATRIX *pmat;
  PARTS_W *pParts;
  ulong Cnt;

  if (pEm->Move_cnt == 1) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 120;
    svec.vy = 1200;
    svec.vz = 0;
    pmat = &pParts[11].Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0xc, 0x1000), pEm->Cdir_y, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0x8, 0x1200), 0, pmat, &svec);
  }
  if (pEm->Move_cnt == 8 && !Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  if (pEm->Move_no == PL_GUN_MOT_FIRE_UP) {
    Cnt = 9;
  } else {
    Cnt = 10;
  }
  if (pEm->Move_cnt == Cnt) {
    G_rot_st(pEm);
    Rumble_pulse(3, 0);
    Rumble_set(5, 150, 17);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w0c_t2_move(ENEMY_WORK *pEm) {
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
}

void pl_w0d_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  SVECTOR sdir;
  MATRIX *pmat;

  if (pEm->Move_cnt == 2) {
    pmat = &pEm->pSin_parts_ptr[11].Workm;
    svec.vx = 130;
    svec.vy = 730;
    svec.vz = 0;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x1000), 0, pmat, &svec);
    svec.vy = 280;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x4, 0x1000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x6, 0x1000), pEm->Cdir_y + 0x800, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0xc00), 0, pmat, &svec);
    svec.vy = 830;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0x1000), 0, pmat, &svec);
    svec.vy = 910;
    sdir.vx = 0;
    sdir.vy = 0;
    sdir.vz = 0x400;
    Esp_call3D(ESP_BIT(ESP_MUZZLE, 0x7, 0x3000), 0, pmat, &svec, &sdir);
  }
}

void pl_w0e_t2_move(void) {
}

void pl_w0f_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  MATRIX *pmat;
  PARTS_W *pParts;

  if (pEm->Move_cnt % 3 == 1) {
    pParts = pEm->pSin_parts_ptr + 11;
    svec.vx = 70;
    svec.vy = 1000;
    if (G.Player.Id >= 4) {
      svec.vz = -100;
    } else {
      svec.vz = -60;
    }
    pmat = &pParts->Workm;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x1, 0x1000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0x1000), 0, pmat, &svec);
    Pl_weapon_rumble(pEm);
  }
  if (pEm->Move_cnt % 6 == 1) {
    pParts = pEm->pSin_parts_ptr + 11;
    svec.vx = 170;
    svec.vy = 280;
    svec.vz = 80;
    Esp_call(ESP_BIT(ESP_SHELL, 0x1, 0x900), G.Player.Cdir_y + 1200, &pParts->Workm, &svec);
  }
}

void pl_w10_t2_move(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  SVECTOR svec;

  if (pEm->Move_cnt % 3 == 1) {
    pParts = pEm->pSin_parts_ptr;
    svec.vx = 150;
    svec.vy = 1200;
    svec.vz = 0;
    Esp_call(ESP_BIT(ESP_SMOKE, 0x1d, 0x1200), G.Player.Cdir_y, &pParts[0xb].Workm, &svec);
    Game.Plight_flg = PLIGHT_ON;
  }
  if (pEm->Move_cnt == 1) {
    Snd_se_stad(SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->pSin_parts_ptr[0xb].Pos_x);
    Pl_weapon_rumble(pEm);
  }
  if (pEm->Move_cnt == 11) {
    Snd_se_stad(SE_BIT(SE_ARMS, 11, SE_3D), (VECTOR *)&pEm->pSin_parts_ptr[0xb].Pos_x);
  }
}

void pl_w11_t2_move(ENEMY_WORK *pEm) {
  MATRIX *pmat;
  SVECTOR svec;

  if (pEm->Move_cnt == 1) {
    pmat = &pEm->pSin_parts_ptr[0xb].Workm;
    svec.vx = 0;
    svec.vy = 1100;
    svec.vz = 0;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x2000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SHELL, 0xd, 0x1000), pEm->Cdir_y, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0x1a00), 0, pmat, &svec);
    svec.vx = 300;
    svec.vy = -900;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xa, 0x1500), 0, pmat, &svec);
  }
}

void pl_w12_t2_move(ENEMY_WORK *pEm) {
  SVECTOR svec;
  SVECTOR sdir;
  MATRIX *pmat;
  PARTS_W *pP;

  if (pEm->Move_cnt % 3 == 1) {
    pmat = &pEm->pSin_parts_ptr[11].Workm;
    svec.vx = -200;
    svec.vy = 1230;
    svec.vz = 0;
    sdir.vx = 0;
    sdir.vy = -200;
    sdir.vz = 1024;
    Esp_call(ESP_BIT(ESP_MUZZLE, 0x0, 0x1000), 0, pmat, &svec);
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0xa00), 0, pmat, &svec);
    svec.vx = -150;
    svec.vy = 1490;
    Esp_call3D(ESP_BIT(ESP_MUZZLE, 0x7, 0x5000), 0, pmat, &svec, &sdir);
    Pl_weapon_rumble(pEm);
  }
  if (pEm->Move_cnt % 6 == 1) {
    pP = &pEm->pSin_parts_ptr[11];
    svec.vx = -200;
    svec.vy = 400;
    svec.vz = 0;
    Esp_call(ESP_BIT(ESP_SMOKE, 0xc, 0x1200), 0, &pP->Workm, &svec);
    if (pEm->Move_cnt % 6 == 1) {
      pP = pEm->pSin_parts_ptr;
      svec.vx = -200;
      svec.vy = 130;
      svec.vz = 20;
      Esp_call(ESP_BIT(ESP_SHELL, 0x1, 0xa00), G.Player.Cdir_y + 0xa00 + (Rnd() % 10) * 20, &pP[11].Workm, &svec);
    }
  }
}

void pl_mv05_w1_t3(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  SVECTOR Sv;
  PARTS_W *pP;
  long Stick;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    SET_MOTION(pEm, PL_W_MOT_AIM, 1, 15, 0);
  }
  if (pEm->Water) {
    pP = pEm->pSin_parts_ptr;
    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    if (pEm->Water < pP[11].Workm.t[1] + 300) {
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
    }
    pP = pEm->pSin_parts_ptr;
    if (pEm->Water < pP[14].Workm.t[1] + 300) {
      Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
    }
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 64;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 64;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(16))) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
    pEm->Neck_flg &= ~NECK_FORWARD;
    G.Status_flg &= ~STAT_PL_BUSY;
  }
}

void pl_mv05_w2_t4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  SVECTOR Sv;
  PARTS_W *pP;

  if (pEm->Routine_3 == 0) {
    pEm->Routine_3 = 1;
    SET_MOTION(pEm, PL_GUN_MOT_RELOAD, 0, 7, 0);
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
  if ((*pEm->pNow_seq & SEQF_W_MAG_OUT) && (pEm->Status_flg & ACT_MAG_LOADED)) {
    if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_COLT_SAA) {
      pP = pEm->pSin_parts_ptr;
      Sv.vx = 100;
      Sv.vy = 220;
      Sv.vz = 0;
      Esp_call(ESP_BIT(ESP_SHELL, 0x7, 0x800), pEm->Cdir_y, &pP[11].Workm, &Sv);
    } else {
      Mag_set(pEm);
    }
    pEm->Status_flg &= ~ACT_MAG_LOADED;
  }
  if (*pEm->pNow_seq & SEQF_W_MAG_IN) {
    Tama_reload();
    pEm->Status_flg |= ACT_MAG_LOADED;
  }
}

void pl_mv05_w1_t5(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  ENEMY_WORK *pTa;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pl_mv05_sub(pEm);
      pTa = pEm->pEnemy_ptr;
      if (pTa == pEm) {
        SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
        return;
      }
      SET_MOTION(pEm, PL_W_MOT_AIM, 3, 15, 0);
      pEm->Timer3 = 12;
    case 1:
      pTa = pEm->pEnemy_ptr;
      if (pTa != pEm) {
        Goto00(pEm, pTa->Pos_x, pTa->Pos_z, 216);
      }
      if (!Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 16)) {
        SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      }
      if (--pEm->Timer3 == -1) {
        SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      }
      break;
  }
}

void pl_mv05_sub(ENEMY_WORK *pEm) {
  ulong i;
  ulong Max;
  ulong No;
  ulong Num;
  ulong Ok;
  ulong Mok;
  ulong W_num;
  ulong Flg;
  ENEMY_WORK *pE;
  VECTOR V;

  No = 2;
  Num = 0;
  Ok = 0;
  Max = G.Enemy_num;
  i = Max;
  Mok = 0;
  if (!Max) {
    pEm->pEnemy_ptr = pEm;
    return;
  }
  do {
    pE = G.pEnemy[No];
    if (pE->Be_flg & BE_ACTIVE) {
      Num++;
      if (pEm->pEnemy_ptr == pE) {
        break;
      }
    }
    i--;
    No++;
  } while (i);
  W_num = No;
  No = W_num + 1;
  if (Max == Num) {
    No = 2;
  }
  i = Max;
  do {
    pE = G.pEnemy[No];
    if (pE->Be_flg & BE_ACTIVE) {
      V.vx = pE->Atd[0].X;
      V.vy = pE->pSin_parts_ptr[pEm->Neck_no].Workm.t[1];
      V.vz = pE->Atd[0].Z;
      Flg = 0;
      if (pE->Life >= 0 && !Goto00_ck(pEm, pE->Pos_x, pE->Pos_z, 0x400)) {
        Flg = !Sca_ck_line((VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &V, 0x80, 1);
      }
      if (Flg && !(pE->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
        Mok = Ok;
        Ok = No;
      }
    }
    if (&G.pEnemy[No] == G.ppEnemy_end) {
      No = 2;
    } else {
      No++;
    }
    i--;
  } while (i);
  if (!Ok) {
    pEm->pEnemy_ptr = pEm;
    return;
  }
  if (W_num == Ok && Mok) {
    Ok = Mok;
  }
  pEm->pEnemy_ptr = G.pEnemy[Ok];
}

uchar pl_bow_init(ENEMY_WORK *pEm, ulong No) {
  PARTS_W *pP_ptr;
  PARTS_W *pO;
  PARTS_W *pW;
  ulong i;
  ulong j;

  pP_ptr = pEm->pSin_parts_ptr + 20;
  pW = pEm->pSin_parts_ptr + 11;
  i = 6;
  j = 0;
  do {
    if (BOW_FP(pP_ptr)->R_0 == 255) {
      BOW_FP(pP_ptr)->R_0 = 0;
      pP_ptr->Be_flg = 1;
      pP_ptr[1].Be_flg = 1;
      pP_ptr->Pos_x = 200;
      pP_ptr->Pos_y = 912;
      pP_ptr->Pos_z = 0;
      if (No == 1) {
        pP_ptr->Pos_z = 100;
      }
      if (No == 2) {
        pP_ptr->Pos_z = -100;
      }
      Ident_rot_set(pP_ptr->M);
      CompM(pP_ptr->pSuper, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
      pP_ptr->Rot_y = pEm->Cdir_y;
      pO = pEm->pSin_parts_ptr + 11;
      pP_ptr->Be_flg = 1;
      pP_ptr->pSuper = &pO->Workm;
      pP_ptr->pOya_parts = &pO->Be_flg;
      pW->Timer0 = j;
      return 1;
    }
    pP_ptr += 2;
    j++;
  } while (--i);
  if (++pW->Timer0 > 2) {
    pW->Timer0 = 0;
  }
  pP_ptr = &pEm->pSin_parts_ptr[pW->Timer0 * 2 + 20];
  BOW_FP(pP_ptr)->R_0 = 0;
  pP_ptr->Be_flg = 1;
  pP_ptr[1].Be_flg = 1;
  pP_ptr->Rot_y = pEm->Cdir_y;
  pO = pEm->pSin_parts_ptr + 11;
  pP_ptr->Be_flg = 1;
  pP_ptr->pSuper = &pO->Workm;
  pP_ptr->pOya_parts = &pO->Be_flg;
  pP_ptr->Be_flg |= PARTS_DETACH;
  Ident_rot_set(pP_ptr->M);
  pP_ptr->Pos_x = 200;
  pP_ptr->Pos_y = 912;
  pP_ptr->Pos_z = 0;
  if (No == 1) {
    pP_ptr->Pos_z = 100;
  }
  if (No == 2) {
    pP_ptr->Pos_z = -100;
  }
  CompM(pP_ptr->pSuper, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
  return 0;
}

long pl_bow_clr(ENEMY_WORK *pEm) {
  PARTS_W *pP;
  PARTS_W *pP2;
  long n;

  pP = &pEm->pSin_parts_ptr[20];
  for (n = 6; n != 0; n--) {
    BOW_FP(pP)->R_0 = 0xff;
    pP->Be_flg = 0;
    pP[1].Be_flg = 0;
    Ident_rot_set(pP->M);
    CompM(pP->pSuper, (MATRIX *)pP->M, &pP->Workm);
    pP->Rot_y = pEm->Cdir_y;
    pP2 = pEm->pSin_parts_ptr;
    pP->pSuper = &pP2[11].Workm;
    pP2 += 11;
    pP->pOya_parts = (ulong *)pP2;
    pP += 2;
  }
  pP2 = pEm->pSin_parts_ptr;
  pP2[11].Timer0 = 0;
  return 0;
}

ENEMY_WORK *Bow_Lim_dir_ck(VECTOR *pV, short Cdir_y, ulong Lim, short Dir) {
  GLOBAL *pG;
  ENEMY_WORK **ppEm;
  long x;
  long z;
  long CkDir;
  ulong L_max;
  ulong L;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;

  pG = &G;
  pLm = 0;
  if (!pG->Enemy_num) {
    return pG->pEm;
  }
  L_max = Lim;
  ppEm = &G.pEnemy[2];
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE) || (pAem->Type & (TYPE_NO_TARGET | TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      continue;
    }
    x = pV->vx - pAem->Pos_x;
    z = pV->vz - pAem->Pos_z;
    L = SquareRoot0(x * x + z * z);
    CkDir = Direction_ck(pV->vx, pV->vz, pAem->Pos_x, pAem->Pos_z);
    if (pAem->Life >= 0 && !Goto_pro(CkDir, Cdir_y, Dir, (short *)&x) && L < L_max) {
      L_max = L;
      pLm = pAem;
    }
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  if (pLm) {
    return pLm;
  }
  return G.pEm;
}

void pl_bow(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;
  PARTS_W *pP;
  PARTS_W *pO;
  ulong i = 6;
  SVECTOR Sv;
  SVECTOR Spd;
  MATRIX M;
  uchar Ck = 1;
  SVECTOR Ts;
  SVECTOR Ps;
  SVECTOR Rot;
  SVECTOR Rot0;
  short Dy;
  short Water;
  ulong P_no;
  ENEMY_WORK *pTa;
  ATTACK_WORK Aw = {-500, 0, 375, 25};
  ulong L;
  MATRIX *pM;
  short Sz;

  pP_ptr = pEm->pSin_parts_ptr + 20;
  Sz = 0x1000;
  for (; i != 0; i--) {
    if (BOW_FP(pP_ptr)->R_0 == 255) {
      pP_ptr += 2;
      continue;
    }
    switch (BOW_FP(pP_ptr)->R_0) {
      case 0:
        pP_ptr->Be_flg |= (PARTS_CULL | PARTS_DETACH);
        BOW_FP(pP_ptr)->R_0 = 1;
        pP_ptr[1].Be_flg |= PARTS_CULL;
        pP_ptr->Be_flg |= PARTS_SCALE;
        pP_ptr->Size_x = Sz;
        pP_ptr->Size_y = 0x2000;
        pP_ptr->Size_z = Sz;
        pP_ptr[1].Size_x = Sz;
        pP_ptr[1].Size_z = Sz;
        pP_ptr[1].Size_y = 0x2000;
        pP_ptr->Timer0 = 10;
        pP_ptr->Timer1 = 0;
        pP_ptr->Timer2 = 0;
        pP_ptr[1].Be_flg |= PARTS_SCALE;
        Sv.vx = 0;
        Sv.vz = 20 - (Rnd() & 1) * 40;
        if (pP_ptr->Pos_z == -100) {
          Sv.vx = 100;
          Sv.vz = 30 - (Rnd() & 1) * 60;
        }
        if (pP_ptr->Pos_z == 100) {
          Sv.vx = -100;
          Sv.vz = 30 - (Rnd() & 1) * 60;
        }
        Sv.vy = 0;
        RotMatrix(&Sv, &M);
        MulMatrix(&pP_ptr->Workm, &M);
        Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 200, 0x2000, 0);
        if (Ground_in_flg) {
          BOW_FP(pP_ptr)->R_0 = 2;
          return;
        }
        Ck = 0;
      case 1:
        Sv.vx = 0;
        Sv.vy = 800;
        Sv.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Spd);
        pP_ptr->Workm.t[0] += Spd.vx;
        pP_ptr->Workm.t[1] += Spd.vy;
        pP_ptr->Workm.t[2] += Spd.vz;
        if (!Ck) {
          pP_ptr->Workm.t[0] -= Spd.vx;
          pP_ptr->Workm.t[1] -= Spd.vy;
          pP_ptr->Workm.t[2] -= Spd.vz;
        }
        Bow_3D(&Spd, &Rot0);
        BOW_FP(pP_ptr)->Dir_y = Rot0.vy;
        if (!pP_ptr->Pos_z) {
          pTa = Bow_Lim_dir_ck((VECTOR *)pP_ptr->Workm.t, Rot0.vy, 10000, 800);
        } else {
          pTa = Bow_Lim_dir_ck((VECTOR *)pP_ptr->Workm.t, Rot0.vy, 3000, 800);
        }
        P_no = Bow_goto_parts_no(pTa, &pP_ptr->Workm, Pl_bow_hit_parts) & 0xffff;
        pP = &pTa->pSin_parts_ptr[P_no];
        Ts.vx = (pP->Workm.t[0] - pP_ptr->Workm.t[0]) >> 3;
        Ts.vy = (pP->Workm.t[1] - pP_ptr->Workm.t[1]) >> 3;
        Ts.vz = (pP->Workm.t[2] - pP_ptr->Workm.t[2]) >> 3;
        Bow_3D(&Ts, &Rot);
        if (pTa != pEm && pP_ptr->Timer0) {
          short *pDy = &Dy;
          Goto_pro(Rot.vy, Rot0.vy, 24, pDy);
          Rot0.vy = Dy;
          Goto_pro(Rot.vz, Rot0.vz, 64, pDy);
          Rot0.vz = Dy;
          RotMatrix(&Rot0, &pP_ptr->Workm);
          pP_ptr->Timer0--;
        }
        Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 100, 0x2000, 0);
        if (Ground_in_flg) {
          BOW_FP(pP_ptr)->R_0 = 2;
        }
        if (pP_ptr->Workm.t[1] < Ceiling) {
          BOW_FP(pP_ptr)->R_0 = 2;
        }
        if (pP_ptr->Workm.t[0] < -30000 || pP_ptr->Workm.t[0] > 30000) {
          BOW_FP(pP_ptr)->R_0 = 2;
          pP_ptr->Timer1 = 1;
        }
        if (pP_ptr->Workm.t[1] < -30000 || pP_ptr->Workm.t[1] > 30000) {
          BOW_FP(pP_ptr)->R_0 = 2;
          pP_ptr->Timer1 = 1;
        }
        if (pP_ptr->Workm.t[2] < -30000 || pP_ptr->Workm.t[2] > 30000) {
          BOW_FP(pP_ptr)->R_0 = 2;
          pP_ptr->Timer1 = 1;
        }
        BOW_FP(pP_ptr)->pAe = (ENEMY_WORK *)Pos_em_at_ck((VECTOR *)pP_ptr->Workm.t, pP_ptr->Rot_y, &Aw, 12);
        if (BOW_FP(pP_ptr)->pAe) {
          P_no = Bow_goto_parts_no(BOW_FP(pP_ptr)->pAe, &pP_ptr->Workm, Pl_bow_hit_parts) & 0xffff;
        }
        Water = Water_ck(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2]);
        if (Water) {
          if (Water < pP_ptr->Workm.t[1]) {
            Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 2 + 0x418), Rot0.vy + 0x800, &pP_ptr->Workm, 0);
            Sv.vy = 200;
            Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 2 + 0x418), Rot0.vy + 0x800, &pP_ptr->Workm, &Sv);
            Sv.vy = 400;
            Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 2 + 0x418), Rot0.vy + 0x800, &pP_ptr->Workm, &Sv);
            Sv.vy = 600;
            Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 2 + 0x418), Rot0.vy + 0x800, &pP_ptr->Workm, &Sv);
          }
          if (!pP_ptr->Timer2 && Water < pP_ptr->Workm.t[1]) {
            pP_ptr->Timer2 = 1;
            Sv.vx = pP_ptr->Workm.t[0];
            Sv.vy = Water;
            Sv.vz = pP_ptr->Workm.t[2];
            Esp_call(ESP_BIT(ESP_SPLASH, 0x5, Rnd() * 2 + 0x418), 0, &GsIDMATRIX, &Sv);
          }
        }
        if (BOW_FP(pP_ptr)->pAe) {
          BOW_FP(pP_ptr)->R_0 = 5;
          BOW_FP(pP_ptr)->Hit_no = P_no;
          BOW_FP(pP_ptr)->pAe->pDamage_work = pP_ptr;
          if (BOW_FP(pP_ptr)->pAe->Id == EM_CROW) {
            BOW_FP(pP_ptr)->pAe->Spd_x = Spd.vx;
            BOW_FP(pP_ptr)->pAe->Spd_y = Spd.vy;
            BOW_FP(pP_ptr)->pAe->Spd_z = Spd.vz;
          }
        }
        break;
      case 2:
        pP_ptr->Be_flg &= ~PARTS_SCALE;
        pP_ptr[1].Be_flg &= ~PARTS_SCALE;
        if (!pP_ptr->Timer1) {
          Snd_se_stad(SE_BIT(SE_ARMS, 10, SE_3D), (VECTOR *)pP_ptr->Workm.t);
        }
        pP_ptr->Timer0 = 20;
        BOW_FP(pP_ptr)->R_0 = 3;
        pP_ptr->Timer1 = -1;
        pP_ptr[1].Be_flg = 0;
        pP_ptr->Timer3 = pP_ptr->Workm.t[1];
        Sv.vx = 0;
        Sv.vy = 400;
        Sv.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Spd);
        Sv.vx = pP_ptr->Workm.t[0] += Spd.vx;
        Sv.vy = pP_ptr->Workm.t[1] += Spd.vy;
        Sv.vz = pP_ptr->Workm.t[2] += Spd.vz;
      case 3:
        Sv.vx = 0;
        Sv.vy = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
        Sv.vz = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
        RotMatrix(&Sv, &M);
        MulMatrix0(&pP_ptr->Workm, &M, &pP_ptr->Workm);
        pP_ptr->Timer1 *= -1;
        if (--pP_ptr->Timer0 == -1) {
          BOW_FP(pP_ptr)->R_0 = 4;
        }
        if (G.Stage_no == 4 && G.Room_no == 9 && !Hani_ck((VECTOR *)pP_ptr->Workm.t, Bow_Room509)) {
          pP_ptr->Workm.t[1] -= 180;
        }
        break;
      case 4:
        pP_ptr->Be_flg = 0;
        pP_ptr[1].Be_flg = 0;
        BOW_FP(pP_ptr)->R_0 = 255;
        pO = pEm->pSin_parts_ptr + 11;
        pP_ptr->pSuper = &pO->Workm;
        pP_ptr->pOya_parts = &pO->Be_flg;
        pP_ptr->Be_flg |= PARTS_DETACH;
        pP_ptr->Pos_x = 200;
        pP_ptr->Pos_y = 0x390;
        pP_ptr->Pos_z = 0;
        break;
      case 5:
        pP_ptr->Be_flg &= ~PARTS_SCALE;
        pP_ptr->Timer0 = 75;
        pP_ptr[1].Be_flg &= ~PARTS_SCALE;
        if (BOW_FP(pP_ptr)->pAe->Id == EM_G5 || BOW_FP(pP_ptr)->pAe->Id == EM_ALLIGATOR) {
          pP_ptr->Timer0 = 10;
        }
        BOW_FP(pP_ptr)->R_0 = 6;
        pP_ptr->Timer1 = -1;
        pP_ptr->Timer3 = pP_ptr->Workm.t[1];
        pP = &BOW_FP(pP_ptr)->pAe->pSin_parts_ptr[BOW_FP(pP_ptr)->Hit_no];
        Ts.vx = pP->Workm.t[0] - pP_ptr->Workm.t[0];
        Ts.vy = pP->Workm.t[1] - pP_ptr->Workm.t[1];
        Ts.vz = pP->Workm.t[2] - pP_ptr->Workm.t[2];
        Bow_3D(&Ts, &Rot);
        RotMatrix(&Rot, &pP_ptr->Workm);
        L = SquareRoot0(Ts.vx * Ts.vx + Ts.vz * Ts.vz);
        L = SquareRoot0(L * L + Ts.vy * Ts.vy);
        Sv.vx = 0;
        Sv.vy = (L >> 2) * 3;
        Sv.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Spd);
        pP_ptr->Workm.t[0] += Spd.vx;
        pP_ptr->Workm.t[1] += Spd.vy;
        pP_ptr->Workm.t[2] += Spd.vz;
        Snd_se_stad(SE_BIT(SE_ARMS, 15, SE_3D), (VECTOR *)pP_ptr->Workm.t);
        pO = &BOW_FP(pP_ptr)->pAe->pSin_parts_ptr[BOW_FP(pP_ptr)->Hit_no];
        pM = (MATRIX *)pP_ptr->M;
        MulLMatrix(&pO->Workm, &pP_ptr->Workm, pM);
        pP_ptr->pSuper = &pO->Workm;
        pP_ptr->pOya_parts = &pO->Be_flg;
        pP_ptr->Be_flg &= ~PARTS_DETACH;
        if (!(BOW_FP(pP_ptr)->pAe->Be_flg & BE_NO_BLOOD)) {
          pO = &BOW_FP(pP_ptr)->pAe->pSin_parts_ptr[BOW_FP(pP_ptr)->Hit_no];
          Sv.vx = pP_ptr->Pos_x;
          Sv.vy = pP_ptr->Pos_y;
          Sv.vz = pP_ptr->Pos_z;
          Esp_call(ESP_BIT(ESP_BLOOD, BOW_FP(pP_ptr)->pAe->Be_flg >> 19 & 0x18, 0x1bb8), BOW_FP(pP_ptr)->Dir_y - 0x800,
                   &pO->Workm,
                   &Sv);
        }
      case 6:
        if (--pP_ptr->Timer0 == -1) {
          BOW_FP(pP_ptr)->R_0 = 4;
        }
        if (!(pP_ptr->Timer0 & 3) && !((BOW_FP(pP_ptr)->pAe)->Be_flg & BE_NO_BLOOD)) {
          pO = &(BOW_FP(pP_ptr)->pAe)->pSin_parts_ptr[BOW_FP(pP_ptr)->Hit_no];
          Sv.vx = pP_ptr->Pos_x;
          Sv.vy = pP_ptr->Pos_y;
          Sv.vz = pP_ptr->Pos_z;
          Esp_call(ESP_BIT(ESP_BLOOD, BOW_FP(pP_ptr)->pAe->Be_flg >> 19 & 0x18, (Rnd() + 0x200) * 2),
                   BOW_FP(pP_ptr)->Dir_y - 0x800, &pO->Workm, &Sv);
        }
    }
    pP_ptr += 2;
  }
}

long Goto_pro(short Tdir, short Pdir, short Add_dir, short *pDir) {
  if (((ushort)(Add_dir + (Tdir - Pdir)) & 0xfff) < Add_dir * 2) {
    *pDir = Tdir;
    return 0;
  }
  Pdir = ((ushort)(Add_dir + (Tdir - Pdir)) & 0xfff) > 0x800 ? Pdir - Add_dir : Pdir - Add_dir + (Add_dir << 1);
  *pDir = Pdir;
  return 1;
}

void Bow_3D(SVECTOR *pTs, SVECTOR *pRot) {
  short Dir0;
  short Dir1;

  Dir0 = Rot_3D(pTs->vx, pTs->vz);
  Dir1 = Rot_3D(SquareRoot0(pTs->vx * pTs->vx + pTs->vz * pTs->vz), -pTs->vy);
  pRot->vx = 0;
  pRot->vy = Dir0;
  pRot->vz = (Dir1 - 0x400) & 0xfff;
}

long Rot_3D(long Vx, long Vz) {
  long Kakudo;

  Kakudo = 0x400;
  if (Vz > 0) {
    Kakudo = 0xc00;
  }
  if (Vx) {
    Kakudo = catan((Vz << 12) / Vx);
    return ((Vx < 0 ? 0x800 : 0x1000) - Kakudo) & 0xfff;
  }
  return Kakudo;
}

static inline void Em_damage_part(ENEMY_WORK *pLm, VECTOR *pP, ulong W_no, uchar Dno) {
  long Dy;

  pLm->Damage_no = Dno;
  if (W_no & 0x20000) {
    Dy = pLm->Atd[0].Ofs_y >> 1;
    if (pLm->Pos_y + Dy < pP->vy) {
      pLm->Damage_no = 0;
    }
    if ((pLm->Be_flg & BE_JTG_HIGH) && pP->vy < pLm->Pos_y + Dy * 2 + Dy) {
      pLm->Damage_no = 2;
    }
  }
}

static inline void Em_damage_set(ENEMY_WORK *pLm, VECTOR *pP, ulong W_no, ulong Off, ATTACK_WEAPON_EM *pAwe,
                                 long Flr_ck, uchar Dno) {
  long Dir;

  Em_damage_part(pLm, pP, W_no, Dno);
  if (Flr_ck && (W_no & 0x40000) && pLm->nFloor == G.pEm->nFloor) {
    pLm->Damage_no = 0;
  }
  pLm->Routine_1 = W_no;
  pLm->Damage_no += Off * 3;
  pLm->Damage_cnt &= DAMAGE_LOCK;
  pLm->Damage_cnt |= (pAwe->SubDamage >> 9) & 0x7f;
  Dir = Direction_ck(pP->vx, pP->vz, pLm->Pos_x, pLm->Pos_z);
  Dir -= pLm->Cdir_y;
  if (((Dir + 0x400) & 0xfff) < 0x800) {
    pLm->Damage_flg |= DMGF_FROM_BEHIND;
  }
  if (((Dir + 0x600) & 0xfff) < 0x400) {
    pLm->Damage_flg |= DMGF_FROM_RIGHT;
  }
  if (((Dir - 0x200) & 0xfff) < 0x400) {
    pLm->Damage_flg |= DMGF_FROM_LEFT;
  }
}

ulong Pos_em_at_ck(VECTOR *pP, short Cdir_y, ATTACK_WORK *pAtw, ulong W_no) {
  GLOBAL *pG;
  ulong Em_num;
  ENEMY_WORK **ppEm;
  ulong Off;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  ulong Ck;
  ATTACK_WEAPON_EM *pAwe;

  pG = &G;
  pLm = 0;
  Em_num = pG->Enemy_num;
  if (Em_num) {
    Off = W_no >> 28;
    ppEm = &G.pEnemy[2];
    do {
      pAem = *ppEm;
      if (!(pAem->Be_flg & BE_ACTIVE) || pAem->Damage_cnt || pAem->Life < 0 ||
          (pAem->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
        ppEm++;
        continue;
      }
      pAem->Damage_flg &= 0xff00;
      Ck = pAem->Pos_y + pAem->Atd[0].Ofs_y + 100;
      if (Ck + pAem->Atd[0].At_h - pP->vy >= (pAem->Atd[0].At_h + 100) * 2) {
        ppEm++;
        continue;
      }
      pAtw->Half_R_z += pAem->Eff_at_r >> 2;
      pAtw->R_x += pAem->Eff_at_r >> 2;
      if (Attack_r_ck1(pP, Cdir_y, (VECTOR *)pAem->Atd, pAtw)) {
        pAem->Damage_flg |= AT_NEAR;
        pLm = pAem;
        if (!(W_no & 0x10000)) {
          break;
        }
        pAwe = pEnemy_damage_tbl[pLm->Id - 16];
        pAwe += (W_no & 0xffff) - 1;
        pLm->Life -= (pAwe->Damage >> (Off * 10)) & 0x3ff;
        if (*(ulong *)&pLm->Routine_0 != ROUTINE(RT_DAMAGE, 12, 0, 0)) {
          pLm->Tmp_routine = *(ulong *)&pLm->Routine_0;
        }
        SET_ROUTINE(pLm, RT_DAMAGE, 0, 0, 0);
        if (pLm->Life < 0) {
          SET_ROUTINE(pLm, RT_DIE, 0, 0, 0);
        }
        Em_damage_set(pLm, pP, W_no, Off, pAwe, 0, 1);
      } else {
        pAtw->Half_R_z -= pAem->Eff_at_r >> 2;
        pAtw->R_x -= pAem->Eff_at_r >> 2;
      }
      ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    if (W_no & 0x10000) {
      return (ulong)pLm;
    }
    if (pLm) {
      pAwe = pEnemy_damage_tbl[pLm->Id - 16];
      pAwe += (W_no & 0xffff) - 1;
      pLm->Life -= (pAwe->Damage >> (Off * 10)) & 0x3ff;
      if (*(ulong *)&pLm->Routine_0 != ROUTINE(RT_DAMAGE, 12, 0, 0) &&
          *(ulong *)&pLm->Routine_0 != ROUTINE(48, 192, 0, 0)) {
        pLm->Tmp_routine = *(ulong *)&pLm->Routine_0;
      }
      SET_ROUTINE(pLm, RT_DAMAGE, 0, 0, 0);
      if (pLm->Life < 0) {
        SET_ROUTINE(pLm, RT_DIE, 0, 0, 0);
      }
      Em_damage_set(pLm, pP, W_no, Off, pAwe, 1, 1);
      return (ulong)pLm;
    }
  }
  return 0;
}

ulong Pos_pl_at_ck(VECTOR *pP, ulong Len, long Down_life) {
  ENEMY_WORK **ppEm;
  long x;
  long z;
  long Pl_num;
  long i;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  ulong Ck;

  pLm = 0;
  i = 0;
  Pl_num = 1;
  if (G.Status_flg & STAT_SUB_PLAYER) {
    Pl_num = 2;
  }
  ppEm = G.pEnemy;
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE)) {
      ppEm++;
      i++;
      continue;
    }
    if (pAem->Damage_cnt) {
      ppEm++;
      i++;
      continue;
    }
    if (pAem->Life < 0 || (pAem->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      i++;
      continue;
    }
    pAem->Damage_flg &= 0xff00;
    if ((ulong)(pAem->Pos_y + pAem->Atd[0].Ofs_y + pAem->Atd[0].At_h - pP->vy) < (ulong)(pAem->Atd[0].At_h * 2)) {
      x = pP->vx - pAem->Pos_x;
      z = pP->vz - pAem->Pos_z;
      if (SquareRoot0(x * x + z * z) < Len) {
        pLm = pAem;
        SET_ROUTINE(pLm, RT_DAMAGE, 0, 0, 0);
        if (i) {
          pLm->Life -= Down_life;
          G.Partner_life -= Down_life;
          if (pLm->Life < 0) {
            SET_ROUTINE(pLm, RT_DIE, 0, 0, 0);
          }
        } else {
          Ck = Pl_life_down(Down_life, LIFE_DOWN_CAN_KILL);
          if (Ck == 2) {
            SET_ROUTINE(pLm, RT_DIE, 0, 0, 0);
          }
        }
      }
    }
    i++;
    ppEm++;
  } while (--Pl_num != 0);
  return (ulong)pLm;
}

ulong Bow_goto_parts_no(ENEMY_WORK *pTa, MATRIX *pM, BOW_HIT_PARTS *pBow_t) {
  ulong LL;
  ulong i;
  ulong j;
  uchar *pBhp;
  PARTS_W *pP_ptr;
  ulong S_parts_no;
  ulong S_ll;

  S_ll = 0x7fffffff;
  if (pTa->Id < 16) {
    return 0;
  }
  pBhp = (uchar *)&pBow_t[pTa->Id - 16];
  for (i = 4, j = 0; i; i--, j++) {
    pP_ptr = &pTa->pSin_parts_ptr[*pBhp];
    LL = Abs(pP_ptr->Workm.t[1] - pM->t[1]);
    LL += SquareRoot0((pP_ptr->Workm.t[0] - pM->t[0]) * (pP_ptr->Workm.t[0] - pM->t[0]) +
                      (pP_ptr->Workm.t[2] - pM->t[2]) * (pP_ptr->Workm.t[2] - pM->t[2]));
    if (LL < S_ll) {
      S_ll = LL;
      S_parts_no = *pBhp | j << 16;
    }
    pBhp += 2;
  }
  return S_parts_no;
}

void pl_mv05_w2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w2_tbl[pEm->Routine_2])();
}

void pl_mv05_w2_t1(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  long Work;
  short Gun_taiki_mot[5] = {0, PL_AUTO_MOT_AIM_DOWN_HOLD, PL_AUTO_MOT_AIM_HOLD, 0, PL_AUTO_MOT_AIM_UP_HOLD};

  Work = pEm->Status_flg >> 13;
  if (!pEm->Routine_3 || (pEm->Status_flg >> 16)) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (Gun_taiki_mot[(ushort)Work] << 24) + 0x700;
    G.Room_player_flg |= (ROOM_PL_AIM_GUN | ROOM_PL_AIM);
  }
  if (!(Key & KEY_AIM)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_LOWER, 0);
    return;
  }
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_SPARKSHOT && (pEm->Type & PL_TYPE_WEAPON_MASK) != ITEM_GATLING_GUN) {
    Work = (char)G.Padd_data[0][5];
    if ((Key & KEY_AIM_UP || Work > Stick2_th_p) && !(pEm->Status_flg & ACT_AIM_UP)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_UP;
      return;
    }
    if ((Key & KEY_AIM_DOWN || Work < Stick2_th_m) && !(pEm->Status_flg & ACT_AIM_DOWN)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_DOWN;
      return;
    }
    if (!(Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && Work <= Stick2_th_p && Work >= Stick2_th_m &&
        !(pEm->Status_flg & ACT_AIM_LEVEL)) {
      pEm->Routine_3 = 0;
      pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_LEVEL;
      return;
    }
  }
  if (!(G.Weapon_mugen & 1) && (G.Padd1_trg & PAD_C_DOWN)) {
    SET_ROUTINE_2_3(pEm, PL_WEP_RETARGET, 0);
  }
  if (Key & KEY_FIRE) {
    if (Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
      SET_ROUTINE_2_3(pEm, PL_WEP_FIRE, 0);
      return;
    }
    if (G.Key_trg & KEY_FIRE) {
      if (Tama_reload_ck()) {
        SET_ROUTINE_2_3(pEm, PL_WEP_RELOAD, 0);
      } else {
        Snd_se_stad(SE_BIT(SE_ARMS, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
    }
  }
  Work = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Work < Stick_th_m) {
    pEm->Cdir_y -= 64;
  }
  if (Key & KEY_TURN_RIGHT || Work > Stick_th_p) {
    pEm->Cdir_y += 64;
  }
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
}

void pl_mv05_w2_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  short Gun_at_mot[5] = {0, PL_AUTO_MOT_FIRE_DOWN, PL_W_MOT_FIRE, 0, PL_AUTO_MOT_FIRE_UP};
  short Gun_atend_mot[5] = {0, PL_AUTO_MOT_FIRE_DOWN_END, PL_AUTO_MOT_FIRE_END, 0, PL_AUTO_MOT_FIRE_UP_END};
  uchar Jtg_no;
  long Stick;
  long Stick2;

  Hand_ck(pEm, pEm->pSin_parts_ptr[14].Workm.t[1], pEm->Type & PL_TYPE_WEAPON_MASK);
  Jtg_no = pEm->Be_flg >> 29;
  switch (pEm->Routine_3) {
    case 0:
      *(ulong *)&pEm->Move_no = (Gun_at_mot[pEm->Status_flg >> 13] << 24) + 0x700;
      (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
      Rumble_ramp(10, 0, Pl_weapon_rumble_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 2][2], 0);
    case 1:
      pEm->Move_no = Gun_at_mot[pEm->Status_flg >> 13];
      pEm->Hokan_flg = 7;
      init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
      pEm->Routine_3 = 2;
      pEm->Timer3 = 9;
    case 2:
      if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_SUB_MACHINE_GUN) {
        if (pEm->Move_cnt % 3 == 0 && !Tama_decrease_i(15, 0)) {
          pEm->Routine_3 = 3;
          return;
        }
      } else if (!Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0)) {
        pEm->Routine_3 = 3;
        return;
      }
      G.Room_player_flg |= ROOM_PL_SHOT;
      Weapon_at_ck(pEm, ((pEm->Type & PL_TYPE_WEAPON_MASK) - 1) << 16 | Jtg_no,
                   &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      (*pl_mv05_t2_spr[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
      if (!(Key & KEY_AIM)) {
        SET_ROUTINE_2_3(pEm, PL_WEP_LOWER, 0);
        return;
      }
      Stick2 = (char)G.Padd_data[0][5];
      if ((Key & KEY_AIM_UP || Stick2 > Stick2_th_p) && !(pEm->Status_flg & ACT_AIM_UP)) {
        pEm->Routine_3 = 1;
        pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_UP;
        if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_FLAMETHROWER) {
          Snd_se_stad(SE_BIT(SE_ARMS, 13, SE_3D), (VECTOR *)&pEm->Pos_x);
          Rumble_pulse(4, 0);
          Rumble_set(5, 250, 0);
        }
        return;
      }
      if ((Key & KEY_AIM_DOWN || Stick2 < Stick2_th_m) && !(pEm->Status_flg & ACT_AIM_DOWN)) {
        pEm->Routine_3 = 1;
        pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_DOWN;
        if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_FLAMETHROWER) {
          Snd_se_stad(SE_BIT(SE_ARMS, 13, SE_3D), (VECTOR *)&pEm->Pos_x);
          Rumble_pulse(4, 0);
          Rumble_set(5, 250, 0);
        }
        return;
      }
      if (!(Key & (KEY_AIM_UP | KEY_AIM_DOWN)) && Stick2 <= Stick2_th_p && Stick2 >= Stick2_th_m &&
          !(pEm->Status_flg & ACT_AIM_LEVEL)) {
        pEm->Routine_3 = 1;
        pEm->Status_flg = (pEm->Status_flg & ~ACT_AIM_MASK) | ACT_AIM_LEVEL;
        if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_FLAMETHROWER) {
          Snd_se_stad(SE_BIT(SE_ARMS, 13, SE_3D), (VECTOR *)&pEm->Pos_x);
        }
        return;
      }
      if (!(Key & KEY_FIRE)) {
        pEm->Routine_3 = 3;
        return;
      }
      if (pEm->Water && pEm->Water < pEm->Ground && !(pEm->Move_cnt & 3)) {
        Pl_water(pEm);
      }
      break;
    case 3:
      *(ulong *)&pEm->Move_no = (Gun_atend_mot[pEm->Status_flg >> 13] << 24) + 0x700;
      pEm->Routine_3 = 4;
    case 4:
      pEm->Routine_3 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (Key & KEY_FIRE) {
        if (Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
          SET_ROUTINE_2_3(pEm, PL_WEP_FIRE, 1);
          return;
        }
        if (G.Key_trg & KEY_FIRE) {
          if (Tama_reload_ck()) {
            SET_ROUTINE_2_3(pEm, PL_WEP_RELOAD, 0);
          } else {
            Snd_se_stad(SE_BIT(SE_ARMS, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
          }
        }
      }
      break;
    case 5:
      SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      break;
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 32;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 32;
  }
}

void pl_mv05_w1_t4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  if (pEm->Routine_3 == 0) {
    pEm->Routine_3 = 1;
    SET_MOTION(pEm, PL_AUTO_MOT_RELOAD, 0, 7, 0);
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
  }
  if (*pEm->pNow_seq & SEQF_W_SE) {
    Snd_se_stad((*pEm->pNow_seq & SEQF_W_SE_NO) | SE_BIT(SE_ARMS, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
  }
  if ((*pEm->pNow_seq & SEQF_W_MAG_OUT) && (pEm->Status_flg & ACT_MAG_LOADED)) {
    Mag_set(pEm);
    pEm->Status_flg &= ~ACT_MAG_LOADED;
  }
  if (*pEm->pNow_seq & SEQF_W_MAG_IN) {
    Tama_reload();
    pEm->Status_flg |= ACT_MAG_LOADED;
  }
}

void pl_mv05_w3(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w3_tbl[pEm->Routine_2])();
}

void pl_mv05_w3_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  SVECTOR svec;
  uchar i;
  uchar Jtg_no;
  ATTACK_WEAPON_TBL *pAwt;
  PARTS_W *pP;
  uchar Han[3] = {4, 1, 2};
  long Stick;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, PL_W_MOT_FIRE, 0, 7, 0);
      G.Room_player_flg |= ROOM_PL_SHOT;
      (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
      i = 2;
      do {
        Jtg_no = Han[i];
        pAwt = &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]];
        init_Weapon_at(pEm, pAwt);
        *(ulong *)&pEm->Sce_free2 = Weapon_at_ck(pEm, ((pEm->Type & PL_TYPE_WEAPON_MASK) - 1) << 16 | Jtg_no | 0x8000, pAwt);
        if (*(ulong *)&pEm->Sce_free2) {
          break;
        }
      } while (--i);
      Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
    case 1:
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      }
      if (pEm->Move_cnt == 4 && *(ulong *)&pEm->Sce_free2) {
        pEm->Routine_3 = 2;
        SET_MOTION(pEm, PL_SPARK_MOT_FIRE_HIT, 0, 0, 0);
        Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 1);
        Pl_weapon_rumble(pEm);
      }
      if (pEm->Move_cnt == 1) {
        pP = &pEm->pSin_parts_ptr[11];
        svec.vx = 130;
        svec.vy = 1300;
        svec.vz = 0;
        Esp_call(ESP_BIT(ESP_MUZZLE, 0x28, 0x1800), 0, &pP->Workm, &svec);
        if (pEm->Move_cnt == 1 && !*(ulong *)&pEm->Sce_free2) {
          pP = &pEm->pSin_parts_ptr[11];
          svec.vx = 130;
          svec.vy = 1720;
          svec.vz = 0;
          Esp_call(ESP_BIT(ESP_SPARK, 0x3, 0x1000), pEm->Cdir_y, &pP->Workm, &svec);
        }
      }
      if (pEm->Water && pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
        Pl_water(pEm);
      }
      break;
    case 2:
      Spd_get(pEm, Kan, Seq, 0);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
        *(ulong *)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
      }
      Add_speedXZ(pEm, 0);
      if (pEm->Water && pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
        Pl_water(pEm);
      }
      if (pEm->Move_cnt == 1) {
        pP = &pEm->pSin_parts_ptr[11];
        svec.vx = 130;
        svec.vy = 1720;
        svec.vz = 0;
        Esp_call(ESP_BIT(ESP_SPARK, 0x2, 0x1000), pEm->Cdir_y, &pP->Workm, &svec);
      }
      G.Status_flg &= ~STAT_PL_BUSY;
      break;
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 8;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 8;
  }
  if (!(Key & KEY_AIM) && (Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][2] & 0x7f) < pEm->Move_cnt) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
  }
}

void pl_mv05_w4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w4_tbl[pEm->Routine_2])();
}

void pl_mv05_w4_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  GUN_AT_MOT_T Gun_at_mot = Gun_at_mot_init;
  uchar Jtg_no;
  long Stick;

  if (!pEm->Routine_3) {
    pEm->Routine_3 = 1;
    *(ulong *)&pEm->Move_no = (Gun_at_mot.v[pEm->Status_flg >> 13] << 24) + 0x700;
    G.Room_player_flg |= ROOM_PL_SHOT;
    (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  Hand_ck(pEm, pEm->pSin_parts_ptr[14].Workm.t[1], pEm->Type & PL_TYPE_WEAPON_MASK);
  Jtg_no = pEm->Be_flg >> 29;
  if (Flg_ck(G.Common_flg, COM_CUSTOM_HANDGUN_MODE) && pEm->Move_cnt == 3) {
    pEm->Move_cnt = 10;
    pEm->Hokan_flg = 3;
  }
  if (!pEm->Move_cnt) {
    init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
    Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
    Pl_gun_flare(pEm, &pEm->pSin_parts_ptr[11]);
    Pl_weapon_rumble(pEm);
  } else if (pEm->Move_cnt == 3 || pEm->Move_cnt == 6) {
    if (!(Key & KEY_FIRE) || !Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
      pEm->Move_cnt = 10;
      pEm->Hokan_flg = 3;
    } else {
      init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
      Tama_decrease_i(pEm->Type & PL_TYPE_WEAPON_MASK, 0);
      Pl_gun_flare(pEm, &pEm->pSin_parts_ptr[11]);
      Pl_weapon_rumble(pEm);
    }
  }
  Weapon_at_ck(pEm, ((pEm->Type & PL_TYPE_WEAPON_MASK) - 1) << 16 | Jtg_no,
               &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 8;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 8;
  }
  if (!(Key & KEY_AIM) && (Pl_weapon_kyan[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][2] & 0x7f) < pEm->Move_cnt) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
    return;
  }
  if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
    SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
    *(ulong *)&pEm->Spd_x = 0;
    pEm->Spd_z = 0;
  }
  if (pEm->Water && pEm->Water < pEm->Ground && pEm->Move_cnt < 6 && (pEm->Move_cnt & 1)) {
    Pl_water(pEm);
  }
  (*pl_mv05_t2_spr[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
}

void pl_mv05_w5(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  (*pl_mv05_w5_tbl[pEm->Routine_2])();
}

void pl_mv05_w5_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key) {
  uchar Jtg_no;
  long Stick;

  Jtg_no = 2;
  switch (pEm->Routine_3) {
    case 0:
      SET_MOTION(pEm, PL_W_MOT_FIRE, 0, 7, 0);
      pEm->Status_flg |= ACT_AIM_LEVEL;
      (*pl_mv05_t2_init[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
      init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
      pEm->Routine_3 = 1;
      Snd_se_stad(SE_BIT(SE_ARMS, 11, SE_3D), (VECTOR *)&pEm->Pos_x);
      Rumble_ramp(15, 0, Pl_weapon_rumble_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 2][2], 0);
    case 1:
      Gat_lp_st(pEm);
      if (Joint_move(pEm, Kan, Seq, JOINT_BLEND(8))) {
        SET_MOTION(pEm, PL_GATLING_MOT_FIRE, 0, 7, 0);
        pEm->Routine_3 = 2;
      }
      break;
    case 2:
      Gat_lp_st(pEm);
      G.Room_player_flg |= ROOM_PL_SHOT;
      Weapon_at_ck(pEm, ((pEm->Type & PL_TYPE_WEAPON_MASK) - 1) << 16 | Jtg_no,
                   &Pl_weapon_tbl[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1][Gun_jtg_bit[Jtg_no]]);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      (*pl_mv05_t2_spr[(pEm->Type & PL_TYPE_WEAPON_MASK) - 1])(pEm);
      if (!(Key & KEY_AIM)) {
        SET_ROUTINE_2_3(pEm, PL_WEP_LOWER, 0);
        Snd_se_stad(SE_BIT(SE_ARMS, 12, SE_3D), (VECTOR *)&pEm->Pos_x);
        return;
      }
      if (!(Key & KEY_FIRE)) {
        pEm->Routine_3 = 3;
        return;
      }
      if (pEm->Water && pEm->Water < pEm->Ground && !(pEm->Move_cnt & 3)) {
        Pl_water(pEm);
      }
      break;
    case 3:
      SET_MOTION(pEm, PL_GATLING_MOT_SPIN_DOWN, 0, 7, 0);
      pEm->Routine_3 = 4;
      pEm->Spd_x = 0;
      Snd_se_stad(SE_BIT(SE_ARMS, 12, SE_3D), (VECTOR *)&pEm->Pos_x);
    case 4:
      pEm->Routine_3 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (Key & KEY_FIRE) {
        if (Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
          SET_ROUTINE_2_3(pEm, PL_WEP_FIRE, 1);
          return;
        }
        if (G.Key_trg & KEY_FIRE) {
          if (Tama_reload_ck()) {
            SET_ROUTINE_2_3(pEm, PL_WEP_RELOAD, 0);
          } else {
            Snd_se_stad(SE_BIT(SE_ARMS, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
          }
        }
      }
      break;
    case 5:
      SET_ROUTINE_2_3(pEm, PL_WEP_AIM, 0);
      break;
  }
  Stick = (char)G.Padd_data[0][4];
  if (Key & KEY_TURN_LEFT || Stick < Stick_th_m) {
    pEm->Cdir_y -= 8;
  }
  if (Key & KEY_TURN_RIGHT || Stick > Stick_th_p) {
    pEm->Cdir_y += 8;
  }
}
