#ifndef COMMON_TYPES_H
#define COMMON_TYPES_H

#define EM10_FP(pEm) ((EM10_FREE *)(pEm)->Free)
#define EM20_FP(pEm) ((EM20_FREE *)(pEm)->Free)
#define EM21_FP(pEm) ((EM21_FREE *)(pEm)->Free)
#define EM22_FP(pEm) ((EM22_FREE *)(pEm)->Free)
#define EM23_FP(pEm) ((EM23_FREE *)(pEm)->Free)
#define EM25_FP(pEm) ((EM25_FREE *)(pEm)->Free)
#define EM26_FP(pEm) ((EM26_FREE *)(pEm)->Free)
#define EM27_FP(pEm) ((EM27_FREE *)(pEm)->Free)
#define EM28_FP(pEm) ((EM28_FREE *)(pEm)->Free)
#define EM29_FP(pEm) ((EM29_FREE *)(pEm)->Free)
#define EM2A_FP(pEm) ((EM2A_FREE *)(pEm)->Free)
#define EM2B_FP(pEm) ((EM2B_FREE *)(pEm)->Free)
#define EM2D_FP(pEm) ((EM2d_FREE *)(pEm)->Free)
#define EM2E_FP(pEm) ((EM2E_FREE *)(pEm)->Free)
#define EM2F_FP(pEm) ((EM2F_FREE *)(pEm)->Free)
#define EM30_FP(pEm) ((EM30_FREE *)(pEm)->Free)
#define EM31_FP(pEm) ((EM31_FREE *)(pEm)->Free)
#define EM33_FP(pEm) ((EM33_FREE *)(pEm)->Free)
#define EM34_FP(pEm) ((EM34_FREE *)(pEm)->Free)
#define EM36_FP(pEm) ((EM36_FREE *)(pEm)->Free)
#define EM37_FP(pEm) ((EM37_FREE *)(pEm)->Free)
#define EM3A_FP(pEm) ((EM3A_FREE *)(pEm)->Free)
#define EM3B_FP(pEm) ((EM3B_FREE *)(pEm)->Free)

#define SPL_FP(pEm) ((SPL_FREE *)(pEm)->Free)
#define BOMB_FP(pP) ((PARTS_BOMB_FREE_WORK *)(pP)->Free)
#define BOW_FP(pP) ((PARTS_BOW_FREE_WORK *)(pP)->Free)
#define NECK_FP(pP) ((PARTS_NECK_FREE_WORK *)(pP)->Free)
#define RYU_FP(pP) ((PARTS_RYU_FREE_WORK *)(pP)->Free)
#define COLOR_CH_FP(pP) ((PARTS_COLOR_CH_FREE_WORK *)(pP)->Free)
#define KAMI_FP(pP) ((PARTS_KAMI_FREE_WORK *)(pP)->Free)
#define EM28_PFP(pP) ((EM28_P_FREE *)(pP)->Free)

#define ROUTINE(routine_0, routine_1, routine_2, routine_3) \
  ((ulong)(routine_0) << 24 | (routine_1) << 16 | (routine_2) << 8 | (routine_3))
#define SET_ROUTINE(p, routine_0, routine_1, routine_2, routine_3) \
  (*(ulong *)&(p)->Routine_0 = ROUTINE(routine_0, routine_1, routine_2, routine_3))
#define SET_ROUTINE_2_3(p, routine_2, routine_3) (*(ushort *)&(p)->Routine_2 = (routine_2) << 8 | (routine_3))
#define ROUTINE_0_1(routine_0, routine_1) ((routine_0) << 8 | (routine_1))
#define SET_MOTION(p, move_no, move_cnt, hokan_flg, mplay_flg) \
  (*(ulong *)&(p)->Move_no = (ulong)(move_no) << 24 | (move_cnt) << 16 | (hokan_flg) << 8 | (mplay_flg))
#define RGBC(r, g, b, code) ((ulong)(r) << 24 | (g) << 16 | (b) << 8 | (code))
#define SET_RGBC(p, r, g, b, code) (*(ulong *)&(p)->r0 = RGBC(r, g, b, code))
#define KUCHI_SA(pP, n) (*(short *)&((ulong *)(pP)->pSa_dat_head)[n])
#define AW_DAMAGE(near, mid, far) ((near) | (mid) << 10 | (far) << 20)
#define AW_SUB(zone_near, zone_mid, zone_far, cnt_near, cnt_mid, cnt_far) \
  ((zone_near) | (zone_mid) << 3 | (zone_far) << 6 | (cnt_near) << 9 | (cnt_mid) << 16 | (cnt_far) << 23)

#define OPT_BLOOD_MASK 0x3
#define OPT_VIOLENCE_SHIFT 2
#define OPT_VIOLENCE_MASK 0xc
#define OPT_VIOLENCE_HIGH 0x8
#define OPT_RANDOM_SHIFT 4
#define OPT_RANDOM_MASK 0xf0

#define SYS_TOFU 0x1
#define SYS_OPENING_MOVIE 0x2
#define SYS_TIME_UP 0x4
#define SYS_SURVIVOR 0x8
#define SYS_EASY 0x20
#define SYS_US 0x40
#define SYS_EM_KILL 0x100
#define SYS_MOVIE 0x200
#define SYS_CARD_LOAD 0x400
#define SYS_RESET 0x1000
#define SYS_DEMO 0x2000
#define SYS_ROOM_CHG 0x4000
#define SYS_MOVIE_LOAD 0x8000
#define SYS_DOOR_FADE 0x10000
#define SYS_NEW_GAME 0x20000
#define SYS_SAVE 0x40000
#define SYS_DIE_SPR 0x100000
#define SYS_ENDING 0x200000
#define SYS_DOOR 0x2000000
#define SYS_PL_DEAD 0x4000000
#define SYS_CONFIG 0x8000000
#define SYS_BG_SKIP 0x20000000
#define SYS_GAME 0x40000000
#define SYS_PAD_REPEAT 0x80000000

#define STAT_QUAKE2 0x00000004
#define STAT_QUAKE1 0x00000008
#define STAT_EVENT 0x00000010
#define STAT_XA_PLAY 0x00000020
#define STAT_STATUS_LOCK 0x00000040
#define STAT_PL_BUSY 0x00000080
#define STAT_CUT_LOCK 0x00000100
#define STAT_PC_FINGERPRINT 0x00000200
#define STAT_PUSHING 0x00002000
#define STAT_STATUS_SCREEN 0x00008000
#define STAT_MIRROR 0x00010000
#define STAT_PL_SHOT 0x00040000
#define STAT_BOW_GAS 0x00080000
#define STAT_CUT_CHANGED 0x00100000
#define STAT_ACTION_TRG 0x00200000
#define STAT_MUGEN_USED 0x00800000
#define STAT_TIMER_OFF 0x01000000
#define STAT_SURVIVOR 0x02000000
#define STAT_ROOKIE 0x04000000
#define STAT_TIMER 0x08000000
#define STAT_SUB_PLAYER 0x10000000
#define STAT_SCENARIO_B 0x40000000
#define STAT_CLAIRE 0x80000000

#define STOP_PAD 0x01000000
#define STOP_SCE 0x02000000
#define STOP_OM 0x08000000
#define STOP_ESP 0x10000000
#define STOP_ENEMY 0x20000000
#define STOP_PARTNER 0x40000000
#define STOP_PLAYER 0x80000000
#define STOP_ALL 0xff000000

#define BE_ACTIVE 0x1
#define BE_NO_OBA 0x2
#define BE_NO_PUSH 0x4
#define BE_NO_SCA 0x8
#define BE_NO_OMA 0x40
#define BE_NO_SHADOW 0x400
#define BE_SCALE 0x800
#define BE_GRAB 0x1000
#define BE_SE_ALT 0x2000
#define BE_SCA_PUSHED 0x4000
#define BE_NO_BLOOD 0x10000
#define BE_NO_DRAW 0x80000
#define BE_OBA_SOFT 0x100000
#define BE_SUPER_POS 0x1000000
#define BE_SUPER 0x2000000
#define BE_JTG_LOW 0x4000000
#define BE_JTG_MID 0x8000000
#define BE_JTG_HIGH 0x10000000

#define BE_BLOOD_MASK 0xc00000
#define BE_BLOOD(n) ((n) << 22)
#define BE_JTG_MASK 0x1c000000

#define BE_ALWAYS_DRAW 0x10
#define BE_PUSHABLE 0x80
#define BE_CLIMBABLE 0x100
#define BE_OM_GROUP 0x200000
#define BE_OM_NO_SET 0x80000000

#define KAGE_ON 0x1
#define KAGE_DISP 0x4
#define KAGE_HIDE 0x8

#define PL_AIM_DOWN 0x20000000
#define PL_AIM_LEVEL 0x40000000
#define PL_AIM_UP 0x80000000

#define PL_LEON 0
#define PL_CLAIRE 1
#define PL_LEON_SIDEPACK 2
#define PL_CLAIRE_SIDEPACK 3
#define PL_LEON_TREATED 4
#define PL_CLAIRE2 5
#define PL_LEON_TREATED_SIDEPACK 6
#define PL_CLAIRE2_SIDEPACK 7
#define PL_LEON_COSTUME1 8
#define PL_CLAIRE_COSTUME 9
#define PL_LEON_COSTUME2 10
#define PL_HUNK 12
#define PL_TOFU 13
#define PL_ADA 14
#define PL_SHERRY 15

#define EM_ZOMBIE 0x10
#define EM_ZOMBIE_BRAD 0x11
#define EM_ZOMBIE_MALE2 0x12
#define EM_ZOMBIE_FEMALE 0x13
#define EM_ZOMBIE_RESEARCHER 0x15
#define EM_ZOMBIE_RESEARCHER2 0x16
#define EM_ZOMBIE_NAKED 0x17
#define EM_ZOMBIE_MALE3 0x18
#define EM_ZOMBIE_COP 0x1e
#define EM_ZOMBIE_MALE 0x1f
#define EM_DOG 0x20
#define EM_CROW 0x21
#define EM_LICKER 0x22
#define EM_ALLIGATOR 0x23
#define EM_LICKER2 0x24
#define EM_SPIDER 0x25
#define EM_SPIDER_CHILD 0x26
#define EM_G_YOUNG 0x27
#define EM_G_ADULT 0x28
#define EM_COCKROACH 0x29
#define EM_TYRANT 0x2a
#define EM_SUPER_TYRANT 0x2b
#define EM_BURNING_BODY 0x2c
#define EM_ZOMBIE_HANDS 0x2d
#define EM_IVY 0x2e
#define EM_IVY_ARM 0x2f
#define EM_G1 0x30
#define EM_G2 0x31
#define EM_G3 0x33
#define EM_G4 0x34
#define EM_G5 0x36
#define EM_G5_CHILD 0x37
#define EM_IVY2 0x39
#define EM_MOTH 0x3a
#define EM_MOTH_LARVA 0x3b
#define EM_FUSE_MACHINE 0x3e
#define EM_BREAKER 0x3f
#define SPL_IRONS 0x40
#define SPL_ADA 0x41
#define SPL_IRONS2 0x42
#define SPL_ADA2 0x43
#define SPL_BEN 0x44
#define SPL_SHERRY 0x45
#define SPL_BEN2 0x46
#define SPL_ANNETTE 0x47
#define SPL_KENDO 0x48
#define SPL_ANNETTE2 0x49
#define SPL_MARVIN 0x4a
#define SPL_MAYOR_DAUGHTER 0x4b
#define SPL_SHERRY2 0x4f
#define SPL_LEON 0x50
#define SPL_CLAIRE 0x51
#define SPL_LEON_TREATED 0x54
#define SPL_CLAIRE2 0x55
#define SPL_LEON_COSTUME1 0x58
#define SPL_CLAIRE_COSTUME 0x59
#define SPL_LEON_COSTUME2 0x5a

#define RT_INIT 0
#define RT_MOVE 1
#define RT_DAMAGE 2
#define RT_DIE 3
#define RT_SCE 4
#define RT_EM_DAMAGE 5
#define RT_EM_DIE 6
#define RT_DEAD 7
#define RT_SPECIAL 8

#define DAMAGE_TIMER_MASK 0x7f
#define DAMAGE_LOCK 0x80

#define NECK_OFF 0x1
#define NECK_NO_YAW 0x2
#define NECK_LOOK_POINT 0x4
#define NECK_SET_DIR 0x8
#define NECK_NO_PITCH 0x10
#define NECK_NOD 0x20
#define NECK_SHAKE 0x40
#define NECK_SCE 0x80
#define NECK_FORWARD (NECK_NO_YAW | NECK_NO_PITCH)

#define ROOM_PL_SHOT 0x1
#define ROOM_PL_WALK 0x2
#define ROOM_PL_RUN 0x4
#define ROOM_PL_AIM 0x8
#define ROOM_PL_AIM_GUN 0x10

#define PL_TYPE_WEAPON_MASK 0xfff

#define PL_DM_FLINCH 0
#define PL_DM_FROM_BEHIND 1
#define PL_DM_STAGGER 2
#define PL_DM_KNOCKDOWN 4

#define JOINT_REVERSE 0x10000
#define JOINT_BLEND(frames) (0x1000 / (frames))

