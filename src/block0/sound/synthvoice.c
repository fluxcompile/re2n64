#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

typedef struct {
  uchar prev;
  uchar next;
  ushort user;
} SND_LINK;

typedef struct {
  ushort next;
  ushort prev;
} SND_LINK16;

extern SND_VOICE_SLOT synthVoice[];
extern uchar synthMaxMusic;
extern uchar synthMaxSFX;
uchar hwIsActive(long n);
void hwBreak(long n);
void voiceFree(SND_VOICE_SLOT *p);
void vidRemoveVoiceReferences(SND_VOICE_SLOT *p);
void voiceRemovePriority(SND_VOICE_SLOT *p);
void voiceSetPriority(SND_VOICE_SLOT *p, uchar n);
void voice_key_off(long n);
ulong voiceAllocate(uchar Prio, uchar Max, ushort AllocId, uchar Fx);
void key_slot_free(SND_VOICE_SLOT *p);

/* the deferred inline functions, written at the end in this order */
void voiceUnblock(ulong n);

ulong vidCurrentId BSS = {0};
uchar D_80158224[0xC] BSS = {0};
VID_NODE vidListTab[32] BSS = {0};
VID_NODE *vidRoot BSS = {0};
VID_NODE *vidFree BSS = {0};
SND_LINK16 voicePrioSortRootList[256] BSS = {0};
uchar voiceMusicRunning BSS = {0};
uchar voiceListInsert BSS = {0};
ushort voicePrioSortRootListRoot BSS = {0};
uchar voiceFxRunning BSS = {0};
uchar D_8015883D BSS = {0};
ushort D_8015883E BSS = {0};
SND_LINK voicePrioSortVoices[32] BSS = {0};
SND_LINK voiceList[32] BSS = {0};
uchar voicePrioSortVoicesRoot[256] BSS = {0};
uchar voiceListRoot BSS = {0};
uchar D_80158A41 BSS = {0};
ushort D_80158A42 BSS = {0};
uchar D_80158A44[0xC] BSS = {0};

static inline ulong vid_next(void) {
  ulong v;

  do {
    v = vidCurrentId++;
  } while (v == -1);
  return v;
}

static inline void voiceInitFreeList(void) {
  ulong i;

  for (i = 0; i < synthVoiceNum; i++) {
    voiceList[i].prev = i - 1;
    voiceList[i].next = i + 1;
    voiceList[i].user = 1;
  }
  voiceList[0].prev = 0xff;
  voiceList[synthVoiceNum - 1].next = 0xff;
  voiceListRoot = 0;
  voiceListInsert = synthVoiceNum - 1;
}

static inline void voiceInitPrioSort(void) {
  ulong i;

  for (i = 0; i < synthVoiceNum; i++) {
    voicePrioSortVoices[i].user = 0;
  }
  for (i = 0; i < 256; i++) {
    voicePrioSortVoicesRoot[i] = 0xff;
  }
  voicePrioSortRootListRoot = 0xffff;
}

static inline VID_NODE *get_vidlist(ulong vid) {
  VID_NODE *vl = vidRoot;

  while (vl != NULL) {
    if (vl->Id == vid) {
      return vl;
    }
    if (vl->Id > vid) {
      break;
    }
    vl = vl->pNext;
  }
  return NULL;
}

static inline void voiceKill(ulong vi) {
  SND_VOICE_SLOT *sv = &synthVoice[vi];

  if (sv->addr != 0) {
    vidRemoveVoiceReferences(sv);
    sv->cFlags &= ~3;
    sv->age = 0;
    voiceFree(sv);
  }
  voice_key_off(vi);
}

