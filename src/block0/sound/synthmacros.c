#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

typedef struct {
  uchar Smp_end;
  uchar Rnd;
  uchar Key_off;
  ushort Time;
  ushort Flags;
} SND_WAIT;

extern SND_HOOKS salHooks;
extern uchar synth_last_fxstarted[];
extern uchar synth_last_started[][16];
extern SND_VOICE_SLOT synthVoice[];
extern uchar synthIsMono;
extern long synthDeltaTime;
extern short synthGlobalVariable[16];
extern uchar synthGuard;
extern SND_PARAM newsmp;
extern ushort kf[];

void seqKillAllInstances(void);
void s3dKillAllEmitter(void);
void synthKillAllVoices(uchar f);
void Snd_reverb_update(void);
void Snd_reverb_free(void);
void Snd_drv_halt(void);
uchar hwIsActive(long n);
uchar hwGlobalActivity(void);
void hwInitSamplePlayback(long n, SND_PARAM *p, uchar Reset);
void hwBreak(long n);
void synthVolume(uchar Vol, ushort Time, uchar Group, uchar d, long e);
void group_volume_set(uchar a, ushort b, uchar c);
ulong fx_set_ctrl14_84(ulong Id, ushort v);
ulong synthFXStart(ushort a, uchar b, uchar c);
void voiceFree(SND_VOICE_SLOT *p);
ulong fx_set_volume(ulong Id, uchar v);
void midi_ctrl_set2(uchar a, uchar b, uchar v);
ulong vidMakeNew(SND_VOICE_SLOT *p);
void *dataGetFX(ushort Id);
void vidRemoveVoiceReferences(SND_VOICE_SLOT *p);
ushort varGet(SND_VOICE_SLOT *p, uchar Code);
uchar *dataGetCurve(ushort Id);
void voiceSetPriority(SND_VOICE_SLOT *p, uchar n);
void inpSetMidiCtrl(uchar a, uchar b, uchar c, uchar v);
void inpSetMidiPortState(uchar a, uchar b, uchar v);
ulong fx_set_pan(ulong Id, uchar v);
ulong fx_set_ctrl_83(ulong Id, uchar v);
void varSet(SND_VOICE_SLOT *p, uchar i, short v);
ulong macStart(ulong Id, ushort AllocId, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step,
               ushort Track, uchar NewVid, uchar Studio);
uchar mcmdWait(SND_VOICE_SLOT *p, SND_WAIT *q);
ulong dataGetMacro(ulong Id);
ulong voiceAllocate(uchar Prio, uchar Max, ushort AllocId, uchar Fx);
void inpResetMidiCtrl(uchar Ch, uchar Set);

/* the deferred inline functions, written at the end in this order */
uchar voiceIsLastStarted(SND_VOICE_SLOT *p);
ulong sndFXModulation(ulong Id, ushort v);
ulong sndFXReverb(ulong Id, uchar v);
ulong sndFXPedal(ulong Id, uchar v);
void sndSetHooks(SND_HOOKS *p);
void snd_halt(void);
void sndVolume(uchar a, ushort b, uchar c);
void sndMasterVolume(uchar Vol, ushort Time, uchar Music, uchar Fx);
void sndOutputMode(uchar x);
void snd_group_volume(uchar a, ushort b, uchar c);
void sndSilence(void);
uchar sndIsIdle(void);
ulong sndFXStart(ushort a, uchar b, uchar c);
ulong sndFXCheck(ulong Id);
ulong sndFXKeyOff(ulong Id);
ulong sndFXPanning(ulong Id, uchar v);
ulong sndFXSurroundPanning(ulong Id, uchar v);
ulong sndFXPitchBend(ulong Id, ushort v);
ulong sndFXDoppler(ulong Id, ushort v);
ulong sndFXVolume(ulong Id, uchar v);
void sndFXAssignVolGroup2FXId(ushort Id, uchar Prio);
short sndReadFlag(ulong n);
short sndWriteFlag(ulong n, short v);
void snd_reverb_update(void);
void Snd_reverb_release(void);

static inline ulong TranslateVolume(ulong Vol, ushort Curve) {
  uchar *c;
  ulong Hi;
  ulong Lo;
  long d;

  if (Curve && (c = dataGetCurve(Curve))) {
    Hi = (Vol >> 16) & 0xffff;
    Lo = Vol & 0xffff;
    if (Hi < 0x7f) {
      d = (c[Hi + 1] - c[Hi]) * Lo;
      Vol = (c[Hi] << 16) + d;
    } else {
      Vol = c[Hi] << 16;
    }
  }
  return Vol;
}

static inline short Var_get(SND_VOICE_SLOT *p, uchar Ctrl, uchar i) {
  if (Ctrl) {
    return varGet(p, i);
  }
  i &= 0x1f;
  return i < 16 ? p->Var[i] : synthGlobalVariable[i - 16];
}

static inline void Var_set(SND_VOICE_SLOT *p, uchar Ctrl, uchar i, short v) {
  if (Ctrl) {
    varSet(p, i, v);
    return;
  }
  i &= 0x1f;
  if (i < 16) {
    p->Var[i] = v;
    return;
  }
  synthGlobalVariable[i - 16] = v;
}
ulong fx_set_ctrl14_80(ulong Id, ushort v);
void synthSetMusicVolumeType(uchar n, uchar v);
ulong synthFXStart(ushort Id, uchar a, uchar b);
void synthInitPortamento(SND_VOICE_SLOT *p);
void sndConvertMs(ulong *p);
void sndConvertTicks(ulong *p, SND_VOICE_SLOT *pSmp);
ulong sndConvert2Ms(ulong x);
void ctrl_defaults_init(SND_VOICE_SLOT *p);
ushort inpGetModulation(SND_VOICE_SLOT *p);
long dataGetSample(ushort Id, SND_PARAM *pOut);

uchar mcmdWait(SND_VOICE_SLOT *p, SND_WAIT *q) {
  ulong t;
  uchar f;

  t = q->Time;
  if (t != 0) {
    if ((*(ulong *)&q->Smp_end >> 8) & 1) {
      if (p->cFlags & 8) {
        return 0;
      }
      p->cFlags |= 4;
    } else {
      p->cFlags &= ~4;
    }
    if (q->Smp_end & 1) {
      if (!(p->cFlags & 0x20) && !hwIsActive((uchar)p->id)) {
        return 0;
      }
      p->cFlags |= 0x100000;
    } else {
      p->cFlags &= ~0x100000;
    }
    if (*(ushort *)&q->Smp_end & 1) {
      t = sndRand() % t;
    }
    if (t != 0xffff) {
      if ((f = ((uchar)(*(ulong *)&q->Time >> 8) & 1) != 0)) {
        sndConvertMs(&t);
      } else {
        sndConvertTicks(&t, p);
      }
      if (f) {
        p->wait = p->macStartTime + t;
      } else {
        p->wait = p->waitTime + t;
        if (!(p->macStartTime < p->wait)) {
          p->waitTime = p->wait;
          p->wait = 0;
        }
      }
    } else {
      p->wait = -1;
    }
    return p->wait != 0;
  }
  return 0;
}

