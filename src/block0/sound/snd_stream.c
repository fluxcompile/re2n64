#include "common/common.h"
#include "common/ultra.h"
#include "block0/musyx.h"
#include "block0/stream.h"

typedef struct {
  STREAM_RD Rd;
  OSMesgQueue Mq;
  OSMesg Mesg[2];
  volatile uchar Active;
  uchar Vol;
  uchar Pan;
  uchar Span;
  uchar Prio;
  ulong Rate;
  long Voice;
  void *pBuf;
  ulong Buf_size;
  uchar Stop_cnt;
  uchar Fxvol;
  ulong Played;
  float Length;
  long Handle;
} STREAM;

extern void (*pStream_frame_func)(void);

extern uchar Snd_25fps;

extern SND_HOOKS salHooks;

ulong sndStreamAllocLength(ulong Size); /* the bytes a stream buffer of Size takes */
void Stream_rd_init(STREAM_RD *p, ulong Rom, void *pBuf, ulong Size, void (*Func)());

void Stream_dma_cb();

void Stream_stop_ch(ulong Ch); /* stops channel Ch */
ulong Stream_rd_take(STREAM_RD *p, ulong n);

void Stream_rd_stop(STREAM_RD *p); /* stops the reader */
long sndStreamAlloc(uchar Prio, void *pBuf, ulong Size, ulong Rate, uchar Vol, uchar Pan, uchar Span, uchar Fxvol,
                    long (*Func)(), ulong Ch);

void sndStreamFree(long Voice);

void Stream_rd_step(STREAM_RD *p);

long Stream_refill(); /* refills a playing voice from its stream */
void Stream_rd_start(STREAM_RD *p);

void sndStreamMixParameter(long Voice, uchar Vol, uchar Pan, uchar Span, uchar Fxvol);

void Stream_dma_req(void *pDst, ulong Src, ulong Size);

void hwDisableIrq(void); /* the driver lock */

u64 Snd_ucode_data[70] = {
  0x0001001001001000ULL, 0x0001001001001000ULL, 0x0000000100020003ULL,
  0x0004000500060007ULL, 0xF0000F0000F0000FULL, 0x0C3966AD0D46FFDFULL,
  0x0B3966960E5FFFD8ULL, 0x0A4466690F83FFD0ULL, 0x095A662610B4FFC8ULL,
  0x087D65CD11F0FFBFULL, 0x07AB655E1338FFB6ULL, 0x06E464D9148CFFACULL,
  0x0628643F15EBFFA1ULL, 0x0577638F1756FF96ULL, 0x04D162CB18CBFF8AULL,
  0x043561F31A4CFF7EULL, 0x03A461061BD7FF71ULL, 0x031C60071D6CFF64ULL,
  0x029F5EF51F0BFF56ULL, 0x022A5DD020B3FF48ULL, 0x01BE5C9A2264FF3AULL,
  0x015B5B53241EFF2CULL, 0x010159FC25E0FF1EULL, 0x00AE589627A9FF10ULL,
  0x00635720297AFF02ULL, 0x001F559D2B50FEF4ULL, 0xFFE2540D2D2CFEE8ULL,
  0xFFAC52702F0DFEDBULL, 0xFF7C50C730F3FED0ULL, 0xFF534F1432DCFEC6ULL,
  0xFF2E4D5734C8FEBDULL, 0xFF0F4B9136B6FEB6ULL, 0xFEF549C238A5FEB0ULL,
  0xFEDF47ED3A95FEACULL, 0xFECE46113C85FEABULL, 0xFEC044303E74FEACULL,
  0xFEB6424A4060FEAFULL, 0xFEAF4060424AFEB6ULL, 0xFEAC3E744430FEC0ULL,
  0xFEAB3C854611FECEULL, 0xFEAC3A9547EDFEDFULL, 0xFEB038A549C2FEF5ULL,
  0xFEB636B64B91FF0FULL, 0xFEBD34C84D57FF2EULL, 0xFEC632DC4F14FF53ULL,
  0xFED030F350C7FF7CULL, 0xFEDB2F0D5270FFACULL, 0xFEE82D2C540DFFE2ULL,
  0xFEF42B50559D001FULL, 0xFF02297A57200063ULL, 0xFF1027A9589600AEULL,
  0xFF1E25E059FC0101ULL, 0xFF2C241E5B53015BULL, 0xFF3A22645C9A01BEULL,
  0xFF4820B35DD0022AULL, 0xFF561F0B5EF5029FULL, 0xFF641D6C6007031CULL,
  0xFF711BD7610603A4ULL, 0xFF7E1A4C61F30435ULL, 0xFF8A18CB62CB04D1ULL,
  0xFF961756638F0577ULL, 0xFFA115EB643F0628ULL, 0xFFAC148C64D906E4ULL,
  0xFFB61338655E07ABULL, 0xFFBF11F065CD087DULL, 0xFFC810B46626095AULL,
  0xFFD00F8366690A44ULL, 0xFFD80E5F66960B39ULL, 0xFFDF0D4666AD0C39ULL,
  0x0000000000000000ULL,
};
volatile uchar Stream_up = 0;
uchar Stream_tbl_alloc = 0;
ushort D_80136D82 = 0x0000;
ulong D_80136D84[3] = {
  0x00000000, 0x00000000, 0x00000000
};
STREAM Stream[2] BSS = {0};
long Stream_handle BSS = {0};
ulong Stream_file BSS = {0};
ulong Stream_rom BSS = {0};
ulong *pStream_tbl BSS = {0};
ulong Stream_cnt BSS = {0};
uchar D_8015AF84[0x4] BSS = {0};
void *Stream_buf[2] BSS = {0};
ulong Stream_flg BSS = {0};
uchar D_8015AF94[0xC] BSS = {0};
OSMesgQueue Stream_lock BSS = {0};
OSMesg Stream_lock_mesg[1] BSS = {0};
uchar D_8015AFBC[0x4] BSS = {0};

