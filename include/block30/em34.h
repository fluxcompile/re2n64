#ifndef BLOCK30_EM34_H
#define BLOCK30_EM34_H

#define EM34_MV_MUTATE 0
#define EM34_MV_WALK 1
#define EM34_MV_SLASH 2
#define EM34_MV_PROWL 3
#define EM34_MV_RUSH 4
#define EM34_MV_POUNCE 5
#define EM34_MV_LAND 6
#define EM34_MV_WALL_JUMP 7
#define EM34_MV_BACK_OFF 8
#define EM34_MV_ROAR 10
#define EM34_MV_JUMP 11
#define EM34_MV_CROUCH 12
#define EM34_MV_APPEAR 13
#define EM34_MV_SWEEP 14
#define EM34_MV_GRAB 15
#define EM34_MV_JUMP_UP 16
#define EM34_MV_JUMP_ACROSS 17

#define EM34_PL_GRAB 0

#define EM34_PLDIE_GRAB 2

#define EM34_ETC_DM_DECAY 0x1
#define EM34_ETC_HIT_PL 0x2
#define EM34_ETC_NO_DODGE 0x4
#define EM34_ETC_WALL_JUMPED 0x8
#define EM34_ETC_FALLING 0x10
#define EM34_ETC_ON_UPPER 0x20
#define EM34_ETC_WIDE_SCA 0x40
#define EM34_ETC_AIRBORNE 0x80
#define EM34_ETC_DIE_PENDING 0x100
#define EM34_ETC_JUST_HIT 0x200
#define EM34_ETC_FLINCHING 0x400
#define EM34_ETC_EYES_STILL 0x800
#define EM34_ETC_HOLD_HITBOX 0x1000

#define EM34_MOT_RUN 0
#define EM34_MOT_G3_WALK 2
#define EM34_MOT_G3_SWING_R 3
#define EM34_MOT_G3_SWING_L 4
#define EM34_MOT_WALK 5
#define EM34_MOT_POUNCE 6
#define EM34_MOT_WALL_JUMP_L 7
#define EM34_MOT_G3_FLINCH 8
#define EM34_MOT_G3_ROAR 9
#define EM34_MOT_LOOK_AROUND 10
#define EM34_MOT_SLUMP 11
#define EM34_MOT_MUTATE 12
#define EM34_MOT_AIR_RISE 13
#define EM34_MOT_AIR_FALL 14
#define EM34_MOT_LAND 15
#define EM34_MOT_WALL_JUMP_R 16
#define EM34_MOT_DIE 17
#define EM34_MOT_ROAR 18
#define EM34_MOT_JUMP 19
#define EM34_MOT_JUMP_LAND 20
#define EM34_MOT_CROUCH 21
#define EM34_MOT_CROUCH_IDLE 22
#define EM34_MOT_G3_FALL 23
#define EM34_MOT_G3_LAND 25
#define EM34_MOT_SWEEP 26
#define EM34_MOT_GRAB 27
#define EM34_MOT_DEAD 28

#define EM34_PLMOT_SWING_KILLED 0
#define EM34_PLMOT_GRABBED 1
#define EM34_PLMOT_THROWN 2

#define EM34_SE_G3_GROWL 0
#define EM34_SE_G3_HURT 2
#define EM34_SE_G3_HIT 3
#define EM34_SE_G3_SPARK 4
#define EM34_SE_GROWL_A 0
#define EM34_SE_JUMP 2
#define EM34_SE_LAND 3
#define EM34_SE_LAND_UPPER 4
#define EM34_SE_HIT_A 6
#define EM34_SE_HIT_B 7
#define EM34_SE_GROWL_B 10
#define EM34_SE_HURT 13

#define EM34_CUE_DROP_IN 0x1
#define EM34_SCE_SLUMP 0x2
#define EM34_SCE_DYING 0x4
#define EM34_SCE_MUTATED 0x8
#define EM34_CUE_START_CHASE 0x10

extern uchar Em34_Dm_cnt[18];
void Em34_rocketdm(ENEMY_WORK *pEm);

extern char Em34_iki[64];
extern short Em34_back_pos_x;
extern short Em34_back_pos_z;
extern short Em34_sake_cnt;

extern SVECTOR Em34_T_PL_POS;
extern short Em34_hosei_pos[9][2];
extern short Em34_mv10_pos[8][2];
extern uchar Em34_uppos;
extern uchar Em34_uppos_no[4];
extern short Em34_mv10_downpos[16][2];
extern uchar Em34_pl_downpos_no;
extern short Em34_kuchi_mv2_tbl[32];

extern MEDAMA Em34_Me[3];

extern void (*Em34_Move_type[2])();

extern void (*Em34_mv_br_type00[18])();

extern void (*Em34_mv_type00[18])();

extern void (*Em34_Damage_type[2])();

extern void (*Em34_sce[2])();

extern void (*Pldamage_Em34_tbl[2])();

extern void (*Pldie_Em34_tbl[3])();

extern void (*Em34_kuchi_move_tbl[7])();

extern JH_HEAD Em34_jh0_head[1];

void Em34_after(ENEMY_WORK *pEm);

void Em34_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_mv00_br(ENEMY_WORK *pEm);

void Em34_mv01_br(ENEMY_WORK *pEm);

void Em34_mv02_br(void);

void Em34_mv04_br(void);

void Em34_mv05_br(void);

void Em34_mv06_br(void);

void Em34_mv07_br(void);

void Em34_mv09_br(void);

void Em34_mv0a_br(void);

void Em34_mv0b_br(void);

void Em34_mv0c_br(void);

void Em34_mv0d_br(void);

void Em34_mv0e_br(void);

void Em34_mv0f_br(void);

void Em34_mv10_br(void);

void Em34_Tume_color(ENEMY_WORK *pEm, ulong Flg);

void Em34_firedm(ENEMY_WORK *pEm);

void Em34_ryudm(ENEMY_WORK *pEm);

void Em34_bomdm(ENEMY_WORK *pEm);

void Em34_spdm(ENEMY_WORK *pEm);

void Em34_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em134(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em134(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em34_hand_right(ENEMY_WORK *pEm, MATRIX *pM);

void Em34_hand_left(ENEMY_WORK *pEm, MATRIX *pM);

void Foot_set_Em34(ENEMY_WORK *pEm, ulong Mode, ulong Foot_no);

void Em34_kuchi_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em34_kuchi_mv1(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em34_kuchi_mv3(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em34_kuchi_mv5(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em34_dir_spd(ENEMY_WORK *pEm, short Dir, SVECTOR *pSpd);

ulong Em34_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

void Em34_Jh_move(ENEMY_WORK *pEm);

void Em34_core_set_dest(uchar No, short D_x, short D_y);

extern ulong Em34_kage_rgb;

void Em34_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv03_br(ENEMY_WORK *pEm);
void Em34_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv08_br(ENEMY_WORK *pEm);
void Em34_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_mv10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_Damage_33(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_Damage_34(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_pldie01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em34_kuchi_mv0(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv2(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv4(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv6(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
ulong Em34_kabe_dir(ENEMY_WORK *pEm, short Ck);
ulong Em34_pl_pos(ENEMY_WORK *pEm, SVECTOR *pSv, ulong L, ushort Flg);
void Em34_kubi(ENEMY_WORK *pEm);
void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);

#define EM34_SEQ_HIT SEQF_CUE(0)
#define EM34_SEQ_STOMP SEQF_CUE(0)

#endif
