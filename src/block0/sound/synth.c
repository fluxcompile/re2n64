#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

typedef struct {
  long volume;
  long target;
  long delta;
  ulong time;
  long seqId;
  uchar type;
  uchar seqMode;
  long pauseVol;
  long pauseTarget;
  long pauseDelta;
  ulong pauseTime;
} SND_GROUP;

typedef struct {
  ushort Id;
  signed char Transpose;
  uchar Pan;
  short PrioOffset;
  uchar Reserved[2];
} SND_KEYMAP;

uchar hwIsActive(long n);
void voice_set_mix(long n, long a, long b, long c, long d);
void voice_set_vol(long n, ushort Vol);
void voice_init_play(long n);
void HandleVoices(void);
void midi_ctrl_set2(uchar a, uchar b, uchar v);
uchar inpGetMidiPortState(uchar a, uchar b);
long do_voice_portamento(uchar Key, uchar Midi, uchar MidiSet);
ulong vidMakeNew(SND_VOICE_SLOT *p);
void voiceSetLastStarted(SND_VOICE_SLOT *p);
void *dataGetFX(ushort Id);
void vidRemoveVoiceReferences(SND_VOICE_SLOT *p);
ulong dataGetKeymap(ushort Id);
void inpSetMidiCtrl(uchar a, uchar b, uchar c, uchar v);
void macHandle(SND_VOICE_SLOT *p);
ulong sndGetPitch(uchar Note, ulong Base);
ushort sndPitchUpOne(ushort Pitch);
void voice_hold_off(long n);
void hwFrameDone(void);
void seqStop(long Id);
void seqPause(long Id);
void seqMute(long Id, ulong a, ulong b);
void inpSetMidiPortState(uchar a, uchar b, uchar v);
void vidInit(void);
void voice_lists_init(void);
void voiceInitLastStarted(void);
ulong macStart(ulong Id, ushort AllocId, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step,
               ushort Track, uchar NewVid, uchar Studio);
ulong StartLayer(ulong Id, ushort AllocId, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step,
                 ushort Track, uchar Studio);

/* the deferred inline functions, written at the end in this order */
long check_portamento(uchar a, uchar b, uchar c);

uchar sndActive = 0;
uchar synthGuard = 0;
ushort D_80136312 = 0x0000;
ulong D_80136314[3] = {
  0x00000000, 0x00000000, 0x00000000
};
ulong synthTicksPerSecond[9] BSS = {0};
uchar D_80144034[0x40C] BSS = {0};
uchar synthMaxSFX[0x4] BSS = {0};
long D_80144444 BSS = {0};
SND_VOICE_SLOT synthVoice[32] BSS = {0};
long synthDeltaTime BSS = {0};
uchar D_8014784C[0x4] BSS = {0};
SND_PLAYBACKINFO synthPbInfo BSS = {0};
uchar synthVoiceNum BSS = {0};
uchar synthMaxMusic BSS = {0};
ushort D_80147A5A BSS = {0};
uchar D_80147A5C[0x4] BSS = {0};
uchar synthTrackVolume[64] BSS = {0};
SND_GROUP synthMasterFader[32] BSS = {0};
long synthNumSamples BSS = {0};
long synthMixFrq BSS = {0};
uchar Voice_check_busy BSS = {0};
uchar synthIsMono BSS = {0};
ushort D_80147FAA BSS = {0};
uchar D_80147FAC[0x4] BSS = {0};
short synthGlobalVariable[16] BSS = {0};

static inline ulong apply_portamento(SND_VOICE_SLOT *sv, ulong ccents) {
  ulong old;

  if ((sv->cFlags & 0x800) && (long)((sv->portDuration - sv->portTime) >> 8) > 0) {
    old = sv->portCurPitch;
    sv->portCurPitch += (long)synthDeltaTime *
    ((long)(ccents - sv->portCurPitch) >> 8) / (long)((sv->portDuration - sv->portTime) >> 8);
    if ((old < ccents && sv->portCurPitch < ccents) || (old > ccents && sv->portCurPitch > ccents)) {
      ccents = sv->portCurPitch;
      sv->portTime += synthDeltaTime;
    } else {
      sv->portTime = sv->portDuration;
    }
  }
  return ccents;
}

