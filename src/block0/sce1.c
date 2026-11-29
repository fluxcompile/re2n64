#include "common/common.h"

#define SCE_VAR(n) ((&G.F_atari)[n])
#include "block0/om.h"
#include "block0/sce.h"

ulong While_main(SCE_TASK *pSce, uchar *pData, uchar Ofs);
long Load_member_branch(ENEMY_WORK *pW, ulong Member);

extern ulong (*Sce_jmp_tbl[])(SCE_TASK *pSce);
extern DOOR_WORK *pDwork[];

ushort Swap16(short x);

void Replace_rdt(void);
extern ulong (*Sce_at_jump_tbl[])(void *p);
void Om_init(ulong Om_no, void *pTmd_adr);
void Oma_set_ofs(OBJ_MODEL_WORK *pOm);

void Cut_chg_main(ulong Cut_no);
void Member_set_branch(ENEMY_WORK *pEm, ulong Id, long Data);
short *Load_member_addr_branch(ENEMY_WORK *pW, ulong Member);

typedef struct {
  uchar Sce_type;
  uchar Sat;
  uchar nFloor;
  uchar Super;
  short X;
  short Z;
  ushort W;
  ushort D;
  ushort Iitem;
  short Inum;
  ushort Flg;
  uchar Om_no;
  uchar Action;
} AOT_ITEM;

extern long Rand_seed;
extern RND_TBL *Rnd_item_tbl[];
extern long Rnd_seed_tbl[];

#define RND_F(dst, k, lo)                                                                                              \
{                                                                                                                      \
  float f;                                                                                                             \
  float a;                                                                                                             \
  float frac;                                                                                                          \
                                                                                                                       \
  Rand_seed = Rand_seed * 0x41c64e6d + 12345;                                                                        \
  f = (double)(((Rand_seed >> 16) & 0x7fff) % 32767) / 32767.0 * k + lo;                                              \
  a = f < 0 ? -f : f;                                                                                                  \
  frac = a;                                                                                                            \
  frac -= (long)frac;                                                                                                  \
  if (frac > 0.5) {                                                                                                    \
    if (f > 0.0) {                                                                                                     \
      f += 1.0 - frac;                                                                                                 \
    } else {                                                                                                           \
      f -= frac;                                                                                                       \
    }                                                                                                                  \
  } else {                                                                                                             \
    if (f >= 0.0) {                                                                                                    \
      f -= frac;                                                                                                       \
    } else {                                                                                                           \
      f -= 1.0 - frac;                                                                                                 \
    }                                                                                                                  \
  }                                                                                                                    \
  dst = f;                                                                                                             \
}

#define RND_I(k) RND_F(g, k, 0.0)

ulong Aot_on(SCE_TASK *pSce);
ulong Aot_reset(SCE_TASK *pSce);
ulong Break(SCE_TASK *pSce);
ulong Cmp(SCE_TASK *pSce);
ulong Cut_chg(SCE_TASK *pSce);
ulong Cut_replace(SCE_TASK *pSce);
ulong Do(SCE_TASK *pSce);
ulong Edwhile(SCE_TASK *pSce);
ulong Evt_end(SCE_TASK *pSce);
ulong Ewhile(SCE_TASK *pSce);
ulong For(SCE_TASK *pSce);
ulong For2(SCE_TASK *pSce);
ulong Item_aot_set(SCE_TASK *pSce);
ulong Item_aot_set_4p(SCE_TASK *pSce);
ulong Member_calc(SCE_TASK *pSce);
ulong Member_calc2(SCE_TASK *pSce);
ulong Member_cmp(SCE_TASK *pSce);
ulong Member_copy(SCE_TASK *pSce);
ulong Member_set(SCE_TASK *pSce);
ulong Member_set2(SCE_TASK *pSce);
ulong Message_on(SCE_TASK *pSce);
ulong Next(SCE_TASK *pSce);
ulong Obj_model_set(SCE_TASK *pSce);
ulong Parts_set(SCE_TASK *pSce);
ulong Rbj_reset(SCE_TASK *pSce);
ulong Set(SCE_TASK *pSce);
ulong Sleep(SCE_TASK *pSce);
ulong Sleeping(SCE_TASK *pSce);
ulong Super_on(SCE_TASK *pSce);
ulong Super_reset(SCE_TASK *pSce);
ulong Super_set(SCE_TASK *pSce);
ulong Switch(SCE_TASK *pSce);
ulong While(SCE_TASK *pSce);
ulong Work_set(SCE_TASK *pSce);
ulong Wsleeping(SCE_TASK *pSce);

