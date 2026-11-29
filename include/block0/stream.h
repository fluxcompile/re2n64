#ifndef BLOCK0_STREAM_H
#define BLOCK0_STREAM_H

typedef struct {
  short dp0[160];
  long v[8];
  uchar unk_160[4];
  short msr;
  short nrp;
  short LARpp[2][8];
  short j;
  short Speech_left;
  short Silence_left;
  short unk_18e;
} MORT_STATE;

typedef struct {
  MORT_STATE Dec;
  void (*Func)();
  ulong Rom;
  void *pBuf;
  ulong Buf_size;
  uchar Data[0x1000];
  ushort Blocks;
  ushort Rate;
  ulong Words_left;
  long Left;
  OSMesgQueue Mq;
  OSMesg Mesg[1];
  long Bitpos;
  ulong Dec_byte;
  ulong Rom_pos;
  ulong Rd_pos;
  ulong Wr_pos;
  uchar Reading;
  uchar State;
  uchar Frames_per_step;
  uchar unk_11df;
} STREAM_RD;

#endif