inline uchar voiceIsLastStarted(SND_VOICE_SLOT *p) {
  uchar Id;

  if (p->id != -1 && p->midi != 0xff) {
    Id = (uchar)p->id;
    if (p->midiSet == 0xff) {
      if (synth_last_fxstarted[Id] == Id) {
        return 1;
      }
    } else if (synth_last_started[p->midiSet][p->midi] == Id) {
      return 1;
    }
  }
  return 0;
}

static inline ulong oct_more(ulong x, ulong o) {
  return x >> (o + 1);
}

static inline ulong key_rate(long k) {
  return kf[k];
}

typedef struct {
  ushort a;
  ushort b;
  ushort c;
  ushort d;
} MAC_ADSR;

typedef struct {
  ulong para[2];
} MSTEP;

extern MSTEP cstep;
extern uchar DebugMacroSteps;
extern uchar Adsr_skip_flg;
void voice_set_env(long n, ushort *p);
void hwRelease(long n, uchar Flg);
ulong hwFrq2Pitch(ulong n);
ulong mcmdSetPitch(SND_VOICE_SLOT *p, ulong *q);
uchar ctrl_map_code(uchar x);
uchar midi_ctrl_get2(uchar a, uchar b);
long mcmdLoop(SND_VOICE_SLOT *p, ulong *q);
ulong mcmdVibrato(SND_VOICE_SLOT *p, ulong *q);
ulong mcmdPlayMacro(SND_VOICE_SLOT *p, ulong *q);

static inline uchar mcmdEndOfMacro(SND_VOICE_SLOT *p) {
  vidRemoveVoiceReferences(p);
  voiceFree(p);
  return 1;
}

static inline uchar mcmdReturn(SND_VOICE_SLOT *p, MSTEP *q) {
  if ((uchar)(q->para[0] >> 8) && p->callAddr) {
    p->addr = p->callAddr;
    p->curAddr = p->callCurAddr;
    return 0;
  }
  return mcmdEndOfMacro(p);
}

static inline void mcmdIfKey(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;

  if (p->curNote < (uchar)(q->para[0] >> 8)) {
    return;
  }
  if ((addr = dataGetMacro(q->para[0] >> 16))) {
    p->addr = addr;
    p->curAddr = addr + (ushort)q->para[1] * 8;
  }
}

static inline void mcmdIfVelocity(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;

  if ((ushort)(p->volume >> 16) < (uchar)(q->para[0] >> 8)) {
    return;
  }
  if ((addr = dataGetMacro(q->para[0] >> 16))) {
    p->addr = addr;
    p->curAddr = addr + (ushort)q->para[1] * 8;
  }
}

static inline uchar mcmdGosub(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;

  if ((addr = dataGetMacro((ushort)(q->para[0] >> 16)))) {
    p->callAddr = p->addr;
    p->callCurAddr = p->curAddr;
    p->addr = addr;
    p->curAddr = addr + (ushort)q->para[1] * 8;
    return 0;
  }
  return mcmdEndOfMacro(p);
}

static inline uchar mcmdWaitMs(SND_VOICE_SLOT *p, MSTEP *q) {
  ((uchar *)q)[6] = 1;
  return mcmdWait(p, (SND_WAIT *)q);
}

static inline void mcmdSendKeyOff(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong id;
  ulong i;
  ulong v;

  id = (p->orgNote + (uchar)(q->para[0] >> 8)) << 8;
  id |= (ushort)(q->para[0] >> 16) << 16;
  for (i = 0; i < synthVoiceNum; i++) {
    if (synthVoice[i].id == (id | i)) {
      v = id | i;
      if (v != -1 && synthVoice[v & 0xff].id == v) {
        synthVoice[v & 0xff].cFlags |= 8;
      }
    }
  }
}

static inline void mcmdIfModulation(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;
  uchar mod;

  if (p->midi == 0xff) {
    return;
  }
  mod = inpGetModulation(p) >> 7;
  if (mod < (uchar)(q->para[0] >> 8)) {
    return;
  }
  if ((addr = dataGetMacro(q->para[0] >> 16))) {
    p->addr = addr;
    p->curAddr = addr + (ushort)q->para[1] * 8;
  }
}

static inline void mcmdSetPianoPanning(SND_VOICE_SLOT *p, MSTEP *q) {
  long delta;
  long scale;

  delta = (p->curNote << 16) - ((uchar)(q->para[0] >> 16) << 16);
  scale = (signed char)(uchar)(q->para[0] >> 8);
  delta = (delta * scale) >> 7;
  delta += (uchar)(q->para[0] >> 24) << 16;
  delta = delta < 0 ? 0 : delta > 0x7f0000 ? 0x7f0000 : delta;
  p->panning = delta;
}

static inline void mcmdSetADSR(SND_VOICE_SLOT *p, MSTEP *q) {
  uchar *c;
  MAC_ADSR A;

  if (synthGuard != 0 && synthGuard != 0x2a) {
    if (!(Adsr_skip_flg ^= 1)) {
      return;
    }
  }
  if ((c = dataGetCurve((ushort)(q->para[0] >> 8)))) {
    A.a = ((ushort *)c)[0] >> 8 | ((ushort *)c)[0] << 8;
    A.b = ((ushort *)c)[1] >> 8 | ((ushort *)c)[1] << 8;
    A.c = ((ushort *)c)[2] >> 8 | ((ushort *)c)[2] << 8;
    A.d = ((ushort *)c)[3] >> 8 | ((ushort *)c)[3] << 8;
    voice_set_env((uchar)p->id, &A.a);
    p->cFlags |= 0x200;
  }
}

