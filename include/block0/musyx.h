#ifndef BLOCK0_MUSYX_H
#define BLOCK0_MUSYX_H

#include "common/ultra.h"
#include <PR/sptask.h>

typedef struct VID_NODE {
  struct VID_NODE *pNext;
  struct VID_NODE *pPrev;
  ulong Id;
  ulong Internal;
} VID_NODE;

typedef struct {
  struct {
    uchar Ctrl;
    uchar Comb;
    short Scale;
  } F[4];
  uchar Num;
} SND_INPUT;

typedef struct {
  ulong Time;
  ulong Period;
  ushort Value;
} SND_LFO;

typedef struct {
  ulong addr;
  ulong curAddr;
  ulong callAddr;
  ulong callCurAddr;
  ulong child;
  ulong parent;
  VID_NODE *vidList;
  ulong trapEventAddr;
  ulong trapEventCurAddr;
  ulong cFlags;
  ulong age;
  ushort ageSpeed;
  uchar prio;
  uchar track;
  ulong volume;
  ulong orgVolume;
  ulong panning;
  ulong panDelta;
  ulong sweepOff[2];
  uchar sweepNum[2];
  uchar midi;
  uchar midiSet;
  uchar fxFlag;
  ushort orgNote;
  ushort curNote;
  uchar setupVol;
  uchar setupPan;
  uchar setupMidi;
  uchar setupMidiSet;
  uchar setupTrack;
  ulong sAddr;
  ulong sInfo;
  ulong id;
  ushort macroId;
  uchar unk_66[2];
  ushort loop;
  uchar pbLowerKeyRange;
  uchar pbUpperKeyRange;
  ulong vibCurTime;
  ulong vibPeriod;
  long vibCurOffset;
  uchar vibKeyRange;
  uchar vibCentRange;
  long sweepAdd[2];
  long envDelta;
  ulong envTarget;
  ulong portTime;
  ulong portDuration;
  ulong portCurPitch;
  uchar portType;
  uchar revVolScale;
  uchar revVolOffset;
  ulong wait;
  ulong waitTime;
  ulong macStartTime;
  ulong panTime;
  ulong panTarget;
  uchar sweepCnt[2];
  ulong envTime;
  ushort pbLast;
  ushort allocId;
  uchar unk_bc;
  uchar block;
  uchar vGroup;
  uchar setupVGroup;
  uchar curDetune;
  uchar lastNote;
  ushort curOutputVolume;
  SND_INPUT Input[9];
  SND_LFO Lfo[2];
  short Var[16];
} SND_VOICE_SLOT;

typedef struct {
  ulong info;
  ulong length;
  ulong loopOffset;
  ulong loopLength;
} SND_PARAM_SRC;

typedef struct {
  ushort id;
  ushort ref_cnt;
  ulong offset;
  ulong addr;
  SND_PARAM_SRC Src;
} SND_SAMPLE_ENT;

typedef struct {
  ulong info;
  ulong addr;
  ulong offset;
  ulong length;
  ulong loop;
  ulong loopLength;
  uchar compType;
} SND_PARAM;

typedef struct {
  ushort id;
  ushort macro;
  uchar maxVoices;
  uchar priority;
  uchar volume;
  uchar panning;
  uchar key;
  uchar vGroup;
  uchar unk_0a[2];
} SND_FX;

typedef struct {
  ulong Size;
  ulong Src;
  void *pDst;
} SND_DMA;

typedef struct {
  void (*Task)(OSTask *);
  void (*Yield)(void);
  void *FrameSet;
  void (*FrameClr)(void (*)(void));
  void *Dma;
  ulong (*Addr)(ulong);
  void *(*Alloc)(long, long);
  void (*Free)(void *);
} SND_HOOKS;

typedef struct {
  ulong frq;
  uchar stereo;
  uchar bits;
  char deviceName[256];
  char versionText[256];
} SND_PLAYBACKINFO;

typedef struct {
  ushort Delay;
  ushort Tap[8];
  uchar Gain[8];
  uchar Num;
  uchar Out;
  uchar Filter;
  short Coef[4];
} SND_RVB_CFG;

#endif