#define KAN_DATA(k) ((k) + *(ushort *)(k))
#define KAN_POSE_SIZE(k) (((ushort *)(k))[2])
#define KAN_POSE_WORDS(k) (*(ulong *)((k) + 4) >> 18)
#define KAN_JOINTS(k) (*(ushort *)((k) + 6))
#define SEQ_OFS(e) ((e) >> 16)
#define SEQ_FRAMES(e) ((e) & 0xffff)
#define SEQ_OFS_AT(s, no) (((ushort *)((s) + ((no) << 2)))[0])
#define SEQ_FRAMES_AT(s, no) (*(ushort *)((s) + (no) * 4 + 2))
#define SEQ_POSE(w) ((w) & 0xfff)
#define SEQF_OTHER_FOOT 0x2000
#define SEQF_STEP 0x4000
#define SEQF_CUE(n) (0x10000 << (n))
#define SEQF_W_SE_NO 0xf0000
#define SEQF_W_SE 0x100000
#define SEQF_W_MAG_OUT 0x200000
#define SEQF_W_MAG_IN 0x400000
#define SEQF_EM_SE 0x8000000
#define SEQF_EM_SE_FIELD 0xf8000000
#define SEQF_EM_SE_NO(w) ((w) >> 28)
#define SEQF_EM_SE_ID(n) (SEQF_EM_SE | (n) << 28)

#define PL_MOT_BACK_WALK 0
#define PL_MOT_BACK_AWAY 1
#define PL_MOT_DIE_FACE_DOWN 2
#define PL_MOT_STAGGER_BACK 3
#define PL_MOT_STAGGER_FORWARD 4
#define PL_MOT_FLINCH 5
#define PL_MOT_CROUCH 6
#define PL_MOT_PUSH_START 7
#define PL_MOT_PUSH 8
#define PL_MOT_BACK_WALK_HURT 9

#define PL_W_MOT_WALK 0
#define PL_W_MOT_RUN 1
#define PL_W_MOT_IDLE 2
#define PL_W_MOT_WALK_CAUTION 3
#define PL_W_MOT_RUN_CAUTION 4
#define PL_W_MOT_IDLE_CAUTION 5
#define PL_W_MOT_WALK_DANGER 6
#define PL_W_MOT_RUN_DANGER 7
#define PL_W_MOT_IDLE_DANGER 8
#define PL_W_MOT_AIM 9
#define PL_W_MOT_FIRE 10

#define PL_GUN_MOT_AIM_HOLD 11
#define PL_GUN_MOT_FIRE_UP 12
#define PL_GUN_MOT_AIM_UP_HOLD 13
#define PL_GUN_MOT_FIRE_DOWN 14
#define PL_GUN_MOT_AIM_DOWN_HOLD 15
#define PL_GUN_MOT_RELOAD 16

#define PL_AUTO_MOT_FIRE_END 11
#define PL_AUTO_MOT_AIM_HOLD 12
#define PL_AUTO_MOT_FIRE_UP 13
#define PL_AUTO_MOT_FIRE_UP_END 14
#define PL_AUTO_MOT_AIM_UP_HOLD 15
#define PL_AUTO_MOT_FIRE_DOWN 16
#define PL_AUTO_MOT_FIRE_DOWN_END 17
#define PL_AUTO_MOT_AIM_DOWN_HOLD 18
#define PL_AUTO_MOT_RELOAD 19

#define PL_KNIFE_MOT_RECOIL 16
#define PL_SPARK_MOT_FIRE_HIT 11
#define PL_GATLING_MOT_FIRE 11
#define PL_GATLING_MOT_SPIN_DOWN 13

#define TYPE_PARTNER 0x400
#define TYPE_DIRECT 0x1000
#define TYPE_NO_TARGET 0x2000
#define TYPE_SCE 0x4000
#define TYPE_NO_MOVE 0x8000

#define ACT_MAG_LOADED 0x1
#define ACT_DAMAGE_SKIP 0x2
#define ACT_SEE_PL 0x800
#define ACT_LAST_HIT 0x1000
#define ACT_AIM_DOWN 0x2000
#define ACT_AIM_LEVEL 0x4000
#define ACT_AIM_UP 0x8000
#define ACT_AIM_MASK 0xe000

#define PARTS_ON 0x1
#define PARTS_BOMB 0x8
#define PARTS_RYU 0x10
#define PARTS_FALL 0x20
#define PARTS_DETACH 0x40
#define PARTS_COLOR_CH 0x80
#define PARTS_NOROT 0x200
#define PARTS_SCALE 0x400
#define PARTS_OYA_SCALE 0x800
#define PARTS_NO_CULL 0x1000
#define PARTS_WSCALE 0x2000
#define PARTS_HIDE 0x4000
#define PARTS_CULL 0x8000

#define PARTS_BURST 0x4a
#define PARTS_FLY_OFF 0x1062

#define ESPF_ON 0x8000
#define ESPF_NEW 0x4000
#define ESPF_DISP 0x2000
#define ESPF_SEMI 0x1000
#define ESPF_FOLLOW 0x800
#define ESPF_LOCAL 0x400
#define ESPF_3D 0x200
#define ESPF_IMPACT 0x80
#define ESPF_MOVE 0x2
#define ESPF_ANIM 0x1
#define ESP_TP(clut, var) ((clut) << 3 | (var))
#define ESP_BIT(id, tp, mag) ((id) << 24 | (tp) << 16 | (mag))

#define ESP_BLOOD 0
#define ESP_MUZZLE 1
#define ESP_SHELL 2
#define ESP_SMOKE 3
#define ESP_EXPLOSION 4
#define ESP_FIRE 5
#define ESP_SPARK 6
#define ESP_FLARE 7
#define ESP_GORE 8
#define ESP_FLESH 9
#define ESP_POISON2 10
#define ESP_FEATHER 12
#define ESP_BUBBLE 15
#define ESP_GLASS 20
#define ESP_SPLASH 26
#define ESP_SPLASH2 28
#define ESP_POISON 29
#define ESP_G_BLOOD 31
#define ESP_BLOOD2 38
#define ESP_SHELL2 39
#define ESP_POISON3 43

#define SE_BIT(bank, no, flg) ((bank) << 24 | (no) << 16 | (flg))
#define SE_DOOR 0
#define SE_ARMS 1
#define SE_ROOM 2
#define SE_ENEM 3
#define SE_CORE 4
#define SE_3D 0x1

#define AT_NEAR 0x1
#define AT_MID 0x2
#define AT_FAR 0x4

#define DMGF_FROM_BEHIND 0x20
#define DMGF_FROM_RIGHT 0x40
#define DMGF_FROM_LEFT 0x80

#define DMG_ZONE_LOW 0
#define DMG_ZONE_MID 1
#define DMG_ZONE_HIGH 2
#define DMG_RANGE_NEAR 0
#define DMG_RANGE_MID 1
#define DMG_RANGE_FAR 2
#define DMG_ZONE(no) ((no) % 3)
#define DMG_RANGE(no) ((no) / 3)
#define DMG_IS_NEAR(no) ((no) < 3)

#define LIFE_DOWN_CAN_KILL 0
#define LIFE_DOWN_NO_KILL 1
#define LIFE_DOWN_STAGGER 2
#define LIFE_LAST_HIT 1
#define LIFE_DEAD 2
#define DMG_HANDLED 0xff

#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define PAD_PSX_START 0x800
#define PAD_C_UP 0x100
#define PAD_B_CANCEL 0x10
#define PAD_START 0x20
#define PAD_A_Z 0x40
#define PAD_B_RUN 0x80
#define PAD_C_DOWN 0x4
#define PAD_R 0x8
#define PAD_L 0x1
#define PAD_C_LEFT 0x2
#define PAD_DIRS (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)
#define PAD_BUTTONS (PAD_PSX_START | PAD_C_UP | PAD_B_CANCEL | PAD_START | PAD_A_Z | \
                     PAD_B_RUN | PAD_L | PAD_C_LEFT | PAD_C_DOWN | PAD_R)

#define KEY_FORWARD 0x1
#define KEY_TURN_RIGHT 0x2
#define KEY_BACK 0x4
#define KEY_TURN_LEFT 0x8
#define KEY_AIM_UP 0x10
#define KEY_AIM_DOWN 0x20
#define KEY_FIRE 0x40
#define KEY_ACTION 0x80
#define KEY_AIM 0x100
#define KEY_RUN 0x200
#define KEY_MENU_LEFT 0x400
#define KEY_MENU_RIGHT 0x800
#define KEY_CONFIRM 0x1000
#define KEY_CANCEL 0x2000
#define KEY_STATUS 0x4000
#define KEY_MASH (KEY_FORWARD | KEY_TURN_RIGHT | KEY_BACK | KEY_TURN_LEFT | KEY_FIRE | KEY_AIM | KEY_RUN)

#define MDRAWF_MIRROR 0x1
#define MDRAWF_TEX_WRAP 0x2
#define MDRAWF_NO_LIGHT 0x4
#define MDRAWF_POINT_FILTER 0x8
#define MDRAWF_POLY_RGBA 0x10

#define SCEF_PIN_FOOT0 0x1
#define SCEF_PIN_FOOT1 0x2
#define SCEF_LOOP 0x4
#define SCEF_DOUBLE_SPEED 0x8
#define SCEF_HALF_SPEED 0x10
#define SCEF_ODD_FRAME 0x20
#define SCEF_NO_BLEND 0x40
#define SCEF_REVERSE 0x80
#define SCEF_START_IN_PLACE 0x100

#define SPL_SCE_WALK_TO 4
#define SPL_SCE_RUN_TO 5
#define SPL_SCE_IDLE 6
#define SPL_SCE_BACK_WALK 7
#define SPL_SCE_BACK_AWAY 8
#define SPL_SCE_TURN_TO 9
#define SPL_SCE_STAIRS_WALK_TO 18
#define SPL_SCE_NOP 20
#define SPL_SCE_TURN_DIR 21
#define SPL_SCE_WALK_UPDOWN 22
#define SPL_SCE_WALK_JUMP_DOWN 23
#define SPL_SCE_RUN_UPDOWN 24
#define SPL_SCE_RUN_JUMP_DOWN 25
#define SPL_SCE_STAIRS 26

#define MOVEF_ST_POS_MASK 0x3
#define MOVEF_UNSTICK 0x1000
#define MOVEF_SEPARATED 0x2000
#define MOVEF_KEEP_FIRING 0x4000
#define MOVEF_TYPE_CHANGED 0x8000

#define GMOVEF_MOVED 0x1

#define MESSF_SEL_MASK 0xf
#define MESSF_SEL_NO 0x1
#define MESSF_TEXT_STARTED 0x40
#define MESSF_ACTIVE 0x80

#define COM_HELI_FIRE_OUT 0
#define COM_HALL_ENTERED 6
#define COM_LEON_CLAIRE_MET 15
#define COM_GUNSHOP_VISITED 26
#define COM_GUNSHOP_BREAKIN 27
#define COM_LEON_WOUNDED 62
#define COM_HALL_DOORS_RELEASED 70
#define COM_FINGERPRINT_REG 91
#define COM_LAB_SHUTTER_OPEN 95
#define COM_UP_KEY_USED 98
#define COM_TURNTABLE_ON 99
#define COM_MAIN_FUSE_SET 106
#define COM_WATERFALL_STOPPED 118
#define COM_MAIN_FUSE_MADE 119
#define COM_CUSTOM_HANDGUN_MODE 126
#define COM_ITEM_BACKUP 127
#define COM_TRAIN_STARTED 137
#define COM_ANTI_BOW_GAS 164
#define COM_TURNTABLE_DOWN 190
#define COM_MOVIE_FADE_IN 195
#define COM_SHERRY_PENDANT 255

#define SCN_ADA_PENDANT 80
#define SCN_LEON_LIGHTER 162

#define LD_TASK_TITLE 1
#define LD_TASK_MEM_CARD 2
#define LD_TASK_DIE_DEMO 3
#define LD_TASK_CONFIG 4
#define LD_TASK_MOVIE 5
#define LD_TASK_ENDING 6
#define LD_TASK_GAME 7
#define LD_TASK_STATUS 8

#define SCENARIO_LEON_A 0
#define SCENARIO_LEON_B 1
#define SCENARIO_CLAIRE_A 2
#define SCENARIO_CLAIRE_B 3
#define SCENARIO_SURVIVOR 4

#define ROOM_KEY(room, cut) ((room) << 4 | (cut))
#define ROOM_BUF_SIZE 0xaf800
#define FILE_NONE 0xffff
#define FILE_ID_MAX 0xffef

#define DOOR_A2_PARENT_NO 0xf
#define DOOR_A2_PARENT 0x10
#define DOOR_A2_EXIT_SE 0x800
#define DOOR_A2_SLOW 0x8000
#define DOOR_TYPE_ALT 0x80

#define DOOR_KEY_LOCK 0x80
#define DOOR_KEY_FLG 0x3f
#define DOOR_KEY_UNLOCK 0xfe
#define DOOR_KEY_INSIDE 0xff
#define DTEX_COSTUME 50
#define DTEX_SIDE_PACK 52

#define PLIGHT_ON 0x1
#define PLIGHT_POS_SET 0x10

#define SRAM_FLG_B_CLEAR 0x1

#define ST_TYPE_MENU 0
#define ST_TYPE_ITEMBOX 1
#define ST_TYPE_PICKUP 2
#define ST_TYPE_MAP 3
#define ST_TYPE_MAP_VIEW 4

#define ST_MENU_FILE 0
#define ST_MENU_MAP 1
#define ST_MENU_ITEM 2
#define ST_MENU_EXIT 3

#define ST_CMD_SHOT_MODE 0
#define ST_CMD_COMBINE 1
#define ST_CMD_CHECK 2
#define ST_CMD_USE 3

#define ST_SLOT_SPECIAL 10
#define ST_BOOK_FILE2 3
#define ST_EQUIP_NONE 0x80

