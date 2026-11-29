#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

typedef struct {
  uchar State;
  uchar (*pUpdate)(short *a, ulong n, short *b, ulong m, ulong User);
  ulong pBuffer;
  ulong Size;
  ulong Last;
  ulong User;
} SND_STREAM_SLOT;

typedef struct {
  ulong nextOff;
  ushort id;
  ushort type;
  ulong macroOff;
  ulong sampleOff;
  ulong curveOff;
  ulong keymapOff;
  ulong layerOff;
  union {
    struct {
      ulong tableOff;
    } fx;
    struct {
      ulong normpageOff;
      ulong drumpageOff;
      ulong midiSetupOff;
    } song;
  } data;
} SND_GROUP_HDR;

typedef struct {
  long nextOff;
  ushort id;
  ushort reserved;
  ushort unk_08;
  ushort num;
} SND_CHUNK;

long seqStartPlay(uchar *a, uchar *b, uchar *c, ulong d, ulong e);
ulong dataRemoveMacro(ushort Id);
ulong dataRemoveSDir(ushort Id);
ulong dataRemoveLayer(ushort Id);
ulong dataRemoveFX(ushort Id);
ulong dataRemoveCurve(ushort Id);
ulong dataRemoveKeymap(ushort Id);

void stream_wrap_fill(ulong a, ulong b);
void voice_set_mix(long n, long a, long b, long c, long d);
void hwInitSamplePlayback(long n, SND_PARAM *p, uchar Reset);
void voice_set_vol(long n, ushort Vol);
void voice_init_play(long n);
long voiceBlock(uchar n);
void voiceUnblock(ulong n);
ulong hwTransAddr(ulong Addr);
uchar dataInsertSDir(void *pTbl, ulong a);
ulong dataAddSampleReference(ushort Id, SND_SAMPLE_ENT *e);
ulong dataInsertFX(ushort Id, SND_FX *pTbl, ushort n);
ulong dataInsertCurve(ushort Id, void *p);
ulong dataInsertKeymap(ushort Id, void *p);
ulong dataInsertLayer(ushort Id, void *p, ushort n);
ulong dataInsertMacro(ushort Id, void *p);
ulong voice_play_pos(long n);
void stream_flush(short *p, ulong n);

/* the deferred inline functions, written at the end in this order */
void InsertCurves(ushort *q, ulong *Offs);
void InsertKeymaps(ushort *q, ulong *Offs);
void InsertLayers(ushort *q, ulong *Offs);
void InsertSamples(ushort *q, ulong Addr, void *pTbl);
void InsertFXTab(ushort Id, ushort *p);
void RemoveFXTab(ushort Id);
void stream_refill(void);
long sndStreamAlloc(uchar Prio, void *pBuf, ulong Size, ulong Frq, uchar Vol, uchar Pan, uchar SPan, uchar Aux,
                    void *Func, ulong User);
ulong sndStreamAllocLength(ulong n);
void sndStreamFree(ulong n);
void sndStreamMixParameter(ulong Id, uchar a, uchar b, uchar c, uchar d);
void streamInit(void);
void stream_slots_update(void);

short gsSp BSS = {0};
ushort D_80147FD2 BSS = {0};
uchar D_80147FD4[0xC] BSS = {0};
SND_GROUP_HDR *gs[128] BSS = {0};
SND_STREAM_SLOT streamInfo[32] BSS = {0};

static inline SND_CHUNK *chunk_find(SND_CHUNK *e, ushort Id) {
  while (e->nextOff != -1) {
    if (e->id == Id) {
      return e;
    }
    e = (SND_CHUNK *)((uchar *)e + e->nextOff);
  }
  return NULL;
}

static inline void InsertMacros(ushort *q, ulong *Offs) {
  SND_CHUNK *e;

  for (; *q != 0xffff; q++) {
    if ((e = chunk_find((SND_CHUNK *)((uchar *)Offs + Offs[0]), *q))) {
      dataInsertMacro(*q, (uchar *)e + 8);
    }
  }
}

static inline void RemoveMacros(ushort *q) {
  for (; *q != 0xffff; q++) {
    dataRemoveMacro(*q);
  }
}

static inline void RemoveSamples(ushort *s) {
  ushort *q;

  for (q = s; *q != 0xffff; q++) {
  }
  for (q--; q >= s; q--) {
    dataRemoveSDir(*q);
  }
}

static inline void RemoveCurves(ushort *q) {
  for (; *q != 0xffff; q++) {
    dataRemoveCurve(*q);
  }
}