static inline long Stream_find(long Handle) {
  ulong i;

  for (i = 0; i < 2; i++) {
    if (Stream[i].Active && Stream[i].Handle == Handle) {
      return i;
    }
  }
  return -1;
}

static inline void Stream_wait(void) {
  long i;

  do {
    for (i = 0; i < 2; i++) {
      if (Stream[i].Active) {
        break;
      }
    }
  } while (i != 2);
}

long Stream_new_handle(ulong Ch) {
  ulong i;

  for (;;) {
    for (i = 0; i < 2; i++) {
      if (Stream[i].Active && i != Ch && Stream[i].Handle == Stream_handle) {
        break;
      }
    }
    if (i == 2) {
      break;
    }
    if (++Stream_handle == -1) {
      Stream_handle = 0;
    }
  }
  Stream[Ch].Handle = Stream_handle;
  if (++Stream_handle == -1) {
    Stream_handle = 0;
  }
  return Stream[Ch].Handle;
}

long voice_start(ulong Id, ulong Rate, uchar Prio, uchar Vol, uchar Pan, uchar Span, uchar Fxvol) {
  STREAM *p;
  long i;
  ulong Size;

  if (!Stream_up || Id >= Stream_cnt) {
    goto fail;
  }
  for (i = 0; i < 2; i++) {
    if (!Stream[i].Active) {
      break;
    }
  }
  if (i == 2) {
    goto fail;
  }
  p = &Stream[i];
  osCreateMesgQueue(&p->Mq, p->Mesg, 2);
  if (!Rate) {
    Rate = 16000;
    if (!(pStream_tbl[Id] >> 24)) {
      Rate = 8000;
    }
  }
  p->Prio = Prio;
  p->Rate = Rate;
  p->Vol = Vol;
  p->Pan = Pan;
  p->Span = Span;
  p->Fxvol = Fxvol;
  p->Buf_size = (Rate * 8 / 30 + 159) / 160 * 160;
  if (Stream_flg & 1) {
    p->pBuf = Stream_buf[i];
  } else {
    Size = sndStreamAllocLength(p->Buf_size);
    p->pBuf = salHooks.Alloc(Size, 0);
    osInvalDCache(p->pBuf, Size);
  }
  if (!p->pBuf) {
    goto fail;
  }
  osRecvMesg(&Stream_lock, NULL, OS_MESG_BLOCK);
  Stream_rd_init(&p->Rd, (pStream_tbl[Id] & 0xffffff) + Stream_rom, p->pBuf, p->Buf_size, Stream_dma_cb);
  if (Snd_25fps) {
    p->Rd.Frames_per_step <<= 1;
  }
  p->Voice = -1;
  p->Active = 1;
  osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
  return Stream_new_handle(i);
fail:
  return -1;
}