static inline ulong convert_cents(SND_VOICE_SLOT *sv, ulong ccents) {
  ulong curDetune;
  ulong cpitch;

  cpitch = sndGetPitch(ccents >> 16, sv->sInfo) << 16;
  if ((curDetune = ccents & 0xffff) != 0) {
    cpitch += (sndPitchUpOne(cpitch >> 16) - (cpitch >> 16)) * curDetune;
  }
  return cpitch;
}

long do_voice_portamento(uchar Key, uchar Midi, uchar MidiSet) {
  ulong i;
  ulong Vid;
  ulong Id;
  SND_VOICE_SLOT *sv;
  SND_VOICE_SLOT *Last;

  Vid = -1;
  for (i = 0, sv = synthVoice; i < synthVoiceNum; i++, sv++) {
    if (sv->id != -1 && sv->midi == Midi && sv->midiSet == MidiSet) {
      if ((sv->cFlags & 0x10) != 0 && (sv->cFlags & 0x40000008) != 8 && hwIsActive(i)) {
        Last = sv;
        sv->portCurPitch = (sv->curNote << 16) + ((signed char)sv->curDetune << 16) / 100;
        sv->lastNote = sv->curNote;
        sv->curNote = Key + ((sv->curNote & 0xff) - (uchar)sv->orgNote);
        sv->orgNote = Key;
        sv->curDetune = 0;
        sv->portTime = 0;
        sv->cFlags |= 0x80000;
        vidRemoveVoiceReferences(&synthVoice[i]);
        if (Vid == -1) {
          sv->child = -1;
          sv->parent = -1;
          Vid = vidMakeNew(&synthVoice[i]);
          Id = sv->id;
        } else {
          synthVoice[Id & 0xff].child = sv->id;
          sv->parent = Id;
          Id = sv->id;
        }
      }
    }
  }
  if (Vid != -1) {
    voiceSetLastStarted(Last);
    midi_ctrl_set2(Last->midi, Last->midiSet, Last->curNote);
  }
  return Vid;
}

inline long check_portamento(uchar a, uchar b, uchar c) {
  long r;

  if (b != 0xff) {
    if (inpGetMidiPortState(b, c)) {
      r = do_voice_portamento(a & 0x7f, b, c);
      if (r != -1) {
        return r;
      }
    }
  }
  return -1;
}

ulong dataGetLayer(ushort Id, ushort *pOut);

typedef struct {
  ushort Id;
  uchar KeyLow;
  uchar KeyHigh;
  signed char Transpose;
  uchar Volume;
  short PrioOffset;
  uchar Pan;
  uchar reserved[3];
} SND_LAYER;

ulong StartLayer(ulong Id, ushort AllocId, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step,
                 ushort Track, uchar Studio) {
  ushort n;
  ulong Vid;
  ulong New;
  ulong Last;
  long i;
  SND_LAYER *l;
  long p;
  long k;
  long Prio;
  uchar v;
  uchar mKey;
  ulong t;
  ulong r;
  SND_LAYER *Top;

  Vid = -1;
  if ((Top = (SND_LAYER *)dataGetLayer(Id >> 16, &n)) && n) {
    mKey = Key & 0x7f;
    i = 0;
    do {
      l = &Top[i];
      if (l->Id == 0xffff || l->KeyLow > mKey || l->KeyHigh < mKey) {
        continue;
      }
      k = mKey + l->Transpose;
      k = k > 0x7f ? 0x7f : k < 0 ? 0 : k;
      if ((r = check_portamento(k, Midi, MidiSet)) != -1) {
        return r;
      }
      if ((l->Pan & 0x80) == 0) {
        p = l->Pan - 0x40;
        p += Pan;
        p = p < 0 ? 0 : p > 0x7f ? 0x7f : p;
      } else {
        p = 0x80;
      }
      v = (Vol * l->Volume) / 0x7f;
      Prio = (Id >> 8) & 0xff;
      Prio += l->PrioOffset;
      Prio = Prio > 0xff ? 0xff : Prio < 0 ? 0 : Prio;
      t = (Id & 0xff) | Prio << 8 | l->Id << 16;
      if ((l->Id & 0xc000) == 0) {
        if (l->reserved[0] >> 8) {
          synthVoice[0].child = Vol;
          synthVoice[0].parent = i;
        }
        if (Vid == -1) {
          Last = macStart(t, AllocId, k | (Key & 0x80), v, p, Midi, MidiSet, Step, Track, 0, Studio);
          if (Last != -1) {
            Vid = vidMakeNew(&synthVoice[Last & 0xff]);
          }
        } else {
          New = macStart(t, AllocId, k | (Key & 0x80), v, p, Midi, MidiSet, Step, Track, 0, Studio);
          if (New != -1) {
            synthVoice[Last & 0xff].child = New;
            synthVoice[New & 0xff].parent = Last;
            Last = New;
          }
        }
      }
    } while (++i < n);
  }
  return Vid;
}

