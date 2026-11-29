#include "common/common.h"

extern SCA_DATA *pStairs;

extern void (*Pl_dm[6])();
extern void (*Pl_die_t[1])();

void Pl_view_dir_set(void);
int Gacha_ch(void);
float Fm_rsqrt(float x); /* x * Fm_rsqrt(x) is the stick magnitude */
void Pl_stick_turn(ENEMY_WORK *pEm, uchar Rot);
ulong Oma_pl_updown_ck(ulong Id);

void VectorNormal(VECTOR *v0, VECTOR *v1);
void ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
void Heap_set_align(long n);
void Pl_weapon_ch(ENEMY_WORK *pEm);
void pl_bow_clr(ENEMY_WORK *pEm);
void Snd_sys_arms_set(uchar Type);
void Tex_tbl_set(ENEMY_WORK *pEm, PARTS_W *pP, long n);
void Pl_before(ENEMY_WORK *pEm);
void Pl_after(void);
extern void (*Pl_mv_pad[])(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
extern void (*Pl_mv[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern void (*Pl_routine_0[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_bow(ENEMY_WORK *pEm);
void G_rot(ENEMY_WORK *pEm);
void Mag_down(ENEMY_WORK *pEm);

static const char Str_TM_RT_800B8F30[] = "TM_RT: Warning: %x vs %x\n";

void Pl_Em_damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_Em_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pl_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv00_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv01_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv02_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv03_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv04_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv06_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv07_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv08_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv09_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv0a_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);
void pl_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void pl_mv0b_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);

void pl_mv05();
ushort Pld_seq_no[16] = {
  0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x168E,
  0x166C, 0x1678
};
ushort Pld_kan_no[16] = {
  0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x168F,
  0x166D, 0x1679
};
ushort Pld_no[16] = {
  0x1690, 0x1695, 0x16C8, 0x16C9, 0x1696, 0x1697, 0x16CA, 0x16CB, 0x1698, 0x1699, 0x169A, 0x1690, 0x16CC, 0x16CD,
  0x16CE, 0x16CF
};
ushort Pld_tmd_no[16] = {0, 24, 38, 64, 78, 102, 117, 143, 158, 171, 185, 0, 215, 0x448, 199, 229};
uchar Pl_neck_timer = 45;
uchar Poison_glow = 0;
char Stick_turn_div = 12;
char Stick_turn_th_p = 64;
char Stick_turn_th_m = -64;
char Stick_th_p = 25;
char Stick_th_m = -25;
char Stick2_th_p = 25;
char Stick2_th_m = -25;
char Stick_run_th = 64;
ushort D_8010DC0A = 0xC000;
float Stick_dir = 4.0f;
void (*Pl_routine_0[9])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Pl_init, Pl_move, Pl_damage, Pl_die, Spl_Scenario,
                                                                  Pl_Em_damage, Pl_Em_die, Pl_dead, Pl_move};
long No_death = 0;
void (*Pl_mv_pad[12])(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) = {
  pl_mv00_pad, pl_mv01_pad, pl_mv02_pad, pl_mv03_pad, pl_mv04_pad, pl_mv05_pad, pl_mv06_pad, pl_mv07_pad, pl_mv08_pad,
  pl_mv09_pad, pl_mv0a_pad, pl_mv0b_pad
};
void (*Pl_mv[12])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {pl_mv00, pl_mv01, pl_mv02, pl_mv03, pl_mv04, pl_mv05,
                                                            pl_mv06, pl_mv07, pl_mv08, pl_mv09, pl_mv0a, pl_mv0b};
ushort Pl_taiki_mot[3] = {PL_W_MOT_IDLE, PL_W_MOT_IDLE_CAUTION, PL_W_MOT_IDLE_DANGER};
ushort D_8010DC9E = 0x0000;
short Pl_walk_mot[3] = {PL_W_MOT_WALK, PL_W_MOT_WALK_CAUTION, PL_W_MOT_WALK_DANGER};
ushort D_8010DCA6 = 0x0000;
uchar Pl_run_mot[3] = {PL_W_MOT_RUN, PL_W_MOT_RUN_CAUTION, PL_W_MOT_RUN_DANGER};
uchar D_8010DCAB = 0x00;
uchar Pl_backwalk_mot[3] = {PL_MOT_BACK_WALK, PL_MOT_BACK_WALK_HURT, PL_MOT_BACK_WALK_HURT};
uchar D_8010DCAF = 0x00;
short Pl_rot_mot[3] = {PL_W_MOT_WALK, PL_W_MOT_WALK_CAUTION, PL_W_MOT_WALK_DANGER};
ushort D_8010DCB6 = 0x0000;
VECTOR Pl_kage_pos = {0, 0, 0, 0};
VECTOR pl_water = {0, 0, 0, 0};
VECTOR Wat_vec00 = {0, 0, 0, 0};
void (*Pl_dm[6])() = {pl_dm00, pl_dm00, pl_dm01, pl_dm01, pl_dm02, pl_dm03};
void (*Pl_die_t[1])() = {pl_die00};
uchar Pl_flare_type[20] = {0, 0, 1, 1, 1, 1, 1, 2, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0};
short Pl_flare_tbl[8][4] = {
  {100, 0, 0x1000, 120},
  {0x190, 0, 0x1000, 150},
  {0x190, 0xC30, 0x14C8, 0},
  {0, 0, 0, 0},
  {0, 0, 0, 0},
  {0, 0, 0, 0},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};
ulong gpPl_tmd_ptr = 0;
ulong gpPl_tmd2_ptr = 0;
ulong gpPl_pac_ptr = 0;
ulong gpPl_pac2_ptr = 0;
long Pl_turn_spd = 0;
float View_dir = 0.0f;
long Stick_len = 0;
ulong D_8010DD74[3] = {
  0x00000000, 0x00000000, 0x00000000
};

void Pl_view_dir_set(void) {
  long y;
  long x;

  x = Geom.View_r[2] - Geom.View_p[2];
  y = Geom.View_r[0] - Geom.View_p[0];
  View_dir = Fm_atan2_tab(y, x);
}

void Pl_stick_turn(ENEMY_WORK *pEm, uchar Rot) {
  long x;
  long y;
  long d;
  long X;
  long Y;
  float a;
  float f;

  if (G.Key_idx < 2) {
    y = (char)G.Padd_data[0][5];
    x = (char)G.Padd_data[0][4];
    if ((y > Stick_run_th || y < Stick2_th_m) && (x > Stick2_th_p || x < Stick2_th_m)) {
      x *= 3;
    }
    if (x > Stick_turn_th_p) {
      Pl_turn_spd += Rot >> 3 ? Rot >> 3 : 1;
      if (Pl_turn_spd > Rot) {
        Pl_turn_spd = Rot;
      }
    } else if (x < Stick_turn_th_m) {
      Pl_turn_spd -= Rot >> 3 ? Rot >> 3 : 1;
      if (-Pl_turn_spd > Rot) {
        Pl_turn_spd = -Rot;
      }
    } else if (x > Stick_th_p || x < Stick_th_m) {
      if (x < Stick_th_m) {
        x -= Stick_th_m;
        x <<= 8;
        d = (Stick_th_m + 0x80) / 16;
      } else {
        x -= Stick_th_p;
        x <<= 8;
        d = (0x80 - Stick_th_p) / 16;
      }
      x /= d;
      x *= Rot;
      x /= Stick_turn_div;
      x >>= 8;
      Pl_turn_spd = x;
    } else {
      Pl_turn_spd = 0;
    }
    pEm->Cdir_y += (short)Pl_turn_spd;
  } else {
    Y = -(char)G.Padd_data[0][5];
    X = (char)G.Padd_data[0][4];
    a = Fm_atan2_tab(Y, X) - 1.5708f;
    f = X * X + Y * Y;
    f *= Fm_rsqrt(f);
    Stick_dir = a;
    Stick_len = f;
    pEm->Cdir_y = (float)((View_dir + a) + 1.57081) * 4096.0f / 6.2831f;
  }
}

void Player_set(ENEMY_WORK *pEm) {
  ulong Mem;
  ulong Aida;
  long Tmd;
  PARTS_W *pP;

  Mem = (ulong)pWork_buf->Pl_model;
  Tex_slot_free_range(Mem, (long)pWork_buf->Scr, "PL");
  Mem = (Mem + 7) & ~7;
  Heap_set_align(2);
  pEm->pSeq_t_ptr = (ulong *)Mem;
  Mem = (Seq_load(Pld_seq_no[pEm->Id], Mem) + 7) & ~7;
  pEm->pKan_t_ptr = (ulong *)Mem;
  Mem = (Kan_load(Pld_kan_no[pEm->Id], Mem) + 7) & ~7;
  pEm->pSub0_seq_t_ptr = 0;
  pEm->pSub0_kan_t_ptr = 0;
  pEm->Gw.pTmd = 0;
  pEm->Gw.pVtx = 0;
  pEm->Gw.pTmd = Mem;
  Mem += File_read(Pld_no[pEm->Id], (void *)Mem, 1, "TM3");
  Mem = (Mem + 7) & ~7;
  Mapping_tim((ulong *)pEm->Gw.pTmd);
  Tmd = Pld_tmd_no[pEm->Id];
  Mapping_tmd(&pEm->Gw, Tmd);
  Mem = (ulong)PresetObjectGT3_neo((uchar *)Mem, (void ***)&pEm->Gw.pTex, (long **)&pEm->Gw.pHandle, Tmd,
                                   &pEm->Gw);
  pEm->Gw.Poly_rgba = -1;
  if (pEm->Id == PL_ADA) {
    Aida = Mem;
    Mem += 0x2800;
  }
  Mem = PartsWork_set(pEm, Mem);
  G.pPl_emd_top = (ulong *)Mem;
  Mem = PartsWork_link(pEm, Mem, pEm->pKan_t_ptr, 1);
  if (pEm->Id == PL_ADA) {
    Aida_Jh_init(pEm, Aida);
  }
  G.pPl_pac_top = (ulong *)Mem;
  G.Random = 0xd2706ca4;
  pP = &pEm->pSin_parts_ptr[11];
  gpPl_tmd_ptr = pP->pTmd;
  gpPl_tmd2_ptr = pP->pTmd2;
  gpPl_pac_ptr = pP->pPacket;
  gpPl_pac2_ptr = pP->pPacket2;
  pEm->Max_life = 200;
  if (pEm->Id == PL_TOFU) {
    pEm->Max_life = 400;
  }
  pEm->Status_flg = 0;
  pEm->Parts0_pos_y = 0x1000;
  if (St.Equip_item_no != ST_EQUIP_NONE) {
    pEm->Type = St.Equip_item_id;
  } else {
    pEm->Type = 0;
  }
  Pl_weapon_ch(pEm);
  pEm->Sc_id = 128;
  G.Change_player = pEm->Id;
  G.Player.Water = 0;
  Snd_sys_arms_set(pEm->Type);
  pEm->nOba = 1;
  pEm->Atd[0].Ofs_x = 0;
  pEm->Atd[0].Ofs_y = -1530;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Atd[0].At_w = 450;
  pEm->Atd[0].At_h = 1530;
  pEm->Atd[0].At_d = 450;
  pEm->Atd[0].W = 450;
  pEm->Atd[0].D = 450;
  pEm->pTbefore_func = Pl_before;
  pEm->pTafter_func = Pl_after;
  if (pEm->Id == PL_ADA) {
    pEm->pSin_parts_ptr->Be_flg |= PARTS_HIDE;
  }
  Poison_glow = 0;
  if ((pEm->Id == PL_LEON || pEm->Id == PL_LEON_SIDEPACK) && Flg_ck(G.Common_flg, COM_LEON_WOUNDED)) {
    Tex_tbl_set(pEm, pEm->pSin_parts_ptr, 1);
  }
  if (Tama_ck_i(pEm->Type & PL_TYPE_WEAPON_MASK)) {
    pEm->Status_flg |= ACT_MAG_LOADED;
  }
}

void Pl_before(ENEMY_WORK *pEm) {
  if (!(G.Stop_flg & STOP_PLAYER) && pEm->Id < 10 && (pEm->Id & 1)) {
    Op_PartsSort05(pEm);
    return;
  }
  if (pEm->Id == PL_ADA) {
    Aida_Jh_move(pEm);
  }
  if (pEm->Id == PL_SHERRY && Flg_ck(G.Common_flg, COM_SHERRY_PENDANT)) {
    Op_PartsSort06(pEm);
  }
}

void Pl_after(void) {
}

void Player_move(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pP;
  ulong v;

  if (No_death) {
    Pl_life_up(1000);
  }
  if (!(G.Stop_flg & STOP_PLAYER)) {
    G.Status_flg &= ~STAT_PL_BUSY;
    G.Room_player_flg &= ~(ROOM_PL_SHOT | ROOM_PL_WALK | ROOM_PL_RUN | ROOM_PL_AIM | ROOM_PL_AIM_GUN);
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
      pEm->Damage_cnt--;
    }
    if (pEm->Id == PL_TOFU) {
      v = (ulong)((pEm->Life << 15) / pEm->Max_life) >> 8;
      pP = pEm->pSin_parts_ptr;
      pP->Poly_rgb = (v << 16 | v << 8) + 0x80;
      pP->Poly_rgba = v << 16 | v << 8 | 0x800000ff;
      if (pEm->Life < 0) {
        pP->Poly_rgb = 0x80;
        pP->Poly_rgba = 0x800000ff;
      }
      if (G.Player.Poison_timer) {
        if (!(pEm->Move_cnt & 1)) {
          Poison_glow++;
        }
        if (Poison_glow > 0x40) {
          Poison_glow = 0x40;
        }
      } else if (Poison_glow && !(pEm->Move_cnt & 1)) {
        Poison_glow--;
      }
      pP->Poly_rgb += Poison_glow << 16;
    }
    if (G.Player.Poison_timer) {
      if (--G.Player.Poison_down == 0xff) {
        G.Player.Poison_down = 30;
        if (pEm->Life > 1) {
          pEm->Life--;
        }
      }
    }
    Pl_routine_0[pEm->Routine_0](pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
    Pl_neck(pEm, 7000, 1500);
    Rot_neck(pEm, pEm->Cdir_y);
    if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_BOWGUN) {
      pl_bow(pEm);
    }
    G_rot(pEm);
    Gat_rot(pEm);
    Mag_down(pEm);
  }
}

void Pl_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  PARTS_W *pP2;
  PARTS_W *pP;
  ulong w;
  ulong d;

  pEm->Routine_0 = RT_MOVE;
  pEm->Damage_flg = 0;
  pEm->Sce_flg = 0;
  pEm->Down_cnt = 0;
  pEm->Damage_cnt = 0;
  pEm->pEnemy_ptr = pEm;
  pEm->pEnemy_neck = &pEm->Be_flg;
  SET_MOTION(pEm, PL_W_MOT_IDLE, 0, 0, 0);
  Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(16));
  w = 500;
  pP = &pEm->pSin_parts_ptr[8];
  pEm->Neck_no = 8;
  pEm->Neck_flg = 0;
  NECK_FP(pP)->Add_dir_y = 96;
  NECK_FP(pP)->Add_dir_z = 96;
  NECK_FP(pP)->L_rot_y = 512;
  NECK_FP(pP)->N_rot_y = 0;
  NECK_FP(pP)->N_rot_z = 0;
  NECK_FP(pP)->L_rot_z = 312;
  d = 600;
  if (pEm->Id == PL_CLAIRE || pEm->Id == PL_CLAIRE_SIDEPACK || pEm->Id == PL_CLAIRE2 ||
      pEm->Id == PL_CLAIRE2_SIDEPACK || pEm->Id == PL_CLAIRE_COSTUME) {
    w = 420;
    d = 520;
    pEm->Atd[0].Ofs_y = -1350;
    pEm->Atd[0].At_w = 350;
    pEm->Atd[0].At_h = 1350;
    pEm->Atd[0].At_d = 350;
    pEm->Atd[0].W = 350;
    pEm->Atd[0].D = 350;
  }
  if (pEm->Id == PL_ADA) {
    pEm->Atd[0].Ofs_y = -1350;
    pEm->Atd[0].At_w = 350;
    pEm->Atd[0].At_h = 1350;
    pEm->Atd[0].At_d = 350;
    pEm->Atd[0].W = 350;
    pEm->Atd[0].D = 350;
    pP = &pEm->pSin_parts_ptr[15];
    pP2 = pEm->pSin_parts_ptr;
    pP->Be_flg = 0;
    if (Flg_ck(G.Scenario_flg, SCN_ADA_PENDANT)) {
      pP->Be_flg = 1;
    }
    w = 420;
    d = 520;
    pP->pSuper = &pP2->Workm;
    pP->Pos_x = 66;
    pP->pOya_parts = &pP2->Be_flg;
    pP->Pos_y = -654;
    pP->Pos_z = 0;
    pP->Cdir_x = 0;
    pP->Cdir_y = 0;
    pP->Cdir_z = 0;
    KAMI_FP(pP)->Swing_z = 0;
    KAMI_FP(pP)->Swing_x = 0;
  }
  if (pEm->Id == PL_SHERRY) {
    pEm->Atd[0].Ofs_y = -810;
    pP = &pEm->pSin_parts_ptr[15];
    pP2 = pEm->pSin_parts_ptr;
    pEm->Atd[0].At_w = 250;
    pEm->Atd[0].At_h = 810;
    pEm->Atd[0].At_d = 250;
    pEm->Atd[0].W = 250;
    pEm->Atd[0].D = 250;
    pP->Be_flg = 0;
    pP->pSuper = &pP2->Workm;
    pP->Pos_x = 8;
    pP->pOya_parts = &pP2->Be_flg;
    pP->Pos_y = -429;
    pP->Pos_z = 0;
    pP->Cdir_x = 0;
    pP->Cdir_y = 0;
    pP->Cdir_z = 0;
    KAMI_FP(pP)->Swing_z = 0;
    KAMI_FP(pP)->Swing_x = 0;
    pP->Be_flg |= PARTS_DETACH;
    if (Flg_ck(G.Common_flg, COM_SHERRY_PENDANT)) {
      pP->Be_flg |= PARTS_ON;
    }
    w = 370;
    d = 460;
  }
  if (pEm->Id == PL_CLAIRE || pEm->Id == PL_CLAIRE_SIDEPACK || pEm->Id == PL_CLAIRE2 ||
      pEm->Id == PL_CLAIRE2_SIDEPACK || pEm->Id == PL_CLAIRE_COSTUME) {
    pP = &pEm->pSin_parts_ptr[15];
    pP->Pos_x = -40;
    pP->Pos_y = -368;
    pP->Pos_z = 0;
    KAMI_FP(pP)->Swing_z = 0;
    KAMI_FP(pP)->Swing_x = 0;
    pP->Cdir_y = 0;
    pP->Be_flg |= (PARTS_DETACH | PARTS_ON);
    pP[1].Pos_x = -48;
    pP[1].Pos_y = -32;
    pP[2].Pos_x = -91;
    pP[2].Pos_y = 97;
    pP[3].Pos_x = -1;
    pP[3].Pos_y = 127;
    pP[1].Pos_z = 0;
    KAMI_FP(&pP[1])->Swing_z = 0;
    KAMI_FP(&pP[1])->Swing_x = 0;
    pP[1].Cdir_y = 0;
    pP[2].Pos_z = 0;
    KAMI_FP(&pP[2])->Swing_z = 0;
    KAMI_FP(&pP[2])->Swing_x = 0;
    pP[2].Cdir_y = 0;
    pP[3].Pos_z = 0;
    KAMI_FP(&pP[3])->Swing_z = 0;
    KAMI_FP(&pP[3])->Swing_x = 0;
    pP[3].Cdir_y = 0;
    pP[1].Be_flg |= (PARTS_DETACH | PARTS_ON);
    pP[2].Be_flg |= (PARTS_DETACH | PARTS_ON);
    pP[3].Be_flg |= (PARTS_DETACH | PARTS_ON);
  }
  if (!(G.Kage[0].Be_flg & KAGE_ON)) {
    Kage_work_set((ulong *)&pEm->pKage_work, 0, w | d << 16, 0, (VECTOR *)pEm->pSin_parts_ptr->Workm.t);
  }
  if ((pEm->Type & PL_TYPE_WEAPON_MASK) == ITEM_BOWGUN) {
    pl_bow_clr(pEm);
  }
}