void Stream_stop_ch(ulong Ch) {
  switch (Stream[Ch].Active) {
    case 1:
      Stream[Ch].Active = 0;
      if (!(Stream_flg & 1)) {
        salHooks.Free(Stream[Ch].pBuf);
      }
      break;
    case 2:
      osRecvMesg(&Stream_lock, NULL, OS_MESG_BLOCK);
      Stream_rd_stop(&Stream[Ch].Rd);
      Stream[Ch].Active = 3;
      Stream[Ch].Stop_cnt = 4;
      osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
      break;
  }
}

long voice_parameters(long Handle, uchar Vol, uchar Pan, uchar Span, uchar Fxvol) {
  long i;

  if (!Stream_up) {
    goto fail;
  }
  i = Stream_find(Handle);
  if (i == -1) {
    goto fail;
  }
  osRecvMesg(&Stream_lock, NULL, OS_MESG_BLOCK);
  if (Stream[i].Voice != -1) {
    sndStreamMixParameter(Stream[i].Voice, Vol, Pan, Span, Fxvol);
  }
  Stream[i].Pan = Pan;
  Stream[i].Span = Span;
  Stream[i].Vol = Vol;
  osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
  return 1;
fail:
  return 0;
}

void Snd_stream_update(void) {
  long i;

  if (!Stream_up) {
    return;
  }
  osRecvMesg(&Stream_lock, NULL, OS_MESG_BLOCK);
  for (i = 0; i < 2; i++) {
    if (!Stream[i].Active) {
      continue;
    }
    Stream_rd_step(&Stream[i].Rd);
    switch (Stream[i].Active) {
      case 1:
        if (Stream[i].Rd.State != 2) {
          break;
        }
        Stream[i].Length = (float)Stream[i].Rd.Blocks * 160.0f / (float)Stream[i].Rate;
        Stream[i].Played = 0;
        Stream[i].Active = 2;
        Stream_rd_start(&Stream[i].Rd);
        Stream[i].Voice = sndStreamAlloc(Stream[i].Prio, Stream[i].pBuf, Stream[i].Buf_size, Stream[i].Rate,
                                         Stream[i].Vol, Stream[i].Pan, Stream[i].Span, Stream[i].Fxvol, Stream_refill,
            i);
        if (Stream[i].Voice == -1) {
          Stream_rd_stop(&Stream[i].Rd);
          if (!(Stream_flg & 1)) {
            salHooks.Free(Stream[i].pBuf);
          }
          Stream[i].Active = 0;
        }
        break;
      case 2:
        if (Stream[i].Rd.State == 4) {
          Stream[i].Active = 3;
          Stream[i].Stop_cnt = 4;
        }
        break;
      case 3:
        if (Stream[i].Stop_cnt == 0) {
          if (!(Stream_flg & 1)) {
            salHooks.Free(Stream[i].pBuf);
          }
          Stream[i].Active = 0;
          break;
        }
        if (Stream[i].Stop_cnt == 2) {
          sndStreamFree(Stream[i].Voice);
          Stream[i].Voice = -1;
        }
        Stream[i].Stop_cnt--;
        break;
    }
  }
  osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
}

float voice_get_time(long Handle, float *pLength) {
  float Pos;

  if (Handle == -1 || !Stream_up) {
    goto fail;
  }
  Handle = Stream_find(Handle);
  if (Handle == -1) {
    goto fail;
  }
  osRecvMesg(&Stream_lock, NULL, OS_MESG_BLOCK);
  if (Stream[Handle].Active == 2) {
    Pos = (float)Stream[Handle].Played / (float)Stream[Handle].Rate;
  } else {
    Pos = 0.0f;
  }
  *pLength = Stream[Handle].Length;
  osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
  return Pos;
fail:
  return 0.0f;
}

