#include "common/common.h"
#include "common/ultra.h"

typedef struct {
  ushort Macro;
  uchar Prio;
  uchar Max;
  uchar Midi;
  uchar Index;
  uchar Reserved[2];
} SND_PAGE;

typedef struct {
  ulong Base;
  ulong Addr;
  ulong Frac;
  ulong Time;
} SND_TRACK;

typedef struct {
  ulong Frac;
  ulong Time;
} SND_TICK;

typedef struct {
  SND_TICK T;
  ulong Last;
  uchar *pTrack[3];
  ushort Value;
  ushort Mod;
  ulong BendTime;
  ulong ModTime;
  uchar Midi;
  signed char VelAdd;
  signed char Trans;
  uchar Track;
} SND_PATTERN;

typedef struct {
  ushort Delta;
  uchar Key;
  uchar Vel;
  ushort Len;
} SND_NOTE_DATA;

typedef struct {
  ushort SongId;
  ushort Reserved;
  struct {
    uchar Program;
    uchar Volume;
    uchar Pan;
    uchar Reverb;
    uchar Chorus;
    uchar Reserved[3];
  } Ch[16];
} SND_MIDISETUP;

typedef struct {
  ulong Flags;
  ulong Mute[2];
  ushort Speed;
  ushort Time;
  uchar Target;
  uchar unk_11;
  uchar VolDefNum;
  uchar *VolDef;
  uchar FadedNum;
  uchar *Faded;
} SND_PLAYPARA;

typedef struct {
  ulong SeqId1;
  ushort Time1;
  ulong SeqId2;
  ushort Time2;
  void *Arr2;
  ushort GroupId2;
  ushort SongId2;
  uchar Vol2;
  ulong Mute2[2];
  ushort Speed2;
  uchar Flags;
} SND_CROSSFADE;

typedef struct {
  ulong publicId;
  SND_PAGE *normtab;
  uchar normTrans[0x80];
  SND_PAGE *drumtab;
  uchar drumTrans[0x80];
  ulong arrbase;
  ulong Mute[2];
  ulong Add;
  long Add_hi;
  ulong Time;
  ulong Bpm;
  SND_TRACK track[64];
  uchar trackVolGroup[0x40];
  SND_PATTERN Pattern[64];
  ulong *pTempo;
  ulong *pTempoCur;
  ulong TempoFrac;
  ulong TempoTime;
  struct SND_NOTE *pNoteUsed;
  struct SND_NOTE *pNoteFree;
  ulong prgState[16];
  uchar active;
  uchar free;
  ushort speed;
  uchar defVGroup;
  uchar loopDisable;
  ushort loopCnt;
  SND_CROSSFADE Cross;
  ulong syncSeqIdPtr;
  uchar syncActive;
} SND_PLAYER;

typedef struct SND_NOTE {
  struct SND_NOTE *pNext;
  struct SND_NOTE *pPrev;
  ulong Id;
  long End;
  long Frac;
  long Time;
} SND_NOTE;

ulong synthStartSound(ulong Id, uchar Key, uchar Vol, uchar Pan, uchar Midi, uchar MidiSet, long Step, long Track,
                      uchar Group, long Fade);

void seqPause(long);

void seqContinue(long Id);

void fx_stop(ulong Id);

void seqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode);

void synthVolume(uchar Vol, ushort Time, uchar Group, uchar d, long e);

void seqStop(long);

typedef struct {
  ulong tTab;
  ulong pTab;
  ulong tmTab;
  ulong mTrack;
  ulong info;
  ulong loopPoint;
} SND_ARR;

typedef struct {
  ulong Time;
  uchar Prg;
  uchar Vol;
  uchar Res[2];
  ushort Pat;
  uchar Trans;
  uchar VelAdd;
} SND_TENTRY;

typedef struct {
  ulong headerLen;
  ulong Bend;
  ulong Mod;
  uchar Data[4];
} SND_PAT_HDR;

void HandleTempoTrack(ulong a);

void synthSetMusicVolumeType(uchar vGroup, uchar Type);

extern uchar synthTrackVolume[64];

void synthSetBpm(ulong Bpm, uchar Seq);

void inpResetMidiCtrl(uchar Ch, uchar Set);

void inpSetMidiCtrl(uchar Ctrl, uchar Ch, uchar Set, uchar v);

void seqCrossFade(SND_CROSSFADE *ci, ulong *new_seqId, uchar irq_call);

void sndSeqSpeed(ulong Id, ushort Val);

long seqPlaySong(ushort GroupId, ushort Id, void *Arr, SND_PLAYPARA *pp, uchar Locked);

void seqMute(long Id, ulong Mask1, ulong Mask2);

/* the deferred inline functions, written at the end in this order */
void sndSeqStop(long a);
void sndSeqPause(long a);
void sndSeqContinue(long a);
void sndSeqMute(ulong Id, ulong Mask1, ulong Mask2);
ushort sndSeqGetLoopCnt(ulong Id);
long sndSeqLoop(ulong Id, uchar On);
ulong sndSeqGetValid(long Id);
void sndSeqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode);
ulong sndSeqGetVolGroup(ulong Id);
void sndSeqAssignVolGroup2Track(ulong Id, uchar Track, uchar vGroup);
void sndSeqCrossFade(SND_CROSSFADE *ci, ulong *new_seqId);
long sndSeqCrossFadeDone(ulong *new_seqId);
void seqKillAllInstances(void);
void seqSpeed(ulong Id, ushort Speed);