void Col_chg_set();
void Door_model_set();
void Kage_set();
void Light_kido_set();
void Light_kido_set2();
void Mizu_div_set();
void Movie_on();
void Plc_dest();
void Plc_motion();
void Plc_neck();
void Sce_Item_lost();
void Sce_bgm_control();
void Sce_bgmtbl_set();
void Sce_em_line_ck();
void Sce_em_set();
void Sce_espr3d_on();
void Sce_espr3d_on2();
void Sce_espr_control();
void Sce_espr_kill();
void Sce_espr_kill2();
void Sce_espr_kill_mat();
void Sce_espr_on();
void Sce_espr_on2();
void Sce_fade_adjust();
void Sce_fade_set();
void Sce_item_get();
void Sce_item_num_ck();
void Sce_item_take();
void Sce_key_ck();
void Sce_line_end();
void Sce_line_main();
void Sce_line_start();
void Sce_partner_life_set();
void Sce_parts_bomb();
void Sce_parts_down();
void Sce_pl_heal();
void Sce_poison_ck();
void Sce_poison_cure();
void Sce_rumble_pulse();
void Sce_rumble_ramp();
void Sce_rumble_set();
void Sce_shake_on();
void Sce_status_set();
void Sce_trg_ck();
void Se_on();
void Splc_ret();
void Weapon_chg();
void Xa_on();
void Xa_vol();
OM_LINK *pOm_common = 0;
ulong (*Sce_jmp_tbl[142])(SCE_TASK *pSce) = {
  Nop, Evt_end, Evt_next, Evt_chain, Evt_exec, Evt_kill, Ifel_ck, Else_ck, Endif, Sleep, Sleeping, Wsleep, Wsleeping,
  For, Next, While, Ewhile, Do, Edwhile, Switch, Case, Default, Eswitch, Goto, Gosub, Return, Break, For2, Break_point,
  Work_copy, Nop, Nop, Nop, Ck, Set, Cmp, Save, Copy, Calc, Calc2, Sce_rnd, Cut_chg, Cut_old, Message_on, Aot_set,
  Obj_model_set, Work_set, Speed_set, Add_speed, Add_aspeed, Pos_set, Dir_set, Member_set, Member_set2, Se_on,
  Sca_id_set, Flr_set, Dir_ck, Sce_espr_on, Door_aot_set, Cut_auto, Member_copy, Member_cmp, Plc_motion, Plc_dest,
  Plc_neck, Plc_ret, Plc_flg, Sce_em_set, Col_chg_set, Aot_reset, Aot_on, Super_set, Super_reset, Plc_gun, Cut_replace,
  Sce_espr_kill, Door_model_set, Item_aot_set, Sce_key_ck, Sce_trg_ck, Sce_bgm_control, Sce_espr_control, Sce_fade_set,
  Sce_espr3d_on, Member_calc, Member_calc2, Sce_bgmtbl_set, Plc_rot, Xa_on, Weapon_chg, Plc_cnt, Sce_shake_on,
  Mizu_div_set, Keep_Item_ck, Xa_vol, Kage_set, Cut_be_set, Sce_Item_lost, Plc_gun_eff, Sce_espr_on2, Sce_espr_kill2,
  Plc_stop, Aot_set_4p, Door_aot_set_4p, Item_aot_set_4p, Light_pos_set, Light_kido_set, Rbj_reset, Sce_scr_move,
  Parts_set, Movie_on, Splc_ret, Splc_sce, Super_on, Mirror_set, Sce_fade_adjust, Sce_espr3d_on2, Sce_item_get,
  Sce_line_start, Sce_line_main, Sce_line_end, Sce_parts_bomb, Sce_parts_down, Light_color_set, Light_pos_set2,
  Light_kido_set2, Light_color_set2, Se_vol, Sce_item_num_ck, Sce_espr_kill_mat, Sce_pl_heal, Sce_status_set,
  Sce_em_line_ck, Sce_poison_ck, Sce_poison_cure, Sce_item_take, Sce_partner_life_set, Sce_rumble_pulse, Sce_rumble_set,
  Sce_rumble_ramp, 0
};
SCENARIO Sce = {
  {
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
      0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, 0,
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}, 0,
      {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
  },
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
uchar Subpl_walk_80114F40[32][2] = {
  {20, 16}, {70, 48}, {20, 16}, {70, 48}, {60, 48}, {50, 48}, {60, 48}, {65, 48},
  {60, 48}, {65, 48}, {30, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {50, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {70, 48},
  {75, 48}, {70, 48}, {75, 48}, {70, 48}, {75, 48}, {75, 48}, {70, 48}, {50, 48},
};
uchar Subpl_back_80114F80[32][2] = {
  {25, 16}, {55, 48}, {25, 16}, {55, 48}, {55, 48}, {35, 48}, {55, 48}, {55, 48},
  {55, 48}, {55, 48}, {25, 16}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {35, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {65, 48},
  {70, 48}, {65, 48}, {70, 48}, {65, 48}, {70, 48}, {70, 48}, {55, 48}, {35, 48},
};
uchar Subpl_dir_80114FC0[32][2] = {
  {0, 32}, {0, 88}, {0, 32}, {0, 88}, {0, 88}, {0, 80}, {0, 88}, {0, 88},
  {0, 88}, {0, 88}, {0, 32}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 80},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96},
  {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 96}, {0, 88}, {0, 80},
};
uchar Subpl_ato_80115000[32][2] = {
  {10, 8}, {45, 48}, {10, 8}, {45, 48}, {40, 48}, {30, 40}, {40, 48}, {40, 40},
  {40, 40}, {40, 40}, {10, 8}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {30, 40},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {45, 48},
  {40, 48}, {45, 48}, {40, 48}, {45, 48}, {40, 48}, {40, 48}, {45, 48}, {30, 40},
};
uchar Subpl_run_80115040[32][2] = {
  {30, 30}, {220, 72}, {30, 30}, {220, 72}, {190, 72}, {120, 64}, {190, 72}, {170, 72},
  {160, 60}, {170, 72}, {30, 30}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {120, 64},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {210, 72},
  {200, 72}, {210, 72}, {200, 72}, {210, 72}, {200, 72}, {200, 72}, {220, 72}, {120, 64},
};
uchar Em4a_zobiparts_tbl_80115080[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};
unsigned long *Flg_addr[36] = {
  &G.System_flg, &G.Status_flg, &G.Stop_flg, G.Scenario_flg, G.Common_flg, G.Room_flg, G.Enemy_flg, G.Enemy_flg2,
  G.Item_flg, G.Map_flg, G.Use_flg, (ulong *)&Moji.Mess_flg, (ulong *)&G.Room_enemy_flg,
  G.Pri_be_flg[0], G.Pri_be_flg[1], G.Pri_be_flg[2], G.Pri_be_flg[3], G.Pri_be_flg[4], G.Pri_be_flg[5],
  G.Pri_be_flg[6], G.Pri_be_flg[7], G.Pri_be_flg[8], G.Pri_be_flg[9], G.Pri_be_flg[10], G.Pri_be_flg[11],
  G.Pri_be_flg[12], G.Pri_be_flg[13], G.Pri_be_flg[14], G.Pri_be_flg[15],
  G.Zapping_flg, &G.Rbj_set_flg, G.Key_flg, &G.Map_c_flg[1], &G.Map_i_flg, G.Item_flg2, &G.Map_o_flg
};
ushort Calc_swap_flg = 0;
ushort D_80115122 = 0x0000;
ulong Rnd_pl_id = 0xFFFFFFFF;
ulong D_80115128[2] = {
  0x00000000, 0x00000000
};

ulong Break_point(SCE_TASK *pSce) {
  pSce->Data++;
  return 1;
}

ulong Nop(SCE_TASK *pSce) {
  pSce->Data++;
  return 1;
}

ulong Evt_end(SCE_TASK *pSce) {
  ulong Sub_ctr;
  uchar *D0;
  ulong *D1;

  Sub_ctr = pSce->Sub_ctr;
  if (Sub_ctr != 0) {
    Sub_ctr--;
    D0 = pSce->Ret_addr[Sub_ctr];
    D1 = &pSce->Stack[Sub_ctr][pSce->Ifel_ctr[Sub_ctr] + 1];
    pSce->Sub_ctr = Sub_ctr;
    pSce->Data = D0;
    pSce->pS_SP = D1;
    return 1;
  }
  pSce->Status = 0;
  return 2;
}

ulong Evt_next(SCE_TASK *pSce) {
  pSce->Data++;
  return 2;
}

ulong Evt_chain(SCE_TASK *pSce) {
  Event_init(pSce, pSce->Data[3]);
  return 1;
}

ulong Evt_exec(SCE_TASK *pSce) {
  ulong Task_level;
  ulong Evt_no;

  Task_level = pSce->Data[1];
  Evt_no = pSce->Data[3];
  pSce->Data += 4;
  Event_exec(Task_level, Evt_no);
  return 1;
}

ulong Evt_kill(SCE_TASK *pSce) {
  Sce.Sce_task[pSce->Data[1]].Status = 0;
  pSce->Data += 2;
  return 1;
}

ulong Ifel_ck(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;

  pData = pSce->Data + 4;
  pSce->Data = pData;
  D0 = *(ushort *)(pData - 2);
  pSce->Ifel_ctr[pSce->Sub_ctr]++;
  *pSce->pS_SP++ = (ulong)(pData + D0);
  return 1;
}

ulong Else_ck(SCE_TASK *pSce) {
  pSce->pS_SP--;
  pSce->Data += *(ushort *)(pSce->Data + 2);
  pSce->Ifel_ctr[pSce->Sub_ctr]--;
  return 1;
}

ulong Endif(SCE_TASK *pSce) {
  pSce->pS_SP--;
  pSce->Data += 2;
  pSce->Ifel_ctr[pSce->Sub_ctr]--;
  return 1;
}

ulong Sleep(SCE_TASK *pSce) {
  ulong Sub_ctr;
  uchar *p;

  p = pSce->Data++;
  Sub_ctr = pSce->Sub_ctr;
  pSce->Loop_ctr[Sub_ctr]++;
  pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] = *(short *)(p + 2);
  return 1;
}

ulong Sleeping(SCE_TASK *pSce) {
  ulong Sub_ctr;

  Sub_ctr = pSce->Sub_ctr;
  if (--pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] == 0) {
    pSce->Data += 3;
    pSce->Loop_ctr[Sub_ctr]--;
  }
  return 2;
}

ulong Wsleep(SCE_TASK *pSce) {
  pSce->Loop_ctr[pSce->Sub_ctr]++;
  pSce->Data++;
  return 1;
}

ulong Wsleeping(SCE_TASK *pSce) {
  if (G.Status_flg & STAT_XA_PLAY) {
    return 2;
  }
  if (Moji.Mess_flg & MESSF_ACTIVE) {
    return 2;
  }
  pSce->Data++;
  pSce->Loop_ctr[pSce->Sub_ctr]--;
  return 2;
}

ulong For(SCE_TASK *pSce) {
  ulong D0;
  ulong Sub_ctr;
  ulong Loop_ctr;
  uchar *pData;

  pData = pSce->Data;
  Sub_ctr = pSce->Sub_ctr;
  if (*(short *)(pData + 4)) {
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = *(short *)(pData + 2);
    pSce->Lcnt[Sub_ctr][Loop_ctr] = *(short *)(pData + 4);
    pData += 6;
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
  } else {
    D0 = *(short *)(pData + 2);
    pSce->Data = pData + D0 + 6;
  }
  return 1;
}

ulong For2(SCE_TASK *pSce) {
  ulong D0;
  ulong Sub_ctr;
  ulong Loop_ctr;
  uchar *pData;

  pData = pSce->Data;
  Sub_ctr = pSce->Sub_ctr;
  if (SCE_VAR(pData[5])) {
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = *(short *)(pData + 2);
    pSce->Lcnt[Sub_ctr][Loop_ctr] = SCE_VAR(pData[5]);
    pData += 6;
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
  } else {
    D0 = *(short *)(pData + 2);
    pSce->Data = pData + D0 + 6;
  }
  return 1;
}

