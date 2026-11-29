#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

#define CTRL_PUT(k, v)              \
  {                                 \
    ulong n = k;                    \
    if (Set != 0xff) {              \
      midi_ctrl[Set][Ch][n] = v;   \
    } else {                        \
      fx_ctrl[Ch][n] = v;        \
    }                               \
  }

extern uchar synthMaxMusic;
extern uchar synthMaxSFX;
extern SND_PLAYBACKINFO synthPbInfo;
ushort GetInputValue(SND_VOICE_SLOT *p, SND_INPUT *pIn);
void inpSetMidiCtrl14(uchar Code, uchar a, uchar b, ushort v);
ulong inpGetMidiCtrl(uchar Code, uchar a, uchar b);
void dataInit(void);
long Snd_drv_init_thread(long *pFreq, ushort a, ushort b, ulong Flg);
long Snd_drv_init(long *pFreq, ushort a, ushort b, ulong Flg);
void synthInit(long Freq);
void seqInit(void);
void snd_drv_exit(void);
void snd_drv_stop(void);
void s3dExit(void);
void dataInitStack(void);
void streamInit(void);
void s3dInit(void);

/* the deferred inline functions, written at the end in this order */
void inpSetMidiCtrl(uchar a, uchar b, uchar c, uchar v);
void midi_ctrl_set2(uchar a, uchar b, uchar v);
uchar midi_ctrl_get2(uchar a, uchar b);
void inpSetMidiPortState(uchar a, uchar b, uchar v);
uchar inpGetMidiPortState(uchar a, uchar b);
void ctrl_defaults_init(SND_VOICE_SLOT *p);
ushort inpGetVolume(SND_VOICE_SLOT *p);
ushort inpGetPanning(SND_VOICE_SLOT *p);
ushort inpGetSurPanning(SND_VOICE_SLOT *p);
ushort inpGetPitchBend(SND_VOICE_SLOT *p);
ushort inpGetDoppler(SND_VOICE_SLOT *p);
ushort inpGetModulation(SND_VOICE_SLOT *p);
ushort inpGetPedal(SND_VOICE_SLOT *p);
ushort inpGetPortamento(SND_VOICE_SLOT *p);
ushort inpGetReverb(SND_VOICE_SLOT *p);
uchar ctrl_map_code(uchar x);
ushort varGet(SND_VOICE_SLOT *p, uchar Code);
void varSet(SND_VOICE_SLOT *p, uchar i, short v);

uchar midi_lastNote[128] BSS = {0};
uchar fx_lastNote[32] BSS = {0};
uchar midi_ctrl[8][16][134] BSS = {0};
uchar fx_ctrl[32][134] BSS = {0};
uchar midi_portstate[128] BSS = {0};
uchar fx_portstate[32] BSS = {0};

inline uchar ctrl_map_code(uchar x) {
  switch (x) {
    case 0x80:
      x = 0x80;
      break;
    case 0x81:
      x = 0x82;
      break;
    case 0x82:
      x = 0xa0;
      break;
    case 0x83:
      x = 0xa1;
      break;
    case 0x84:
      x = 0x83;
      break;
    case 0x85:
      x = 0x84;
      break;
  }
  return x;
}

long sndInit(long Freq, uchar Voices, uchar a, uchar b, ushort c, ulong Flg) {
  long r;
  long f;

  sndActive = 0;
  if (Voices <= 0x20) {
    synthVoiceNum = Voices;
  } else {
    synthVoiceNum = 0x20;
  }
  synthMaxMusic = a;
  synthMaxSFX = b;
  r = Snd_drv_init_thread(&Freq, synthVoiceNum, c, Flg);
  if (r == 0) {
    f = Freq;
    dataInitStack();
    dataInit();
    seqInit();
    Voice_check_busy = 0;
    synthInit(f);
    streamInit();
    s3dInit();
    sndActive = 1;
  }
  return r;
}

