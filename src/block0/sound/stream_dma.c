#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"

void Stream_dma_req(void *pDst, ulong Src, ulong Size);

void hwDisableIrq(void); /* the driver lock */

typedef struct {
  void *pDst;
  ulong Src;
  ulong Size;
} STREAM_DMA;

extern void (*pStream_read_func)(void);

void Stream_dma_hook(void);

extern ushort Snd_dma_cnt;
extern ulong Snd_dma_ptr;

extern ulong Snd_dma_line;

extern SND_DMA *Snd_dma;

ulong Snd_dcache_create(ulong a0, ulong a1);

volatile uchar Stream_dma_cnt BSS = {0};
uchar D_8015AFC1 BSS = {0};
ushort D_8015AFC2 BSS = {0};
uchar D_8015AFC4[0xC] BSS = {0};
volatile STREAM_DMA Stream_dma[4] BSS = {0};
uchar Stream_reads_done BSS = {0};
uchar D_8015B001 BSS = {0};
ushort D_8015B002 BSS = {0};
uchar D_8015B004[0xC] BSS = {0};
OSMesgQueue Stream_dma_mq BSS = {0};
OSMesg Stream_dma_mesg[1] BSS = {0};
uchar D_8015B02C[0x4] BSS = {0};

void Stream_dma_hook(void) {
  uchar i;

  if (Stream_reads_done) {
    osSendMesg(&Stream_dma_mq, NULL, OS_MESG_NOBLOCK);
  }
  if (Stream_dma_cnt != 0) {
    for (i = 0; i < Stream_dma_cnt; i++) {
      Snd_dma_ptr += 12;
      Snd_dma_line = Snd_dcache_create(Snd_dma_line, Snd_dma_ptr);
      Snd_dma[Snd_dma_cnt].Src = Stream_dma[i].Src;
      Snd_dma[Snd_dma_cnt].Size = Stream_dma[i].Size;
      Snd_dma[Snd_dma_cnt++].pDst = Stream_dma[i].pDst;
    }
    Stream_dma_cnt = 0;
    Stream_reads_done = 1;
  } else {
    Stream_reads_done = 0;
  }
}

void Stream_dma_read(void *pDst, ulong Src, ulong Size) {
  hwDisableIrq();
  if (!pStream_read_func) {
    osCreateMesgQueue(&Stream_dma_mq, Stream_dma_mesg, 1);
    Stream_dma_cnt = 0;
    pStream_read_func = Stream_dma_hook;
  }
  if (Stream_dma_cnt < 4) {
    Stream_dma[Stream_dma_cnt].pDst = pDst;
    Stream_dma[Stream_dma_cnt].Src = Src;
    Stream_dma[Stream_dma_cnt].Size = (Size + 15) & ~15;
    Stream_dma_cnt++;
    osInvalDCache(pDst, Size);
    hwEnableIrq();
    osRecvMesg(&Stream_dma_mq, NULL, OS_MESG_BLOCK);
    osYieldThread();
  } else {
    hwEnableIrq();
  }
}

void Stream_dma_init(void) {
  if (!pStream_read_func) {
    osCreateMesgQueue(&Stream_dma_mq, Stream_dma_mesg, 1);
    Stream_dma_cnt = 0;
    pStream_read_func = Stream_dma_hook;
  }
}

void Stream_dma_reset(void) {
  pStream_read_func = NULL;
}

void Stream_dma_req(void *pDst, ulong Src, ulong Size) {
  hwDisableIrq();
  if (!pStream_read_func) {
    osCreateMesgQueue(&Stream_dma_mq, Stream_dma_mesg, 1);
    Stream_dma_cnt = 0;
    pStream_read_func = Stream_dma_hook;
  }
  if (Stream_dma_cnt < 4) {
    Stream_dma[Stream_dma_cnt].pDst = pDst;
    Stream_dma[Stream_dma_cnt].Src = Src;
    Stream_dma[Stream_dma_cnt].Size = (Size + 15) & ~15;
    Stream_dma_cnt++;
    osInvalDCache(pDst, Size);
  }
  hwEnableIrq();
}