static inline void mcmdScaleVolume(SND_VOICE_SLOT *p, MSTEP *q) {
  ushort curve;

  if ((uchar)(q->para[1] >> 8) == 0) {
    p->volume = (p->volume * (uchar)(q->para[0] >> 8)) >> 7;
  } else {
    p->volume = (p->orgVolume * (uchar)(q->para[0] >> 8)) >> 7;
  }
  p->volume += (uchar)(q->para[0] >> 16) << 16;
  if (p->volume > 0x7f0000) {
    p->volume = 0x7f0000;
  }
  curve = (uchar)q->para[1];
  curve |= (uchar)(q->para[0] >> 24) << 8;
  p->volume = TranslateVolume(p->volume, curve);
}

static inline void mcmdSetPanning(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong width;
  ulong mstime;

  p->cFlags |= 0x10000;
  width = p->panTime = (ushort)(q->para[0] >> 16);
  sndConvertMs(&p->panTime);
  mstime = (signed char)q->para[1];
  p->panning = (uchar)(q->para[0] >> 8) << 16;
  p->panTarget = (mstime << 16) + p->panning;
  if (p->panTime) {
    p->panDelta = (mstime << 16) / width;
  } else {
    p->panDelta = mstime << 16;
  }
}

static inline void mcmdIfRandom(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;

  if ((uchar)sndRand() < (uchar)(q->para[0] >> 8)) {
    return;
  }
  if ((addr = dataGetMacro(q->para[0] >> 16))) {
    p->addr = addr;
    p->curAddr = addr + (ushort)q->para[1] * 8;
  }
}

static inline uchar mcmdSetKey(SND_VOICE_SLOT *p, MSTEP *q) {
  p->curNote = (uchar)(q->para[0] >> 8) & 0x7f;
  p->curDetune = q->para[0] >> 16;
  if (voiceIsLastStarted(p)) {
    midi_ctrl_set2(p->midi, p->midiSet, (uchar)p->curNote);
  }
  q->para[0] = 4;
  return mcmdWait(p, (SND_WAIT *)q);
}

static inline uchar mcmdLastKey(SND_VOICE_SLOT *p, MSTEP *q) {
  p->curNote = p->lastNote + (signed char)(uchar)(q->para[0] >> 8);
  p->curNote = (short)p->curNote < 0 ? 0 : p->curNote > 0x7f ? 0x7f : p->curNote;
  p->curDetune = q->para[0] >> 16;
  if (p->midi != 0xff) {
    midi_ctrl_set2(p->midi, p->midiSet, (uchar)p->curNote);
  }
  q->para[0] = 4;
  return mcmdWait(p, (SND_WAIT *)q);
}

static inline void mcmdPortamento(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong time;

  p->portType = q->para[0] >> 16;
  time = (ushort)(q->para[1] >> 16);
  if ((uchar)(q->para[1] >> 8) & 1) {
    sndConvertMs(&time);
  } else {
    sndConvertTicks(&time, p);
  }
  p->portDuration = time;
  switch ((uchar)(q->para[0] >> 8)) {
    case 0:
      p->cFlags &= ~0x800;
      p->cFlags |= 0x1000;
      if (p->midi != 0xff) {
        inpSetMidiPortState(p->midi, p->midiSet, 0);
      }
      break;
    case 1:
      if (!(p->cFlags & 0x800)) {
        synthInitPortamento(p);
      }
      p->cFlags |= 0x1800;
      break;
  }
}

static inline uchar mcmdPitchSweep(SND_VOICE_SLOT *p, MSTEP *q, long num) {
  long delta;

  p->sweepOff[num] = 0;
  p->sweepNum[num] = q->para[0] >> 8;
  p->sweepCnt[num] = p->sweepNum[num];
  delta = (short)(q->para[0] >> 16);
  if (delta >= 0) {
    delta = hwFrq2Pitch(delta);
  } else {
    delta = -hwFrq2Pitch(-delta);
  }
  p->sweepAdd[num] = delta << 16;
  q->para[0] = 0;
  return mcmdWait(p, (SND_WAIT *)q);
}

static inline void mcmdTrapEvent(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong addr;

  if ((addr = dataGetMacro((ushort)(q->para[0] >> 16)))) {
    p->trapEventAddr = addr;
    p->trapEventCurAddr = addr + (ushort)q->para[1] * 8;
  }
}

static inline void mcmdAddAgeCounter(SND_VOICE_SLOT *p, MSTEP *q) {
  short step;
  long age;

  step = (ushort)(q->para[0] >> 16);
  age = (p->age >> 15) + step;
  if (age < 0) {
    p->age = 0;
  } else if (age > 0xffff) {
    p->age = 0x7fff8000;
  } else {
    p->age = age << 15;
  }
}

static inline void mcmdAddPriority(SND_VOICE_SLOT *p, MSTEP *q) {
  short add;
  short prio;

  add = (ushort)(q->para[0] >> 16);
  prio = p->prio + add;
  prio = (prio < 0) ? 0 : (prio > 0xff) ? 0xff : prio;
  voiceSetPriority(p, prio);
}

static inline void mcmdSetAgeCounterSpeed(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong time = q->para[1];

  if (time != 0) {
    p->ageSpeed = (p->age >> 8) / time;
  } else {
    p->ageSpeed = 0;
  }
}

static inline void mcmdSetAgeCounterByVolume(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong age;

  age = (ushort)(q->para[0] >> 16) + (((p->volume >> 16) * (ushort)q->para[1]) >> 7);
  p->age = age > 60000 ? 0x75300000 : age << 15;
}

static inline void mcmdSelectSource(SND_VOICE_SLOT *p, MSTEP *q, SND_INPUT *pIn, ulong Flag) {
  uchar Comb;
  uchar n;

  Comb = (uchar)q->para[1];
  if (!(p->cFlags & Flag) || !Comb) {
    p->cFlags |= Flag;
    pIn->Num = 0;
  }
  n = pIn->Num;
  if (n < 4) {
    pIn->Num = n + 1;
    pIn->F[n].Ctrl = ctrl_map_code(((uchar *)q)[2]);
    pIn->F[n].Comb = Comb;
    pIn->F[n].Scale = (short)(q->para[0] >> 16) * 256 / 100;
  }
}

static inline void mcmdSetupLFO(SND_VOICE_SLOT *p, MSTEP *q) {
  ulong time;
  uchar n;

  n = (uchar)(q->para[0] >> 8);
  time = q->para[0] >> 16;
  sndConvertMs(&time);
  if (p->Lfo[n].Period) {
    p->Lfo[n].Time = 0;
  }
  p->Lfo[n].Period = time;
}

static inline void mcmdStopSample(SND_VOICE_SLOT *p) {
  hwRelease((uchar)p->id, 1);
}

