#ifndef BLOCK11_EM20_H
#define BLOCK11_EM20_H

#define EM20_MV_WALK 0
#define EM20_MV_APPROACH 1
#define EM20_MV_RUN 2
#define EM20_MV_ATTACK 3
#define EM20_MV_SLEEP 4
#define EM20_MV_THREATEN 5
#define EM20_MV_BACK_OFF 6
#define EM20_MV_KILL 7
#define EM20_MV_ESCAPE 8
#define EM20_MV_FLOOR_OUT 9
#define EM20_MV_WALK2 10
#define EM20_MV_PL_DIED 11
#define EM20_MV_EAT 12
#define EM20_MV_HOUSE 13
#define EM20_MV_RUSH 14
#define EM20_MV_BODY_ATTACK 15

#define EM20_TYPE_WALK 0
#define EM20_TYPE_APPROACH 1
#define EM20_TYPE_RUN 2
#define EM20_TYPE_SLEEP 3
#define EM20_TYPE_WALK2 4
#define EM20_TYPE_EAT 5
#define EM20_TYPE_RUSH 6
#define EM20_TYPE_HOUSE 7
#define EM20_TYPE_BODY_ATTACK 8
#define EM20_TYPE_OUTSIDE 9

#define EM20_MOT_STAND 0
#define EM20_MOT_WALK 1
#define EM20_MOT_RUN 2
#define EM20_MOT_CROUCH 3
#define EM20_MOT_CROUCH_GROWL 4
#define EM20_MOT_SLEEP 6
#define EM20_MOT_GET_UP 7
#define EM20_MOT_WAKE_UP 8
#define EM20_MOT_BACK_OFF 9
#define EM20_MOT_BARK 11
#define EM20_MOT_RUN_TURN_R 12
#define EM20_MOT_RUN_TURN_L 13
#define EM20_MOT_EAT 14
#define EM20_MOT_KNOCKED_DOWN 17
#define EM20_MOT_KNOCKDOWN_SLIDE 18
#define EM20_MOT_JUMP 20
#define EM20_MOT_JUMP_LAND 21
#define EM20_MOT_BOUNCE_OFF 22
#define EM20_MOT_MAUL 23
#define EM20_MOT_REAR_UP 26

#define EM20_PLMOT_MAULED 0

#define EM20_SE_HURT 1
#define EM20_SE_JUMP 3
#define EM20_SE_GROWL 4
#define EM20_SE_DIE 7
#define EM20_SE_STEP 8
#define EM20_SE_LAND 10
#define EM20_SE_FALL 11

#define EM20_SCE_BOUNCED_OFF 1

extern uchar house_mot_rnd[8];

extern void (*dmg_jump_tbl[5])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern uchar em20_routine_tbl[9];

extern uchar em20_time_tbl01[8];
extern uchar em20_time_tbl02[8];
extern ushort dash_turn_rnd[8];
extern uchar pl_chi_parts[4];
extern uchar bang_parts_no[7];
extern short dir_hosei[8];

extern uchar mot_tbl[4];
extern uchar em20_time_tbl00[8];
extern ushort Em20_life[16];
extern ushort Em20_life_easy[16];
extern long yori_ofs[8];

extern void (*move_sleep_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_jumpin_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_rush_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_atck_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*dmg_nml_tbl[5])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*em20_die_tbl[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_bodyatck_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*em20_dmg_tbl[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_nml_init[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_nml_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*em20_move_tbl[17])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_bang_tbl[2])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_gnml_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_run_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*dmg_combo_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_spark_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em20_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em120(ENEMY_WORK *pEm);

void Em20_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ulong Em20_rndwalk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_run(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Jump_set(ENEMY_WORK *pEm, long spd_x, long spd_y);

long Em20_Mv_jump10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

long Em20_Mv_jump20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_sleep(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_sleep10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_sleep20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_sleep30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_ikaku(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_back(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_critical(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_critical00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_critical10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_floorout(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_walk2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_died(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_eat(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_mv_eat00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_house(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_mv_house00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_mv_house10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_rush(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_rush00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_rush10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_rush20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_bodyatck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_bodyatck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_bodyatck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_bodyatck30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Move_jumpin(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_jumpin00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Mv_jumpin20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_nml30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_combo00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_combo20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_combo30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dmg_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Set_dmghit(ENEMY_WORK *pEm, ulong Type);

void Em20_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_bang(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Set_head_bomb(ENEMY_WORK *pEm);

void Em20_Die_bang10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_gnml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Die_spark00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em20_Blood_move(ENEMY_WORK *pEm);

void Pldie_Em120(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Dog_rot_neck(ENEMY_WORK *pEm);

void Rate_speed_up(ENEMY_WORK *pEm, long g, long limit);

void Rate_speed_down(ENEMY_WORK *pEm, long g, long limit);

ENEMY_WORK *Get_target_pl(ENEMY_WORK *pEm);

long Atck_range_ck(ENEMY_WORK *pEm);

ulong hit_ck_main(ENEMY_WORK *pEm, long pl);

ulong Atck_hit_ck(ENEMY_WORK *pEm);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

void Em20_Pl_to_dmg(ulong pl, uchar dir);

void Em20_Pl_to_die(ulong pl);

void Ck_Floor(ENEMY_WORK *pEm);

void Ck_Died(ENEMY_WORK *pEm);

void Set_run_motion(ENEMY_WORK *pEm, short d_tmp);

extern EM20_BLOOD_TBL blood_id_tbl[13];

void Em20_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Move_yori(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_run00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_run10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_run20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_run30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_atck30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Mv_sleep00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Move_escape(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_nml40(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_combo10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_jump(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Dmg_jump00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em20_Die_bang00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM20_SEQ_STEP SEQF_CUE(2)
#define EM20_SEQ_BLOOD_HEAVY SEQF_CUE(1)
#define EM20_SEQ_BLOOD (SEQF_CUE(0) | EM20_SEQ_BLOOD_HEAVY)

#define EM20_COMBO_STEP 0x3f
#define EM20_COMBO_SLIDE 0x40
#define EM20_COMBO_HIT 0x80

#endif
