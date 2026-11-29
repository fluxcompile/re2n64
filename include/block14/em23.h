#ifndef BLOCK14_EM23_H
#define BLOCK14_EM23_H

#define EM23_MV_ENTER 0
#define EM23_MV_WALK 1
#define EM23_MV_RUN 2
#define EM23_MV_TURN 3
#define EM23_MV_KILL 4
#define EM23_MV_IDLE 6
#define EM23_MV_LAST 7

#define EM23_PL_DIE 0
#define EM23_PL_STUMBLE 1
#define EM23_PL_BITE_FRONT 2

#define EM23_ATTR_NO_STUMBLE 0x2
#define EM23_ATTR_NECK_ON 0x4
#define EM23_ATTR_ESCAPED 0x8
#define EM23_ATTR_HIT_ENDS_FIGHT 0x10
#define EM23_ATTR_WOUNDED 0x20
#define EM23_ATTR_BLAST_CUT 0x40

#define EM23_MOT_WALK 0
#define EM23_MOT_RUN 1
#define EM23_MOT_TURN_START 2
#define EM23_MOT_TURN_FINISH 3
#define EM23_MOT_LUNGE_BITE 4
#define EM23_MOT_SWALLOW 5
#define EM23_MOT_EMERGE 6
#define EM23_MOT_TURN_AWAY 7
#define EM23_MOT_THRASH 8
#define EM23_MOT_BLAST_FALL 9
#define EM23_MOT_FLINCH 10
#define EM23_MOT_IDLE 11

#define EM23_PLMOT_FALL_FORWARD 0
#define EM23_PLMOT_EATEN 1

#define EM23_SE_HURT_ROAR 0
#define EM23_SE_HIT 5

extern short Em23_life;
extern short Em23_life_easy;

extern unsigned long Limit;

#define Dir Dir_80104580

extern EM23_ESP Blood_tbl[24];

extern DM_ESP2 Spark_tbl[21];

extern DM_ESP2 *pEsp2;

extern void (*Em23_routine_0[])();

extern void (*Em23_damage[5])();

extern void (*Em23_die[0])();

extern void (*Em23_mv_br[8])();

extern void (*Em23_mv[8])();

extern void (*Em23_pldm_tbl[4])();

extern unsigned long Tbl_no;

extern short Spd_z;

extern short Spd_y;

extern short Sp_add_y;

extern short Cspd_z;

extern short Csp_add_z;

void Em123(ENEMY_WORK *pEm);

void Em23_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_ent_br(void);

void Em23_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_run_br(ENEMY_WORK *pEm);

void Em23_run(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_turn_br(void);

void Em23_turn(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_Chit_br(void);

void Em23_haziki_br(void);

void Em23_haziki(void);

void Em23_taiki_br(void);

void Em23_taiki(void);

void Em23_last_br(void);

void Em23_last(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_Bite(ENEMY_WORK *pEm);

void Em23_mouse_move(ENEMY_WORK *pEm);

long Pl_bite_dm(ENEMY_WORK *pEm); /* no return value, but not void (see Dr_mode_set) */

void Player_stumble_ck(ENEMY_WORK *pEm);

long Gas_get(ENEMY_WORK *pEm);

long Em23_get_spd(long Rtime, long Ntime, long Dir);

long Em23_get_spd_r(long Rtime, long Ntime, long Dir);

void Earthquake_move(ENEMY_WORK *pEm);

void Em23_damage_ck(ENEMY_WORK *pEm);

void Em23_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_dm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_die_ck(ENEMY_WORK *pEm);

void Em23_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_Dead(void);

void Em123_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_pl_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_pl_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em23_Head_flying(ENEMY_WORK *pEm);

void Em23_Bomb_tbl_set(void);

void Em23_Bomb_tbl_reset(void);

void Em23_add_dm(ulong Att);

long S_rnd(uchar N, ulong *pBuf, ulong *pBuf2);

void Dm_eff(ENEMY_WORK *pEm);

void Dm_eff_blood(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, ulong Flg);

void Dm_eff_3handgun(ENEMY_WORK *pEm);

void Explosion_blood(ENEMY_WORK *pEm);

void Dm_eff_Frame(ENEMY_WORK *pEm, ulong Id, ulong Type);

void Dm_eff_shotgun(ENEMY_WORK *pEm, ulong Num);

void Em_explosion_set(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Dm_eff_spark(ENEMY_WORK *pEm);

void Color_chg(ENEMY_WORK *pEm, ulong Num, ulong r, ulong g, ulong b);

void Set_esp_w(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Zoom, ulong Cdir_y, ulong Parts_no, SVECTOR *pSvec);

extern long Rumble_reset_flg;
extern long Dir_80166350;
extern short Spd_add;
void Om_explosion_set(OBJ_MODEL_WORK *pOm);

void Em23_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_ent(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_walk_br(ENEMY_WORK *pEm);
void Em23_Chit(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_explosion(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_dm_escape(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_died(ENEMY_WORK *pEm);
void Em23_Pl_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em23_Pl_stumble(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