void Pl_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  (*Pl_mv_pad[pEm->Routine_1])(pEm, G.Key, G.Key_trg);
  (*Pl_mv[pEm->Routine_1])(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
}

void pl_mv00_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  long Ck;
  long Tmp;
  long Stick;
  long X;
  float f;
  long x;

  if (!pEm->Routine_2 || !pEm->Move_cnt) {
    Ck = pEm->Life;
    Tmp = pEm->D_life_u;
    pEm->D_life_u = 0;
    if (Ck <= 100) {
      pEm->D_life_u = 1;
    }
    if (G.Player.Poison_timer) {
      pEm->D_life_u = 1;
    }
    if (Ck <= 20) {
      pEm->D_life_u = 2;
    }
    if (Tmp != pEm->D_life_u) {
      pEm->Routine_2 = 0;
    }
  }
  X = (char)G.Padd_data[0][4];
  if ((Key & (KEY_TURN_RIGHT | KEY_TURN_LEFT)) || X < Stick_th_m || X > Stick_th_p) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_TURN, 0, 0);
  }
  if (G.Key_idx < 2) {
    Stick = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick = (char)G.Padd_data[0][5];
    f = x * x + Stick * Stick;
    Stick_len = f * Fm_rsqrt(f);
    Stick = Stick_len;
  }
  if ((Key & KEY_BACK) || Stick < Stick2_th_m) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_BACK_WALK, 0, 0);
  }
  if ((Key & KEY_FORWARD) || Stick > Stick2_th_p) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WALK, 0, 0);
    if (((Key & KEY_RUN) || Stick > Stick_run_th) && !(G.Status_flg & STAT_PUSHING)) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_RUN, 0, 0);
    }
  }
  if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
    if ((pEm->Sca_info >> 16) & 0x10) {
      Sca_hit_stairs(pEm, 450, pStairs);
      return;
    }
    if (Oma_pl_updown_ck(pEm->Id + 4)) {
      return;
    }
    if (Key_trg & KEY_ACTION) {
      G.Status_flg |= STAT_ACTION_TRG;
    }
  }
  if ((Key & KEY_AIM) && (pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WEAPON, PL_WEP_RAISE, 0);
  }
}

