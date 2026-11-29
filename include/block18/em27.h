#ifndef BLOCK18_EM27_H
#define BLOCK18_EM27_H

#define EM27_MV_NONE 0
#define EM27_MV_CRAWL 1
#define EM27_MV_LEAP 2
#define EM27_MV_EMERGE 3
#define EM27_MV_CLING 4
#define EM27_MV_REAR_UP 5
#define EM27_MV_SPAWN 6
#define EM27_MV_LUNGE 7

#define EM27_TYPE_HIDDEN 0
#define EM27_TYPE_EMERGE 1
#define EM27_TYPE_SPAWN 2
#define EM27_TYPE_CRAWL 3

#define EM27_PL_CLING 0

#define EM27_ETC_DIE_ON_LANDING 0x1

#define EM27_MOT_CRAWL 0
#define EM27_MOT_REAR_UP 1
#define EM27_MOT_LEAP 2
#define EM27_MOT_FALL 3
#define EM27_MOT_WRITHE_A 4
#define EM27_MOT_WRITHE_B 5
#define EM27_MOT_BURST_OUT 6
#define EM27_MOT_CLIMB 7
#define EM27_MOT_BITE 8
#define EM27_MOT_TWITCH 9
#define EM27_MOT_TWITCH_SLOW 11
#define EM27_MOT_HANG_HEAD_DOWN 12
#define EM27_MOT_LUNGE 13
#define EM27_MOT_HANG_HEAD_UP 14
#define EM27_MOT_BURROW 15

#define EM27_PLMOT_STRUGGLE 0
#define EM27_PLMOT_STRUGGLE_SHORT 1
#define EM27_PLMOT_HEAD_JERK 2
#define EM27_PLMOT_DIE_FACE_UP 3
#define EM27_PLMOT_RECOVER 4

#define EM27_SE_BITE_A 0
#define EM27_SE_ATTACK 1
#define EM27_SE_DIE 3
#define EM27_SE_BURROW 4
#define EM27_SE_WRITHE 5
#define EM27_SE_SPAWN 7
#define EM27_SE_BITE_B 8
#define EM27_SE_BITE_C 10
#define EM27_SE_BITE_D 11

#define EM27_CUE_EMERGE 0x1

extern void (*Em27_routine_0[8])();

extern void (*Em27_mv_br_type00[8])();

extern void (*Em27_mv_type00[8])();

extern void (*Em27_die[18])();

extern void (*Pldamage_Em27_tbl[1])();

extern void (*Pldie_Em27_tbl[])();

void Em127(ENEMY_WORK *pEm);

void Em27_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_mv00_br(void);

void Em27_mv00(void);

void Em27_mv01_br(ENEMY_WORK *pEm);

void Em27_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_mv02_br(void);

void Em27_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_mv03_br(void);

void Em27_mv04_br(void);

ulong Em27_gacha_ch(void);

void Em27_mv05_br(void);

void Em27_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_mv06_br(void);

void Em27_mv07_br(void);

void Em27_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_pl_on(ENEMY_WORK *pEm, ulong L, short Dir);

void Em27_Damage(void);

void Em27_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_Scenario(void);

void Em27_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em127(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em127(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em27_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em27_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em27_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em27_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
