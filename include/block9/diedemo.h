#ifndef BLOCK9_DIEDEMO_H
#define BLOCK9_DIEDEMO_H

extern DIEDEMO Diedemo;

extern VCUT Dievcut;

extern void (*pDie_move_tbl[7])();

void Die_snd_trans(ulong Size);

extern CUTINFO Cutinfo[15];

void Die_spr_load(void);

void Die_spr_move(void);

void Die_demo_move(void);

void Die_move_wait(void);

void Die_move_set_cut(void);

void Die_move_set_cut_usual(void);

void Die_enemy_set(void);

void Die_light_set(void);

void Die_vcut_set(void);

void Die_move_pause(void);

void Die_move_out(void);

void Die_move_end(void);

void Spiral_move(void);

extern DIESPR *pDiespr;

extern RCUT Camera;

extern void (*pDie_spr_tbl[4])();

void Die_spr_init(void);

void Die_spr_move_init(void);

void Die_blood_move_init(void);

void Die_spr_move_end(void);

void Die_blood_move_main(void);

#endif