static inline void RemoveKeymaps(ushort *q) {
  for (; *q != 0xffff; q++) {
    dataRemoveKeymap(*q);
  }
}

static inline void RemoveLayers(ushort *q) {
  for (; *q != 0xffff; q++) {
    dataRemoveLayer(*q);
  }
}

inline void InsertCurves(ushort *q, ulong *Offs) {
  SND_CHUNK *e;

  for (; *q != 0xffff; q++) {
    if ((e = chunk_find((SND_CHUNK *)((uchar *)Offs + Offs[1]), *q))) {
      dataInsertCurve(*q, (uchar *)e + 8);
    }
  }
}

inline void InsertKeymaps(ushort *q, ulong *Offs) {
  SND_CHUNK *e;

  for (; *q != 0xffff; q++) {
    if ((e = chunk_find((SND_CHUNK *)((uchar *)Offs + Offs[2]), *q))) {
      dataInsertKeymap(*q, (uchar *)e + 8);
    }
  }
}

inline void InsertLayers(ushort *q, ulong *Offs) {
  SND_CHUNK *e;

  for (; *q != 0xffff; q++) {
    if ((e = chunk_find((SND_CHUNK *)((uchar *)Offs + Offs[3]), *q))) {
      dataInsertLayer(*q, (uchar *)e + 0xc, e->num);
    }
  }
}

inline void InsertSamples(ushort *q, ulong Addr, void *pTbl) {
  if (dataInsertSDir(pTbl, hwTransAddr(Addr))) {
    while (*q != 0xffff) {
      dataAddSampleReference(*q++, (SND_SAMPLE_ENT *)pTbl);
    }
  }
}

inline void InsertFXTab(ushort Id, ushort *p) {
  dataInsertFX(Id, (SND_FX *)(p + 2), *p);
}

ulong sndPushGroup(void *Prj, ushort Gid, ulong Samples, void *Sdir, ulong *Pool) {
  SND_GROUP_HDR *g;

  if (sndActive && gsSp < 128) {
    g = Prj;
    while (g->nextOff != -1) {
      if (g->id == Gid) {
        gs[gsSp] = g;
        InsertMacros((ushort *)((uchar *)g + (g->macroOff + 8)), Pool);
        InsertSamples((ushort *)((uchar *)g + (g->sampleOff + 8)), Samples, Sdir);
        InsertCurves((ushort *)((uchar *)g + (g->curveOff + 8)), Pool);
        InsertKeymaps((ushort *)((uchar *)g + (g->keymapOff + 8)), Pool);
        InsertLayers((ushort *)((uchar *)g + (g->layerOff + 8)), Pool);
        if (g->type == 1) {
          InsertFXTab(Gid, (ushort *)((uchar *)g + (g->data.fx.tableOff + 8)));
        }
        gsSp++;
        return 1;
      }
      g = (SND_GROUP_HDR *)((uchar *)g + g->nextOff);
    }
  }
  return 0;
}

ulong sndPopGroup(void) {
  SND_GROUP_HDR *g;

  if (sndActive && gsSp) {
    g = gs[--gsSp];
    RemoveMacros((ushort *)((uchar *)g + (g->macroOff + 8)));
    RemoveSamples((ushort *)((uchar *)g + (g->sampleOff + 8)));
    RemoveCurves((ushort *)((uchar *)g + (g->curveOff + 8)));
    RemoveKeymaps((ushort *)((uchar *)g + (g->keymapOff + 8)));
    RemoveLayers((ushort *)((uchar *)g + (g->layerOff + 8)));
    if (g->type == 1) {
      dataRemoveFX(g->id);
    }
    return 1;
  }
  return 0;
}

ulong func_800A8BC0(void) {
  return 0;
}

long sndSeqPlay(ushort Id, ushort Sub, ulong a, ulong b) {
  long i;
  SND_GROUP_HDR *p;
  uchar *pEnt;
  uchar *pB;
  uchar *pA;
  long r;

  if (sndActive) {
    for (i = 0; i < gsSp; i++) {
      p = gs[i];
      if (p->id == Id) {
        if (p->type) {
          break;
        }
        pEnt = (uchar *)p + (p->data.song.midiSetupOff + 8);
        pA = (uchar *)p + (p->data.song.normpageOff + 8);
        pB = (uchar *)p + (p->data.song.drumpageOff + 8);
        while (*(ushort *)pEnt != 0xffff) {
          if (*(ushort *)pEnt == Sub) {
            hwDisableIrq();
            r = seqStartPlay(pA, pB, pEnt, a, b);
            hwEnableIrq();
            return r;
          }
          pEnt += 0x84;
        }
        return -1;
      }
    }
  }
  return -1;
}

