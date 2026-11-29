#ifndef BLOCK32_EM37_H
#define BLOCK32_EM37_H

#define EM37_MV_HIDDEN 0
#define EM37_MV_SWAY 4
#define EM37_MV_APPEAR 8
#define EM37_MV_APPEAR_SWING 9
#define EM37_MV_APPEAR_SWAY 10
#define EM37_MV_SCENE_WAIT 15

#define EM37_TYPE_SCENE_WAIT 1
#define EM37_TYPE_HITBOX 8

#define EM37_PL_THROWN 2
#define EM37_PL_KNOCKDOWN 3
#define EM37_PL_KNOCKDOWN_AGAIN 4

#define EM37_MOT_STRAIGHT 0
#define EM37_MOT_HOOK_DOWN 1
#define EM37_MOT_BEND_DOWN 2
#define EM37_MOT_WHIP 7
#define EM37_MOT_SWAY 9
#define EM37_MOT_HANG_WRITHE 13
#define EM37_MOT_SWEEP_LEFT 14
#define EM37_MOT_SWEEP_RIGHT_LOW 15
#define EM37_MOT_SWEEP_RIGHT_HIGH 16
#define EM37_MOT_THRASH 17
#define EM37_MOT_THRASH_ON_GROUND 19
#define EM37_MOT_SLAM 21
#define EM37_MOT_CURL_DOWN 22
#define EM37_MOT_SLAM_LOW 23

#define EM37_PLMOT_FALL_FORWARD 0
#define EM37_PLMOT_PUSH_UP 1
#define EM37_PLMOT_KNOCK_BACK 2
#define EM37_PLMOT_LIE_FACE_DOWN 3
#define EM37_PLMOT_KNOCKED_DOWN_FORWARD 4
#define EM37_PLMOT_HIT_ON_GROUND 5

#define EM37_SE_TENTACLE 0
#define EM37_SE_LAND 1
#define EM37_SE_STRIKE 2
#define EM37_SE_HIT 3
#define EM37_SE_STRETCH 15

#define EM37_CUE_APPEAR 0x1

extern SVECTOR Em37_mv0b_tbl[16];

extern void (*Em37_Move_type[2])();

extern void (*Em37_mv_br_type00[16])();

extern void (*Em37_mv_type00[16])();

extern void (*Em37_mv_br_type01[])();

extern void (*Em37_mv_type01[])();

extern void (*Em37_sce[])();

extern void (*Pldamage_Em37_tbl[])();

extern void (*Pldie_Em37_tbl[])();

extern short Em37_mv03_dir_tbl[4];

extern short Em37_mv08_tbl[4][6];

extern uchar Em37_mv03_tbl[2][4];

extern short Em37_mv0d_tbl[][3];

extern JH_HEAD G5s_jh0_head[1];

extern JH_HEAD G5s_jh1_head[1];

extern JH_HEAD G5s_jh2_head[1];

void Em37_after(ENEMY_WORK *pEm);

void Em37_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_mv00_br(ENEMY_WORK *pEm);

void Em37_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_mv01_br(ENEMY_WORK *pEm);

void Em37_mv02_br(ENEMY_WORK *pEm);

void Em37_mv03_br(ENEMY_WORK *pEm);

void Em37_mv04_br(ENEMY_WORK *pEm);

void Em37_mv05_br(ENEMY_WORK *pEm);

void Em37_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_mv06_br(ENEMY_WORK *pEm);

void Em37_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_mv07_br(ENEMY_WORK *pEm);

void Em37_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_mv08_br(ENEMY_WORK *pEm);

void Em37_mv09_br(ENEMY_WORK *pEm);

void Em37_mv0a_br(ENEMY_WORK *pEm);

void Em37_mv0b_br(ENEMY_WORK *pEm);

void Em37_mv0c_br(ENEMY_WORK *pEm);

void Em37_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em137(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em137(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em37_trans(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em37_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

ulong G5s_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

void G5s_Jh_move(ENEMY_WORK *pEm);

void Goto00_x(ENEMY_WORK *pEm, long Vec_y, long Vec_z, short Add_dir);

extern short Ident_rot[3][3];
ulong Model_copy(ENEMY_WORK *pMoto, ENEMY_WORK *pEm, ulong Mem_top);
ulong PartsWork_set(ENEMY_WORK *pEm, ulong work_top);

void Em37_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv0d_br(void);
void Em37_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv0e_br(void);
void Em37_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_mv0f_br(void);
void Em37_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_pldm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_pldm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em37_ob_at(ENEMY_WORK *pEm);
void Em37_ob_at1(ENEMY_WORK *pEm);
void Em37_hari_quake(ENEMY_WORK *pEm);
#endif
