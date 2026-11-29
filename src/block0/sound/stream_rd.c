#include "common/common.h"
#include "common/ultra.h"
#include "block0/stream.h"

void Stream_rd_stop(STREAM_RD *p);
long Mort_decode_frame(STREAM_RD *p, short *pOut);
void Stream_rd_start(STREAM_RD *p);

void Stream_rd_init(STREAM_RD *p, ulong Rom, void *pBuf, ulong Size, void (*Func)()) {
  bzero(p, 0x190);
  p->Dec.nrp = 40;
  p->Rom = Rom;
  p->pBuf = pBuf;
  p->Buf_size = Size;
  p->Left = 0;
  p->Func = Func;
  osCreateMesgQueue(&p->Mq, p->Mesg, 1);
  if ((Rom == 0) | (Func == 0)) {
    p->State = 0;
  } else {
    p->State = 1;
  }
  p->Reading = 0;
  p->Rate = 0;
  p->Words_left = 0;
  p->Blocks = 0;
  p->Bitpos = 0;
  p->Rom_pos = 0;
  p->Dec_byte = 0;
  p->Wr_pos = 0;
  p->Rd_pos = 0;
  p->Frames_per_step = 2;
}

void Stream_rd_step(STREAM_RD *p) {
  long Frames = p->Frames_per_step;
  long n;
  ushort b;

  if (p->Reading) {
    if (osRecvMesg(&p->Mq, NULL, OS_MESG_NOBLOCK) >= 0) {
      if (p->Rom_pos == 0) {
        p->Bitpos = 0x60;
        p->Blocks = *(ushort *)&p->Data[4];
        p->Rate = *(ulong *)&p->Data[4];
        p->Words_left = *(ulong *)&p->Data[8] & 0xFFFFFF;
      }
      p->Rom_pos += 0x400;
      if (p->Words_left > 0x100) {
        p->Words_left -= 0x100;
      } else {
        p->Words_left = 0;
      }
      p->Reading = 0;
    }
  }
  if (!p->Reading) {
    if ((p->State == 1 || p->State == 2 || p->State == 3) && p->Rom_pos - p->Dec_byte <= 0xC00) {
      if (p->Rom_pos == 0) {
        n = 0x400;
      } else if (p->Words_left <= 0x100) {
        n = p->Words_left * 4;
      } else {
        n = 0x400;
      }
      if (n > 0) {
        p->Reading = 1;
        p->Func(p->Rom + p->Rom_pos, &p->Data[p->Rom_pos & 0xFF8], n, &p->Mq);
      }
    }
  }
  while (p->Wr_pos - p->Rd_pos < p->Buf_size - 160) {
    if (p->State != 1 && p->Blocks == 0) {
      break;
    }
    if (p->Rom_pos == 0 || p->Words_left != 0) {
      if (p->Rom_pos - p->Dec_byte < 0x25) {
        break;
      }
    }
    if (Frames <= 0) {
      break;
    }
    Mort_decode_frame(p, (short *)((uchar *)p->pBuf + (p->Wr_pos % p->Buf_size) / 4 * 8));
    b = --p->Blocks;
    p->Dec_byte = ((ulong)p->Bitpos >> 3) & ~3;
    p->Wr_pos += 160;
    if (b == 0) {
      p->Left = p->Buf_size;
    }
    Frames--;
  }
  if ((p->State == 3 || p->State == 4) && p->Blocks == 0) {
    while (p->Wr_pos - p->Rd_pos < p->Buf_size - 160 && Frames > 0) {
      bzero((uchar *)p->pBuf + (p->Wr_pos % p->Buf_size) / 4 * 8, 320);
      Frames--;
      p->Wr_pos += 160;
    }
  }
  if (p->State == 1 && p->Wr_pos - p->Rd_pos >= p->Buf_size - 320) {
    p->State = 2;
  }
}

static inline ulong Rd_min(ulong a, ulong b) {
  if (a < b) {
    return a;
  }
  return b;
}

ulong Stream_rd_take(STREAM_RD *p, ulong n) {
  ulong Avail;
  ulong r;

  if (p->State != 3) {
    r = 0;
    goto end;
  }
  if (p->Left > 0) {
    p->Left -= n;
    if (p->Left <= 0) {
      p->State = 4;
      p->Left = 0;
    }
  }
  Avail = Rd_min(n, p->Wr_pos - p->Rd_pos);
  p->Rd_pos += Avail;
  r = Avail;
end:
  return r;
}

void Stream_rd_start(STREAM_RD *p) {
  if (p->State == 2) {
    p->State = 3;
  }
}

void Stream_rd_stop(STREAM_RD *p) {
  p->State = 4;
}