SND_NOTE seqNote[256] BSS = {0};
SND_NOTE *noteFree BSS = {0};
uchar D_8013BC84[0xC] BSS = {0};
SND_PLAYER seqInstance[8] BSS = {0};
ulong curSeqId BSS = {0};
uchar curFadeOutState BSS = {0};
uchar D_80143C55 BSS = {0};
ushort D_80143C56 BSS = {0};
SND_PLAYER *cseq BSS = {0};
long seq_next_id BSS = {0};

static inline long seqGetPrivateId(ulong Id) {
  ulong i;

  for (i = 0; i < 8; i++) {
    if (!seqInstance[i].free && seqInstance[i].publicId == (Id & 0x7FFFFFFF)) {
      return i | (Id & 0x80000000);
    }
  }
  return -1;
}

static inline void BuildTransTab(uchar *Tab, SND_PAGE *Page) {
  uchar i;

  for (i = 0; i < 128; ++i) {
    Tab[i] = 0xff;
  }
  for (i = 0; Page->Index != 0xff; ++i, Page++) {
    Tab[Page->Index] = i;
  }
}

static inline SND_NOTE *AllocateNote(void) {
  SND_NOTE *n;
  SND_NOTE *next;

  n = noteFree;
  if (n) {
    next = n->pNext;
    noteFree = next;
    if (next) {
      next->pPrev = 0;
    }
    n->pPrev = 0;
    n->pNext = cseq->pNoteUsed;
    if (n->pNext) {
      cseq->pNoteUsed->pPrev = n;
    }
    cseq->pNoteUsed = n;
  }
  return n;
}

static inline void DoPrgChange(SND_PLAYER *s, uchar Prg, uchar Midi) {
  if (Midi != 9) {
    Prg = s->normTrans[Prg];
    if (Prg != 0xff) {
      s->prgState[Midi] = s->normtab[Prg].Macro << 16 | s->normtab[Prg].Prio << 8 | s->normtab[Prg].Max;
    }
  } else {
    Prg = s->drumTrans[Prg];
    if (Prg != 0xff) {
      s->prgState[Midi] = s->drumtab[Prg].Macro << 16 | s->drumtab[Prg].Prio << 8 | s->drumtab[Prg].Max;
    }
  }
}

static inline ulong GetPublicId(ulong SeqId) {
  ulong Id;
  ulong i;

  do {
    Id = seq_next_id;
    seq_next_id = (Id + 1) & 0x7fffffff;
    for (i = 0; i < 8; i++) {
      if (!seqInstance[i].free && seqInstance[i].publicId == Id) {
        Id = -1;
        break;
      }
    }
  } while (Id == -1);
  seqInstance[SeqId].publicId = Id;
  return Id;
}

static inline long Snd_player_find2(ulong Id) {
  ulong i;
  long n;

  for (i = 0; i < 8; i++) {
    if (!seqInstance[i].free && seqInstance[i].publicId == (Id & 0x7FFFFFFF)) {
      n = i | (Id & 0x80000000);
      goto done;
    }
  }
  n = -1;
done:
  return n;
}

inline void sndSeqContinue(long a) {
  if (sndActive) {
    hwDisableIrq();
    seqContinue(a);
    hwEnableIrq();
  }
}

inline void sndSeqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode) {
  if (sndActive) {
    hwDisableIrq();
    seqVolume(Vol, Time, Id, Mode);
    hwEnableIrq();
  }
}

inline void sndSeqMute(ulong Id, ulong Mask1, ulong Mask2) {
  if (sndActive) {
    hwDisableIrq();
    seqMute(Id, Mask1, Mask2);
    hwEnableIrq();
  }
}
uchar HandleEvent(void);
uchar HandleTracks(void);
void seqPause(long Id);
void seqStop(long Id);
void seqMute(long Id, ulong a, ulong b);

inline void seqSpeed(ulong Id, ushort Speed) {
  long n;

  n = Snd_player_find2(Id);
  Id = n;
  if (Id != -1) {
    if (!(Id & 0x80000000)) {
      seqInstance[Id].speed = Speed;
    } else {
      Id &= 0x7fffffff;
      seqInstance[Id].Cross.Flags |= 0x20;
      seqInstance[Id].Cross.Speed2 = Speed;
    }
  }
}

extern long synthNumSamples;

extern uchar synthGuard;

ulong sndFXCheck(ulong Id);

void HandlePitchWheel(void);

void HandleModWheel(void);

ulong synthIsFadeOutActive(uchar n);

void HandlePatternTime(void);
uchar HandleNotes(void);

