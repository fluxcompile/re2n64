#ifndef BLOCK37_EM3F_H
#define BLOCK37_EM3F_H

#define EM3F_MOT_FOLD_IN 0

#define EM3F_CUE_FOLDED 1

extern void (*Em3f_routine_0[4])(ENEMY_WORK *pEm);

void Em13f(ENEMY_WORK *pEm);

void Em3f_init(ENEMY_WORK *pEm);

void Em3f_main(ENEMY_WORK *pEm);

void Em3f_wait(ENEMY_WORK *pEm);

void Em3f_end(ENEMY_WORK *pEm);

#define EM3F_RT_WAIT 2
#define EM3F_RT_END 3

#endif
