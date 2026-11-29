#ifndef BLOCK3_MEM_CARD_H
#define BLOCK3_MEM_CARD_H

enum {
  SLOT_CHECK,
  USE_CARD,
  SEL_SLOT,
  ERR_MESS,
  NOW_CHECKING,
  CARD_CHECK,
  FILE_SEL,
  READY,
  SAVE,
  SAVE_DEMO,
  LOAD,
  LOAD2,
  FORMAT_CHECK,
  FORMAT,
  ERR_MESS2,
  OVERWRITE,
  SCRL_UP,
  SCRL_DOWN,
  PAGE_CHANGE,
  FILE_CANCEL,
  EXIT_CHECK,
};

enum {
  CMOJI_00,
  CMOJI_01,
  CMOJI_02,
  CMOJI_03,
  CMOJI_04,
  CMOJI_05,
  CMOJI_06,
  CMOJI_07,
  CMOJI_08,
  CMOJI_09,
  CMOJI_10,
  CMOJI_11,
  CMOJI_12,
  CMOJI_13,
  CMOJI_14,
  CMOJI_15,
  CMOJI_16,
  CMOJI_17,
  CMOJI_18,
  CMOJI_19,
  EMESS_0,
  EMESS_1,
  EMESS_2,
  EMESS_3,
  EMESS_4,
  EMESS_5,
  EMESS_6,
  EMESS_7,
  EMESS_8,
  EMESS_9,
  MESS_LEON,
  MESS_CLAIRE,
  MESS_LEON_R,
  MESS_CLAIRE_R,
  MESS_SPY,
  MESS_TOFU,
  MESS_SAVE_CNT,
  AREA_0,
  AREA_1,
  AREA_2,
  AREA_3,
  AREA_4,
  AREA_5,
  AREA_6,
  AREA_7,
  AREA_8,
  AREA_9,
  AREA_10,
  AREA_11,
  AREA_12,
  AREA_13,
  AREA_14,
  AREA_15,
  AREA_16,
  AREA_17,
};

#define CARD_ERR_FORMAT_FAIL 0
#define CARD_ERR_ACCESS 1
#define CARD_ERR_FULL 2
#define CARD_ERR_NO_FILE 3
#define CARD_ERR_NO_CARD 4
#define CARD_ERR_SAVE_FAIL 5
#define CARD_ERR_LOAD_FAIL 6
#define CARD_ERR_CLAIRE_DATA 7
#define CARD_ERR_LEON_DATA 8
#define CARD_ERR_UNFORMATTED 9

extern MWORK *pMwork;

extern uchar card_mes_data[748];

extern ushort card_mes_ofs[55];

extern uchar Save_area[18][29];

void Mem_card(void);

void Card_access(void);

void Cardaccess_init(void);

void Cardaccess_exit(ulong Mode);

void Cursor_disp(ulong X, ulong Y);

void Search_f_num(uchar *F_num);

ulong Wslot_check(void);

void Save_push(void);

void Clear_event(void);

void Clear_event2(void);

ulong Card_check(ulong Port);

ulong Card_format(uchar Port);

ulong Get_card_event(void);

#endif
