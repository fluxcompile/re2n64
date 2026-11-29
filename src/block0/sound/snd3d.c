#include "common/common.h"
#include "common/ultra.h"

typedef struct SND_TIMER {
  struct SND_TIMER *pNext;
  struct SND_TIMER *pPrev;
  ushort flags_hi;
  ushort flags_lo;
  uchar unk_0c[0x28];
  ulong vid;
} SND_TIMER;

typedef struct SND_EVENT {
  struct SND_EVENT *pNext;
  float vol;
  void *em;
} SND_EVENT;

typedef struct {
  ulong id;
  ulong list;
  SND_EVENT *running;
} SND_EVENT_HEAD;

typedef struct {
  uchar unk_00[0x38];
  ulong group;
} SND_EVENT_OWNER;

typedef struct {
  float x;
  float y;
  float z;
} SND_FVEC;

typedef struct SND_EMITTER {
  struct SND_EMITTER *pNext;
  struct SND_EMITTER *pPrev;
  ulong flags;
  SND_FVEC Pos;
  SND_FVEC Dir;
  float maxDis;
  float maxVol;
  float minVol;
  float volPush;
  ulong vid;
  ulong group;
  ushort fxid;
  ushort VolLevelCnt;
  float fade;
} SND_EMITTER;

typedef struct SND_LISTENER {
  struct SND_LISTENER *pNext;
  struct SND_LISTENER *pPrev;
  ulong Flags;
  SND_FVEC Pos;
  SND_FVEC Dir;
  SND_FVEC Heading;
  SND_FVEC Right;
  SND_FVEC Up;
  float Mtx[4][3];
  float SurroundDisFront;
  float SurroundDisBack;
  float SoundSpeed;
  float Vol;
} SND_LISTENER;

typedef struct SND_QNODE {
  struct SND_QNODE *pNext;
  float vol;
  float xPan;
  float yPan;
  float zPan;
  float pitch;
  SND_EMITTER *pEm;
} SND_QNODE;

void StartContinousEmitters(void);

ulong synthFXStart(ushort a, uchar b, uchar c);
ulong fx_set_volume(ulong Id, uchar v);
void vec_cross(float *pOut, float *pA, float *pB);
ulong sndFXStart(ushort a, uchar b, uchar c);
ulong sndFXCheck(ulong Id);
void AddEmitter(SND_EMITTER *p, float Time, float b, float c, float d, float e);
ulong fx_set_ctrl14_84(ulong Id, ushort v);
void salInvertMatrix(float (*pOut)[3], float (*pIn)[3]);
void vec_transform(float *pM, float *pV, float *pOut);
float vec_normalize(float *pV);

void CalcEmitter(SND_EMITTER *p, float *pVol, float *a, float *b, float *c, float *d);
ulong fx_set_pan(ulong Id, uchar v);
ulong fx_set_ctrl_83(ulong Id, uchar v);

SND_EMITTER One_shot_emitter BSS = {0};
uchar D_80148524[0xC] BSS = {0};
SND_EVENT_HEAD startGroup[32] BSS = {0};
uchar startGroupNum BSS = {0};
uchar D_801486B1 BSS = {0};
ushort D_801486B2 BSS = {0};
uchar D_801486B4[0xC] BSS = {0};
SND_QNODE startListNum[32] BSS = {0};
uchar startListNumnum BSS = {0};
uchar D_80148A41 BSS = {0};
ushort D_80148A42 BSS = {0};
uchar D_80148A44[0xC] BSS = {0};
SND_EVENT runList[32] BSS = {0};
uchar runListNum BSS = {0};
uchar D_80148BD1 BSS = {0};
ushort D_80148BD2 BSS = {0};
SND_TIMER *s3dEmitterRoot BSS = {0};
ulong s3dListenerRoot BSS = {0};
uchar D_80148BDC[0x4] BSS = {0};

