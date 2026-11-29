#ifndef BLOCK20_EM29_H
#define BLOCK20_EM29_H

#define EM29_MV_IDLE 0
#define EM29_MV_RUN 1
#define EM29_MV_FLY 2
#define EM29_MV_HOLD 3
#define EM29_MV_FALL 4

#define EM29_ATTR_SLOT_TAKEN 0x1
#define EM29_ATTR_WAS_LATCHED 0x2
#define EM29_ATTR_STOMPED 0x4
#define EM29_ATTR_OFF_PLAYER 0x8

#define EM29_MOT_HEAD_TWITCH 0
#define EM29_MOT_LOOK_AROUND 1
#define EM29_MOT_SPREAD_WINGS 2
#define EM29_MOT_FLY 3
#define EM29_MOT_DIE_ON_BACK 4

#define EM29_PLMOT_HUNCH 0
#define EM29_PLMOT_STRUGGLE 1

#define EM29_SE_RUN 0
#define EM29_SE_LAND 1
#define EM29_SE_DIE 2
#define EM29_SE_WING_FLAP 3

extern void (*Em29_pldm_tbl[2])();

extern void (*Em29_mv_br[5])();

extern void (*Em29_mv[5])();

extern void (*Em29_die[2])();

typedef struct {
  ushort Parts_no;
  short X;
  short Y;
  short Z;
  short Cdir_x;
  short Cdir_y;
  short Cdir_z;
} EM29_HOLD_POS;

extern EM29_HOLD_POS Hold_tbl[32];
extern ulong Stick_trg;

extern ulong Hold_info;
extern long Ground_in_pos;
extern ulong Hold_num;
extern ulong Critical_flg;
extern ulong Hold_time;

void Em29_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_taiki_br(void);

void Em29_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_run_br(void);

void Em29_run(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_fly_br(void);

void Em29_hold_br(void);

void Em29_fall_br(void);

void Em29_die_ck(ENEMY_WORK *pEm);

void Em29_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_Scenario(void);

void Em29_Dead(void);

void Em29_die1(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em129_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_Pl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_Pl0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em29_Dir_set(ENEMY_WORK *pEm);

ulong Em29_sel_hold(void);

void Dm_eff(ENEMY_WORK *pEm, ulong Wep_no);

void Dm_eff_disp(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Z);

void Dm_eff_explosion(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em29_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em29_fly(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em29_hold(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em29_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em29_die0(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
