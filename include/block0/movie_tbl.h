#ifndef BLOCK0_MOVIE_TBL_H
#define BLOCK0_MOVIE_TBL_H

typedef struct {
  ushort Id;
  ushort Attr;
  ushort Width;
  ushort Height;
  ushort Stride;
  ushort Buf_height;
  short Part_file[40]; /* the movie's parts, -1 after the last */
  uchar Part_skip[40];
  uchar Part_wait[40];
  ushort Se_bank; /* the movie's sound bank */
  ushort Se_vol;
  ushort unk_B0;
  short Se_no[16];   /* each sound cue's sound */
  short Se_time[16]; /* the frame each sound cue plays on */
  short Bgm_file[4];
  short Bgm_time[4]; /* the frame each BGM cue starts on */
  short Bgm_bank[4];
  short Bgm_no[4];
} MOVIE_SCREEN; /* an entry of block 0's 0x112-byte movie table */

#endif