ulong Next(SCE_TASK *pSce) {
  ulong D0;
  ulong Sub_ctr;

  Sub_ctr = pSce->Sub_ctr;
  D0 = pSce->Loop_ctr[Sub_ctr];
  if (--pSce->Lcnt[Sub_ctr][D0]) {
    pSce->Data = pSce->Lstack[Sub_ctr][D0];
  } else {
    pSce->Data += 2;
    pSce->Loop_ctr[Sub_ctr]--;
  }
  return 1;
}

ulong While(SCE_TASK *pSce) {
  ulong D0;
  ulong Loop_ctr;
  ulong Sub_ctr;
  uchar *pData;

  Sub_ctr = pSce->Sub_ctr;
  pData = pSce->Data;
  Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
  D0 = *(short *)(pData + 2);
  pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
  pData += 4;
  pSce->Data = pData;
  pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
  pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
  if (While_main(pSce, pData, pData[-3])) {
    return 1;
  }
  pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
  pSce->Loop_ctr[Sub_ctr]--;
  return 1;
}

ulong Ewhile(SCE_TASK *pSce) {
  ulong Sub_ctr;

  Sub_ctr = pSce->Sub_ctr;
  pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
  pSce->Loop_ctr[Sub_ctr]--;
  return 1;
}

ulong Do(SCE_TASK *pSce) {
  ulong D0;
  ulong Sub_ctr;
  ulong Loop_ctr;
  uchar *pData;

  Sub_ctr = pSce->Sub_ctr;
  pData = pSce->Data;
  Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
  D0 = *(short *)(pData + 2);
  pData += 4;
  pSce->Data = pData;
  pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
  pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
  pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
  return 1;
}

ulong Edwhile(SCE_TASK *pSce) {
  ulong Sub_ctr;
  uchar *p;

  p = pSce->Data + 2;
  pSce->Data = p;
  Sub_ctr = pSce->Sub_ctr;
  if (While_main(pSce, p, p[-1])) {
    pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
    return 1;
  }
  pSce->Loop_ctr[Sub_ctr]--;
  return 1;
}

ulong While_main(SCE_TASK *pSce, uchar *pData, uchar Ofs) {
  ulong D0;
  ulong D1;
  ulong D2;
  uchar *pCk_end;

  pCk_end = pData + Ofs;
  D0 = Sce_jmp_tbl[*pData](pSce);
  pData = pSce->Data;
  while (pData != pCk_end) {
    D1 = *(ushort *)pData;
    pData += 2;
    pSce->Data = pData;
    D2 = Sce_jmp_tbl[*pData](pSce);
    pData = pSce->Data;
    if (D1) {
      D0 |= D2;
    } else {
      D0 &= D2;
    }
  }
  return D0;
}

ulong Switch(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ulong D2;
  ulong Work_no;
  ulong Sub_ctr;
  ulong Loop_ctr;
  uchar *pData;

  Sub_ctr = pSce->Sub_ctr;
  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  Work_no = pData[1];
  pData += 4;
  Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
  pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
  pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
  D2 = SCE_VAR(Work_no);
  for (;;) {
    D1 = *pData;
    if (D1 == 0x15) {
      pData += 2;
      goto end;
    }
    if (D1 == 0x16) {
      break;
    }
    D0 = *(ushort *)(pData + 2);
    D1 = *(short *)(pData + 4);
    pData += 6;
    if (D2 == D1) {
      goto end;
    }
    pData += D0;
  }
  pData += 2;
  pSce->Loop_ctr[Sub_ctr]--;
end:
  pSce->Data = pData;
  return 1;
}

ulong Case(SCE_TASK *pSce) {
  pSce->Data += 6;
  return 1;
}

ulong Default(SCE_TASK *pSce) {
  pSce->Data += 2;
  return 1;
}

ulong Eswitch(SCE_TASK *pSce) {
  pSce->Loop_ctr[pSce->Sub_ctr]--;
  pSce->Data += 2;
  return 1;
}

ulong Goto(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;
  ulong Sub_ctr;
  uchar *pData;

  Sub_ctr = pSce->Sub_ctr;
  pData = pSce->Data;
  D0 = pData[1];
  D1 = pData[2];
  D2 = *(short *)(pData + 4);
  pSce->Ifel_ctr[Sub_ctr] = D0;
  pSce->pS_SP = &pSce->Stack[Sub_ctr][D0 + 1];
  pSce->Loop_ctr[Sub_ctr] = D1;
  pSce->Data = pData + D2;
  return 1;
}

ulong Gosub(SCE_TASK *pSce) {
  ulong D0;
  ulong Sub_ctr;
  uchar *pData;
  uchar **pRet;

  pData = pSce->Data;
  Sub_ctr = pSce->Sub_ctr;
  D0 = pData[1];
  pData += 2;
  pRet = pSce->Ret_addr;
  pRet[Sub_ctr] = pData;
  Sub_ctr++;
  pSce->Ifel_ctr[Sub_ctr] = -1;
  pSce->Loop_ctr[Sub_ctr] = -1;
  pSce->pS_SP = pSce->Stack[Sub_ctr];
  pData = Sce.pCScd;
  pSce->Data = pData + ((ushort *)pData)[D0];
  pSce->Sub_ctr = Sub_ctr;
  return 1;
}

ulong Return(SCE_TASK *pSce) {
  ulong Sub_ctr;
  uchar **pRet;

  Sub_ctr = --pSce->Sub_ctr;
  pRet = pSce->Ret_addr;
  pSce->Data = pRet[Sub_ctr];
  pSce->pS_SP = &pSce->Stack[Sub_ctr][pSce->Ifel_ctr[Sub_ctr] + 1];
  return 1;
}

ulong Break(SCE_TASK *pSce) {
  ulong Sub_ctr;
  ulong Loop_ctr;

  Sub_ctr = pSce->Sub_ctr;
  Loop_ctr = pSce->Loop_ctr[Sub_ctr];
  pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
  pSce->Ifel_ctr[Sub_ctr] = pSce->Loop_if_class[Sub_ctr][Loop_ctr];
  pSce->Loop_ctr[Sub_ctr] = Loop_ctr - 1;
  return 1;
}

ulong Work_copy(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;
  uchar *pData;

  pData = pSce->Data;
  D0 = pData[1];
  D1 = pData[2];
  D2 = pData[3];
  pData += 4;
  pSce->Data = pData;
  if (D2) {
    *(short *)(pData + D1) = SCE_VAR(D0);
  } else {
    pData[D1] = SCE_VAR(D0);
  }
  return 1;
}

ulong Rbj_reset(SCE_TASK *pSce) {
  Replace_rdt();
  Sce.Rbj_reset_flg = 1;
  pSce->Data++;
  return 1;
}

ulong Ck(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;
  ulong *pFlg;

  D0 = pSce->Data[1];
  D1 = pSce->Data[2];
  D2 = pSce->Data[3];
  pSce->Data += 4;
  pFlg = Flg_addr[D0] + (D1 >> 5);
  return ((*pFlg & (0x80000000U >> (D1 & 31))) != 0) ^ (D2 == 0);
}

ulong Set(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;
  long D3;
  ulong *pFlg;
  ulong Bit;

  D0 = pSce->Data[1];
  D1 = pSce->Data[2];
  D2 = pSce->Data[3];
  pSce->Data += 4;
  Bit = 0x80000000;
  pFlg = Flg_addr[D0] + (D1 >> 5);
  D3 = D1 & 0x1f;
  switch (D2) {
    case 0:
      *pFlg &= ~(Bit >> D3);
      return 1;
    case 1:
      *pFlg |= Bit >> D3;
      return 1;
    case 7:
      *pFlg ^= Bit >> D3;
      return 1;
  }
  return 1;
}

ulong Cmp(SCE_TASK *pSce) {
  ulong D0;
  long D1;
  long D2;

  D0 = *(ushort *)(pSce->Data + 2);
  D1 = *(short *)(pSce->Data + 4);
  pSce->Data += 6;
  D2 = SCE_VAR(D0 >> 8);
  switch (D0 & 0xff) {
    case SCE_CMP_EQ:
      return D2 == D1;
    case SCE_CMP_GT:
      return D1 < D2;
    case SCE_CMP_GE:
      return !(D2 < D1);
    case SCE_CMP_LT:
      return D2 < D1;
    case SCE_CMP_LE:
      return !(D1 < D2);
    case SCE_CMP_NE:
      return D2 != D1;
    case SCE_CMP_AND:
      return (D2 & D1) != 0;
  }
}

ulong Save(SCE_TASK *pSce) {
  unsigned char *pData;
  ulong No;
  long D0;

  pData = pSce->Data;
  No = pData[1];
  D0 = *(short *)(pData + 2);
  pSce->Data = pData + 4;
  SCE_VAR(No) = D0;
  return 1;
}

