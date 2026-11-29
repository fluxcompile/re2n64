#ifndef BLOCK10_EM10_H
#define BLOCK10_EM10_H

#define EM10_MV_IDLE 0
#define EM10_MV_WALK 1
#define EM10_MV_CHASE 2
#define EM10_MV_GRAB 3
#define EM10_MV_DOWN 5
#define EM10_MV_KILL 6
#define EM10_MV_LIE 7
#define EM10_MV_EAT 8
#define EM10_MV_PUSHED 9
#define EM10_MV_ROOM_LOOP 10
#define EM10_MV_DIVE 11
#define EM10_MV_LUNGE 12
#define EM10_MV_VOMIT 14
#define EM10_MV_ROOM_EVENT 15

#define EM10_CRAWL_MOVE 0
#define EM10_CRAWL_GRAB 1
#define EM10_CRAWL_WAIT 2

#define EM10_TYPE_CRAWL 1
#define EM10_TYPE_LIE_FACE_UP 2
#define EM10_TYPE_CRAWL_MOVING 3
#define EM10_TYPE_LIE_FACE_DOWN 4
#define EM10_TYPE_CORPSE_FACE_UP 5
#define EM10_TYPE_WALK 6
#define EM10_TYPE_CORPSE_FACE_DOWN 7
#define EM10_TYPE_EAT 8
#define EM10_TYPE_ROOM_EVENT 10
#define EM10_TYPE_EASY_DOWN 0x40
#define EM10_TYPE_BURNING 0x80

#define EM10_PL_CRAWL_GRAB 2

#define EM10_ETC_CUT_IN_HALF 0x1
#define EM10_ETC_DOWN 0x2
#define EM10_ETC_FACE_UP 0x4
#define EM10_ETC_PUSHED 0x8
#define EM10_ETC_GET_UP 0x10
#define EM10_ETC_NO_ARM_RIGHT 0x20
#define EM10_ETC_NO_ARM_LEFT 0x40
#define EM10_ETC_HEAD_OFF 0x80
#define EM10_ETC_HEAD_ROLL 0x100
#define EM10_ETC_LYING 0x200
#define EM10_ETC_ROAM 0x400
#define EM10_ETC_LIFE_DRAIN 0x800
#define EM10_ETC_ACID 0x1000
#define EM10_ETC_DRAIN_DEATH 0x2000
#define EM10_ETC_COUNTED 0x4000
#define EM10_ETC_FAST 0x8000

#define EM10_MOT_STAND 0
#define EM10_MOT_FALL_FORWARD 1
#define EM10_MOT_FALL_BACK 2
#define EM10_MOT_STAGGER_FORWARD 3
#define EM10_MOT_STAGGER_BACK 4
#define EM10_MOT_CRAWL 5
#define EM10_MOT_CRAWL_HIT 6
#define EM10_MOT_CRAWL_DIE 7
#define EM10_MOT_GET_UP_FACE_DOWN 8
#define EM10_MOT_GET_UP_FACE_UP 9
#define EM10_MOT_DIVE 10
#define EM10_MOT_GRAB 11
#define EM10_MOT_GRAB_BITE 12
#define EM10_MOT_KNOCKED_BACK 13
#define EM10_MOT_CRAWL_GRAB 14
#define EM10_MOT_VOMIT 17
#define EM10_MOT_EAT_A 18
#define EM10_MOT_EAT_B 19
#define EM10_MOT_EAT_C 20
#define EM10_MOT_EAT_GET_UP 21
#define EM10_MOT_LIE_FACE_UP 22
#define EM10_MOT_LIE_FACE_DOWN 23
#define EM10_MOT_KNEEL_TO_EAT 24
#define EM10_MOT_REACH 25
#define EM10_MOT_LUNGE 27
#define EM10_MOT_FLINCH_A 28
#define EM10_MOT_FLINCH_B 29
#define EM10_MOT_FLINCH_C 30

#define EM10_MAIN_MOT_WALK_A 0
#define EM10_MAIN_MOT_WALK_B 2

#define EM10_PLMOT_GRABBED_FRONT 0
#define EM10_PLMOT_GRABBED_BACK 3
#define EM10_PLMOT_CRAWL_GRABBED_FRONT 6
#define EM10_PLMOT_CRAWL_GRAB_RECOVER 9
#define EM10_PLMOT_CRAWL_GRABBED_BACK 10
#define EM10_PLMOT_DIE_FACE_UP 13
#define EM10_PLMOT_DIE_FACE_DOWN 15