static inline ulong s3dAddEmitter(SND_EMITTER *pBuf, SND_FVEC *pPos, SND_FVEC *pDir, float MaxDis, float Comp,
                                  ulong Flags, ushort Id, ulong Group, uchar MaxVol, uchar MinVol) {
  SND_EMITTER *p;
  float vol;
  float a;
  float b;
  float c;
  float d;

  hwDisableIrq();
  p = pBuf;
  if (!p) {
    p = &One_shot_emitter;
  }
  p->flags = Flags;
  p->Pos = *pPos;
  p->Dir = *pDir;
  p->maxDis = MaxDis;
  p->fxid = Id;
  p->volPush = Comp;
  p->group = Group;
  p->maxVol = MaxVol / 127.0f;
  p->minVol = MinVol / 127.0f;
  if (!pBuf) {
    CalcEmitter(p, &vol, &a, &b, &c, &d);
    if (vol != 0.0f && (p->vid = sndFXStart(p->fxid, 0x7f, 0x40)) != -1) {
      AddEmitter(p, vol, b, c, d, a);
      hwEnableIrq();
      return p->vid;
    }
  } else {
    if ((p->pNext = (SND_EMITTER *)s3dEmitterRoot) != 0) {
      p->pNext->pPrev = p;
    }
    p->vid = -1;
    s3dEmitterRoot = (void *)p;
    p->pPrev = 0;
    p->VolLevelCnt = 0;
    p->flags |= 0x30000;
  }
  hwEnableIrq();
  return -1;
}

static inline uchar clip127(uchar v) {
  if (v > 0x7f) {
    return 0x7f;
  }
  return v;
}

static inline ushort clip3FFF(ulong v) {
  if (v > 0x3fff) {
    return 0x3fff;
  }
  return v;
}

void CalcEmitter(SND_EMITTER *em, float *vol, float *doppler, float *xPan, float *yPan, float *zPan) {
  SND_LISTENER *li;
  SND_FVEC d;
  SND_FVEC v;
  SND_FVEC p;
  float relspeed;
  float distance;
  float new_distance;
  float ft;
  float vd;
  SND_FVEC pan;
  ulong n;

  ft = 1.f / 60.f;
  *vol = 0.f;
  *doppler = 1.f;
  pan.x = pan.y = pan.z = 0.f;
  for (n = 0, li = (SND_LISTENER *)s3dListenerRoot; li != NULL; li = li->pNext, n++) {
    d.x = em->Pos.x - li->Pos.x;
    d.y = em->Pos.y - li->Pos.y;
    d.z = em->Pos.z - li->Pos.z;
    distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (em->maxDis >= distance) {
      vd = distance / em->maxDis;
      *vol += li->Vol * (em->minVol + (em->maxVol - em->minVol) *
                                          (1.f - ((1.f - em->volPush) * vd + em->volPush * vd * vd)));
      if (em->flags & 0x80000) {
        continue;
      }
      if ((em->flags & 0x8) || (li->Flags & 1)) {
        v.x = li->Dir.x - em->Dir.x;
        v.y = li->Dir.y - em->Dir.y;
        v.z = li->Dir.z - em->Dir.z;
        relspeed = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
        if (relspeed > 0.f) {
          d.x = (em->Pos.x + em->Dir.x * ft) - (li->Pos.x + li->Dir.x * ft);
          d.y = (em->Pos.y + em->Dir.y * ft) - (li->Pos.y + li->Dir.y * ft);
          d.z = (em->Pos.z + em->Dir.z * ft) - (li->Pos.z + li->Dir.z * ft);
          new_distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
          if (new_distance < distance) {
            *doppler = li->SoundSpeed / (li->SoundSpeed - relspeed);
          } else {
            *doppler = li->SoundSpeed / (li->SoundSpeed + relspeed);
          }
        }
      }
      if (distance != 0.f) {
        vec_transform((float *)li->Mtx, (float *)&em->Pos, (float *)&p);
        if (p.z >= 0.f) {
          pan.z += p.z < li->SurroundDisFront ? p.z / li->SurroundDisFront : 1.0;
        } else {
          pan.z += -li->SurroundDisBack < p.z ? p.z / li->SurroundDisBack : -1.0;
        }
        if (p.x != 0.0 || p.y != 0.0 || p.z != 0.f) {
          vec_normalize((float *)&p);
        }
        pan.x += p.x;
        pan.y += p.y;
      }
    }
  }
  if (n != 0) {
    *xPan = pan.x / n;
    *yPan = pan.y / n;
    *zPan = pan.z / n;
  }
}