void pl_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_taiki_mot[pEm->D_life_u] << 24) + 0x700;
      pEm->Routine_2 = 1;
      pEm->Hokan_flg = 7;
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
    case 1:
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      break;
  }
}

void pl_mv01_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  uchar Rot[3] = {40, 32, 16};
  long Ck;
  long Tmp;
  long Stick;
  long X;
  float f;
  long x;

  if (!pEm->Routine_2 || !pEm->Move_cnt) {
    Ck = pEm->Life;
    Tmp = pEm->D_life_u;
    pEm->D_life_u = 0;
    if (Ck <= 100) {
      pEm->D_life_u = 1;
    }
    if (G.Player.Poison_timer) {
      pEm->D_life_u = 1;
    }
    if (Ck <= 20) {
      pEm->D_life_u = 2;
    }
    if (Tmp != pEm->D_life_u) {
      pEm->Routine_2 = 0;
    }
  }
  if (G.Key_idx < 2) {
    Stick = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick = (char)G.Padd_data[0][5];
    f = x * x + Stick * Stick;
    Stick_len = f * Fm_rsqrt(f);
    Stick = Stick_len;
  }
  if (!(Key & KEY_FORWARD) && Stick <= Stick2_th_p) {
    Pl_view_dir_set();
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
    X = (char)G.Padd_data[0][4];
    if ((Key & (KEY_TURN_RIGHT | KEY_TURN_LEFT)) || X < Stick_th_m || X > Stick_th_p) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_TURN, 0, 0);
    }
    if ((Key & KEY_BACK) || Stick < Stick2_th_m) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_BACK_WALK, 0, 0);
    }
    return;
  }
  if (Key & KEY_TURN_RIGHT) {
    pEm->Cdir_y += Rot[pEm->D_life_u];
  } else if (Key & KEY_TURN_LEFT) {
    pEm->Cdir_y -= Rot[pEm->D_life_u];
  } else {
    Pl_stick_turn(pEm, Rot[pEm->D_life_u]);
  }
  if (((Key & KEY_RUN) || Stick > Stick_run_th) && !(G.Status_flg & STAT_PUSHING)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_RUN, 0, 0);
  }
  if (G.Status_flg & STAT_PUSHING) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_PUSH, 0, 0);
  }
  if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
    if ((pEm->Sca_info >> 16) & 0x10) {
      Sca_hit_stairs(pEm, 450, pStairs);
      return;
    }
    if (Oma_pl_updown_ck(pEm->Id + 4)) {
      return;
    }
    if (Key_trg & KEY_ACTION) {
      G.Status_flg |= STAT_ACTION_TRG;
    }
  }
  if ((Key & KEY_AIM) && (pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WEAPON, PL_WEP_RAISE, 0);
  }
}

void pl_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_walk_mot[pEm->D_life_u] << 24) + 0x700;
      pEm->Routine_2 = 1;
      pEm->Hokan_flg = 7;
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      G.Room_player_flg |= ROOM_PL_WALK;
    case 1:
      Spd_get(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_WALK;
      }
      if (pEm->Water && (pEm->Move_cnt & 1)) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        if (pEm->Water < pP[11].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
        }
        pP = pEm->pSin_parts_ptr;
        if (pEm->Water < pP[14].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
        }
      }
      break;
  }
  if (pEm->Water < pEm->Ground - 500) {
    pEm->Spd_x -= pEm->Spd_x / 3;
  }
  Add_speedXZ(pEm, 0);
}