ulong Copy(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;

  D0 = pSce->Data[1];
  D1 = pSce->Data[2];
  pSce->Data += 3;
  SCE_VAR(D0) = SCE_VAR(D1);
  return 1;
}

ulong Calc(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  long D2;

  D0 = pSce->Data[2];
  D1 = pSce->Data[3];
  D2 = *(short *)(pSce->Data + 4);
  pSce->Data += 6;
  Calc_branch(D0, &SCE_VAR(D1), D2);
  return 1;
}

ulong Calc2(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;

  D0 = pSce->Data[1];
  D1 = pSce->Data[2];
  D2 = SCE_VAR(pSce->Data[3]);
  pSce->Data += 4;
  Calc_branch(D0, &SCE_VAR(D1), D2);
  return 1;
}

void Calc_branch(ulong Exp, short *Ans, long Num) {
  short a;

  if (!Calc_swap_flg) {
    switch (Exp) {
      case SCE_CALC_ADD:
        *Ans += Num;
        break;
      case SCE_CALC_SUB:
        *Ans -= Num;
        break;
      case SCE_CALC_MUL:
        *Ans *= Num;
        break;
      case SCE_CALC_DIV:
        *Ans /= Num;
        break;
      case SCE_CALC_MOD:
        *Ans %= Num;
        break;
      case SCE_CALC_OR:
        *Ans |= Num;
        break;
      case SCE_CALC_AND:
        *Ans &= Num;
        break;
      case SCE_CALC_XOR:
        *Ans ^= Num;
        break;
      case SCE_CALC_NOT:
        *Ans = ~*Ans;
        break;
      case SCE_CALC_SHL:
        *Ans = (ushort)*Ans << Num;
        break;
      case SCE_CALC_SHR:
        *Ans = (ushort)*Ans >> Num;
        break;
      case SCE_CALC_SAR:
        *Ans >>= Num;
        break;
    }
    return;
  }
  a = Swap16(*Ans);
  switch (Exp) {
    case SCE_CALC_ADD:
      a += Num;
      break;
    case SCE_CALC_SUB:
      a -= Num;
      break;
    case SCE_CALC_MUL:
      a *= Num;
      break;
    case SCE_CALC_DIV:
      a /= Num;
      break;
    case SCE_CALC_MOD:
      a %= Num;
      break;
    case SCE_CALC_OR:
      a |= Num;
      break;
    case SCE_CALC_AND:
      a &= Num;
      break;
    case SCE_CALC_XOR:
      a ^= Num;
      break;
    case SCE_CALC_NOT:
      a = ~*Ans;
      break;
    case SCE_CALC_SHL:
      a = (ushort)a << Num;
      break;
    case SCE_CALC_SHR:
      a = (ushort)a >> Num;
      break;
    case SCE_CALC_SAR:
      a >>= Num;
      break;
  }
  *Ans = Swap16(a);
  Calc_swap_flg = 0;
}

ulong Sce_rnd(SCE_TASK *pSce) {
  pSce->Data++;
  Sce_rnd_set();
  return 1;
}

ulong Cut_chg(SCE_TASK *pSce) {
  G.Status_flg |= STAT_CUT_LOCK;
  Cut_chg_main(pSce->Data[1] & 0x7f);
  G.Status_flg |= STAT_CUT_CHANGED;
  pSce->Data += 2;
  return 1;
}

ulong Cut_old(SCE_TASK *pSce) {
  Cut_chg_main(Sce.Cut_old);
  G.Status_flg |= STAT_CUT_CHANGED;
  G.Status_flg &= ~STAT_CUT_LOCK;
  pSce->Data++;
  return 1;
}

void Cut_chg_main(ulong Cut_no) {
  Sce.Cut_old = G.Cut_no;
  G.Cut_no = Cut_no;
  Main.Bg_chg_flg = 1;
  if (!(G.System_flg & SYS_DOOR)) {
    Cut_change(Cut_no);
  }
}

ulong Cut_auto(SCE_TASK *pSce) {
  if (pSce->Data[1] == 1) {
    G.Status_flg &= ~STAT_CUT_LOCK;
  } else {
    G.Status_flg |= STAT_CUT_LOCK;
  }
  pSce->Data += 2;
  return 1;
}

ulong Cut_replace(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  VCUT *pCcut;

  pCcut = G.pRoom->pVcut;
  D0 = pSce->Data[1];
  D1 = pSce->Data[2];
  while (pCcut->Fcut != 0xff) {
    if (pCcut->Fcut == D0) {
      pCcut->Fcut = D1;
    } else if (pCcut->Fcut == D1) {
      pCcut->Fcut = D0;
    }
    if (pCcut->Tcut == D0) {
      pCcut->Tcut = D1;
    } else if (pCcut->Tcut == D1) {
      pCcut->Tcut = D0;
    }
    pCcut++;
  }
  if (!(G.System_flg & SYS_DOOR) && G.Cccut_next->Fcut == D0) {
    Cut_change(D1);
  }
  pSce->Data += 3;
  return 1;
}

ulong Cut_be_set(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  VCUT *pCcut;

  pCcut = G.pRoom->pVcut;
  D0 = pSce->Data[1];
  while (pCcut->Fcut != D0) {
    pCcut++;
  }
  D0 = pSce->Data[2];
  D1 = pSce->Data[3];
  pCcut += D0;
  pCcut->Be_flg = D1;
  pSce->Data += 4;
  return 1;
}

ulong Message_on(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ulong D2;
  GLOBAL *pG;

  D0 = pSce->Data[2];
  D1 = pSce->Data[3];
  D2 = *(ushort *)(pSce->Data + 4) << 16;
  pSce->Data += 6;
  Mess_set(0, D1 | MESA_ROOM, D0, D2);
  pG = &G;
  pG->Stop_flg |= D2;
  return 1;
}

ulong Aot_set(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  if (G.Sce_aot[D0] == 0) {
    G.nSce_aot++;
  }
  G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
  pSce->Data += 20;
  return 1;
}

ulong Aot_set_4p(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  if (G.Sce_aot[D0] == 0) {
    G.nSce_aot++;
  }
  G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
  pSce->Data[3] |= SAT_4P;
  pSce->Data += 28;
  return 1;
}

ulong Door_aot_set(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  if (G.Sce_aot[D0] == 0) {
    G.nSce_aot++;
  }
  G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
  pSce->Data += 32;
  return 1;
}

ulong Door_aot_set_4p(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  if (G.Sce_aot[D0] == 0) {
    G.nSce_aot++;
  }
  G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
  pSce->Data[3] |= SAT_4P;
  pSce->Data += 40;
  return 1;
}

ulong Item_aot_set(SCE_TASK *pSce) {
  ulong D0;
  ulong Flg_no;
  ulong Om_no;
  ulong *A0;
  uchar *pData;
  GLOBAL *pG;
  SVECTOR Svec;

  pData = pSce->Data;
  Flg_no = *(ushort *)(pData + 18);
  Om_no = pData[20];
  pSce->Data = pData + 22;
  D0 = pData[1];
  pG = &G;
  if (!pG->Sce_aot[D0]) {
    pG->nSce_aot++;
  }
  pG->Sce_aot[D0] = (SCE_AOT *)(pData + 2);
  if (G.Stage_no >= 4) {
    A0 = Flg_addr[34];
  } else {
    A0 = Flg_addr[8];
  }
  if (Flg_ck(A0, Flg_no)) {
    pG->Sce_aot[D0]->Id = AOT_ID_NOTHING;
    if (Om_no < 32) {
      pG->Ob_model[Om_no].Be_flg = BE_OM_NO_SET;
      pG->Ob_model[Om_no].Free0 = 0;
    }
  } else {
    D0 = pData[21];
    if (Om_no < 32) {
      pG->Ob_model[Om_no].Free0 = D0;
      if (D0 & 2) {
        pG->Ob_model[Om_no].Be_flg = BE_OM_NO_SET;
      }
    }
  }
  return 1;
}

