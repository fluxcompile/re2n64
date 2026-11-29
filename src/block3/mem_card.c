#include "common/common.h"
#include "block3/mem_card.h"
#include "block0/pak.h"
#include "block0/n64gfx.h"

typedef struct {
  long Chan;
  long *pResult;
  void *pQueue;
} PAK_ARG;

extern char Prop_tbl[];
typedef struct {
  ulong File_size;
  ulong Game_code;
  ushort Company_code;
  char Ext_name[4];
  char Game_name[16];
} PAK_NOTE;

typedef struct {
  long Chan;
  long *pResult;
  long Stat[16];
  PAK_NOTE Note[16];
  void *pQueue;
} PAK_LOAD_ARG;

typedef struct {
  ulong Crc;
  uchar Data[0x820];
} B3_ENT;

typedef struct {
  ulong Magic;
  ulong Flg;
  B3_ENT Ent[15];
} B3_SRAM;

typedef struct {
  ushort pad;
  ushort Button;
} PAD_ENT;

typedef struct {
  ulong Size;
  PAD_ENT *pData;
  volatile ulong Wr;
  volatile ulong Rd;
} PAD_RING;

typedef struct {
  PAD_RING *pRing;
} PAD_DEV;

extern PAK_MSG Pak_req;
extern PAK_ARG Pak_init_arg;
extern PAK_LOAD_ARG Pak_load_arg;
extern PAK_NOTE Pak_load_note[];
extern B3_SRAM Sram_buf;
extern long Pak_use_flg;
extern long Sram_use_flg;
extern long Sram_fresh_flg;
extern long No_death, Mugen_cheat, Dbg_retrace_flg, Dbg_info_flg;
long Sram_open(void *p);
long Sram_check(void *p);
ulong Checksum16(void *p, long n);
void *Pad_cont_get(long a, ulong n);

ulong Card_read(void *Head, uchar *Name, ulong Magic0, ulong Magic1, ulong Cap, ulong Offset);
ulong Card_format_check(ulong Port);
ulong Card_mes_center(ulong No);
ulong Card_mes_width(ulong No);
/* Card_search and Card_read take two extra words, 0xFEED and 0xDEADBEEF */
void Card_search(ulong Port, CFILE_INFO *Buff, ushort Magic0, ulong Magic1);
ulong Card_check(ulong Port);

typedef struct {
  ulong Tag;
  uchar r, g, b, a;
  short x, y, w, h;
} CARD_BOX;

typedef struct {
  long Chan;
  long *pResult;
  ulong Offset;
  long Mode;
  long File_no;
  PAK_NOTE Note;
  void *pBuf;
  void *pQueue;
} PAK_RW_ARG;

typedef struct { _CARD Head; SAVE_DATA Save_data; } CARD_BODY;

extern uchar Mcard[];

ulong Check_card(uchar *F_num);
void Card_mess_make(uchar *Mess, SAVE_DATA *Save_data, uchar Cursor);
ulong Card_write(_CARD *Head, uchar Port, uchar *Name, ushort Magic0, ulong Magic1, uchar *Title, ulong Cap);
ulong Card_pull_check(ulong Port);
void Mess_disp(ulong Mes, ulong Flg, ulong Cur, ulong Err);
void Load_pop(void);
void Save_push(void);

#define SLOT_PRINT(xexpr, pM, attr) \
  { long Xs = xexpr; ulong Ys = i * 20 + 56; Mess_print(Xs, pMw->Scrl_cnt + Ys, pM, attr); }
/* the save line's text after the name column: the two widths are read before either is used */
#define SLOT_PRINT_RIGHT(pM, attr) { \
    ulong W0 = Card_mes_width(MESS_CLAIRE_R); \
    ulong W1 = Card_mes_width(MESS_CLAIRE_R); \
    long Xs = (104 - (short)W0) / 2; \
    long Wd = (short)W1 + 37; \
    Xs += Wd; \
    { long Sc = pMw->Scrl_cnt; ulong Ys = i * 20 + 56; Mess_print(Xs, Sc + Ys, pM, attr); } }

#define MES(n) (card_mes_data + card_mes_ofs[n])
#define CARD_X ((104 - (short)Card_mes_width(MESS_CLAIRE_R)) / 2)
#define MB(p, n) (((uchar *)&(p)->Total_size)[n])

static inline ulong Ring_count(PAD_RING *q) {
  ulong r = q->Rd;
  ulong w = q->Wr;

  if (r == w) {
    return 0;
  }
  if (w < r) {
    return r - w;
  }
  return q->Size - (w - r);
}

static inline PAD_ENT *Ring_at(PAD_RING *q, ulong k) {
  ulong i = q->Rd;
  ulong n;

  if (i < k) {
    n = q->Size - (k - i);
  } else {
    n = i - k;
  }
  return q->pData + n;
}

static inline PAD_ENT *Pad_prev(PAD_DEV *p) {
  PAD_RING *q = p->pRing;
  ulong c = Ring_count(q);
  PAD_ENT *e = 0;

  if (c) {
    e = Ring_at(q, 2);
  }
  return e;
}

static inline PAD_ENT *Pad_cur(PAD_DEV *p) {
  PAD_RING *q = p->pRing;
  ulong c = Ring_count(q);

  return Ring_at(q, 1);
}

static inline ushort Pad_btn(PAD_ENT *e, ulong Mask) {
  return e ? e->Button & Mask : 0;
}

static inline ulong Pad_trg(PAD_DEV *p, ulong Mask) {
  ulong r = 0;

  if (!Pad_btn(Pad_prev(p), Mask)) {
    if (Pad_btn(Pad_cur(p), Mask)) {
      r = 1;
    }
  }
  return r != 0;
}

static inline ulong Pad_any(PAD_DEV *p) {
  ulong r = 0;

  if (Pad_trg(p, U_JPAD) || Pad_trg(p, D_JPAD) || Pad_trg(p, L_JPAD) || Pad_trg(p, R_JPAD) || Pad_trg(p, L_TRIG)
      || Pad_trg(p, R_TRIG) || Pad_trg(p, U_CBUTTONS) || Pad_trg(p, R_CBUTTONS) || Pad_trg(p, L_CBUTTONS)
      || Pad_trg(p, D_CBUTTONS)) {
    r = 1;
  }
  return r;
}

/* the messages, by card_mes_ofs: the game font is ASCII - 0x24 for letters and digits, with 0x00 for a space and
 * 0xFE to end */
