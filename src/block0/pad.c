#include "common/common.h"
#include "block0/pad.h"

typedef struct {
  uchar Active;
  uchar Power;
  ushort Delay;
  ushort Time;
  short Step;
  ushort Level;
} RUMBLE;

extern ulong Rumble_flg;
extern RUMBLE *pRumble_on;
extern RUMBLE *pRumble_pow;
extern RUMBLE Rumble_on[33];
extern RUMBLE Rumble_pow[33];

RUMBLE *Rumble_find_free(RUMBLE *p);
ulong Rumble_count(RUMBLE *p);

extern ulong Stp_bak;
extern uchar Key_wait;
ulong Rumble_step(RUMBLE *p);
void Pad_read(void);

typedef struct {
  ulong Size;
  PAD_REC *pTbl;
  ulong Head;
  ulong Tail;
} PAD_BUF;

typedef struct {
  PAD_BUF *pBuf;
} PAD_CONT;

extern ulong Dpad_enable;
extern ulong Branch_disp_flg;
extern ulong Stick_trg;
extern ulong Stick_key;
void Pad_buf_update(long a);
PAD_CONT *Pad_cont_get(long a, ulong n);
void Prof_init(void);

static inline ulong Pad_buf_count(PAD_BUF *pB) {
  if (pB->Tail == pB->Head) {
    return 0;
  }
  if (pB->Head < pB->Tail) {
    return pB->Tail - pB->Head;
  }
  return pB->Size - (pB->Head - pB->Tail);
}

static inline PAD_REC *Pad_buf_get(PAD_BUF *pB, ulong i) {
  ulong j;
  ulong k;

  if (Pad_buf_count(pB) < i) {
    return 0;
  }
  j = i + 1;
  if (pB->Tail < j) {
    k = pB->Size - (j - pB->Tail);
  } else {
    k = pB->Tail - j;
  }
  return &pB->pTbl[k];
}

static inline ushort Pad_buf_button(PAD_BUF *pB, ulong i, ulong Mask) {
  PAD_REC *p = Pad_buf_get(pB, i);

  return p ? p->Button & Mask : 0;
}

static inline uchar Pad_buf_x(PAD_BUF *pB) {
  PAD_REC *p = Pad_buf_get(pB, 0);

  if (p) {
    return p->X;
  }
  return 0;
}

static inline uchar Pad_buf_y(PAD_BUF *pB) {
  PAD_REC *p = Pad_buf_get(pB, 0);

  if (p) {
    return p->Y;
  }
  return 0;
}

static inline ulong Pad_buf_hold(PAD_BUF *pB, ulong Mask) {
  ulong i = 0;

  while (Pad_buf_button(pB, i, Mask)) {
    i++;
  }
  return i;
}