static inline void mcmdKeyOff(SND_VOICE_SLOT *p) {
  p->cFlags |= 0x80;
}

static inline void mcmdUntrapEvent(SND_VOICE_SLOT *p, MSTEP *q) {
  p->trapEventCurAddr = 0;
  p->trapEventAddr = 0;
}

static inline void mcmdSetAgeCounter(SND_VOICE_SLOT *p, MSTEP *q) {
  p->age = (ushort)(q->para[0] >> 16) << 15;
}

static inline void mcmdSendFlag(MSTEP *q) {
  synthGlobalVariable[(uchar)(q->para[0] >> 8)] = (uchar)(q->para[0] >> 16);
}

static inline void mcmdSetPitchWheelRange(SND_VOICE_SLOT *p, MSTEP *q) {
  p->pbLowerKeyRange = q->para[0] >> 16;
  p->pbUpperKeyRange = q->para[0] >> 8;
}

static inline void mcmdScaleReverb(SND_VOICE_SLOT *p, MSTEP *q) {
  p->revVolScale = q->para[0] >> 8;
  p->revVolOffset = q->para[0] >> 16;
}

static inline void mcmdSetPitchbendAfterKeyOff(SND_VOICE_SLOT *p) {
  p->cFlags |= 0x40000;
}

static inline void mcmdSetPriority(SND_VOICE_SLOT *p, MSTEP *q) {
  voiceSetPriority(p, q->para[0] >> 8);
}

static inline void mcmdSetVarImmediate(SND_VOICE_SLOT *p, MSTEP *q) {
  Var_set(p, q->para[0] >> 8, q->para[0] >> 16, (short)q->para[1]);
}

static inline uchar mcmdDefault(void) {
  return 0;
}

static inline void voiceSetLastStarted_i(SND_VOICE_SLOT *p) {
  uchar Id;

  if (p->id != -1 && p->midi != 0xff) {
    Id = (uchar)p->id;
    if (p->midiSet == 0xff) {
      synth_last_fxstarted[Id] = Id;
    } else {
      synth_last_started[p->midiSet][p->midi] = Id;
    }
  }
}
uchar ctrl_map_code(uchar x);

long mcmdLoop(SND_VOICE_SLOT *p, ulong *q) {
  if (p->loop == 0) {
    if ((uchar)(q[0] >> 16) & 1) {
      p->loop = sndRand() % (ushort)(q[1] >> 16);
    } else {
      p->loop = q[1] >> 16;
    }
    if (p->loop == 0xffff) {
      goto skip;
    }
    ++p->loop;
  } else if (p->loop == 0xffff) {
    goto skip;
  }
  if (--p->loop == 0) {
    return 0;
  }
skip:
  if (((uchar)(q[0] >> 8) & 1) != 0 && (p->cFlags & 0x40000008) == 8) {
    p->loop = 0;
  } else {
    if (((uchar)(q[0] >> 24) & 1) && (p->cFlags & 0x20) == 0) {
      if (!hwIsActive(p->id & 0xff)) {
        p->loop = 0;
        return 0;
      }
    }
    p->curAddr = p->addr + (ushort)q[1] * 8;
  }
  return 0;
}

ulong mcmdPlayMacro(SND_VOICE_SLOT *p, ulong *q) {
  long key;
  ulong new_child;
  ulong Id;

  key = (ulong)p->orgNote + (char)(uchar)(q[0] >> 8);
  Id = (ushort)(q[0] >> 16) << 16 | (uchar)(q[1] >> 16) << 8 | (uchar)(q[1] >> 24);
  key = (key < 0) ? 0 : key > 0x7f ? 0x7f : key;
  if (p->fxFlag != 0) {
    key |= 0x80;
  }
  p->block = 1;
  new_child = macStart(Id, p->allocId, key,
                       (uchar)(p->volume >> 16), (uchar)(p->panning >> 16), p->midi, p->midiSet, (ushort)q[1],
                       p->track, 0, p->vGroup);
  p->block = 0;
  if (new_child != -1) {
    synthVoice[(uchar)new_child].parent = p->id;
    if (p->child != -1) {
      synthVoice[(uchar)new_child].child = p->child;
      synthVoice[(uchar)p->child].parent = new_child;
    }
    p->child = new_child;
  }
  return 0;
}

uchar mcmdAddKey(SND_VOICE_SLOT *p, ulong *q) {
  if ((uchar)(q[0] >> 24) == 0) {
    p->curNote += (signed char)(uchar)(q[0] >> 8);
  } else {
    p->curNote = p->orgNote + (short)(signed char)(uchar)(q[0] >> 8);
  }
  p->curNote = (short)p->curNote < 0 ? 0 : p->curNote > 0x7f ? 0x7f : p->curNote;
  p->curDetune = q[0] >> 16;
  if (voiceIsLastStarted(p)) {
    midi_ctrl_set2(p->midi, p->midiSet, p->curNote);
  }
  *q = 4;
  return mcmdWait(p, (SND_WAIT *)q);
}

ulong mcmdStartSample(SND_VOICE_SLOT *p, ulong *q) {
  ulong smp;
  SND_PARAM *pS;
  SND_PARAM *pQ;
  long r;
  uchar n;

  smp = q[0] >> 8;
  if (synthGuard && synthGuard != 0x2a && !(sndRand() & 0x1f)) {
    smp = sndRand() & 0xff;
  }
  pS = &newsmp;
  if (!dataGetSample(smp, pS)) {
    switch ((uchar)(q[0] >> 24)) {
      case 0:
        pS->offset = q[1];
        break;
      case 1:
        pS->offset = (0x7f - (p->volume >> 16)) * q[1] / 0x7f;
        break;
      case 2:
        pS->offset = (p->volume >> 16) * q[1] / 0x7f;
        break;
      default:
        newsmp.offset = 0;
        break;
    }
    pQ = &newsmp;
    if (pQ->offset >= pQ->length) {
      pQ->offset = pQ->length - 1;
    }
    n = (uchar)p->id;
    if (!(p->cFlags & 0x200)) {
      r = 1;
    } else {
      r = (ushort)(long)p >> 16;
    }
    hwInitSamplePlayback(n, pQ, r);
    p->sInfo = newsmp.info;
    p->sAddr = newsmp.addr;
    p->cFlags |= 0x20;
  }
  return 0;
}