void vidRemoveVoiceReferences(SND_VOICE_SLOT *p) {
  ulong Prev;

  key_slot_free(p);
  if (p->id == -1) {
    return;
  }
  Prev = p->parent;
  if (Prev != -1) {
    synthVoice[Prev & 0xff].child = p->child;
    if (p->child != -1) {
      synthVoice[p->child & 0xff].parent = p->parent;
    }
  } else if (p->child != Prev) {
    p->vidList->Internal = p->child;
    synthVoice[(uchar)p->child].parent = Prev;
    synthVoice[(uchar)p->child].vidList = p->vidList;
  } else {
    if (p->vidList->pPrev) {
      p->vidList->pPrev->pNext = p->vidList->pNext;
    } else {
      vidRoot = p->vidList->pNext;
    }
    if (p->vidList->pNext) {
      p->vidList->pNext->pPrev = p->vidList->pPrev;
    }
    p->vidList->pNext = vidFree;
    if (vidFree) {
      vidFree->pPrev = p->vidList;
    }
    p->vidList->pPrev = NULL;
    vidFree = p->vidList;
  }
}

ulong vidMakeNew(SND_VOICE_SLOT *p) {
  ulong Id;
  VID_NODE *pNode;
  VID_NODE *pLast;
  VID_NODE *pNew;

  Id = vid_next();
  pLast = 0;
  for (pNode = vidRoot; pNode; pNode = pNode->pNext) {
    if (Id < pNode->Id) {
      break;
    }
    if (pNode->Id == Id) {
      Id = vid_next();
    }
    pLast = pNode;
  }
  if ((pNew = vidFree) == 0) {
    return -1;
  }
  vidFree = pNew->pNext;
  if (vidFree) {
    vidFree->pPrev = 0;
  }
  if (!pLast) {
    vidRoot = pNew;
  } else {
    pLast->pNext = pNew;
  }
  pNew->pPrev = pLast;
  pNew->pNext = pNode;
  if (pNode) {
    pNode->pPrev = pNew;
  }
  pNew->Id = Id;
  pNew->Internal = p->id;
  p->vidList = pNew;
  return Id;
}

void voiceRemovePriority(SND_VOICE_SLOT *p) {
  SND_LINK *q;
  SND_LINK16 *r;

  q = &voicePrioSortVoices[(uchar)p->id];
  if (q->user == 1) {
    if (q->prev != 0xff) {
      voicePrioSortVoices[q->prev].next = q->next;
    } else {
      voicePrioSortVoicesRoot[p->prio] = q->next;
    }
    if (q->next != 0xff) {
      voicePrioSortVoices[q->next].prev = q->prev;
    } else if (q->prev == 0xff) {
      r = &voicePrioSortRootList[p->prio];
      if (r->prev != 0xffff) {
        voicePrioSortRootList[r->prev].next = r->next;
      } else {
        voicePrioSortRootListRoot = r->next;
      }
      if (r->next != 0xffff) {
        voicePrioSortRootList[r->next].prev = r->prev;
      }
    }
    q->user = 0;
  }
}

void voiceSetPriority(SND_VOICE_SLOT *p, uchar n) {
  ushort li;
  SND_LINK *e;
  ushort i;
  ulong v;

  v = p->id & 0xff;
  e = &voicePrioSortVoices[v];
  if (e->user == 1) {
    if (p->prio == n) {
      return;
    }
    voiceRemovePriority(p);
  }
  e->user = 1;
  e->prev = 0xff;
  if ((e->next = voicePrioSortVoicesRoot[n]) != 0xff) {
    voicePrioSortVoices[voicePrioSortVoicesRoot[n]].prev = v;
  } else if (voicePrioSortRootListRoot != 0xffff) {
    if (n >= voicePrioSortRootListRoot) {
      for (i = voicePrioSortRootListRoot; i != 0xffff; i = voicePrioSortRootList[i].next) {
        if ((ushort)i > n) {
          break;
        }
        li = i;
      }
      voicePrioSortRootList[li].next = (ushort)n;
      voicePrioSortRootList[n].prev = li;
      voicePrioSortRootList[n].next = i;
      if (i != 0xffff) {
        voicePrioSortRootList[i].prev = n;
      }
    } else {
      voicePrioSortRootList[n].next = voicePrioSortRootListRoot;
      voicePrioSortRootList[n].prev = 0xffff;
      voicePrioSortRootList[voicePrioSortRootListRoot].prev = n;
      voicePrioSortRootListRoot = n;
    }
  } else {
    voicePrioSortRootList[n].next = 0xffff;
    voicePrioSortRootList[n].prev = 0xffff;
    voicePrioSortRootListRoot = n;
  }
  voicePrioSortVoicesRoot[n] = v;
  p->prio = n;
}