ulong seqStartPlay(SND_PAGE *Norm, SND_PAGE *Drum, SND_MIDISETUP *Setup, ulong *Arr, SND_PLAYPARA *Para) {
  long i;
  long k;
  ulong SeqId;
  ulong Bpm;
  ulong *Tracks;
  SND_PLAYER *s;
  SND_PAGE *Page;
  uchar *Tab;
  SND_PAGE *pg;
  uchar n;
  uchar m;

  for (SeqId = 0; SeqId < 8; SeqId++) {
    if (seqInstance[SeqId].free) {
      break;
    }
  }
  if (SeqId == 8) {
    goto fail;
  }
  s = &seqInstance[SeqId];
  s->normtab = Norm;
  s->syncActive = 0;
  s->drumtab = Drum;
  s->arrbase = (ulong)Arr;
  BuildTransTab(s->normTrans, s->normtab);
  BuildTransTab(s->drumTrans, s->drumtab);
  s->defVGroup = SeqId + 0x17;
  for (i = 0; i < 64; i++) {
    s->trackVolGroup[i] = s->defVGroup;
  }
  if (Para == 0) {
    s->Mute[0] = -1;
    s->Mute[1] = -1;
    s->speed = 0x100;
  } else {
    if (Para->Flags & 1) {
      s->Mute[0] = Para->Mute[0];
      s->Mute[1] = Para->Mute[1];
    } else {
      s->Mute[0] = -1;
      s->Mute[1] = -1;
    }
    if (Para->Flags & 2) {
      s->speed = Para->Speed;
    } else {
      s->speed = 0x100;
    }
    if (Para->Flags & 8) {
      for (i = 0; i < Para->VolDefNum; i++) {
        s->trackVolGroup[Para->VolDef[i * 2]] = Para->VolDef[i * 2 + 1];
        synthSetMusicVolumeType(Para->VolDef[i * 2 + 1], 0);
      }
    }
    if (Para->Flags & 4) {
      synthVolume(Para->Target, Para->Time, s->defVGroup, 0, 0);
      for (i = 0; i < Para->FadedNum; i++) {
        synthVolume(Para->Target, Para->Time, Para->Faded[i], 0, 0);
      }
    }
  }
  Bpm = Arr[4];
  s->Bpm = Bpm;
  synthSetBpm(Bpm, SeqId);
  if (Arr[3]) {
    s->pTempoCur = s->pTempo = (ulong *)(Arr[3] + (ulong)Arr);
    s->TempoFrac = 0;
    s->TempoTime = 0;
  } else {
    s->pTempo = 0;
  }
  s->loopDisable = 0;
  Tracks = (ulong *)(Arr[0] + (ulong)Arr);
  for (i = 0; i < 64; i++) {
    synthTrackVolume[i] = 0x7f;
    s->track[i].Frac = 0;
    s->track[i].Time = 0;
    s->Pattern[i].pTrack[0] = 0;
    s->Pattern[i].pTrack[1] = 0;
    s->Pattern[i].pTrack[2] = 0;
    if (Tracks[i]) {
      s->track[i].Addr = s->track[i].Base = Tracks[i] + (ulong)Arr;
    } else {
      s->track[i].Addr = s->track[i].Base = 0;
    }
  }
  s->pNoteUsed = 0;
  s->pNoteFree = 0;
  for (i = 0; i < 16; i++) {
    inpResetMidiCtrl(i, SeqId);
  }
  for (i = 0; i < 16; i++) {
    s->prgState[i] = -1;
  }
  Page = s->normtab;
  Tab = s->normTrans;
  for (k = 0; k < 2; k++) {
    for (i = 0; i < 128; i++) {
      if ((n = Tab[i]) != 0xff) {
        if ((m = Page[n].Midi) != 0xff) {
          s->prgState[m] = Page[n].Macro << 16 | Page[n].Prio << 8 | Page[n].Max;
        }
      }
    }
    Page = s->drumtab;
    Tab = s->drumTrans;
  }
  if (Setup) {
    for (i = 0; i < 16; i++) {
      DoPrgChange(s, Setup->Ch[i].Program, i);
      inpSetMidiCtrl(7, i, SeqId, Setup->Ch[i].Volume);
      inpSetMidiCtrl(10, i, SeqId, Setup->Ch[i].Pan);
      inpSetMidiCtrl(0x5b, i, SeqId, Setup->Ch[i].Reverb);
      inpSetMidiCtrl(0x5d, i, SeqId, Setup->Ch[i].Chorus);
    }
  }
  s->loopCnt = 0;
  if (Para == 0 || !(Para->Flags & 0x10)) {
    s->active = 1;
  }
  SeqId = GetPublicId(SeqId);
  s->free = 0;
  return SeqId;
fail:
  return -1;
}

