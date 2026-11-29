#ifndef BLOCK16_EM25_H
#define BLOCK16_EM25_H

#define EM25_MV_IDLE 0
#define EM25_MV_WALK 1
#define EM25_MV_TURN 4
#define EM25_MV_FACE 5
#define EM25_MV_ATTACK 7
#define EM25_MV_SPIT 8
#define EM25_MV_DODGE 9
#define EM25_MV_TO_WALL 10
#define EM25_MV_AVOID 11

#define EM25_WALL_INIT 0
#define EM25_WALL_CRAWL 1
#define EM25_WALL_WAIT 2
#define EM25_WALL_TURN 3
#define EM25_WALL_CLIMB 4
#define EM25_WALL_TO_CEIL 5
#define EM25_WALL_ATTACK 6
#define EM25_WALL_SPIT 7

#define EM25_MOT_IDLE 0
#define EM25_MOT_WALK_FAST 1
#define EM25_MOT_WALK 2
#define EM25_MOT_WALK_SLOW 3
#define EM25_MOT_REAR_UP 4
#define EM25_MOT_REARED 5
#define EM25_MOT_REAR_DOWN 7
#define EM25_MOT_HOP 8
#define EM25_MOT_LAND 9
#define EM25_MOT_SPIT_HIGH 10
#define EM25_MOT_SPIT 11
#define EM25_MOT_DIE_FLIP_OVER 12
#define EM25_MOT_DEAD_FLIPPED 13
#define EM25_MOT_LEAP 14

#define EM25_SE_STEP_A 0
#define EM25_SE_ATTACK_HIT 1
#define EM25_SE_SPIT 3
#define EM25_SE_LAND 5
#define EM25_SE_LAND_WATER 6
#define EM25_SE_STEP_B 8
#define EM25_SE_STEP_C 9
#define EM25_SE_STEP_WATER 10

void Set_poison(ENEMY_WORK *pEm, ulong Type, short Dir);

long Ck_wall_edge(ENEMY_WORK *pEm, short Scdir);

long Em25_goto00(ENEMY_WORK *pEm, short Add_dir);

long Ck_near_wall(ENEMY_WORK *pEm, SCA_DATA *pSc, short dir);

void Set_gunrange();

PLAYER_WORK *Get_target_pl(ENEMY_WORK *pEm);

void Em25_spark_move(ENEMY_WORK *pEm);

void Em25_kage_move(ENEMY_WORK *pEm);

extern void (*Em25_move_tbl[4])();

extern void (*Em25_routine_0[8])();

extern void (*move_wallset_tbl[8])();

extern void (*move_wall_tbl[8])();

extern void (*Em25_ceiling_tbl[12])();

extern void (*Em25_floor_tbl[10])();

void Em25_add_speed(ENEMY_WORK *pEm, short Add_x, short Add_y, short Add_z);

void Set_foot_se(ENEMY_WORK *pEm);

short Ck_wall_to_pl(ENEMY_WORK *pEm, short Add_dir);

void Em25_wall_rot(ENEMY_WORK *pEm, short Dir);

void Em125(ENEMY_WORK *pEm);

void Em25_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Move_floor(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_mv_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_mv000(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

long Em25_mv08sp(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Move_ceiling(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_mv001(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Move_walldown(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_wall_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall000(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall200(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall60(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall70(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

short Get_wallshot(ENEMY_WORK *pEm);

void Em25_Move_wallset(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall001(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Mv_wall201(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

long Em25_atck_ck(ENEMY_WORK *pEm, long R, long H);

extern EM20_BLOOD_TBL blood_id_tbl[11];

extern void (*dm_ftl21_tbl[3])();

extern uchar hitmark_tbl00[4];

extern SVECTOR shibuki_tbl[8];

extern void (*dm_ftl11_tbl[3])();

extern void (*Em25_dm[19])();

extern void (*die_ftl20_tbl[3])();

extern void (*die_ftl_tbl[4])();

extern void (*die_nml20_tbl[3])();

extern void (*die_nml10_tbl[3])();

extern void (*die_nml_tbl[4])();

extern void (*dmg_ftl_tbl[4])();

extern void (*dmg_nml_tbl[4])();

extern void (*em25_die_tbl[19])();

extern uchar foot_se_tbl[4];

extern uchar biripos_tbl[8];
extern uchar next_rtn_tbl[8];
extern ushort Em25_life[16];
extern ushort Em25_life_easy[16];
extern AT_DATA Em25_hit_tbl[4];
extern short ceil_turn_tbl[];
extern uchar float_fy[];
extern long Em25_mv01_tbl[3][3];
long Ck_land(ENEMY_WORK *pEm, long Fe, long Fg, long Fw);

void Em25_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl110(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl111(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl112(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl12(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl210(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_fire2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml100(ENEMY_WORK *pEm);

void Em25_Die_nml1010(ENEMY_WORK *pEm);

void Em25_Die_nml102(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml200(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_nml30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_ftl(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_ftl10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_ftl20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_ftl200(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Die_ftl30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Die_break_set(ENEMY_WORK *pEm);

void Em25_Die_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_Scenario(void);

void Em25_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_float_move(ENEMY_WORK *pEm);

void Em25_foot_set(ENEMY_WORK *pEm, uchar Flg);

long Ck_lock_wall(ENEMY_WORK *pEm);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

long atck_ck_main(ENEMY_WORK *pEm, ulong pl, long R);

long Foot_break_set(ENEMY_WORK *pEm);

void Em25_Set_child(ENEMY_WORK *pEm, ushort type, uchar cnt);

void Em25_Pl_to_dmg(ulong pl, uchar dir);

void Em25_Pl_to_die(ulong Target);

void Chg_modelcol(ENEMY_WORK *pEm, ulong Rgb);

void Em25_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv011(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv071(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Mv_wall40(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Mv_wall50(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em25_dm_ftl211(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_dm_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_dm_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_nml101(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_nml201(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_ftl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em25_Die_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM25_SEQ_SPIT SEQF_CUE(0)
#define EM25_SEQ_FTL_DOWN SEQF_CUE(2)
#define EM25_SEQ_DOWN SEQF_CUE(3)
#define EM25_SEQ_STEP SEQF_CUE(4)

#endif