ulong voiceAllocate(uchar Prio, uchar Max, ushort AllocId, uchar Fx) {
  long i;
  long Num;
  long Voice;
  ushort p;
  uchar Type;
  SND_LINK *e;

  if (!Voice_check_busy) {
    if (Fx) {
      Type = voiceFxRunning >= synthMaxSFX && synthVoiceNum > synthMaxSFX;
      if (synthMaxSFX <= Max) {
        goto skip;
      }
      goto alloc;
    } else {
      Type = voiceMusicRunning >= synthMaxMusic && synthVoiceNum > synthMaxMusic;
      if (synthMaxMusic <= Max) {
        goto skip;
      }
    alloc:
      Num = 0;
      Voice = -1;
      p = voicePrioSortRootListRoot;
      while (p != 0xffff && Prio >= p && Voice == -1) {
        for (i = voicePrioSortVoicesRoot[p]; i != 0xff; i = voicePrioSortVoices[i].next) {
          if (synthVoice[i].block) {
            continue;
          }
          if (synthVoice[i].allocId != AllocId) {
            continue;
          }
          ++Num;
          if (!Type || synthVoice[i].fxFlag == Fx) {
            if (synthVoice[i].cFlags & 2) {
              continue;
            }
            if (Voice != -1) {
              if (synthVoice[i].age < synthVoice[Voice].age) {
                Voice = i;
              }
            } else {
              Voice = i;
            }
          }
        }
        p = voicePrioSortRootList[p].next;
      }
    }
    if (Num < Max) {
      while (p != 0xffff && Num < Max) {
        i = voicePrioSortVoicesRoot[p];
        while (i != 0xff) {
          if (!synthVoice[i].block) {
            if (synthVoice[i].allocId == AllocId) {
              Num++;
            }
          }
          i = voicePrioSortVoices[i].next;
        }
        p = voicePrioSortRootList[p].next;
      }
      if (Num < Max) {
      skip:
        Voice = -1;
        if (voiceListRoot != 0xff && Type == 0) {
          Voice = voiceListRoot;
          goto update;
        }
        if (Prio < voicePrioSortRootListRoot) {
          return -1;
        }
        p = voicePrioSortRootListRoot;
        while (p != 0xffff && Prio >= p && Voice == -1) {
          for (i = voicePrioSortVoicesRoot[p]; i != 0xff; i = voicePrioSortVoices[i].next) {
            if (synthVoice[i].block != 0) {
              continue;
            }
            if (!Type || synthVoice[i].fxFlag == Fx) {
              if (synthVoice[i].cFlags & 2) {
                continue;
              }
              if (Voice != -1) {
                if (synthVoice[Voice].age > synthVoice[i].age) {
                  Voice = i;
                }
              } else {
                Voice = i;
              }
            }
          }
          p = voicePrioSortRootList[p].next;
        }
        if (Voice == -1) {
          return -1;
        }
      update:
        if (synthVoice[Voice].prio > Prio) {
          goto fail;
        }
      }
    }
    if (Voice == -1) {
      goto fail;
    }
    if (voiceList[Voice].user == 1) {
      e = &voiceList[Voice];
      i = e->prev;
      if (i != 0xff) {
        voiceList[i].next = e->next;
      } else {
        voiceListRoot = e->next;
      }
      i = e->next;
      if (i != 0xff) {
        voiceList[i].prev = e->prev;
      }
      if (Voice == voiceListInsert) {
        voiceListInsert = e->prev;
      }
      e->user = 0;
    } else if (synthVoice[Voice].fxFlag) {
      voiceFxRunning--;
    } else {
      voiceMusicRunning--;
    }
    if (Fx) {
      ++voiceFxRunning;
    } else {
      ++voiceMusicRunning;
    }
    return Voice;
  }
fail:
  return -1;
}