uchar HandleEvent(void) {
  long i;
  uchar Active;
  SND_NOTE_DATA *e;
  ulong Time;
  uchar Midi;
  long Key;
  long Vel;
  long Track;
  long Step;
  ulong Mac;
  long c;
  SND_NOTE *n;

  Active = 0;
  for (i = 0; i < 0x40; i++) {
    while (cseq->Pattern[i].pTrack[0]) {
      Active = 1;
      Time = ((SND_NOTE_DATA *)cseq->Pattern[i].pTrack[0])->Delta + cseq->Pattern[i].Last;
      if (cseq->Pattern[i].T.Time + cseq->Time < Time) {
        break;
      }
      cseq->Pattern[i].Last = Time;
      e = (SND_NOTE_DATA *)cseq->Pattern[i].pTrack[0];
      Midi = cseq->Pattern[i].Midi;
      Key = e->Key;
      Vel = e->Vel;
      if (Key == 0xff && Vel == Key) {
        cseq->Pattern[i].pTrack[0] = 0;
        continue;
      }
      Step = 4;
      if (Key & 0x80) {
        if (Vel == 0) {
          DoPrgChange(cseq, Key & 0x7f, Midi);
        } else if (Vel == 1) {
          inpSetMidiCtrl(0x82, Midi, curSeqId, Key & 0x7f);
        } else if (Vel & 0x80) {
          c = Vel & 0x7f;
          if (c == 0x68) {
            if (cseq->syncActive) {
              seqCrossFade(&cseq->Cross, (ulong *)cseq->syncSeqIdPtr, 1);
              cseq->syncActive = 0;
            }
          } else {
            inpSetMidiCtrl(c, Midi, curSeqId, Key & 0x7f);
          }
        } else {
          goto Note;
        }
      } else {
      Note:
        if (Key || Vel) {
        Track = cseq->Pattern[i].Track;
        Step = 6;
        if (cseq->Mute[Track / 32] & (1 << (Track & 0x1f))) {
          Mac = cseq->prgState[(uchar)Midi];
          if (Mac != -1) {
            Key += cseq->Pattern[i].Trans;
            Key = Key > 0x7f ? 0x7f : Key < 0 ? 0 : Key;
            Vel += cseq->Pattern[i].VelAdd;
            Vel = Vel > 0x7f ? 0x7f : Vel < 0 ? 0 : Vel;
            n = AllocateNote();
            if (n) {
              Mac = synthStartSound(Mac, Key, Vel, 0x40, Midi, curSeqId, 0, Track, cseq->trackVolGroup[Track],
                                    curFadeOutState ? -1 : 0);
              if (Mac != -1) {
                n->Id = Mac;
                n->End = Time + ((SND_NOTE_DATA *)cseq->Pattern[i].pTrack[0])->Len;
                *(SND_TICK *)&n->Frac = cseq->Pattern[i].T;
              } else {
                if (n->pNext) {
                  n->pNext->pPrev = n->pPrev;
                }
                if (n->pPrev) {
                  n->pPrev->pNext = n->pNext;
                } else {
                  cseq->pNoteUsed = n->pNext;
                }
                n->pNext = noteFree;
                if (noteFree) {
                  noteFree->pPrev = n;
                }
                n->pPrev = 0;
                noteFree = n;
              }
            }
          }
        }
        }
      }
      cseq->Pattern[i].pTrack[0] += Step;
    }
  }
  return Active;
}

void HandlePatternTime(void) {
  long i;
  long v;

  i = 0;
  if (synthGuard && synthGuard != 0x2a && !(sndRand() & 3)) {
    i = (ushort)(sndRand() % 63);
  }
  for (; i < 64; i++) {
    if (cseq->Pattern[i].pTrack[0] || cseq->Pattern[i].pTrack[1] || cseq->Pattern[i].pTrack[2]) {
      v = cseq->Pattern[i].T.Frac + cseq->Add;
      cseq->Pattern[i].T.Frac = v & 0xffff;
      cseq->Pattern[i].T.Time += (v >> 16) + cseq->Add_hi;
    }
  }
}

uchar HandleNotes(void) {
  SND_NOTE *p;
  SND_NOTE *pNext;
  long v;

  if (cseq->pNoteUsed == 0) {
    return 0;
  }
  p = cseq->pNoteUsed;
  do {
    pNext = p->pNext;
    if (p->Time + (long)cseq->Time >= p->End) {
      synthSendKeyOff(p->Id);
      if (p->pNext) {
        p->pNext->pPrev = p->pPrev;
      }
      if (p->pPrev) {
        p->pPrev->pNext = p->pNext;
      } else {
        cseq->pNoteUsed = p->pNext;
      }
      if ((p->pNext = cseq->pNoteFree) != 0) {
        cseq->pNoteFree->pPrev = p;
      }
      p->pPrev = 0;
      cseq->pNoteFree = p;
    } else {
      v = p->Frac + cseq->Add;
      p->Frac = v & 0xffff;
      p->Time += (v >> 16) + cseq->Add_hi;
    }
    p = pNext;
  } while (p);
  return 1;
}

void HandlePitchWheel(void) {
  long i;
  uchar done;
  uchar c0;
  ulong c1;
  ulong t;
  long n;
  uchar *p;
  ulong d;

  for (i = 0; i < 64; i++) {
    if (cseq->Pattern[i].pTrack[1]) {
      done = 0;
      do {
        c0 = cseq->Pattern[i].pTrack[1][0];
        c1 = cseq->Pattern[i].pTrack[1][1];
        if (c0 == 0x80 && c1 == 0) {
          cseq->Pattern[i].pTrack[1] = 0;
        } else {
          if (c0 & 0x80) {
            d = c1 | (c0 & 0x7f) << 8;
            n = 2;
          } else {
            d = c0;
            n = 1;
          }
          t = d + cseq->Pattern[i].BendTime;
          if (cseq->Pattern[i].T.Time + cseq->Time >= t) {
            cseq->Pattern[i].pTrack[1] += n;
            cseq->Pattern[i].BendTime = t;
            p = cseq->Pattern[i].pTrack[1];
            c0 = p[0];
            c1 = p[1];
            if (c0 & 0x80) {
              n = (long)((c1 | (c0 & 0x7f) << 8) << 17) >> 17;
              cseq->Pattern[i].pTrack[1] = p + 2;
            } else {
              n = (long)(c0 << 25) >> 25;
              cseq->Pattern[i].pTrack[1] = p + 1;
            }
            inpSetMidiCtrl(0x80, cseq->Pattern[i].Midi, (uchar)curSeqId,
                           (cseq->Pattern[i].Value += n | ((ulong)n >> 31 >> 1)) >> 7);
            inpSetMidiCtrl(0x81, cseq->Pattern[i].Midi, (uchar)curSeqId, cseq->Pattern[i].Value & 0x7f);
            continue;
          }
        }
        done = 1;
      } while (!done);
    }
  }
}