ulong synthStartSound(ulong Id, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, ushort Step, ushort Track,
                      uchar Studio, short PrioOffset) {
  ushort SndId;
  long Prio;
  long p;
  long k;
  ulong Vid;
  SND_KEYMAP *Map;
  uchar o;

  SndId = Id >> 16;
  Prio = (uchar)(Id >> 8) + PrioOffset;
  Prio = Prio < 0 ? 0 : Prio > 0xff ? 0xff : Prio;
  Id = (Id & 0xffff00ff) | Prio << 8;
  switch (SndId & 0xc000) {
    case 0:
      if ((Vid = check_portamento(Key, Midi, MidiSet)) != -1) {
        return Vid;
      }
      return macStart(Id, Id >> 16, Key, Vol, Pan, Midi, MidiSet, Step, Track, 1, Studio);
    case 0x4000:
      if ((Map = (SND_KEYMAP *)dataGetKeymap(SndId))) {
        o = Key & 0x7f;
        if (Map[o].Id != 0xffff) {
          if ((Map[o].Pan & 0x80) == 0) {
            p = Map[Key].Pan - 0x40;
            p += Pan;
            if (p < 0) {
              Pan = 0;
            } else if (p > 0x7f) {
              Pan = 0x7f;
            } else {
              Pan = p;
            }
          } else {
            Pan = 0x80;
          }
          k = (Key & 0x7f) + Map[o].Transpose;
          k = k > 0x7f ? 0x7f : k < 0 ? 0 : k;
          Prio += Map[o].PrioOffset;
          Prio = Prio > 0xff ? 0xff : Prio < 0 ? 0 : Prio;
          Id &= 0xff;
          Id |= Prio << 8;
          Id |= Map[o].Id << 16;
          if ((Map[o].Id & 0xc000) == 0) {
            if ((Vid = check_portamento(k, Midi, MidiSet)) != -1) {
              return Vid;
            }
            return macStart(Id, SndId, k | (Key & 0x80), Vol, Pan, Midi, MidiSet, Step, Track, 1, Studio);
          }
          return StartLayer(Id, SndId, k | (Key & 0x80), Vol, Pan, Midi, MidiSet, Step, Track, Studio);
        }
      }
      break;
    case 0x8000:
      return StartLayer(Id, Id >> 16, Key, Vol, Pan, Midi, MidiSet, Step, Track, Studio);
  }
  return -1;
}
void sndConvertMs(ulong *p);
ushort inpGetVolume(SND_VOICE_SLOT *p);
ushort inpGetPanning(SND_VOICE_SLOT *p);
ushort inpGetSurPanning(SND_VOICE_SLOT *p);
ushort inpGetPitchBend(SND_VOICE_SLOT *p);
ushort inpGetDoppler(SND_VOICE_SLOT *p);
ushort inpGetModulation(SND_VOICE_SLOT *p);
ushort inpGetPedal(SND_VOICE_SLOT *p);
ushort inpGetPortamento(SND_VOICE_SLOT *p);
ushort inpGetReverb(SND_VOICE_SLOT *p);
short sndSin(ushort n);
void inpSetMidiCtrl(uchar a, uchar b, uchar c, uchar v);

