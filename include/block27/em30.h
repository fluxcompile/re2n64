#ifndef BLOCK27_EM30_H
#define BLOCK27_EM30_H

#define EM30_MV_PULSE 0
#define EM30_MV_WALK 1
#define EM30_MV_SWING 2
#define EM30_MV_STRIKE 3
#define EM30_MV_KILL 4
#define EM30_MV_BACK_OFF 5
#define EM30_MV_STUCK 6
#define EM30_MV_SWING2 7
#define EM30_MV_ROAR 8
#define EM30_MV_FLEE 9
#define EM30_MV_MUTATE 10
#define EM30_MV_INJECT 11
#define EM30_MV_ROOM_EVENT 12
#define EM30_MV_ROOM_EVENT2 13

#define EM30_TYPE_WALK 1
#define EM30_TYPE_INJECT 2
#define EM30_TYPE_ROOM_EVENT 3
#define EM30_TYPE_ROOM_EVENT2 4
#define EM30_TYPE_PULSE 5

#define EM30_PLDIE_KILL 0

#define EM30_ETC_ENRAGED 0x1
#define EM30_ETC_DM_DECAY 0x2
#define EM30_ETC_LOW_LIFE 0x4
#define EM30_ETC_FLEEING 0x8
#define EM30_ETC_DEAD 0x10
#define EM30_ETC_SWING2_NEXT 0x20
#define EM30_ETC_NO_SEQ_SOUND 0x40
#define EM30_ETC_FLINCHING 0x80

#define EM30_MOT_IDLE 0
#define EM30_MOT_WALK 1
#define EM30_MOT_CHOP 2
#define EM30_MOT_SWING 4
#define EM30_MOT_STAB_DOWN 6
#define EM30_MOT_PULL_ARM_FREE 7
#define EM30_MOT_BACKHAND 8
#define EM30_MOT_HIT_FRONT 10
#define EM30_MOT_LUNGE_SWING 11
#define EM30_MOT_WALK_ARM_RAISED 12
#define EM30_MOT_MUTATE_GROW 15
#define EM30_MOT_JUMP_DOWN 16
#define EM30_MOT_ROAR 17
#define EM30_MOT_MUTATE_ARM 18
#define EM30_MOT_ROAR2 19
#define EM30_MOT_ARM_FORWARD 20

#define EM30_PLMOT_PUSH_UP 1
#define EM30_PLMOT_KNOCK_BACK 2
#define EM30_PLMOT_DIE 7

#define EM30_SE_ACID 0
#define EM30_SE_KILL 1
#define EM30_SE_SWING 3
#define EM30_SE_HIT 6
#define EM30_SE_GROWL 7
#define EM30_SE_DAMAGE 8

#define EM30_CUE_MUTATE_BEGIN 0x1
#define EM30_CUE_INJECT_PLUNGE 0x1
#define EM30_CUE_INJECT_EYE_OPEN 0x2
#define EM30_CUE_ROOM_EVENT_START_WALK 0x1
#define EM30_CUE_ROOM_EVENT_ROOM_MOTION 0x2
#define EM30_CUE_WALK 0x4
#define EM30_CUE_EYE_OPEN 0x8
#define EM30_CUE_STOP 0x10
#define EM30_CUE_EYE_LOOK_1 0x20
#define EM30_CUE_EYE_LOOK_2 0x40
#define EM30_CUE_EYE_CENTER 0x80
#define EM30_CUE_EYE_CLOSE 0x100

extern uchar Em30_Dm_cnt[18];
void Em30_rocketdm(ENEMY_WORK *pEm);

extern char Em30_iki[64];

extern void (*Pldamage_Em30_tbl[2])();

extern void (*Pldie_Em30_tbl[1])();

extern void (*Em30_mv_br_type00[14])();

extern void (*Em30_mv_type00[14])();

extern void (*Em30_mv_br_type01[0])();

extern void (*Em30_mv_type01[0])();

extern void (*Em30_san_tbl[3])();

extern void (*Em30_Move_type[6])();

extern void (*Em30_sce[0])();

extern void (*Em30_core_me_sa_tbl[3])();
extern void (*Em30_routine_0[])();
extern short Em30_dest[][2];
extern short Em30_dest303[][2];
extern short Em30_hani[][4];
extern short Em30_hani303[][4];
extern short Em30_dir[];
extern short Em30_dir303[];
extern char Em30_me_tate;
extern char Em30_me_yoko;
extern short Em30_me_tate_mv;
extern short Em30_me_yoko_mv;
extern short Em30_me_tate_a;
extern short Em30_me_yoko_a;

extern char Em30_me_tate_d;

extern char Em30_me_yoko_d;

void Em30_after(void);

void Em30_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_Move_type05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv00_br(ENEMY_WORK *pEm);

void Em30_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv02_br(void);

void Em30_mv03_br(void);

void Em30_mv04_br(void);

void Em30_mv05_br(ENEMY_WORK *pEm);

void Em30_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv06_br(void);

void Em30_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv07_br(void);

void Em30_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv08_br(void);

void Em30_mv09_br(void);

void Em30_mv0a_br(void);

void Em30_san(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_san_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_san_mv02(void);

void Em30_mv0b_br(void);

void Em30_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_mv0c_br(void);

void Em30_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_firedm(ENEMY_WORK *pEm);

void Em30_ryudm(ENEMY_WORK *pEm);

void Em30_bomdm(ENEMY_WORK *pEm);

void Em30_spdm(ENEMY_WORK *pEm);

void Em30_mgdm(ENEMY_WORK *pEm);

void Em30_dm01(void);

void Em30_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_sce00(void);

void Em30_Dead(void);

void Pldamege_Em130(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em130(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em30_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_core_mv00(void);

void Em30_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_syoku(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_hand(ENEMY_WORK *pEm, MATRIX *pM);

extern uchar Em30_kuchi_mv09[12];

extern uchar Em30_kuchi_mv09_01[12];

typedef struct { uchar v[15]; } EM30_ME4_T;

extern const EM30_ME4_T Em30_me4_init;

void Em30_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv01_br(ENEMY_WORK *pEm);
void Em30_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_san_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em30_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);

#define EM30_SEQ_HIT_LOW SEQF_CUE(0)
#define EM30_SEQ_KILL_BLOOD SEQF_CUE(1)
#define EM30_SEQ_HIT (EM30_SEQ_HIT_LOW | SEQF_CUE(1))

#endif
