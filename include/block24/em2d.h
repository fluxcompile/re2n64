#ifndef BLOCK24_EM2D_H
#define BLOCK24_EM2D_H

#define EM2D_MV_HIDE 0
#define EM2D_MV_SWAY 1
#define EM2D_MV_REACH 3
#define EM2D_MV_GRAB 4
#define EM2D_MV_RETRACT 5
#define EM2D_MV_GRAB_WAIT 6
#define EM2D_MV_END 7

#define EM2D_PL_GRAB 0

#define EM2D_MOT_EMERGE 0
#define EM2D_MOT_SWAY 1
#define EM2D_MOT_REACH 3
#define EM2D_MOT_RETRACT 4
#define EM2D_MOT_GRAB 5

#define EM2D_PLMOT_FLAIL 0
#define EM2D_PLMOT_RECOVER 1

#define EM2D_SE_MOAN_A 0
#define EM2D_SE_MOAN_B 1
#define EM2D_SE_PAIN_A 2
#define EM2D_SE_PAIN_B 3
#define EM2D_SE_EMERGE 4
#define EM2D_SE_GRAB_A 5
#define EM2D_SE_RETRACT 6
#define EM2D_SE_GRAB_B 7

extern uchar P_hand[2][7];

extern void (*Em2d_routine_0[])();

extern void (*Em2d_Move_type[2])();

extern void (*Em2d_mv_br_type00[8])();

extern void (*Em2d_mv_type00[8])();

extern void (*Em2d_mv_br_type01[8])();

extern void (*Em2d_mv_type01[8])();

extern void (*Em2d_dm[])();

extern void (*Em2d_die[])();

extern void (*Em2d_sce[])();

extern void (*Pldie_Em2d_tbl[])();

extern void (*Pldamage_Em2d_tbl[])();

extern uchar Se_call;

void Em12d(ENEMY_WORK *pEm);

void Em2d_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv01_br(ENEMY_WORK *pEm);

void Em2d_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv02_br(void);

void Em2d_mv02(void);

void Em2d_mv03_br(ENEMY_WORK *pEm);

void Em2d_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv04_br(void);

void Em2d_mv05_br(void);

void Em2d_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv06_br(void);

void Em2d_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv07_br(void);

void Em2d_mv07(void);

void Em2d_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_sce00(void);

void Em2d_Dead(void);

void Pldie_Em12d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Hand_display(ENEMY_WORK *pEm, uchar L_r, uchar On_off);

void Pldamege_Em12d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2d_mv00_br(ENEMY_WORK *pEm);
void Em2d_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
