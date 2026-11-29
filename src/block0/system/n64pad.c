#include "common/common.h"
#include "common/ultra.h"
#include "block0/pad.h"

typedef struct {
  ulong Size;
  PAD_REC *pTbl;
  ulong R;
  ulong W;
} PAD_QUEUE;

void *Heap_alloc_lock(ulong Size);

long Pad_buf_new(long a);

void Pad_rec_init(void *p);

void Pad_buf_reset(long *p);

extern u8 Cont_pattern;

extern OSContPad Cont_pad[];

long pPad_cont[4] = {0, 0, 0, 0};

static inline void Btn_copy(ushort *pDst, ushort *pSrc) {
  *pDst = *pSrc;
}

static inline void Pad_push(PAD_QUEUE *q, PAD_REC r) {
  ulong n;

  n = (q->W + 1) % q->Size;
  if (n == q->R) {
    q->R = (n + 1) % q->Size;
  }
  q->pTbl[q->W] = r;
  q->W = n;
}

long Pad_buf_new(long Out) {
  long *pHead;
  uchar *pTbl;
  uchar *p;
  long i;

  pHead = Heap_alloc_lock(0x10);
  pHead[0] = 300;
  pTbl = malloc(0x4b0);
  p = pTbl;
  i = 299;
  do {
    Pad_rec_init(p + 2);
    p += 4;
  } while (--i != -1);
  pHead[1] = (long)pTbl;
  Pad_buf_reset(pHead);
  *(long **)Out = pHead;
  return Out;
}

long Pad_ring_init(long a) {
  long i;

  for (i = 0; i < 4; i++) {
    pPad_cont[i] = Pad_buf_new((long)Heap_alloc_lock(4));
  }
  return a;
}

void Pad_buf_update(void) {
  long i;
  PAD_REC rec;
  ushort Btn;

  for (i = 0;; i++) {
    PAD_QUEUE **pp;

    if (i >= 4) {
      break;
    }
    pp = (PAD_QUEUE **)pPad_cont[i];
    Pad_rec_init(&rec.Button);
    rec.X = Cont_pad[i].stick_x;
    rec.Y = Cont_pad[i].stick_y;
    Btn = Cont_pad[i].button;
    Btn_copy(&rec.Button, &Btn);
    Pad_push(*pp, rec);
  }
}

long Pad_cont_get(long a, ulong n) {
  if (n >= 5) {
  none:
    return 0;
  }
  if (!((Cont_pattern >> n) & 1)) {
    goto none;
  }
  return pPad_cont[n];
}

void Pad_buf_reset(long *p) {
  p[2] = 0;
  p[3] = 0;
}

void Pad_rec_init(void *p) {
  *(short *)p = 0;
}