#define PL_MV_IDLE 0
#define PL_MV_WALK 1
#define PL_MV_RUN 2
#define PL_MV_BACK_WALK 3
#define PL_MV_TURN 4
#define PL_MV_WEAPON 5
#define PL_MV_PICKUP 6
#define PL_MV_STAIRS 7
#define PL_MV_UPDOWN 8
#define PL_MV_JUMP_DOWN 9
#define PL_MV_PUSH 10
#define PL_MV_FORCE_WALK 11

#define PL_WEP_RAISE 0
#define PL_WEP_AIM 1
#define PL_WEP_FIRE 2
#define PL_WEP_LOWER 3
#define PL_WEP_RELOAD 4
#define PL_WEP_RETARGET 5
#define PL_WEP_KNIFE_RECOIL 6

#define AIDA_MV_IDLE 0
#define AIDA_MV_WALK 1
#define AIDA_MV_RUN 2
#define AIDA_MV_MAKE_WAY 3
#define AIDA_MV_FACE_PLAYER 4
#define AIDA_MV_SHOOT 5
#define AIDA_MV_CROUCH 6
#define AIDA_MV_STAIRS 7
#define AIDA_MV_UPDOWN 8
#define AIDA_MV_JUMP_DOWN 9
#define AIDA_MV_ALIGN 11
#define AIDA_MV_BACK_STEP 12
#define AIDA_MV_FACE_DEST 13

#define ST_RTN_INIT 0
#define ST_RTN_MAIN 1
#define ST_RTN_EXIT 2

#define ST_FADE_OUT_SET 0
#define ST_FADE_OUT_WAIT 1

#define ST_MENU0_SELECT 2
#define ST_MENU0_ITEM 3
#define ST_MENU0_MAP 4
#define ST_MENU0_FILE 5
#define ST_MENU0_TEX_FREE 6

#define ST_MENU1_MAP 2

#define ST_MAP_VIEW_EXIT 2

#define ST_IBOX0_SELECT_MENU 2
#define ST_IBOX0_SELECT_ITEM 3

#define ST_GET_CHECK 2
#define ST_GET_ITEM 3
#define ST_GET_FILE 4

#define ST_ITEM_SELECT 0
#define ST_ITEM_CMD_SELECT 1
#define ST_ITEM_CMD_EXEC 2
#define ST_ITEM_CMD_OPEN 3
#define ST_ITEM_CMD_CLOSE 4

#define ST_USE_CHECK 0
#define ST_USE_MESSAGE 1
#define ST_USE_CONSUME 2
#define ST_USE_ITEM 3
#define ST_USE_RECOVER 4

#define ST_MIX_SELECT 0
#define ST_MIX_CURSOR_MOVE 1
#define ST_MIX_SORT 2
#define ST_MIX_FULL 3
#define ST_MIX_COMBINE 4
#define ST_MIX_RELOAD_MAIN 5
#define ST_MIX_RELOAD_SUB 6
#define ST_MIX_SWAP_MAIN 7
#define ST_MIX_SWAP_SUB 8
#define ST_MIX_CHEMICAL_MAIN 9
#define ST_MIX_CHEMICAL_SUB 10
#define ST_MIX_CONFIRM 11

#define ST_FILE_INIT 0
#define ST_FILE_OPEN 1
#define ST_FILE_CLOSE 2
#define ST_FILE_BOOK_SELECT 3
#define ST_FILE_BOOK_LEFT 4
#define ST_FILE_BOOK_RIGHT 5
#define ST_FILE_BOOK_ZOOM_IN 6
#define ST_FILE_BOOK_ZOOM_OUT 7
#define ST_FILE_BOOK_OPEN 8
#define ST_FILE_BOOK_CLOSE 9
#define ST_FILE_SELECT 10
#define ST_FILE_PAGE_OPEN 11
#define ST_FILE_PAGE_CLOSE 12
#define ST_FILE_PAGE_READ 13
#define ST_FILE_PAGE_LAST 14
#define ST_FILE_PAGE_NEXT_OUT 15
#define ST_FILE_PAGE_NEXT_IN 16
#define ST_FILE_PAGE_PREV_OUT 17
#define ST_FILE_PAGE_PREV_IN 18

#define ST_MAP_INIT 0
#define ST_MAP_OPEN 1
#define ST_MAP_CLOSE 2
#define ST_MAP_SELECT 3
#define ST_MAP_FLOOR_CHANGE 4

#define ST_DMAP_SELECT 0
#define ST_DMAP_FLOOR_CHANGE 1

#define ST_IBOX_ITEM_SEL 0
#define ST_IBOX_BOX_SEL 1
#define ST_IBOX_SCROLL_UP 2
#define ST_IBOX_SCROLL_DOWN 3
#define ST_IBOX_EXCHANGE 4
#define ST_IBOX_FULL_WAIT 5

#define ST_GETI_MESS_WAIT 0
#define ST_GETI_ASK 1
#define ST_GETI_FLY 2
#define ST_GETI_TAKE 3
#define ST_GETI_REFUSE 4
#define ST_GETI_REFUSE_END 18
#define ST_GETI_SPECIAL_WAIT 19
#define ST_GETI_SPECIAL_FLY 20

#define ST_GETF_READ 0
#define ST_GETF_LAST 1
#define ST_GETF_NEXT_OUT 2
#define ST_GETF_NEXT_IN 3
#define ST_GETF_PREV_OUT 4
#define ST_GETF_PREV_IN 5
#define ST_GETF_EXIT 6

#define SMES_TAKE_ASK 0
#define SMES_CANT_CARRY 1
#define SMES_FULLY_LOADED 2
#define SMES_NEED_TWO_SPACES 4
#define SMES_AMMO_ALONE 5
#define SMES_TAKEN 6
#define SMES_NO_NEED 7
#define SMES_NEED_SPACE 8
#define SMES_FILED 10
#define SMES_MIX_HERB_ASK 11
#define SMES_ITEM_DESC 16

#define DOORDEMO_NONE 0
#define DOORDEMO_REQ 1
#define DOORDEMO_FADE_OUT 2
#define DOORDEMO_ENTER 3
#define DOORDEMO_STOP 4
#define DOORDEMO_FADE_IN 5
#define DOORDEMO_HOLD 6
#define DOORDEMO_WINDOWS 7

#define OM_ID_SCROLL 1
#define OM_ID_BOX 2

#define OM_BOX_IDLE 0
#define OM_BOX_TIP 1
#define OM_BOX_FALL 2
#define OM_BOX_BOUNCE 3
#define OM_BOX_SETTLE 4

#define MES_GLYPH_EE 0xee
#define MES_GLYPH_EF 0xef
#define MES_GLYPH_F0 0xf0
#define MES_SPACE 0xf5
#define MES_HALF_SPACE 0xf6
#define MES_NAME_END 0xf7
#define MES_ITEM 0xf8
#define MES_COLOR 0xf9
#define MES_SPEED 0xfa
#define MES_CHOICE 0xfb
#define MES_NEWLINE 0xfc
#define MES_PAGE 0xfd
#define MES_END 0xfe

#define MESA_PRESET 0x300
#define MESA_SYS 0x100
#define MESA_SUB 0x200
#define MESA_ROOM 0x300
#define MESA_SRC 0xc00
#define MESA_SRC_SUB 0x400
#define MESA_SRC_ROOM 0x800
#define MESA_SRC_PTR 0xc00
#define MESA_SE 0x2000
#define MESA_PROP 0x4000
#define MESA_FAST 0x8000
#define MESA_COLOR(n) ((n) << 4)
#define MESA_COLOR_MASK 0xf0

#define MESC_TBL_MASK 0xf
#define MESC_SE_NOT_FIRST 0x20
#define MESC_SE 0x40
#define MESC_AT_MESS 0x80

#define SYSMES_TYPEWRITER 0
#define SYSMES_TYPEWRITER_RIBBON 1
#define SYSMES_DESK_LOCKED 2
#define SYSMES_DESK_USE_ITEM 3
#define SYSMES_NOTHING_MORE 4
#define SYSMES_ITEM_USED 5
#define SYSMES_ITEM_USE_ASK 7
#define SYSMES_SHERRY_ALONE 8
#define SYSMES_KEY_DISCARD 9
#define SYSMES_UNLOCKED 10
#define SYSMES_LOCKED_INSIDE 11
#define SYSMES_LOCKED_SPADE 13

#define IGET_EXTRA_SLOTS 63
#define IGET_SPECIAL_KEY 156

#define IGET2_LAB_CARD_KEY 43

#define ZAP_LEON_COSTUME1 5
#define ZAP_CLAIRE_COSTUME 6
#define ZAP_LEON_COSTUME2 15
#define ZAP_ALLIGATOR_KILLED 16
#define ZAP_HUNK 19
#define ZAP_TOFU 20

#define KEY_HALL_SIDE_DOORS 17

#define MAP_R20E 44
#define MAP_R302 60
#define MAP_R306 64
#define MAP_R407 79
#define MAP_R501 90
#define MAP_R606 105

#define SOUND_STEREO 0
#define SOUND_MONO 1

typedef unsigned int uint;

typedef struct {
    unsigned char Id;
    unsigned char Om;
} RND_ITEM;

typedef struct {
    RND_ITEM *pWeapon;
    RND_ITEM *pItem;
} RND_TBL;

typedef unsigned long ulong;

typedef unsigned char uchar;

typedef int code();

struct MATRIX {
    short m[3][3];
    long t[3];
};

struct VECTOR {
    long vx;
    long vy;
    long vz;
    long pad;
};

struct SVECTOR {
    short vx;
    short vy;
    short vz;
    short pad;
};

struct RECT {
    short x;
    short y;
    short w;
    short h;
};

struct POLY_F3 {
    unsigned long tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    short x1;
    short y1;
    short x2;
    short y2;
};

struct POLY_FT4 {
    unsigned long tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    short x1;
    short y1;
    unsigned char u1;
    unsigned char v1;
    unsigned short tpage;
    short x2;
    short y2;
    unsigned char u2;
    unsigned char v2;
    unsigned short pad1;
    short x3;
    short y3;
    unsigned char u3;
    unsigned char v3;
    unsigned short pad2;
};

struct POLY_GT3 {
    unsigned long tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char p1;
    short x1;
    short y1;
    unsigned char u1;
    unsigned char v1;
    unsigned short tpage;
    unsigned char r2;
    unsigned char g2;
    unsigned char b2;
    unsigned char p2;
    short x2;
    short y2;
    unsigned char u2;
    unsigned char v2;
    unsigned short pad2;
};

struct POLY_GT4 {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char p1;
    short x1;
    short y1;
    unsigned char u1;
    unsigned char v1;
    unsigned short tpage;
    unsigned char r2;
    unsigned char g2;
    unsigned char b2;
    unsigned char p2;
    short x2;
    short y2;
    unsigned char u2;
    unsigned char v2;
    unsigned short pad2;
    unsigned char r3;
    unsigned char g3;
    unsigned char b3;
    unsigned char p3;
    short x3;
    short y3;
    unsigned char u3;
    unsigned char v3;
    unsigned short pad3;
    void *pImg;
};

struct LINE_F2 {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    short x1;
    short y1;
    unsigned long unk_C;
};

struct SPRT {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    void *pImg;
    short w;
    short h;
};

struct SPRT_8 {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    void *pImg;
};

struct DR_MODE {
    unsigned long tag;
    unsigned long code[2];
};

struct TIM_IMAGE {
    unsigned long mode;
    struct RECT *crect;
    unsigned long *caddr;
    struct RECT *prect;
    unsigned long *paddr;
};

struct AT_DATA {
    long X;
    long Y;
    long Z;
    unsigned short W;
    unsigned short D;
    short Ofs_x;
    short Ofs_z;
    short Ofs_y;
    unsigned short At_w;
    unsigned short At_d;
    unsigned short At_h;
    short Atw_x;
    short Atw_z;
};

struct SCA_DATA {
    short X;
    short Z;
    unsigned short W;
    unsigned short D;
    unsigned short Id;
    unsigned short Type;
    unsigned long Floor;
};

struct ITEM_WORK {
    unsigned char Id;
    unsigned char Num;
    unsigned char Size;
    unsigned char dummy;
};

struct MODEL_WORK {
    unsigned long Attribute;
    unsigned long pTmd;
    unsigned long pPacket;
    unsigned long pTmd2;
    unsigned long pPacket2;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
};

struct JOINT_P {
    unsigned char Move_no;
    unsigned char Move_cnt;
    unsigned char Hokan_flg;
    unsigned char P0_parts_no;
    unsigned long On_parts_flg;
    struct MATRIX P0_m;
    struct SVECTOR P0_sv;
};

struct GFX_FT4 {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    short x1;
    short y1;
    unsigned char u1;
    unsigned char v1;
    unsigned short tpage;
    short x2;
    short y2;
    unsigned char u2;
    unsigned char v2;
    unsigned short z;
    short x3;
    short y3;
    unsigned char u3;
    unsigned char v3;
    unsigned short pad2;
    struct TEX_HDR *pTex;
};
struct KAGE_WORK {
    short Off_x;
    short Off_z;
    short Half_x;
    short Half_z;
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned char Be_flg;
    short Dir_y;
    struct VECTOR *pPos;
    struct GFX_FT4 Prim[2];
};

struct GEOM {
    unsigned char unk_000[0x40];
    long Ws_mtx[16];
    long View_p[3];
    long View_r[3];
    long Z;
    unsigned char unk_09c[4];
    short Vscale[4];
    short Vtrans[4];
    long Persp[16];
    long Model[16];
    unsigned char unk_130[0x80];
    float Fovy;
    float Near;
    float Far;
    float Aspect;
    unsigned short Norm;
    long unk_1c4;
    long unk_1c8;
    long unk_1cc;
    float unk_1d0;
    long unk_1d4;
    long unk_1d8;
    float unk_1dc;
    long Zbuf;
    long unk_1e4;
    long Mws_mtx[16];
    long Alt;
    long unk_22c;
};