ulong Item_aot_set_4p(SCE_TASK *pSce) {
  ulong D0;
  ulong Flg_no;
  ulong Om_no;
  ulong *A0;
  uchar *pData;
  GLOBAL *pG;
  SVECTOR Svec;

  pData = pSce->Data;
  pData[3] |= SAT_4P;
  Flg_no = *(ushort *)(pData + 26);
  Om_no = pData[28];
  pSce->Data = pData + 30;
  D0 = pData[1];
  pG = &G;
  if (!pG->Sce_aot[D0]) {
    pG->nSce_aot++;
  }
  pG->Sce_aot[D0] = (SCE_AOT *)(pData + 2);
  if (G.Stage_no >= 4) {
    A0 = Flg_addr[34];
  } else {
    A0 = Flg_addr[8];
  }
  if (Flg_ck(A0, Flg_no)) {
    pG->Sce_aot[D0]->Id = AOT_ID_NOTHING;
    if (Om_no < 32) {
      pG->Ob_model[Om_no].Be_flg = BE_OM_NO_SET;
      pG->Ob_model[Om_no].Free0 = 0;
    }
  } else {
    D0 = pData[29];
    if (Om_no < 32) {
      pG->Ob_model[Om_no].Free0 = D0;
      if (D0 & 2) {
        pG->Ob_model[Om_no].Be_flg = BE_OM_NO_SET;
      }
    }
  }
  return 1;
}

ulong Aot_reset(SCE_TASK *pSce) {
  long D0;
  uchar *pData;
  SCE_AOT *pAot;
  ulong f;
  long Z;
  long W;

  pData = pSce->Data;
  D0 = (char)pData[1];
  pAot = G.Sce_aot[D0];
  if (pAot) {
    pAot->Id = pData[2];
    D0 = pAot->Type;
    f = D0 & SAT_4P;
    pAot->Type = pData[3] | f;
    if (f) {
      pAot = (SCE_AOT *)((uchar *)pAot + 0x14);
    } else {
      pAot = (SCE_AOT *)((uchar *)pAot + 0xc);
    }
    D0 = *(short *)(pData + 4);
    Z = *(short *)(pData + 6);
    W = *(short *)(pData + 8);
    ((short *)pAot)[0] = D0;
    ((short *)pAot)[1] = Z;
    ((short *)pAot)[2] = W;
  }
  pSce->Data = pData + 10;
  return 1;
}

ulong Aot_on(SCE_TASK *pSce) {
  SCE_AOT *pAot;
  ushort *pD;

  pCAot = pAot = G.Sce_aot[pSce->Data[1]];
  pD = &pAot->Data[4];
  if (!(pAot->Type & SAT_4P)) {
    pD = pAot->Data;
  }
  (*Sce_at_jump_tbl[pAot->Id])(pD);
  pSce->Data += 2;
  return 1;
}

ulong Obj_model_set(SCE_TASK *pSce) {
  OBJ_MODEL_WORK *A0;
  GLOBAL *pG;
  ulong D0;
  ulong D1;
  uchar *pData;
  long S0;
  long S1;
  long S2;
  long S3;
  CC_PARTS_WORK *pCcp;

  pG = &G;
  pData = pSce->Data;
  S0 = pData[2];
  S1 = pData[6];
  D0 = pData[1];
  S2 = *(ushort *)(pData + 8);
  A0 = &pG->Ob_model[D0];
  A0->Id = S0;
  A0->nFloor = S1;
  A0->Type = S2;
  D1 = pData[7];
  if (A0->Be_flg) {
    A0->Be_flg = 0;
  } else {
    A0->Be_flg = (short)(*(ushort *)(pData + 10) | 1);
  }
  if (G.pObj_work_end < A0 + 1) {
    G.pObj_work_end = A0 + 1;
  }
  S0 = *(short *)(pData + 12);
  S1 = *(short *)(pData + 14);
  S2 = *(short *)(pData + 16);
  S3 = *(short *)(pData + 18);
  A0->Attribute = S0;
  A0->Pos_x = S1;
  A0->Pos_y = S2;
  A0->Pos_z = S3;
  if (S0 & 0x20) {
    A0->Be_flg &= ~BE_ACTIVE;
  }
  S0 = *(short *)(pData + 20);
  S1 = *(short *)(pData + 22);
  S2 = *(short *)(pData + 24);
  A0->Cdir_x = S0;
  A0->Cdir_y = S1;
  A0->Cdir_z = S2;
  S0 = *(short *)(pData + 26);
  S1 = *(short *)(pData + 28);
  S2 = *(short *)(pData + 30);
  A0->Atd[0].Ofs_x = S0;
  A0->Atd[0].Ofs_y = S1;
  A0->Atd[0].Ofs_z = S2;
  S0 = *(short *)(pData + 32);
  S1 = *(short *)(pData + 34);
  S2 = *(short *)(pData + 36);
  A0->Atd[0].At_w = S0;
  A0->Atd[0].At_h = S1;
  A0->Atd[0].At_d = S2;
  A0->Parts.Be_flg = 1;
  switch (D1 & 0xc0) {
    case SCE_SUPER_NONE:
      A0->pSuper = &GsIDMATRIX;
      break;
    case SCE_SUPER_PLAYER:
      A0->pSuper = (ulong *)pG->Player.M;
      break;
    case SCE_SUPER_ENEMY:
      A0->pSuper = (MATRIX *)pG->pEnemy[D1 & 0x3f]->M;
      break;
    case SCE_SUPER_OBJECT:
      A0->pSuper = &pG->Ob_model[D1 & 0x3f].Workm;
      break;
  }
  if (((OM_LINK *)pG->pRoom->pOmodel)[D0].Gw.pTmd) {
    Om_init(D0, &((OM_LINK *)pG->pRoom->pOmodel)[D0].Gw);
  } else {
    A0->Be_flg = 0;
  }
  RotMatrix((SVECTOR *)&A0->Cdir_x, (MATRIX *)A0->M);
  CompM(A0->pSuper, (MATRIX *)A0->M, &A0->Workm);
  S0 = pData[3];
  S1 = pData[4];
  S2 = pData[5];
  if (S0 & 0xc0) {
    pCcp = &Cc_work.Cc_parts[Cc_work.Ccol_no];
    pCcp->Cc_ctr = S0;
    pCcp->Cc_wait = S1;
    pCcp->Cc_num = S2;
    pCcp->Cc_cnt = 0;
    pCcp->pOm = A0;
    *(CC_PARTS_WORK **)A0->Work = pCcp;
    Cc_work.Ccol_no++;
  } else {
    *(CC_PARTS_WORK **)A0->Work = 0;
  }
  Oma_set_ofs(A0);
  pSce->Data = pData + 38;
  return 1;
}

ulong Super_set(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ENEMY_WORK *A0;
  ENEMY_WORK *A1;
  uchar *pData;
  GLOBAL *pG;
  long S0;
  long S1;
  long S2;

  pG = &G;
  pData = pSce->Data;
  A0 = pSce->pWork;
  D0 = pData[2];
  D1 = pData[3];
  switch (D0 & 0xc0) {
    case SCE_SUPER_NONE:
      A0->pSuper = &GsIDMATRIX;
      break;
    case SCE_SUPER_PLAYER:
      if (D1 & SCE_SUPER_PART_FLG) {
        A1 = (ENEMY_WORK *)&pG->Player;
        A0->pSuper = &A1->pSin_parts_ptr[D1 & 0x7f].Workm;
      } else {
        A0->pSuper = (ulong *)pG->Player.M;
      }
      break;
    case SCE_SUPER_ENEMY:
      if (D1 & SCE_SUPER_PART_FLG) {
        A1 = pG->pEnemy[D0 - SCE_SUPER_ENEMY];
        A0->pSuper = &A1->pSin_parts_ptr[D1 & 0x7f].Workm;
      } else {
        A0->pSuper = (MATRIX *)pG->pEnemy[D0 - SCE_SUPER_ENEMY]->M;
      }
      break;
    case SCE_SUPER_OBJECT:
      A0->pSuper = &pG->Ob_model[D0 - SCE_SUPER_OBJECT].Workm;
      break;
  }
  S0 = *(short *)(pData + 4);
  S1 = *(short *)(pData + 6);
  S2 = *(short *)(pData + 8);
  A0->Pos_x = S0;
  A0->Pos_y = S1;
  A0->Pos_z = S2;
  S0 = *(short *)(pData + 10);
  S1 = *(short *)(pData + 12);
  S2 = *(short *)(pData + 14);
  A0->Cdir_x = S0;
  A0->Cdir_y = S1;
  A0->Cdir_z = S2;
  pSce->Data = pData + 16;
  return 1;
}