void HandleVoices(void) {
  SND_VOICE_SLOT *sv;
  SND_GROUP *g;
  long i;
  long j;
  long pbend;
  ulong ccents;
  ulong cpitch;
  long vrange;
  long voff;
  long vol;
  long pan;
  long ofs;
  long tmp;
  long span;
  long rev;
  uchar midi;

  sv = synthVoice;
  for (i = 0; i < synthVoiceNum; i++, sv++) {
    if (sv->addr) {
      macHandle(sv);
    } else if (!hwIsActive(i)) {
      continue;
    }
    if (sv->block) {
      continue;
    }
    for (j = 0; j < 2; j++) {
      if (!sv->Lfo[j].Period) {
        continue;
      }
      sv->Lfo[j].Time += synthDeltaTime;
      sv->Lfo[j].Value =
          sndSin((sv->Lfo[j].Time % sv->Lfo[j].Period * 16) /
                        (sv->Lfo[j].Period / 256));
    }
    if (sv->cFlags & 0x4000) {
      sv->vibCurTime += synthDeltaTime;
      sv->vibCurOffset = sndSin((sv->vibCurTime % sv->vibPeriod * 16) / (sv->vibPeriod / 256));
    }
    for (j = 0; j < 2; j++) {
      if (!sv->sweepNum[j]) {
        continue;
      }
      if (--sv->sweepCnt[j] == 0) {
        sv->sweepCnt[j] = sv->sweepNum[j];
        sv->sweepOff[j] = 0;
      } else {
        sv->sweepOff[j] += sv->sweepAdd[j];
      }
    }
    if (sv->midi != 0xff && inpGetPedal(sv) > 0x1f80) {
      sv->cFlags |= 0x40000000;
    } else {
      sv->cFlags &= ~0x40000000;
    }
    if (!(sv->cFlags & 0x1000)) {
      if (sv->midi != 0xff) {
        if (inpGetPortamento(sv) <= 0x1f80) {
          sv->cFlags &= ~0x800;
          inpSetMidiPortState(sv->midi, sv->midiSet, 0);
        } else {
          if (!(sv->cFlags & 0x800)) {
            if (!(sv->cFlags & 0x80000)) {
              if (sv->portType == 1 && !(sv->cFlags & 0x2000)) {
                sv->portTime = 0;
              } else {
                sv->portTime = sv->portDuration;
              }
              sv->portCurPitch = sv->lastNote << 16;
            }
            if (sv->midi != 0xff) {
              inpSetMidiPortState(sv->midi, sv->midiSet, 1);
            }
          }
          sv->cFlags |= 0x800;
        }
      }
      sv->cFlags |= 0x2000;
    }
    if (sv->cFlags & 0x20) {
      sv->cFlags = (sv->cFlags & ~0x20) | 0x10;
      voice_init_play(i);
    }
    if (sv->cFlags & 0x80) {
      if (!(sv->cFlags & 0x40000000)) {
        sv->cFlags &= ~0x90;
        voice_hold_off(i);
      }
    }
    if (sv->age) {
      if ((long)(sv->age -= sv->ageSpeed * synthDeltaTime) < 0) {
        sv->age = 0;
      }
    }
    if (sv->cFlags & 0x10000) {
      sv->panning = sv->panTarget - (sv->panTime >> 8) * sv->panDelta;
      sv->panning = CLAMP_INV((long)sv->panning, 0, 0x7f0000u);
      if ((sv->panTime -= synthDeltaTime) == 0) {
        sv->cFlags &= ~0x10000;
        sv->panning = sv->panTarget;
      }
    }
    ccents = (sv->curNote << 16) + (((char)sv->curDetune << 16) / 100);
    if (sv->cFlags & 0x40010) {
      if (sv->midi == 0xff) {
        goto pitched;
      }
      pbend = inpGetPitchBend(sv);
      sv->pbLast = pbend;
    } else {
      pbend = sv->pbLast;
    }
    if (pbend != 0x2000) {
      pbend -= 0x2000;
      if (pbend < 0) {
        ccents += sv->pbLowerKeyRange * pbend * 8;
      } else {
        ccents += sv->pbUpperKeyRange * pbend * 8;
      }
    }
  pitched:
    if (sv->cFlags & 0x4000) {
      vrange = (sv->vibKeyRange << 8) + ((sv->vibCentRange << 8) / 100);
      if ((sv->cFlags & 0x8000) && sv->midi != 0xff) {
        voff = (sv->vibCurOffset * (inpGetModulation(sv) >> 7)) >> 7;
      } else {
        voff = sv->vibCurOffset;
      }
      ccents += (vrange * voff) >> 4;
    }
    ccents = apply_portamento(sv, ccents);
    cpitch = convert_cents(sv, ccents);
    cpitch += sv->sweepOff[0] + sv->sweepOff[1];
    if (sv->midi != 0xff) {
      cpitch = ((cpitch >> 16) * inpGetDoppler(sv)) >> 13;
    } else {
      cpitch >>= 16;
    }
    if (synthGuard && synthGuard != 0x2a) {
      cpitch += (uchar)sndRand() - 0x80;
    }
    voice_set_vol(i, cpitch);
    if (sv->cFlags & 0x20000) {
      sv->volume = sv->envTarget - (sv->envTime >> 8) * sv->envDelta;
      sv->volume = CLAMP_INV((long)sv->volume, 0, 0x7f0000u);
      if ((long)(sv->envTime -= synthDeltaTime) <= 0) {
        sv->cFlags &= ~0x20000;
        sv->volume = sv->envTarget;
      }
    }
    vol = sv->volume;
    g = &synthMasterFader[sv->vGroup];
    vol = (vol >> 7) * *(short *)&g->pauseVol;
    vol = (vol >> 7) * *(short *)&g->volume;
    pan = sv->panning;
    midi = sv->midi;
    ofs = 840;
    tmp = vol >> 7;
    if (sv->fxFlag) {
      ofs = 880;
    }
    vol = tmp * *(short *)((uchar *)synthMasterFader + ofs);
    if (sv->track != 0xff) {
      vol = (vol >> 7) * synthTrackVolume[sv->track];
    }
    if (!synthIsMono) {
      span = 0;
      if (midi != 0xff) {
        vol = (vol >> 7) * (inpGetVolume(sv) >> 7);
        if (pan != 0x800000) {
          pan += ((inpGetPanning(sv) >> 7) - 0x40) << 16;
          pan = CLAMP_INV(pan, 0, 0x7f0000);
        }
        span = inpGetSurPanning(sv) << 9;
        if (span > 0x7f0000) {
          span = 0x7f0000;
        }
      }
    } else {
      if (midi != 0xff) {
        vol = (vol >> 7) * (inpGetVolume(sv) >> 7);
      }
      pan = 0x400000;
      span = 0;
    }
    if (i == 0) {
      synthGuardSet();
    }
    if (midi != 0xff) {
      rev = ((inpGetReverb(sv) >> 7) * vol) >> 7;
      if (rev > 0x7f0000) {
        rev = 0x7f0000;
      }
      rev = (rev >> 7) * sv->revVolScale;
      if (rev > 0x7f0000) {
        rev = 0x7f0000;
      }
      rev += sv->revVolOffset << 16;
      if (rev > 0x7f0000) {
        rev = 0x7f0000;
      }
    } else {
      rev = 0;
    }
    sv->curOutputVolume = vol >> 8;
    voice_set_mix(i, vol, pan, span, rev);
  }
  for (i = 0; i < 32; i++) {
    if (synthMasterFader[i].time) {
      if ((synthMasterFader[i].volume =
               synthMasterFader[i].target - ((long)synthMasterFader[i].time >> 8) * synthMasterFader[i].delta) < 0) {
        synthMasterFader[i].volume = 0;
      }
      if ((long)(synthMasterFader[i].time -= synthDeltaTime) <= 0) {
        synthMasterFader[i].time = 0;
        synthMasterFader[i].volume = synthMasterFader[i].target;
        switch (synthMasterFader[i].seqMode) {
          case 1:
            seqStop(synthMasterFader[i].seqId);
            break;
          case 2:
            seqPause(synthMasterFader[i].seqId);
            break;
          case 3:
            seqMute(synthMasterFader[i].seqId, 0, 0);
            break;
        }
      }
    }
    if (synthMasterFader[i].pauseTime) {
      if ((synthMasterFader[i].pauseVol =
               synthMasterFader[i].pauseTarget -
               ((long)synthMasterFader[i].pauseTime >> 8) * synthMasterFader[i].pauseDelta) < 0) {
        synthMasterFader[i].pauseVol = 0;
      }
      if ((long)(synthMasterFader[i].pauseTime -= synthDeltaTime) <= 0) {
        synthMasterFader[i].pauseTime = 0;
        synthMasterFader[i].pauseVol = synthMasterFader[i].pauseTarget;
      }
    }
  }
  hwFrameDone();
}

