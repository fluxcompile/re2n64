#ifndef BLOCK29_EM33_H
#define BLOCK29_EM33_H

#define EM33_MV_APPEAR 0
#define EM33_MV_IDLE 1
#define EM33_MV_WALK 2
#define EM33_MV_TURN 3
#define EM33_MV_ATTACK 4
#define EM33_MV_COMBO 5
#define EM33_MV_CRITICAL 6
#define EM33_MV_JUMP 7
#define EM33_MV_STAGGER 8
#define EM33_MV_INTIMIDATE 9

#define EM33_TYPE_IDLE 1
#define EM33_TYPE_SCENE 2

#define EM33_PL_PUSH 0
#define EM33_PL_COMBO 2

#define EM33_MOT_IDLE 0
#define EM33_MOT_WALK 1
#define EM33_MOT_WALK_SLOW 2
#define EM33_MOT_WALK_FAST 3
#define EM33_MOT_STAGGER 4
#define EM33_MOT_MUTATE 5
#define EM33_MOT_ROAR 6
#define EM33_MOT_SWING_R 7
#define EM33_MOT_SWING_L 8
#define EM33_MOT_COMBO 9
#define EM33_MOT_APPEAR_WALK 10
#define EM33_MOT_IMPALE 11
#define EM33_MOT_RECOVER 12
#define EM33_MOT_JUMP 13
#define EM33_MOT_LAND 14
#define EM33_MOT_LAND_CROUCH 15
#define EM33_MOT_JUMP_DOWN 16
#define EM33_MOT_CROUCH 17
#define EM33_MOT_CROUCH_IDLE 18
#define EM33_MOT_LEAP 19
#define EM33_MOT_LEAP_UP 20

#define EM33_PLMOT_IMPALED 6

#define EM33_SE_HURT 2
#define EM33_SE_HIT 3
#define EM33_SE_KILL 4
#define EM33_SE_SPARK 5
#define EM33_SE_JUMP 6
#define EM33_SE_LAND_A 7
#define EM33_SE_LAND_B 8
#define EM33_SE_LAND_C 9
#define EM33_SE_GROWL 10
#define EM33_SE_ROAR 11
#define EM33_SE_CROUCH 12
#define EM33_SE_IMPALE 13

#define EM33_CUE_APPEAR_WALK 1
#define EM33_CUE_APPEAR_STOP 2
#define EM33_CUE_APPEAR_MUTATE 3
#define EM33_CUE_SCE_DROP_IN 1
#define EM33_CUE_SCE_SWING 2
#define EM33_CUE_SCE_JUMP_AWAY 3
#define EM33_SCE_DONE 1

extern short touch_tbl[5][2];

