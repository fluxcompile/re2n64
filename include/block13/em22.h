#ifndef BLOCK13_EM22_H
#define BLOCK13_EM22_H

#define EM22_MV_IDLE 0
#define EM22_MV_CLIMB 1
#define EM22_MV_TURN 2
#define EM22_MV_CALM 4
#define EM22_MV_SEARCH 5
#define EM22_MV_BACK_OFF 6
#define EM22_MV_WALL_CRAWL 7
#define EM22_MV_TONGUE 8
#define EM22_MV_SLASH 9
#define EM22_MV_LEAP 10
#define EM22_MV_CEILING 11
#define EM22_MV_CRAWL 12
#define EM22_MV_WALL_DROP 13
#define EM22_MV_ALERT 14
#define EM22_MV_THINK 15
#define EM22_MV_SCE_CEILING_DROP 16
#define EM22_MV_SCE_FALL 17
#define EM22_MV_SCE_CRAWL 18
#define EM22_MV_APPROACH 19
#define EM22_MV_RUN 20
#define EM22_MV_CEILING_CHASE 21
#define EM22_MV_SCE_ENTRY 22
#define EM22_MV_CEILING_CUE 23

#define EM22_ATTR_JUST_HIT 0x1
#define EM22_ATTR_CROUCH 0x2
#define EM22_ATTR_MUTE 0x4
#define EM22_ATTR_TURN_XZ_DONE 0x10
#define EM22_ATTR_TURN_Y_DONE 0x20
#define EM22_ATTR_FLOOR_WALL_TURN 0x40
#define EM22_ATTR_ON_WALL 0x80
#define EM22_ATTR_SCA_SKIP 0x100
#define EM22_ATTR_LEAP_AIR 0x200

#define EM22_MOT_CRAWL 0
#define EM22_MOT_CREEP 1
#define EM22_MOT_WALK_RAISED 2
#define EM22_MOT_IDLE_CROUCHED 3
#define EM22_MOT_IDLE_RAISED 4
#define EM22_MOT_CROUCH_SLOW 5
#define EM22_MOT_CROUCH 6
#define EM22_MOT_TONGUE 7
#define EM22_MOT_FLINCH 8
#define EM22_MOT_BLOWN_BACK 9
#define EM22_MOT_BLOWN_FORWARD 10
#define EM22_MOT_DYING_ON_BACK 11
#define EM22_MOT_JUMP_DOWN 14
#define EM22_MOT_TURN_CORNER_OUT 16
#define EM22_MOT_TURN_CORNER_IN 17
#define EM22_MOT_WALL_DROP_RIGHT 12
#define EM22_MOT_DROP_OFF_CEILING 18
#define EM22_MOT_FALL_LAND 19
#define EM22_MOT_SLASH 21
#define EM22_MOT_GET_UP_FROM_BACK 22
#define EM22_MOT_FALL_ONTO_BACK 25
#define EM22_MOT_WALL_DROP_LEFT 26
#define EM22_MOT_CRAWL_SIDE 27
#define EM22_MOT_FALL_BACK 28
#define EM22_MOT_FALL_FORWARD 29
#define EM22_MOT_RUN 30
#define EM22_MOT_LEAP_START 31
#define EM22_MOT_LEAP_AIR 32
#define EM22_MOT_LEAP_LAND 33
#define EM22_MOT_KNOCKED_OFF_WALL 34

#define EM22_SE_LAND 2
#define EM22_SE_TONGUE 5
#define EM22_SE_HURT 7
#define EM22_SE_LEAP_HIT 10

extern BLOOD_DATA Blood_point_tbl[];

extern long Ground_in_pos;

extern long Ceiling_in_pos;

extern long Ceiling;

extern ulong Wep_blood_tbl[20][2];

extern void (*Em22_routine_0[])();

extern void (*Em22_mv[24])();

extern void (*Em22_dm[8])();

extern void (*Em22_die[6])();

extern void (*Em22_pldm_tbl[])();

ulong Branch(ulong N, ulong A, ulong B, ulong C);

ENEMY_WORK *Em22_search_lv0();

ENEMY_WORK *Em22_search_lv1();

void Em22_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ulong Em22_Wall_escape(ENEMY_WORK *pEm, short Spd, ulong Flg);

void Em22_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv12(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv13(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv15(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_mv16(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_damage_after_ck(ENEMY_WORK *pEm);

void Em22_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_dm_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_die_wall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

long Blood_move(ENEMY_WORK *pEm, WEP_BLOOD *pWb, ulong Front_flg);

extern DM_ESP2 Spark_tbl[];

extern DM_ESP2 *pEsp2;

extern ulong Tongue_flg;

extern ushort Tongue_hit_l[10];

extern SVECTOR Ck_pos;

extern SVECTOR Em22_add_dir;
extern short Axis_add_tbl[][4][3];

extern const short Em22_life[16];
extern const short Em22_life_easy[16];
extern uchar Normal_type_set[];
extern uchar Scenario_type_set[];

void Em122_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Shadow_move(ENEMY_WORK *pEm);
void Em22_Atd_set_2(ENEMY_WORK *pEm);
ulong Wall_turn_ck(ENEMY_WORK *pEm, SVECTOR *pSv);
void Wall_turn_init(ENEMY_WORK *pEm);
void Wall_turn_end(ENEMY_WORK *pEm);
void Dm_eff_leap_hit(ENEMY_WORK *pEm);
void Wall_turning(ENEMY_WORK *pEm);

void Em22_dm_fall_v(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em22_dm_air(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ulong Em22_wall_hosei(ENEMY_WORK *pEm, SVECTOR *pSv);

void Em22_Foot_set(ENEMY_WORK *pEm, ulong Foot_no);

void Dm_eff_spark(ENEMY_WORK *pEm);

void Color_chg(ENEMY_WORK *pEm, ulong Num, ulong r, ulong g, ulong b);

void Em22_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv14(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv17(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_mv11(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_dm_s(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_dm_lf(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_dm_lb(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_dm_flame(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_die_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_die_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_die_climb(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_die_wall_v(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em22_Dead(void);
void Em22_die_air(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
