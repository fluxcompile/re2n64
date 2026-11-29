#ifndef BLOCK35_EM3B_H
#define BLOCK35_EM3B_H

#define EM3B_MV_CRAWL 0
#define EM3B_MV_FALL 1
#define EM3B_MV_SPAWNER 2
#define EM3B_MV_WALL 3
#define EM3B_MV_SCENE_SPAWNER 4
#define EM3B_MV_CIRCLE 5

#define EM3B_TYPE_CRAWL 0
#define EM3B_TYPE_FALL 1
#define EM3B_TYPE_SPAWNER 2
#define EM3B_TYPE_WALL_ROT_Z 3
#define EM3B_TYPE_WALL_ROT_X 4
#define EM3B_TYPE_WALL_ROT_Z_NEG 5
#define EM3B_TYPE_WALL_ROT_X_NEG 6
#define EM3B_TYPE_SCENE_SPAWNER 7
#define EM3B_TYPE_CIRCLE 8

#define EM3B_MOT_CRAWL 0
#define EM3B_MOT_REAR_UP 1

#define EM3B_SE_SPIT 0
#define EM3B_SE_LAND 1

extern short Em23_life;
extern short Em23_life_easy;
extern short Em2a_life[10];
extern short Em2a_life_easy[10];
extern short Em2b_life;
extern short Em2b_life_easy;
extern uchar init_routine_tbl[12];
extern uchar set_max_tbl[4];

void Em3b_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em3b_routine_0[8])();

extern void (*em3b_move_tbl[6])();

extern void (*move_oya_tbl[3])();

extern void (*move_oya2_tbl[3])();

extern EM20_BLOOD_TBL blood_id_tbl[5];

extern uchar set_int_tbl[8];

extern uchar dieblood_type_tbl[20];

extern uchar die_time_tbl[20];

void Em13b(ENEMY_WORK *pEm);

void Em3b_Init_wall(ENEMY_WORK *pEm, short rx, short ry, short rz);

void Em3b_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Move_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_move00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_move10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Move_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Move_oya(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_oya00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_oya10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_oya20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Ck_total(ENEMY_WORK *pEm);

void Em3b_Move_wall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Move_loop(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Move_oya2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_oya200(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_mv_oya220(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3b_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

void Em3b_Pl_to_dmg(ulong pl, uchar dir);

ENEMY_WORK *Set_child(ENEMY_WORK *pEm, ulong Type, long Px, long Pz);

#endif