void HandleModWheel(void) {
  long i;
  uchar done;
  uchar *p = 0;
  uchar c0;
  ulong c1;
  ulong d;
  long n;
  ulong t;
  long dv;

  for (i = 0; i < 64; i++) {
    if (cseq->Pattern[i].pTrack[2]) {
      done = 0;
      do {
        c0 = cseq->Pattern[i].pTrack[2][0];
        c1 = cseq->Pattern[i].pTrack[2][1];
        if (c0 == 0x80 && c1 == 0) {
          cseq->Pattern[i].pTrack[2] = 0;
        } else {
          if (c0 & 0x80) {
            d = c1 | (c0 & 0x7f) << 8;
            n = 2;
          } else {
            d = c0;
            n = 1;
          }
          t = cseq->Pattern[i].ModTime;
          t += (short)d;
          if (cseq->Pattern[i].T.Time + cseq->Time >= t) {
            cseq->Pattern[i].ModTime = t;
            cseq->Pattern[i].pTrack[2] += n;
            do {
              p = cseq->Pattern[i].pTrack[2];
              c0 = p[0];
              c1 = p[1];
            } while (0);
            if (c0 & 0x80) {
              d = (long)((c1 | (c0 & 0x7f) << 8) << 17) >> 17;
              cseq->Pattern[i].pTrack[2] = p + 2;
            } else {
              d = (long)(c0 << 24) >> 24;
              cseq->Pattern[i].pTrack[2] = p + 1;
            }
            inpSetMidiCtrl(0x01, cseq->Pattern[i].Midi, (uchar)curSeqId, (cseq->Pattern[i].Mod += d) >> 7);
            inpSetMidiCtrl(0x21, cseq->Pattern[i].Midi, (uchar)curSeqId, cseq->Pattern[i].Mod & 0x7f);
            continue;
          }
        }
        done = 1;
      } while (!done);
    }
  }
}

uchar HandleTracks(void) {
  long i;
  uchar Active;
  uchar First;
  SND_TENTRY *e;
  SND_TENTRY *q;
  SND_PAT_HDR *p;
  ulong Pat;
  ulong v, x;
  ulong t;

  First = 1;
  Active = 0;
  for (i = 0; i < 0x40; i++) {
    if (cseq->track[i].Addr) {
      e = (SND_TENTRY *)cseq->track[i].Addr;
      Active = 1;
      while (cseq->track[i].Time + cseq->Time >= (e = (SND_TENTRY *)cseq->track[i].Addr)->Time) {
        Pat = e->Pat;
        q = e;
        switch (Pat) {
          case 0xffff:
            cseq->track[i].Addr = 0;
            goto Next;
          case 0xfffe:
            if (cseq->loopDisable) {
              cseq->track[i].Addr = 0;
              goto Next;
            }
            v = *(ushort *)&e->Trans;
            cseq->track[i].Addr = cseq->track[i].Base + v * sizeof(SND_TENTRY);
            cseq->track[i].Time = ((SND_ARR *)cseq->arrbase)->loopPoint;
            cseq->track[i].Frac = 0;
            if (First) {
              First = 0;
              HandleTempoTrack(((SND_ARR *)cseq->arrbase)->loopPoint);
              cseq->loopCnt++;
            }
            break;
          default:
            t = ((SND_ARR *)cseq->arrbase)->pTab + cseq->arrbase;
            p = (SND_PAT_HDR *)(((ulong *)t)[Pat] + cseq->arrbase);
            cseq->Pattern[i].T.Time = 0;
            cseq->Pattern[i].T.Frac = 0;
            cseq->Pattern[i].Last = 0;
            cseq->Pattern[i].pTrack[0] = (uchar *)p->Data;
            if (p->Bend) {
              cseq->Pattern[i].pTrack[1] = (uchar *)(p->Bend + cseq->arrbase);
            } else {
              cseq->Pattern[i].pTrack[1] = 0;
            }
            cseq->Pattern[i].BendTime = 0;
            cseq->Pattern[i].Value = 0x2000;
            if (p->Mod) {
              cseq->Pattern[i].pTrack[2] = (uchar *)(p->Mod + cseq->arrbase);
            } else {
              cseq->Pattern[i].pTrack[2] = 0;
            }
            cseq->Pattern[i].ModTime = 0;
            cseq->Pattern[i].Mod = 0;
            cseq->Pattern[i].Midi = ((uchar *)(((SND_ARR *)cseq->arrbase)->tmTab + cseq->arrbase))[i];
            cseq->Pattern[i].VelAdd = q->VelAdd;
            cseq->Pattern[i].Trans = q->Trans;
            cseq->Pattern[i].Track = i;
            if (q->Prg != 0xff) {
              DoPrgChange(cseq, q->Prg, cseq->Pattern[i].Midi);
            }
            x = q->Vol;
            if (x != 0xff) {
              inpSetMidiCtrl(7, cseq->Pattern[i].Midi, (uchar)curSeqId, x);
            }
            cseq->track[i].Addr += sizeof(SND_TENTRY);
        }
      }
      v = cseq->track[i].Frac + cseq->Add;
      cseq->track[i].Frac = v & 0xffff;
      v >>= 16;
      cseq->track[i].Time += v + cseq->Add_hi;
    }
  Next:;
  }
  return Active;
}