void voiceFree(SND_VOICE_SLOT *p) {
  ulong Id;
  SND_LINK *q;

  voiceRemovePriority(p);
  Id = (uchar)p->id;
  p->addr = 0;
  p->prio = 0;
  q = &voiceList[Id];
  if (q->user == 0) {
    q->user = 1;
    if (voiceListRoot != 0xff) {
      q->next = 0xff;
      q->prev = voiceListInsert;
      voiceList[voiceListInsert].next = Id;
    } else {
      q->next = 0xff;
      q->prev = 0xff;
      voiceListRoot = Id;
    }
    voiceListInsert = Id;
    if (p->fxFlag) {
      voiceFxRunning--;
    } else {
      voiceMusicRunning--;
    }
  }
  p->id = -1;
}

void voice_lists_init(void) {
  voiceInitFreeList();
  voiceInitPrioSort();
  voiceFxRunning = 0;
  voiceMusicRunning = 0;
}

long voiceBlock(uchar n) {
  long i;
  SND_VOICE_SLOT *p;
  SND_VOICE_SLOT *pTbl;

  i = voiceAllocate(n, 0xff, 0xffff, 1);
  if (i != -1) {
    pTbl = synthVoice;
    p = &pTbl[i];
    p->block = 1;
    p->fxFlag = 1;
    vidRemoveVoiceReferences(p);
    p->id = i | 0xffffff00;
    if (hwIsActive(i)) {
      hwBreak(i);
    }
    p->addr = 0;
    voiceSetPriority(p, n);
  }
  return i;
}

inline ulong vidGetInternalId(ulong vid) {
  VID_NODE *vl;

  if (vid != -1) {
    if ((vl = get_vidlist(vid)) != NULL) {
      return vl->Internal;
    }
  }
  return -1;
}

long fx_stop(ulong Id) {
  long ret = -1;
  ulong next;
  ulong i;

  if (sndActive) {
    for (Id = vidGetInternalId(Id); Id != -1; Id = next) {
      i = Id & 0xff;
      next = synthVoice[i].child;
      if (synthVoice[i].id == Id) {
        voiceKill(i);
        ret = 0;
      }
    }
  }
  return ret;
}

void synthKillAllVoices(uchar f) {
  long i;
  SND_VOICE_SLOT *p;

  for (i = 0; i < synthVoiceNum; i++) {
    p = &synthVoice[i];
    if (p->addr) {
      if (f && p->fxFlag) {
        continue;
      }
      vidRemoveVoiceReferences(p);
      p->age = 0;
      p->cFlags &= ~3;
      voiceFree(p);
      p->addr = 0;
      p->cFlags &= ~3;
    }
    voice_key_off(i);
  }
}

void vidInit(void) {
  VID_NODE *pPrev;
  VID_NODE *p;
  long i;

  pPrev = NULL;
  vidCurrentId = 0;
  vidRoot = NULL;
  vidFree = vidListTab;
  for (i = 0; i < 32; i++) {
    p = &vidListTab[i];
    p->pPrev = pPrev;
    if (pPrev) {
      pPrev->pNext = p;
    }
    pPrev = p;
  }
  pPrev->pNext = NULL;
}

inline void voiceUnblock(ulong n) {
  if (n != -1) {
    if (hwIsActive(n)) {
      hwBreak(n);
    }
    synthVoice[n].id = n;
    voiceFree(&synthVoice[n]);
    synthVoice[n].block = 0;
  }
}
