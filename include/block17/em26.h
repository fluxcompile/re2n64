#ifndef BLOCK17_EM26_H
#define BLOCK17_EM26_H

#define EM26_MV_IDLE 0
#define EM26_MV_WALK 1
#define EM26_MV_FALL 2
#define EM26_MV_JUMP 3
#define EM26_MV_SWIM 4

#define EM26_SE_DIE 7

extern void (*Em26_routine_0[8])();

extern void (*em26_move_tbl[5])();

extern uchar dieblood_type_tbl[21];

extern EM20_BLOOD_TBL blood_id_tbl[5];

extern uchar routine_tbl[6];

extern void (*mv_walk_tbl[2])();

void Em126(ENEMY_WORK *pEm);

void Em26_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_dummy(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_walk00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_walk10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_jump(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Mv_swim(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Damage(void);

void Em26_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_dm01(void);

void Em26_dm02(void);

void Em26_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Die10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em26_Scenario(void);

void Em26_Dead(void);

void Pldamage_Em126(void);

ulong Em26_atck_ck(ENEMY_WORK *pEm, ulong pl);

void Set_blood(ENEMY_WORK *pTg, uchar parts, uchar type);

void Em26_Pl_to_dmg(PLAYER_WORK *pPl, uchar dir);

long Get_sc_hit(ENEMY_WORK *pEm);

#endif
