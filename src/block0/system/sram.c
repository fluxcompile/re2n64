#include "common/common.h"
#include "common/ultra.h"
#define F3DEX_GBI_2

typedef struct {
  u16 Type;
  u8 Pri;
  u8 Status;
  OSMesgQueue *pRet;
  void *pDram;
  u32 Dev;
  u32 Size;
  void *pHandle;
} PI_IO_MESG;

typedef struct PI_HANDLE {
  struct PI_HANDLE *pNext;
  u8 Type;
  u8 Latency;
  u8 PageSize;
  u8 RelDuration;
  u8 Pulse;
  u8 Domain;
  u32 BaseAddress;
  u32 Speed;
  u8 TransferInfo[0x60];
} PI_HANDLE;

extern PI_HANDLE *pPi_handle_list;

void Sram_handle_init(PI_HANDLE *pHandle);

s32 osEPiStartDma(PI_HANDLE *pHandle, PI_IO_MESG *pMb, s32 Dir);

void bzero(void *p, int n);

long Sram_open(ulong *pBuf);

long Sram_check(ulong *pBuf);

OSMesgQueue Sram_mq = {0, 0, 0, 0, 0, 0};
OSMesg Sram_msg = 0;
PI_HANDLE Sram_handle = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
  }
};

void Bs_tbl_clear(void) {
  GLOBAL *pG = &G;

  pG->pBs_size = 0;
  pG->pBs_check_sum = 0;
}

ulong Sram_word_get(ulong *pBuf) {
  Sram_open(pBuf);
  return pBuf[1];
}

long Sram_word_set(ulong *pBuf, ulong a) {
  Sram_open(pBuf);
  pBuf[1] = a;
  return Sram_check(pBuf);
}

long Sram_open(ulong *pBuf) {
  PI_IO_MESG Mb;
  OSIntMask Mask1;
  OSIntMask Mask2;
  OSIntMask Mask3;

  Sram_handle_init(&Sram_handle);
  Mask1 = osSetIntMask(1);
  osInvalDCache(pBuf, 0x8000);
  osSetIntMask(Mask1);
  Mb.Pri = 0;
  Mb.pRet = &Sram_mq;
  Mb.pDram = pBuf;
  Mb.Dev = 0x8000000;
  Mb.Size = 0x8000;
  osEPiStartDma(&Sram_handle, &Mb, 0);
  osRecvMesg(&Sram_mq, &Sram_msg, 1);
  if (*pBuf != 0x42494f32) {
    bzero(pBuf, 0x8000);
    *pBuf = 0x42494f32;
    Mask2 = osSetIntMask(1);
    osInvalDCache(pBuf, 0x8000);
    osSetIntMask(Mask2);
    Mb.Pri = 0;
    Mb.pRet = &Sram_mq;
    Mb.pDram = pBuf;
    Mb.Dev = 0x8000000;
    Mb.Size = 0x8000;
    osEPiStartDma(&Sram_handle, &Mb, 1);
    osRecvMesg(&Sram_mq, &Sram_msg, 1);
    bzero(pBuf, 0x8000);
    Mask3 = osSetIntMask(1);
    osInvalDCache(pBuf, 0x8000);
    osSetIntMask(Mask3);
    Mb.Pri = 0;
    Mb.pRet = &Sram_mq;
    Mb.pDram = pBuf;
    Mb.Dev = 0x8000000;
    Mb.Size = 0x8000;
    osEPiStartDma(&Sram_handle, &Mb, 0);
    osRecvMesg(&Sram_mq, &Sram_msg, 1);
    if (*pBuf != 0x42494f32) {
      return -2;
    }
    return 1;
  }
  return 0;
}

long Sram_check(ulong *pBuf) {
  PI_IO_MESG Mb;
  OSIntMask Mask;

  *pBuf = 0x42494f32;
  Sram_handle_init(&Sram_handle);
  Mask = osSetIntMask(1);
  osInvalDCache(pBuf, 0x8000);
  osSetIntMask(Mask);
  Mb.Pri = 0;
  Mb.pRet = &Sram_mq;
  Mb.pDram = pBuf;
  Mb.Dev = 0x8000000;
  Mb.Size = 0x8000;
  osEPiStartDma(&Sram_handle, &Mb, 1);
  osRecvMesg(&Sram_mq, &Sram_msg, 1);
  Mb.Pri = 0;
  Mb.pRet = &Sram_mq;
  Mb.pDram = pBuf;
  Mb.Dev = 0x8000000;
  Mb.Size = 0x8000;
  osEPiStartDma(&Sram_handle, &Mb, 0);
  osRecvMesg(&Sram_mq, &Sram_msg, 1);
  if (*pBuf != 0x42494f32) {
    return -2;
  }
  return 0;
}

void Sram_handle_init(PI_HANDLE *pHandle) {
  OSIntMask Mask;

  if (pHandle->BaseAddress == 0xa8000000) {
    return;
  }
  osCreateMesgQueue(&Sram_mq, &Sram_msg, 1);
  pHandle->Type = 3;
  pHandle->Latency = 5;
  pHandle->Pulse = 12;
  pHandle->PageSize = 13;
  pHandle->RelDuration = 2;
  pHandle->BaseAddress = 0xa8000000;
  pHandle->Domain = 1;
  bzero(pHandle->TransferInfo, sizeof(pHandle->TransferInfo));
  Mask = osSetIntMask(1);
  pHandle->pNext = pPi_handle_list;
  pPi_handle_list = pHandle;
  osSetIntMask(Mask);
}

ulong Checksum16(ushort *p, long Size) {
  ulong a;
  ulong b;
  long i;
  long n;
  long r;
  long z;
  long q;
  ulong ha;
  ulong hb;

  q = Size;
  do {
    z = 0;
  } while (0);
  if (q < 0) {
    q += 3;
  }
  n = (q >> 2) * 2;
  r = Size - (q >> 2) * 4;
  a = 0;
  b = 0;
  i = 0;
  if (z < n) {
    do {
      a += p[i];
      b += p[i + 1];
      i += 2;
    } while (i < n);
  }
  if (r > 0) {
    a += ((uchar *)p)[n * 2] << 8;
  }
  if (r >= 2) {
    a += ((uchar *)p)[n * 2 + 1];
  }
  if (r == 3) {
    b += ((uchar *)p)[n * 2 + 2] << 8;
  }
  while (ha = a >> 16, hb = b >> 16, ha || hb) {
    a = (a & 0xffff) + hb;
    b = (b & 0xffff) + ha;
  }
  {
    ulong t;

    t = (a << 16) + b;
    i = z;
    return t;
  }
}