ulong fx_set_pan(ulong Id, uchar v) {
  ulong r;
  ulong i;
  ulong n;
  SND_VOICE_SLOT *p;

  r = -1;
  i = vidGetInternalId(Id);
  if (i != -1) {
    do {
      n = i & 0xff;
      p = &synthVoice[n];
      if (p->id != i) {
        return r;
      }
      if (p->cFlags & 2) {
        inpSetMidiCtrl(10, n, p->setupMidiSet, v);
      } else {
        inpSetMidiCtrl(10, n, p->midiSet, v);
      }
      i = synthVoice[n].child;
      r = 0;
    } while (i != -1);
  }
  return r;
}

ulong fx_set_ctrl_83(ulong Id, uchar v) {
  ulong r;
  ulong i;
  ulong n;
  SND_VOICE_SLOT *p;

  r = -1;
  i = vidGetInternalId(Id);
  if (i != -1) {
    do {
      n = i & 0xff;
      p = &synthVoice[n];
      if (p->id != i) {
        return r;
      }
      if (p->cFlags & 2) {
        inpSetMidiCtrl(0x83, n, p->setupMidiSet, v);
      } else {
        inpSetMidiCtrl(0x83, n, p->midiSet, v);
      }
      i = synthVoice[n].child;
      r = 0;
    } while (i != -1);
  }
  return r;
}