void HandleTempoTrack(ulong Time) {
  ulong *p;
  long r;
  ulong v;
  ulong x;

  p = cseq->pTempo;
  if (p) {
    cseq->pTempoCur = p;
    cseq->TempoTime = Time;
    cseq->TempoFrac = 0;
    if (cseq->pTempo != NULL) {
      while (cseq->pTempoCur[0] != -1) {
        if (cseq->pTempoCur[0] > cseq->TempoTime + cseq->Time) {
          break;
        }
        synthSetBpm(cseq->Bpm = cseq->pTempoCur[1], (uchar)curSeqId);
        cseq->pTempoCur += 2;
      }
    }
    r = (synthNumSamples << 16) / synthMixFrq;
    x = (cseq->Bpm * 3 << 10) / 60 * r >> 3;
    v = x * cseq->speed;
    x = (v >> 8) & 0xffff;
    cseq->Add = x;
    cseq->Add_hi = v >> 24;
    cseq->Time = cseq->Add_hi >> 1;
  }
}

void seqPause(long Id) {
  SND_PLAYER *p;
  SND_PLAYER *p2;
  SND_NOTE *q;
  SND_NOTE *r;

  if ((Id = Snd_player_find2(Id)) != -1) {
    if (!(Id & 0x80000000)) {
      if (seqInstance[Id].active && !seqInstance[Id].free) {
        seqInstance[Id].active = 0;
        p = &seqInstance[Id];
        for (q = p->pNoteUsed; q; q = q->pNext) {
          fx_stop(q->Id);
        }
        for (q = p->pNoteFree; q; q = q->pNext) {
          fx_stop(q->Id);
        }
        p2 = &seqInstance[Id];
        if ((r = p2->pNoteUsed) != NULL) {
          while (r->pNext) {
            r = r->pNext;
          }
          if (noteFree) {
            r->pNext = noteFree;
            noteFree->pPrev = r;
          }
          noteFree = p2->pNoteUsed;
          p2->pNoteUsed = NULL;
        }
        if ((r = p2->pNoteFree) != NULL) {
          while (r->pNext) {
            r = r->pNext;
          }
          if (noteFree) {
            r->pNext = noteFree;
            noteFree->pPrev = r;
          }
          noteFree = p2->pNoteFree;
          p2->pNoteFree = NULL;
        }
      }
    } else {
      Id &= 0x7FFFFFFF;
      if (seqInstance[Id].active && !seqInstance[Id].free) {
        seqInstance[Id].Cross.Flags |= 8;
      }
    }
  }
}

void seqStop(long Id) {
  SND_PLAYER *p;
  SND_PLAYER *p2;
  SND_NOTE *q;
  SND_NOTE *r;

  if ((Id = Snd_player_find2(Id)) != -1) {
    if (!(Id & 0x80000000)) {
      if (seqInstance[Id].active && !seqInstance[Id].free) {
        seqInstance[Id].active = 0;
        p = &seqInstance[Id];
        for (q = p->pNoteUsed; q; q = q->pNext) {
          fx_stop(q->Id);
        }
        for (q = p->pNoteFree; q; q = q->pNext) {
          fx_stop(q->Id);
        }
        p2 = &seqInstance[Id];
        if ((r = p2->pNoteUsed) != NULL) {
          while (r->pNext) {
            r = r->pNext;
          }
          if (noteFree) {
            r->pNext = noteFree;
            noteFree->pPrev = r;
          }
          noteFree = p2->pNoteUsed;
          p2->pNoteUsed = NULL;
        }
        if ((r = p2->pNoteFree) != NULL) {
          while (r->pNext) {
            r = r->pNext;
          }
          if (noteFree) {
            r->pNext = noteFree;
            noteFree->pPrev = r;
          }
          noteFree = p2->pNoteFree;
          p2->pNoteFree = NULL;
        }
      }
      seqInstance[Id].free = 1;
    } else {
      Id &= 0x7FFFFFFF;
      if (seqInstance[Id].active && !seqInstance[Id].free) {
        seqInstance[Id].syncSeqIdPtr = 0;
      }
    }
  }
}

void sndSeqSpeed(ulong Id, ushort Val) {
  if (sndActive) {
    hwDisableIrq();
    seqSpeed(Id, Val);
    hwEnableIrq();
  }
}

void seqContinue(long Id) {
  if ((Id = Snd_player_find2(Id)) != -1) {
    if (!(Id & 0x80000000)) {
      seqInstance[Id].active = 1;
    } else {
      seqInstance[Id & 0x7FFFFFFF].Cross.Flags &= ~8;
    }
  }
}