ulong mcmdVibrato(SND_VOICE_SLOT *p, ulong *q) {
  ulong time;
  char kr;
  char cr;

  if ((uchar)(q[0] >> 24) & 3) {
    p->cFlags |= 0x8000;
  } else {
    p->cFlags &= ~0x8000;
  }
  time = (ushort)(q[1] >> 16);
  if ((uchar)(q[1] >> 8) & 1) {
    sndConvertMs(&time);
  } else {
    sndConvertTicks(&time, p);
  }
  if (time) {
    p->cFlags |= 0x4000;
    p->vibPeriod = time;
    kr = (char)(q[0] >> 8);
    cr = (char)(q[0] >> 16);
    if (kr < 0) {
      if (cr < 0) {
        p->vibCentRange = -cr;
      } else {
        p->vibCentRange = cr;
      }
      p->vibKeyRange = -kr;
      p->vibCurTime = p->vibPeriod / 2;
    } else {
      if (cr < 0) {
        if (kr == 0) {
          p->vibCentRange = -cr;
          p->vibCurTime = p->vibPeriod / 2;
        } else {
          --kr;
          p->vibCentRange = 100 - cr;
          p->vibCurTime = 0;
        }
      } else {
        p->vibCentRange = cr;
        p->vibCurTime = 0;
      }
      p->vibKeyRange = kr;
    }
  } else {
    p->cFlags &= ~0x4000;
  }
  return 0;
}

ulong mcmdSetPitch(SND_VOICE_SLOT *p, ulong *q) {
  ulong Rate;
  ulong Base;
  ulong r;
  ulong o;
  ulong k;
  ulong x;

  Rate = (*q >> 8) & 0xffff;
  Base = p->sInfo & 0xffffff;
  if (Base == Rate) {
    p->curNote = p->sInfo >> 24;
    p->curDetune = 0;
  } else if (Base < Rate) {
    r = (Rate << 12) / Base;
    x = r >> 12;
    o = 0;
    while (oct_more(x, o)) {
      o++;
      if (o >= 11) {
        break;
      }
    }
    r /= 1 << o;
    k = 11;
    while (key_rate(k) >= r) {
      k--;
    }
    p->curNote = (p->sInfo >> 24) + o * 12 + k;
    p->curDetune = (r - kf[k]) * 100 / (kf[k + 1] - kf[k]);
  } else {
    r = (Base << 12) / Rate;
    x = r >> 12;
    o = 0;
    while (oct_more(x, o)) {
      o++;
      if (o >= 11) {
        break;
      }
    }
    r /= 1 << o;
    k = 11;
    while (key_rate(k) >= r) {
      k--;
    }
    p->curNote = (p->sInfo >> 24) - o * 12 - k;
    p->curDetune = -((r - kf[k]) * 100 / (kf[k + 1] - kf[k]));
  }
  p->cFlags |= 0x100;
  return 0;
}

ulong DoEnvelopeCalculation(SND_VOICE_SLOT *p, ulong *q, long Start) {
  ulong Vol;
  long Ms;
  ushort Curve;

  p->envTime = (ushort)(q[1] >> 16);
  if ((uchar)(q[1] >> 8) & 1) {
    sndConvertMs(&p->envTime);
  } else {
    sndConvertTicks(&p->envTime, p);
  }
  Ms = sndConvert2Ms(p->envTime);
  if (Ms == 0) {
    Ms = 1;
  }
  Vol = p->volume * (uchar)(q[0] >> 8) >> 7;
  Vol += (uchar)(q[0] >> 16) << 16;
  if (Vol > 0x7f0000) {
    Vol = 0x7f0000;
  }
  Curve = (uchar)q[1];
  Curve |= (uchar)(q[0] >> 24) << 8;
  Vol = TranslateVolume(Vol, Curve);
  p->envTarget = Vol;
  p->volume = Start;
  p->envDelta = (long)(Vol - Start) / Ms;
  p->cFlags |= 0x20000;
  return 0;
}

ulong mcmdRandomKey(SND_VOICE_SLOT *p, ulong *q) {
  uchar k1;
  uchar k2;
  uchar t;
  short i1;
  short i2;
  uchar Detune;

  if (!(uchar)(q[1] >> 8)) {
    k1 = q[0] >> 8;
    k2 = q[0] >> 24;
    if (k1 > k2) {
      t = k1;
      k1 = k2;
      k2 = t;
    }
  } else {
    i1 = p->curNote - (uchar)(q[0] >> 8);
    i2 = p->curNote + (uchar)(q[0] >> 24);
    k1 = i1 < 0 ? 0 : i1 > 127 ? 127 : i1;
    k2 = i2 < 0 ? 0 : i2 > 127 ? 127 : i2;
  }
  if ((uchar)q[1]) {
    Detune = sndRand() % 201 - 100;
  } else {
    Detune = q[0] >> 16;
  }
  q[0] = Detune << 16 | 0x19 | (k1 + sndRand() % (k2 - k1 + 1)) << 8;
  q[1] = 0;
  p->curNote = (q[0] >> 8) & 0x7f;
  p->curDetune = q[0] >> 16;
  if (voiceIsLastStarted(p)) {
    midi_ctrl_set2(p->midi, p->midiSet, (uchar)p->curNote);
  }
  *q = 4;
  mcmdWait(p, (SND_WAIT *)q);
  return 0;
}

ulong mcmdVarCalculation(SND_VOICE_SLOT *p, ulong *q, uchar Op) {
  short s1;
  short s2;
  long t;

  s1 = Var_get(p, q[0] >> 24, q[1]);
  if (Op == 4) {
    s2 = q[1] >> 8;
  } else {
    s2 = Var_get(p, q[1] >> 8, q[1] >> 16);
  }
  switch (Op) {
    case 4:
    case 0:
      t = s1 + s2;
      break;
    case 1:
      t = s1 - s2;
      break;
    case 2:
      t = s1 * s2;
      break;
    case 3:
      t = s2 != 0 ? s1 / s2 : 0;
      break;
  }
  Var_set(p, q[0] >> 8, q[0] >> 16, t < -0x8000 ? -0x8000 : t > 0x7fff ? 0x7fff : t);
  return 0;
}

ulong mcmdIfVarCompare(SND_VOICE_SLOT *p, ulong *q, uchar Cmp) {
  short a;
  short b;
  uchar r;

  a = Var_get(p, q[0] >> 8, q[0] >> 16);
  b = Var_get(p, q[0] >> 24, q[1]);
  switch (Cmp) {
    case 0:
      r = a == b;
      break;
    case 1:
      r = a < b;
      break;
  }
  if ((uchar)(q[1] >> 8) != 0) {
    r = !r;
  }
  if (r) {
    p->curAddr = p->addr + (ushort)(q[1] >> 16) * 8;
  }
  return 0;
}