ulong fx_set_ctrl14_84(ulong Id, ushort v) {
  ulong r;
  ulong i;
  ulong n;
  SND_VOICE_SLOT *p;

  r = -1;
  i = vidGetInternalId(Id);
  if (i != -1) {
    do {
      n = i & 0xff;
      p = &synthVoice[n];
      if (p->id != i) {
        return r;
      }
      if (p->cFlags & 2) {
        inpSetMidiCtrl(0x84, n, p->setupMidiSet, v >> 7);
        inpSetMidiCtrl(0x85, n, p->setupMidiSet, v & 0x7f);
      } else {
        inpSetMidiCtrl(0x84, n, p->midiSet, v >> 7);
        inpSetMidiCtrl(0x85, n, p->midiSet, v & 0x7f);
      }
      i = synthVoice[n].child;
      r = 0;
    } while (i != -1);
  }
  return r;
}

ulong fx_set_ctrl14_80(ulong Id, ushort v) {
  ulong r;
  ulong i;
  ulong n;
  SND_VOICE_SLOT *p;

  r = -1;
  i = vidGetInternalId(Id);
  if (i != -1) {
    do {
      n = i & 0xff;
      p = &synthVoice[n];
      if (p->id != i) {
        return r;
      }
      if (p->cFlags & 2) {
        inpSetMidiCtrl(0x80, n, p->setupMidiSet, v >> 7);
        inpSetMidiCtrl(0x81, n, p->setupMidiSet, v & 0x7f);
      } else {
        inpSetMidiCtrl(0x80, n, p->midiSet, v >> 7);
        inpSetMidiCtrl(0x81, n, p->midiSet, v & 0x7f);
      }
      i = synthVoice[n].child;
      r = 0;
    } while (i != -1);
  }
  return r;
}

ulong fx_set_volume(ulong Id, uchar v) {
  ulong r;
  ulong i;
  ulong n;
  SND_VOICE_SLOT *p;

  r = -1;
  i = vidGetInternalId(Id);
  if (i != -1) {
    do {
      n = i & 0xff;
      p = &synthVoice[n];
      if (p->id != i) {
        return r;
      }
      if (p->cFlags & 2) {
        inpSetMidiCtrl(7, n, p->setupMidiSet, v);
      } else {
        inpSetMidiCtrl(7, n, p->midiSet, v);
      }
      i = synthVoice[n].child;
      r = 0;
    } while (i != -1);
  }
  return r;
}