void pl_mv02_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  uchar Rot[3] = {56, 48, 24};
  long Ck;
  long Tmp;
  long Stick;
  long X;
  float f;
  long x;

  if (!pEm->Routine_2 || !pEm->Move_cnt) {
    Ck = pEm->Life;
    Tmp = pEm->D_life_u;
    pEm->D_life_u = 0;
    if (Ck <= 100) {
      pEm->D_life_u = 1;
    }
    if (G.Player.Poison_timer) {
      pEm->D_life_u = 1;
    }
    if (Ck <= 20) {
      pEm->D_life_u = 2;
    }
    if (Tmp != pEm->D_life_u) {
      pEm->Routine_2 = 0;
    }
  }
  if (G.Key_idx < 2) {
    Stick = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick = (char)G.Padd_data[0][5];
    f = x * x + Stick * Stick;
    Stick_len = f * Fm_rsqrt(f);
    Stick = Stick_len;
  }
  if (!(((Key & KEY_RUN) || Stick > Stick_run_th) && ((Key & KEY_FORWARD) || Stick > Stick2_th_p))) {
    Pl_view_dir_set();
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
    X = (char)G.Padd_data[0][4];
    if ((Key & (KEY_TURN_RIGHT | KEY_TURN_LEFT)) || X < Stick_th_m || X > Stick_th_p) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_TURN, 0, 0);
    }
    if ((Key & KEY_BACK) || Stick < Stick2_th_m) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_BACK_WALK, 0, 0);
    }
    if ((Key & KEY_FORWARD) || Stick > Stick2_th_p) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_WALK, 0, 0);
    }
    return;
  }
  if (G.Status_flg & STAT_PUSHING) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_PUSH, 0, 0);
    return;
  }
  if (pEm->Spd_x > 50) {
    if (Key & KEY_TURN_RIGHT) {
      pEm->Cdir_y += Rot[pEm->D_life_u];
    } else if (Key & KEY_TURN_LEFT) {
      pEm->Cdir_y -= Rot[pEm->D_life_u];
    } else {
      Pl_stick_turn(pEm, Rot[pEm->D_life_u]);
    }
  }
  if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
    if ((pEm->Sca_info >> 16) & 0x10) {
      Sca_hit_stairs(pEm, 450, pStairs);
      return;
    }
    if (Oma_pl_updown_ck(pEm->Id + 4)) {
      return;
    }
    if (Key_trg & KEY_ACTION) {
      G.Status_flg |= STAT_ACTION_TRG;
    }
  }
  if ((Key & KEY_AIM) && (pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WEAPON, PL_WEP_RAISE, 0);
  }
}

void pl_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  PARTS_W *pP;
  PARTS_W *pR;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_run_mot[pEm->D_life_u] << 24) + 0x700;
      pEm->Routine_2 = 1;
      pEm->Hokan_flg = 7;
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      G.Room_player_flg |= ROOM_PL_RUN;
    case 1:
      Spd_get(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(1, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_RUN;
      }
      if (pEm->Water && (pEm->Move_cnt & 1)) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        if (pEm->Water < pP[11].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
        }
        pP = pEm->pSin_parts_ptr;
        if (pEm->Water < pP[14].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
        }
      }
      if (pEm->Id == PL_TOFU && (pEm->Move_cnt & 7) == 7) {
        pR = pEm->pSin_parts_ptr;
        Sv.vx = 256 - Rnd() * 2;
        Sv.vy = -744 - Rnd() * 2;
        Sv.vz = 256 - Rnd() * 2;
        Esp_call(ESP_BIT(ESP_MUZZLE, 0x26, 0x2000), pEm->Cdir_y - (short)(Rnd() * 2 - 0x900), &pR->Workm, &Sv);
      }
      break;
  }
  if (pEm->D_life_u < 2 || ((ushort)(ulong)pR >> 16)) {
    pEm->Spd_x -= 17;
  }
  if (pEm->Water < pEm->Ground - 500) {
    pEm->Spd_x -= pEm->Spd_x / 3;
  }
  Add_speedXZ(pEm, 0);
}

void pl_mv03_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  uchar Rot[3] = {40, 16, 16};
  long Ck;
  long Tmp;
  long Stick;
  long X;
  float f;
  long x;

  if (!pEm->Routine_2 || !pEm->Move_cnt) {
    Ck = pEm->Life;
    Tmp = pEm->D_life_u;
    pEm->D_life_u = 0;
    if (Ck <= 100) {
      pEm->D_life_u = 1;
    }
    if (G.Player.Poison_timer) {
      pEm->D_life_u = 1;
    }
    if (Ck <= 20) {
      pEm->D_life_u = 2;
    }
    if (Tmp != pEm->D_life_u) {
      pEm->Routine_2 = 0;
    }
  }
  if (G.Key_idx < 2) {
    Stick = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick = (char)G.Padd_data[0][5];
    f = x * x + Stick * Stick;
    Stick_len = f * Fm_rsqrt(f);
    Stick = Stick_len;
  }
  if (!(Key & KEY_BACK) && Stick >= Stick2_th_m) {
    Pl_view_dir_set();
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
    X = (char)G.Padd_data[0][4];
    if ((Key & (KEY_TURN_RIGHT | KEY_TURN_LEFT)) || X < Stick_th_m || X > Stick_th_p) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_TURN, 0, 0);
    }
    if ((Key & KEY_FORWARD) || Stick > Stick2_th_p) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_WALK, 0, 0);
    }
    return;
  }
  if (Key & KEY_TURN_RIGHT) {
    pEm->Cdir_y += Rot[pEm->D_life_u];
  } else if (Key & KEY_TURN_LEFT) {
    pEm->Cdir_y -= Rot[pEm->D_life_u];
  } else {
    Pl_stick_turn(pEm, Rot[pEm->D_life_u]);
  }
  if (Key_trg & KEY_ACTION) {
    G.Status_flg |= STAT_ACTION_TRG;
  }
  if ((Key & KEY_AIM) && (pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WEAPON, PL_WEP_RAISE, 0);
  }
}

void pl_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar Tmp;
  SVECTOR Sv;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_backwalk_mot[pEm->D_life_u] << 24) + 0x700;
      pEm->Routine_2 = 1;
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      pEm->Timer2 = 0;
      pEm->Timer3 = 0;
      G.Room_player_flg |= ROOM_PL_WALK;
    case 1:
      if (!pEm->Timer3 && !pEm->D_life_u) {
        if (Lim_dir_ck(pEm, 5000, 800)) {
          if (!pEm->Timer2) {
            Tmp = pEm->Move_cnt;
            pEm->Move_no = PL_MOT_BACK_AWAY;
            pEm->Timer2 = 1;
            pEm->Hokan_flg = 7;
            pEm->Move_cnt = 0;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Move_cnt = Tmp;
            Spd_get(pEm, Kan, Seq, 0);
          }
        } else if (pEm->Timer2) {
          pEm->Move_cnt /= 7;
          Tmp = pEm->Move_cnt * 7;
          pEm->Move_no = PL_MOT_BACK_WALK;
          pEm->Timer2 = 0;
          pEm->Hokan_flg = 7;
          pEm->Move_cnt = 0;
          Spd_get(pEm, Kan, Seq, 0);
          pEm->Move_cnt = Tmp;
          Spd_get(pEm, Kan, Seq, 0);
        }
        pEm->Timer3 = 15;
      }
      pEm->Timer3--;
      Spd_get(pEm, Kan, Seq, 0);
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_WALK;
      }
      if (pEm->Water && (pEm->Move_cnt & 1)) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        if (pEm->Water < pP[11].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
        }
        pP = pEm->pSin_parts_ptr;
        if (pEm->Water < pP[14].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
        }
      }
      break;
  }
  if (pEm->Water < pEm->Ground - 500) {
    pEm->Spd_x -= pEm->Spd_x / 3;
  }
  Add_speedXZ(pEm, 0);
}