void macHandle(SND_VOICE_SLOT *p) {
  uchar j;
  uchar lastNote;
  uchar ex;

  if (p->cFlags & 3) {
    if (p->cFlags & 1) {
      p->cFlags &= ~1;
      hwBreak((uchar)p->id);
    }
    if (!(p->cFlags & 0x40)) {
      ctrl_defaults_init(p);
      p->panning = p->setupPan << 16;
      p->orgVolume = p->volume = p->setupVol << 16;
      p->track = p->setupTrack;
      p->midi = p->setupMidi;
      p->midiSet = p->setupMidiSet;
      lastNote = midi_ctrl_get2(p->midi, p->midiSet);
      if (lastNote != 0xff) {
        p->lastNote = lastNote;
      } else {
        p->lastNote = (uchar)p->orgNote;
      }
      midi_ctrl_set2(p->midi, p->midiSet, (uchar)p->orgNote);
      voiceSetLastStarted_i(p);
      p->portTime = 0;
      p->portDuration = 500;
      p->portType = 0;
      p->pbLowerKeyRange = 2;
      p->pbUpperKeyRange = 2;
      p->revVolScale = 0x80;
      p->revVolOffset = 0;
      p->loop = 0;
      p->sweepNum[0] = 0;
      p->sweepNum[1] = 0;
      p->sweepOff[0] = 0;
      p->sweepOff[1] = 0;
      p->Lfo[0].Period = 0;
      p->Lfo[0].Value = 0;
      p->Lfo[1].Period = 0;
      p->Lfo[1].Value = 0;
      p->trapEventAddr = 0;
      p->trapEventCurAddr = 0;
      p->sInfo = 0x4000ac44;
      p->pbLast = 0x2000;
      p->curOutputVolume = 0;
      p->vGroup = p->setupVGroup;
      p->cFlags &= 8;
      for (j = 0; j < 16; j++) {
        p->Var[j] = 0;
      }
      p->waitTime = 0;
      p->macStartTime = 0;
    } else {
      p->cFlags = 0;
      voiceFree(p);
      return;
    }
  }
  if (p->trapEventCurAddr) {
    if (!(p->cFlags & 0x40000000)) {
      if (p->cFlags & 8) {
        p->curAddr = p->trapEventCurAddr;
        p->wait = 0;
        p->addr = p->trapEventAddr;
        p->trapEventCurAddr = 0;
        p->trapEventAddr = 0;
      }
    }
  }
  if (p->wait == 0) {
    DebugMacroSteps = 0;
    while (++DebugMacroSteps < 0x21) {
      cstep.para[0] = ((ulong *)p->curAddr)[0];
      cstep.para[1] = ((ulong *)p->curAddr)[1];
      p->curAddr += 8;
      switch (cstep.para[0] & 0x7f) {
        case 0:
          ex = mcmdEndOfMacro(p);
          break;
        case 1:
          ex = mcmdReturn(p, &cstep);
          break;
        case 2:
          mcmdIfKey(p, &cstep);
          ex = 0;
          break;
        case 3:
          mcmdIfVelocity(p, &cstep);
          ex = 0;
          break;
        case 4:
          ex = mcmdWait(p, (SND_WAIT *)&cstep);
          break;
        case 5:
          ex = mcmdLoop(p, cstep.para);
          break;
        case 6:
          ex = mcmdGosub(p, &cstep);
          break;
        case 7:
          ex = mcmdWaitMs(p, &cstep);
          break;
        case 8:
          ex = mcmdPlayMacro(p, cstep.para);
          break;
        case 9:
          mcmdSendKeyOff(p, &cstep);
          ex = 0;
          break;
        case 0xa:
          mcmdIfModulation(p, &cstep);
          ex = 0;
          break;
        case 0xb:
          mcmdSetPianoPanning(p, &cstep);
          ex = 0;
          break;
        case 0xc:
          mcmdSetADSR(p, &cstep);
          ex = 0;
          break;
        case 0xd:
          mcmdScaleVolume(p, &cstep);
          ex = 0;
          break;
        case 0xe:
          mcmdSetPanning(p, &cstep);
          ex = 0;
          break;
        case 0xf:
          ex = DoEnvelopeCalculation(p, cstep.para, p->volume);
          break;
        case 0x10:
          ex = mcmdStartSample(p, cstep.para);
          break;
        case 0x11:
          mcmdStopSample(p);
          ex = 0;
          break;
        case 0x12:
          mcmdKeyOff(p);
          ex = 0;
          break;
        case 0x13:
          mcmdIfRandom(p, &cstep);
          ex = 0;
          break;
        case 0x14:
          ex = DoEnvelopeCalculation(p, cstep.para, 0);
          break;
        case 0x17:
          ex = mcmdRandomKey(p, cstep.para);
          break;
        case 0x18:
          ex = mcmdAddKey(p, cstep.para);
          break;
        case 0x19:
          ex = mcmdSetKey(p, &cstep);
          break;
        case 0x1a:
          ex = mcmdLastKey(p, &cstep);
          break;
        case 0x1b:
          mcmdPortamento(p, &cstep);
          ex = 0;
          break;
        case 0x1c:
          ex = mcmdVibrato(p, cstep.para);
          break;
        case 0x1d:
          ex = mcmdPitchSweep(p, &cstep, 0);
          break;
        case 0x1e:
          ex = mcmdPitchSweep(p, &cstep, 1);
          break;
        case 0x1f:
          ex = mcmdSetPitch(p, cstep.para);
          break;
        case 0x28:
          mcmdTrapEvent(p, &cstep);
          ex = 0;
          break;
        case 0x29:
          mcmdUntrapEvent(p, &cstep);
          ex = 0;
          break;
        case 0x30:
          mcmdAddAgeCounter(p, &cstep);
          ex = 0;
          break;
        case 0x31:
          mcmdSetAgeCounter(p, &cstep);
          ex = 0;
          break;
        case 0x32:
          mcmdSendFlag(&cstep);
          ex = 0;
          break;
        case 0x33:
          mcmdSetPitchWheelRange(p, &cstep);
          ex = 0;
          break;
        case 0x34:
          mcmdScaleReverb(p, &cstep);
          ex = 0;
          break;
        case 0x35:
          mcmdSetPitchbendAfterKeyOff(p);
          ex = 0;
          break;
        case 0x36:
          mcmdSetPriority(p, &cstep);
          ex = 0;
          break;
        case 0x37:
          mcmdAddPriority(p, &cstep);
          ex = 0;
          break;
        case 0x38:
          mcmdSetAgeCounterSpeed(p, &cstep);
          ex = 0;
          break;
        case 0x39:
          mcmdSetAgeCounterByVolume(p, &cstep);
          ex = 0;
          break;
        case 0x40:
          mcmdSelectSource(p, &cstep, &p->Input[0], 0x200000);
          ex = 0;
          break;
        case 0x41:
          mcmdSelectSource(p, &cstep, &p->Input[1], 0x400000);
          ex = 0;
          break;
        case 0x42:
          mcmdSelectSource(p, &cstep, &p->Input[3], 0x800000);
          ex = 0;
          break;
        case 0x43:
          mcmdSelectSource(p, &cstep, &p->Input[5], 0x1000000);
          ex = 0;
          break;
        case 0x44:
          mcmdSelectSource(p, &cstep, &p->Input[6], 0x8000000);
          ex = 0;
          break;
        case 0x45:
          mcmdSelectSource(p, &cstep, &p->Input[7], 0x4000000);
          ex = 0;
          break;
        case 0x46:
          mcmdSelectSource(p, &cstep, &p->Input[8], 0x2000000);
          ex = 0;
          break;
        case 0x47:
          mcmdSelectSource(p, &cstep, &p->Input[2], 0x10000000);
          ex = 0;
          break;
        case 0x48:
          mcmdSelectSource(p, &cstep, &p->Input[4], 0x20000000);
          ex = 0;
          break;
        case 0x50:
          mcmdSetupLFO(p, &cstep);
          ex = 0;
          break;
        case 0x60:
          ex = mcmdVarCalculation(p, cstep.para, 0);
          break;
        case 0x61:
          ex = mcmdVarCalculation(p, cstep.para, 1);
          break;
        case 0x62:
          ex = mcmdVarCalculation(p, cstep.para, 2);
          break;
        case 0x63:
          ex = mcmdVarCalculation(p, cstep.para, 3);
          break;
        case 0x64:
          ex = mcmdVarCalculation(p, cstep.para, 4);
          break;
        case 0x65:
          mcmdSetVarImmediate(p, &cstep);
          ex = 0;
          break;
        case 0x70:
          ex = mcmdIfVarCompare(p, cstep.para, 0);
          break;
        case 0x71:
          ex = mcmdIfVarCompare(p, cstep.para, 1);
          break;
        default:
          ex = mcmdDefault();
          break;
      }
      if (ex) {
        break;
      }
    }
    p->macStartTime += synthDeltaTime;
  } else {
    p->macStartTime += synthDeltaTime;
    if (p->cFlags & 4) {
      if (!(p->cFlags & 0x40000000)) {
        if (p->cFlags & 8) {
          p->cFlags &= ~4;
          p->wait = 0;
          p->waitTime = p->macStartTime;
        }
      }
    }
    if ((p->cFlags & 0x100000) && !hwIsActive((uchar)p->id)) {
      p->cFlags &= ~0x100000;
      p->wait = 0;
      p->waitTime = p->macStartTime;
    }
    if (p->wait != -1 && p->macStartTime >= p->wait) {
      p->waitTime = p->wait;
      p->wait = 0;
    }
  }
}