struct SUB_LIGHT {
    unsigned char Col[3];
    unsigned char p1;
    unsigned char Colc[3];
    unsigned char p2;
    char Dir[3];
    unsigned char p3;
    long p4;
};

struct SUB_LIGHTS {
    unsigned char Col[3];
    unsigned char p1;
    unsigned char Colc[3];
    unsigned char p2;
    struct SUB_LIGHT L[3];
    long Num;
};

struct MODEL_GFX {
    struct SUB_LIGHTS Lights;
    unsigned long unk_3c;
    unsigned long pTex;
    unsigned long pHandle;
    unsigned long pVtx;
    unsigned long pTmd;
    unsigned long pPacket;
    unsigned long pTmd2;
    unsigned long pPacket2;
    short Tex_w;
    short Tex_h;
    unsigned long pModel;
    unsigned long Poly_rgba;
    unsigned char Mtx1[0x40];
};

struct SA_ENT {
    short Rate;
    short Frame;
};

struct SA_HEAD {
    unsigned long Ofs;
    unsigned long Size;
    unsigned short Num_hi;
    unsigned short Num;
    struct SA_ENT Ent[1];
};

struct PARTS_W {
    unsigned long Be_flg;
    unsigned long Attribute;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned char Mtx0[0x40];
    unsigned long pTex;
    unsigned long pHandle;
    unsigned long pVtx;
    unsigned long pTmd;
    unsigned long pPacket;
    unsigned long pTmd2;
    unsigned long pPacket2;
    short Tex_w;
    short Tex_h;
    unsigned long pModel;
    unsigned long Poly_rgba;
    unsigned char Mtx1[0x40];
    unsigned char Parts_no;
    char Timer1;
    char Timer2;
    unsigned char Sabun_flg;
    short Rot_x;
    short Rot_y;
    short Rot_z;
    short Sabun_cnt0;
    short Timer0;
    short Timer3;
    struct SA_HEAD *pSa_dat_head;
    short Size_x;
    short Size_y;
    short Size_z;
    short dummy03;
    unsigned long *pOya_parts;
    short Free[10];
    unsigned char unk_13c[0x34];
};

struct PARTS_BOW_FREE_WORK {
    unsigned char R_0;
    unsigned char Hit_no;
    short Dir_y;
    struct ENEMY_WORK *pAe;
};

struct PARTS_NECK_FREE_WORK {
    short N_rot_y;
    short N_rot_z;
    short Add_dir_y;
    short Add_dir_z;
    short L_rot_y;
    short L_rot_z;
    unsigned char Sce_add_dir_y;
    unsigned char Sce_add_dir_z;
};

struct PARTS_RYU_FREE_WORK {
    short Gt3_y;
    short Gt4_y;
    char Gt3_gy;
    char Gt4_gy;
    short R_timer;
    unsigned char Down_flg;
};

struct EM28_P_FREE {
    unsigned char R0;
};

struct PARTS_BOMB_FREE_WORK {
    short V0_x;
    short V0_y;
    short V0_z;
    short G;
    unsigned short Cnt0;
    short Offset_y;
    short Gxz;
};

struct PARTS_COLOR_CH_FREE_WORK {
    unsigned long Color1;
    unsigned long Color2;
};

struct PARTS_KAMI_FREE_WORK {
    short Swing_z;
    short Swing_x;
};

struct OM_PARTS_WORK {
    unsigned long be_flg;
    unsigned long Attribute;
    unsigned long pTmd;
    unsigned long pPacket;
    unsigned long pTmd2;
    unsigned long pPacket2;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned char parts_no;
    char timer;
    short dummy03;
};

struct OBJ_MODEL_WORK {
    unsigned long Be_flg;
    unsigned char Routine_0;
    unsigned char Routine_1;
    unsigned char Routine_2;
    unsigned char Routine_3;
    unsigned char Id;
    unsigned char Sc_id;
    unsigned char At_obj_no;
    unsigned char At_sce_no;
    unsigned char Work_no;
    unsigned char At_em_no;
    unsigned short At_em_flg;
    unsigned long Attribute;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned long unk_74;
    struct MODEL_GFX Gw;
    struct AT_DATA Atd[4];
    unsigned char Tpage;
    unsigned char Clut;
    unsigned char nFloor;
    unsigned char Parts_num;
    unsigned long *pKan_t_ptr;
    short Water;
    unsigned short Type;
    unsigned long Sca_info;
    struct SCA_DATA *pSca_hit_data;
    short Sca_old_x;
    short Sca_old_z;
    struct MATRIX Super_matrix;
    struct SVECTOR Super_vector;
    unsigned char Push_cnt;
    unsigned char Free0;
    struct OM_PARTS_WORK *pSin_parts_ptr;
    struct PARTS_W Parts;
    unsigned char Work[8];
};

struct PLAYER_WORK {
    unsigned long Be_flg;
    unsigned char Routine_0;
    unsigned char Routine_1;
    unsigned char Routine_2;
    unsigned char Routine_3;
    unsigned char Id;
    unsigned char Sc_id;
    unsigned char At_obj_no;
    unsigned char At_sce_no;
    unsigned char Work_no;
    unsigned char At_em_no;
    unsigned short At_em_flg;
    unsigned long Attribute;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned long unk_74;
    struct MODEL_GFX Gw;
    struct AT_DATA Atd[4];
    unsigned char Tpage;
    unsigned char Clut;
    unsigned char nFloor;
    unsigned char Parts_num;
    unsigned long *pKan_t_ptr;
    short Water;
    unsigned short Type;
    unsigned long Sca_info;
    struct SCA_DATA *pSca_hit_data;
    short Sca_old_x;
    short Sca_old_z;
    struct MATRIX Super_matrix;
    struct SVECTOR Super_vector;
    short Spd_x;
    short Spd_y;
    short Spd_z;
    unsigned char In_screen;
    unsigned char Model_Tex_type;
    unsigned char Move_no;
    unsigned char Move_cnt;
    unsigned char Hokan_flg;
    unsigned char Mplay_flg;
    unsigned char Root_ck_cnt;
    char D_life_u;
    char D_life_c;
    char D_life_d;
    unsigned short Status_flg;
    short Life;
    short Timer0;
    short Timer1;
    short Fpos_x;
    short Fpos_y;
    short Fpos_z;
    short Max_life;
    short Base_pos_x;
    short Base_pos_y;
    short Base_pos_z;
    char Timer2;
    char Timer3;
    struct KAGE_WORK *pKage_work;
    short Neck_point_x;
    short Neck_point_y;
    short Neck_point_z;
    short Size;
    unsigned long *pNow_seq;
    unsigned long *pSeq_t_ptr;
    unsigned long *pSub0_kan_t_ptr;
    unsigned long *pSub0_seq_t_ptr;
    unsigned long *pSub1_kan_t_ptr;
    unsigned long *pSub1_seq_t_ptr;
    unsigned long *pRoom_kan_t_ptr;
    unsigned long *pRoom_seq_t_ptr;
    struct PARTS_W *pSin_parts_ptr;
    unsigned long *pParts_tmd;
    unsigned long *pParts_packet;
    struct PARTS_W *pM_char_ptr;
    unsigned long *pM_option_tmd;
    unsigned long *pM_option_packet;
    unsigned long *pM_Kage_work;
    struct ENEMY_WORK *pEnemy_ptr;
    unsigned long *pEnemy_neck;
    unsigned long *pSa_dat;
    unsigned char Neck_flg;
    unsigned char Neck_no;
    short Ground;
    short Dest_x;
    short Dest_z;
    unsigned short Down_cnt;
    unsigned char At_hit_flg;
    unsigned char Set_flg_no;
    unsigned short Sce_flg;
    unsigned char Em_set_flg;
    unsigned char Model_type;
    unsigned short Damage_flg;
    unsigned char Damage_no;
    unsigned char Damage_cnt;
    short Sce_free0;
    short Sce_free1;
    short Sce_free2;
    short Sce_free3;
    short Spl_flg;
    short Parts0_pos_y;
    struct SCA_DATA *pT_xz;
    struct OBJ_MODEL_WORK *pOn_om;
    unsigned long nOba;
    unsigned char Attw_timer;
    unsigned char Attw_seq_no;
    short Eff_at_r;
    unsigned long L_pl;
    unsigned long L_spl;
    short Dir_spl;
    char Se_type;
    unsigned char Area_no;
    unsigned long Tmp_routine;
    struct PARTS_W *pDamage_work;
    void (*pTbefore_func)();
    void (*pTafter_func)();
    short Spd_base_x;
    short Spd_base_y;
    short Spd_base_z;
    short Kage_ofs;
    unsigned long Cdir_y_keep;
    unsigned short Poison_timer;
    unsigned char Poison_down;
};

struct DOOR_WORK {
    unsigned long Be_flg;
    unsigned char Routine_0;
    unsigned char Routine_1;
    unsigned char Routine_2;
    unsigned char Routine_3;
    unsigned char Id;
    unsigned char Sc_id;
    unsigned char At_obj_no;
    unsigned char At_sce_no;
    unsigned char Work_no;
    unsigned char At_em_no;
    unsigned short At_em_flg;
    unsigned long Attribute;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned long unk_74;
    struct MODEL_GFX Gw;
    struct AT_DATA Atd[4];
    unsigned char Tpage;
    unsigned char Clut;
    unsigned char nFloor;
    unsigned char Parts_num;
    unsigned long *pKan_t_ptr;
    short Water;
    unsigned short Type;
    unsigned long Sca_info;
    struct SCA_DATA *pSca_hit_data;
    short Sca_old_x;
    short Sca_old_z;
    struct MATRIX Super_matrix;
    struct SVECTOR Super_vector;
    unsigned short Attribute2;
    unsigned short Model_no;
    unsigned short Free;
    unsigned short Free2;
};

struct ENEMY_WORK {
    unsigned long Be_flg;
    unsigned char Routine_0;
    unsigned char Routine_1;
    unsigned char Routine_2;
    unsigned char Routine_3;
    unsigned char Id;
    unsigned char Sc_id;
    unsigned char At_obj_no;
    unsigned char At_sce_no;
    unsigned char Work_no;
    unsigned char At_em_no;
    unsigned short At_em_flg;
    unsigned long Attribute;
    short M[3][3];
    long Pos_x;
    long Pos_y;
    long Pos_z;
    short Old_x;
    short Old_y;
    short Old_z;
    short Old_x2;
    short Old_y2;
    short Old_z2;
    unsigned short dummy00;
    struct MATRIX Workm;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned short dummy01;
    unsigned long Poly_rgb;
    struct MATRIX *pSuper;
    unsigned long unk_74;
    struct MODEL_GFX Gw;
    struct AT_DATA Atd[4];
    unsigned char Tpage;
    unsigned char Clut;
    unsigned char nFloor;
    unsigned char Parts_num;
    unsigned long *pKan_t_ptr;
    short Water;
    unsigned short Type;
    unsigned long Sca_info;
    struct SCA_DATA *pSca_hit_data;
    short Sca_old_x;
    short Sca_old_z;
    struct MATRIX Super_matrix;
    struct SVECTOR Super_vector;
    short Spd_x;
    short Spd_y;
    short Spd_z;
    unsigned char In_screen;
    unsigned char Model_Tex_type;
    unsigned char Move_no;
    unsigned char Move_cnt;
    unsigned char Hokan_flg;
    unsigned char Mplay_flg;
    unsigned char Root_ck_cnt;
    char D_life_u;
    char D_life_c;
    char D_life_d;
    unsigned short Status_flg;
    short Life;
    short Timer0;
    short Timer1;
    short Fpos_x;
    short Fpos_y;
    short Fpos_z;
    short Max_life;
    short Base_pos_x;
    short Base_pos_y;
    short Base_pos_z;
    char Timer2;
    char Timer3;
    struct KAGE_WORK *pKage_work;
    short Neck_point_x;
    short Neck_point_y;
    short Neck_point_z;
    short Size;
    unsigned long *pNow_seq;
    unsigned long *pSeq_t_ptr;
    unsigned long *pSub0_kan_t_ptr;
    unsigned long *pSub0_seq_t_ptr;
    unsigned long *pSub1_kan_t_ptr;
    unsigned long *pSub1_seq_t_ptr;
    unsigned long *pRoom_kan_t_ptr;
    unsigned long *pRoom_seq_t_ptr;
    struct PARTS_W *pSin_parts_ptr;
    unsigned long *pParts_tmd;
    unsigned long *pParts_packet;
    struct PARTS_W *pM_char_ptr;
    unsigned long *pM_option_tmd;
    unsigned long *pM_option_packet;
    unsigned long *pM_Kage_work;
    struct ENEMY_WORK *pEnemy_ptr;
    unsigned long *pEnemy_neck;
    unsigned long *pSa_dat;
    unsigned char Neck_flg;
    unsigned char Neck_no;
    short Ground;
    short Dest_x;
    short Dest_z;
    unsigned short Down_cnt;
    unsigned char At_hit_flg;
    unsigned char Set_flg_no;
    unsigned short Sce_flg;
    unsigned char Em_set_flg;
    unsigned char Model_type;
    unsigned short Damage_flg;
    unsigned char Damage_no;
    unsigned char Damage_cnt;
    short Sce_free0;
    short Sce_free1;
    short Sce_free2;
    short Sce_free3;
    short Spl_flg;
    short Parts0_pos_y;
    struct SCA_DATA *pT_xz;
    struct OBJ_MODEL_WORK *pOn_om;
    unsigned long nOba;
    unsigned char Attw_timer;
    unsigned char Attw_seq_no;
    short Eff_at_r;
    unsigned long L_pl;
    unsigned long L_spl;
    short Dir_spl;
    char Se_type;
    unsigned char Area_no;
    unsigned long Tmp_routine;
    struct PARTS_W *pDamage_work;
    void (*pTbefore_func)();
    void (*pTafter_func)();
    short Spd_base_x;
    short Spd_base_y;
    short Spd_base_z;
    short Kage_ofs;
    unsigned long Cdir_y_keep;
    unsigned long Free[12];
};