ulong Lim_dir_ck(ENEMY_WORK *pEm, ulong Lim, short Dir) {
  GLOBAL *pG;
  ulong Em_num;
  ENEMY_WORK **ppEm;
  long x;
  long z;
  ulong L_max;
  ulong L;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  ulong Flg;

  pG = &G;
  pLm = 0;
  Em_num = pG->Enemy_num;
  if (!Em_num) {
    pEm->pEnemy_ptr = pEm;
    return 0;
  }
  L_max = Lim;
  ppEm = &G.pEnemy[2];
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE) || (pAem->Type & (TYPE_NO_TARGET | TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      continue;
    }
    x = pEm->Pos_x - pAem->Pos_x;
    z = pEm->Pos_z - pAem->Pos_z;
    Flg = 0;
    L = SquareRoot0(x * x + z * z);
    if (pAem->Life >= 0) {
      Flg = !Sca_ck_line((VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                       (VECTOR *)pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, 0x2080, 1) &&
          !Goto00_ck(pEm, pAem->Pos_x, pAem->Pos_z, Dir) && !Cdir_ck(pEm, pAem);
    }
    if (Flg && L < L_max) {
      L_max = L;
      pLm = pAem;
    }
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  if (pLm) {
    pEm->pEnemy_ptr = pLm;
    return 1;
  }
  pEm->pEnemy_ptr = pEm;
  return 0;
}

void Pl_neck(ENEMY_WORK *pEm, ulong Lim, short Dir) {
  ulong Em_num;
  ENEMY_WORK **ppEm;
  ulong L_max;
  ulong L;
  ENEMY_WORK *pLm;
  ENEMY_WORK *pAem;
  ulong DL_max;
  ENEMY_WORK *pDLm;
  ulong Flg;
  GLOBAL *pG;

  pG = &G;
  pLm = 0;
  DL_max = 0x7fffffff;
  pDLm = 0;
  if (pEm->Neck_flg & NECK_OFF) {
    return;
  }
  if (--Pl_neck_timer != 0xff) {
    return;
  }
  Pl_neck_timer = 45;
  Em_num = pG->Enemy_num;
  if (!Em_num && !(pG->Status_flg & STAT_SUB_PLAYER)) {
    pEm->pEnemy_neck = &pEm->Be_flg;
    return;
  }
  L_max = Lim;
  ppEm = &G.pEnemy[1];
  do {
    pAem = *ppEm;
    if (!(pAem->Be_flg & BE_ACTIVE) || (pAem->Type & (TYPE_SCE | TYPE_NO_MOVE))) {
      ppEm++;
      continue;
    }
    L = pAem->L_pl;
    Flg = !Sca_ck_line((VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                       (VECTOR *)pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, 0x2080, 1)
          && !Goto00_ck(pEm, pAem->Pos_x, pAem->Pos_z, Dir);
    if (Flg) {
      if (!(pAem->Type & TYPE_NO_TARGET)) {
        if (L < L_max) {
          L_max = L;
          pLm = pAem;
        }
      } else if (L < DL_max) {
        DL_max = L;
        pDLm = pAem;
      }
    }
    ppEm++;
  } while (ppEm != pG->ppEnemy_end);
  if (pLm) {
    pEm->pEnemy_neck = &pLm->Be_flg;
    return;
  }
  if (pDLm) {
    pEm->pEnemy_neck = &pDLm->Be_flg;
    return;
  }
  pEm->pEnemy_neck = &pEm->Be_flg;
}

void pl_mv04_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  uchar Rot[3] = {80, 48, 32};
  long Ck;
  long Tmp;
  long Stick;
  long X;
  float f;
  long x;

  if (!pEm->Routine_2 || !pEm->Move_cnt) {
    Ck = pEm->Life;
    Tmp = pEm->D_life_u;
    pEm->D_life_u = 0;
    if (Ck <= 100) {
      pEm->D_life_u = 1;
    }
    if (G.Player.Poison_timer) {
      pEm->D_life_u = 1;
    }
    if (Ck <= 20) {
      pEm->D_life_u = 2;
    }
    if (Tmp != pEm->D_life_u) {
      pEm->Routine_2 = 0;
    }
  }
  X = (char)G.Padd_data[0][4];
  if (!(Key & (KEY_TURN_RIGHT | KEY_TURN_LEFT)) && X >= Stick_th_m && X <= Stick_th_p) {
    Pl_view_dir_set();
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
  }
  if (G.Key_idx < 2) {
    Stick = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick = (char)G.Padd_data[0][5];
    f = x * x + Stick * Stick;
    Stick_len = f * Fm_rsqrt(f);
    Stick = Stick_len;
  }
  if ((Key & KEY_BACK) && Stick < Stick2_th_m) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_BACK_WALK, 0, 0);
  }
  if ((Key & KEY_FORWARD) || Stick > Stick2_th_p) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WALK, 0, 0);
    if (((Key & KEY_RUN) || Stick > Stick_run_th) && !(G.Status_flg & STAT_PUSHING)) {
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_RUN, 0, 0);
    }
  }
  if (Key & KEY_TURN_RIGHT) {
    pEm->Cdir_y += Rot[pEm->D_life_u];
  } else if (Key & KEY_TURN_LEFT) {
    pEm->Cdir_y -= Rot[pEm->D_life_u];
  } else {
    Pl_stick_turn(pEm, Rot[pEm->D_life_u]);
  }
  if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
    if ((pEm->Sca_info >> 16) & 0x10) {
      Sca_hit_stairs(pEm, 450, pStairs);
      return;
    }
    if (Oma_pl_updown_ck(pEm->Id + 4)) {
      return;
    }
    if (Key_trg & KEY_ACTION) {
      G.Status_flg |= STAT_ACTION_TRG;
    }
  }
  if ((Key & KEY_AIM) && (pEm->Type & PL_TYPE_WEAPON_MASK)) {
    SET_ROUTINE(pEm, RT_MOVE, PL_MV_WEAPON, PL_WEP_RAISE, 0);
  }
}

void pl_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SVECTOR Sv;
  PARTS_W *pP;

  switch (pEm->Routine_2) {
    case 0:
      *(ulong *)&pEm->Move_no = (Pl_rot_mot[pEm->D_life_u] << 24) + 0x700;
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Spd_x = 0;
      pEm->Spd_z = 0;
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
    case 1:
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_WALK;
      }
      if (pEm->Water && (pEm->Move_cnt & 1)) {
        pP = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 300;
        Sv.vz = 0;
        if (pEm->Water < pP[11].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[11].Workm, &Sv);
        }
        pP = pEm->pSin_parts_ptr;
        if (pEm->Water < pP[14].Workm.t[1] + 300) {
          Esp_call(ESP_BIT(ESP_SPLASH, 0x0, Rnd() * 4 + 0x60c), pEm->Cdir_y, &pP[14].Workm, &Sv);
        }
      }
      break;
  }
}

void pl_mv06_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, PL_MOT_CROUCH, 0, 7, 0);
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Spd_x = 0;
      G.Status_flg |= STAT_PL_BUSY | STAT_STATUS_LOCK;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      St.St_type = ST_TYPE_PICKUP;
      G.Status_flg |= STAT_STATUS_SCREEN;
      Game.Doordemo_flg = DOORDEMO_REQ;
      Game.Stop_bak = G.Stop_flg;
      pEm->Routine_2 = 3;
      break;
    case 4:
      SET_MOTION(pEm, PL_MOT_CROUCH, 0, 7, 0);
      pEm->Routine_2 = 5;
    case 5:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(8));
      break;
    case 6:
      Pl_view_dir_set();
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      G.Status_flg &= ~STAT_PL_BUSY;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      break;
  }
}

void pl_mv07_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar pl_mv07_mot[2] = {0, 3};
  SVECTOR Sv;
  PARTS_W *pP_ptr;

  Sv.pad = 0;
  Sv.vz = 0;
  Sv.vy = 0;
  Sv.vx = 0;
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, PL_W_MOT_WALK, 0, 7, 0);
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Be_flg |= BE_NO_PUSH;
    case 1:
      Goto01(pEm, pEm->Timer0, 80);
      if (!Goto01_ck(pEm, pEm->Timer0, 40)) {
        pEm->Routine_2 = 2;
        Goto01(pEm, pEm->Timer0, 80);
      }
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      break;
    case 2:
      *(ulong *)&pEm->Move_no = (pl_mv07_mot[pEm->Timer2] << 24) + 0x300;
      pEm->Routine_2 = 3;
      pEm->nFloor += pEm->Timer1;
      if (pEm->Timer2) {
        pEm->nFloor -= (uchar)pEm->Timer1 << 1;
      }
      pEm->pKage_work->pPos = &Pl_kage_pos;
      pEm->Timer0 = 0;
    case 3:
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Routine_2 = 4;
        SET_MOTION(pEm, pl_mv07_mot[pEm->Timer2] + 1, 0, 0, 0);
        if (!--pEm->Timer1) {
          pEm->Routine_2 = 5;
          SET_MOTION(pEm, pl_mv07_mot[pEm->Timer2] + 2, 0, 0, 0);
        }
      }
      Add_speedXYZ(pEm, 0, 0);
      if (!pEm->Timer2) {
        pEm->Timer0 -= 20;
        pEm->Kage_ofs += 20;
        if (pEm->Timer0 < -200) {
          pEm->Timer0 = -200;
          pEm->Kage_ofs = 200;
        }
      } else {
        pEm->Timer0 += 20;
        pEm->Kage_ofs += 20;
        if (pEm->Timer0 > 200) {
          pEm->Timer0 = 200;
          pEm->Kage_ofs = 200;
        }
      }
      Sv.vx = pEm->Timer0;
      goto kage_pos;
    case 4:
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8))) {
        if (!--pEm->Timer1) {
          pEm->Routine_2 = 5;
          SET_MOTION(pEm, pl_mv07_mot[pEm->Timer2] + 2, 0, 0, 0);
        }
      }
      goto spd_add;
    case 5:
      Spd_get(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, 0);
      if (Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8))) {
        pEm->Routine_2 = 6;
      }
    spd_add:
      Add_speedXYZ(pEm, 0, 0);
      Sv.vx = 200;
      if (!pEm->Timer2) {
        Sv.vx = -200;
      }
    kage_pos:
      ApplyMatrixSV(&pEm->M, &Sv, &Sv);
      pP_ptr = pEm->pSin_parts_ptr;
      Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
      Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
      Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
      break;
    case 6:
      SET_MOTION(pEm, PL_W_MOT_WALK, 0, 7, 0);
      pEm->Routine_2 = 7;
      pEm->Timer0 = 200;
      if (!pEm->Timer2) {
        pEm->Timer0 = -200;
      }
    case 7:
      if (pEm->Timer2) {
        pEm->Timer0 -= 50;
        pEm->Kage_ofs -= 50;
        if (pEm->Timer0 < 0) {
          pEm->Timer0 = 0;
          pEm->Kage_ofs = 0;
        }
      } else {
        pEm->Timer0 += 50;
        pEm->Kage_ofs -= 50;
        if (pEm->Timer0 > 0) {
          pEm->Timer0 = 0;
          pEm->Kage_ofs = 0;
        }
      }
      Sv.vx = pEm->Timer0;
      ApplyMatrixSV(&pEm->M, &Sv, &Sv);
      pP_ptr = pEm->pSin_parts_ptr;
      Pl_kage_pos.vx = Sv.vx + pP_ptr->Workm.t[0];
      Pl_kage_pos.vy = Sv.vy + pP_ptr->Workm.t[1];
      Pl_kage_pos.vz = Sv.vz + pP_ptr->Workm.t[2];
      Spd_get(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      Add_speedXZ(pEm, 0);
      if (pEm->Move_cnt >= 10) {
        pEm->Be_flg &= ~BE_NO_SCA;
        Pl_view_dir_set();
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
        G.Status_flg &= ~STAT_STATUS_LOCK;
        pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
        pEm->Be_flg &= ~BE_NO_PUSH;
        pEm->pKage_work->pPos = (VECTOR *)pEm->pSin_parts_ptr->Workm.t;
      }
      break;
  }
  if (*pEm->pNow_seq & SEQF_STEP) {
    Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
    G.Room_player_flg |= ROOM_PL_RUN;
  }
}