void Pad_read(void) {
  PAD_CONT *pC;
  ushort Btn;
  ulong Stk;
  ulong Old;

  Btn = 0;
  Pad_buf_update(Pad_ring);
  pC = Pad_cont_get(Pad_ring, 0);
  if (!pC) {
    return;
  }
  if ((Pad_menu_flg & 1) || Branch_disp_flg) {
    if (Dpad_enable) {
      if (Pad_buf_hold(pC->pBuf, 0x200)) {
        Btn |= 0x8000;
      }
      if (Pad_buf_hold(pC->pBuf, 0x100)) {
        Btn |= 0x2000;
      }
      if (Pad_buf_hold(pC->pBuf, 0x800)) {
        Btn |= 0x1000;
      }
      if (Pad_buf_hold(pC->pBuf, 0x400)) {
        Btn |= 0x4000;
      }
    }
    if ((char)Pad_buf_y(pC->pBuf) > 40) {
      Btn |= 0x1000;
    }
    if ((char)Pad_buf_y(pC->pBuf) < -40) {
      Btn |= 0x4000;
    }
    if ((char)Pad_buf_x(pC->pBuf) > 40) {
      Btn |= 0x2000;
    }
    if ((char)Pad_buf_x(pC->pBuf) < -40) {
      Btn |= 0x8000;
    }
    Branch_disp_flg = 0;
  } else {
    G.Padd_data[0][4] = Pad_buf_x(pC->pBuf);
    G.Padd_data[0][5] = Pad_buf_y(pC->pBuf);
    if (Dpad_enable) {
      if (Pad_buf_hold(pC->pBuf, 0x200)) {
        G.Padd_data[0][4] = G.Key_idx < 2 ? 0xb0 : 0xd8;
      }
      if (Pad_buf_hold(pC->pBuf, 0x100)) {
        G.Padd_data[0][4] = G.Key_idx < 2 ? 80 : 40;
      }
      if (Pad_buf_hold(pC->pBuf, 0x800)) {
        G.Padd_data[0][5] = 40;
      }
      if (Pad_buf_hold(pC->pBuf, 0x400)) {
        G.Padd_data[0][5] = 0xd8;
      }
    }
  }
  Stk = 0;
  if ((char)Pad_buf_y(pC->pBuf) > 40) {
    Stk |= 0x1000;
  }
  if ((char)Pad_buf_y(pC->pBuf) < -40) {
    Stk |= 0x4000;
  }
  if ((char)Pad_buf_x(pC->pBuf) > 40) {
    Stk |= 0x2000;
  }
  if ((char)Pad_buf_x(pC->pBuf) < -40) {
    Stk |= 0x8000;
  }
  Old = Stick_key;
  Stick_key = Stk;
  Stick_trg = (Old ^ Stk) & Stk;
  if (Pad_buf_hold(pC->pBuf, 0x20)) {
    Prof_init();
  }
  if (Pad_buf_hold(pC->pBuf, 0x1000)) {
    Btn |= 0x20;
  }
  if (Pad_buf_hold(pC->pBuf, 0x8000)) {
    Btn |= 0x40;
  }
  if (Pad_buf_hold(pC->pBuf, 0x4000)) {
    Btn |= 0x90;
  }
  if (Pad_buf_hold(pC->pBuf, 0x8)) {
    Btn |= 0x100;
  }
  if (Pad_buf_hold(pC->pBuf, 0x4)) {
    Btn |= 0x4;
  }
  if (Pad_buf_hold(pC->pBuf, 0x2)) {
    Btn |= 0x2;
  }
  if (Pad_buf_hold(pC->pBuf, 0x10)) {
    Btn |= 0x8;
  }
  if (Pad_buf_hold(pC->pBuf, 0x20)) {
    Btn |= 0x1;
  }
  if (Pad_buf_hold(pC->pBuf, 0x2000)) {
    Btn |= 0x40;
  }
  G.Padd_data[0][3] = ~Btn;
  G.Padd_data[0][2] = ~(Btn >> 8);
  pC = Pad_cont_get(Pad_ring, 1);
  if (!pC) {
    return;
  }
  Btn = 0;
  if ((char)Pad_buf_y(pC->pBuf) > 60) {
    Btn |= 0x1000;
  }
  if ((char)Pad_buf_y(pC->pBuf) < -60) {
    Btn |= 0x4000;
  }
  if ((char)Pad_buf_x(pC->pBuf) > 60) {
    Btn |= 0x2000;
  }
  if ((char)Pad_buf_x(pC->pBuf) < -60) {
    Btn |= 0x8000;
  }
  if (Pad_buf_hold(pC->pBuf, 0x2)) {
    Btn |= 0x80;
  }
  if (Pad_buf_hold(pC->pBuf, 0x1)) {
    Btn |= 0x20;
  }
  if (Pad_buf_hold(pC->pBuf, 0x8)) {
    Btn |= 0x10;
  }
  if (Pad_buf_hold(pC->pBuf, 0x4)) {
    Btn |= 0x40;
  }
  if (Pad_buf_hold(pC->pBuf, 0x1000)) {
    Btn |= 0x800;
  }
  if (Pad_buf_hold(pC->pBuf, 0x4000)) {
    Btn |= 0x100;
  }
  if (Pad_buf_hold(pC->pBuf, 0x10)) {
    Btn |= 0x8;
  }
  G.Padd_data[1][3] = ~Btn;
  G.Padd_data[1][2] = ~(Btn >> 8);
  G.Padd_data[1][4] = Pad_buf_x(pC->pBuf);
  G.Padd_data[1][5] = Pad_buf_y(pC->pBuf);
}