uchar card_mes_data[748] = {
  0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00,  /* 0: Do not save */
  0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x48, 0x4B, 0x3D, 0x40, 0xFE, 0x00,  /* 1: Do not load */
  0x2F, 0x3D, 0x52, 0x41, 0x40, 0x00, 0x43, 0x3D, 0x49, 0x41, 0x4F, 0xFE, 0x00,  /* 2: Saved games */
  0x2F, 0x3D, 0x52, 0x41, 0x40, 0x00, 0x43, 0x3D, 0x49, 0x41, 0x4F, 0xFE, 0x00,  /* 3: Saved games */
  0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0xFE, 0x00,  /* 4: Do not */
  0x2F, 0x3D, 0x52, 0x41, 0x00, 0x4B, 0x4A, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0x00, 0x0D,
  0x00, 0x4B, 0x4E, 0x00, 0x0E, 0xFE, 0x00,  /* 5: Save on card 1 or 2 */
  0x28, 0x4B, 0x3D, 0x40, 0x00, 0x42, 0x4E, 0x4B, 0x49, 0x00, 0x3F, 0x3D, 0x4E, 0x40,
  0x00, 0x0D, 0x00, 0x4B, 0x4E, 0x00, 0x0E, 0xFE, 0x00,  /* 6: Load from card 1 or 2 */
  0x00, 0xFE, 0x00,  /* 7:   */
  0x2B, 0x52, 0x41, 0x4E, 0x53, 0x4E, 0x45, 0x50, 0x41, 0x1B, 0xFE, 0x00,  /* 8: Overwrite? */
  0x35, 0x41, 0x4F, 0xFE, 0x00,  /* 9: Yes */
  0x2A, 0x4B, 0xFE, 0x00,  /* 10: No */
  0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x45, 0x4F, 0x00,
  0x4E, 0x41, 0x4D, 0x51, 0x45, 0x4E, 0x41, 0x40, 0xFE, 0x00,  /* 11: Formatting is required */
  0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x00, 0x50, 0x44, 0x45, 0x4F, 0x00, 0x3F, 0x3D, 0x4E,
  0x40, 0xFE, 0x00,  /* 12: Format this card */
  0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x42, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x00,
  0x50, 0x44, 0x45, 0x4F, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE, 0x00,  /* 13: Do not format this card */
  0x30, 0x4E, 0x55, 0x00, 0x1D, 0x43, 0x3D, 0x45, 0x4A, 0x1B, 0xFE, 0x00,  /* 14: Try Again? */
  0x20, 0x4B, 0x4A, 0x3A, 0x50, 0x00, 0x50, 0x4E, 0x55, 0x00, 0x1D, 0x43, 0x3D, 0x45, 0x4A,
  0x1B, 0xFE, 0x00,  /* 15: Don't try Again? */
  0x00, 0xFE, 0x00,  /* 16:   */
  0x2A, 0x4B, 0x00, 0x20, 0x3D, 0x50, 0x3D, 0xFE, 0x00,  /* 17: No Data */
  0x1D, 0x4E, 0x41, 0x00, 0x55, 0x4B, 0x51, 0x00, 0x4F, 0x51, 0x4E, 0x41, 0x00, 0x50,
  0x4B, 0x00, 0x41, 0x54, 0x45, 0x50, 0xFE, 0x00,  /* 18: Are you sure to exit */
  0x53, 0x45, 0x50, 0x44, 0x4B, 0x51, 0x50, 0x00, 0x4F, 0x3D, 0x52, 0x45, 0x4A, 0x43, 0x1B,
  0xFE, 0x00,  /* 19: without saving? */
  0x22, 0x3D, 0x45, 0x48, 0x41, 0x40, 0x00, 0x50, 0x4B, 0x00, 0x42, 0x4B, 0x4E,
  0x49, 0x3D, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE,
  0x00,  /* 20: Failed to format the card */
  0x1D, 0x3F, 0x3F, 0x41, 0x4F, 0x4F, 0x00, 0x41, 0x4E, 0x4E, 0x4B, 0x4E, 0xFE, 0x00,  /* 21: Access error */
  0x2A, 0x4B, 0x00, 0x41, 0x49, 0x4C, 0x50, 0x55, 0x00, 0x3E, 0x48, 0x4B, 0x3F, 0x47, 0xFE,
  0x00,  /* 22: No empty block */
  0x30, 0x44, 0x41, 0x4E, 0x41, 0x00, 0x3D, 0x4E, 0x41, 0x00, 0x4A, 0x4B, 0x00, 0x42,
  0x45, 0x48, 0x41, 0x4F, 0xFE, 0x00,  /* 23: There are no files */
  0x1D, 0x3F, 0x3F, 0x41, 0x4F, 0x4F, 0x00, 0x41, 0x4E, 0x4E, 0x4B, 0x4E, 0xFE, 0x00,  /* 24: Access error */
  0x22, 0x3D, 0x45, 0x48, 0x00, 0x45, 0x4A, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00,  /* 25: Fail in save */
  0x22, 0x3D, 0x45, 0x48, 0x00, 0x45, 0x4A, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00,  /* 26: Fail in save */
  0x30, 0x44, 0x45, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0x00, 0x45, 0x4F, 0x00,
  0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x3A, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D,
  0xFE, 0x00,  /* 27: This data is Claire's data */
  0x30, 0x44, 0x45, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0x00, 0x45, 0x4F, 0x00,
  0x28, 0x41, 0x4B, 0x4A, 0x3A, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00,  /* 28: This data is Leon's data */
  0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x45, 0x4F, 0x00,
  0x4E, 0x41, 0x4D, 0x51, 0x45, 0x4E, 0x41, 0x40, 0xFE, 0x00,  /* 29: Formatting is required */
  0x28, 0x41, 0x4B, 0x4A, 0x1D, 0x00, 0x00, 0xFE, 0x00,  /* 30: LeonA   */
  0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x1D, 0xFE, 0x00,  /* 31: ClaireA */
  0x28, 0x41, 0x4B, 0x4A, 0x1E, 0x00, 0x00, 0xFE, 0x00,  /* 32: LeonB   */
  0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x1E, 0xFE, 0x00,  /* 33: ClaireB */
  0x24, 0x51, 0x4A, 0x47, 0x00, 0x00, 0x00, 0xFE, 0x00,  /* 34: Hunk    */
  0x30, 0x4B, 0x42, 0x51, 0x00, 0x00, 0x00, 0xFE, 0x00,  /* 35: Tofu    */
  0x38, 0x0C, 0x0C, 0x38,  /* 36: /00/ */
  0x33, 0x3D, 0x45, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00,  /* 37: Waiting Room */
  0x24, 0x3D, 0x48, 0x48, 0xFE, 0x00,  /* 38: Hall */
  0x20, 0x3D, 0x4E, 0x47, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00,  /* 39: Dark Room */
  0x2F, 0x50, 0x4B, 0x4E, 0x41, 0x4E, 0x4B, 0x4B, 0x49, 0x00, 0x28, 0xFE, 0x00,  /* 40: Storeroom L */
  0x2F, 0x50, 0x4B, 0x4E, 0x41, 0x4E, 0x4B, 0x4B, 0x49, 0x00, 0x2E, 0xFE, 0x00,  /* 41: Storeroom R */
  0x1F, 0x4B, 0x4A, 0x50, 0x4E, 0x4B, 0x48, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0x0D, 0xFE, 0x00,  /* 42: Control Room1 */
  0x1F, 0x4B, 0x4A, 0x50, 0x4E, 0x4B, 0x48, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0x0E, 0xFE, 0x00,  /* 43: Control Room2 */
  0x33, 0x3D, 0x50, 0x41, 0x4E, 0x00, 0x2C, 0x4B, 0x4B, 0x48, 0xFE, 0x00,  /* 44: Water Pool */
  0x22, 0x3D, 0x3F, 0x50, 0x4B, 0x4E, 0x55, 0xFE, 0x00,  /* 45: Factory */
  0x2C, 0x51, 0x49, 0x4C, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00,  /* 46: Pump Room */
  0x2F, 0x41, 0x3F, 0x51, 0x4E, 0x45, 0x50, 0x55, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00,  /* 47: Security Room */
  0x29, 0x4B, 0x4A, 0x45, 0x50, 0x4B, 0x4E, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00,  /* 48: Monitor Room */
  0x23, 0x51, 0x4A, 0x00, 0x2F, 0x44, 0x4B, 0x4C, 0xFE, 0x00,  /* 49: Gun Shop */
  0x1F, 0x3D, 0x3E, 0x45, 0x4A, 0xFE, 0x00,  /* 50: Cabin */
  0x30, 0x4E, 0x3D, 0x45, 0x4A, 0xFE, 0x00,  /* 51: Train */
  0x2F, 0x3F, 0x41, 0x4A, 0x3D, 0x4E, 0x45, 0x4B, 0x00, 0x0D, 0x4F, 0x50, 0xFE, 0x00,  /* 52: Scenario 1st */
  0x2F, 0x3F, 0x41, 0x4A, 0x3D, 0x4E, 0x45, 0x4B, 0x00, 0x0E, 0x4A, 0x40, 0xFE, 0x00,  /* 53: Scenario 2nd */
  0x10, 0x50, 0x44, 0x00, 0x2F, 0x51, 0x4E, 0x52, 0x45, 0x52, 0x4B, 0x4E, 0xFE,  /* 54: 4th Survivor */
};

ushort card_mes_ofs[55] = {
  0, 13, 26, 39, 52, 60, 81, 104, 107, 119,
  124, 128, 152, 170, 195, 207, 225, 228, 237, 259,
  276, 303, 317, 333, 353, 367, 381, 395, 423, 449,
  473, 482, 491, 500, 509, 518, 527, 531, 545, 551,
  562, 575, 588, 603, 618, 630, 639, 650, 665, 679,
  689, 696, 703, 717, 731
};

uchar Input_wait_tbl[36] = {
  0x0A, 0x10, 0x0C, 0x12, 0x0C, 0x0F, 0x0B, 0x0D, 0x14, 0x13, 0x0D, 0x0C, 0x12, 0x10, 0x11, 0x13, 0x0E, 0x12, 0x0E,
  0x12, 0x0C, 0x14, 0x0E, 0x12, 0x10, 0x11, 0x13, 0x0E, 0x12, 0x0E, 0x12, 0x0C, 0x14, 0x0E, 0x00, 0x00
};

MWORK *pMwork = (MWORK *)Mcard;