extern void (*Em33_Move_tbl[])(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
extern uchar catch_parts_tbl[4];

extern void (*Mv_atck_tbl[3])();

extern uchar blood_rnd[12];

extern void (*pldamage_tbl[4])();

extern char Em33_me_tate_d;

extern void (*Em33_sce_tbl[5])();

extern void (*Mv_tojo_tbl[4])();

extern void (*Mv_combo_tbl[3])();

extern void (*Mv_critical_tbl[3])();

extern void (*Mv_jump_tbl[3])();

void Em33_Mv_tojo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_tojo10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

ulong Mv_tojo20_0(ENEMY_WORK *pEm, ulong Kan, ulong Seq, short Rate);

void Mv_tojo20_1(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_tojo20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Mv_turn_ck(ENEMY_WORK *pEm);

void Em33_Mv_atck(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

long Arm_spark_ck(ENEMY_WORK *pEm, uchar no);

void Em33_Mv_atck20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Mv_kill_ck(ENEMY_WORK *pEm);

void Em33_Mv_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_combo10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_combo20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_critical(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_critical20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Mv_jump(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_dmg_nml(void);

void Em33_dmg_H2SO4(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_sce40(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamage_Em133(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_pldmg_push(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em33_Dead(void);

void Em33_Mv_core00(ENEMY_WORK *pEm, EM33_FREE *pFp);

void Em33_Mv_core20(ENEMY_WORK *pEm, EM33_FREE *pFp);

long Ck_core_tate(short Add);

long Ck_core_yoko(short Add);

void Em33_Mv_heart(ENEMY_WORK *pEm, EM33_FREE *pFp);

void Set_blood(ENEMY_WORK *pEm, uchar parts, uchar type);

long Combo_atck_ck(ENEMY_WORK *pEm, ulong Type);

ulong Ck_schit(ENEMY_WORK *pEm, ulong no, long r);

void Set_sabun(ENEMY_WORK *pEm, long Parts_no, long Axis, short Rot);

extern uchar dieblood_type_tbl[20];
extern EM20_BLOOD_TBL blood_id_tbl[10];
extern uchar Mof_parts[8];
extern char down_dest_tbl[12];
extern void (*em33_dmg_init[19])();
extern uchar blood_pos_tbl[4];
extern short esc_rot_tbl[12];
extern char jump_dest_tbl[2][121];
extern char Em33_me_yoko_d;
extern void (*Mv_core_tbl[3])();
extern void (*Em33_routine_0[])();
extern char Em33_me_tate;
extern char Em33_me_yoko;
extern short Em33_me_tate_mv;
extern short Em33_me_yoko_mv;
extern short Em33_me_tate_a;
extern short Em33_me_yoko_a;
void Em33_dmg_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Pl_to_dmg(uchar dir);
void Em33_Pl_to_dmg2(ENEMY_WORK *pEm, uchar Type, uchar Dir);
void Em33_Pl_to_die(void);
void Kage_work9_set(ulong *pK, ulong Off, ulong Half, ulong Color, VECTOR *pPos);
void Texture_Move_GT3(MODEL_WORK *pMw, ushort tex_page, ulong mvmu, short clut_plus, uchar *pPoly_no);
void Texture_Move_GT4(MODEL_WORK *pMw, ushort tex_page, ulong mvmu, short clut_plus, uchar *pPoly_no);
void RotMatrix(SVECTOR *r, MATRIX *m);

void Em33_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_tojo00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_tojo30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_taiki(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
long Mv_atck_ck(ENEMY_WORK *pEm);
void Em33_Mv_turn(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_atck00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_atck10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_combo00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_critical00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_critical10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_jump00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_jump10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_jump20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
long jump_ck_main(ENEMY_WORK *pEm, long Type);
void Mv_jump_ck(ENEMY_WORK *pEm);
void Em33_Mv_yoro(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_ikaku(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_dmg_nml10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_dmg_combo(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_dmg_fire(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_dmg_spark(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_magdmg(ENEMY_WORK *pEm);
long Die_move_rot(ENEMY_WORK *pEm, short rot);
void Em33_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_sce00(ENEMY_WORK *pEm);
void Em33_sce10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_sce20(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_sce30(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Pldie_Em133(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_Mv_core(ENEMY_WORK *pEm, EM33_FREE *pFp);
void Em33_Mv_core10(ENEMY_WORK *pEm, EM33_FREE *pFp);
long Arm_touch_ck(ENEMY_WORK *pEm, ulong Type);
long Arm_atck_ck(ENEMY_WORK *pEm, ulong Type);
void Em33_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em33_yure_move(ENEMY_WORK *pEm);

void Em33_dmg_nml00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Texture_Move_uv(PARTS_W *pP, long du, long dv, long Id);

void Em33_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em33_dmg_mag(ENEMY_WORK *pEm);
void Em33_pldmg_combo1(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Set_blood2(ENEMY_WORK *pEm, uchar parts, uchar type, SVECTOR *pSv);

#define EM33_SEQ_NEXT SEQF_CUE(0)
#define EM33_SEQ_TAKEOFF SEQF_CUE(0)
#define EM33_SEQ_STRIKE SEQF_CUE(0)
#define EM33_SEQ_STRIKE_END SEQF_CUE(1)
#define EM33_SEQ_GROW SEQF_CUE(2)
#define EM33_SEQ_RECOVER SEQF_CUE(3)
#define EM33_SEQ_HIT_NO (SEQF_CUE(0) | SEQF_CUE(1) | SEQF_CUE(2))
#define EM33_SEQ_ARM_SCRAPE SEQF_CUE(8)
#define EM33_SEQ_RETARGET SEQF_CUE(1)
#define EM33_SEQ_BLEED SEQF_CUE(4)
#define EM33_SEQ_BLEED_HEAVY SEQF_CUE(5)
#define EM33_SEQ_DARKEN SEQF_CUE(6)
#define EM33_SEQ_DECAPITATE SEQF_CUE(0)
#define EM33_SEQ_HOLD_PART(w) (((w) >> 20) & 0xf)

#endif
