#ifndef BLOCK21_EM2A_H
#define BLOCK21_EM2A_H

#define EM2A_MV_WALK 1
#define EM2A_MV_WALK_FAR 2
#define EM2A_MV_PUNCH 3
#define EM2A_MV_SWING_R 4
#define EM2A_MV_SWING_L 5
#define EM2A_MV_SMASH 6
#define EM2A_MV_CHARGE_PUNCH 8
#define EM2A_MV_SCE_117 9
#define EM2A_MV_SCE_30A 10
#define EM2A_MV_SCE_602 11
#define EM2A_MV_SCE_507 12
#define EM2A_MV_SCE_604L 13
#define EM2A_MV_SCE_604C 14
#define EM2A_MV_SCE_20D 15
#define EM2A_MV_KILL 16
#define EM2A_MV_SCE_612 17

#define EM2A_TYPE_SCE_612 7

#define EM2A_PL_HIT_FRONT 0
#define EM2A_PL_HIT_BACK 1
#define EM2A_PL_KILL 2

#define EM2A_ATTR_NO_FOLLOW_UP 0x20
#define EM2A_ATTR_FOLLOW_UP 0x40
#define EM2A_ATTR_NO_SEQ_SOUND 0x80

#define EM2A_MOT_WALK 1
#define EM2A_MOT_PUNCH 2
#define EM2A_MOT_PUNCH_QUICK 3
#define EM2A_MOT_SWING_R 6
#define EM2A_MOT_SWING_L 7
#define EM2A_MOT_WALK_FAST 8
#define EM2A_MOT_STAGGER 9
#define EM2A_MOT_COLLAPSE_FACE_DOWN 10
#define EM2A_MOT_GET_UP_FACE_DOWN 11
#define EM2A_MOT_SMASH 12
#define EM2A_MOT_JUMP 14
#define EM2A_MOT_OVERHEAD_L 15
#define EM2A_MOT_LUNGE 16

#define EM2A_MAIN_MOT_WALK 0

#define EM2A_PLMOT_FALL_FORWARD 0
#define EM2A_PLMOT_PUSH_UP 1
#define EM2A_PLMOT_KNOCK_BACK 2
#define EM2A_PLMOT_RECOVER 3
#define EM2A_PLMOT_KNOCKED_DOWN_FORWARD 4
#define EM2A_PLMOT_HIT_ON_GROUND 5

#define EM2A_SE_HIT 2

#define EM2A_SCE_117_JUMPED_UP 1

#define EM2A_CUE_SCE30A_START_WALK 0x1
#define EM2A_CUE_SCE30A_ROOM_MOT_0 0x2
#define EM2A_CUE_SCE30A_RESUME_WALK 0x4

#define EM2A_CUE_SCE507_SMASH_POSE 0x2
#define EM2A_CUE_SCE507_SMASH 0x4
#define EM2A_CUE_SCE507_RELEASE 0x8

#define EM2A_CUE_SCE604L_DROP_IN 1
#define EM2A_CUE_SCE604L_WALK 2
#define EM2A_CUE_SCE604L_STAGGER 3
#define EM2A_CUE_SCE604L_ROOM_MOT_1 4
#define EM2A_CUE_SCE604L_TURN_WALK_FAST 5
#define EM2A_CUE_SCE604L_ROOM_MOT_2 6
#define EM2A_CUE_SCE604L_ROOM_MOT_3 7
#define EM2A_CUE_SCE604L_TURN_AROUND 8

#define EM2A_CUE_SCE604C_WALK 1
#define EM2A_CUE_SCE604C_PUNCH 2
#define EM2A_CUE_SCE604C_ROOM_MOT_1 3
#define EM2A_CUE_SCE604C_TURN_AROUND 4
#define EM2A_CUE_SCE604C_ROOM_MOT_4 5
#define EM2A_CUE_SCE604C_RESUME_WALK 6

#define EM2A_CUE_SCE20D_LUNGE 1

#define EM2A_CUE_SCE612_STOP 2

extern int Damage_no;

void Ty_Jh_move(ENEMY_WORK *pEm);

long Em2a_Att_ck(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis);

long Att_ck2(ENEMY_WORK *pEm, ulong Parts_no, ushort Start, ushort End, ulong At_dis, ulong At_w);

void Em2a_add_dm(ulong Att);

ulong S_rnd(uchar N, ulong *pBuf, ulong *pBuf2);

long Get_dir_pl(ENEMY_WORK *pEm);

void Pl_dm_set(ENEMY_WORK *pEm, SVECTOR *pSv, ulong Parts_no);

void Dm_eff(ENEMY_WORK *pEm);

void Goto00_r(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir);

extern void (*Em2a_mv_br[18])();

extern void (*Em2a_mv[18])();

extern void (*Em2a_damage[5])();

extern void (*Em2a_die[3])();

extern void (*Em2a_pldm_tbl[4])();

extern ulong Buf0;

extern ulong Buf1;

void Em2a_after(ENEMY_WORK *pEm);

void Em2a_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_taiki_br(void);

void Em2a_taiki(void);

void Em2a_walk_br(void);

void Em2a_walkf_br(void);

void Em2a_att_c_br(void);

void Em2a_att_c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_att2_r_br(void);

void Em2a_att2_r(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_att2_l_br(void);

void Em2a_att_w_br(void);

void Em2a_att_w(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_att_t_br(void);

void Em2a_att_cf_br(void);

void Em2a_att_cf(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_117_br(void);

void Em2a_117(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_30a_br(void);

void Em2a_30a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_602_br(void);

void Em2a_602(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_507_br(void);

void Em2a_604l_br(void);

void Em2a_604l(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_604c_br(void);

void Em2a_20d_br(void);

void Em2a_20d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_cri_br(void);

void Em2a_612_br(void);

void Em2a_612(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_pl_dm_c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_damage_ck(ENEMY_WORK *pEm);

void Em2a_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_dm_f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_dm_no(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em2a_die_ck(ENEMY_WORK *pEm);

void Em2a_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em2a_routine_0[8])();

void Em12a_Pldamage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern JH_HEAD Ty_jh0_head;

extern JH_HEAD Ty_jh1_head;

extern JH_HEAD Ty_jh2_head;

extern JH_HEAD Ty_jh3_head;

extern JH_HEAD Ty_jh4_head;

extern DM_ESP Flame_tbl[7];

extern DM_ESP Blood_tbl[36];

extern DM_ESP2 Spark_tbl[];

extern int Damage_old;

extern DM_ESP2 *pEsp2;

ulong Ty_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

void Pl_dm_set_normal(ENEMY_WORK *pEm);

void Dm_eff_blood(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, ulong Atr);

void Dm_eff_0f(ENEMY_WORK *pEm);

void Dm_eff_disp(ENEMY_WORK *pEm, ulong No, ulong Id, ulong Type, ulong Zoom, DM_ESP *pEsp);

void Dm_eff_flame(ENEMY_WORK *pEm);

void Dm_eff_spark(ENEMY_WORK *pEm);

long Sca_escape(ENEMY_WORK *pEm);

void Em2a_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_walkf(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_att2_l(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_att_t(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_507(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_604c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_cri(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_dm_down(ENEMY_WORK *pEm);
void Em2a_pl_dm(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_pl_dm_b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em2a_Scenario(void);
void Em2a_Dead(void);

#endif