void Pad_set(void) {
  uchar Cnt;

  if (!(G.System_flg & SYS_DEMO) && !(G.Status_flg & STAT_STATUS_SCREEN)) {
    Rumble_power[0] = Rumble_step(Rumble_on);
    Rumble_power[1] = Rumble_step(Rumble_pow);
  } else {
    Rumble_power[1] = 0;
    Rumble_power[0] = 0;
  }
  G.Padd_trg = G.Padd;
  Pad_read();
  if (!(G.System_flg & SYS_DEMO)) {
    G.Padd = ~(((uchar)G.Padd_data[1][2] << 24) + ((uchar)G.Padd_data[1][3] << 16) + ((uchar)G.Padd_data[0][2] << 8) |
               (uchar)G.Padd_data[0][3]);
  } else {
    G.Padd = ~(((uchar)G.Padd_data[1][2] << 24) + ((uchar)G.Padd_data[1][3] << 16) + ((uchar)G.Padd_data[0][2] << 8) |
               (uchar)G.Padd_data[0][3]);
    if (((G.Padd_trg ^ G.Padd) & G.Padd & PAD_START) || G.Pdemo_cnt >= Game.Pdemo_len) {
      if (G.System_flg & SYS_GAME) {
        if (G.Pdemo_cnt < Game.Pdemo_len) {
          Main.Pdemo_skip = 1;
        }
        G.Padd = 0;
        G.Pdemo_cnt = Game.Pdemo_len + 1;
      } else {
        G.System_flg |= SYS_RESET;
      }
      Moji.Mess_flg = 0;
      Moji.Mess_r_no0 = 0;
      Moji.Mess_type = 0;
      Moji.Mess_item = 0;
    } else if (G.System_flg & SYS_GAME) {
      G.Padd_data[0][4] = 0;
      G.Padd_data[0][5] = 0;
      G.Padd = Game.Pdemo_pad[G.Pdemo_cnt++];
    }
  }
  G.Key_old = G.Key;
  G.Key = 0;
  Cnt = 16;
  do {
    Cnt--;
    if (G.Padd & Key_type[Cnt]) {
      G.Key |= 1 << Cnt;
    }
  } while (Cnt != 0);
  if (G.Stop_flg & STOP_PAD) {
    Stp_bak = G.Stop_flg;
    G.Padd_data[0][4] = 0;
    G.Padd_data[0][5] = 0;
    G.Key &= (KEY_MENU_LEFT | KEY_MENU_RIGHT | KEY_CONFIRM | KEY_CANCEL);
  } else if (Stp_bak & STOP_PAD) {
    Stp_bak = 0;
    G.Padd_data[0][4] = 0;
    G.Padd_data[0][5] = 0;
    G.Key_old = G.Key;
  }
  G.Padd_trg = (G.Padd_trg ^ G.Padd) & G.Padd;
  G.Key_trg = (G.Key_old ^ G.Key) & G.Key;
  G.Padd1 = G.Padd;
  G.Padd2 = G.Padd >> 16;
  G.Padd1_trg = G.Padd_trg;
  G.Padd2_trg = G.Padd_trg >> 16;
  if (G.Padd_trg & Main.Pad_rmask) {
    Key_wait = Main.Pad_wait_time;
  } else if (Key_wait) {
    if (G.Padd & Main.Pad_rmask) {
      Key_wait--;
    }
    G.System_flg &= ~SYS_PAD_REPEAT;
    return;
  } else {
    Key_wait = Main.Pad_repeat_time;
  }
  G.System_flg |= SYS_PAD_REPEAT;
}