void synthVolume(uchar Vol, ushort Time, uchar Group, uchar d, long e) {
  ulong t;
  ulong i;
  SND_GROUP *g;
  uchar Type;

  if (Time == 0) {
    Time++;
  }
  t = Time;
  sndConvertMs(&t);
  switch (Group) {
    case 0xff:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if (g->type < 2) {
          g->target = Vol << 16;
          g->time = t;
          g->delta = (g->target - g->volume) / Time;
          g->seqId = -1;
        }
      }
      break;
    case 0xfc:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if ((uchar)(g->type - 2) < 2) {
          g->target = Vol << 16;
          g->time = t;
          g->delta = (g->target - g->volume) / Time;
          g->seqId = -1;
        }
      }
      break;
    case 0xfa:
      Type = 2;
      goto by_type;
    case 0xfb:
      Type = 3;
      goto by_type;
    case 0xfd:
      Type = 0;
      goto by_type;
    case 0xfe:
      Type = 1;
    by_type:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if (g->type == Type) {
          g->target = Vol << 16;
          g->time = t;
          g->delta = (g->target - g->volume) / Time;
          g->seqId = -1;
        }
      }
      break;
    default:
      synthMasterFader[Group].target = Vol << 16;
      synthMasterFader[Group].time = t;
      synthMasterFader[Group].seqMode = d;
      synthMasterFader[Group].seqId = e;
      synthMasterFader[Group].delta = (synthMasterFader[Group].target - synthMasterFader[Group].volume) / Time;
      break;
  }
}

void group_volume_set(uchar Vol, ushort Time, uchar Group) {
  ulong t;
  ulong i;
  SND_GROUP *g;
  uchar Type;

  if (Time == 0) {
    Time++;
  }
  t = Time;
  sndConvertMs(&t);
  switch (Group) {
    case 0xff:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if (g->type < 2) {
          g->pauseTarget = Vol << 16;
          g->pauseTime = t;
          g->pauseDelta = (g->pauseTarget - g->pauseVol) / Time;
        }
      }
      break;
    case 0xfc:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if ((uchar)(g->type - 2) < 2) {
          g->pauseTarget = Vol << 16;
          g->pauseTime = t;
          g->pauseDelta = (g->pauseTarget - g->pauseVol) / Time;
        }
      }
      break;
    case 0xfa:
      Type = 2;
      goto by_type;
    case 0xfb:
      Type = 3;
      goto by_type;
    case 0xfd:
      Type = 0;
      goto by_type;
    case 0xfe:
      Type = 1;
    by_type:
      for (i = 0; i < 0x20; i++) {
        g = &synthMasterFader[i];
        if (g->type == Type) {
          g->pauseTarget = Vol << 16;
          g->pauseTime = t;
          g->pauseDelta = (g->pauseTarget - g->pauseVol) / Time;
        }
      }
      break;
    default:
      synthMasterFader[Group].pauseTarget = Vol << 16;
      synthMasterFader[Group].pauseTime = t;
      synthMasterFader[Group].pauseDelta = (synthMasterFader[Group].pauseTarget -
                                            synthMasterFader[Group].pauseVol) / Time;
      break;
  }
}