struct VCUT {
    unsigned char Be_flg;
    unsigned char nFloor;
    unsigned char Fcut;
    unsigned char Tcut;
    short Xz[4][2];
};

struct RCUT {
    unsigned short end_flg;
    unsigned short ViewR;
    long View_p[3];
    long View_r[3];
    unsigned long *pSp;
};

struct LIGHT_CUT_DATA {
    unsigned char Mag;
    unsigned char Mode[3];
    unsigned char Col[3][3];
    unsigned char Ambient[3];
    short Pos[3][3];
    unsigned short L[3];
};

struct MODEL_LINK_INFO {
    unsigned long *Tim_adr;
    unsigned long *Tmd_adr;
};

struct ROOM_WORK {
    unsigned char nSprite;
    unsigned char nCut;
    unsigned char nOmodel;
    unsigned char nItem;
    unsigned char nDoor;
    unsigned char nRoom_at;
    unsigned char Reverb_lv;
    unsigned char nSprite_max;
    unsigned long *pEdt0;
    unsigned long *pVh0;
    unsigned long *pVb0;
    unsigned long padd0;
    unsigned long padd1;
    unsigned long *pRbj_end;
    struct SCA_DATA *pSca;
    struct RCUT *pRcut;
    struct VCUT *pVcut;
    struct LIGHT_CUT_DATA *pLight;
    struct MODEL_LINK_INFO *pOmodel;
    short *pFloor;
    short *pBlock;
    unsigned char *pMessage;
    unsigned char *pMessage_sub;
    unsigned long *pScrl;
    short *pScdx;
    unsigned char *pScd;
    unsigned long *pEsp_hed;
    unsigned long *pEsp_end;
    unsigned long *pEsp_tim;
    unsigned long *pEsp_tim_end;
    unsigned long *pRbj;
    unsigned long unk_64;
    struct RCUT Cut[1];
};

struct SCE_AOT {
    unsigned char Id;
    unsigned char Type;
    unsigned char nFloor;
    unsigned char Super;
    short X;
    short Z;
    unsigned short W;
    unsigned short D;
    unsigned short Data[0];
};

struct IN_DOOR_WORK {
    short Next_pos_x;
    short Next_pos_y;
    short Next_pos_z;
    short Next_cdir_y;
    unsigned char Next_stage;
    unsigned char Next_room;
    unsigned char Next_cut;
    unsigned char Next_nfloor;
    unsigned char Dtex_type;
    unsigned char Door_type;
    unsigned char Knock_type;
    unsigned char Key_id;
    unsigned char Key_type;
    unsigned char Free;
};

struct _CARD {
    unsigned char magic[2];
    unsigned char type;
    unsigned char blockEntry;
    unsigned char title[64];
    unsigned char reserve[28];
    unsigned char clut[32];
    unsigned char icon[3][128];
};

struct EM_BIN_INFO {
    unsigned short Id;
    unsigned short Use;
};

struct SAVE_DATA {
    unsigned long Save_data_head[0];
    unsigned long Game_play_time;
    unsigned long Front_play_time;
    unsigned char Max_item_num;
    unsigned char Stereo;
    unsigned char Pl_id;
    unsigned char Save_area;
    unsigned char Vol_Se;
    unsigned char Vol_Bgm;
    unsigned char Key_idx;
    unsigned char Pl_poison_down;
    unsigned short Pl_poison_timer;
    unsigned short Dummy16;
    unsigned long Status_bak;
    unsigned char Equip_id;
    unsigned char Equip_no;
    short Pl_life;
    unsigned short Zonbi_cnt;
    unsigned short Cure_cnt;
    unsigned short Save_cnt;
    short Pl_pos_x;
    short Pl_pos_y;
    short Pl_pos_z;
    unsigned long Weapon_mugen;
    unsigned short Bgm_tbl[142];
    short F_atari;
    short U_atari;
    short Use_id;
    short Get_id;
    short Sce_work[8];
    short DSce_work[4];
    short Sce_tmp_work[8];
    short Stage_no;
    short Room_no;
    short Cut_no;
    short Room_no_old;
    short Cut_no_old;
    short Sce_random;
    short Player_life;
    short Sce_timer;
    short Change_player;
    short Def_em_set;
    short Def_aot_set;
    short Count_down_timer;
    unsigned long Scenario_flg[8];
    unsigned long Common_flg[8];
    unsigned long Room_flg[2];
    unsigned long Enemy_flg[8];
    unsigned long Enemy_flg2[8];
    unsigned long Item_flg[8];
    unsigned long Item_flg2[4];
    unsigned long Item_c_flg[7];
    unsigned long Map_o_flg;
    unsigned long Map_flg[4];
    unsigned long Map_c_flg[2];
    unsigned long Map_i_flg;
    unsigned long Pri_be_flg[16][4];
    unsigned long File_flg;
    unsigned long Zapping_flg[2];
    unsigned long Key_flg[2];
    struct ITEM_WORK Item_work[11];
    struct ITEM_WORK Item_boxwork[64];
    unsigned char File_tag_bk[24];
    unsigned short Dummy[8];
    unsigned long Zero_clr_end[0];
};

struct GLOBAL {
    unsigned long Kage_rgb;
    unsigned long Blood_rgb;
    unsigned char unk_8[8];
    unsigned long Ot0[4900][2];
    unsigned long Ot1[6800][2];
    unsigned long Ot2[650][2];
    unsigned long (*pOt0)[2];
    unsigned long (*pOt1)[2];
    unsigned long (*pOt2)[2];
    unsigned char Padd_data[2][36];
    unsigned long Padd;
    unsigned long Padd_trg;
    unsigned short Padd1;
    unsigned short Padd1_trg;
    unsigned short Padd2;
    unsigned short Padd2_trg;
    unsigned long Key;
    unsigned long Key_trg;
    unsigned long Key_old;
    unsigned long Random;
    unsigned long *pPl_emd_top;
    unsigned long *pPl_pac_top;
    struct ROOM_WORK *pRoom;
    unsigned char *pFree_work_head;
    unsigned char *pFree_work;
    struct ENEMY_WORK *pEm;
    struct ENEMY_WORK **ppEnemy_end;
    struct VCUT *Cccut;
    struct VCUT *Cccut_next;
    void (*pPldamage_Em[64])();
    void (*pPldie_Em[64])();
    unsigned char (*pBs_check_sum)[16];
    unsigned short *pXa_sector;
    unsigned long *pOld_tim;
    unsigned long *pOld_tmd;
    struct IN_DOOR_WORK *pSce_aot_on;
    unsigned long *Sp_bak;
    struct SCE_AOT *Sce_aot[32];
    struct SCE_AOT *pAot_data;
    unsigned long Game_time_offset;
    unsigned char Cbuf_id;
    unsigned char Sound_mode;
    unsigned char Bk_equip_no;
    unsigned char Bk_item_num;
    struct ITEM_WORK Bk_item_work[10];
    struct KAGE_WORK Kage[50];
    unsigned short (*pBs_size)[16];
    struct SCA_DATA *pSca_hit_data[32];
    unsigned long Rbj_set_flg;
    unsigned long System_flg;
    unsigned char Window_no;
    unsigned char Mirror_flg;
    short Mirror_pos;
    short Mirror_max;
    short Mirror_min;
    unsigned char Save_cursor;
    unsigned char Dummy8[3];
    struct VECTOR Wep_hit_pos;
    unsigned long Zero_clr_head[0];
    unsigned long Status_flg;
    unsigned long Stop_flg;
    unsigned long Use_flg[4];
    unsigned char Ctpage;
    unsigned char Next_cut_no;
    unsigned char Enemy_num;
    unsigned short Room_enemy_flg;
    unsigned short Room_player_flg;
    unsigned char unk_19a7c[4];
    struct PLAYER_WORK Player;
    struct ENEMY_WORK *pEnemy[34];
    void (*Em_move_tbl[96])();
    void (*Em_ov_mtbl[2][96])();
    struct EM_BIN_INFO Em_bin_info[2];
    struct OBJ_MODEL_WORK Ob_model[32];
    struct OBJ_MODEL_WORK *pObj_work_end;
    short Root_rot;
    short Root_area_no;
    short Root_dest_x;
    short Root_dest_z;
    unsigned char nSce_aot;
    unsigned char Get_item_id;
    unsigned short Pdemo_cnt;
    unsigned char Up_event_no;
    unsigned char Up_eve_rtn;
    unsigned char Up_key_rtn;
    unsigned char Up_wnd_rtn;
    unsigned short Movie_Isrgb24;
    unsigned char Movie_id;
    unsigned char Ibox_Futa_no;
    short Light3_pos_x;
    short Light3_pos_y;
    short Light3_pos_z;
    unsigned short Light3_L;
    unsigned char Light3_col[4];
    unsigned char Memcard_rtn;
    unsigned char Front_func_rtn;
    unsigned char Back_func_rtn;
    unsigned char Em_se_set_no;
    unsigned long Em_default;
    unsigned char unk_20f74[0x2FC];
    short Scrl_y;
    short Scrl_flg;
    void (*Front_func)();
    void (*Back_func)();
    unsigned char Font_type;
    unsigned char Dummy8_3[3];
    struct _CARD Card_head;
    unsigned long Save_data_head[0];
    unsigned long Game_play_time;
    unsigned long Front_play_time;
    unsigned char Max_item_num;
    unsigned char Stereo;
    unsigned char Pl_id;
    unsigned char Save_area;
    unsigned char Vol_Se;
    unsigned char Vol_Bgm;
    unsigned char Key_idx;
    unsigned char Pl_poison_down;
    unsigned short Pl_poison_timer;
    unsigned short Dummy16;
    unsigned long Status_bak;
    unsigned char Equip_id;
    unsigned char Equip_no;
    short Pl_life;
    unsigned short Zonbi_cnt;
    unsigned short Cure_cnt;
    unsigned short Save_cnt;
    short Pl_pos_x;
    short Pl_pos_y;
    short Pl_pos_z;
    unsigned long Weapon_mugen;
    unsigned short Bgm_tbl[142];
    short F_atari;
    short U_atari;
    short Use_id;
    short Get_id;
    short Sce_work[8];
    short DSce_work[4];
    short Sce_tmp_work[8];
    short Stage_no;
    short Room_no;
    short Cut_no;
    short Room_no_old;
    short Cut_no_old;
    short Sce_random;
    short Player_life;
    short Sce_timer;
    short Change_player;
    short Def_em_set;
    short Def_aot_set;
    short Count_down_timer;
    unsigned long Scenario_flg[8];
    unsigned long Common_flg[8];
    unsigned long Room_flg[2];
    unsigned long Enemy_flg[8];
    unsigned long Enemy_flg2[8];
    unsigned long Item_flg[8];
    unsigned long Item_flg2[4];
    unsigned long Item_c_flg[7];
    unsigned long Map_o_flg;
    unsigned long Map_flg[4];
    unsigned long Map_c_flg[2];
    unsigned long Map_i_flg;
    unsigned long Pri_be_flg[16][4];
    unsigned long File_flg;
    unsigned long Zapping_flg[2];
    unsigned long Key_flg[2];
    struct ITEM_WORK Item_work[11];
    struct ITEM_WORK Item_boxwork[64];
    unsigned char File_tag_bk[24];
    short Pl_dir;
    unsigned char Clear_cnt;
    unsigned char Partner_poison;
    unsigned short Partner_life;
    unsigned char Option_flg;
    unsigned char File2_tag[8];
    unsigned char File2_num;
    unsigned long Zero_clr_end[0];
    unsigned char Pad[12];
    unsigned long Global_end[0];
};

struct FADE {
    short Kido;
    short Add;
    unsigned char Hrate;
    unsigned char Mask_r, Mask_g, Mask_b;
    unsigned char Pri;
    struct {
        unsigned long tag;
        unsigned char r0, g0, b0, code;
        short x0, y0, w, h;
    } T[2];
};

struct MAIN {
    unsigned char unk_0[0x8];
    unsigned long Pad_rmask;
    unsigned char Pad_wait_time;
    unsigned char Pad_repeat_time;
    unsigned char Vloop;
    unsigned char Bg_chg_flg;
    struct FADE Fade[4];
    struct RECT Rect;
    unsigned char Bg_mode;
    unsigned char Curtain_kido;
    unsigned char Key_idx;
    unsigned char Scrl_type;
    unsigned char Padoff_stop_flg;
    unsigned char Pollhost_flg;
    unsigned char Pause_ok;
    unsigned char Pdemo_skip;
    unsigned short Pause_pad;
    unsigned short Pause_trg;
    unsigned char unk_d4[2];
    unsigned short Bg_rgb;
    unsigned long Bg_cur_no;
};

struct DslLOC {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
};

struct DslFILTER {
    unsigned char file;
    unsigned char chan;
    unsigned short pad;
};

struct DslATV {
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
};