ulong voice_set_directory(ulong Addr, ulong Base) {
  ulong *p;

  if (!Stream_up) {
    goto fail;
  }
  if (pStream_tbl && Stream_tbl_alloc) {
    salHooks.Free(pStream_tbl);
  }
  if ((Addr & 0xf0000000) != 0x80000000) {
    Stream_rom = Stream_file = salHooks.Addr(Addr);
    p = salHooks.Alloc(4, 0);
    if (!p) {
      goto fail;
    }
    Stream_dma_read(p, Stream_file, 4);
    Stream_cnt = *p;
    salHooks.Free(p);
    pStream_tbl = salHooks.Alloc(Stream_cnt * 4, 0);
    if (!pStream_tbl) {
      goto fail;
    }
    Stream_dma_read(pStream_tbl, Stream_file + 4, Stream_cnt * 4);
    Stream_tbl_alloc = 1;
  } else {
    Stream_file = Addr;
    Stream_rom = salHooks.Addr(Base);
    pStream_tbl = (ulong *)Addr + 1;
    Stream_cnt = *(ulong *)Addr;
    Stream_tbl_alloc = 0;
  }
  return 1;
fail:
  return 0;
}

void voice_init(ulong Flg) {
  long i;
  ulong Size;

  Stream_flg = Flg;
  pStream_tbl = NULL;
  for (i = 0; i < 2; i++) {
    Stream_rd_init(&Stream[i].Rd, 0, NULL, 0, NULL);
    if (Snd_25fps) {
      Stream[i].Rd.Frames_per_step <<= 1;
    }
    Stream[i].Active = 0;
  }
  osCreateMesgQueue(&Stream_lock, Stream_lock_mesg, 1);
  osSendMesg(&Stream_lock, NULL, OS_MESG_NOBLOCK);
  if (Stream_flg & 1) {
    Size = sndStreamAllocLength(0x10e0);
    for (i = 0; i < 2; i++) {
      Stream_buf[i] = salHooks.Alloc(Size, 0);
      osInvalDCache(Stream_buf[i], Size);
    }
  }
  pStream_frame_func = Snd_stream_update;
  Stream_up = 1;
  Stream_handle = 0;
}

void voice_exit(void) {
  long i;

  for (i = 0; i < 2; i++) {
    Stream_stop_ch(i);
  }
  Stream_wait();
  Stream_up = 0;
  hwDisableIrq();
  pStream_frame_func = NULL;
  Stream_dma_reset();
  hwEnableIrq();
  if (pStream_tbl && Stream_tbl_alloc) {
    salHooks.Free(pStream_tbl);
  }
  if (Stream_flg & 1) {
    for (i = 0; i < 2; i++) {
      salHooks.Free(Stream_buf[i]);
    }
  }
}

long voice_stop(long Handle) {
  long i;

  if (Handle == -1 || !Stream_up) {
    return 0;
  }
  i = Stream_find(Handle);
  if (i == -1) {
    return 0;
  }
  Stream_stop_ch(i);
  return 1;
}

long voice_checkactive(long Handle) {
  if (Stream_up) {
    Handle = Stream_find(Handle);
    if (Handle == -1) {
      return 0;
    }
    return Stream[Handle].Active != 0;
  }
  return 0;
}

void voice_sync_idle(void) {
  long i;

  do {
    for (i = 0; i < 2; i++) {
      if (Stream[i].Active) {
        break;
      }
    }
  } while (i != 2);
}

long Stream_refill(void *a0, ulong a1, ulong a2, ulong a3, ulong Ch) {
  STREAM *p;
  ulong n;

  if (Stream_up) {
    p = &Stream[Ch];
    n = a1 + a3;
    Stream_rd_take(&p->Rd, n);
    p->Played += n;
  }
  return 0;
}

void Stream_dma_cb(ulong Src, void *pDst, ulong Size, OSMesgQueue *pMq) {
  Stream_dma_req(pDst, Src, Size);
  osSendMesg(pMq, NULL, OS_MESG_BLOCK);
}