ulong Super_on(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  long S0;
  long S1;
  long S2;
  ENEMY_WORK *A0;
  uchar *pData;
  MATRIX *pMat;
  MATRIX Workm;
  MATRIX Workm2;
  SVECTOR Svec;
  SVECTOR Svec2;

  pData = pSce->Data;
  D0 = pData[2];
  D1 = pData[3];
  switch (D0 & 0xc0) {
    case SCE_SUPER_NONE:
      pMat = &GsIDMATRIX;
      break;
    case SCE_SUPER_PLAYER:
      if (D1 & SCE_SUPER_PART_FLG) {
        A0 = (ENEMY_WORK *)&G.Player;
        pMat = &A0->pSin_parts_ptr[D1 & 0x7f].Workm;
      } else {
        pMat = (MATRIX *)G.Player.M;
      }
      break;
    case SCE_SUPER_ENEMY:
      if (D1 & SCE_SUPER_PART_FLG) {
        A0 = G.pEnemy[D0 - SCE_SUPER_ENEMY];
        pMat = &A0->pSin_parts_ptr[D1 & 0x7f].Workm;
      } else {
        pMat = (MATRIX *)G.pEnemy[D0 - SCE_SUPER_ENEMY]->M;
      }
      break;
    case SCE_SUPER_OBJECT:
      pMat = &G.Ob_model[D0 - SCE_SUPER_OBJECT].Workm;
      break;
  }
  S0 = *(short *)(pData + 4);
  S1 = *(short *)(pData + 6);
  S2 = *(short *)(pData + 8);
  Workm.t[0] = S0;
  Workm.t[1] = S1;
  Workm.t[2] = S2;
  S0 = *(short *)(pData + 10);
  S1 = *(short *)(pData + 12);
  S2 = *(short *)(pData + 14);
  Svec.vx = S0;
  Svec.vy = S1;
  Svec.vz = S2;
  RotMatrix(&Svec, &Workm);
  CompM(pMat, &Workm, &Workm2);
  A0 = pSce->pWork;
  A0->Pos_x = Workm2.t[0];
  A0->Pos_y = Workm2.t[1];
  A0->Pos_z = Workm2.t[2];
  Svec.vx = 1000;
  Svec.vy = 0;
  Svec.vz = 0;
  ApplyMatrixSV(&Workm2, &Svec, &Svec2);
  Bow_3D(&Svec2, &Svec);
  A0->Cdir_x = Svec.vx;
  A0->Cdir_y = Svec.vy;
  A0->Cdir_z = Svec.vz + 0x400;
  pSce->Data = pData + 16;
  return 1;
}

ulong Super_reset(SCE_TASK *pSce) {
  ENEMY_WORK *A0;
  uchar *pData;
  long S0;
  long S1;
  long S2;

  A0 = pSce->pWork;
  pData = pSce->Data;
  A0->pSuper = &GsIDMATRIX;
  A0->Pos_x = A0->Workm.t[0];
  A0->Pos_y = A0->Workm.t[1];
  A0->Pos_z = A0->Workm.t[2];
  S0 = *(short *)(pData + 2);
  S1 = *(short *)(pData + 4);
  S2 = *(short *)(pData + 6);
  A0->Cdir_x = S0;
  A0->Cdir_y = S1;
  A0->Cdir_z = S2;
  pSce->Data = pData + 8;
  return 1;
}

ulong Work_set(SCE_TASK *pSce) {
  ulong D0;
  long D1;
  long *pClr;

  pClr = (long *)&pSce->Spd_x;
  pClr[0] = 0;
  pClr[1] = 0;
  pClr[2] = 0;
  pClr[3] = 0;
  pClr[4] = 0;
  pClr[5] = 0;
  D0 = pSce->Data[1];
  D1 = (char)pSce->Data[2];
  pSce->Data += 3;
  switch (D0) {
    case SCE_WK_PLAYER:
      pSce->pWork = G.pEnemy[0];
      break;
    case SCE_WK_PARTNER:
      pSce->pWork = G.pEnemy[1];
      break;
    case SCE_WK_ENEMY:
      pSce->pWork = G.pEnemy[D1 + 2];
      break;
    case SCE_WK_OBJECT:
      pSce->pWork = (ENEMY_WORK *)&G.Ob_model[D1];
      break;
    case SCE_WK_DOOR:
      pSce->pWork = (ENEMY_WORK *)pDwork[D1];
      break;
  }
  return 1;
}

ulong Parts_set(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ulong D2;
  PARTS_W *pP;
  char *pData;

  pData = (char *)pSce->Data;
  D0 = pData[2];
  D1 = pData[3];
  D2 = *(ushort *)(pData + 4);
  pP = &pSce->pWork->pSin_parts_ptr[D0];
  switch (D1) {
    case 2:
      *((short *)&pP->Be_flg + 1) = D2;
      break;
    case 3:
      *(short *)&pP->Be_flg = D2;
      break;
    case 0:
      *(short *)&pP->Poly_rgb = D2;
      *(short *)&pP->Poly_rgba = Swap16(D2);
      break;
    case 1:
      *((char *)&pP->Poly_rgb + 2) = D2;
      *((char *)&pP->Poly_rgba + 2) = D2;
      break;
    case 4:
      pP->Cdir_x = D2;
      break;
    case 5:
      pP->Cdir_y = D2;
      break;
    case 6:
      pP->Cdir_z = D2;
      break;
  }
  pSce->Data += 6;
  return 1;
}

ulong Speed_set(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;

  D0 = pSce->Data[1];
  D1 = *(ushort *)(pSce->Data + 2);
  pSce->Data += 4;
  (&pSce->Spd_x)[D0] = D1;
  return 1;
}

ulong Add_speed(SCE_TASK *pSce) {
  ulong S0;
  ulong S1;
  ulong S2;
  ENEMY_WORK *A0;

  S0 = pSce->Spd_x;
  A0 = pSce->pWork;
  S1 = pSce->Spd_y;
  S2 = pSce->Spd_z;
  A0->Pos_x += S0;
  A0->Pos_y += S1;
  A0->Pos_z += S2;
  S0 = pSce->Dspd_x;
  S1 = pSce->Dspd_y;
  S2 = pSce->Dspd_z;
  A0->Cdir_x += S0;
  A0->Cdir_y += S1;
  A0->Cdir_z += S2;
  pSce->Data++;
  return 1;
}

ulong Add_aspeed(SCE_TASK *pSce) {
  pSce->Spd_x = pSce->Spd_x + pSce->Aspd_x;
  pSce->Spd_y = pSce->Spd_y + pSce->Aspd_y;
  pSce->Spd_z = pSce->Spd_z + pSce->Aspd_z;
  pSce->Dspd_x = pSce->Dspd_x + pSce->Adspd_x;
  pSce->Dspd_y = pSce->Dspd_y + pSce->Adspd_y;
  pSce->Dspd_z = pSce->Dspd_z + pSce->Adspd_z;
  pSce->Data++;
  return 1;
}

ulong Pos_set(SCE_TASK *pSce) {
  long S0;
  long S1;
  long S2;
  uchar *pData;
  ENEMY_WORK *pW;

  pData = pSce->Data;
  pW = pSce->pWork;
  S0 = *(short *)(pData + 2);
  S1 = *(short *)(pData + 4);
  S2 = *(short *)(pData + 6);
  pW->Pos_x = S0;
  pW->Pos_y = S1;
  pW->Pos_z = S2;
  pSce->Data = pData + 8;
  return 1;
}

ulong Dir_set(SCE_TASK *pSce) {
  uchar *pData;
  ENEMY_WORK *pW;
  long S0;
  long S1;
  long S2;

  pData = pSce->Data;
  pW = pSce->pWork;
  S0 = *(short *)(pData + 2);
  S1 = *(short *)(pData + 4);
  S2 = *(short *)(pData + 6);
  pW->Cdir_x = S0;
  pW->Cdir_y = S1;
  pW->Cdir_z = S2;
  pSce->Data = pData + 8;
  return 1;
}

ulong Member_set(SCE_TASK *pSce) {
  Member_set_branch(pSce->pWork, pSce->Data[1], *(short *)(pSce->Data + 2));
  pSce->Data += 4;
  return 1;
}

ulong Member_set2(SCE_TASK *pSce) {
  Member_set_branch(pSce->pWork, pSce->Data[1], SCE_VAR(pSce->Data[2]));
  pSce->Data += 3;
  return 1;
}