#define EM10_SE_SPLAT 2
#define EM10_SE_BITE 3
#define EM10_SE_THUD 4
#define EM10_SE_VOMIT 5
#define EM10_SE_HEAD_THUD 7
#define EM10_SE_HEAD_KICK 8
#define EM10_SE_TEAR 9
#define EM10_SE_VOICE_A 10
#define EM10_SE_VOICE_B 11
#define EM10_SE_VOICE_C 12
#define EM10_SE_VOICE_D 13

#define EM10_CUE_ROOM_LOOP_ALT 0x4000
#define EM10_CUE_ROOM_LOOP 0x8000
#define EM10_SCE_IN_ROOM_LOOP 0x4000
#define EM10_CUE_PLAY_EVENT 0x1

extern void (*Em10_Move_type[14])();

extern void (*Em10_mv_br_type00[16])();

extern void (*Em10_mv_type00[16])();

extern void (*Em10_mv_br_type01[3])();

extern void (*Em10_mv_type01[3])();

void Em10_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv00_br(ENEMY_WORK *pEm);

void Em10_mv03_br(ENEMY_WORK *pEm);

void Em10_mv05_br(ENEMY_WORK *pEm);

void Em10_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv06_br(ENEMY_WORK *pEm);

void Em10_mv07_br(ENEMY_WORK *pEm);

void Em10_mv07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv08_br(ENEMY_WORK *pEm);

void Em10_mv08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv09_br(ENEMY_WORK *pEm);

void Em10_mv09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv0a_br(ENEMY_WORK *pEm);

void Em10_mv0b_br(ENEMY_WORK *pEm);

void Em10_mv0c_br(ENEMY_WORK *pEm);

void Em10_mv0d_br(ENEMY_WORK *pEm);

void Em10_mv0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_mv0f_br(ENEMY_WORK *pEm);

void Em10_mv10_br(ENEMY_WORK *pEm);

void Em10_mv11_br(ENEMY_WORK *pEm);

void Em10_mv11(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_Firedm(ENEMY_WORK *pEm);

void Em10_Ryudm(ENEMY_WORK *pEm);

void Em10_Spdm(ENEMY_WORK *pEm);

void Em10_dm06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em10_sce[5])();

extern void (*Pldamage_Em10_tbl[4])();

extern void (*Pldie_Em10_tbl[2])();

void Em10_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldamege_Em110(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Pldie_Em110(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_pldm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_water(ENEMY_WORK *pEm);

extern void (*Em10_routine_0[9])();

extern ushort Em10_life[16];

extern ushort Em10_life_easy[16];

extern ushort Em10_walk_rnd[32];

extern void (*Em10_dm[18][9])();

extern void (*Em10_haidm[18])();

extern uchar Em10_dm00_usonum[17];

void Em10_dm01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

extern void (*Em10_die[18][9])();

extern void (*Em10_haidie[18])();

extern uchar Em10_pldm00_hajiki[4];

extern uchar Em10_hajiki_no;

void Em10_die05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_dm07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_Tudm(ENEMY_WORK *pEm);

void Em10_Kahannsin_walk(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Em10_Kubigoro(ENEMY_WORK *pEm);

void Em10_ude_down(ENEMY_WORK *pEm);

/* plays the motion's sound (bit 27 set, number in the top 4 bits) */
void Em10_seq_sound(ENEMY_WORK *pEm);

/* block 0 */
void Joint_seq_step(ENEMY_WORK *pEm, ulong *pSeq);

/* block 0 */
void MulMatrix(void *m0, MATRIX *m1);

extern ulong D_8016E864[3];
extern const char Str_TM_RT_8016DCE0[];
extern short Ident_rot[3][3];
void Spl_Scenario();
void Texture_Move(ulong *pAttr, ulong Tpage, ulong Mode, ulong Clut);
void Tex_tbl_set(ENEMY_WORK *pEm, PARTS_W *pP, long n);
void PartsWork_relink(ENEMY_WORK *pEm, ulong *pKan);

void Em110(ENEMY_WORK *pEm);
void Em10_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv01_br(ENEMY_WORK *pEm);
void Em10_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv02_br(ENEMY_WORK *pEm);
void Em10_mv02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv04_br(ENEMY_WORK *pEm);
void Em10_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv0e_br(ENEMY_WORK *pEm);
void Em10_mv0e(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv0f(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_mv10(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_Damage(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_dm08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_Die(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_die00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_die01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_die02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_die03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_die04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_sce01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_sce02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_sce03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_sce04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_Dead(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_pldm00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_pldm02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);
void Em10_pldie00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

#define EM10_SEQ_EAT_BLOOD SEQF_CUE(0)
#define EM10_SEQ_SCRIPT_CUE SEQF_CUE(0)

#endif