void synthInit(long Freq) {
  long i;

  synthMixFrq = Freq;
  D_80144444 = 0x2800;
  synthTicksPerSecond[8] = 0x1800;
  synthIsMono = 0;
  for (i = 0; i < 32; i++) {
    synthVoice[i].id = -1;
    synthVoice[i].addr = 0;
    synthVoice[i].cFlags = 0;
    synthVoice[i].age = 0;
    synthVoice[i].prio = 0;
    synthVoice[i].loop = 0;
    synthVoice[i].midi = 0xff;
    synthVoice[i].volume = 0;
    synthVoice[i].revVolScale = 0x80;
    synthVoice[i].revVolOffset = 0;
    synthVoice[i].panning = 0x3f0000;
    synthVoice[i].sweepOff[0] = 0;
    synthVoice[i].sweepOff[1] = 0;
    synthVoice[i].sweepNum[0] = 0;
    synthVoice[i].sweepNum[1] = 0;
    synthVoice[i].block = 0;
    synthVoice[i].vGroup = 0x17;
    synthVoice[i].Lfo[0].Period = 0;
    synthVoice[i].Lfo[0].Value = 0;
    synthVoice[i].Lfo[1].Period = 0;
    synthVoice[i].Lfo[1].Value = 0;
    synthVoice[i].portTime = 500;
    synthVoice[i].portType = 0;
  }
  for (i = 0; i < 32; i++) {
    synthMasterFader[i].volume = 0;
    synthMasterFader[i].target = 0;
    synthMasterFader[i].time = 0;
    synthMasterFader[i].type = 4;
    synthMasterFader[i].pauseVol = 0x7f0000;
  }
  synthMasterFader[31].type = 1;
  for (i = 0; i < 8; i++) {
    synthMasterFader[i + 23].type = 0;
  }
  synthMasterFader[21].volume = 0x7f0000;
  synthMasterFader[22].volume = 0x7f0000;
  vidInit();
  voice_lists_init();
  for (i = 15; i >= 0; i--) {
    synthGlobalVariable[i] = 0;
  }
  voiceInitLastStarted();
}

ulong synthSendKeyOff(ulong Id) {
  ulong r;
  ulong i;
  SND_VOICE_SLOT *p;

  r = -1;
  if (sndActive) {
    i = vidGetInternalId(Id);
    if (i != -1) {
      do {
        p = &synthVoice[i & 0xff];
        if (p->id == i) {
          p->cFlags |= 8;
          r = 0;
        }
        i = p->child;
      } while (i != -1);
    }
  }
  return r;
}

void synthSetBpm(ulong Rate, uchar n) {
  if (n == 0xff) {
    n = 8;
  }
  synthTicksPerSecond[n] = ((Rate << 3) * 1536) / 240;
}

void synthSetMusicVolumeType(uchar n, uchar v) {
  if (sndActive) {
    synthMasterFader[n].type = v;
  }
}

ulong synthIsFadeOutActive(uchar n) {
  SND_GROUP *p;
  SND_GROUP *pTbl = synthMasterFader;

  p = &pTbl[n];
  if (p->type != 4 && p->time && p->delta < 0) {
    return 1;
  }
  return 0;
}

ulong synthFXStart(ushort Id, uchar a, uchar b) {
  ulong r;
  SND_FX *p;

  r = -1;
  p = dataGetFX(Id);
  if (p) {
    if (a == 0xff) {
      a = p->volume;
    }
    if (b == 0xff) {
      b = p->panning;
    }
    r = synthStartSound((p->macro << 16) | (p->priority << 8) | p->maxVoices, p->key | 0x80, a, b, 0xff, 0xff, 0, 0xff,
                      p->vGroup, 0);
  }
  return r;
}

void synthHandle(void) {
  if (synthNumSamples) {
    synthDeltaTime = synthNumSamples * 32000 / synthMixFrq * 8;
    HandleVoices();
  }
}

ulong synthGetTicksPerSecond(SND_VOICE_SLOT *p) {
  uchar *pTbl = (uchar *)synthTicksPerSecond;
  ulong off;

  if (p->midiSet != 0xff) {
    off = p->midiSet * 4;
  } else {
    off = 0x20;
  }
  return *(ulong *)(pTbl + off);
}

void synthInitPortamento(SND_VOICE_SLOT *p) {
  if (!(p->cFlags & 0x80000)) {
    if (p->portType == 1 && !(p->cFlags & 0x2000)) {
      p->portTime = 0;
    } else {
      p->portTime = p->portDuration;
    }
    p->portCurPitch = p->lastNote << 16;
  }
  if (p->midi != 0xff) {
    inpSetMidiPortState(p->midi, p->midiSet, 1);
  }
}

ulong synthGetVolume(ulong Id) {
  ulong i;
  ulong n;

  i = vidGetInternalId(Id);
  if (i != -1) {
    n = i & 0xff;
    if (synthVoice[n].id == i) {
      if (synthVoice[n].cFlags & 2) {
        return 0;
      }
      return synthVoice[n].curOutputVolume;
    }
  }
  return 0;
}

void synthGuardSet(void) {
  synthGuard = 0x2a;
}