void Pad_rep_set(unsigned long Mask, unsigned short Data) {
  Main.Pad_rmask = Mask;
  *(unsigned short *)&Main.Pad_wait_time = Data;
}

void Rumble_pulse(ulong Time, ulong Delay) {
  Rumble_flg = 1;
  if (Rumble_count(Rumble_on) < 32 && Time) {
    pRumble_on = Rumble_find_free(Rumble_on);
    pRumble_on->Active = 1;
    pRumble_on->Time = Time;
    pRumble_on->Power = Time != 0;
    pRumble_on->Delay = Delay;
    pRumble_on->Step = 0;
  }
}

void Rumble_set(ulong Time, ulong Power, ulong Delay) {
  Rumble_flg = 1;
  if (Rumble_count(Rumble_pow) < 32 && Time) {
    pRumble_pow = Rumble_find_free(Rumble_pow);
    pRumble_pow->Active = 1;
    pRumble_pow->Time = Time;
    pRumble_pow->Power = Power;
    pRumble_pow->Delay = Delay;
    pRumble_pow->Step = 0;
  }
}

void Rumble_ramp(long Time, long From, long To, ulong Delay) {
  Rumble_flg = 1;
  if (Rumble_count(Rumble_pow) < 32 && Time) {
    pRumble_pow = Rumble_find_free(Rumble_pow);
    pRumble_pow->Active = 1;
    pRumble_pow->Time = Time;
    pRumble_pow->Delay = Delay;
    pRumble_pow->Level = From << 7;
    pRumble_pow->Step = ((To - From) << 7) / Time;
  }
}

void Rumble_clear(void) {
  ulong i;

  for (i = 0; i < 33; i++) {
    Rumble_on[i].Active = 0;
    Rumble_pow[i].Active = 0;
  }
  pRumble_on = Rumble_on;
  pRumble_pow = Rumble_pow;
  Rumble_power[1] = 0;
  Rumble_power[0] = 0;
}

ulong Rumble_step(RUMBLE *p) {
  uchar Max = 0;
  ulong i;

  for (i = 0; i < 32; i++, p++) {
    if (p->Active) {
      if (p->Delay) {
        p->Delay--;
      } else {
        if (--p->Time == 0) {
          p->Active = 0;
        }
        if (p->Step) {
          p->Level += p->Step;
          p->Power = p->Level >> 7;
        }
        if (Max < p->Power) {
          Max = p->Power;
        }
      }
    }
  }
  return Max;
}

RUMBLE *Rumble_find_free(RUMBLE *p) {
  ulong i;

  for (i = 0; i < 32; i++, p++) {
    if (!p->Active) {
      break;
    }
  }
  return p;
}

ulong Rumble_count(RUMBLE *p) {
  ulong n = 0;
  ulong i;

  for (i = 0; i < 32; i++, p++) {
    if (p->Active) {
      n++;
    }
  }
  return n;
}

RUMBLE *pRumble_on = (void *)&Rumble_on;
RUMBLE *pRumble_pow = (void *)&Rumble_pow;
ulong Pad_menu_flg = 0;
ushort Key_type[16] = {
  PAD_UP, PAD_RIGHT, PAD_DOWN, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_A_Z, PAD_A_Z, PAD_R, PAD_B_RUN,
  PAD_LEFT, PAD_RIGHT, PAD_A_Z, PAD_B_CANCEL, PAD_START, 0
};
ulong Dpad_enable = 1;
ulong Stp_bak = 0;
uchar Key_wait = 1;
uchar D_8010BFD5 = 0x00;
ushort D_8010BFD6 = 0x0000;
RUMBLE Rumble_on[33] = {
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0}
};
ushort D_8010C122 = 0x0000;
RUMBLE Rumble_pow[33] = {
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0}
};
ushort D_8010C26E = 0x0000;
ulong D_8010C270 = 0x00000000;
ulong Stick_trg = 0;
ulong Stick_key = 0;
ulong D_8010C27C = 0x00000000;
