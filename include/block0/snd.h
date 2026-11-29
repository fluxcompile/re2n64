#ifndef BLOCK0_SND_H
#define BLOCK0_SND_H

typedef struct {
  ushort Pkt;
  ushort Tone[4];
  ushort File[4];
} SND_SEQ_DESC;

typedef struct {
  short Vol_l;
  short Vol_r;
  ulong Lib_id[4];
  ulong Part_used[4];
  uchar Part_vol[4];
  char State;
  SND_SEQ_DESC Desc;
} SND_SEQ_SLOT;

#endif
