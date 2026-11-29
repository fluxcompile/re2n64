#ifndef BLOCK22_EM2B_H
#define BLOCK22_EM2B_H

#define EM2B_MV_WALK 1
#define EM2B_MV_SLASH 2
#define EM2B_MV_SWIPE 3
#define EM2B_MV_DASH 4
#define EM2B_MV_IMPALE 5
#define EM2B_MV_TURN_AWAY 6
#define EM2B_MV_KILL 7
#define EM2B_MV_INTRO 8

#define EM2B_PL_DIE 0
#define EM2B_PL_HIT_FRONT 1

#define EM2B_ATTR_DASHING 0x1
#define EM2B_ATTR_SHOT_KILL 0x2
#define EM2B_ATTR_DYING 0x4
#define EM2B_ATTR_PL_KILLED 0x8

#define EM2B_MOT_STAND 0
#define EM2B_MOT_WALK 1
#define EM2B_MOT_SLASH 2
#define EM2B_MOT_LIFT_THROW 3
#define EM2B_MOT_SWIPE 4
#define EM2B_MOT_STAGGER 5
#define EM2B_MOT_DASH 8
#define EM2B_MOT_THRUST 9
#define EM2B_MOT_INTRO 10

#define EM2B_PLMOT_IMPALED 0
#define EM2B_PLMOT_FALL_FORWARD 1
#define EM2B_PLMOT_PUSH_UP 2
#define EM2B_PLMOT_KNOCK_BACK 3
#define EM2B_PLMOT_RECOVER 4
#define EM2B_PLMOT_LIE_FACE_DOWN 5
#define EM2B_PLMOT_KNOCKED_DOWN_FORWARD 6

#define EM2B_SE_HIT 5

#define EM2B_CUE_INTRO_START 1
#define EM2B_CUE_INTRO_RESUME 2
#define EM2B_CUE_INTRO_START_WALK 3

#define EM2B_SCE_DEAD_EVENT_START 1
#define EM2B_CUE_DEAD_FREE_PLAYER 2
#define EM2B_CUE_DEAD_FIRE_LAUNCHER 3
#define EM2B_CUE_DEAD_END_EVENT 4

extern int Damage_no;

ulong Em2b_att_ck2(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis, ulong At_w);

long Get_dir_pl(ENEMY_WORK *pEm);

ulong Em2b_add_dm(ulong Att);

void Breast_move(ENEMY_WORK *pEm);

ulong S_rnd(uchar N, ulong *pBuf, ulong *pBuf2);

void Set_esp_w(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Zoom, ulong Cdir_y, ulong Parts_no, SVECTOR *pSvec);

void Dm_eff_blood(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, ulong Atr);

void Dm_eff_0f(ENEMY_WORK *pEm);

void Pl_dm_set(ENEMY_WORK *pEm);

void Pl_dm_set_push(ENEMY_WORK *pEm, short Old_x, short Old_z, ulong Parts_no);

void Dm_eff_spark(ENEMY_WORK *pEm);

void Add_spdXZ(ENEMY_WORK *pEm, long Dir);

extern void (*Em2b_routine_0[4])();

extern void (*Em2b_mv_br[9])();

extern void (*Em2b_mv[9])();

extern void (*Em2b_damage[3])();

extern void (*Em2b_die[1])();

extern void (*Em2b_pldm_tbl[5])();

extern ulong R_old_x;

extern ulong R_old_z;

extern ulong L_old_x;

extern ulong L_old_z;

extern ulong Tmp_x;

extern ulong Tmp_z;

extern ulong Buf0;

extern ulong Buf1;

extern ulong Buf2;

extern ulong Buf3;

void Em12b(ENEMY_WORK *pEm);

void Em2b_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_taiki_br(void);

void Em2b_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_walk_br(void);

void Em2b_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_att_t_br(void);

void Em2a_att_w_br(void);

void Em2a_att_w(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_dash_br(void);

void Em2b_dash(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_att_t2_br(void);

void Em2a_where_br(void);

void Em2a_where(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_critical_br(void);

void Em2a_opening_br(void);

void Em2a_opening(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_damage_ck(ENEMY_WORK *pEm);

void Em2b_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em12b_Pldm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_pl_die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_pl_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2b_Scenario(void);

extern PARTS_FLY Parts_fly[15];

extern POLY_F3 Tri[2];

extern DM_ESP Blood_tbl[36];

extern DM_ESP2 Spark_tbl[24];

extern DM_ESP Flame_tbl[14];

extern int Damage_old;

extern DM_ESP2 *pEsp2;

void Em2b_parts_fly_init(ENEMY_WORK *pEm);

void Em2b_parts_smoke(ENEMY_WORK *pEm);

void Set_tri(SVECTOR *pP1, SVECTOR *pP2, SVECTOR *pP3);

void Foot_set(ENEMY_WORK *pEm, ulong Foot_no);

void Set_esp_s(ENEMY_WORK *pEm, ulong Id, ulong Type, ulong Zoom, ulong Cdir_y, ulong Parts_no, SVECTOR *pSvec);

void Set_flame(ENEMY_WORK *pEm);

void Em_explosion_set(ENEMY_WORK *pEm, ulong Parts_no);

void Bomb_tbl_set(void);

void Bomb_tbl_reset(void);

void Color_chg(ENEMY_WORK *pEm, ulong Num, ulong r, ulong g, ulong b);

void Pl_launcher_set(ENEMY_WORK *pEm, ulong Dis);

extern ulong Time_80166650;
extern VECTOR Vec;
extern long Rumble_reset_flg;
extern short Bak_pos_x;
extern short Bak_pos_z;
extern short Bak_dir_y;
extern short Bak_cut_no;
extern short Em2b_life;
extern short Em2b_life_easy;

void Em2b_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_att_t(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_att_t2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_critical(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2b_dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2b_pl_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#endif