void AddEmitter(SND_EMITTER *p, float Vol, float Pan, float Unused, float c, float d) {
  ulong Id;

  Id = p->vid;
  if (p->flags & 0x100000) {
    fx_set_volume(Id, clip127((p->fade * Vol) * 127.0f));
  } else {
    fx_set_volume(Id, clip127(Vol * 127.0f));
  }
  fx_set_pan(Id, clip127((1.0f + Pan) * 64.0f));
  fx_set_ctrl_83(Id, clip127((1.0f - c) * 64.0f));
  fx_set_ctrl14_84(Id, clip3FFF(d * 8192.0f));
}

void AddRunningEmitter(SND_EVENT_OWNER *p, float Time) {
  long i;
  SND_EVENT *q;
  SND_EVENT *pPrev;

  for (i = 0; i < startGroupNum; i++) {
    if (p->group == startGroup[i].id) {
      break;
    }
  }
  if (i == startGroupNum) {
    startGroup[i].list = 0;
    startGroup[i].running = NULL;
    startGroupNum = i + 1;
    startGroup[i].id = p->group;
  }
  pPrev = NULL;
  for (q = startGroup[i].running; q; q = q->pNext) {
    if (Time < q->vol) {
      break;
    }
    pPrev = q;
  }
  if (!pPrev) {
    startGroup[i].running = &runList[runListNum];
  } else {
    pPrev->pNext = &runList[runListNum];
  }
  runList[runListNum].pNext = q;
  runList[runListNum].em = p;
  runList[runListNum++].vol = Time;
}

uchar AddStartingEmitter(SND_EMITTER *p, float Time, float b, float c, float d, float e) {
  long i;
  SND_QNODE *q;

  for (i = 0; i < startGroupNum; i++) {
    if (p->group == startGroup[i].id) {
      break;
    }
  }
  if (i == startGroupNum) {
    if (startGroupNum == 32) {
      return 0;
    }
    startGroup[i].list = 0;
    startGroup[i].running = NULL;
    startGroupNum = i + 1;
    startGroup[i].id = p->group;
  }
  if (startListNumnum == 32) {
    return 0;
  }
  q = (SND_QNODE *)startGroup[i].list;
  if (q) {
    while (q->pNext) {
      if (q->vol < Time) {
        break;
      }
      q = q->pNext;
    }
    startListNum[startListNumnum].pNext = q->pNext;
    q->pNext = &startListNum[startListNumnum];
  } else {
    startListNum[startListNumnum].pNext = NULL;
    startGroup[i].list = (ulong)&startListNum[startListNumnum];
  }
  startListNum[startListNumnum].pEm = p;
  startListNum[startListNumnum].pitch = e;
  startListNum[startListNumnum].xPan = b;
  startListNum[startListNumnum].yPan = c;
  startListNum[startListNumnum].zPan = d;
  startListNum[startListNumnum++].vol = Time;
  return 1;
}

void StartContinousEmitters(void) {
  long i;
  SND_EVENT_HEAD *h;
  SND_QNODE *s;
  SND_EMITTER *em;
  float d;

  for (i = 0; i < startGroupNum; i++) {
    for (s = (SND_QNODE *)startGroup[i].list; s; s = s->pNext) {
      h = &startGroup[i];
      if (h->running) {
        d = s->vol - h->running->vol;
        if (d <= 0.08f) {
          continue;
        }
        if (d <= 0.15f) {
          if (++s->pEm->VolLevelCnt < 0x14) {
            continue;
          }
        } else {
          s->pEm->VolLevelCnt = 0;
        }
      }
      em = s->pEm;
      if ((em->vid = synthFXStart(em->fxid, 0x7f, 0x40)) == -1) {
        if (!(em->flags & 2)) {
          em->flags = (em->flags | 0x40000) & ~0x20000;
        }
        continue;
      }
      em->fade = 0;
      em->flags |= 0x100000;
      AddEmitter(em, s->vol, s->xPan, s->yPan, s->zPan, s->pitch);
      em->flags &= ~0x20000;
      if (h->running) {
        h->running = h->running->pNext;
      }
    }
  }
}