struct CD {
    unsigned char Cd_rtn_no;
    unsigned char Xa_rtn_no;
    unsigned char Check_sum_flg;
    unsigned char Type;
    struct DslLOC Fpos;
    unsigned long Fsize;
    unsigned long Fsize_now;
    unsigned long Fsize_read;
    unsigned long Fsector;
    unsigned short Fsector_num;
    unsigned short Fsector_read;
    unsigned short Fno;
    unsigned char Fsum;
    unsigned char Sum;
    unsigned long Sum_cnt;
    unsigned long Start_sector;
    unsigned long Current_sector;
    unsigned long End_sector;
    unsigned long *Read_adr;
    unsigned char Use_mode;
    unsigned char Limit_break;
    unsigned char Time_ctr;
    unsigned char Status;
    unsigned char Result[12];
    unsigned char Param[4];
    unsigned char Work_buf[2048];
    struct DslFILTER Filter;
    struct DslATV Cdvol;
    unsigned long Vol;
    unsigned long *Buff_adr;
    unsigned char Read_ctr;
    unsigned char Write_ctr;
    unsigned char First_flg;
    unsigned char Stereo_flg;
    unsigned char Ring_status[12];
    unsigned short Ring_size[12];
};

struct MODE {
    unsigned char Moji_tbl_top;
    unsigned char Moji_Nobj;
};

struct CNF_SPR {
    unsigned char Be_flg;
    unsigned char Id;
    unsigned char Otz;
    unsigned char Chars;
    short Ofs_x;
    short Ofs_y;
};

struct GAME {
    unsigned char Doordemo_flg;
    unsigned char Plight_flg;
    unsigned char Plight_cnt;
    unsigned char Plight_col[3];
    unsigned long Plight_bak[10];
    struct VECTOR Plight_pos;
    unsigned long Move_flg;
    unsigned long Stop_bak;
    unsigned char Rs_stage_no;
    unsigned char Rs_room_no;
    unsigned char Rs_cut_no;
    unsigned char Rs_equip_id;
    unsigned char Rs_equip_no;
    unsigned char Rs_key_idx;
    unsigned char Rs_pl_id;
    unsigned char unk_4f;
    struct ITEM_WORK Rs_item_work[11];
    unsigned short Pdemo_len;
    short Rs_pos_x;
    short Rs_pos_y;
    short Rs_pos_z;
    short Rs_cdir_y;
    unsigned short Pdemo_pad[0x384];
    unsigned char Key_idx_save;
    unsigned char Set_room_wait;
};

struct MOJIDISP {
    unsigned char Sprt_work[0xC800];
    unsigned long pSprt_keep[2];
    unsigned char Moji_buff[2048];
    unsigned char *pBuff_ptr;
    unsigned char Mess_flg;
    unsigned char Mess_r_no0;
    unsigned char Mess_type;
    unsigned char Mess_item;
    unsigned char Mess_wait;
    char Mess_time;
    unsigned char Mcol_init;
    unsigned char Mcol_next;
    unsigned char *Mess_top;
    unsigned char *Mess_end;
    unsigned char *Mess_svp;
    unsigned short Mess_pos_x;
    unsigned short Mess_pos_y;
    unsigned short Pos_x_def;
    unsigned short Pos_y_def;
    unsigned short Mess_attr;
    char Timer;
    unsigned char dummy0;
    unsigned long Stop_keep;
    unsigned long Stop_data;
};

struct SCE_TASK {
    unsigned char Routine0;
    unsigned char Status;
    char Sub_ctr;
    unsigned char Task_level;
    char Ifel_ctr[4];
    char Loop_ctr[4];
    char Loop_if_class[4][4];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char *Lbreak[4][4];
    short Lcnt[4][4];
    unsigned long Stack[4][8];
    unsigned long *pS_SP;
    unsigned char *Ret_addr[4];
    struct ENEMY_WORK *pWork;
    short Spd_x;
    short Spd_y;
    short Spd_z;
    short Dspd_x;
    short Dspd_y;
    short Dspd_z;
    short Aspd_x;
    short Aspd_y;
    short Aspd_z;
    short Adspd_x;
    short Adspd_y;
    short Adspd_z;
    unsigned long R_no_bak;
};

struct SCENARIO {
    struct SCE_TASK Sce_task[14];
    unsigned long Random_base;
    unsigned char *pCScd;
    struct ENEMY_WORK *pC_em;
    unsigned char Type;
    unsigned char Cut_old;
    unsigned char C_id;
    unsigned char C_model_type;
    unsigned char C_kind;
    unsigned char Mizu_div_max;
    unsigned char Mizu_div_ctr;
    unsigned char Rbj_reset_flg;
    unsigned char Se_tmp0;
    unsigned char Se_tmp1;
    unsigned char Se_vol;
};

struct SSEQUENCE {
    unsigned char pGp;
    unsigned char nSpr;
    unsigned char Time;
    unsigned char Twh;
    short Hotx;
    short Hoty;
};

struct SPRITEGp {
    unsigned char U;
    unsigned char V;
    char Ofsx;
    char Ofsy;
};

struct MSEQUENCE {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char Free0;
    unsigned char Free1;
    unsigned short Transx;
    unsigned short Transy;
    char Add_x;
    char Add_y;
    char Add_z;
    unsigned char Free2;
    short Speed_x;
    short Speed_y;
    short Speed_z;
    unsigned short Free3;
    unsigned short Free4;
    unsigned short Free5;
};

struct ESPECT_BASE {
    unsigned short Be_flg;
    unsigned char Wk_no;
    char Padd0;
    unsigned char Id;
    unsigned char Id2;
    unsigned char Type;
    unsigned char Mov_cnt;
    unsigned char Anm_time;
    unsigned char Anm_cnt;
    short DirY;
    short Mov_x;
    short Mov_y;
    short Mov_z;
    unsigned short Tpage;
    short Hot_x;
    short Hot_y;
    short Hot_z;
    unsigned short Clut;
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short Mag;
    short Old_x;
    short Old_y;
    short Old_z;
    short Padd1;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    short Padd2;
    short m[3][3];
    short Padd3;
    long t[3];
    struct MATRIX *pMat;
    struct SSEQUENCE *pAnmseq;
    struct SPRITEGp *pSprg;
    struct MSEQUENCE *pMoveseq;
};

struct ESP_WORK {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char Free0;
    unsigned char Free1;
    unsigned short Transx;
    unsigned short Transy;
    char Add_x;
    char Add_y;
    char Add_z;
    unsigned char Free2;
    short Speed_x;
    short Speed_y;
    short Speed_z;
    unsigned short Free3;
    unsigned short Free4;
    unsigned short Free5;
    unsigned short Be_flg;
    unsigned char Wk_no;
    char Padd0;
    unsigned char Id;
    unsigned char Id2;
    unsigned char Type;
    unsigned char Mov_cnt;
    unsigned char Anm_time;
    unsigned char Anm_cnt;
    short DirY;
    short Mov_x;
    short Mov_y;
    short Mov_z;
    unsigned short Tpage;
    short Hot_x;
    short Hot_y;
    short Hot_z;
    unsigned short Clut;
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short Mag;
    short Old_x;
    short Old_y;
    short Old_z;
    short Padd1;
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    short Padd2;
    short m[3][3];
    short Padd3;
    long t[3];
    struct MATRIX *pMat;
    struct SSEQUENCE *pAnmseq;
    struct SPRITEGp *pSprg;
    struct MSEQUENCE *pMoveseq;
};

struct CUTINFO {
    long Radius;
    long P_radius;
    short Addpos;
    short Prad;
    short P_theta;
    short Mrad;
    short M_theta;
    short P_viewp;
    unsigned short Wait_ctr;
    short R_obj;
    short R_ptr;
    short Free;
};

struct DIEDEMO {
    short Addpos;
    unsigned short Rno;
    short Ctr;
    short Free;
    struct RCUT Rcut;
    long Radius;
    short Theta;
    unsigned short Prad;
    long P_radius;
    unsigned char Free2;
    unsigned char S_trans_flg;
    unsigned short Daddpos;
    short Wait_ctr;
    struct CUTINFO *pCutinfo;
};

struct DIESPR {
    unsigned short Rno;
    short Ctr;
    unsigned char Addpos;
    unsigned char Addctr;
    short Ctr2;
    struct POLY_GT4 Pgt4[2][256];
    struct SVECTOR Pos[17][17];
    short Dist[17][17];
    struct POLY_GT4 Blood[3][2][128];
    short Move_start;
    short Free;
};

struct TEX_MOVE_SEQ {
    unsigned char Tbl_no;
    unsigned char Timer;
};

struct JH_TBL {
    unsigned short Point;
    unsigned short Per;
};

struct byte_lh {
    unsigned char h;
    unsigned char low;
};

union WORK_LH {
    unsigned short l;
    struct byte_lh hi;
};

struct JH_HEAD {
    unsigned char Parts0_no;
    unsigned char Parts1_no;
    unsigned short Vn_num;
    struct SVECTOR *p0Vec;
    struct SVECTOR *p0Nor;
    struct SVECTOR *p0Ovec;
    struct SVECTOR *p0Onor;
    struct SVECTOR Parts0_off;
    struct SVECTOR *p1Vec;
    struct SVECTOR *p1Nor;
    struct SVECTOR *p1Ovec;
    struct SVECTOR *p1Onor;
    struct SVECTOR Parts1_off;
    struct JH_TBL *pJh;
};

struct ATTACK_WORK {
    short Off_x;
    short Off_z;
    short R_x;
    short Half_R_z;
};

struct KAGE_WORK9 {
    short Off_x;
    short Off_z;
    short Half_x;
    short Half_z;
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned char Be_flg;
    short Dir_y;
    struct VECTOR *pPos;
    struct KAGE_WORK *pKw_top;
};

struct BOW_HIT_PARTS {
    unsigned char Hit0_parts;
    unsigned char Hit0_ren4;
    unsigned char Hit1_parts;
    unsigned char Hit1_ren4;
    unsigned char Hit2_parts;
    unsigned char Hit2_ren4;
    unsigned char Hit3_parts;
    unsigned char Hit3_ren4;
};

struct ATTACK_WORK3 {
    unsigned char Status;
    unsigned char Ck_kin;
    unsigned char Ck_tyu;
    unsigned char Ck_en;
    short Off0_x;
    short Off0_z;
    short R0_x;
    short Half0_R_z;
    short Off1_x;
    short Off1_z;
    short R1_x;
    short Half1_R_z;
    short Off2_x;
    short Off2_z;
    short R2_x;
    short Half2_R_z;
};

struct ATTACK_WEAPON_EM {
    unsigned long Damage;
    unsigned long SubDamage;
    short Jyo_ue;
    short Jyo_ge;
    short Tyu_ue;
    short Tyu_ge;
    short Ge_ue;
    short Ge_ge;
};

struct ATTACK_WEAPON_TBL {
    struct ATTACK_WORK3 *At_work_top;
    struct TEX_MOVE_SEQ *At_seq_top;
};

struct EM10_FREE {
    unsigned char Walk_no;
    unsigned char Kahan_r0;
    unsigned short Etc_flg;
    unsigned char K_move_no;
    unsigned char K_move_cnt;
    unsigned char K_hokan_flg;
    unsigned char K_timer0;
    short K_dir_y;
    unsigned char Dm_r0;
    char Dm_cnt;
    unsigned long *pK_kage;
    unsigned long Old_r;
    unsigned long Next_r;
    unsigned char Hanare_cnt;
    unsigned char Die_r0;
    short Ground;
    unsigned char Mot_dm;
    unsigned char Rnd_area;
    unsigned short A_timer;
    unsigned char W_timer;
    unsigned char Dam_s;
    unsigned char Fire_c;
    unsigned char Ude_down;
    unsigned char Ude_down_r0;
    unsigned char Ude_flg;
    unsigned char Atk_wait;
    unsigned char unk_27;
    short U_pos_x;
    short U_pos_y;
    short U_pos_z;
};

struct EM21_FREE {
    unsigned char Tmp;
    unsigned char Cnt;
    unsigned char Cnt2;
    unsigned char Cnt3;
    unsigned char Na_cnt;
    unsigned char Sca_cnt;
    unsigned char Obj_cnt;
    unsigned char Idly_flg;
    unsigned char Idly_cnt;
    char Pl_dead_cnt;
    unsigned short Dummy1;
    short Tmp_0;
    short Tmp_1;
    short Tmp_2;
    unsigned short Flg;
    unsigned long Padd1;
    unsigned long Padd2;
    unsigned long Padd3;
    unsigned long Padd4;
};

struct EM20_FREE {
    unsigned char Area_keep;
    unsigned char Jump_flg;
    short Stress;
    unsigned char Spin_flg;
    unsigned char Fix_cnt;
    unsigned char Hit_type;
    unsigned char Blood;
    unsigned char Em_next;
    unsigned char Kage_routine;
    unsigned char Bang_ok;
    unsigned char Combo_flg;
    short Dash_turn;
    unsigned char Kill_ok;
    unsigned char Target_pl;
    short Yori_fx;
    short Yori_fz;
    unsigned char No_hit;
    unsigned char House_flg;
    unsigned char Outside;
    unsigned char No_atck;
    unsigned char Stay;
    unsigned char No_voice;
    unsigned char No_fire;
};

struct EM20_BLOOD_TBL {
    unsigned char Id;
    unsigned char Type;
    unsigned short Dir;
    unsigned short Zoom;
};

struct WEP_BLOOD {
    unsigned char Num;
    unsigned char Ofs_f;
    unsigned char Ofs_b;
    unsigned char Range;
    unsigned char Id;
    unsigned char Type;
    unsigned short Zoom;
};

struct DM_ESP2 {
    short X;
    short Y;
    short Z;
    short Dir_y;
    unsigned short Parts;
    unsigned short Next_flg;
};