void pl_mv08_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      pEm->Move_no = 6;
      if (pEm->Routine_2 & 2) {
        pEm->Move_no = 7;
      }
      pEm->Hokan_flg = 7;
      pEm->Move_cnt = 0;
      SET_MOTION(pEm, PL_W_MOT_WALK, 0, 7, 0);
      pEm->Spd_x = 50;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Be_flg |= BE_NO_PUSH;
    case 1:
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (pEm->Cdir_y & 0x200) {
        pEm->Cdir_y += (pEm->Cdir_y >> 2) & 0xff;
      } else {
        pEm->Cdir_y -= (pEm->Cdir_y >> 2) & 0xff;
      }
      if (!(pEm->Cdir_y & 0x3e0)) {
        pEm->Cdir_y &= 0xff00;
        pEm->Routine_3 = 2;
        if (pEm->Routine_2 & 2) {
          pEm->Routine_1 = PL_MV_JUMP_DOWN;
          pEm->Routine_3 = 0;
        }
      }
      return;
    case 2:
      pEm->Routine_3 = 3;
      pEm->Move_no = 6;
      pEm->Hokan_flg = 3;
    case 3:
      if (pEm->pOn_om) {
        Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 4);
      }
      if (pEm->Move_cnt == 17) {
        pEm->Damage_cnt |= DAMAGE_LOCK;
        pEm->nFloor++;
        pEm->Be_flg |= BE_NO_SCA;
      }
      if (pEm->Id != PL_SHERRY) {
        if (pEm->Move_cnt == 29) {
          pEm->Spd_x = 1000;
          Add_speedXZ(pEm, 0);
          pEm->Pos_y -= 1800;
          pEm->Ground -= 1800;
        }
        if (pEm->Move_cnt == 49) {
          pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
          pEm->Be_flg &= ~BE_NO_PUSH;
          pEm->Be_flg &= ~BE_NO_SCA;
        }
      } else {
        if (pEm->Move_cnt == 57 && (Rnd() & 3)) {
          SET_MOTION(pEm, 6, 86, 5, 0);
        }
        if (pEm->Move_cnt == 99) {
          pEm->Spd_x = 548;
          Add_speedXZ(pEm, 0);
          pEm->Pos_y -= 1800;
          pEm->Ground -= 1800;
        }
        if (pEm->Move_cnt == 119) {
          pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
          pEm->Be_flg &= ~BE_NO_PUSH;
          pEm->Be_flg &= ~BE_NO_SCA;
        }
      }
      pEm->Routine_3 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(4));
      if (pEm->Water < pEm->Ground && pEm->Move_cnt < 15 && (pEm->Move_cnt & 1)) {
        Pl_water(pEm);
      }
      break;
    case 4:
      if (pEm->pOn_om) {
        Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 1000);
      }
      pEm->Routine_1 = PL_MV_IDLE;
      pEm->Routine_2 = 0;
      pEm->Routine_3 = 0;
      G.Status_flg &= ~STAT_STATUS_LOCK;
      return;
  }
  if (*pEm->pNow_seq & SEQF_STEP) {
    Snd_se_walk(1, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
    G.Room_player_flg |= ROOM_PL_RUN;
  }
}

void pl_mv09_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  OBJ_MODEL_WORK *pOm;
  short t;

  switch (pEm->Routine_3) {
    case 0:
      pEm->Routine_3 = 1;
      SET_MOTION(pEm, 7, 0, 7, 0);
      pEm->Be_flg |= BE_NO_PUSH;
    case 1:
      pEm->Routine_3 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8));
      if (pEm->Id != PL_SHERRY) {
        if (pEm->Move_cnt == 14) {
          pEm->Routine_3 = 2;
        }
      } else if (pEm->Move_cnt == 26) {
        pEm->Routine_3 = 2;
      }
      break;
    case 2:
      pEm->Routine_3 = 3;
      SET_MOTION(pEm, 8, 0, 0, 0);
      pEm->Spd_x = 1000;
      pEm->Timer0 = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Timer0 = 5;
      pEm->Pos_y += 550;
      if (pEm->Id == PL_SHERRY) {
        pEm->Spd_x = 600;
        pEm->Timer0 = 3;
        pEm->Pos_y -= 400;
      }
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      pEm->Timer3 = 0;
      pEm->nFloor--;
      pEm->Sca_old_x = pEm->Pos_x;
      pEm->Sca_old_z = pEm->Pos_z;
    case 3:
      t = pEm->Timer0++;
      pEm->Pos_y += t * 30;
      pEm->Ground = Sca_get_ground((VECTOR *)&pEm->Pos_x, pEm->Atd[0].At_w, 0x8000, 0);
      pEm->nFloor = pEm->Pos_y / -1800;
      for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
        if (pOm->Be_flg & BE_ACTIVE) {
          if (!(pOm->Be_flg & BE_NO_OBA)) {
            Oma_set_ofs(pOm);
            if (Omd_in_check((VECTOR *)&pEm->Pos_x, pOm, pEm->Atd[0].At_w, 0) &&
                pEm->Ground == pOm->Atd[0].Y - pOm->Atd[0].At_h) {
              pEm->pOn_om = pOm;
              break;
            }
          }
        }
      }
      if (pEm->pOn_om) {
        Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 48);
      }
      Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8));
      if (pEm->Water < pEm->Ground && !pEm->Timer3) {
        pEm->Timer3 = -123;
      }
      if (pEm->Timer3 & 0x7f) {
        pEm->Timer3--;
        Pl_water(pEm);
      }
      if (pEm->Pos_y > pEm->Ground - 300) {
        pEm->Routine_3 = 4;
        Rumble_pulse(1, 0);
        Rumble_set(6, 150, 0);
      }
      break;
    case 4:
      pEm->Routine_3 = 5;
      pEm->Move_no = 9;
      if ((pEm->Routine_2 & 0xc) > 4) {
        pEm->Move_no = 7;
      }
      pEm->Move_cnt = 4;
      pEm->Hokan_flg = 7;
      pEm->Pos_y = pEm->Ground;
      pEm->Damage_cnt &= DAMAGE_TIMER_MASK;
      pEm->Be_flg &= ~BE_NO_PUSH;
      Snd_se_walk(1, 4, pEm);
      G.Room_player_flg |= ROOM_PL_RUN;
    case 5:
      if (pEm->Move_cnt == 6) {
        Snd_se_walk(1, 7, pEm);
      }
      pEm->nFloor = pEm->Pos_y / -1800;
      if (pEm->pOn_om) {
        Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 48);
      }
      pEm->Routine_3 += Joint_move(pEm, (ulong)pEm->pRoom_kan_t_ptr, (ulong)pEm->pRoom_seq_t_ptr, JOINT_BLEND(8));
      break;
    case 6:
      G.Status_flg &= ~STAT_STATUS_LOCK;
      if (pEm->pOn_om) {
        Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 1000);
      }
      pEm->Routine_1 = PL_MV_IDLE;
      pEm->Routine_2 = 0;
      pEm->Routine_3 = 0;
      break;
  }
}