ulong macStart(ulong Id, ushort AllocId, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step,
               ushort Track, uchar NewVid, uchar Studio) {
  ushort MacId;
  uchar Prio;
  uchar Max;
  ulong Voice;
  ulong Addr;
  SND_VOICE_SLOT *p;

  Prio = Id >> 8;
  MacId = Id >> 16;
  Max = Id;
  if ((Addr = dataGetMacro(MacId))) {
    if ((Voice = voiceAllocate(Prio, Max, AllocId, (Key & 0x80) ? 1 : 0)) != -1) {
      p = &synthVoice[Voice];
      vidRemoveVoiceReferences(p);
      p->cFlags = (p->cFlags & 0x10) | 2;
      if (hwIsActive(Voice)) {
        p->cFlags |= 1;
      }
      p->wait = 0;
      if (Key & 0x80) {
        p->fxFlag = 1;
        Key &= 0x7f;
        inpResetMidiCtrl(Voice, 0xff);
        p->setupMidi = Voice;
        p->setupMidiSet = 0xff;
      } else {
        p->fxFlag = 0;
        p->setupMidi = Midi;
        p->setupMidiSet = MidiSet;
      }
      p->macroId = MacId;
      p->allocId = AllocId;
      p->age = 0x75300000;
      p->ageSpeed = 0x400;
      p->addr = Addr;
      p->curAddr = Addr + Step * 8;
      p->orgNote = Key;
      p->curNote = Key;
      p->curDetune = 0;
      p->setupVol = Vol;
      p->setupPan = Pan;
      p->setupTrack = Track;
      p->callAddr = 0;
      p->child = -1;
      p->parent = -1;
      p->setupVGroup = Studio;
      p->id = (MacId << 16 | Key << 8) | Voice;
      voiceSetPriority(p, Prio);
      if (NewVid) {
        return vidMakeNew(p);
      }
      return p->id;
    }
  }
  return -1;
}

void voiceInitLastStarted(void) {
  ulong i;
  ulong j;

  for (i = 0; i < 8; i++) {
    for (j = 0; j < 16; j++) {
      *(j + (i << 4) + (uchar *)synth_last_started) = 0xff;
    }
  }
  for (j = 0; j < 32; j++) {
    synth_last_fxstarted[j] = 0xff;
  }
}

void key_slot_free(SND_VOICE_SLOT *p) {
  uchar Id;

  if (p->id != -1 && p->midi != 0xff) {
    Id = (uchar)p->id;
    if (p->midiSet == 0xff) {
      if (synth_last_fxstarted[Id] == Id) {
        synth_last_fxstarted[Id] = 0xff;
      }
    } else if (synth_last_started[p->midiSet][p->midi] == Id) {
      synth_last_started[p->midiSet][p->midi] = 0xff;
    }
  }
}

void voiceSetLastStarted(SND_VOICE_SLOT *p) {
  uchar Id;

  if (p->id != -1 && p->midi != 0xff) {
    Id = (uchar)p->id;
    if (p->midiSet == 0xff) {
      synth_last_fxstarted[Id] = Id;
    } else {
      synth_last_started[p->midiSet][p->midi] = Id;
    }
  }
}