struct EM22_FREE {
    unsigned char Wall_dir_new;
    unsigned char Sence_lv;
    unsigned char Tongue_Rno;
    unsigned char Kage_Rno;
    unsigned short Kage_x;
    unsigned short Kage_z;
    struct SCA_DATA *pSca_dat;
    struct SCA_DATA *pDest_wall;
    struct ENEMY_WORK *pTarget;
    unsigned short Attribute;
    unsigned char At_cnt;
    unsigned char Wep_no;
    unsigned char Wall_at;
    unsigned char Wep_bak;
    unsigned char Gun_area;
    unsigned char Dm_eff_rtn;
    short Dest_x;
    short Dest_y;
    short Dest_z;
    short Sca_ofs;
    void (*Dm_eff_func)();
    unsigned char Sa_step;
    char Leap_dx;
    short Leap_dy;
    short Leap_y0;
};

struct EM23_FREE {
    unsigned short Attribute;
    unsigned char Turn_cnt;
    unsigned char Blood_rtn;
    short Def_x;
    short Def_z;
    unsigned long Rno_bak;
    char Mouse_rtn;
    char Turn_flg;
    unsigned char Gget_rtn;
    unsigned char Earthquake_ctr;
    short Mouse_ctr;
    short Neck_ctr;
    unsigned char Stumble_cnt;
    unsigned char Head_rtn;
    unsigned char Dm_timer;
    unsigned char Dm_flg;
    unsigned char Dm_rtn_type;
    unsigned char Dm_eff_rtn;
    unsigned char Roar_cnt;
    unsigned char Rensha_cnt;
    void (*Dm_eff_func)();
    unsigned char Act_wait;
};

struct EM23_ESP {
    short X;
    short Y;
    short Z;
    short Dir_y;
    unsigned long Parts;
};

struct EM25_FREE {
    short at_cnt;
    short Flip;
    short sch_flg;
    short sc_timer;
    unsigned char Foot_flg;
    unsigned char Foot_cnt;
    unsigned char Place;
    unsigned char Jump_flg;
    unsigned char Die_weak;
    unsigned char Kage_routine;
    short Sc_dir;
    struct SCA_DATA *pWall;
    long Down_point;
    unsigned char Wall_pos;
    unsigned char Em_next;
    unsigned char Nowall_cnt;
    unsigned char Rno1_bak;
    unsigned char Rno2_bak;
    unsigned char Rno3_bak;
    unsigned char Cont_flg;
    unsigned char Target_pl;
    unsigned char Foot_se;
    unsigned char No_redie;
    char Hitline;
    unsigned char Spark_cnt;
    unsigned char Dmg_type;
    unsigned char No_fire;
    unsigned char Water_rno;
    unsigned char Float_flg;
    struct ENEMY_WORK *pPartner;
    short Water_ofs_y;
};

struct EM26_FREE {
    struct PLAYER_WORK *pTarget_pl;
    short No_catch_cnt;
    char kasakasarot;
    char Catch_dir;
    unsigned char First_catch;
    unsigned char Atck_flg;
    unsigned char Jump_flg;
    char Chase_rot;
};

struct EM27_FREE {
    short Drf_0;
    short Drf_1;
    short Drf_2;
    short Drf_3;
    short Drf_4;
    short Drf_5;
    short Drf_6;
    short Drf_7;
    short Dir_h;
    short Hajiki;
    unsigned short Etc_flg;
};

struct EM28_FREE {
    unsigned short Ko_timer;
    unsigned short Re_timer;
    unsigned char Kudure_t;
    unsigned char At_timer;
    unsigned short Etc_flg;
    char Ude_life;
    unsigned char Iki_timer;
    char Dm_cnt;
    unsigned char Mg_rout0;
    char Mg_timer0;
    short Mg_dir;
    unsigned char Fire_c;
};

struct EM29_FREE {
    short R;
    short Spd_r;
    short Dest_dir;
    unsigned short Attribute;
    short Dest_x;
    short Dest_y;
    short Dest_z;
    unsigned char Target_no;
    unsigned char Foot_die_flg;
    unsigned char Spark_timer;
};

struct EM2A_FREE {
    unsigned long Rno_bak;
    short Pold_x;
    short Pold_z;
    void (*Dm_eff_func)();
    unsigned short Attribute;
    unsigned short Old_dis;
    unsigned char Dm_eff_rtn;
    unsigned char Dm_wep;
    unsigned char LRpunch_wait;
    unsigned char Cfpunch_wait;
    unsigned char Dm_wait;
    unsigned char Turn_wait;
};

struct EM2B_FREE {
    unsigned long Rno_bak;
    unsigned short Attribute;
    char Breast_Rno;
    char Dm_wep;
    void (*Dm_eff_func)();
    void (*At_eff_func)();
    unsigned char Dm_eff_rtn;
    char At_eff_rtn;
    char At_wait;
    char Old_dir;
    short Pold_x;
    short Pold_z;
    short Bak_x;
    short Bak_z;
    unsigned short Escape_cnt;
    unsigned char Sub_move_flg;
};

struct PARTS_FLY {
    unsigned short Parts_no;
    short Dir_y;
    short Spd;
    short Add;
    short Spd_y;
    short Timer;
    short Cdirspd;
    short Cdiradd;
    short Cflg;
    short Smoke_flg;
};

struct EM2d_FREE {
    short Dir_y;
    long Pos_x;
    long Pos_z;
    short Se_first;
};

struct EM2F_FREE {
    unsigned char Hand_no;
    unsigned char Att;
    short Set_fx;
    short Set_fy;
    short Set_fz;
    short Set_dir;
    unsigned char No_atck;
    unsigned char Act_type;
    short Base_dir;
    short Set_dirz;
    unsigned char On_flg;
    unsigned char Hit_flg;
    unsigned char Col_flg;
    unsigned char Sick_flg;
    unsigned char Set60A;
    unsigned char Rno2_stk;
    unsigned char Rno3_stk;
    unsigned char Em_keep;
    unsigned char No_jh;
};

struct EM2E_FREE {
    unsigned char Target_pl;
    unsigned char Twins_flg;
    unsigned char Nomove_flg;
    unsigned char Atck_type;
    unsigned char Flower_flg;
    unsigned char Dmg_point;
    short Flower_rate;
    unsigned char No_atck;
    unsigned char No_catch;
    unsigned char No_poison;
    unsigned char Stick_cnt;
    unsigned char Em_next;
    unsigned char Hand_req;
    unsigned char Hand_rest;
    unsigned char Req_att;
    short Life_half;
    unsigned char Flower_r0;
    unsigned char Flower_r1;
    unsigned char Flower_free;
    unsigned char Stay;
    unsigned char Rno1_stk;
    unsigned char Rno2_stk;
    unsigned char Rno3_stk;
    unsigned char Rev_flg;
    unsigned char No_rev;
    unsigned char Kage_routine;
    struct ENEMY_WORK *pTg_em;
    unsigned short Die_cnt;
    unsigned char No_atck2[2];
    unsigned char Biri_cnt;
    unsigned char Sick_flg;
    unsigned char Poison_type;
    unsigned char No_fire;
    unsigned char Catch_cnt;
};

struct EM30_FREE {
    unsigned char Dm_timer0;
    unsigned char Dm_cnt;
    unsigned char At_timer;
    unsigned char Nige;
    unsigned short Etc_flg;
    char Iki_timer;
    char Me_timer1;
    unsigned char Me_r_0;
    unsigned char Me_r_1;
    short Me_timer0;
    unsigned char K_timer;
    unsigned char K_seq;
    unsigned char K_zan;
    unsigned char Mg_rout0;
    char Mg_timer0;
    short Mg_dir;
    unsigned char Fire_c;
};

struct EM31_FREE {
    unsigned char Dm_timer0;
    unsigned char Dm_cnt;
    unsigned char At_timer;
    unsigned char plus_life;
    unsigned short Etc_flg;
    char Iki_timer;
    char Me_timer1;
    unsigned char Me_r_0;
    unsigned char Me_r_1;
    short Me_timer0;
    unsigned short life_timer;
    unsigned char Yane_cnt;
    unsigned char Yane_no;
    unsigned char ikaku_num;
    unsigned char Mg_rout0;
    char Mg_timer0;
    short Mg_dir;
    unsigned char Fire_c;
};

struct EM33_FREE {
    unsigned char Status;
    unsigned char Biri_cnt;
    short Em_keep;
    unsigned char No_atck[2];
    unsigned char Rno1_stk;
    unsigned char Rno2_stk;
    unsigned char Rno3_stk;
    unsigned char Jump_flg;
    unsigned char Jump_on;
    unsigned char No_fire;
    unsigned char Turn_on;
    unsigned char Stay;
    short Dmg_stk;
    unsigned char Core_rno0;
    unsigned char Core_rno1;
    unsigned char Core_free;
    unsigned char No_jump;
    unsigned char Heart_rno0;
    unsigned char Heart_stop;
    short Heart_size;
    char Turn_keep;
    unsigned char Turn_rev;
    unsigned char Yure_time;
    unsigned char Yure_type;
    unsigned char No_yoro;
    unsigned char Padd00;
    short Spdx_stk;
    short Spdy_stk;
    short Spdz_stk;
    unsigned char Mg_r0;
    unsigned char Mg_t0;
    short Mg_dir;
};

struct EM34_FREE {
    short Kabe_dir;
    unsigned short Etc_flg;
    unsigned char Dm_timer0;
    unsigned char Dm_cnt;
    unsigned char At_timer;
    unsigned char Kabe_no;
    unsigned char Mg_rout0;
    char Mg_timer0;
    short Mg_dir;
    short Jyu;
    unsigned char Tj_r;
    unsigned char Iki;
    unsigned char Kuchi_r0;
    unsigned char Kuchi_r1;
    short Kuchi_t0;
    short Kuchi_t1;
    char Kuchi_t2;
    char Kuchi_t3;
    short Kubi_dir_z;
    unsigned char J_timer0;
    unsigned char J_timer1;
    unsigned char Kuchi_no;
    unsigned char Kuchi_no1;
    unsigned char Jump_num;
    unsigned char Kin_cnt;
    unsigned short Etc_timer;
    unsigned char Cu_cnt;
    unsigned char Up_cnt;
    unsigned char Atk_wait;
};

struct MEDAMA {
    char Tate;
    char Yoko;
    char Tate_d;
    char Yoko_d;
    short Tate_mv;
    short Yoko_mv;
    short Tate_a;
    short Yoko_a;
    unsigned char *pMe3;
    unsigned char *pMe4;
    unsigned char Parts_no;
    char T_max;
    char T_min;
    char Y_max;
    char Y_min;
};

struct EM36_FREE {
    unsigned char R0;
    unsigned char R1;
    unsigned char R2;
    char T1;
    short T0;
    short T2;
    char T3;
    unsigned char Dm_timer0;
    unsigned char Dm_cnt;
    unsigned char Q0_t;
    unsigned char Q1_t;
    unsigned char Q_timer;
    unsigned short Etc_flg;
    unsigned char Syoku_flg;
    unsigned char Kuchi_at_timer;
};

struct EM37_FREE {
    unsigned char No;
    unsigned char Nemoto_no;
    short Pos_x;
    short Size_x;
    short Px;
    short etc_flg;
    unsigned char Q_timer;
    unsigned char Ex_rtn;
    unsigned short Ex_timer;
};

struct EM3A_FREE {
    unsigned char Target_pl;
    char Wing_free;
    short Fwing_ang;
    short Bwing_ang;
    unsigned char Wroutine_0;
    unsigned char Wroutine_1;
    unsigned char Jump_flg;
    unsigned char Wing_flg;
    unsigned char Fly_type;
    char Turn_rate;
    unsigned char Rno1_stk;
    unsigned char Rno2_stk;
    unsigned char Rno3_stk;
    unsigned char Dmg_set;
    unsigned char Wall_ok;
    unsigned char On_wall;
    unsigned char Catch_ok;
    unsigned char Atck_ok;
    unsigned char No_catch;
    unsigned char Esc_limit;
    unsigned char Dmg_free;
    char Burn_cnt;
    unsigned char Fire_cnt;
    unsigned char Kage_routine;
    unsigned char No_fire;
    unsigned char Biri_cnt;
    short Spdx_stk;
    short Spdy_stk;
    short Spdz_stk;
    unsigned char Old_dmg;
    unsigned char No_snd;
    short Em_keep;
    short Posx_stk;
    short Posz_stk;
    unsigned char Stuck_cnt;
    unsigned char Short_wait;
};

struct SPL_FREE {
    short Dest_x;
    short Dest_z;
    unsigned short Move_flg;
    unsigned short Dest_ll;
    short Sake_dir;
    unsigned char unk_a;
    unsigned char Em_pos_flg;
    short Sake_timer;
    short Back_spd;
    short unk_10;
    unsigned char Wait_timer;
};

struct EM3B_FREE {
    unsigned char Target_pl;
    unsigned char No_set;
    unsigned char Set_cnt;
    unsigned char Ck_cnt;
    unsigned char No_atck;
    unsigned char Em_keep;
    short Keep_x;
    short Keep_z;
    unsigned char Set_max;
    unsigned char Area_type;
    unsigned char Flgset;
    unsigned char Em_next;
};

struct ITEM_MIX_DATA {
    unsigned char Object_item_id;
    unsigned char Mix_type;
    unsigned char Result_item;
    char Mixed_pix_no;
};

struct ITEM_DATA {
    unsigned char Item_max;
    unsigned char Item_attribute;
    unsigned char Item_num_col;
    unsigned char Item_mix_num;
    struct ITEM_MIX_DATA *Item_mix_data;
};