void sndQuit(void) {
  if (sndActive) {
    snd_drv_exit();
    s3dExit();
    sndActive = 0;
  }
}

long sndInitDirect(long Freq, uchar Voices, uchar a, uchar b, ushort c, ulong Flg) {
  long r;
  long f;

  sndActive = 0;
  if (Voices <= 0x20) {
    synthVoiceNum = Voices;
  } else {
    synthVoiceNum = 0x20;
  }
  synthMaxMusic = a;
  synthMaxSFX = b;
  r = Snd_drv_init(&Freq, synthVoiceNum, c, Flg);
  if (r == 0) {
    f = Freq;
    dataInitStack();
    dataInit();
    seqInit();
    Voice_check_busy = 0;
    synthInit(f);
    streamInit();
    s3dInit();
    sndActive = 1;
  }
  return r;
}

void sndQuitDirect(void) {
  if (sndActive) {
    snd_drv_stop();
    s3dExit();
    sndActive = 0;
  }
}

uchar sndIsInstalled(void) {
  return sndActive;
}

SND_PLAYBACKINFO *sndGetPlayBackInfo(void) {
  if (sndActive) {
    return &synthPbInfo;
  }
  return NULL;
}

void func_800AB7D8(void) {
}

inline void inpSetMidiCtrl(uchar a, uchar b, uchar c, uchar v) {
  if (c != 0xff) {
    midi_ctrl[c][b][a] = v & 0x7f;
  } else {
    fx_ctrl[b][a] = v & 0x7f;
  }
}

void inpSetMidiCtrl14(uchar Ctrl, uchar Ch, uchar Set, ushort v) {
  if (Ctrl < 64) {
    inpSetMidiCtrl(Ctrl & 31, Ch, Set, v >> 7);
    inpSetMidiCtrl((Ctrl & 31) + 32, Ch, Set, v & 0x7f);
  } else if (Ctrl == 128 || Ctrl == 129) {
    inpSetMidiCtrl(Ctrl & 254, Ch, Set, v >> 7);
    inpSetMidiCtrl((Ctrl & 254) + 1, Ch, Set, v & 0x7f);
  } else {
    inpSetMidiCtrl(Ctrl, Ch, Set, v >> 7);
  }
}

void inpResetMidiCtrl(uchar Ch, uchar Set) {
  ulong i;

  if (Set != 0xff) {
    for (i = 0; i < 134; i++) {
      midi_ctrl[Set][Ch][i] = 0;
    }
  } else {
    for (i = 0; i < 134; i++) {
      fx_ctrl[Ch][i] = 0;
    }
  }
  CTRL_PUT(7, 0x7f);
  CTRL_PUT(10, 0x40);
  CTRL_PUT(0x80, 0x40);
  CTRL_PUT(0x81, 0);
  CTRL_PUT(0x40, 0);
  CTRL_PUT(0x41, 0);
  CTRL_PUT(0x5b, 0);
  CTRL_PUT(0x83, 0);
  CTRL_PUT(0x84, 0x40);
  CTRL_PUT(0x85, 0);
  midi_ctrl_set2(Ch, Set, 0xff);
  inpSetMidiPortState(Ch, Set, 0);
}

