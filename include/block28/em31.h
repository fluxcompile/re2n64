#ifndef BLOCK28_EM31_H
#define BLOCK28_EM31_H

#define EM31_MV_IDLE 0
#define EM31_MV_WALK 1
#define EM31_MV_SWING 2
#define EM31_MV_INTIMIDATE 3
#define EM31_MV_GRAB 4
#define EM31_MV_BACK_OFF 5
#define EM31_MV_ENTRANCE 7
#define EM31_MV_SMASH 8
#define EM31_MV_ROOM_EVENT 9

#define EM31_MUTANT_WALK 1
#define EM31_MUTANT_SLASH 2
#define EM31_MUTANT_BACK_OFF 5
#define EM31_MUTANT_TRANSFORM 6

#define EM31_AMBUSH_HIDE 0
#define EM31_AMBUSH_ATTACK 1

#define EM31_TYPE_MUTANT 1
#define EM31_TYPE_AMBUSH 2
#define EM31_TYPE_ROOM_EVENT 3

#define SA_DAT(pP) ((short *)(pP)->pSa_dat_head)

#define EM31_PL_GRAB 0

#define EM31_PLDIE_KILL 0

#define EM31_ETC_NO_DM_COUNT 0x1
#define EM31_ETC_DM_DECAY 0x2
#define EM31_ETC_LOW_LIFE 0x4
#define EM31_ETC_DEAD 0x10
#define EM31_ETC_BREATHING 0x20
#define EM31_ETC_CLAWS_TINTED 0x40
#define EM31_ETC_NO_FLINCH 0x80
#define EM31_ETC_MUTATED 0x100
#define EM31_ETC_FLINCHING 0x200

#define EM31_MOT_IDLE 0
#define EM31_MOT_WALK 1
#define EM31_MOT_MUTANT_WALK 2
#define EM31_MOT_GRAB 5
#define EM31_MOT_SWING 6
#define EM31_MOT_SWING_RETURN 7
#define EM31_MOT_LIFT_SLAM 9
#define EM31_MOT_DIE_FORWARD 10
#define EM31_MOT_LUNGE 11
#define EM31_MOT_SLASH_HIGH 12
#define EM31_MOT_SLASH_LOW 13
#define EM31_MOT_MUTATE 14
#define EM31_MOT_LAND 15
#define EM31_MOT_REACH_DOWN 16
#define EM31_MOT_PULL_UP 17
#define EM31_MOT_SWIPE_DOWN 18
#define EM31_MOT_STAND_UP 19
#define EM31_MOT_HUNCH 20
#define EM31_MOT_STRAIGHTEN_UP 21
#define EM31_MOT_RAISE_ARM 22
#define EM31_MOT_INTIMIDATE 23

#define EM31_PLMOT_LIFT_SLAM 0

#define EM31_SE_HIT_A 2
#define EM31_SE_HIT_B 4
#define EM31_SE_KILL 5
#define EM31_SE_HIT_C 6
#define EM31_SE_SCRAPE 7
#define EM31_SE_GRAB 8
#define EM31_SE_GROWL 9
#define EM31_SE_MUTATE 12
#define EM31_SE_WALK 13

#define EM31_CUE_ENTRANCE_STAND_UP 0x1
#define EM31_CUE_ROOM_EVENT_LUNGE 0x1
#define EM31_SCE_TRANSFORMED 0x2
#define EM31_CUE_DROP_DOWN 0x4
#define EM31_CUE_AMBUSH 0x10
#define EM31_CUE_LAST_AMBUSH 0x20

extern char Em31_Dm_cnt[];
void Em31_rocketdm(ENEMY_WORK *pEm);

extern void (*Em31_Move_type[4])();

extern void (*Em31_mv_br_type00[10])();

extern void (*Em31_mv_type00[10])();

extern void (*Em31_mv_br_type01[7])();

extern void (*Em31_mv_type01[7])();

extern void (*Em31_mv_br_type02[2])();

extern void (*Em31_mv_type02[2])();

extern short Em31_mv08_pod[][2];

extern void (*Em31_sce[2])();

extern void (*Pldamage_Em31_tbl[2])();

extern void (*Pldie_Em31_tbl[1])();

extern void (*Em31_core_me_sa_tbl[])();
extern char Em31_me_tate_d;
extern char Em31_me_yoko_d;
extern void (*Em31_routine_0[8])();
extern char Em31_iki[];
extern char Em31_me_tate;
extern char Em31_me_yoko;
extern short Em31_me_tate_mv;
extern short Em31_me_yoko_mv;
extern short Em31_me_tate_a;
extern short Em31_me_yoko_a;

void Em31_after(void);

void Em31_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_Move_type02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_mv00_br(ENEMY_WORK *pEm);

void Em31_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_mv01_br1(ENEMY_WORK *pEm);

void Em31_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_mv02_br(void);

void Em31_mv03_br(ENEMY_WORK *pEm);

void Em31_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_mv04_br(void);

void Em31_mv05_br(ENEMY_WORK *pEm);

void Em31_mv05_br1(ENEMY_WORK *pEm);

void Em31_mv06_br(void);

void Em31_mv07_br(void);

void Em31_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_mv09_br(void);

void Em31_mv0a_br(void);

void Em31_mv0b_br(void);

void Em31_mv0c_br(void);

void Em31_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_spdm(ENEMY_WORK *pEm);

void Em31_dm01(void);

void Em31_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_sce00(void);

void Em31_Dead(void);

void Pldamege_Em131(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em131(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em31_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em31_core_mv00(void);

void Em31_hand(ENEMY_WORK *pEm, MATRIX *pM);

void Em31_hand_left(ENEMY_WORK *pEm, MATRIX *pM);

void Em31_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv01_br(ENEMY_WORK *pEm);
void Em31_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv08_br(ENEMY_WORK *pEm);
void Em31_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em31_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em31_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);
long Em31_Tume_color(ENEMY_WORK *pEm);
void Rot_neck_em_n(ENEMY_WORK *pEm, short Dir, SVECTOR *pRot);

#define EM31_SEQ_ACTIVE (SEQF_CUE(0) | SEQF_CUE(1))

#endif
