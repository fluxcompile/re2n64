#ifndef BLOCK0_SCE_H
#define BLOCK0_SCE_H

#define MEMB_BE_FLG_LO 0
#define MEMB_BE_FLG_HI 1
#define MEMB_ROUTINE_0 2
#define MEMB_ROUTINE_1 3
#define MEMB_ROUTINE_2 4
#define MEMB_ROUTINE_3 5
#define MEMB_ID 6
#define MEMB_TYPE 7
#define MEMB_AT_OBJ_NO 8
#define MEMB_AT_SCE_NO 9
#define MEMB_ATTRIBUTE 10
#define MEMB_POS_X 11
#define MEMB_POS_Y 12
#define MEMB_POS_Z 13
#define MEMB_CDIR_X 14
#define MEMB_CDIR_Y 15
#define MEMB_CDIR_Z 16
#define MEMB_NFLOOR 17
#define MEMB_STATUS_FLG 18
#define MEMB_GROUND 19
#define MEMB_DEST_X 20
#define MEMB_DEST_Z 21
#define MEMB_SCE_FLG 22
#define MEMB_SCE_FREE0 23
#define MEMB_SCE_FREE1 24
#define MEMB_SCE_FREE2 25
#define MEMB_SCE_FREE3 26
#define MEMB_SPD_X_BYTE 27
#define MEMB_SPD_X 28
#define MEMB_SPD_Y 29
#define MEMB_SPD_Z 30
#define MEMB_HOKAN_FLG 31
#define MEMB_ATD_OFS_X 32
#define MEMB_ATD_OFS_Y 33
#define MEMB_ATD_OFS_Z 34
#define MEMB_ATD_AT_W 35
#define MEMB_ATD_AT_H 36
#define MEMB_ATD_AT_D 37
#define MEMB_PARTS0_POS_Y 38
#define MEMB_SCA_OLD_X 39
#define MEMB_SCA_OLD_Z 40
#define MEMB_FREE_0 41
#define MEMB_FREE_1 42
#define MEMB_DAMAGE_CNT 43

#define SCE_WK_NONE 0
#define SCE_WK_PLAYER 1
#define SCE_WK_PARTNER 2
#define SCE_WK_ENEMY 3
#define SCE_WK_OBJECT 4
#define SCE_WK_DOOR 5
#define SCE_WK_PARTS 0x80

#define SCE_SUPER_NONE 0x00
#define SCE_SUPER_PLAYER 0x40
#define SCE_SUPER_ENEMY 0x80
#define SCE_SUPER_OBJECT 0xc0
#define SCE_SUPER_PART_FLG 0x80

#define SCE_TYPE_ROOM 0
#define SCE_TYPE_DOOR 1

#define SCE_TASK_FREE 2
#define SCE_TASK_NUM 10
#define SCE_TASK_DOOR 10
#define SCE_TASK_MAX 14

#define AOT_ID_NOTHING 0
#define AOT_ID_DOOR 1
#define AOT_ID_ITEM 2
#define AOT_ID_NORMAL 3
#define AOT_ID_MESSAGE 4
#define AOT_ID_EVENT 5
#define AOT_ID_FLG_CHG 6
#define AOT_ID_WATER 7
#define AOT_ID_MOVE 8
#define AOT_ID_SAVE 9
#define AOT_ID_ITEMBOX 10
#define AOT_ID_DAMAGE 11
#define AOT_ID_STATUS 12
#define AOT_ID_HIKIDASHI 13
#define AOT_ID_WINDOWS 14

#define SAT_PLAYER 0x01
#define SAT_ENEMY 0x02
#define SAT_OBJECT 0x04
#define SAT_PARTNER 0x08
#define SAT_ACTION 0x10
#define SAT_FRONT 0x20
#define SAT_UNDER 0x40
#define SAT_4P 0x80

#define SAT_FLOOR_ANY 0x80

#define SAT_SUPER_ON 0x80
#define SAT_SUPER_ENEMY 0x40

#define SCE_CMP_EQ 0
#define SCE_CMP_GT 1
#define SCE_CMP_GE 2
#define SCE_CMP_LT 3
#define SCE_CMP_LE 4
#define SCE_CMP_NE 5
#define SCE_CMP_AND 6

#define SCE_CALC_ADD 0
#define SCE_CALC_SUB 1
#define SCE_CALC_MUL 2
#define SCE_CALC_DIV 3
#define SCE_CALC_MOD 4
#define SCE_CALC_OR 5
#define SCE_CALC_AND 6
#define SCE_CALC_XOR 7
#define SCE_CALC_NOT 8
#define SCE_CALC_SHL 9
#define SCE_CALC_SHR 10
#define SCE_CALC_SAR 11

#endif
