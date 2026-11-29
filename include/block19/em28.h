#ifndef BLOCK19_EM28_H
#define BLOCK19_EM28_H

#define EM28_MV_IDLE 0
#define EM28_MV_WALK 1
#define EM28_MV_TURN 2
#define EM28_MV_ATTACK 3
#define EM28_MV_SPAWN 6
#define EM28_MV_BIRTH 8
#define EM28_MV_RETREAT 9

#define EM28_TYPE_WALK 1

#define EM28_PL_HIT 0

#define EM28_ETC_ARM_CUT 0x1
#define EM28_ETC_ARM_LOST 0x2
#define EM28_ETC_CORE_FORMED 0x8
#define EM28_ETC_P16_GROWN_Y 0x10
#define EM28_ETC_P16_GROWN_XZ 0x20
#define EM28_ETC_P18_GROWN_Y 0x40
#define EM28_ETC_P18_GROWN_XZ 0x80
#define EM28_ETC_BREATHE 0x100
#define EM28_ETC_ARM_STAGGER 0x200
#define EM28_ETC_ENEMY3_REMOVED 0x400
#define EM28_ETC_FLINCH 0x1000
#define EM28_ETC_TURNING 0x2000
#define EM28_ETC_DYING 0x4000

#define EM28_MOT_WALK 1
#define EM28_MOT_COLLAPSE 2
#define EM28_MOT_GET_UP 3
#define EM28_MOT_ARM_SWING 4
#define EM28_MOT_SPAWN 5
#define EM28_MOT_FLINCH 6
#define EM28_MOT_DIE_FALL_FORWARD 7
#define EM28_MOT_TURN_AROUND 8
#define EM28_MOT_DOWN_WRITHE 9
#define EM28_MOT_STAGGER 10
#define EM28_MOT_DOWN_HEAVE 11
#define EM28_MOT_BIRTH_PULSE 12
#define EM28_MOT_BIRTH_RISE 13
#define EM28_MOT_LIE_TWITCH 14
#define EM28_MOT_LIE_TWITCH_SLOW 15
#define EM28_MOT_LIE_TWITCH_SLOWER 16

#define EM28_SE_ATTACK_HIT 6
#define EM28_SE_BIRTH_PULSE 8
#define EM28_SE_DIE 12

#define EM28_CUE_BIRTH 0x1

extern void (*Em28_Move_type[2])();

extern void (*Em28_mv_br_type00[10])();

extern void (*Em28_mv_type00[10])();

extern void (*Em28_mv_br_type01[])();

extern void (*Em28_mv_type01[])();

extern void (*Em28_sce[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Pldamage_Em28_tbl[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Pldie_Em28_tbl[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em28_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em28_dm[18][9])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern uchar Em28_Dm_cnt[18][2];

extern char Em28_iki[64];
extern char Em28_me_tate;
extern char Em28_me_yoko;
extern short Em28_me_tate_mv;
extern short Em28_me_yoko_mv;
extern short Em28_me_tate_a;
extern short Em28_me_yoko_a;
extern char Em28_me_tate_d;
extern char Em28_me_yoko_d;

void Em28_after(ENEMY_WORK *pEm);

void Em28_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv00_br(ENEMY_WORK *pEm);

void Em28_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv01_br(ENEMY_WORK *pEm);

void Em28_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv02_br(ENEMY_WORK *pEm);

void Em28_mv03_br(ENEMY_WORK *pEm);

void Em28_mv04_br(ENEMY_WORK *pEm);

void Em28_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv05_br(ENEMY_WORK *pEm);

void Em28_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv06_br(ENEMY_WORK *pEm);

void Em28_mv07_br(ENEMY_WORK *pEm);

void Em28_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_mv08_br(ENEMY_WORK *pEm);

void Em28_mv09_br(ENEMY_WORK *pEm);

void Em28_firedm(ENEMY_WORK *pEm);

void Em28_ryudm(ENEMY_WORK *pEm);

void Em28_bomdm(ENEMY_WORK *pEm);

void Em28_spdm(ENEMY_WORK *pEm, uchar Flg);

void Em28_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em128(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em128(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em28_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em28_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);
void Rot_neck_em_n(ENEMY_WORK *pEm, short Dir, SVECTOR *pRot);

#endif