void pl_mv0a_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
  long Stick2;
  float f;
  long x;

  if (G.Key_idx < 2) {
    Stick2 = (char)G.Padd_data[0][5];
  } else {
    x = (char)G.Padd_data[0][4];
    Stick2 = (char)G.Padd_data[0][5];
    f = x * x + Stick2 * Stick2;
    Stick_len = f * Fm_rsqrt(f);
    Stick2 = Stick_len;
  }
  if ((!(Key & KEY_AIM_UP) && Stick2 <= Stick2_th_p || !(G.Status_flg & STAT_PUSHING)) && pEm->Routine_2 == 5) {
    pEm->Routine_2 = 6;
    pEm->Move_no = PL_MOT_PUSH_START;
    pEm->Move_cnt = 0;
    pEm->Hokan_flg = 7;
    Snd_se_stad(SE_BIT(SE_ROOM, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
    Rumble_clear();
  }
}

void pl_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Move_no = (Pl_walk_mot[pEm->D_life_u] << 24) + 0x700;
    case 1:
      if (*pEm->pNow_seq & SEQF_STEP) {
        Snd_se_walk(1, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_RUN;
      }
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (pEm->Cdir_y & 0x200) {
        pEm->Cdir_y += (pEm->Cdir_y >> 2) & 0xff;
      } else {
        pEm->Cdir_y -= (pEm->Cdir_y >> 2) & 0xff;
      }
      if (!(pEm->Cdir_y & 0x3e0)) {
        pEm->Cdir_y &= 0xff00;
        pEm->Routine_2 = 2;
      }
      break;
    case 2:
      pEm->Routine_2 = 3;
      SET_MOTION(pEm, PL_MOT_PUSH_START, 0, 7, 0);
    case 3:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 4:
      pEm->Routine_2 = 5;
      SET_MOTION(pEm, PL_MOT_PUSH, 0, 7, 0);
    case 5:
      if (pEm->Move_cnt == 1) {
        Snd_se_stad(SE_BIT(SE_ROOM, 4, SE_3D), (VECTOR *)&pEm->Pos_x);
        Rumble_pulse(2, 0);
        Rumble_set(3, 150, 0);
        Rumble_ramp(20, 150, 0, 3);
      }
      Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      if (pEm->Id == PL_SHERRY) {
        pEm->Spd_x = 5;
      }
      if (*pEm->pNow_seq & SEQF_OTHER_FOOT) {
        if (pEm->Id != PL_SHERRY) {
          Foot_set_pl(pEm, 1, 0);
        } else {
          Foot_set_pl(pEm, 1, 1);
        }
      }
      pEm->Spd_z = 0;
      Add_speedXZ(pEm, 0);
      break;
    case 6:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_REVERSE | JOINT_BLEND(8));
      break;
    case 7:
      Pl_view_dir_set();
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      break;
  }
}

void pl_mv0b_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg) {
}

void pl_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  uchar pl_mv07_mot[2] = {0, 3};
  SVECTOR Sv = {0, 0, 0};

  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, PL_W_MOT_WALK, 0, 7, 0);
      pEm->Routine_2 = 1;
      G.Status_flg |= STAT_STATUS_LOCK;
      pEm->Damage_cnt |= DAMAGE_LOCK;
    case 1:
      if (pEm->Cdir_y & 0x200) {
        pEm->Cdir_y += (pEm->Cdir_y >> 2) & 0xff;
      } else {
        pEm->Cdir_y -= (pEm->Cdir_y >> 2) & 0xff;
      }
      if (!(pEm->Cdir_y & 0x3e0)) {
        pEm->Cdir_y &= 0xff00;
        pEm->Routine_2 = 2;
        pEm->Timer0 = 45;
      }
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      break;
    case 2:
      Spd_get(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, 0);
      Joint_move(pEm, (ulong)pEm->pSub0_kan_t_ptr, (ulong)pEm->pSub0_seq_t_ptr, JOINT_BLEND(8));
      if (--pEm->Timer0 == -1) {
        Pl_view_dir_set();
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      }
      Add_speedXZ(pEm, 0);
      break;
  }
  if (*pEm->pNow_seq & SEQF_STEP) {
    Snd_se_walk(0, ((*pEm->pNow_seq & SEQF_OTHER_FOOT) >> 13) * 3 + 4, pEm);
    G.Room_player_flg |= ROOM_PL_WALK;
  }
}

void Pl_damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.Status_flg |= STAT_STATUS_LOCK;
  (*Pl_dm[pEm->Routine_1])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

void pl_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, PL_MOT_FLINCH, 0, 3, 0);
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Spd_x = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      if (!pEm->Routine_1) {
        Snd_se_stad(SE_BIT(SE_CORE, 0, SE_3D), (VECTOR *)&pEm->Pos_x);
      } else {
        Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), (VECTOR *)&pEm->Pos_x);
      }
      pEm->Neck_flg |= NECK_FORWARD;
      pEm->Be_flg &= ~BE_NO_PUSH;
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      Pl_view_dir_set();
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
      pEm->Status_flg |= ACT_DAMAGE_SKIP;
      break;
  }
}

void pl_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      pEm->Routine_2 = 1;
      pEm->Spd_z = 0;
      *(ulong *)&pEm->Move_no = (((pEm->Routine_1 & 1) + PL_MOT_STAGGER_BACK) << 24) + 0x300;
      *(ulong *)&pEm->Spd_x = (pEm->Routine_1 & 1) * 400 - 200;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(((pEm->Routine_1 & 1) + 1) << 16 | 0x4000001, (VECTOR *)&pEm->Pos_x);
      pEm->Neck_flg |= NECK_FORWARD;
      pEm->Be_flg &= ~BE_NO_PUSH;
    case 1:
      if (pEm->Hokan_flg) {
        Add_speedXZ(pEm, 0);
      }
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(4));
      break;
    case 2:
      Pl_view_dir_set();
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
      pEm->Status_flg |= ACT_DAMAGE_SKIP;
      break;
  }
}

void pl_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 2, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = -800;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg |= NECK_FORWARD;
      Snd_se_stad(SE_BIT(SE_CORE, 1, SE_3D), &pEm->Pos_x);
      pEm->Be_flg &= ~BE_NO_PUSH;
    case 1:
      if (!pEm->Hokan_flg) {
        pEm->Routine_2 = 2;
      }
      Add_speedXZ(pEm, 0);
      Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      pEm->Spd_x += 150;
      if (pEm->Sca_info & 1) {
        pEm->Routine_2 = 5;
      }
      break;
    case 2:
      SET_MOTION(pEm, 3, 0, 3, 0);
      pEm->Routine_2 = 3;
      Snd_se_stad(SE_BIT(SE_ROOM, 42, SE_3D), &pEm->Pos_x);
    case 3:
      Add_speedXZ(pEm, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      pEm->Spd_x += 15;
      if (pEm->Spd_x > 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 4:
      Pl_view_dir_set();
      SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
      pEm->Damage_cnt = 0;
      pEm->Neck_flg &= ~NECK_FORWARD;
      break;
    case 5:
      SET_MOTION(pEm, 0, 0, 3, 0);
      pEm->Routine_2 = 6;
      Snd_se_stad(SE_BIT(SE_ROOM, 41, SE_3D), &pEm->Pos_x);
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      Rumble_pulse(1, 0);
      Rumble_set(5, 250, 0);
    case 6:
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      break;
    case 7:
      SET_MOTION(pEm, 4, 0, 3, 0);
      pEm->Routine_2 = 8;
      pEm->Timer0 = 30;
      if (pEm->Life < 150) {
        pEm->Timer0 = 60;
      }
      if (pEm->Life < 70) {
        pEm->Timer0 += 50;
      }
      if (pEm->Life < 30) {
        pEm->Timer0 += 50;
      }
      if (!pEm->Life) {
        pEm->Timer0 += 100;
      }
    case 8:
      Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4));
      pEm->Timer0 = pEm->Timer0 - 1 - Gacha_ch() * 5;
      if (pEm->Timer0 < 0) {
        pEm->Routine_2 = 9;
      }
      break;
    case 9:
      SET_MOTION(pEm, 1, 0, 3, 0);
      pEm->Routine_2 = 10;
      pEm->Damage_cnt = 0;
    case 10:
      if (Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Routine_2 = 11;
        SET_MOTION(pEm, PL_MOT_CROUCH, 0, 3, 0);
      }
      break;
    case 11:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4))) {
        pEm->Routine_2 = 4;
      }
      break;
  }
}