void Member_set_branch(ENEMY_WORK *pEm, ulong Id, long Data) {
  switch (Id) {
    case MEMB_BE_FLG_HI:
      ((ushort *)&pEm->Be_flg)[0] = Data;
      break;
    case MEMB_BE_FLG_LO:
      ((ushort *)&pEm->Be_flg)[1] = Data;
      break;
    case MEMB_ROUTINE_0:
      pEm->Routine_0 = Data;
      break;
    case MEMB_ROUTINE_1:
      pEm->Routine_1 = Data;
      break;
    case MEMB_ROUTINE_2:
      pEm->Routine_2 = Data;
      break;
    case MEMB_ROUTINE_3:
      pEm->Routine_3 = Data;
      break;
    case MEMB_ID:
      pEm->Id = Data;
      break;
    case MEMB_TYPE:
      pEm->Type = Data;
      break;
    case MEMB_AT_OBJ_NO:
      pEm->At_obj_no = Data;
      break;
    case MEMB_AT_SCE_NO:
      pEm->At_sce_no = Data;
      break;
    case MEMB_ATTRIBUTE:
      pEm->Attribute = Data;
      break;
    case MEMB_POS_X:
      pEm->Pos_x = Data;
      break;
    case MEMB_POS_Y:
      pEm->Pos_y = Data;
      break;
    case MEMB_POS_Z:
      pEm->Pos_z = Data;
      break;
    case MEMB_CDIR_X:
      pEm->Cdir_x = Data;
      break;
    case MEMB_CDIR_Y:
      pEm->Cdir_y = Data;
      break;
    case MEMB_CDIR_Z:
      pEm->Cdir_z = Data;
      break;
    case MEMB_NFLOOR:
      pEm->nFloor = Data;
      break;
    case MEMB_STATUS_FLG:
      pEm->Status_flg = Data;
      break;
    case MEMB_GROUND:
      pEm->Ground = Data;
      break;
    case MEMB_DEST_X:
      pEm->Dest_x = Data;
      break;
    case MEMB_DEST_Z:
      pEm->Dest_z = Data;
      break;
    case MEMB_SCE_FLG:
      pEm->Sce_flg = Data;
      break;
    case MEMB_SCE_FREE0:
      pEm->Sce_free0 = Data;
      break;
    case MEMB_SCE_FREE1:
      pEm->Sce_free1 = Data;
      break;
    case MEMB_SCE_FREE2:
      pEm->Sce_free2 = Data;
      break;
    case MEMB_SCE_FREE3:
      pEm->Sce_free3 = Data;
      break;
    case MEMB_SPD_X_BYTE:
      *(uchar *)&pEm->Spd_x = Data;
      break;
    case MEMB_SPD_X:
      pEm->Spd_x = Data;
      break;
    case MEMB_SPD_Y:
      pEm->Spd_y = Data;
      break;
    case MEMB_SPD_Z:
      pEm->Spd_z = Data;
      break;
    case MEMB_HOKAN_FLG:
      pEm->Hokan_flg = Data;
      break;
    case MEMB_ATD_OFS_X:
      pEm->Atd[0].Ofs_x = Data;
      break;
    case MEMB_ATD_OFS_Y:
      pEm->Atd[0].Ofs_y = Data;
      break;
    case MEMB_ATD_OFS_Z:
      pEm->Atd[0].Ofs_z = Data;
      break;
    case MEMB_ATD_AT_W:
      pEm->Atd[0].At_w = Data;
      break;
    case MEMB_ATD_AT_H:
      pEm->Atd[0].At_h = Data;
      break;
    case MEMB_ATD_AT_D:
      pEm->Atd[0].At_d = Data;
      break;
    case MEMB_PARTS0_POS_Y:
      pEm->Parts0_pos_y = Data;
      break;
    case MEMB_SCA_OLD_X:
      pEm->Sca_old_x = Data;
      break;
    case MEMB_SCA_OLD_Z:
      pEm->Sca_old_z = Data;
      break;
    case MEMB_FREE_0:
      ((short *)pEm->Free)[0] = Data;
      break;
    case MEMB_FREE_1:
      ((short *)pEm->Free)[1] = Data;
      break;
    case MEMB_DAMAGE_CNT:
      pEm->Damage_cnt = Data;
      break;
  }
}

ulong Member_copy(SCE_TASK *pSce) {
  char *pData;
  ulong D0;
  ulong D1;

  pData = (char *)pSce->Data;
  D0 = pData[1];
  D1 = pData[2];
  pSce->Data = (uchar *)(pData + 3);
  SCE_VAR(D0) = Load_member_branch(pSce->pWork, D1);
  return 1;
}

ulong Member_cmp(SCE_TASK *pSce) {
  long D0;
  long D1;
  long D2;
  char *pData;

  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  D1 = *(short *)(pData + 4);
  pSce->Data = pData + 6;
  D2 = Load_member_branch(pSce->pWork, D0 >> 8);
  switch (D0 & 0xff) {
    case SCE_CMP_EQ:
      return D2 == D1;
    case SCE_CMP_GT:
      return D2 > D1;
    case SCE_CMP_GE:
      return D2 >= D1;
    case SCE_CMP_LT:
      return D2 < D1;
    case SCE_CMP_LE:
      return D2 <= D1;
    case SCE_CMP_NE:
      return D2 != D1;
    case SCE_CMP_AND:
      return (D2 & D1) != 0;
  }
}

long Load_member_branch(ENEMY_WORK *pW, ulong Member) {
  switch (Member) {
    case MEMB_BE_FLG_HI:
      return *(ushort *)&pW->Be_flg;
    case MEMB_BE_FLG_LO:
      return *((ushort *)&pW->Be_flg + 1);
    case MEMB_ROUTINE_0:
      return pW->Routine_0;
    case MEMB_ROUTINE_1:
      return pW->Routine_1;
    case MEMB_ROUTINE_2:
      return pW->Routine_2;
    case MEMB_ROUTINE_3:
      return pW->Routine_3;
    case MEMB_ID:
      return pW->Id;
    case MEMB_TYPE:
      return pW->Type;
    case MEMB_AT_OBJ_NO:
      return pW->At_obj_no;
    case MEMB_AT_SCE_NO:
      return pW->At_sce_no;
    case MEMB_ATTRIBUTE:
      return pW->Attribute;
    case MEMB_POS_X:
      return pW->Pos_x;
    case MEMB_POS_Y:
      return pW->Pos_y;
    case MEMB_POS_Z:
      return pW->Pos_z;
    case MEMB_CDIR_X:
      return pW->Cdir_x;
    case MEMB_CDIR_Y:
      return pW->Cdir_y;
    case MEMB_CDIR_Z:
      return pW->Cdir_z;
    case MEMB_NFLOOR:
      return pW->nFloor;
    case MEMB_STATUS_FLG:
      return pW->Status_flg;
    case MEMB_GROUND:
      return pW->Ground;
    case MEMB_DEST_X:
      return pW->Dest_x;
    case MEMB_DEST_Z:
      return pW->Dest_z;
    case MEMB_SCE_FLG:
      return pW->Sce_flg;
    case MEMB_SCE_FREE0:
      return pW->Sce_free0;
    case MEMB_SCE_FREE1:
      return pW->Sce_free1;
    case MEMB_SCE_FREE2:
      return pW->Sce_free2;
    case MEMB_SCE_FREE3:
      return pW->Sce_free3;
    case MEMB_SPD_X_BYTE:
      return *(uchar *)&pW->Spd_x;
    case MEMB_SPD_X:
      return pW->Spd_x;
    case MEMB_SPD_Y:
      return pW->Spd_y;
    case MEMB_SPD_Z:
      return pW->Spd_z;
    case MEMB_HOKAN_FLG:
      return pW->Hokan_flg;
    case MEMB_ATD_OFS_X:
      return pW->Atd[0].Ofs_x;
    case MEMB_ATD_OFS_Y:
      return pW->Atd[0].Ofs_y;
    case MEMB_ATD_OFS_Z:
      return pW->Atd[0].Ofs_z;
    case MEMB_ATD_AT_W:
      return pW->Atd[0].At_w;
    case MEMB_ATD_AT_H:
      return pW->Atd[0].At_h;
    case MEMB_ATD_AT_D:
      return pW->Atd[0].At_d;
    case MEMB_PARTS0_POS_Y:
      return pW->Parts0_pos_y;
    case MEMB_SCA_OLD_X:
      return pW->Sca_old_x;
    case MEMB_SCA_OLD_Z:
      return pW->Sca_old_z;
    case MEMB_FREE_0:
      return ((ushort *)pW->Free)[0];
    case MEMB_FREE_1:
      return ((ushort *)pW->Free)[1];
    case MEMB_DAMAGE_CNT:
      return pW->Damage_cnt;
  }
}