void dataInitStack(void) {
  gsSp = 0;
}

long seqPlaySong(ushort GroupId, ushort Id, ulong c, ulong d, uchar Locked) {
  long i;
  SND_GROUP_HDR *p;
  uchar *q;
  uchar *a;
  uchar *b;
  long r;

  if (sndActive) {
    for (i = 0; i < gsSp; i++) {
      p = gs[i];
      if (p->id == GroupId) {
        if (p->type != 0) {
          return -1;
        }
        q = (uchar *)p + (p->data.song.midiSetupOff + 8);
        a = (uchar *)p + (p->data.song.normpageOff + 8);
        b = (uchar *)p + (p->data.song.drumpageOff + 8);
        for (; *(ushort *)q != 0xffff; q += 0x84) {
          if (*(ushort *)q == Id) {
            if (Locked) {
              r = seqStartPlay(a, b, q, c, d);
            } else {
              hwDisableIrq();
              r = seqStartPlay(a, b, q, c, d);
              hwEnableIrq();
            }
            return r;
          }
        }
        return -1;
      }
    }
  }
  return -1;
}

inline void RemoveFXTab(ushort Id) {
  dataRemoveFX(Id);
}

inline void stream_refill(void) {
  long i;
  SND_STREAM_SLOT *s;
  ulong Pos;

  for (i = 0; i < synthVoiceNum; i++) {
    s = &streamInfo[i];
    if (s->State == 1) {
      Pos = voice_play_pos(i);
      if (s->Last != Pos) {
        if (s->Last < Pos) {
          if (s->pUpdate((short *)s->pBuffer + s->Last, Pos - s->Last, NULL, 0, s->User)) {
            stream_flush((short *)s->pBuffer + s->Last, Pos - s->Last);
          }
        } else if (s->pUpdate((short *)s->pBuffer + s->Last, s->Size - s->Last, (short *)s->pBuffer, Pos,
                             s->User)) {
          stream_flush((short *)s->pBuffer + s->Last, s->Size - s->Last);
          stream_flush((short *)s->pBuffer, Pos);
        }
      }
      s->Last = Pos;
    }
  }
}

inline long sndStreamAlloc(uchar Prio, void *pBuf, ulong Size, ulong Frq, uchar Vol, uchar Pan, uchar SPan, uchar Aux,
                    void *Func, ulong User) {
  long n;
  SND_PARAM s;

  if (sndActive) {
    hwDisableIrq();
    if ((n = voiceBlock(Prio)) != -1) {
      streamInfo[n].pBuffer = (ulong)pBuf;
      streamInfo[n].Size = Size;
      streamInfo[n].pUpdate = Func;
      streamInfo[n].Last = 0;
      streamInfo[n].State = 1;
      streamInfo[n].User = User;
      s.info = Frq | 0x400000;
      s.addr = (ulong)pBuf;
      s.offset = 0;
      s.length = Size;
      s.loop = 0;
      s.loopLength = Size;
      s.compType = 0;
      hwInitSamplePlayback(n, &s, 1);
      voice_set_vol(n, (float)Frq / synthMixFrq * 4096.0f);
      voice_set_mix(n, Vol << 16, Pan << 16, SPan << 16, Aux << 16);
      voice_init_play(n);
    }
    hwEnableIrq();
    return n;
  }
  return -1;
}

inline ulong sndStreamAllocLength(ulong n) {
  return (n + 4) * 2;
}

inline void sndStreamFree(ulong n) {
  if (sndActive) {
    hwDisableIrq();
    if (streamInfo[n].State == 1) {
      streamInfo[n].State = 0;
      voiceUnblock(n);
    }
    hwEnableIrq();
  }
}

inline void sndStreamMixParameter(ulong Id, uchar a, uchar b, uchar c, uchar d) {
  if (sndActive && Id != -1) {
    hwDisableIrq();
    voice_set_mix(Id, a << 16, b << 16, c << 16, d << 16);
    hwEnableIrq();
  }
}

inline void streamInit(void) {
  long i;

  for (i = 0; i < synthVoiceNum; i++) {
    streamInfo[i].State = 0;
  }
}

inline void stream_slots_update(void) {
  long i;

  for (i = 0; i < synthVoiceNum; i++) {
    if (streamInfo[i].State == 1) {
      stream_wrap_fill(streamInfo[i].pBuffer, streamInfo[i].Size);
    }
  }
}