void seqMute(long Id, ulong a, ulong b) {
  if ((Id = Snd_player_find2(Id)) != -1) {
    if (!(Id & 0x80000000)) {
      seqInstance[Id].Mute[0] = a;
      seqInstance[Id].Mute[1] = b;
    } else {
      Id &= 0x7FFFFFFF;
      seqInstance[Id].Cross.Mute2[0] = a;
      seqInstance[Id].Cross.Mute2[1] = b;
      seqInstance[Id].Cross.Flags |= 0x10;
    }
  }
}

void seqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode) {
  long n;
  ulong i;
  ulong j;
  ulong k;

  k = Id;
  for (j = 0; j < 8; j++) {
    if (!seqInstance[j].free && seqInstance[j].publicId == (Id & 0x7FFFFFFF)) {
      n = j | (Id & 0x80000000);
      goto found;
    }
  }
  n = -1;
found:
  if (n != -1) {
    if (n >= 0) {
      synthVolume(Vol, Time, seqInstance[n].defVGroup, Mode, k);
      for (i = 0; i < 64; i++) {
        if (seqInstance[n].trackVolGroup[i] != seqInstance[n].defVGroup) {
          synthVolume(Vol, Time, seqInstance[n].trackVolGroup[i], 0, 0);
        }
      }
    } else {
      n &= 0x7FFFFFFF;
      switch (Mode & 0xf) {
        case 0:
          seqInstance[n].Cross.Vol2 = Vol;
          break;
        case 1:
          seqInstance[n].syncSeqIdPtr = 0;
          break;
        case 2:
          seqInstance[n].Cross.Vol2 = Vol;
          seqInstance[n].Cross.Flags |= 8;
          break;
        case 3:
          seqInstance[n].Cross.Vol2 = Vol;
          seqInstance[n].Cross.Flags |= 0x80;
          break;
      }
    }
  }
}

void seqCrossFade(SND_CROSSFADE *ci, ulong *new_seqId, uchar irq_call) {
  SND_PLAYPARA pp;
  long SeqId;

  SeqId = seqGetPrivateId(ci->SeqId1);
  if (SeqId == -1) {
    return;
  }
  if (ci->Flags & 4) {
    seqInstance[SeqId].Cross = *ci;
    seqInstance[SeqId].syncActive = 1;
    seqInstance[SeqId].syncSeqIdPtr = (ulong)new_seqId;
    seqInstance[SeqId].Cross.Flags &= ~4;
    *new_seqId = ci->SeqId1 | 0x80000000;
    return;
  }
  if (irq_call) {
    if (ci->Flags & 1) {
      seqVolume(0, ci->Time1, ci->SeqId1, 2);
    } else if (ci->Flags & 0x40) {
      seqVolume(0, ci->Time1, ci->SeqId1, 3);
    } else {
      seqVolume(0, ci->Time1, ci->SeqId1, 1);
    }
  } else {
    if (ci->Flags & 1) {
      sndSeqVolume(0, ci->Time1, ci->SeqId1, 2);
    } else if (ci->Flags & 0x40) {
      sndSeqVolume(0, ci->Time1, ci->SeqId1, 3);
    } else {
      sndSeqVolume(0, ci->Time1, ci->SeqId1, 1);
    }
  }
  if (new_seqId == NULL) {
    return;
  }
  if (ci->Flags & 2) {
    if (seqGetPrivateId(ci->SeqId2) != -1) {
      if (irq_call) {
        seqContinue(ci->SeqId2);
        seqVolume(ci->Vol2, ci->Time2, ci->SeqId2, 0);
        if (ci->Flags & 0x10) {
          seqMute(ci->SeqId2, ci->Mute2[0], ci->Mute2[1]);
        }
        if (ci->Flags & 0x20) {
          seqSpeed(ci->SeqId2, ci->Speed2);
        }
      } else {
        sndSeqContinue(ci->SeqId2);
        sndSeqVolume(ci->Vol2, ci->Time2, ci->SeqId2, 0);
        if (ci->Flags & 0x10) {
          sndSeqMute(ci->SeqId2, ci->Mute2[0], ci->Mute2[1]);
        }
        if (ci->Flags & 0x20) {
          sndSeqSpeed(ci->SeqId2, ci->Speed2);
        }
      }
      *new_seqId = ci->SeqId2;
    } else {
      *new_seqId = -1;
    }
  } else {
    pp.Flags = 4;
    if (ci->Flags & 8) {
      pp.Flags |= 0x10;
    }
    if (ci->Flags & 0x20) {
      pp.Flags |= 2;
      pp.Speed = ci->Speed2;
    }
    if (ci->Flags & 0x10) {
      pp.Flags |= 1;
      pp.Mute[0] = ci->Mute2[0];
      pp.Mute[1] = ci->Mute2[1];
    }
    pp.Time = ci->Time2;
    pp.Target = ci->Vol2;
    pp.FadedNum = 0;
    if (irq_call) {
      if ((*new_seqId = seqPlaySong(ci->GroupId2, ci->SongId2, ci->Arr2, &pp, 1)) != -1 && (ci->Flags & 0x80)) {
        seqMute(*new_seqId, 0, 0);
      }
    } else {
      if ((*new_seqId = sndSeqPlay(ci->GroupId2, ci->SongId2, ci->Arr2, &pp)) != -1 && (ci->Flags & 0x80)) {
        sndSeqMute(*new_seqId, 0, 0);
      }
    }
  }
}