ulong Member_calc(SCE_TASK *pSce) {
  long D0;
  long D1;

  D0 = *(ushort *)(pSce->Data + 2);
  D1 = *(short *)(pSce->Data + 4);
  Calc_branch(D0 >> 8, (short *)Load_member_addr_branch(pSce->pWork, D0 & 0xff), D1);
  pSce->Data += 6;
  return 1;
}

ulong Member_calc2(SCE_TASK *pSce) {
  Calc_branch(pSce->Data[1], (short *)Load_member_addr_branch(pSce->pWork, pSce->Data[2]),
              SCE_VAR(pSce->Data[3]));
  pSce->Data += 4;
  return 1;
}

short *Load_member_addr_branch(ENEMY_WORK *pW, ulong Member) {
  switch (Member) {
    case MEMB_BE_FLG_HI:
      return (short *)&pW->Be_flg;
    case MEMB_BE_FLG_LO:
      return (short *)&pW->Be_flg + 1;
    case MEMB_ROUTINE_0:
      Calc_swap_flg++;
      return (short *)&pW->Routine_0;
    case MEMB_ROUTINE_1:
      Calc_swap_flg++;
      return (short *)&pW->Routine_1;
    case MEMB_ROUTINE_2:
      Calc_swap_flg++;
      return (short *)&pW->Routine_2;
    case MEMB_ROUTINE_3:
      Calc_swap_flg++;
      return (short *)&pW->Routine_3;
    case MEMB_ID:
      Calc_swap_flg++;
      return (short *)&pW->Id;
    case MEMB_TYPE:
      return (short *)&pW->Type;
    case MEMB_AT_OBJ_NO:
      Calc_swap_flg++;
      return (short *)&pW->At_obj_no;
    case MEMB_AT_SCE_NO:
      Calc_swap_flg++;
      return (short *)&pW->At_sce_no;
    case MEMB_ATTRIBUTE:
      return (short *)&pW->Attribute;
    case MEMB_POS_X:
      return (short *)&pW->Pos_x;
    case MEMB_POS_Y:
      return (short *)&pW->Pos_y;
    case MEMB_POS_Z:
      return (short *)&pW->Pos_z;
    case MEMB_CDIR_X:
      return (short *)&pW->Cdir_x;
    case MEMB_CDIR_Y:
      return (short *)&pW->Cdir_y;
    case MEMB_CDIR_Z:
      return (short *)&pW->Cdir_z;
    case MEMB_NFLOOR:
      return (short *)&pW->nFloor;
    case MEMB_STATUS_FLG:
      return (short *)&pW->Status_flg;
    case MEMB_GROUND:
      return (short *)&pW->Ground;
    case MEMB_DEST_X:
      return (short *)&pW->Dest_x;
    case MEMB_DEST_Z:
      return (short *)&pW->Dest_z;
    case MEMB_SCE_FLG:
      return (short *)&pW->Sce_flg;
    case MEMB_SCE_FREE0:
      return (short *)&pW->Sce_free0;
    case MEMB_SCE_FREE1:
      return (short *)&pW->Sce_free1;
    case MEMB_SCE_FREE2:
      return (short *)&pW->Sce_free2;
    case MEMB_SCE_FREE3:
      return (short *)&pW->Sce_free3;
    case MEMB_SPD_X_BYTE:
      Calc_swap_flg++;
      return (short *)&pW->Spd_x;
    case MEMB_SPD_X:
      return (short *)&pW->Spd_x;
    case MEMB_SPD_Y:
      return (short *)&pW->Spd_y;
    case MEMB_SPD_Z:
      return (short *)&pW->Spd_z;
    case MEMB_HOKAN_FLG:
      Calc_swap_flg++;
      return (short *)&pW->Hokan_flg;
    case MEMB_ATD_OFS_X:
      return (short *)&pW->Atd[0].Ofs_x;
    case MEMB_ATD_OFS_Y:
      return (short *)&pW->Atd[0].Ofs_y;
    case MEMB_ATD_OFS_Z:
      return (short *)&pW->Atd[0].Ofs_z;
    case MEMB_ATD_AT_W:
      return (short *)&pW->Atd[0].At_w;
    case MEMB_ATD_AT_H:
      return (short *)&pW->Atd[0].At_h;
    case MEMB_ATD_AT_D:
      return (short *)&pW->Atd[0].At_d;
    case MEMB_PARTS0_POS_Y:
      return (short *)&pW->Parts0_pos_y;
    case MEMB_SCA_OLD_X:
      return (short *)&pW->Sca_old_x;
    case MEMB_SCA_OLD_Z:
      return (short *)&pW->Sca_old_z;
    case MEMB_FREE_0:
      return (short *)pW->Free;
    case MEMB_FREE_1:
      return (short *)pW->Free + 1;
    case MEMB_DAMAGE_CNT:
      Calc_swap_flg++;
      return (short *)&pW->Damage_cnt;
  }
}

ulong Dir_ck(SCE_TASK *pSce) {
  long Flg;
  uchar *pData;

  pData = pSce->Data + 8;
  pSce->Data = pData;
  Flg = Goto00_ck(pSce->pWork, *(short *)(pData - 6), *(short *)(pData - 4), *(short *)(pData - 2));
  return Flg == 0;
}

void Item_rnd_set(void) {
  GLOBAL *pG;
  AOT_ITEM *pAot;
  RND_ITEM *pRnd;
  ulong i;
  ulong j;
  ulong n;
  ulong sw;
  long seed;
  ulong om;
  ulong flg;
  OM_LINK *pOm;
  long k;
  RND_TBL *pT;
  RND_TBL **pp;
  RND_TBL **pp2;

  pG = &G;
  if (pG->Stage_no == 0 || *(long *)&pG->Stage_no == 0x10000) {
    return;
  }
  if (pG->Player.Id == PL_ADA || pG->Player.Id == PL_SHERRY) {
    Rnd_pl_id = pG->Player.Id;
    return;
  }
  if (Rnd_pl_id == 14 || Rnd_pl_id == 15) {
    Rnd_pl_id = pG->Player.Id;
    return;
  }
  j = 0;
  i = 0;
  seed = Rand_seed;
  n = pG->nSce_aot;
  sw = pG->Status_flg >> 31;
  Rnd_pl_id = pG->Player.Id;
  for (;;) {
    float g;

    if (i >= n) {
      break;
    }
    pAot = (AOT_ITEM *)G.Sce_aot[j++];
    if (pAot == 0) {
      continue;
    }
    i++;
    if (pAot->Sce_type != 2) {
      continue;
    }
    Rand_seed = Rnd_seed_tbl[G.Option_flg >> OPT_RANDOM_SHIFT] * pAot->Flg * 0x41c64e6d + 12345;
    switch (pAot->Iitem) {
      case 29:
        RND_F(pAot->Inum, 36.0, 36.0);
        goto weapon;
      case 21:
        RND_F(pAot->Inum, 7.0, 7.0);
        goto weapon;
      case 20:
        RND_F(pAot->Inum, 15.0, 15.0);
        goto weapon;
      case 22:
        RND_F(pAot->Inum, 8.0, 8.0);
        goto weapon;
      case 25:
        RND_F(pAot->Inum, 6.0, 6.0);
        goto weapon;
      case 24:
        RND_F(pAot->Inum, 6.0, 6.0);
      weapon:
        RND_I(9.0);
        pp = Rnd_item_tbl;

        k = g;
        pRnd = &pp[sw]->pWeapon[k];
        if (pRnd == 0) {
          continue;
        }
        if (pRnd->Id == ITEM_GREEN_HERB) {
          pAot->Inum = 1;
        }
        break;
      case 35:
      case 38:
      case 39:
      case 40:
        RND_I(7.0);
        pp2 = Rnd_item_tbl;

        k = g;
        pRnd = &pp2[sw]->pItem[k];
        if (pRnd == 0) {
          continue;
        }
        if (pRnd->Id == ITEM_HANDGUN_BULLETS) {
          RND_F(pAot->Inum, 15.0, 15.0);
        }
        break;
      default:
        continue;
    }
    if (pRnd) {
      pAot->Iitem = pRnd->Id;
      om = pAot->Om_no;
      if (om < 32) {
        flg = G.Ob_model[om].Gw.pTmd;
        if (pOm_common && flg) {
          Om_init(om, &pOm_common[pRnd->Om].Gw);
        }
      }
    }
  }
  Rand_seed = seed;
}