ulong inpGetMidiCtrl(uchar Code, uchar a, uchar b) {
  ulong hi;
  ulong lo;

  if (b != 0xff) {
    if (Code < 0x40) {
      hi = midi_ctrl[b][a][Code & 0x1f] << 7;
      lo = midi_ctrl[b][a][(Code & 0x1f) + 0x20];
      return lo | hi;
    } else if ((uchar)(Code + 0x80) < 2) {
      hi = midi_ctrl[b][a][Code & 0xfe] << 7;
      lo = midi_ctrl[b][a][(Code & 0xfe) + 1];
      return lo | hi;
    } else if (Code < 0x46) {
      return midi_ctrl[b][a][Code] < 0x40 ? 0 : 0x3fff;
    } else if ((uchar)(Code - 0x60) < 6) {
      return 0;
    } else {
      return midi_ctrl[b][a][Code] << 7;
    }
  } else {
    if (Code < 0x40) {
      hi = fx_ctrl[a][Code & 0x1f] << 7;
      lo = fx_ctrl[a][(Code & 0x1f) + 0x20];
      return lo | hi;
    } else if ((uchar)(Code + 0x80) < 2) {
      hi = fx_ctrl[a][Code & 0xfe] << 7;
      lo = fx_ctrl[a][(Code & 0xfe) + 1];
      return lo | hi;
    } else if (Code < 0x46) {
      return fx_ctrl[a][Code] < 0x40 ? 0 : 0x3fff;
    } else if ((uchar)(Code - 0x60) < 6) {
      return 0;
    } else {
      return fx_ctrl[a][Code] << 7;
    }
  }
}

ushort GetInputValue(SND_VOICE_SLOT *p, SND_INPUT *pIn) {
  ulong i;
  ulong Value;
  long Sv;
  long t;
  long c;
  uchar Ctrl;

  Value = 0;
  for (i = 0; i < pIn->Num; i++) {
    Ctrl = pIn->F[i].Ctrl;
    if (Ctrl == 0x80 || Ctrl == 1 || Ctrl == 10 || Ctrl == 0xa0 || Ctrl == 0xa1 || Ctrl == 0x83 || Ctrl == 0x84) {
      switch (Ctrl) {
        case 0xa0:
          t = (short)p->Lfo[0].Value << 1;
          break;
        case 0xa1:
          t = (short)p->Lfo[1].Value << 1;
          break;
        default:
          t = (ushort)inpGetMidiCtrl(Ctrl, p->midi, p->midiSet) - 0x2000;
          break;
      }
      t = (t * pIn->F[i].Scale) >> 8;
      t = t < -0x2000 ? (t = -0x2000) : t > 0x1fff ? 0x1fff : t;
      switch (pIn->F[i].Comb) {
        case 0:
          Sv = t;
          break;
        case 1:
          c = t - 0x2000;
          Sv = Value + c;
          Sv = Sv < -0x2000 ? -0x2000 : Sv > 0x1fff ? 0x1fff : Sv;
          break;
        case 2:
          Sv = ((long)(Value - 0x2000) * t) >> 13;
          Sv = Sv < -0x2000 ? -0x2000 : Sv > 0x1fff ? 0x1fff : Sv;
          break;
      }
      Value = Sv + 0x2000;
    } else {
      t = ((ushort)inpGetMidiCtrl(Ctrl, p->midi, p->midiSet) * pIn->F[i].Scale) >> 8;
      if (t >= 0x4000) {
        t = 0x3fff;
      }
      switch (pIn->F[i].Comb) {
        case 0:
          Value = t;
          break;
        case 1:
          Value += t;
          Value = Value > 0x3fff ? 0x3fff : Value;
          break;
        case 2:
          Value = (Value * t) >> 14;
          Value = Value > 0x3fff ? 0x3fff : Value;
          break;
      }
    }
  }
  return Value;
}

inline void midi_ctrl_set2(uchar a, uchar b, uchar v) {
  if (b != 0xff) {
    midi_lastNote[a + b * 16] = v;
  } else {
    fx_lastNote[a] = v;
  }
}

inline uchar midi_ctrl_get2(uchar a, uchar b) {
  if (b != 0xff) {
    return midi_lastNote[a + b * 16];
  }
  return fx_lastNote[a];
}

inline void inpSetMidiPortState(uchar a, uchar b, uchar v) {
  if (b != 0xff) {
    midi_portstate[a + b * 16] = v;
  } else {
    fx_portstate[a] = v;
  }
}

inline uchar inpGetMidiPortState(uchar a, uchar b) {
  if (b != 0xff) {
    return midi_portstate[a + b * 16];
  }
  return fx_portstate[a];
}