/* the save rooms, 27 bytes of full-width Shift-JIS each */
uchar Save_area[18][29] = {
  {0x82, 0x76, 0x82, 0x81, 0x82, 0x89, 0x82, 0x94, 0x82, 0x89, 0x82, 0x8E, 0x82, 0x87, 0x81, 0x40,
   0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｗａｉｔｉｎｇ　Ｒｏｏｍ　 */
  {0x82, 0x67, 0x82, 0x81, 0x82, 0x8C, 0x82, 0x8C, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
   0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｈａｌｌ　　　　　　　　　 */
  {0x82, 0x63, 0x82, 0x81, 0x82, 0x92, 0x82, 0x8B, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F,
   0x82, 0x8D, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｄａｒｋ　Ｒｏｏｍ　　　　 */
  {0x82, 0x72, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8F,
   0x82, 0x8D, 0x81, 0x40, 0x82, 0x6B, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｓｔｏｒｅｒｏｏｍ　Ｌ　　 */
  {0x82, 0x72, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8F,
   0x82, 0x8D, 0x81, 0x40, 0x82, 0x71, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｓｔｏｒｅｒｏｏｍ　Ｒ　　 */
  {0x82, 0x62, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40,
   0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x82, 0x50, 0x00, 0x00, 0x00},  /* Ｃｏｎｔｒｏｌ　Ｒｏｏｍ１ */
  {0x82, 0x62, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40,
   0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x82, 0x51, 0x00, 0x00, 0x00},  /* Ｃｏｎｔｒｏｌ　Ｒｏｏｍ２ */
  {0x82, 0x76, 0x82, 0x81, 0x82, 0x94, 0x82, 0x85, 0x82, 0x92, 0x81, 0x40, 0x82, 0x6F, 0x82, 0x8F,
   0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｗａｔｅｒ　Ｐｏｏｌ　　　 */
  {0x82, 0x65, 0x82, 0x81, 0x82, 0x83, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x99, 0x81, 0x40,
   0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｆａｃｔｏｒｙ　　　　　　 */
  {0x82, 0x6F, 0x82, 0x95, 0x82, 0x8D, 0x82, 0x90, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F,
   0x82, 0x8D, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｐｕｍｐ　Ｒｏｏｍ　　　　 */
  {0x82, 0x72, 0x82, 0x85, 0x82, 0x83, 0x82, 0x95, 0x82, 0x92, 0x82, 0x89, 0x82, 0x94, 0x82, 0x99,
   0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x00, 0x00, 0x00},  /* Ｓｅｃｕｒｉｔｙ　Ｒｏｏｍ */
  {0x82, 0x6C, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x89, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x81, 0x40,
   0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｍｏｎｉｔｏｒ　Ｒｏｏｍ　 */
  {0x82, 0x66, 0x82, 0x95, 0x82, 0x8E, 0x81, 0x40, 0x82, 0x72, 0x82, 0x88, 0x82, 0x8F, 0x82, 0x90,
   0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｇｕｎ　Ｓｈｏｐ　　　　　 */
  {0x82, 0x62, 0x82, 0x81, 0x82, 0x82, 0x82, 0x89, 0x82, 0x8E, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
   0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｃａｂｉｎ　　　　　　　　 */
  {0x82, 0x73, 0x82, 0x92, 0x82, 0x81, 0x82, 0x89, 0x82, 0x8E, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
   0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｔｒａｉｎ　　　　　　　　 */
  {0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8E, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8F,
   0x81, 0x40, 0x82, 0x50, 0x82, 0x93, 0x82, 0x94, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｓｃｅｎａｒｉｏ　１ｓｔ　 */
  {0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8E, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8F,
   0x81, 0x40, 0x82, 0x51, 0x82, 0x8E, 0x82, 0x84, 0x81, 0x40, 0x00, 0x00, 0x00},  /* Ｓｃｅｎａｒｉｏ　２ｎｄ　 */
  {0x82, 0x53, 0x82, 0x94, 0x82, 0x88, 0x81, 0x40, 0x82, 0x72, 0x82, 0x95, 0x82, 0x92, 0x82, 0x96,
   0x82, 0x89, 0x82, 0x96, 0x82, 0x8F, 0x82, 0x92, 0x81, 0x40, 0x00, 0x00, 0x00},  /* ４ｔｈ　Ｓｕｒｖｉｖｏｒ　 */
};

uchar Mes_ctrl_tbl[8] = {MES_END, MES_PAGE, MES_CHOICE, MES_SPEED, MES_COLOR, MES_ITEM, 0, 0};

ulong Tofu_cmd_tbl[15] = {
  U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_JPAD, L_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, L_CBUTTONS, D_CBUTTONS,
  R_CBUTTONS, 0
};
ulong Hunk_cmd_tbl[15] = {
  U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_JPAD, L_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, R_CBUTTONS, D_CBUTTONS,
  L_CBUTTONS, 0
};
ulong Nodeath_cmd_tbl[15] = {
  D_JPAD, D_JPAD, D_JPAD, D_JPAD, L_JPAD, L_JPAD, L_JPAD, L_JPAD, L_TRIG, R_TRIG, R_TRIG, L_TRIG, U_CBUTTONS,
  D_CBUTTONS, 0
};
ulong Mugen_cmd_tbl[15] = {
  U_JPAD, U_JPAD, U_JPAD, U_JPAD, R_JPAD, R_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, L_TRIG, R_TRIG, R_CBUTTONS,
  L_CBUTTONS, 0
};
ulong Debug_cmd_tbl[17] = {
  U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, U_CBUTTONS, D_CBUTTONS, D_CBUTTONS, R_TRIG, L_TRIG,
  U_JPAD, D_JPAD, L_JPAD, R_JPAD, 0
};

long Hunk_cmd_idx = 0;
long Tofu_cmd_idx = 0;
long Debug_cmd_idx = 0;
long Nodeath_cmd_idx = 0;
long Mugen_cmd_idx = 0;
long Card_rno = 0;
ulong Card_step = 0;
long Pak_result = 0;
PAK_MSG Pak_req = {0};
PAK_ARG Pak_init_arg = {0};
PAK_LOAD_ARG Pak_load_arg = {0};
PAK_RW_ARG Pak_rw_arg = {0};
uchar Mcard[0x1174] = {0};
ulong Mc_bak_view = 0;
ulong Mc_bak_bg_no = 0;
uchar Card_mesg_buf[0xA0] = {0};
char Card_mq[0x18] = {0};
ulong Card_bak_bg_no = 0;
uchar Cursor_x_old = 0;
uchar D_80181FB4[0xC] = {0};
B3_SRAM Sram_buf = {0};
uchar D_801899E4[0xC] = {0};

void Mem_card(void) {
  Pad_menu_flg = Pad_menu_flg << 1 | 1;
  Mc_bak_view = View_get();
  Mc_bak_bg_no = Main.Bg_cur_no;
  Task_suspend(0);
  Card_access();
  Task_signal(0);
  Bg_buf1_no = -1;
  Bg_buf0_no = -1;
  Pad_menu_flg >>= 1;
  View_fit(Mc_bak_view);
  Bg_request(Mc_bak_bg_no);
  Zbuf_clear_set();
  Task_exit();
}

ulong Card_mes_center(ulong No) {
  ulong W;
  uchar *p;
  ulong i;

  W = 0;
  p = MES(No);
  while (1) {
    if (*p >= MES_GLYPH_EE) {
      for (i = 0; i < 6; i++) {
        if (*p == Mes_ctrl_tbl[i]) {
          if (i == 0) {
            return (320 - W) >> 1;
          }
          p++;
          break;
        }
      }
    } else if (*p < 0x57) {
      W += Prop_tbl[*p * 2 + 1];
    } else {
      W += 14;
    }
    p++;
  }
}

ulong Card_mes_width(ulong No) {
  ulong W;
  uchar *p;
  ulong i;

  W = 0;
  p = MES(No);
  while (1) {
    if (*p >= MES_GLYPH_EE) {
      for (i = 0; i < 6; i++) {
        if (*p == Mes_ctrl_tbl[i]) {
          if (i == 0) {
            return W;
          }
          p++;
          break;
        }
      }
    } else if (*p < 0x57) {
      W += Prop_tbl[*p * 2 + 1];
    } else {
      W += 14;
    }
    p++;
  }
}

ulong Card_cheat_check(void) {
  PAD_DEV *p;
  ulong Any;

  p = Pad_cont_get(Pad_ring, 0);
  Any = 0;
  if (Pad_any(p)) {
    Any = 1;
  }
  if (Pad_trg(p, Tofu_cmd_tbl[Tofu_cmd_idx])) {
    Tofu_cmd_idx++;
    if (!Tofu_cmd_tbl[Tofu_cmd_idx]) {
      G.System_flg |= (SYS_SURVIVOR | SYS_TOFU);
      return 1;
    }
  } else if (Any) {
    Tofu_cmd_idx = 0;
  }
  if (Pad_trg(p, Hunk_cmd_tbl[Hunk_cmd_idx])) {
    Hunk_cmd_idx++;
    if (!Hunk_cmd_tbl[Hunk_cmd_idx]) {
      G.System_flg = (G.System_flg | SYS_SURVIVOR) & ~SYS_TOFU;
      return 1;
    }
  } else if (Any) {
    Hunk_cmd_idx = 0;
  }
  if (Pad_trg(p, Nodeath_cmd_tbl[Nodeath_cmd_idx])) {
    Nodeath_cmd_idx++;
    if (!Nodeath_cmd_tbl[Nodeath_cmd_idx]) {
      No_death = 1;
      return 1;
    }
  } else if (Any) {
    Nodeath_cmd_idx = 0;
  }
  if (Pad_trg(p, Mugen_cmd_tbl[Mugen_cmd_idx])) {
    Mugen_cmd_idx++;
    if (!Mugen_cmd_tbl[Mugen_cmd_idx]) {
      Mugen_cheat = 1;
      return 1;
    }
  } else if (Any) {
    Mugen_cmd_idx = 0;
  }
  p = Pad_cont_get(Pad_ring, 3);
  Any = 0;
  if (p && Pad_any(p)) {
    Any = 1;
  }
  if (p && Pad_trg(p, Debug_cmd_tbl[Debug_cmd_idx])) {
    Debug_cmd_idx++;
    if (!Debug_cmd_tbl[Debug_cmd_idx]) {
      Dbg_retrace_flg = 1;
      Dbg_info_flg = 1;
      Pak_use_flg = 1;
      return 1;
    }
  } else if (Any) {
    Debug_cmd_idx = 0;
  }
  return 0;
}

void Card_access(void) {
  uchar Rno0;
  uchar Key_wait;
  uchar Ccnt;
  MWORK *p;
  uchar Err_code;
  CFILE_INFO Finfo;
  uchar Cursor;
  uchar Cursor_range;
  uchar Cursor_old;
  uchar Card_mess[65];
  ITEM_WORK Item_work_bak[11];
  uchar Equip_no_bak;
  uchar Mode;
  uchar i;
  uchar Dcursor;
  uchar Fname_bak[22];
  long Ink;

  p = pMwork;
  Rno0 = SLOT_CHECK;
  Cursor = 0;
  Ccnt = 0;
  osCreateMesgQueue(Card_mq, Card_mesg_buf, 30);
  Card_bak_bg_no = Main.Bg_cur_no;
  Bg_request(0xfda);
  { ulong x = G.System_flg;
    ulong f = x & 0x400;
    Mode = f != 0;
    G.System_flg = x & ~0x400; }
  Task_sleep(1);
  Cardaccess_init();
  p->Pad_stop = 1;
  MB(p, 0) = 0;
  MB(p, 2) = 0;
  while (1) {
    if (Mode && Card_cheat_check()) {
      Err_code = 1;
      goto cheat;
    }
    MB(p, 1) = 0;
    if (!p->Pad_stop) {
      if (G.Padd1_trg & (PAD_UP | PAD_DOWN)) {
        Key_wait = 6;
        goto move;
      }
      if (!Key_wait) {
        Key_wait = 2;
      move:
        if (Rno0 == SEL_SLOT) {
          if (G.Padd1 & PAD_UP) {
            Ccnt = 0;
            Cursor--;
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
          if (G.Padd1 & PAD_DOWN) {
            Ccnt = 0;
            Cursor++;
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
          if ((char)Cursor < 0) {
            Cursor = Cursor_range;
          }
          if (Cursor > Cursor_range) {
            Cursor = 0;
          }
        } else {
          if (Rno0 == FILE_SEL) {
            if ((G.Padd1 & PAD_UP) && !Cursor) {
              if (p->Scrl_ofs) {
                Rno0 = SCRL_UP;
                p->Scrl_ofs--;
                p->Scrl_cnt = -20;
                Ccnt = 0;
                Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
                goto pnext;
              }
              if (G.Padd1_trg & PAD_UP) {
                Rno0 = PAGE_CHANGE;
                Cursor = 4;
                p->Scrl_ofs = 10;
                p->Pad_stop = 1;
                Ccnt = 0;
                Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
                goto pnext;
              }
            }
            if ((G.Padd1 & PAD_DOWN) && Cursor == 4) {
              if (p->Scrl_ofs < 10) {
                Rno0 = SCRL_DOWN;
                p->Scrl_ofs++;
                Ccnt = 0;
                Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
                goto pnext;
              }
              if (G.Padd1_trg & PAD_DOWN) {
                Rno0 = PAGE_CHANGE;
                Cursor = 0;
                p->Scrl_ofs = 0;
                p->Pad_stop = 1;
                Ccnt = 0;
                Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
                goto pnext;
              }
            }
          }
          if ((G.Padd1 & PAD_UP) && Cursor) {
            Ccnt = 0;
            Cursor--;
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
          if ((G.Padd1 & PAD_DOWN) && Cursor < Cursor_range) {
            Ccnt = 0;
            Cursor++;
            Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          }
        }
      pnext:
        if (Cursor_range && Cursor > Cursor_range) {
          Cursor = Cursor_range;
        }
        p->Cdisp = 0;
      } else {
        Key_wait--;
      }
    }
    if (Cursor != Cursor_old) {
      Ccnt = 0;
    }
    Ccnt = (Ccnt + 1) & 0x1f;
    p->Cdisp = Ccnt >> 4;
    Card_rno = Rno0;
    Cursor_old = Cursor;
    switch (Rno0) {
      case SLOT_CHECK: {
        ulong X;

        X = Wslot_check();
        if (X == 1 || X == 2) {
          p->Port = X & 1;
          Rno0 = NOW_CHECKING;
        } else if (X == 3) {
          p->Port = 0;
          Rno0 = ERR_MESS;
          Err_code = CARD_ERR_NO_CARD;
        } else {
          Rno0 = SEL_SLOT;
          p->Pad_stop = 0;
          Cursor = 0;
        }
        break;
      }
      case USE_CARD:
        Cursor_range = 1;
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          if (Cursor == 1) {
            goto err;
          }
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Rno0 = SLOT_CHECK;
          p->Pad_stop = 1;
          Cursor = 0;
        } else if (G.Key_trg & KEY_CANCEL) {
          goto err;
        }
        break;
      case SEL_SLOT:
        Cursor_range = 2;
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          if (Cursor == 2) {
            goto err;
          }
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Rno0 = NOW_CHECKING;
          p->Port = Cursor;
          p->Pad_stop = 1;
        } else if (G.Key_trg & KEY_CANCEL) {
          goto err;
        }
        break;
      case ERR_MESS:
        Cursor_range = 0;
        Cursor = 0;
        if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) || (G.Padd_trg & PAD_PSX_START)) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Rno0 = USE_CARD;
          p->Pad_stop = 0;
          p->Scrl_cnt = 0;
          p->Scrl_ofs = 0;
        }
        break;
      case NOW_CHECKING:
        Mess_print((short)Card_mes_center(CMOJI_07), 0xc0, MES(CMOJI_07), MESA_PROP | 2);
        Rno0 = CARD_CHECK;
        Task_sleep(1);
        break;
      case CARD_CHECK:
        Card_step = 0;
        p->Pad_stop = 0;
        Card_step = 1;
        Cursor_range = 5;
        Err_code = Card_check(p->Port);
        Card_step = 2;
        if (Err_code) {
          switch (Err_code) {
            case 1:
            case 2:
              Rno0 = ERR_MESS;
              Err_code = CARD_ERR_NO_CARD;
              break;
            case 3:
              Rno0 = ERR_MESS;
              Err_code = CARD_ERR_ACCESS;
              break;
          }
        } else {
          Card_step = 3;
          Err_code = Card_format_check(p->Port);
          if (!Err_code) {
            Card_step = 4;
            Err_code = Check_card(p->F_num);
            Card_step = 5;
            Card_search(p->Port, &Finfo, 0, 0);
            p->Cursor_old = Finfo.total_size;
          }
          Card_step = 6;
          switch (Err_code) {
            case 0:
              if (Mode == 1 && !p->File_info.num) {
                Err_code = CARD_ERR_NO_FILE;
                Rno0 = ERR_MESS;
              } else if (!Mode && !p->File_info.num && p->Cursor_old == 0x1e000) {
                Err_code = CARD_ERR_FULL;
                Rno0 = ERR_MESS;
              } else {
                Rno0 = FILE_SEL;
                Cursor = G.Save_cursor & 0xf;
                p->Scrl_ofs = G.Save_cursor >> 4;
              }
              break;
            case 1:
              Rno0 = ERR_MESS;
              Err_code = CARD_ERR_NO_CARD;
              break;
            case 2:
              if (Mode == 1) {
                Rno0 = ERR_MESS;
                Err_code = CARD_ERR_UNFORMATTED;
              } else {
                Cursor = 1;
                Rno0 = FORMAT_CHECK;
              }
              break;
            case 3:
              Rno0 = ERR_MESS;
              Err_code = CARD_ERR_ACCESS;
              break;
          }
        }
        break;
      case FILE_SEL:
        Cursor_range = 4;
        G.Save_cursor = Cursor | p->Scrl_ofs << 4;
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Card_search(p->Port, &Finfo, 0xfeed, 0xdeadbeef);
          Dcursor = Cursor;
          if (!Finfo.num) {
            Err_code = Card_check(p->Port);
            if (Err_code) {
              Rno0 = ERR_MESS;
              Err_code = CARD_ERR_NO_CARD;
              break;
            }
          }
          p->Pad_stop = 1;
          Rno0 = READY;
        } else if (G.Key_trg & KEY_CANCEL) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Rno0 = FILE_CANCEL;
        } else {
          goto poll;
        }
        break;
      case READY:
        Cursor = Dcursor;
        if (!Mode) {
          strcpy(Fname_bak, Finfo.title[Cursor + p->Scrl_ofs]);
          for (i = 0; i < 22; i++) {
            Finfo.title[Cursor + p->Scrl_ofs][i] = 0;
          }
          strcpy(Finfo.title[Cursor + p->Scrl_ofs], "\x1a\x1b\x1c\x1d\x1e\x1f !\"#$%&'()*+\x1a\x1a");
          Finfo.title[Cursor + p->Scrl_ofs][18] += (Cursor + p->Scrl_ofs) / 10;
          Finfo.title[Cursor + p->Scrl_ofs][19] += (Cursor + p->Scrl_ofs) % 10;
          Finfo.title[Cursor + p->Scrl_ofs][20] = 0;
          Rno0 = OVERWRITE;
          if (p->F_num[Cursor + p->Scrl_ofs] < 15) {
            MB(p, 3) = Cursor;
            Cursor = 1;
            p->Pad_stop = 0;
            break;
          }
          Rno0 = SAVE;
          if (p->Cursor_old == 0x1e000) {
            Err_code = CARD_ERR_FULL;
            Rno0 = ERR_MESS2;
            MB(p, 3) = Cursor;
          }
        } else {
          if (p->F_num[Cursor + p->Scrl_ofs] == 15) {
            Rno0 = ERR_MESS2;
            Err_code = CARD_ERR_NO_FILE;
            p->Pad_stop = 0;
            MB(p, 3) = Cursor;
            break;
          }
          Mess_print((short)Card_mes_center(CMOJI_16), 0xca, MES(CMOJI_16), MESA_PROP | 2);
          Rno0 = LOAD;
        }
        break;
      case SAVE:
        Memcpy(Item_work_bak, G.Item_work, sizeof(Item_work_bak));
        Equip_no_bak = G.Equip_no;
        Ink = Search_item_id(ITEM_INK_RIBBON);
        Cursor = Dcursor;
        if (--G.Item_work[Ink].Num == 0) {
          G.Item_work[Ink].Id = ITEM_NONE;
          G.Item_work[Ink].Size = 0;
          Sort_item();
        }
        G.Save_cnt++;
        Save_push();
        Memcpy(p->Save_info[Cursor + p->Scrl_ofs], &G.Game_play_time, 128);
        Card_mess_make(Card_mess, (SAVE_DATA *)&G.Card_head, Cursor + p->Scrl_ofs);
        Err_code = Card_write(&G.Card_head, p->Port, Finfo.title[Cursor + p->Scrl_ofs], 0xfeed, 0xdeadbeef, Card_mess,
                              0x800);
        if (Err_code) {
          G.Save_cnt--;
          Memcpy(G.Item_work, Item_work_bak, sizeof(Item_work_bak));
          Err_code = CARD_ERR_SAVE_FAIL;
          G.Equip_no = Equip_no_bak;
          Rno0 = ERR_MESS;
          p->Pad_stop = 0;
          break;
        }
        p->F_num[Cursor + p->Scrl_ofs] = 0;
        p->Cursor_x = -1;
        p->Wait_cnt = 0;
        Rno0 = SAVE_DEMO;
        p->Input_wait = Input_wait_tbl[0] >> 1;
      case SAVE_DEMO:
        if (--p->Input_wait == 0) {
          if (++p->Cursor_x < 0) {
            goto exit;
          }
          p->Wait_cnt++;
          p->Input_wait = Input_wait_tbl[p->Wait_cnt] >> 1;
        }
        break;
      case LOAD:
        Rno0 = LOAD2;
        break;
      case LOAD2:
        Cursor = Dcursor;
        i = Card_read((ulong *)&p->Card, p->File_info.title[p->F_num[Cursor + p->Scrl_ofs]], 0xfeed, 0xdeadbeef, 0x800,
                      0);
        if (i) {
          Err_code = CARD_ERR_LOAD_FAIL;
          Rno0 = ERR_MESS2;
          MB(p, 3) = Cursor;
          p->Pad_stop = 0;
          break;
        }
        *(CARD_BODY *)&G.Card_head = *(CARD_BODY *)&p->Card;
        if (G.Pl_id == PL_HUNK || G.Pl_id == PL_TOFU) {
          ulong f = G.System_flg & ~SYS_TOFU;

          G.System_flg = f | 8;
          if (G.Pl_id == PL_TOFU) {
            G.System_flg = f | 9;
          }
          Err_code = 1;
          goto cheat;
        }
        Load_pop();
        goto exit;
      case FORMAT_CHECK:
        Cursor_range = 1;
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          if (Cursor) {
            Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
            Cursor = 0;
            Rno0 = USE_CARD;
          } else {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            Rno0 = FORMAT;
          }
        } else {
          if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
            Rno0 = SLOT_CHECK;
            p->Pad_stop = 1;
            Cursor = 0;
          }
          goto poll;
        }
        break;
      case FORMAT:
        i = Card_check(p->Port);
        if (!i) {
          Err_code = Card_format_check(p->Port);
          if (Err_code == 2) {
            if (!Card_format(p->Port)) {
              Rno0 = NOW_CHECKING;
              G.Save_cursor = 0;
              p->Pad_stop = 1;
              break;
            }
          }
          Err_code = CARD_ERR_FORMAT_FAIL;
          Rno0 = ERR_MESS;
        } else {
          Err_code = (i == 1) ? CARD_ERR_NO_CARD : CARD_ERR_FORMAT_FAIL;
          Cursor = 0;
          Rno0 = ERR_MESS;
        }
        break;
      case ERR_MESS2:
        Cursor_range = 0;
        Cursor = 0;
        if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) || (G.Padd_trg & PAD_PSX_START)) {
          p->Pad_stop = 0;
          Snd_se_stad(SE_BIT(SE_CORE, 4, 0), 0);
          if (Err_code == CARD_ERR_FULL) {
            Rno0 = USE_CARD;
            p->Scrl_cnt = 0;
            p->Scrl_ofs = 0;
          } else {
            Rno0 = FILE_SEL;
            Cursor = MB(p, 3);
            Cursor_range = Cursor;
          }
        }
        { long n = Err_code + EMESS_0; short x = Card_mes_center(n); ushort *b = card_mes_ofs; ushort *o = b + n;
          uchar *d = card_mes_data;
        Mess_print(x, 0xc4, d + *o, MESA_PROP | MESA_COLOR(1) | 2); }
        goto poll;
      case OVERWRITE:
        Cursor_range = 1;
        if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_PSX_START)) {
          if (!Cursor) {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
            Rno0 = SAVE;
            Ccnt = 0;
            p->Pad_stop = 1;
          } else {
            Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
            Rno0 = FILE_SEL;
          }
          Cursor = MB(p, 3);
          Cursor_range = Cursor;
          break;
        }
        if (G.Key_trg & KEY_CANCEL) {
          Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
          Cursor = MB(p, 3);
          Rno0 = FILE_SEL;
          Cursor_range = Cursor;
        }
      poll:
        if (Card_pull_check(p->Port)) {
          p->Port = 0;
          Rno0 = ERR_MESS;
          Err_code = CARD_ERR_NO_CARD;
        }
        break;
      case SCRL_UP:
        p->Scrl_cnt += 20;
        if (p->Scrl_cnt == 0) {
          Rno0 = FILE_SEL;
        }
        break;
      case SCRL_DOWN:
        p->Scrl_cnt -= 20;
        if (p->Scrl_cnt == -20) {
          p->Scrl_cnt = 0;
          Rno0 = FILE_SEL;
        }
        break;
      case PAGE_CHANGE:
        Rno0 = FILE_SEL;
        p->Pad_stop = 0;
        break;
      case FILE_CANCEL:
        if (Card_check(p->Port ^ 1)) {
          goto c19;
        }
        Cursor = 0;
        Rno0 = SLOT_CHECK;
        break;
      case EXIT_CHECK:
        Cursor_range = 1;
        if (G.Key_trg & KEY_CONFIRM) {
          if (!Cursor) {
            goto c20;
          }
          Cursor = 0;
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Rno0 = SLOT_CHECK;
        }
        if (G.Key_trg & KEY_CANCEL) {
          Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          Rno0 = SLOT_CHECK;
        }
        break;
    }
disp:
    Mess_disp(Rno0, Mode, Cursor, Err_code);
    MB(p, 2) = 0;
    Task_sleep(1);
  }
err:
  if (!MB(p, 0)) {
    Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  }
cheat:
  if (!Mode && (G.System_flg & SYS_ENDING)) {
    Rno0 = EXIT_CHECK;
    Cursor = 1;
    goto disp;
  }
  goto fin;
c19:
  MB(p, 0) = 1;
  goto err;
c20:
  Snd_se_stad(SE_BIT(SE_CORE, 5, 0), 0);
  goto exit;
fin:
  if (Mode == 1) {
    G.System_flg |= SYS_CARD_LOAD;
  }
exit:
  Cardaccess_exit(Mode);
}

void Cardaccess_init(void) {
  RECT Rect;

  Fade_set(0x103, 0, 7, 1);
  Fade_adjust(3, 0, 0, 0);
  Memclr(pMwork, sizeof(MWORK) / 4);
  Main.Vloop = 2;
  Bg_set_mode(0, 1);
  Fade_set(0x200, -0x1800, 7, 1);
  while (!Fade_status(0)) {
    Task_sleep(1);
  }
  Rect.x = CARD_X;
  Rect.w = 320 - CARD_X * 2;
  pMwork->Bg_kido = 0;
  pMwork->Bg_rect.x = CARD_X - 4;
  pMwork->Bg_rect.y = 50;
  pMwork->Bg_rect.w = (short)Card_mes_width(MESS_CLAIRE_R) + 226;
  pMwork->Bg_rect.h = 106;
  pMwork->Scrl_ofs = 0;
  pMwork->Scrl_cnt = 0;
  pMwork->Scrl_disp = 0;
  pMwork->Pad_stop = 0;
  Task_sleep(2);
}

void Cardaccess_exit(ulong Mode) {
  Fade_off(3);
  Fade_set(0x200, 0x1800, 7, 1);
  while (!Fade_status(0)) {
    Task_sleep(1);
  }
  Bg_request(Card_bak_bg_no);
  Fade_set(0x200, 0, 7, 1);
  Fade_adjust(0, 0x7fff, 0xffff, 0);
  Task_sleep(1);
  if (!Mode && !(G.System_flg & SYS_ENDING)) {
    Main.Vloop = 2;
    Main.Bg_chg_flg = 2;
  }
}

void Mess_disp(ulong Mes, ulong Flg, ulong Cur, ulong Err) {
  uchar Mess[72];
  CARD_BOX Box;
  MWORK *pMw = pMwork;
  ulong Up = 0;
  ulong i;
  ulong No;
  ulong Color;
  uchar *pS;
  uchar Len;
  uchar Done;
  uchar Kc;
  long X;
  ulong Y;
  uchar *q;

  switch (Mes) {
    case SLOT_CHECK:
      break;
    case SEL_SLOT:
      if (!Flg) {
        Mess_print((short)Card_mes_center(CMOJI_05), 0x40, MES(CMOJI_05), MESA_PROP | 2);
        Mess_print((short)Card_mes_center(CMOJI_03), 0x90, MES(CMOJI_00), MESA_PROP | 2);
      } else {
        Mess_print((short)Card_mes_center(CMOJI_06), 0x40, MES(CMOJI_06), MESA_PROP | 2);
        Mess_print((short)Card_mes_center(CMOJI_03), 0x90, MES(CMOJI_01), MESA_PROP | 2);
      }
      Mess_print((short)Card_mes_center(CMOJI_03), 0x60, MES(CMOJI_02), MESA_PROP | 2);
      Mess_print((short)Card_mes_center(CMOJI_03), 0x78, MES(CMOJI_03), MESA_PROP | 2);
      Cursor_disp((short)Card_mes_center(CMOJI_03) - 16, Cur * 24 + 0x60);
      break;
    case OVERWRITE:
      Mess_print((short)Card_mes_center(CMOJI_08), 0xb2, MES(CMOJI_08), MESA_PROP | MESA_COLOR(1) | 2);
      Mess_print(0x8b, 0xc4, MES(CMOJI_09), MESA_PROP | 2);
      Mess_print(0x8b, 0xd6, MES(CMOJI_10), MESA_PROP | 2);
      Cursor_disp(0x7b, Cur * 18 + 0xc4);
      Print14(CARD_X - 7, (uchar)pMw->Total_size * 20 + 56, 3, 0, "&", 0);
    case FILE_SEL:
    case READY:
    case SAVE:
    case SAVE_DEMO:
    case LOAD:
    case ERR_MESS2:
    case SCRL_UP:
    case SCRL_DOWN:
      Kc = pMw->Bg_kido;
      Kc = Kc + Kc * 2 + (pMw->Bg_kido >> 1);
      Box.a = Kc;
      Box.g = Kc;
      Box.b = Kc;
      Box.r = Kc;
      Box.x = pMw->Bg_rect.x;
      Box.y = pMw->Bg_rect.y;
      Box.w = pMw->Bg_rect.w;
      Box.h = pMw->Bg_rect.h;
      G.pOt1 = Gfx_fill_box(G.pOt1, &Box);
      for (i = 0; pMw->Scrl_cnt ? i < 6 : i < 5; i++) {
        Color = 0;
        if (Mes == SCRL_DOWN) {
          No = i + pMw->Scrl_ofs - 1;
        } else {
          No = i + pMw->Scrl_ofs;
        }
        if (No < 9) {
          Mess[0] = 0;
        } else {
          Mess[0] = (No + 1) / 10 + 12;
        }
        Mess[1] = (No + 1) % 10 + 12;
        Mess[2] = MES_END;
        X = CARD_X + 2;
        Y = i * 20 + 56;
        Mess_print(X, pMw->Scrl_cnt + Y, Mess, MESA_PROP | 2);
        Mess[0] = 1;
        Mess[1] = MES_END;
        Mess_print(CARD_X + 25, pMw->Scrl_cnt + Y, Mess, 2);
        if (pMw->F_num[No] < 15) {
          pS = pMw->Save_info[No];
          if (*(ulong *)(pS + 0x14) & STAT_SCENARIO_B) {
            if (pS[0xa] & 1) {
              Memcpy(Mess, MES(MESS_CLAIRE_R), 14);
              Color = 2;
            } else {
              Memcpy(Mess, MES(MESS_LEON_R), 14);
              Color = 4;
            }
          } else if (pS[0xa] & 1) {
            Memcpy(Mess, MES(MESS_CLAIRE), 14);
            Color = 2;
          } else {
            Memcpy(Mess, MES(MESS_LEON), 14);
            Color = 4;
          }
          if (*(ulong *)(pS + 0x14) & STAT_ROOKIE) {
            Color = 0;
          }
          if (pS[0xa] == 12) {
            Memcpy(Mess, MES(MESS_SPY), 14);
            Color = 3;
          }
          if (pS[0xa] == 13) {
            Memcpy(Mess, MES(MESS_TOFU), 14);
            Color = 0;
          }
          q = Mess;
          for (Len = 0; *q != MES_END; Len++) {
            q++;
          }
          Memcpy(Mess + Len, MES(MESS_SAVE_CNT), 4);
          Mess[Len + 1] += *(ushort *)(pS + 0x20) / 10;
          Mess[Len + 2] += *(ushort *)(pS + 0x20) % 10;
          Memcpy(Mess + (Len + 4), MES(pS[0xb] + AREA_0), 24);
          if (Mes == SAVE_DEMO && i == Cur) {
            Done = 0;
            if (pMw->Input_wait == 1) {
              Done = Mess[pMw->Cursor_x + 1] == MES_END;
            }
            if (pMw->Cursor_x >= 0) {
              if (Mess[pMw->Cursor_x] >= MES_GLYPH_EE && Mess[pMw->Cursor_x] <= MES_GLYPH_F0) {
                pMw->Cursor_x++;
              }
              if (Cursor_x_old != pMw->Cursor_x) {
                if (Mess[pMw->Cursor_x]) {
                  Snd_se_stad(SE_BIT(SE_ROOM, 34, 0), 0);
                } else {
                  Snd_se_stad(SE_BIT(SE_ROOM, 36, 0), 0);
                  pMw->Input_wait = 10;
                }
              }
              Mess[pMw->Cursor_x + 1] = MES_END;
            } else {
              Mess[0] = MES_END;
            }
            if (pMw->Cursor_x >= Len) {
              SLOT_PRINT_RIGHT(Mess + Len, MESA_PROP | 2)
            }
            if (Done) {
              pMw->Cursor_x = -2;
            }
          } else {
            SLOT_PRINT_RIGHT(Mess + Len, MESA_PROP | 2)
          }
          Mess[Len] = MES_END;
        } else {
          if (pMw->Cursor_old == 0x1e000) {
            Color = 3;
          }
          Memcpy(Mess, MES(CMOJI_17), 15);
        }
        SLOT_PRINT(CARD_X + 37, Mess, MESA_COLOR(Color) | MESA_PROP | 2)
      }
      if (!pMw->Port) {
        Mess_print((short)Card_mes_center(CMOJI_02), 20, MES(CMOJI_02), MESA_PROP | 2);
      } else {
        Mess_print((short)Card_mes_center(CMOJI_03), 20, MES(CMOJI_03), MESA_PROP | 2);
      }
      if (Mes != ERR_MESS2 && Mes != OVERWRITE && Mes != SAVE_DEMO) {
        Cursor_disp(CARD_X - 7, Cur * 20 + 56);
      }
      if (Mes == ERR_MESS2 && (Err == CARD_ERR_FULL || Err == CARD_ERR_NO_FILE || Err == CARD_ERR_CLAIRE_DATA ||
                               Err == CARD_ERR_LEON_DATA)) {
        Print14(CARD_X - 7, (uchar)pMw->Total_size * 20 + 56, 3, 0, "&", 0);
      }
      Up = 1;
      if (Mes == SAVE_DEMO) {
        break;
      }
      Mess[0] = MES_END;
      Mess[1] = MES_END;
      if (++pMw->Scrl_disp >= 32) {
        pMw->Scrl_disp = 0;
      }
      if (pMw->Scrl_disp < 16 || pMw->Scrl_cnt) {
        if (pMw->Scrl_ofs) {
          Mess[0] = 0x9c;
          Mess_print(0x99, 0x24, Mess, 2);
        }
        if (pMw->Scrl_ofs < 10) {
          Mess[0] = 0xb;
          Mess_print(0x99, 0x9c, Mess, 2);
        }
      }
      break;
    case FORMAT_CHECK:
      if (!pMw->Port) {
        Mess_print((short)Card_mes_center(CMOJI_02), 20, MES(CMOJI_02), MESA_PROP | 2);
      } else {
        Mess_print((short)Card_mes_center(CMOJI_03), 20, MES(CMOJI_03), MESA_PROP | 2);
      }
      Mess_print((short)Card_mes_center(CMOJI_11), 0x40, MES(CMOJI_11), MESA_PROP | MESA_COLOR(1) | 2);
      Mess_print((short)Card_mes_center(CMOJI_13), 0x60, MES(CMOJI_12), MESA_PROP | 2);
      Mess_print((short)Card_mes_center(CMOJI_13), 0x78, MES(CMOJI_13), MESA_PROP | 2);
      Cursor_disp((short)Card_mes_center(CMOJI_13) - 16, Cur * 24 + 0x60);
      break;
    case USE_CARD:
      Mess_print((short)Card_mes_center(CMOJI_15), 0x60, MES(CMOJI_14), MESA_PROP | 2);
      Mess_print((short)Card_mes_center(CMOJI_15), 0x78, MES(CMOJI_15), MESA_PROP | 2);
      Cursor_disp((short)Card_mes_center(CMOJI_15) - 16, Cur * 24 + 0x60);
      break;
    case ERR_MESS:
      if (Err != CARD_ERR_NO_CARD) {
        if (!pMwork->Port) {
          Mess_print((short)Card_mes_center(CMOJI_02), 20, MES(CMOJI_02), MESA_PROP | 2);
        } else {
          Mess_print((short)Card_mes_center(CMOJI_03), 20, MES(CMOJI_03), MESA_PROP | 2);
        }
      }
      Mess_print((short)Card_mes_center(Err + EMESS_0), 0x60, MES(Err + EMESS_0), MESA_PROP | MESA_COLOR(1) | 2);
      break;
    case EXIT_CHECK:
      Mess_print((short)Card_mes_center(CMOJI_18), 0x40, MES(CMOJI_18), MESA_PROP | MESA_COLOR(1) | 2);
      Mess_print((short)Card_mes_center(CMOJI_18), 0x54, MES(CMOJI_19), MESA_PROP | MESA_COLOR(1) | 2);
      Mess_print((short)Card_mes_center(CMOJI_10), 0x74, MES(CMOJI_09), MESA_PROP | 2);
      Mess_print((short)Card_mes_center(CMOJI_10), 0x8c, MES(CMOJI_10), MESA_PROP | 2);
      Cursor_disp((short)Card_mes_center(CMOJI_10) - 16, Cur * 24 + 0x74);
      break;
  }
  if (Up) {
    pMw->Bg_kido += 3;
    if (pMw->Bg_kido > 30) {
      pMw->Bg_kido = 30;
    }
  } else {
    pMw->Bg_kido = 0;
  }
  Cursor_x_old = pMw->Cursor_x;
  Fade_adjust(3, pMw->Bg_kido << 7, 0, &pMw->Bg_rect);
}

void Cursor_disp(ulong X, ulong Y) {
  if (!pMwork->Cdisp) {
    Print14(X, Y, 0, 0, "&", 0);
  }
}

void Search_f_num(uchar *F_num) {
  ulong i;
  ulong W;

  for (i = 0; i < 15; i++) {
    F_num[i] = 15;
  }
  for (i = 0; i < 15; i++) {
    if (i >= pMwork->File_info.num) {
      break;
    }
    W = (pMwork->File_info.title[i][18] - 26) * 10 + pMwork->File_info.title[i][19] - 26;
    F_num[W] = i;
  }
}

ulong Check_card(uchar *F_num) {
  ulong Status;
  ulong i;
  MWORK *p;

  p = pMwork;
  Card_step = 6;
  Card_search(p->Port, &p->File_info, 0xfeed, 0xdeadbeef);
  Card_step = 7;
  Search_f_num(F_num);
  Card_step = 8;
  if (p->File_info.num) {
    Card_step = 9;
    i = 0;
    do {
      if (F_num[i] != 15) {
        Card_step = 10;
        Status = Card_read(&p->Card.Save_data, p->File_info.title[F_num[i]], 0xfeed, 0xdeadbeef, 128, 512);
        Card_step = 11;
        if (Status) {
          goto error;
        }
        Memcpy(p->Save_info[i], &p->Card.Save_data, 128);
      }
    } while (++i < 15);
    return 0;
  }

error:
  Card_step = 12;
  Status = Card_check(p->Port);
  Card_step = 13;
  if (Status) {
    if (Status == 3) {
      return 3;
    }
    Status = Card_format_check(p->Port);
    Card_step = 14;
    return Status;
  }
  return 0;
}

ulong Card_pull_check(ulong Port) {
  return 0;
}

ulong Wslot_check(void) {
  ulong Ret;

  Mess_print((short)Card_mes_center(CMOJI_07), 192, MES(CMOJI_07), MESA_PROP | 2);
  Task_sleep(2);
  Ret = Card_check(0) & 1;
  Ret |= (Card_check(1) & 1) << 1;
  return Ret;
}

const uchar Slot_mes_claire_b[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x62, 0x82,
  0x8C,
  0x82, 0x81, 0x82, 0x89, 0x82, 0x92, 0x82, 0x85, 0x82, 0x61, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_leon_b[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x6B, 0x82,
  0x85,
  0x82, 0x8F, 0x82, 0x8E, 0x82, 0x61, 0x81, 0x40, 0x81, 0x40, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_claire_a[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x62, 0x82,
  0x8C,
  0x82, 0x81, 0x82, 0x89, 0x82, 0x92, 0x82, 0x85, 0x82, 0x60, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_leon_a[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x6B, 0x82,
  0x85,
  0x82, 0x8F, 0x82, 0x8E, 0x82, 0x60, 0x81, 0x40, 0x81, 0x40, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_hunk[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x67, 0x82,
  0x95,
  0x82, 0x8E, 0x82, 0x8B, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_tofu[40] = {
  0x82, 0x71, 0x82, 0x64, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x44, 0x82, 0x73, 0x82,
  0x8F,
  0x82, 0x86, 0x82, 0x95, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x5E, 0x82, 0x4F, 0x82, 0x4F, 0x81, 0x5E, 0x00, 0x00
};
const uchar Slot_mes_space[4] = {0x81, 0x40, 0x00, 0x00};
const uchar Slot_mes_easy[4] = {0x82, 0x64, 0x00, 0x00};

void Card_mess_make(uchar *Mess, SAVE_DATA *Save_data, uchar Cursor) {
  GLOBAL *pG = &G;

  Cursor++;
  if (pG->Pl_id != PL_HUNK && pG->Pl_id != PL_TOFU) {
    if (pG->Status_bak & STAT_SCENARIO_B) {
      if (pG->Pl_id & 1) {
        Memcpy(Mess, Slot_mes_claire_b, 46);
      } else {
        Memcpy(Mess, Slot_mes_leon_b, 46);
      }
    } else if (pG->Pl_id & 1) {
      Memcpy(Mess, Slot_mes_claire_a, 46);
    } else {
      Memcpy(Mess, Slot_mes_leon_a, 46);
    }
  } else if (pG->Pl_id == PL_HUNK) {
    Memcpy(Mess, Slot_mes_hunk, 46);
  } else {
    Memcpy(Mess, Slot_mes_tofu, 46);
  }
  if (Cursor >= 10) {
    Mess[19] += Cursor / 10;
  } else {
    Memcpy(Mess + 18, Slot_mes_space, 2);
  }
  if (pG->Status_bak & STAT_ROOKIE) {
    Memcpy(Mess + 16, Slot_mes_easy, 2);
  }
  Mess[21] += Cursor % 10;
  Mess[41] += pG->Save_cnt / 10;
  Mess[43] += pG->Save_cnt % 10;
  Memcpy(Mess + 46, Save_area[pG->Save_area], 27);
}

void Save_push(void) {
  GLOBAL *pG = &G;

  pG->Pl_id = pG->Player.Id;
  pG->Pl_pos_x = pG->Player.Pos_x;
  pG->Pl_pos_y = pG->Player.Pos_y;
  pG->Pl_pos_z = pG->Player.Pos_z;
  pG->Pl_dir = pG->Player.Cdir_y;
  if (pG->System_flg & SYS_ENDING) {
    pG->Game_play_time = 0;
  } else {
    pG->Game_play_time += VSync(-1) - pG->Game_time_offset;
    pG->Game_time_offset = VSync(-1);
  }
  pG->Equip_id = St.Equip_item_id;
  pG->Equip_no = St.Equip_item_no;
  if (G.System_flg & SYS_EASY) {
    G.Status_flg |= STAT_ROOKIE;
  }
  pG->Status_bak = pG->Status_flg;
  pG->Pl_life = pG->Player.Life;
  pG->Pl_poison_down = pG->Player.Poison_down;
  pG->Pl_poison_timer = pG->Player.Poison_timer;
  pG->Vol_Se = Volume_Se;
  pG->Vol_Bgm = Volume_Bgm;
  pG->Stereo = pG->Sound_mode;
  pG->Key_idx = Main.Key_idx;
}

void Load_pop(void) {
  GLOBAL *pG = &G;

  pG->Status_flg = pG->Status_bak;
  if (pG->Status_bak & STAT_ROOKIE) {
    pG->System_flg |= SYS_EASY;
  }
  Snd_set_mono(pG->Stereo);
  St.Equip_item_id = pG->Equip_id;
  St.Equip_item_no = pG->Equip_no;
  pG->Player.Life = pG->Pl_life;
  pG->Player.Poison_down = pG->Pl_poison_down;
  pG->Player.Poison_timer = pG->Pl_poison_timer;
  Volume_Se = pG->Vol_Se;
  Volume_Bgm = pG->Vol_Bgm;
  Snd_master_vol_apply(1);
  pG->Sound_mode = pG->Stereo;
  Main.Key_idx = pG->Key_idx;
}

void Clear_event(void) {
}

void Clear_event2(void) {
}

void func_8017F854(void) {
}

ulong Card_write(_CARD *Head, uchar Port, uchar *Name, ushort Magic0, ulong Magic1, uchar *Title, ulong Cap) {
  _CARD Cardinf;
  char Filename[32] = "bu00:";
  long i;

  Head->blockEntry = Cap / 8192 + (Cap % 8192 != 0);
  strcpy(Head->title, Title);
  Pak_req.Type = 7;
  Pak_req.pData = &Pak_rw_arg;
  Pak_rw_arg.Chan = Port;
  Pak_rw_arg.pResult = &Pak_result;
  Pak_rw_arg.Note.File_size = Cap;
  Pak_rw_arg.Note.Game_code = Magic1;
  Pak_rw_arg.Note.Company_code = Magic0;
  strncpy(Pak_rw_arg.Note.Game_name, Name, 16);
  strncpy(Pak_rw_arg.Note.Ext_name, Name + 16, 4);
  Pak_rw_arg.Mode = 1;
  Pak_rw_arg.Offset = 0;
  Pak_rw_arg.pBuf = Head;
  Pak_rw_arg.pQueue = Card_mq;
  if (!pMwork->Port) {
    i = (Name[18] - 26) * 10 - 26;
    i += Name[19];
    *(PAK_NOTE *)Sram_buf.Ent[i].Data = Pak_rw_arg.Note;
    memcpy(Sram_buf.Ent[i].Data + 0x20, Pak_rw_arg.pBuf, Pak_rw_arg.Note.File_size);
    Sram_buf.Ent[i].Crc = Checksum16(Sram_buf.Ent[i].Data, 0x820);
    if (Sram_use_flg) {
      if (Sram_check(&Sram_buf.Magic)) {
        *(volatile long *)&Pak_result = PFS_ERR_DEVICE;
      } else {
        Pak_result = 0;
      }
    } else {
      Pak_result = 0;
    }
    osSendMesg(Pak_rw_arg.pQueue, 0, 0);
    return Pak_result;
  }
  Pak_request(&Pak_req);
  osRecvMesg(Card_mq, 0, 1);
  return Pak_result;
}

ulong Card_read(void *Head, uchar *Name, ulong Magic0, ulong Magic1, ulong Cap, ulong Offset) {
  long i;

  Pak_req.Type = 7;
  Pak_req.pData = &Pak_rw_arg;
  Pak_rw_arg.Chan = pMwork->Port;
  Pak_rw_arg.Note.Company_code = Magic0;
  Pak_rw_arg.pResult = &Pak_result;
  Pak_rw_arg.Note.File_size = Cap;
  Pak_rw_arg.Note.Game_code = Magic1;
  strncpy(Pak_rw_arg.Note.Game_name, Name, 16);
  strncpy(Pak_rw_arg.Note.Ext_name, Name + 16, 4);
  Pak_rw_arg.Mode = 0;
  Pak_rw_arg.Offset = Offset;
  Pak_rw_arg.pBuf = Head;
  Pak_rw_arg.pQueue = Card_mq;
  if (!pMwork->Port) {
    i = (Name[18] - 26) * 10 - 26;
    i += Name[19];
    memcpy(Head, Sram_buf.Ent[i].Data + 0x20 + Offset, Pak_rw_arg.Note.File_size);
    osSendMesg(Pak_rw_arg.pQueue, 0, 0);
    Pak_result = 0;
    return *(volatile long *)&Pak_result;
  }
  Pak_request(&Pak_req);
  osRecvMesg(Card_mq, 0, 1);
  return Pak_result;
}

void Card_search(ulong Port, CFILE_INFO *Buff, ushort Magic0, ulong Magic1) {
  long i;

  Buff->num = 0;
  Buff->total_size = 0;
  for (i = 0; i < 16; i++) {
    if (Pak_load_arg.Stat[i] == 0 && Pak_load_arg.Note[i].Company_code == Magic0 &&
        Pak_load_arg.Note[i].Game_code == Magic1) {
      strncpy(Buff->title[Buff->num], Pak_load_arg.Note[i].Game_name, 16);
      strncpy(Buff->title[Buff->num] + 16, Pak_load_arg.Note[i].Ext_name, 4);
      Buff->title[Buff->num][20] = 0;
      Buff->title[Buff->num][21] = 0;
      Buff->size[Buff->num] = Pak_load_arg.Note[i].File_size;
      Buff->total_size += Pak_load_arg.Note[i].File_size;
      Buff->num++;
    }
  }
}

ulong Card_check(ulong Port) {
  long Cnt;
  ulong Ret;
  ulong Old_ret;

  Cnt = 8;
  Old_ret = 0xff;
  Clear_event();
  do {
    if (_card_info(Port << 4)) {
      Ret = Get_card_event();
      if (Ret == 3) {
        return 3;
      }
      if (!(Ret & 1) && Ret == Old_ret) {
        break;
      }
      Old_ret = Ret;
    }
  } while (--Cnt);
  return Ret;
}

ulong Card_format_check(ulong Port) {
  long Cnt;
  ulong Ret;

  Cnt = 3;
  Clear_event();
  do {
    if (_card_load(Port << 4)) {
      Ret = Get_card_event();
      if (Ret == 0) {
        return 0;
      }
    }
  } while (--Cnt);
  return Ret;
}

ulong Card_format(uchar Port) {
  char Path[6] = "bu00:";

  Path[2] += Port;
  return format(Path) ^ 1;
}

ulong Get_card_event(void) {
  ulong Ret;

  osRecvMesg(Card_mq, 0, 1);
  switch (Pak_result) {
    case 0:
      Ret = 0;
      break;
    case 2:
      Ret = 2;
      break;
    case 1:
    case 3:
    case 4:
    case 10:
    case 11:
      Ret = 3;
      break;
  }
  return Ret;
}

void format(void) {
}

int _card_info(long Port) {
  void *pMq;

  Pak_req.Type = 5;
  Pak_req.pData = &Pak_init_arg;
  Port >>= 4;
  Pak_init_arg.Chan = Port;
  Pak_init_arg.pResult = &Pak_result;
  pMq = Card_mq;
  Pak_init_arg.pQueue = pMq;
  if (Port == 0) {
    *(volatile long *)&Pak_result = 0;
    osSendMesg(pMq, 0, 0);
  } else if (Pak_use_flg) {
    Pak_request(&Pak_req);
    return 1;
  } else {
    Pak_result = 10;
    osSendMesg(pMq, 0, 0);
  }
  return 1;
}

int _card_load(long Port) {
  long r;
  long i;

  Pak_req.Type = 6;
  Pak_req.pData = &Pak_load_arg;
  Port >>= 4;
  Pak_load_arg.Chan = Port;
  Pak_load_arg.pResult = &Pak_result;
  Pak_load_arg.pQueue = Card_mq;
  if (Port == 0) {
    if (Sram_use_flg) {
      r = Sram_open(&Sram_buf.Magic);
    } else {
      r = Sram_fresh_flg != 0;
    }
    switch (r) {
      case -1:
      case -2:
      case -3:
        *(volatile long *)&Pak_result = 10;
        break;
      case 1:
        Sram_fresh_flg = 0;
      case 0:
        i = 0;
        while (1) {
          if (i >= 15) {
            break;
          }
          if (Checksum16(Sram_buf.Ent[i].Data, 0x820) != Sram_buf.Ent[i].Crc) {
            bzero(&Sram_buf.Ent[i].Crc, 0x824);
          }
          Pak_load_note[i] = *(PAK_NOTE *)Sram_buf.Ent[i].Data;
          i++;
        }
        Pak_result = 0;
        break;
    }
    osSendMesg(Pak_load_arg.pQueue, 0, 0);
    return 1;
  } else {
    Pak_request(&Pak_req);
  }
  return 1;
}
