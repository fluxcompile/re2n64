#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

typedef struct {
  void *data;
  ushort id;
  ushort refCount;
} SND_KEY;

typedef struct {
  ulong data;
  ushort id;
  ushort refCount;
} SND_REF;

typedef struct {
  ulong data;
  ushort id;
  ushort num;
  ushort refCount;
  ushort reserved;
} SND_KEY12;

typedef struct {
  ushort num;
  ushort subTabIndex;
} SND_RANGE;

typedef struct {
  ushort gid;
  ushort fxNum;
  uchar *fxTab;
} SND_TABLE;

typedef struct {
  ushort id;
  ulong unk_04;
  ulong unk_08;
} SND_KEY12B;

typedef struct {
  uchar *data;
  ulong base;
  ushort numSmp;
  uchar res[2];
} SND_SAMPLE_TBL;

void hwInitSampleMem(void);
long maccmp(SND_KEY *a, SND_KEY *b);
long smpcmp(SND_SAMPLE_ENT *a, SND_SAMPLE_ENT *b);
long curvecmp(SND_KEY *a, SND_KEY *b);
long layercmp(SND_KEY12 *a, SND_KEY12 *b);
long fxcmp(SND_KEY12B *a, SND_KEY12B *b);
void hwRemoveSample(SND_PARAM_SRC *p, ulong a);
void hwSaveSample(void *pp, ulong *pAddr);
void *sndBSearch(void *pKey, void *pBase, ulong n, long Size, long (*Cmp)());

ulong macBase BSS = {0};
ulong macMain BSS = {0};
SND_KEY macKey BSS = {0};
ulong *macResult BSS = {0};
uchar D_8014E0F4[0xC] BSS = {0};
SND_SAMPLE_ENT smpKey BSS = {0};
SND_SAMPLE_ENT *smpResult BSS = {0};
SND_PARAM_SRC *smpHeader BSS = {0};
uchar D_8014E124[0x4] BSS = {0};
SND_KEY curveKey BSS = {0};
ulong *curveResult BSS = {0};
uchar D_8014E134[0x4] BSS = {0};
SND_KEY keymapKey BSS = {0};
ulong *keymapResult BSS = {0};
uchar D_8014E144[0xC] BSS = {0};
SND_KEY12 layerKey BSS = {0};
SND_KEY12 *layerResult BSS = {0};
SND_KEY12B fxKey BSS = {0};
long dataSmpSDirNum BSS = {0};
SND_SAMPLE_TBL dataSmpSDirs[8] BSS = {0};
long dataCurveNum BSS = {0};
uchar D_8014E1D4[0xC] BSS = {0};
SND_REF dataCurveTab[2048] BSS = {0};
long dataKeymapNum BSS = {0};
uchar D_801521E4[0xC] BSS = {0};
SND_REF dataKeymapTab[256] BSS = {0};
ulong dataLayerNum BSS = {0};
uchar D_801529F4[0xC] BSS = {0};
SND_KEY12 dataLayerTab[256] BSS = {0};
long dataMacTotal BSS = {0};
uchar D_80153604[0xC] BSS = {0};
SND_RANGE dataMacMainTab[512] BSS = {0};
SND_REF dataMacSubTabmem[2048] BSS = {0};
long dataFXGroupNum BSS = {0};
uchar D_80157E14[0xC] BSS = {0};
SND_TABLE dataFXGroups[128] BSS = {0};

