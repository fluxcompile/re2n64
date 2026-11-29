#ifndef BLOCK23_EM2C_H
#define BLOCK23_EM2C_H

#define EM2C_MV_WAIT 0

void Em12c(ENEMY_WORK *pEm);

void Em2c_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2c_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
