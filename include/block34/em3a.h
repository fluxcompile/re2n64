#ifndef BLOCK34_EM3A_H
#define BLOCK34_EM3A_H

#define EM3A_MV_WAIT 0
#define EM3A_MV_SELECT 1
#define EM3A_MV_GRAB 3
#define EM3A_MV_TURN 4
#define EM3A_MV_WALK 5
#define EM3A_MV_ESCAPE_TURN 6
#define EM3A_MV_WALL 7
#define EM3A_MV_THREATEN 8
#define EM3A_MV_CRAWL 9
#define EM3A_MV_WALL_SET 10
#define EM3A_MV_SHORT_FLY 11
#define EM3A_MV_STUCK_WALK 12

#define EM3A_MOT_IDLE 0
#define EM3A_MOT_TAKE_OFF 1
#define EM3A_MOT_CRAWL_SLOW 2
#define EM3A_MOT_CRAWL 3
#define EM3A_MOT_FLY 4
#define EM3A_MOT_LAND_ON_WALL 5
#define EM3A_MOT_DIE 7
#define EM3A_MOT_CLING_WALL 8
#define EM3A_MOT_GRAB 9
#define EM3A_MOT_GRAB_HOLD 10

#define EM3A_PLMOT_HUNCH 1
#define EM3A_PLMOT_STRUGGLE 2
#define EM3A_PLMOT_RECOVER 3

#define EM3A_SE_HURT 3
#define EM3A_SE_HIT 4
#define EM3A_SE_WING_FLAP 5
#define EM3A_SE_DIE 6
#define EM3A_SE_LAND 7

extern void (*move_atck_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_wall_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_wallset_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*move_newfly_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*em3a_dmg_tbl[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*dmg_ftl_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*em3a_die_tbl[19])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_nml_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*die_fire_tbl[3])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em3a_routine_0[8])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern short fire_ofs_tbl[18][4];

extern EM20_BLOOD_TBL blood_id_tbl[14];

extern void (*wing_move_tbl[3])(ENEMY_WORK *pEm, EM3A_FREE *pFp);

void Em13a(ENEMY_WORK *pEm);

void Ck_esc_set(ENEMY_WORK *pEm);

void Set_under_smoke(ENEMY_WORK *pEm);

void Em3a_Mv_fly10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Mv_fly30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Move_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Move_wall(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Mv_wall20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Move_wallset(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Mv_wallset00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Move_newfly(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_ftl00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_fire10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_fire30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_nml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_nml20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_fire00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Die_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em3a_kage_move(ENEMY_WORK *pEm);

void Wing_set(ENEMY_WORK *pEm, ulong No, short Rx, short Ry);

void Em3a_Wing(ENEMY_WORK *pEm);

void Em3a_Wing_dmg(ENEMY_WORK *pEm, EM3A_FREE *pFp);

void Em3a_Wing_cont(ENEMY_WORK *pEm, EM3A_FREE *pFp);

void Em3a_Wing_right(ENEMY_WORK *pEm, EM3A_FREE *pFp);

void Wing_fast_main(ENEMY_WORK *pEm, EM3A_FREE *pFp);

void Em3a_Pl_to_dmg(ulong pl, uchar dir);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

void Set_fire(ENEMY_WORK *pEm, ulong Type, ulong Tbl);

void Set_smoke(ENEMY_WORK *pEm, ulong Type, SVECTOR *pBs, SVECTOR *pOf);

void Set_schit(ENEMY_WORK *pEm, ulong Type);

extern void (*Em3a_move_tbl[13])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern void (*move_fly_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern void (*dmg_fire_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern void (*dmg_fire2_tbl[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern char wall_time_tbl[8];
extern uchar dieblood_ofs_tbl[20];
extern uchar dmg_parts_rnd[4];
extern ulong wing_rgb_tbl[3];
extern short fly_spd_tbl[4][4];
extern uchar dieblood_type_tbl[20];
extern short body_rot_tbl[8];
extern uchar atck_rnd00[8];
extern uchar atck_rnd01[8];
extern uchar atck_mset_tbl[4];
void Esc_dmg_ck(ENEMY_WORK *pEm);
void Dmg_ftl00_0(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pldamage_Em13a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
ENEMY_WORK *Get_target_pl(ENEMY_WORK *pEm);
long Touch_ck_main(ENEMY_WORK *pEm, ulong Pl, long Range, short Dir);
long Bodyatck_ck(ENEMY_WORK *pEm);
void Em3a_Pl_to_die(ulong pl);

void Em3a_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_select(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_fly(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_fly00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_fly20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_turn(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_escturn(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_wall00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_wall10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_ikaku(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_walk2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_wallset10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_newfly10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Mv_newfly30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Move_walk3(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_ftl(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_fire00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_fire20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_fire2(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_dmg_fire200(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Die_gnml(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em3a_Die_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM3A_PL_GRABBED 0
#define EM3A_PL_HUNCH 1
#define EM3A_PL_STRUGGLE 2
#define EM3A_PL_RELEASE 3
#define EM3A_PL_RECOVER 4

#define EM3A_SEQ_THRUST SEQF_CUE(0)

#define EM3A_WING_ON 0x1
#define EM3A_WING_ANIM 0x80

#endif