void s3dHandle(void) {
  SND_EMITTER *p;
  SND_EMITTER *pNext;
  float vol;
  float a;
  float b;
  float c;
  float d;

  p = (SND_EMITTER *)s3dEmitterRoot;
  startGroupNum = 0;
  startListNumnum = 0;
  runListNum = 0;
  for (; p; p = pNext) {
    pNext = p->pNext;
    if (p->flags & 0x40000) {
      if (p->pNext) {
        p->pNext->pPrev = p->pPrev;
      }
      if (p->pPrev) {
        p->pPrev->pNext = p->pNext;
      } else {
        s3dEmitterRoot = (void *)p->pNext;
      }
      p->flags = ((ushort *)&p->flags)[1];
      if (p->vid != -1) {
        synthSendKeyOff(p->vid);
      }
      continue;
    }
    if (p->flags & 0x20001) {
      CalcEmitter(p, &vol, &a, &b, &c, &d);
    }
    if (!(p->flags & 0x80000)) {
      if (p->flags & 0x20000) {
        if (vol == 0.0f && (p->flags & 4)) {
          p->flags = (p->flags | 0x80000) & ~0x20000;
        } else if (p->flags & 1) {
          if (AddStartingEmitter(p, vol, b, c, d, a)) {
            continue;
          }
        } else if ((p->vid = synthFXStart(p->fxid, 0x7f, 0x40)) == -1) {
          if (p->flags & 2) {
            continue;
          }
          p->flags = (p->flags | 0x40000) & ~0x20000;
        }
      } else if ((p->vid = sndFXCheck(p->vid)) == -1) {
        if (p->flags & 2) {
          p->flags |= 0x20000;
        } else {
          p->flags |= 0x40000;
        }
      }
      if (p->vid != -1) {
        if (p->flags & 1) {
          AddRunningEmitter((SND_EVENT_OWNER *)p, vol);
        }
        if (vol == 0.0f && (p->flags & 4)) {
          synthSendKeyOff(p->vid);
          p->vid = -1;
          if (p->flags & 2) {
            p->flags |= 0x80000;
          } else {
            p->flags |= 0x40000;
          }
        } else {
          AddEmitter(p, vol, b, c, d, a);
        }
      }
      if (p->flags & 0x100000) {
        p->fade += 0.3f;
        if (p->fade >= 1.0f) {
          p->flags &= ~0x100000;
        }
      }
    } else if (vol != 0.0f) {
      p->flags = (p->flags & ~0x80000) | 0x20000;
    }
  }
  StartContinousEmitters();
}

ulong sndAddListener(SND_LISTENER *p, SND_FVEC *pPos, SND_FVEC *pDir, SND_FVEC *pHeading, SND_FVEC *pUp, float a,
                       float b, float c, ulong Flags, uchar Vol) {
  float m[4][3];

  if (sndActive) {
    hwDisableIrq();
    if ((p->pNext = (SND_LISTENER *)s3dListenerRoot) != 0) {
      p->pNext->pPrev = p;
    }
    p->pPrev = 0;
    s3dListenerRoot = (ulong)p;
    p->Pos = *pPos;
    p->Dir = *pDir;
    p->Heading = *pHeading;
    p->Up.x = -pUp->x;
    p->Up.y = -pUp->y;
    p->Up.z = -pUp->z;
    p->SurroundDisFront = a;
    p->SurroundDisBack = b;
    p->SoundSpeed = c;
    vec_cross(&p->Right.x, &p->Up.x, &p->Heading.x);
    m[0][0] = p->Right.x;
    m[1][0] = p->Right.y;
    m[2][0] = p->Right.z;
    m[0][1] = p->Up.x;
    m[1][1] = p->Up.y;
    m[2][1] = p->Up.z;
    m[0][2] = p->Heading.x;
    m[1][2] = p->Heading.y;
    m[2][2] = p->Heading.z;
    m[3][0] = p->Pos.x;
    m[3][1] = p->Pos.y;
    m[3][2] = p->Pos.z;
    salInvertMatrix(p->Mtx, m);
    p->Flags = Flags;
    p->Vol = Vol / 127.0f;
    hwEnableIrq();
    return 1;
  }
  return 0;
}

ulong sndUpdateListener(SND_LISTENER *p, SND_FVEC *pPos, SND_FVEC *pDir, SND_FVEC *pHeading, SND_FVEC *pUp,
                          uchar Vol) {
  float m[4][3];
  ulong r;

  if (!sndActive) {
    r = 0;
  } else {
    hwDisableIrq();
    p->Pos = *pPos;
    p->Dir = *pDir;
    p->Heading = *pHeading;
    p->Up.x = -pUp->x;
    p->Up.y = -pUp->y;
    p->Up.z = -pUp->z;
    vec_cross(&p->Right.x, &p->Up.x, &p->Heading.x);
    m[0][0] = p->Right.x;
    m[1][0] = p->Right.y;
    m[2][0] = p->Right.z;
    m[0][1] = p->Up.x;
    m[1][1] = p->Up.y;
    m[2][1] = p->Up.z;
    m[0][2] = p->Heading.x;
    m[1][2] = p->Heading.y;
    m[2][2] = p->Heading.z;
    m[3][0] = p->Pos.x;
    m[3][1] = p->Pos.y;
    m[3][2] = p->Pos.z;
    salInvertMatrix(p->Mtx, m);
    p->Vol = Vol / 127.0f;
    hwEnableIrq();
    r = 1;
  }
  return r;
}

