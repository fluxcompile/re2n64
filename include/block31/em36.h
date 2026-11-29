#ifndef BLOCK31_EM36_H
#define BLOCK31_EM36_H

#define EM36_MV_IDLE 0
#define EM36_MV_ADVANCE 1
#define EM36_MV_APPEAR 2
#define EM36_MV_RETREAT 3
#define EM36_MV_KILL 4

#define EM36_PLDIE_KILL 0

#define EM36_ETC_DM_DECAY 0x1
#define EM36_ETC_BUSY 0x2
#define EM36_ETC_DIE_PENDING 0x4
#define EM36_ETC_EYES_STILL 0x8

#define EM36_MOT_IDLE 0
#define EM36_MOT_ADVANCE_DIP 1
#define EM36_MOT_IDLE_SLOW 2
#define EM36_MOT_IDLE_LOW 3
#define EM36_MOT_ADVANCE_RISE 4
#define EM36_MOT_ADVANCE 5
#define EM36_MOT_DYING 6
#define EM36_MOT_DYING_SHORT 7
#define EM36_MOT_FLINCH 8
#define EM36_MOT_DEVOUR 9
#define EM36_MOT_DIE 10

#define EM36_PLMOT_DRAGGED_IN 0

#define EM36_SE_TENTACLE 0
#define EM36_SE_LASH_A 6
#define EM36_SE_DEVOUR 7
#define EM36_SE_HURT 8
#define EM36_SE_GROWL_A 9
#define EM36_SE_GROWL_B 10
#define EM36_SE_GROWL_C 11
#define EM36_SE_FLINCH 12
#define EM36_SE_DIE 13
#define EM36_SE_LASH_B 14

#define EM36_CUE_APPEAR 0x1
#define EM36_SCE_DYING 0x2

extern short Em37_K_mv03_tbl[116];

extern void (*Em37_K_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

extern MEDAMA Em36_Me[2];

extern uchar Em36_Dm_cnt[];

extern void (*Em36_Move_type[1])();

extern void (*Em36_mv_br_type00[5])();

extern void (*Em36_mv_type00[5])();

extern void (*Em36_sce[])();

extern void (*Pldamage_Em36_tbl[1])();

extern void (*Pldie_Em36_tbl[1])();

extern JH_HEAD G5a_jh0_head[1];

extern JH_HEAD G5a_jh1_head[1];

void Em36_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_mv02_br(void);

void Em36_mv04_br(void);

void Em36_mv05_br(void);

void Em36_mv05(void);

void Em36_mv06_br(void);

void Em36_mv06(void);

void Em36_mv07_br(void);

void Em36_mv07(void);

void Em36_mv08_br(void);

void Em36_mv08(void);

void Em36_mv09_br(void);

void Em36_mv09(void);

void Em36_firedm(ENEMY_WORK *pEm);

void Em36_ryudm(ENEMY_WORK *pEm);

void Em36_spdm(ENEMY_WORK *pEm);

void Em36_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_sce00(void);

void Em36_Dead(void);

void Pldamege_Em136(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_pldm00(void);

void Em36_pldm01(void);

void Pldie_Em136(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em36_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ulong G5a_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

void Em36_core_set_dest(uchar No, short D_x, short D_y);

extern ulong Em36_em37_rtn_tbl[][2];
extern void (*Em36_routine_0[])();

extern short Em36_pos_y;

void Em36_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_mv00_br(ENEMY_WORK *pEm);
void Em36_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_mv01_br(void);
void Em36_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_mv03_br(void);
void Em36_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em36_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_K_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv03(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv04(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv05(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Sa_parts_vtx_morph(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ulong a, ulong *b);
ulong Swap32(ulong x);
void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);

#endif