void pl_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, 5, 0, 3, 0);
      pEm->Routine_2 = 1;
      pEm->Spd_x = 400;
      pEm->Spd_y = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      pEm->Neck_flg |= NECK_FORWARD;
      Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      pEm->Be_flg &= ~BE_NO_PUSH;
    case 1:
      if (pEm->Move_cnt == 5 && G.Player.Hokan_flg == 3) {
        Snd_se_stad(SE_BIT(SE_CORE, 2, SE_3D), &pEm->Pos_x);
      }
      Add_speedXZ(pEm, 0);
      pEm->Routine_2 += Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4));
      if (pEm->Hokan_flg) {
        pEm->Spd_x -= 20;
      } else {
        pEm->Spd_x -= 50;
      }
      if (pEm->Spd_x < 0) {
        pEm->Spd_x = 0;
      }
      break;
    case 2:
      SET_MOTION(pEm, 4, 0, 3, 0);
      pEm->Routine_2 = 3;
      pEm->Timer0 = 30;
      if (pEm->Life < 150) {
        pEm->Timer0 = 60;
      }
      if (pEm->Life < 70) {
        pEm->Timer0 += 50;
      }
      if (pEm->Life < 30) {
        pEm->Timer0 += 50;
      }
      if (!pEm->Life) {
        pEm->Timer0 += 100;
      }
    case 3:
      Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4));
      pEm->Timer0 = pEm->Timer0 - 1 - Gacha_ch() * 3;
      if (pEm->Timer0 < 0) {
        pEm->Routine_2 = 4;
      }
      break;
    case 4:
      SET_MOTION(pEm, 1, 0, 3, 0);
      pEm->Routine_2 = 5;
      pEm->Damage_cnt = 0;
    case 5:
      if (Joint_move(pEm, (ulong)pEm->pSub1_kan_t_ptr, (ulong)pEm->pSub1_seq_t_ptr, JOINT_BLEND(4))) {
        pEm->Routine_2 = 6;
        SET_MOTION(pEm, PL_MOT_CROUCH, 0, 3, 0);
      }
      break;
    case 6:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, JOINT_REVERSE | JOINT_BLEND(4))) {
        Pl_view_dir_set();
        SET_ROUTINE(pEm, RT_MOVE, PL_MV_IDLE, 0, 0);
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~NECK_FORWARD;
      }
      break;
  }
}

void Pl_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.Status_flg |= STAT_STATUS_LOCK;
  (*Pl_die_t[pEm->Routine_1])(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

void pl_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_2) {
    case 0:
      SET_MOTION(pEm, PL_MOT_DIE_FACE_DOWN, 0, 7, 0);
      pEm->Routine_2 = 1;
      *(ulong *)&pEm->Spd_x = 0;
      pEm->Spd_z = 0;
      pEm->Damage_cnt |= DAMAGE_LOCK;
      Snd_se_stad(SE_BIT(SE_CORE, 3, SE_3D), (VECTOR *)&pEm->Pos_x);
      pEm->Neck_flg = NECK_OFF;
      Rumble_pulse(3, 0);
      Rumble_set(8, 200, 0);
      Rumble_ramp(90, 200, 0, 8);
    case 1:
      pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(8));
      break;
    case 2:
      SET_ROUTINE(pEm, RT_DEAD, 0, 0, 0);
      break;
  }
  if (!pEm->Hokan_flg) {
    Foot_set_pl(pEm, 0, 1);
  }
}

void Pl_Em_damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.Status_flg |= STAT_STATUS_LOCK;
  pEm->Be_flg &= ~BE_NO_PUSH;
  (*G.pPldamage_Em[pEm->pEnemy_ptr->Id - 0x10])(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

void Pl_Em_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  G.Status_flg |= STAT_STATUS_LOCK;
  pEm->Be_flg &= ~BE_NO_PUSH;
  (*G.pPldie_Em[pEm->pEnemy_ptr->Id - 0x10])(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

void Pl_dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  KAGE_WORK *pKage;

  pKage = pEm->pKage_work;
  switch (pEm->Routine_1) {
    case 0:
      pEm->Routine_1 = 1;
      Kage_work9_color_set(pKage, G.Kage_rgb);
      pEm->Timer0 = 60;
    case 1:
      pKage->Half_x += 8;
      pKage->Half_z += 8;
      if (--pEm->Timer0 == -1) {
        pEm->Routine_1 = 2;
      }
      break;
  }
}

ulong Pl_life_down(long Down_life, ulong Mode) {
  ENEMY_WORK *pPl;

  pPl = (ENEMY_WORK *)&G.Player;
  if (Down_life < 41) {
    Down_life += Down_life >> 1;
  }
  pPl->Life -= Down_life;
  if (Mode == LIFE_DOWN_NO_KILL) {
    if (pPl->Life < 0) {
      pPl->Life = 0;
      pPl->Status_flg |= ACT_LAST_HIT;
      return LIFE_LAST_HIT;
    }
    return 0;
  } else if (Mode == LIFE_DOWN_CAN_KILL) {
    if (pPl->Life < 0) {
      if (pPl->Life >= -14 && !(pPl->Status_flg & ACT_LAST_HIT)) {
        pPl->Life = 0;
        pPl->Status_flg |= ACT_LAST_HIT;
        return LIFE_LAST_HIT;
      }
      pPl->Damage_cnt |= DAMAGE_LOCK;
      G.System_flg |= SYS_PL_DEAD;
      return LIFE_DEAD;
    }
    return 0;
  }
}

ulong Pl_life_up(long Up_life) {
  ENEMY_WORK *pPl;

  pPl = (ENEMY_WORK *)&G.Player;
  pPl->Life += Up_life;
  pPl->Status_flg &= ~ACT_LAST_HIT;
  if (pPl->Life > pPl->Max_life) {
    pPl->Life = pPl->Max_life;
  }
}

void Pl_gun_flare(ENEMY_WORK *pEm, PARTS_W *pP) {
  SVECTOR Sb;
  MATRIX M;
  SVECTOR Sv;
  VECTOR Vd;
  VECTOR V0;
  VECTOR V1;
  VECTOR V2;
  RCUT *pC;
  short *pT;
  ulong n;
  ulong k;

  long x, y, z;

  if (G.Enemy_num < 3 && (n = Pl_flare_type[pEm->Type & PL_TYPE_WEAPON_MASK])) {
    pC = &G.pRoom->pRcut[G.Cut_no];
    V0.vx = pC->View_p[0] - pP->Workm.t[0];
    V0.vy = pC->View_p[1] - pP->Workm.t[1];
    V0.vz = pC->View_p[2] - pP->Workm.t[2];
    k = n - 1;
    pT = Pl_flare_tbl[k];
    VectorNormal(&V0, &V0);
    Sv.vx = pT[1];
    Sv.vy = pT[2];
    Sv.vz = 0;
    ApplyMatrix(&pP->Workm, &Sv, &V1);
    VectorNormal(&V1, &V1);
    if (V0.vx * V1.vx + V0.vy * V1.vy + V0.vz * V1.vz > 0xff069c) {
      x = pC->View_r[0] - pC->View_p[0];
      z = pC->View_r[2] - pC->View_p[2];
      Vd.vx = x;
      y = pC->View_r[1] - pC->View_p[1];
      Vd.vy = y;
      Vd.vz = z;
      VectorNormal(&Vd, &Vd);
      Sv.vx = pC->View_p[0] + (Vd.vx >> 3) - (Rnd() - 0x80);
      Sv.vy = pC->View_p[1] + (Vd.vy >> 3) - (Rnd() - 0x80);
      Sv.vz = pC->View_p[2] + (Vd.vz >> 3) - (Rnd() - 0x80);
      Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
      if (k) {
        Sb.vx = pC->View_p[0] + (Vd.vx >> 3);
        Sb.vy = pC->View_p[1] + (Vd.vy >> 3);
        Sb.vz = pC->View_p[2] + (Vd.vz >> 3);
        Sv.vx = Sb.vx - (short)(Rnd() * 2 - 0x100);
        Sv.vy = Sb.vy - (short)(Rnd() * 2 - 0x100);
        Sv.vz = Sb.vz - (short)(Rnd() * 2 - 0x100);
        Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
        Sv.vx = Sb.vx - (short)(Rnd() * 2 - 0x100);
        Sv.vy = Sb.vy - (short)(Rnd() * 2 - 0x100);
        Sv.vz = Sb.vz - (short)(Rnd() * 2 - 0x100);
        Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
        Sv.vx = Sb.vx - (short)(Rnd() * 2 - 0x100);
        Sv.vy = Sb.vy - (short)(Rnd() * 2 - 0x100);
        Sv.vz = Sb.vz - (short)(Rnd() * 2 - 0x100);
        Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
        Sv.vx = Sb.vx - (short)(Rnd() * 2 - 0x100);
        Sv.vy = Sb.vy - (short)(Rnd() * 2 - 0x100);
        Sv.vz = Sb.vz - (short)(Rnd() * 2 - 0x100);
        Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
        Sv.vx = Sb.vx - (short)(Rnd() * 2 - 0x100);
        Sv.vy = Sb.vy - (short)(Rnd() * 2 - 0x100);
        Sv.vz = Sb.vz - (short)(Rnd() * 2 - 0x100);
        Esp_call(ESP_BIT(ESP_FLARE, 0x0, 0x2c8), 0, &GsIDMATRIX, &Sv);
      }
    }
  }
}