ulong sndRemoveListener(SND_EMITTER *p) {
  if (sndActive) {
    hwDisableIrq();
    if (p->pNext) {
      p->pNext->pPrev = p->pPrev;
    }
    if (p->pPrev) {
      p->pPrev->pNext = p->pNext;
    } else {
      *(SND_EMITTER **)&s3dListenerRoot = p->pNext;
    }
    hwEnableIrq();
    return 1;
  }
  return 0;
}

ulong sndCheckEmitter(SND_EMITTER *p) {
  if (sndActive) {
    return *(ushort *)&p->flags & 1;
  }
  return 0;
}

ulong sndEmitterVoiceID(SND_EMITTER *p) {
  ulong r;

  r = -1;
  if (sndActive) {
    hwDisableIrq();
    if (p->flags & 0x10000) {
      r = p->vid;
    }
    hwEnableIrq();
  }
  return r;
}

ulong sndAddEmitter(SND_EMITTER *pBuf, SND_FVEC *pPos, SND_FVEC *pDir, float MaxDis, float Comp, ulong Flags,
                    ushort Id, uchar MaxVol, uchar MinVol) {
  if (sndActive) {
    return s3dAddEmitter(pBuf, pPos, pDir, MaxDis, Comp, Flags, Id, Id | 0x80000000, MaxVol, MinVol);
  }
  return -1;
}

ulong sndAddEmitterEx(SND_EMITTER *pBuf, SND_FVEC *pPos, SND_FVEC *pDir, float MaxDis, float Comp, ulong Flags,
                      ushort Id, ushort Group, uchar MaxVol, uchar MinVol) {
  if (sndActive) {
    return s3dAddEmitter(pBuf, pPos, pDir, MaxDis, Comp, Flags, Id, Group, MaxVol, MinVol);
  }
  return -1;
}

ulong sndRemoveEmitter(SND_TIMER *p) {
  if (sndActive) {
    hwDisableIrq();
    if (p->pNext) {
      p->pNext->pPrev = p->pPrev;
    }
    if (p->pPrev) {
      p->pPrev->pNext = p->pNext;
    } else {
      s3dEmitterRoot = p->pNext;
    }
    *(ulong *)&p->flags_hi = p->flags_lo;
    if (p->vid != -1) {
      synthSendKeyOff(p->vid);
    }
    hwEnableIrq();
    return 1;
  }
  return 0;
}

ulong sndUpdateEmitter(SND_EMITTER *p, SND_FVEC *pPos, SND_FVEC *pDir, uchar Vol) {
  float v;

  if (sndActive) {
    hwDisableIrq();
    v = Vol / 127.0f;
    p->Pos = *pPos;
    p->Dir = *pDir;
    p->maxVol = v;
    if (v < p->minVol) {
      p->minVol = v;
    }
    hwEnableIrq();
    return 1;
  }
  return 0;
}

void s3dKillAllEmitter(void) {
  SND_TIMER *p;
  SND_TIMER *pNext;

  p = s3dEmitterRoot;
  while (p) {
    pNext = p->pNext;
    if (sndActive) {
      hwDisableIrq();
      if (p->pNext) {
        p->pNext->pPrev = p->pPrev;
      }
      if (p->pPrev) {
        p->pPrev->pNext = p->pNext;
      } else {
        s3dEmitterRoot = p->pNext;
      }
      *(ulong *)&p->flags_hi = p->flags_lo;
      if (p->vid != -1) {
        synthSendKeyOff(p->vid);
      }
      hwEnableIrq();
    }
    p = pNext;
  }
}

void s3dInit(void) {
  s3dEmitterRoot = 0;
  s3dListenerRoot = 0;
}

void s3dExit(void) {
}