void seqHandle(void) {
  ulong i;
  SND_PLAYER *p;
  SND_NOTE *q;
  SND_NOTE *pNext;
  uchar b;
  uchar a;
  uchar c;
  long r;
  ulong v;
  ulong x;
  ulong w;

  if (!synthNumSamples) {
    return;
  }
  for (i = 0; i < 8; i++) {
    p = &seqInstance[i];
    if (!p->active) {
      continue;
    }
    cseq = p;
    curSeqId = i;
    c = synthIsFadeOutActive(p->defVGroup);
    curFadeOutState = c;
    if (cseq->pTempo) {
      while (cseq->pTempoCur[0] != -1) {
        if (cseq->pTempoCur[0] > cseq->TempoTime + cseq->Time) {
          break;
        }
        synthSetBpm(cseq->Bpm = cseq->pTempoCur[1], (uchar)curSeqId);
        cseq->pTempoCur += 2;
      }
    }
    r = (synthNumSamples << 16) / synthMixFrq;
    x = (cseq->Bpm * 3 << 10) / 60 * r >> 3;
    v = x * cseq->speed;
    x = (v >> 8) & 0xffff;
    cseq->Add = x;
    cseq->Add_hi = v >> 24;
    cseq->Time = cseq->Add_hi >> 1;
    if (cseq->pTempo) {
      w = cseq->TempoFrac + cseq->Add;
      cseq->TempoFrac = w & 0xffff;
      cseq->TempoTime += (w >> 16) + cseq->Add_hi;
    }
    a = HandleTracks();
    b = HandleEvent();
    HandlePitchWheel();
    HandleModWheel();
    HandlePatternTime();
    c = HandleNotes();
    for (q = cseq->pNoteFree; q; q = pNext) {
      pNext = q->pNext;
      if (sndFXCheck(q->Id) == -1) {
        if (q->pNext) {
          q->pNext->pPrev = q->pPrev;
        }
        if (q->pPrev) {
          q->pPrev->pNext = q->pNext;
        } else {
          cseq->pNoteFree = q->pNext;
        }
        if ((q->pNext = noteFree) != NULL) {
          (noteFree)->pPrev = q;
        }
        q->pPrev = NULL;
        noteFree = q;
      }
    }
    if (!a && !b && !c) {
      p->active = 0;
      p->free = 1;
    }
  }
}

void seqInit(void) {
  ulong i;
  long k;
  SND_NOTE *p, *Prev;

  for (i = 0; i < 8; i++) {
    seqInstance[i].active = 0;
    seqInstance[i].free = 1;
  }
  Prev = NULL;
  noteFree = seqNote;
  for (k = 0; k < 256; k++) {
    p = &seqNote[k];
    p->pPrev = Prev;
    if (Prev) {
      Prev->pNext = p;
    }
    Prev = p;
  }
  Prev->pNext = NULL;
  seq_next_id = 0;
}

inline void sndSeqStop(long a) {
  if (sndActive) {
    hwDisableIrq();
    seqStop(a);
    hwEnableIrq();
  }
}

inline void sndSeqPause(long a) {
  if (sndActive) {
    hwDisableIrq();
    seqPause(a);
    hwEnableIrq();
  }
}

inline ushort sndSeqGetLoopCnt(ulong Id) {
  if (sndActive) {
    if ((Id = Snd_player_find2(Id)) != -1 && !(Id & 0x80000000)) {
      return seqInstance[Id].loopCnt;
    }
  }
  return 0;
}

inline long sndSeqLoop(ulong Id, uchar On) {
  if (sndActive) {
    if ((Id = Snd_player_find2(Id)) != -1 && !(Id & 0x80000000)) {
      seqInstance[Id].loopDisable = !On;
      return 1;
    }
  }
  return 0;
}

inline ulong sndSeqGetValid(long Id) {
  if (sndActive) {
    return Snd_player_find2(Id) != -1;
  }
  return 0;
}

inline ulong sndSeqGetVolGroup(ulong Id) {
  if (sndActive) {
    if ((Id = Snd_player_find2(Id)) != -1) {
      return seqInstance[Id].defVGroup;
    }
  }
  return 0;
}

inline void sndSeqAssignVolGroup2Track(ulong Id, uchar Track, uchar vGroup) {
  if (sndActive) {
    if ((Id = Snd_player_find2(Id)) != -1) {
      seqInstance[Id].trackVolGroup[Track] = vGroup;
      synthSetMusicVolumeType(vGroup, 2);
    }
  }
}

inline void sndSeqCrossFade(SND_CROSSFADE *ci, ulong *new_seqId) {
  if (sndActive) {
    hwDisableIrq();
    seqCrossFade(ci, new_seqId, 0);
    hwEnableIrq();
  }
}

inline long sndSeqCrossFadeDone(ulong *new_seqId) {
  if (*new_seqId != -1) {
    return (*new_seqId & 0x80000000) == 0;
  }
  return 1;
}

inline void seqKillAllInstances(void) {
  ulong i;

  for (i = 0; i < 8; i++) {
    seqStop(seqInstance[i].publicId);
  }
}