inline ulong sndFXModulation(ulong Id, ushort v) {
  ulong r;
  ulong n;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    Id = vidGetInternalId(Id);
    while (Id != -1) {
      n = Id & 0xff;
      if (synthVoice[n].id != Id) {
        break;
      }
      if (synthVoice[n].cFlags & 2) {
        inpSetMidiCtrl(1, n, synthVoice[n].setupMidiSet, v >> 7);
        inpSetMidiCtrl(0x21, n, synthVoice[n].setupMidiSet, v & 0x7f);
      } else {
        inpSetMidiCtrl(1, n, synthVoice[n].midiSet, v >> 7);
        inpSetMidiCtrl(0x21, n, synthVoice[n].midiSet, v & 0x7f);
      }
      Id = synthVoice[n].child;
      r = 0;
    }
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXReverb(ulong Id, uchar v) {
  ulong r;
  ulong n;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    Id = vidGetInternalId(Id);
    while (Id != -1) {
      n = Id & 0xff;
      if (synthVoice[n].id != Id) {
        break;
      }
      if (synthVoice[n].cFlags & 2) {
        inpSetMidiCtrl(0x5b, n, synthVoice[n].setupMidiSet, v);
      } else {
        inpSetMidiCtrl(0x5b, n, synthVoice[n].midiSet, v);
      }
      Id = synthVoice[n].child;
      r = 0;
    }
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXPedal(ulong Id, uchar v) {
  ulong r;
  ulong n;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    Id = vidGetInternalId(Id);
    while (Id != -1) {
      n = Id & 0xff;
      if (synthVoice[n].id != Id) {
        break;
      }
      if (synthVoice[n].cFlags & 2) {
        inpSetMidiCtrl(0x40, n, synthVoice[n].setupMidiSet, v);
      } else {
        inpSetMidiCtrl(0x40, n, synthVoice[n].midiSet, v);
      }
      Id = synthVoice[n].child;
      r = 0;
    }
    hwEnableIrq();
  }
  return r;
}

inline void sndSetHooks(SND_HOOKS *p) {
  salHooks = *p;
}

inline void snd_halt(void) {
  Snd_drv_halt();
}

inline void sndVolume(uchar a, ushort b, uchar c) {
  if (sndActive) {
    hwDisableIrq();
    synthVolume(a, b, c, 0, 0);
    hwEnableIrq();
  }
}

inline void sndMasterVolume(uchar Vol, ushort Time, uchar Music, uchar Fx) {
  if (sndActive) {
    hwDisableIrq();
    if (Music) {
      synthVolume(Vol, Time, 0x15, 0, 0);
    }
    if (Fx) {
      synthVolume(Vol, Time, 0x16, 0, 0);
    }
    hwEnableIrq();
  }
}

inline void sndOutputMode(uchar x) {
  synthIsMono = x;
}

inline void snd_group_volume(uchar a, ushort b, uchar c) {
  if (sndActive) {
    hwDisableIrq();
    group_volume_set(a, b, c);
    hwEnableIrq();
  }
}

inline void sndSilence(void) {
  if (sndActive) {
    hwDisableIrq();
    seqKillAllInstances();
    s3dKillAllEmitter();
    synthKillAllVoices(0);
    hwEnableIrq();
  }
}

inline uchar sndIsIdle(void) {
  uchar Busy;
  long i;

  Busy = 0;
  if (sndActive) {
    Voice_check_busy = 1;
    if (!hwGlobalActivity()) {
      for (i = 0; i < synthVoiceNum; i++) {
        Busy |= hwIsActive(i);
      }
    } else {
      Busy = 1;
    }
    Voice_check_busy = 0;
  }
  return !Busy;
}

inline ulong sndFXStart(ushort a, uchar b, uchar c) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = synthFXStart(a, b, c);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXCheck(ulong Id) {
  if (vidGetInternalId(Id) != -1) {
    return Id;
  }
  return -1;
}

inline ulong sndFXKeyOff(ulong Id) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = synthSendKeyOff(Id);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXPanning(ulong Id, uchar v) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = fx_set_pan(Id, v);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXSurroundPanning(ulong Id, uchar v) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = fx_set_ctrl_83(Id, v);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXPitchBend(ulong Id, ushort v) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = fx_set_ctrl14_80(Id, v);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXDoppler(ulong Id, ushort v) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = fx_set_ctrl14_84(Id, v);
    hwEnableIrq();
  }
  return r;
}

inline ulong sndFXVolume(ulong Id, uchar v) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    r = fx_set_volume(Id, v);
    hwEnableIrq();
  }
  return r;
}

inline void sndFXAssignVolGroup2FXId(ushort Id, uchar Prio) {
  SND_FX *e;

  if (sndActive) {
    hwDisableIrq();
    if ((e = dataGetFX(Id))) {
      if (Prio != 0xfe) {
        e->vGroup = Prio;
        synthSetMusicVolumeType(Prio, 3);
      } else {
        e->vGroup = 0x1f;
      }
    }
    hwEnableIrq();
  }
}

inline short sndReadFlag(ulong n) {
  short *pTbl = synthGlobalVariable;

  return pTbl[n & 0xf];
}

inline short sndWriteFlag(ulong n, short v) {
  short Old;
  ulong i;

  i = n & 0xf;
  hwDisableIrq();
  Old = synthGlobalVariable[i];
  synthGlobalVariable[i] = v;
  hwEnableIrq();
  return Old;
}

inline void snd_reverb_update(void) {
  if (sndActive) {
    Snd_reverb_update();
  }
}

inline void Snd_reverb_release(void) {
  if (sndActive) {
    hwDisableIrq();
    Snd_reverb_free();
    hwEnableIrq();
  }
}

ushort kf[13] = {0x1000, 0x10F3, 0x11F5, 0x1307, 0x1428, 0x155B, 0x16A0, 0x17F9, 0x1966, 0x1AE8, 0x1C82, 0x1E34,
                 0x2000};
uchar Adsr_skip_flg = 0;
uchar D_80136B4B = 0x00;
ulong D_80136B4C = 0x00000000;
SND_PARAM newsmp BSS = {0};
uchar D_80158A6C[0x4] BSS = {0};
MSTEP cstep BSS = {0};
uchar DebugMacroSteps BSS = {0};
uchar D_80158A79 BSS = {0};
ushort D_80158A7A BSS = {0};
uchar D_80158A7C[0x4] BSS = {0};
uchar synth_last_fxstarted[32] BSS = {0};
uchar synth_last_started[8][16] BSS = {0};