struct STATUS {
    unsigned char Main_rtn;
    unsigned char Sub_rtn0;
    unsigned char Sub_rtn1;
    unsigned char Sub_rtn2;
    unsigned char Sub_rtn3;
    unsigned char Sub_rtn4;
    unsigned char Sub_rtn5;
    unsigned char Sub_rtn6;
    unsigned char Equip_item_no;
    unsigned char Equip_item_no_old;
    unsigned char Equip_item_id;
    unsigned char Equip_item_id_old;
    unsigned char Icursol_main;
    unsigned char Icursol_sub;
    unsigned char Mcursol0;
    unsigned char Mcursol1;
    unsigned char St_type;
    char F_sel_book;
    char F_sel_file;
    unsigned char F_page_no;
    unsigned char Itembox_tpage;
    unsigned char Fread_char;
    unsigned char Exit_flg;
    unsigned char Same_id_work_no;
    unsigned char Using_item_no;
    unsigned char File_flg;
    unsigned char Map_no;
    unsigned char Pl_chenge_flg;
    char Add_cp_x0;
    char Add_cp_y0;
    char X0;
    char Y0;
    char Add_cp_x1;
    char Add_cp_y1;
    char X1;
    char Y1;
    unsigned char Ibox_sel;
    char Ibox_moxe;
    unsigned char Mixed_id;
    unsigned char Mixed_pix_no;
    unsigned char blink_timer0;
    unsigned char blink_sw0;
    unsigned char blink_timer1;
    unsigned char blink_sw1;
    short Machinegun_trg;
    short Goffset_add;
    short F_move_x;
    short F_move_y;
    short Itemlist_pos_x;
    short Itemlist_pos_y;
    short Message_pos_x;
    short Message_pos_y;
    short Status_pos_x;
    short Status_pos_y;
    short Sub_pos_x;
    short Sub_pos_y;
    short Menu0_pos_x;
    short Menu0_pos_y;
    short Menu1_pos_x;
    short Menu1_pos_y;
    short Frame_pos_x;
    short Frame_pos_y;
    short Ibox_pos_x;
    short Ibox_pos_y;
    short Map_pos_x;
    short Map_pos_y;
    short Map_offset_x;
    short Map_offset_y;
    short File_pos_x;
    short File_pos_y;
    short Ecg_x;
    char Recover_type;
    char Ecg_rtn;
    short Heal_x;
    short Cure_y;
    unsigned char Fmodel[5][10][0x110];
    unsigned short Add_life;
    unsigned char Map_view_no;
    unsigned char Equip_set_flg;
    unsigned char Equip_set_no;
    unsigned char Equip_set_id;
};

struct CFILE_INFO {
    unsigned char title[15][22];
    unsigned char num;
    unsigned long total_size;
    unsigned long size[15];
};

struct CFILE_INFO_S {
    unsigned char Pl;
    unsigned char Save_area;
    unsigned short Save_cnt;
};

struct CARD_SAVE_DATA {
    struct _CARD Head;
    struct SAVE_DATA Save_data;
    unsigned char Dummy[276];
};

struct MWORK {
    unsigned char Port;
    unsigned char Cdisp;
    unsigned char Input_wait;
    char Cursor_x;
    unsigned char F_num[16];
    unsigned char Wait_cnt;
    unsigned char Scrl_ofs;
    unsigned char Scrl_disp;
    unsigned char Pad_stop;
    short Bg_kido;
    short Scrl_cnt;
    unsigned long Total_size;
    unsigned long Cursor_old;
    struct RECT Bg_rect;
    struct CFILE_INFO File_info;
    struct CFILE_INFO_S File_info_s[15];
    struct CARD_SAVE_DATA Card;
    unsigned char Save_info[15][128];
};

struct CC_PARTS_WORK {
    unsigned char Cc_ctr;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    struct RECT Cc_dr_rect[2];
    struct OBJ_MODEL_WORK *pOm;
};

struct CC_WORK {
    struct CC_PARTS_WORK Cc_parts[30];
    unsigned short Ccol_old;
    unsigned char Ccol_no;
    unsigned char Ctex_old;
};

struct SP_WORK {
    unsigned short Pos_x;
    unsigned short Pos_y;
    unsigned short W;
    unsigned short H;
    unsigned char U;
    unsigned char V;
    unsigned short Clut;
    unsigned char Pri;
    unsigned char Semi;
    unsigned char Col;
    unsigned char Be_flg;
};

struct COM_WORK {
    unsigned char Cx;
    unsigned char Cy;
    char Kx;
    char Ky;
    unsigned char Con_buf[12][30];
    unsigned char Con_col_buf[12][30];
    unsigned char Disp_wait;
    unsigned char Cursor_disp;
    unsigned char Wait;
    unsigned char Ccol;
    unsigned char nMoji;
    unsigned char Moji_code;
    unsigned char Kcursor_disp;
    char Kcursor_add;
    unsigned char Key_timer;
    unsigned char Cut_no_old;
    unsigned char Key_input_flg;
    unsigned char Keta;
    unsigned long Num;
    unsigned char In_buf[17];
    unsigned char *pMess_start;
    unsigned char *pMess;
    struct SP_WORK Sp_work[364];
    struct SPRT Packet[2][364];
    struct LINE_F2 Line_work[2][4];
};

typedef unsigned short ushort;

typedef struct MATRIX MATRIX;

typedef struct VECTOR VECTOR;

typedef struct SVECTOR SVECTOR;

typedef struct RECT RECT;

typedef struct POLY_F3 POLY_F3;

typedef struct POLY_FT4 POLY_FT4;

typedef struct POLY_GT3 POLY_GT3;

typedef struct POLY_GT4 POLY_GT4;

typedef struct LINE_F2 LINE_F2;

typedef struct SPRT SPRT;

typedef struct SPRT_8 SPRT_8;

typedef struct DR_MODE DR_MODE;

typedef struct TIM_IMAGE TIM_IMAGE;

typedef struct AT_DATA AT_DATA;

typedef struct SCA_DATA SCA_DATA;

typedef struct ITEM_WORK ITEM_WORK;

typedef struct MODEL_WORK MODEL_WORK;

typedef struct KAGE_WORK KAGE_WORK;
typedef struct SA_ENT SA_ENT;
typedef struct SA_HEAD SA_HEAD;
typedef struct GFX_FT4 GFX_FT4;

typedef struct SUB_LIGHT SUB_LIGHT;
typedef struct SUB_LIGHTS SUB_LIGHTS;
typedef struct MODEL_GFX MODEL_GFX;
typedef struct PARTS_W PARTS_W;

typedef struct PARTS_BOMB_FREE_WORK PARTS_BOMB_FREE_WORK;
typedef struct PARTS_BOW_FREE_WORK PARTS_BOW_FREE_WORK;
typedef struct PARTS_NECK_FREE_WORK PARTS_NECK_FREE_WORK;
typedef struct PARTS_RYU_FREE_WORK PARTS_RYU_FREE_WORK;
typedef struct PARTS_COLOR_CH_FREE_WORK PARTS_COLOR_CH_FREE_WORK;
typedef struct PARTS_KAMI_FREE_WORK PARTS_KAMI_FREE_WORK;
typedef struct EM28_P_FREE EM28_P_FREE;

typedef struct OM_PARTS_WORK OM_PARTS_WORK;

typedef struct OBJ_MODEL_WORK OBJ_MODEL_WORK;

typedef struct PLAYER_WORK PLAYER_WORK;

typedef struct DOOR_WORK DOOR_WORK;
typedef struct ENEMY_WORK ENEMY_WORK;

typedef struct VCUT VCUT;

typedef struct RCUT RCUT;

typedef struct LIGHT_CUT_DATA LIGHT_CUT_DATA;

typedef struct MODEL_LINK_INFO MODEL_LINK_INFO;

typedef struct ROOM_WORK ROOM_WORK;

typedef struct SCE_AOT SCE_AOT;

typedef struct IN_DOOR_WORK IN_DOOR_WORK;

typedef struct _CARD _CARD;

typedef struct EM_BIN_INFO EM_BIN_INFO;

typedef struct SAVE_DATA SAVE_DATA;

typedef struct GLOBAL GLOBAL;
typedef struct GEOM GEOM;
typedef struct {
    unsigned char Pad[0x19A78];
    unsigned long Room_flg;
} G_ROOM_FLG;

typedef struct MAIN MAIN;
typedef struct FADE FADE;

typedef struct DslLOC DslLOC;

typedef struct DslFILTER DslFILTER;

typedef struct DslATV DslATV;

typedef struct CD CD;

typedef struct MODE MODE;

typedef struct CNF_SPR CNF_SPR;

typedef struct GAME GAME;

typedef struct MOJIDISP MOJIDISP;

typedef struct SCE_TASK SCE_TASK;

typedef struct SCENARIO SCENARIO;

typedef struct SSEQUENCE SSEQUENCE;

typedef struct SPRITEGp SPRITEGp;

typedef struct MSEQUENCE MSEQUENCE;

typedef struct ESPECT_BASE ESPECT_BASE;
typedef struct ESP_WORK ESP_WORK;

typedef struct CUTINFO CUTINFO;

typedef struct DIEDEMO DIEDEMO;

typedef struct JOINT_P JOINT_P;
typedef struct DIESPR DIESPR;

typedef struct TEX_MOVE_SEQ TEX_MOVE_SEQ;

typedef struct JH_TBL JH_TBL;

typedef struct JH_HEAD JH_HEAD;

typedef union WORK_LH WORK_LH;

typedef struct ATTACK_WORK ATTACK_WORK;
typedef struct ATTACK_WORK3 ATTACK_WORK3;
typedef struct BOW_HIT_PARTS BOW_HIT_PARTS;
typedef struct KAGE_WORK9 KAGE_WORK9;

typedef struct ATTACK_WEAPON_EM ATTACK_WEAPON_EM;
typedef struct ATTACK_WEAPON_TBL ATTACK_WEAPON_TBL;

typedef struct EM10_FREE EM10_FREE;
typedef struct EM21_FREE EM21_FREE;
typedef struct EM20_FREE EM20_FREE;

typedef struct EM20_BLOOD_TBL EM20_BLOOD_TBL;

typedef struct WEP_BLOOD WEP_BLOOD;

typedef struct DM_ESP2 DM_ESP2;

typedef struct EM22_FREE EM22_FREE;

typedef struct EM23_FREE EM23_FREE;

typedef struct EM23_ESP EM23_ESP;

typedef struct EM25_FREE EM25_FREE;

typedef struct EM26_FREE EM26_FREE;

typedef struct EM27_FREE EM27_FREE;

typedef struct EM28_FREE EM28_FREE;

typedef struct EM29_FREE EM29_FREE;

typedef struct EM2A_FREE EM2A_FREE;

typedef struct EM23_ESP DM_ESP;

typedef struct EM2B_FREE EM2B_FREE;

typedef struct PARTS_FLY PARTS_FLY;

typedef struct EM2d_FREE EM2d_FREE;

typedef struct EM2F_FREE EM2F_FREE;

typedef struct EM2E_FREE EM2E_FREE;

typedef struct EM30_FREE EM30_FREE;

typedef struct EM31_FREE EM31_FREE;

typedef struct EM33_FREE EM33_FREE;

typedef struct EM34_FREE EM34_FREE;

typedef struct MEDAMA MEDAMA;

typedef struct EM36_FREE EM36_FREE;

typedef struct EM37_FREE EM37_FREE;

typedef struct EM3A_FREE EM3A_FREE;
typedef struct SPL_FREE SPL_FREE;

typedef struct EM3B_FREE EM3B_FREE;

typedef struct ITEM_MIX_DATA ITEM_MIX_DATA;

typedef struct ITEM_DATA ITEM_DATA;

typedef struct STATUS STATUS;

typedef struct CFILE_INFO CFILE_INFO;

typedef struct CFILE_INFO_S CFILE_INFO_S;

typedef struct CARD_SAVE_DATA CARD_SAVE_DATA;

typedef struct MWORK MWORK;

typedef struct CC_PARTS_WORK CC_PARTS_WORK;

typedef struct CC_WORK CC_WORK;

typedef struct SP_WORK SP_WORK;

typedef struct COM_WORK COM_WORK;

struct SND_BGM {
    unsigned char State;
    unsigned char Stop;
    char Seq;
    short L;
    short R;
};
typedef struct SND_BGM SND_BGM;

typedef struct BLOOD_DATA {
  short Pos_x;
  short Pos_y;
  short Pos_z;
  short Parts_no;
} BLOOD_DATA;

typedef struct {
    unsigned char Esp_buf[0x3000];
    unsigned char Snd_door_bank[0x100];
    unsigned char Snd_arms_bank[0x110];
    unsigned char Snd_core_bank[0x100];
    unsigned char Snd_enem_bank[0xF0];
    unsigned char Bgm_seq0[0x6000];
    unsigned char Bgm_seq1[0x3000];
    unsigned char Bgm_seq2[0x3000];
    unsigned char Font_tex[0x8400];
    unsigned char Pl_model[0x24000];
    unsigned char Scr[0x20800];
} WORK_BUF;

typedef struct {
  short x;
  short y;
  short z;
  short f;
  uchar u[4];
  char nx;
  char ny;
  char nz;
  uchar a;
} VTX16;

typedef struct {
  uchar Prim[4];
  uchar Env[4];
  long Tex_no;
} MDL_COL;

typedef struct {
  VTX16 *pVtx;
  void *pDl;
  MDL_COL *pCol;
  short Vtx;
  short Num;
} MDL_SUB;

typedef struct {
  long Num;
  MDL_SUB *pSub;
  MDL_SUB *pSub2;
  void *unk_c;
} MDL_ENT;

typedef struct {
  short Ver;
  short Mapped;
  long Num;
  MDL_ENT *pEnt;
  void *unk_c;
  ulong *pReloc;
  long Reloc_num;
} MDL_GRP;

#endif
