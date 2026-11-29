#include "common/common.h"
#include "common/ultra.h"

typedef struct {
  uchar Busy;
  uchar pad1;
  ushort Num;
  ushort Idx;
  ushort pad6;
  void *pList;
  void *pMq;
} DMA_LIST;

typedef struct {
  ulong Size;
  ulong Dev;
  void *pVaddr;
} DMA_ENT;

extern ulong Dma_thread_stack[];

s32 osPiStartDma(void *mb, s32 pri, s32 direction, u32 devAddr, void *vAddr, u32 nbytes, OSMesgQueue *mq);

void *pMem_head = 0;
ulong D_8012BAE4[3] = {0, 0, 0};
long Dma_split_flg = 1;
ulong Dma_split_size = 0x1000;
long Dma_req_cnt = 0;
long Dma_req_max = 0;
OSThread Dma_os_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
DMA_LIST Dma_list = {0, 0, 0, 0, 0, 0, 0};
OSMesgQueue Pi_mgr_mq = {0, 0, 0, 0, 0, 0};
OSMesg Pi_mgr_msgs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
OSMesgQueue Dma_done_mq = {0, 0, 0, 0, 0, 0};
OSMesg Dma_done_msgs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
OSMesgQueue Dma_ret_mq = {0, 0, 0, 0, 0, 0};
OSMesg Dma_ret_msgs[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
uchar Dma_list_mb[32] BSS = {0};

uchar Dma_list_next(void) {
  if (Dma_list.Idx < Dma_list.Num) {
    Dma_list.Idx++;
    osPiStartDma(Dma_list_mb, 0, 0, ((DMA_ENT *)Dma_list.pList)[Dma_list.Idx - 1].Dev,
                 ((DMA_ENT *)Dma_list.pList)[Dma_list.Idx - 1].pVaddr,
                 ((DMA_ENT *)Dma_list.pList)[Dma_list.Idx - 1].Size, &Dma_ret_mq);
    return 1;
  }
  return 0;
}

void Dma_thread(void *arg) {
  osCreateMesgQueue(&Dma_done_mq, Dma_done_msgs, 8);
  osCreateMesgQueue(&Dma_ret_mq, Dma_ret_msgs, 10);
  Dma_list.Busy = 0;
  while (1) {
    osRecvMesg(&Dma_ret_mq, NULL, 1);
    if (Dma_list.Busy) {
      if (!Dma_list_next()) {
        Dma_list.Busy = 0;
        osSendMesg(Dma_list.pMq, NULL, 1);
      }
    } else {
      osSendMesg(&Dma_done_mq, NULL, 1);
    }
  }
}

long Dma_list_start(void *pList, long Num, void *pMq) {
  if (Num) {
    Dma_list.pList = pList;
    Dma_list.Num = Num;
    Dma_list.pMq = pMq;
    Dma_list.Idx = 0;
    Dma_list.Busy = 1;
    Dma_list_next();
  }
  return 1;
}

void ClearImage(void *pDst, ulong Rom, ulong Size) {
  long Mb[6];
  ulong Mask;
  ulong Done;
  ulong n;

  Mask = __osDisableInt();
  if (++Dma_req_cnt > Dma_req_max) {
    Dma_req_max = Dma_req_cnt;
  }
  __osRestoreInt(Mask);
  osWritebackDCache(pDst, Size);
  if (Dma_split_flg) {
    Done = 0;
    do {
      n = Size - Done;
      if (n > Dma_split_size) {
        n = Dma_split_size;
      }
      osPiStartDma(Mb, 0, 0, Rom + Done, (uchar *)pDst + Done, n, &Dma_ret_mq);
      osRecvMesg(&Dma_done_mq, NULL, 1);
      Done += n;
    } while (Done != Size);
  } else {
    osPiStartDma(Mb, 0, 0, Rom, pDst, Size, &Dma_ret_mq);
    osRecvMesg(&Dma_done_mq, NULL, 1);
  }
  osInvalDCache(pDst, Size);
  osYieldThread();
  Mask = __osDisableInt();
  Dma_req_cnt--;
  __osRestoreInt(Mask);
}

void Vram_clr(long a, void *b, long c) {
  ((void (*)(void *, ulong))ClearImage)(b, a);
}

void Dma_init(void) {
  osCreatePiManager(150, &Pi_mgr_mq, Pi_mgr_msgs, 8);
  osCreateThread(&Dma_os_thread, 9, Dma_thread, NULL, Dma_thread_stack + 1024, 0x3c);
  osStartThread(&Dma_os_thread);
}