ulong dataInsertKeymap(ushort Id, void *p) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < dataKeymapNum && dataKeymapTab[i].id < Id; i++) {
  }
  if (i < dataKeymapNum) {
    if (dataKeymapTab[i].id != Id) {
      if (dataKeymapNum < 0x800) {
        for (j = dataKeymapNum - 1; j >= i; j--) {
          dataKeymapTab[j + 1] = dataKeymapTab[j];
        }
        dataKeymapNum++;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      dataKeymapTab[i].refCount++;
      hwEnableIrq();
      return 0;
    }
  } else if (dataKeymapNum < 0x800) {
    dataKeymapNum++;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataKeymapTab[i].id = Id;
  dataKeymapTab[i].data = (ulong)p;
  dataKeymapTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

ulong dataRemoveKeymap(ushort Id) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < dataKeymapNum; i++) {
    if (dataKeymapTab[i].id == Id) {
      break;
    }
  }
  if (i != dataKeymapNum && --dataKeymapTab[i].refCount == 0) {
    for (j = i + 1; j < dataKeymapNum; j++) {
      dataKeymapTab[j - 1] = dataKeymapTab[j];
    }
    dataKeymapNum--;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

ulong dataInsertLayer(ushort Id, void *p, ushort n) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < (long)dataLayerNum && dataLayerTab[i].id < Id; i++) {
  }
  if (i < (long)dataLayerNum) {
    if (dataLayerTab[i].id != Id) {
      if ((long)dataLayerNum < 0x100) {
        for (j = dataLayerNum - 1; j >= i; j--) {
          dataLayerTab[j + 1] = dataLayerTab[j];
        }
        dataLayerNum++;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      dataLayerTab[i].refCount++;
      hwEnableIrq();
      return 0;
    }
  } else if ((long)dataLayerNum < 0x100) {
    dataLayerNum++;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataLayerTab[i].id = Id;
  dataLayerTab[i].data = (ulong)p;
  dataLayerTab[i].num = n;
  dataLayerTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

ulong dataRemoveLayer(ushort Id) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < (long)dataLayerNum; i++) {
    if (dataLayerTab[i].id == Id) {
      break;
    }
  }
  if (i != dataLayerNum) {
    if (--dataLayerTab[i].refCount == 0) {
      for (j = i + 1; j < (long)dataLayerNum; j++) {
        dataLayerTab[j - 1] = dataLayerTab[j];
      }
      dataLayerNum--;
      hwEnableIrq();
      return 1;
    }
  }
  hwEnableIrq();
  return 0;
}

ulong dataInsertCurve(ushort Id, void *p) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id < Id; i++) {
  }
  if (i < dataCurveNum) {
    if (dataCurveTab[i].id != Id) {
      if (dataCurveNum < 0x800) {
        for (j = dataCurveNum - 1; j >= i; j--) {
          dataCurveTab[j + 1] = dataCurveTab[j];
        }
        dataCurveNum++;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      hwEnableIrq();
      dataCurveTab[i].refCount++;
      return 0;
    }
  } else if (dataCurveNum < 0x800) {
    dataCurveNum++;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataCurveTab[i].id = Id;
  dataCurveTab[i].data = (ulong)p;
  dataCurveTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

ulong dataRemoveCurve(ushort Id) {
  long i;
  long j;

  hwDisableIrq();
  for (i = 0; i < dataCurveNum; i++) {
    if (dataCurveTab[i].id == Id) {
      break;
    }
  }
  if (i != dataCurveNum && --dataCurveTab[i].refCount == 0) {
    for (j = i + 1; j < dataCurveNum; j++) {
      dataCurveTab[j - 1] = dataCurveTab[j];
    }
    dataCurveNum--;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

uchar dataInsertSDir(void *pTbl, ulong a) {
  long i;
  SND_SAMPLE_ENT *s;
  ushort n;
  ushort j;

  for (i = 0; i < dataSmpSDirNum && dataSmpSDirs[i].data != pTbl; i++) {
  }
  if (i == dataSmpSDirNum) {
    if (dataSmpSDirNum < 8) {
      for (n = 0, s = pTbl; s->id != 0xffff; n++, s++) {
      }
      hwDisableIrq();
      dataSmpSDirs[dataSmpSDirNum].data = pTbl;
      dataSmpSDirs[dataSmpSDirNum].numSmp = n;
      dataSmpSDirs[dataSmpSDirNum].base = a;
      for (j = 0, s = pTbl; j < n; j++, s++) {
        s->ref_cnt = 0;
      }
      dataSmpSDirNum++;
      hwEnableIrq();
      return 1;
    }
    return 0;
  }
  return 1;
}

ulong dataRemoveSDir(ushort Id) {
  ulong i;
  long j;
  long k;
  SND_SAMPLE_ENT *e;
  uchar *t;
  uchar found;
  uchar used;

  found = 0;
  for (i = 0; i < dataSmpSDirNum; i++) {
    used = 0;
    for (e = (SND_SAMPLE_ENT *)dataSmpSDirs[i].data; e->id != 0xffff; e++) {
      if (e->id == Id) {
        if (--e->ref_cnt == 0) {
          hwRemoveSample(&e->Src, e->offset);
        }
        found = 1;
      }
      if (e->ref_cnt != 0) {
        used = 1;
      }
    }
    if (found) {
      if (used) {
        return 1;
      }
      t = dataSmpSDirs[i].data;
      for (j = 0; j < dataSmpSDirNum && dataSmpSDirs[j].data != t; j++) {
      }
      if (j == dataSmpSDirNum) {
        return 1;
      }
      hwDisableIrq();
      for (k = j + 1; k < dataSmpSDirNum; k++) {
        dataSmpSDirs[k - 1] = dataSmpSDirs[k];
      }
      dataSmpSDirNum--;
      hwEnableIrq();
      return 1;
    }
  }
  return 0;
}

ulong dataInsertMacro(ushort Id, void *p) {
  long main;
  long pos;
  long base;
  long i;

  hwDisableIrq();
  main = Id >> 6;
  if (dataMacMainTab[main].num == 0) {
    pos = base = dataMacMainTab[main].subTabIndex = dataMacTotal;
  } else {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id < Id; i++) {
    }
    if (i < dataMacMainTab[main].num) {
      pos = base + i;
      if (dataMacSubTabmem[pos].id == Id) {
        dataMacSubTabmem[pos].refCount++;
        hwEnableIrq();
        return 0;
      }
    } else {
      pos = base + i;
    }
  }
  if (dataMacTotal < 0x800) {
    for (i = 0; i < 512; i++) {
      if (dataMacMainTab[i].subTabIndex > base) {
        dataMacMainTab[i].subTabIndex++;
      }
    }
    for (i = dataMacTotal - 1; i >= pos; i--) {
      dataMacSubTabmem[i + 1] = dataMacSubTabmem[i];
    }
    dataMacSubTabmem[pos].id = Id;
    dataMacSubTabmem[pos].data = (ulong)p;
    dataMacSubTabmem[pos].refCount = 1;
    dataMacMainTab[main].num++;
    dataMacTotal++;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

ulong dataRemoveMacro(ushort Id) {
  long main;
  long base;
  long i;

  hwDisableIrq();
  main = Id >> 6;
  if (dataMacMainTab[main].num != 0) {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id != Id; i++) {
    }
    if (i < dataMacMainTab[main].num) {
      if (--dataMacSubTabmem[base + i].refCount == 0) {
        for (i = base + i + 1; i < dataMacTotal; i++) {
          dataMacSubTabmem[i - 1] = dataMacSubTabmem[i];
        }
        for (i = 0; i < 512; i++) {
          if (dataMacMainTab[i].subTabIndex > base) {
            dataMacMainTab[i].subTabIndex--;
          }
        }
        dataMacMainTab[main].num--;
        dataMacTotal--;
      }
    }
  }
  hwEnableIrq();
  return 0;
}

ulong dataGetMacro(ulong Id) {
  macMain = (ushort)Id >> 6;
  if (dataMacMainTab[macMain].num != 0) {
    macBase = dataMacMainTab[macMain].subTabIndex;
    macKey.id = Id;
    if ((macResult = sndBSearch(&macKey, &dataMacSubTabmem[macBase], dataMacMainTab[macMain].num, 8, maccmp)) != NULL) {
      return *macResult;
    }
  }
  return 0;
}

long dataGetSample(ushort Id, SND_PARAM *pOut) {
  long i;

  smpKey.id = Id;
  for (i = 0; i < dataSmpSDirNum; i++) {
    if ((smpResult = sndBSearch(&smpKey, dataSmpSDirs[i].data, dataSmpSDirs[i].numSmp, 0x1c, smpcmp))) {
      pOut->info = smpResult->Src.info;
      pOut->addr = smpResult->addr;
      pOut->offset = 0;
      smpHeader = &smpResult->Src;
      pOut->loop = smpHeader->loopOffset;
      pOut->length = smpHeader->length & 0xffffff;
      pOut->loopLength = smpHeader->loopLength;
      pOut->compType = smpHeader->length >> 24;
      return 0;
    }
  }
  return -1;
}

ulong dataInsertFX(ushort Id, SND_FX *pTbl, ushort n) {
  long i;
  SND_TABLE *e;
  SND_TABLE *pT;

  for (i = 0; i < dataFXGroupNum; i++) {
    if (dataFXGroups[i].gid == Id) {
      break;
    }
  }
  if (i != dataFXGroupNum || i >= 0x80) {
    return 0;
  }
  hwDisableIrq();
  pT = dataFXGroups;
  e = &pT[dataFXGroupNum];
  e->gid = Id;
  e->fxNum = n;
  e->fxTab = (uchar *)pTbl;
  for (i = 0; i < n; i++) {
    pTbl->vGroup = 0x1f;
    pTbl++;
  }
  dataFXGroupNum++;
  hwEnableIrq();
  return 1;
}

ulong dataRemoveFX(ushort Id) {
  long i;
  long j;

  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != Id; i++) {
  }
  if (i != dataFXGroupNum) {
    hwDisableIrq();
    for (j = i + 1; j < dataFXGroupNum; j++) {
      dataFXGroups[j - 1] = dataFXGroups[j];
    }
    dataFXGroupNum--;
    hwEnableIrq();
    return 1;
  }
  return 0;
}

ulong dataAddSampleReference(ushort Id, SND_SAMPLE_ENT *e) {
  ulong i;
  void *pSrc;

  for (i = 0; i < (ulong)dataSmpSDirNum; i++) {
    if (dataSmpSDirs[i].data == (uchar *)e) {
      break;
    }
  }
  for (; e->id != 0xffff; e++) {
    if (e->id == Id) {
      if (e->ref_cnt == 0) {
        pSrc = &e->Src;
        e->addr = e->offset + dataSmpSDirs[i].base;
        hwSaveSample(&pSrc, &e->addr);
      }
      e->ref_cnt++;
      break;
    }
  }
  return 1;
}

ulong dataRemoveSampleReference(uchar *pTbl) {
  long i;
  long j;

  for (i = 0; i < dataSmpSDirNum; i++) {
    if (dataSmpSDirs[i].data == pTbl) {
      break;
    }
  }
  if (i == dataSmpSDirNum) {
    return 0;
  }
  hwDisableIrq();
  for (j = i + 1; j < dataSmpSDirNum; j++) {
    dataSmpSDirs[j - 1] = dataSmpSDirs[j];
  }
  dataSmpSDirNum--;
  hwEnableIrq();
  return 1;
}

uchar *dataGetCurve(ushort Id) {
  ulong *p;

  curveKey.id = Id;
  if ((curveResult = p = sndBSearch(&curveKey, dataCurveTab, dataCurveNum, 8, curvecmp)) != NULL) {
    return (uchar *)*p;
  }
  return 0;
}

ulong dataGetKeymap(ushort Id) {
  ulong *p;

  keymapKey.id = Id;
  if ((keymapResult = p = sndBSearch(&keymapKey, dataKeymapTab, dataKeymapNum, 8, curvecmp)) != NULL) {
    return *p;
  }
  return 0;
}

ulong dataGetLayer(ushort Id, ushort *pOut) {
  layerKey.id = Id;
  if ((layerResult = (SND_KEY12 *)sndBSearch(&layerKey, dataLayerTab, dataLayerNum, 12, layercmp)) != NULL) {
    *pOut = layerResult->num;
    return layerResult->data;
  }
  return 0;
}

void *dataGetFX(ushort Id) {
  long i;
  void *r;

  fxKey.id = Id;
  for (i = 0; i < dataFXGroupNum; i++) {
    if ((r = sndBSearch(&fxKey, dataFXGroups[i].fxTab, dataFXGroups[i].fxNum, 12, fxcmp))) {
      return r;
    }
  }
  return NULL;
}

void dataInit(void) {
  long i;

  dataSmpSDirNum = 0;
  dataCurveNum = 0;
  dataKeymapNum = 0;
  dataLayerNum = 0;
  dataFXGroupNum = 0;
  dataMacTotal = 0;
  for (i = 0; i < 512; i++) {
    dataMacMainTab[i].num = 0;
    dataMacMainTab[i].subTabIndex = 0;
  }
  hwInitSampleMem();
}

long maccmp(SND_KEY *a, SND_KEY *b) {
  return a->id - b->id;
}

long smpcmp(SND_SAMPLE_ENT *a, SND_SAMPLE_ENT *b) {
  return a->id - b->id;
}

long curvecmp(SND_KEY *a, SND_KEY *b) {
  return a->id - b->id;
}

long layercmp(SND_KEY12 *a, SND_KEY12 *b) {
  return a->id - b->id;
}

long fxcmp(SND_KEY12B *a, SND_KEY12B *b) {
  return a->id - b->id;
}
