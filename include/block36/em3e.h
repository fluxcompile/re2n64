#ifndef BLOCK36_EM3E_H
#define BLOCK36_EM3E_H

#define EM3E_MOT_SLIDE_TO_2 0
#define EM3E_MOT_SLIDE_TO_3 1

extern void (*Em3e_routine_0[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em13e(ENEMY_WORK *pEm);

void Em3e_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3e_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3e_wait(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3e_sce(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM3E_RT_WAIT 2

#define EM3E_MV_PAIR 10
#define EM3E_MV_PAIR_BACK 11
#define EM3E_MV_PAIR_FIRST 12
#define EM3E_MV_PLAY 13

#endif