inline void ctrl_defaults_init(SND_VOICE_SLOT *p) {
  p->Input[0].F[0].Ctrl = 0x7;
  p->Input[0].F[0].Comb = 0;
  p->Input[0].F[0].Scale = 0x100;
  p->Input[0].Num = 1;
  p->Input[1].F[0].Ctrl = 0xa;
  p->Input[1].F[0].Comb = 0;
  p->Input[1].F[0].Scale = 0x100;
  p->Input[1].Num = 1;
  p->Input[2].F[0].Ctrl = 0x83;
  p->Input[2].F[0].Comb = 0;
  p->Input[2].F[0].Scale = 0x100;
  p->Input[2].Num = 1;
  p->Input[3].F[0].Ctrl = 0x80;
  p->Input[3].F[0].Comb = 0;
  p->Input[3].F[0].Scale = 0x100;
  p->Input[3].Num = 1;
  p->Input[5].F[0].Ctrl = 0x1;
  p->Input[5].F[0].Comb = 0;
  p->Input[5].F[0].Scale = 0x100;
  p->Input[5].Num = 1;
  p->Input[6].F[0].Ctrl = 0x40;
  p->Input[6].F[0].Comb = 0;
  p->Input[6].F[0].Scale = 0x100;
  p->Input[6].Num = 1;
  p->Input[7].F[0].Ctrl = 0x41;
  p->Input[7].F[0].Comb = 0;
  p->Input[7].F[0].Scale = 0x100;
  p->Input[7].Num = 1;
  p->Input[8].F[0].Ctrl = 0x5b;
  p->Input[8].F[0].Comb = 0;
  p->Input[8].F[0].Scale = 0x100;
  p->Input[8].Num = 1;
  p->Input[4].F[0].Ctrl = 0x84;
  p->Input[4].F[0].Comb = 0;
  p->Input[4].F[0].Scale = 0x100;
  p->Input[4].Num = 1;
}

inline ushort inpGetVolume(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[0]);
}

inline ushort inpGetPanning(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[1]);
}

inline ushort inpGetSurPanning(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[2]);
}

inline ushort inpGetPitchBend(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[3]);
}

inline ushort inpGetDoppler(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[4]);
}

inline ushort inpGetModulation(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[5]);
}

inline ushort inpGetPedal(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[6]);
}

inline ushort inpGetPortamento(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[7]);
}

inline ushort inpGetReverb(SND_VOICE_SLOT *p) {
  return GetInputValue(p, &p->Input[8]);
}

inline ushort varGet(SND_VOICE_SLOT *p, uchar Code) {
  uchar c;
  ulong r;

  c = Code;
  switch (Code) {
    case 0x80:
      c = 0x80;
      break;
    case 0x81:
      c = 0x82;
      break;
    case 0x82:
      c = 0xa0;
      break;
    case 0x83:
      c = 0xa1;
      break;
    case 0x84:
      c = 0x83;
      break;
    case 0x85:
      c = 0x84;
      break;
  }
  switch (c) {
    case 0xa0:
      r = p->Lfo[0].Value * 2 + 0x2000;
      break;
    case 0xa1:
      r = p->Lfo[1].Value * 2 + 0x2000;
      break;
    default:
      if (p->midi != 0xff) {
        r = inpGetMidiCtrl(Code, p->midi, p->midiSet);
      } else {
        r = 0;
      }
      break;
  }
  return r;
}

inline void varSet(SND_VOICE_SLOT *p, uchar i, short v) {
  v = v < 0 ? 0 : v > 0x3fff ? 0x3fff : v;
  switch (ctrl_map_code(i)) {
    case 0xa1:
    case 0xa0:
      break;
    default:
      if (p->midi != 0xff) {
        inpSetMidiCtrl14(i, p->midi, p->midiSet, v);
      }
      break;
  }
}
