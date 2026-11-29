#include "common/common.h"
#include "common/ultra.h"

#define MEMF_FREE 0x1
#define MEMF_USED 0x2
#define MEMF_END 0x8

typedef struct {
  ushort Flg;
  ushort Tag;
  ulong Size;
  ulong pad[2];
} MEM_BLK;

extern MEM_BLK *pMem_head;

ulong Rom_addr(ulong Addr) {
  return (Addr & 0x0FFFFFFF) | 0xB0000000;
}

void *Mem_alloc(ulong Size, ushort Tag) {
  MEM_BLK *p;
  MEM_BLK *best;
  ulong m;
  void *r;

  r = 0;
  if (Size) {
    m = __osDisableInt();
    Size = (Size + 15) & ~15;
    p = pMem_head;
    best = r;
    while (!(p->Flg & MEMF_END)) {
      if ((p->Flg & MEMF_FREE) && p->Size >= Size) {
        best = p;
      }
      p = (MEM_BLK *)((uchar *)p + p->Size + 16);
    }
    if (best) {
      r = best + 1;
      best->Flg = MEMF_USED;
      best->Tag = Tag;
      if (Size != best->Size && best->Size - Size >= 0x20) {
        p = (MEM_BLK *)((uchar *)r + Size);
        p->Flg = MEMF_FREE;
        p->Size = best->Size - Size - 16;
        best->Size = Size;
      }
    } else {
      __osRestoreInt(m);
      __asm__("break 1,7");
    }
    __osRestoreInt(m);
  }
  return r;
}

void Mem_free(void *p) {
  MEM_BLK *pB;
  MEM_BLK *pPrev;
  MEM_BLK *pNext;

  pB = pMem_head;
  pPrev = NULL;
  while (!(pB->Flg & MEMF_END)) {
    pNext = (MEM_BLK *)((uchar *)pB + pB->Size + 0x10);
    if ((pB->Flg & MEMF_USED) && p == pB) {
      pB->Flg = MEMF_FREE;
      if (pNext->Flg & MEMF_FREE) {
        pB->Size += pNext->Size + 0x10;
      }
      if (pPrev && (pPrev->Flg & MEMF_FREE)) {
        pPrev->Size += pB->Size + 0x10;
      }
      return;
    }
    pPrev = pB;
    pB = pNext;
  }
}

void Mem_heap_init(void *p, long Size) {
  MEM_BLK *pB;

  pB = p;
  pMem_head = pB;
  pB->Flg = MEMF_FREE;
  pB->Tag = 0;
  pB->Size = Size - 0x20;
  pB = (MEM_BLK *)((uchar *)pB + Size);
  pB[-1].Flg = MEMF_END;
  pB[-1].Tag = 0;
  pB[-1].Size = 0;
}
