#ifndef BLOCK26_EM2F_H
#define BLOCK26_EM2F_H

#include "block26/em2f_req.h"

#define EM2F_MOT_SWAY_WIDE 1
#define EM2F_MOT_SWAY_WIDE_SLOW 2
#define EM2F_MOT_LASH 4
#define EM2F_MOT_THRASH 5

#define EM2F_SE_HIT 0
#define EM2F_SE_BURN 8

#define EM2F_CUE_DIE 1

extern ulong Em2f_die_cnt;

extern void (*Em2f_routine_0[8])();

extern void (*Mv_move_tbl[10])();

extern void (*move_atck_tbl[3])();

extern uchar atck_wait_tbl[8];

extern void (*Em2f_dmg_tbl[6])();

extern void (*dmg_omake_tbl[2])();

extern void (*em2f_die_tbl[19])();

extern struct EM20_BLOOD_TBL blood_id_tbl[6];

extern JH_TBL Iv_jh0_tbl[10];

extern JH_HEAD Iv_jh0_head[1];

extern JH_TBL Iv_jh1_tbl[13];

extern JH_HEAD Iv_jh1_head[1];

void Em12f(ENEMY_WORK *pEm);

void Em2f_after(ENEMY_WORK *pEm);

void Em2f_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Mv_dummy(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Mv_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void move_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void move_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void move_atck20_0(ENEMY_WORK *pEm);

void move_atck30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_neck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_dmg(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_color(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_ivyfall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_gas(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_hole(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_hole00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_move_hole10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_dmg_fall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_dmg_omake00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_dmg_oki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2f_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

PARTS_W *Get_parts_pos(ENEMY_WORK *pTg, SVECTOR *pSv, ulong no);

void On_Ivyparts(ENEMY_WORK *pEm, ulong mode);

long hit_ck_main(ENEMY_WORK *pEm, long pl, short dmg);

long Atck_hit_ck(ENEMY_WORK *pEm, short dmg);

void Em2f_Pl_to_dmg(PLAYER_WORK *pPl, uchar dir);

void Em2f_Pl_to_die(PLAYER_WORK *pPl);

void Set_req(ENEMY_WORK *pEm, uchar req);

void Pcolor_dec(ENEMY_WORK *pEm);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

ulong Iv_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

void Iv_Jh_move(ENEMY_WORK *pEm);

void move_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2f_dmg_down(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2f_dmg_omake(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2f_dmg_omake10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2f_dmg_bom(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2f_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM2F_SEQ_HIT SEQF_CUE(1)
#define EM2F_SEQ_SWING_BACK SEQF_CUE(0)
#define EM2F_SEQ_NEXT SEQF_CUE(0)

#endif
