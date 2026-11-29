#ifndef BLOCK12_EM21_H
#define BLOCK12_EM21_H

#define EM21_MV_WAIT 0
#define EM21_MV_GO_WAIT 1
#define EM21_MV_TAKE_OFF 2
#define EM21_MV_GLIDE 3
#define EM21_MV_FLIGHT 4
#define EM21_MV_UP 5
#define EM21_MV_DOWN 6
#define EM21_MV_LANDING 7
#define EM21_MV_QUICK_TURN 8
#define EM21_MV_JUMP 9
#define EM21_MV_FALL 10
#define EM21_MV_CRASH_APPROACH 11
#define EM21_MV_CRASH 12
#define EM21_MV_PECK_APPROACH 13
#define EM21_MV_PECK 14

#define EM21_TYPE_OUTDOOR 0x80

#define EM21_MOT_STAND 0
#define EM21_MOT_HEAD_JERK 1
#define EM21_MOT_PREEN 2
#define EM21_MOT_FLAP_SLOW 3
#define EM21_MOT_FLAP 4
#define EM21_MOT_PECK 5
#define EM21_MOT_GLIDE 6
#define EM21_MOT_TAKE_OFF 7
#define EM21_MOT_HOP 8
#define EM21_MOT_HIT 9
#define EM21_MOT_LAND 10
#define EM21_MOT_GET_UP 11

#define EM21_PLMOT_HUNCH 0
#define EM21_PLMOT_STRUGGLE 1
#define EM21_PLMOT_RECOVER 2

#define EM21_SE_WING_FLAP 1
#define EM21_SE_PECK 2
#define EM21_SE_HURT 3
#define EM21_SE_CRASH 4
#define EM21_SE_HIT_GROUND 5
#define EM21_SE_CAW 6

#define EM21_CUE_TAKE_OFF 0x1
#define EM21_CUE_RUSH 0x2
#define EM21_CUE_CRASH_IN 0x4

#define EM21_FLG_FLOWN 0x1
#define EM21_FLG_PL_VISIBLE 0x2
#define EM21_FLG_ATTACKER 0x4
#define EM21_FLG_PL_GRABBED 0x8
#define EM21_FLG_RUN_AWAY 0x10
#define EM21_FLG_SILENT 0x20
#define EM21_FLG_NO_WANDER 0x40
#define EM21_FLG_PL_KILLED 0x80

extern void (*Em21_routine_0[8])();

extern void (*Em21_sce_mv[3])();

extern void (*Em21_dm[19])();

extern void (*Pldamage_Em21_tbl[6])();

extern void (*Em21_dead_mv[4])();

extern void (*Em21_indoor_br[15])();
extern void (*Em21_indoor_mv[15])();
extern void (*Em21_outdoor_br[15])();
extern void (*Em21_outdoor_mv[15])();

void Em121(ENEMY_WORK *pEm);

void Em21_kage_set(ENEMY_WORK *pEm);

void Em21_mv_wait_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_br_go_wait_i(void);

void Em21_br_take_off_i(void);

void Em21_mv_take_off_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_br_glide_i(void);

void Em21_br_flight_i(ENEMY_WORK *pEm);

void Em21_br_landing_i(void);

void Em21_br_quick_turn_i(ENEMY_WORK *pEm);

void Em21_br_jump_i(void);

void Em21_mv_jump_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_br_fall_i(void);

void Em21_br_crash_f_i(ENEMY_WORK *pEm);

void Em21_br_crash_i(ENEMY_WORK *pEm);

void Em21_br_peck_f_i(ENEMY_WORK *pEm);

void Em21_br_peck_i(ENEMY_WORK *pEm);

void Em21_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_Die(void);

void Em21_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_sce_wait(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_dead_bomb(ENEMY_WORK *pEm);

void Em21_foot_set(ENEMY_WORK *pEm);

void Em21_r0_set(ENEMY_WORK *pEm, uchar R0, uchar R1);

void Em21_r1_set(ENEMY_WORK *pEm, uchar R1);

void Em21_sca_avoid_ck(ENEMY_WORK *pEm);

void Em21_attack_ck(ENEMY_WORK *pEm);

void Em21_run_away_ck(ENEMY_WORK *pEm);

void Em21_pl_dead_ck(ENEMY_WORK *pEm);

void Em21_lock_off_ck(ENEMY_WORK *pEm);

void Em_21_blood_call2(ENEMY_WORK *pEm);

void Em_21_feather_call(ENEMY_WORK *pEm, ulong Num);

void Em21_atd_set(ENEMY_WORK *pEm, short R);

void Pldamege_Em121(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em21_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_br_wait_i(ENEMY_WORK *pEm);
void Em21_mv_go_wait_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_glide_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_flight_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_br_up_i(ENEMY_WORK *pEm);
void Em21_mv_up_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_br_down_i(ENEMY_WORK *pEm);
void Em21_mv_down_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_landing_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_quick_turn_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_fall_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_crash_f_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_crash_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_peck_f_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_mv_peck_i(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dm01(ENEMY_WORK *pEm);
void Em21_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_sce_rush(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_sce_crash(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dead_normal(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dead_bow(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em21_dead_instant(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
