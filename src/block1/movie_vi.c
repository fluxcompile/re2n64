#include "common/common.h"
#include "block1/mpeg2dec.h"
#include <PR/os_vi.h>

extern volatile long Se_handle;
extern volatile long Se_handle_old;
extern volatile long Bgm_handle;
extern long osTvType;
extern OSViMode Vi_mode_req;
extern OSViMode Vi_mode_cur;
extern void *pMovie_pad;
extern volatile long Se_cue;
extern volatile long Bgm_cue;
extern volatile long Part_no;
extern long View_bak;
extern long Fb_side_cleared[2];
extern void *pZbuf;
extern long Fb_cur;
extern ulong Fb_shown_addr;
extern long Movie_disp_state;

void osViSetMode(OSViMode *Mode);
void osViSetSpecialFeatures(ulong Func);
void *Pad_cont_get(void *a, long b);
void View_set(long a);
void Movie_disp_init(void);
void Movie_end(void);
void Movie_part_open(long File);
void Movie_part_play(long Mode, ulong a, ulong b);

typedef struct {
  ulong Size;
  ulong *Buf;
  ulong Tail;
  ulong Head;
} RING;

void Pad_buf_update(void *a);

void Movie_vi_mode_make(ulong Width, ulong Height) {
  OSViMode Mode;

  Mode = *(osTvType == 2 ? &osViModeMpalLpn2 : &osViModeNtscLpn2);
  Mode.comRegs.width = 264;
  Mode.fldRegs[0].origin = 0x838;
  Mode.fldRegs[1].origin = 0x418;
  Mode.comRegs.xScale = 0x1A6;
  Mode.fldRegs[0].yScale = 0x300;
  Mode.fldRegs[1].yScale = 0x300;
  Mode.comRegs.hStart = 0x6802F0;
  Mode.fldRegs[0].vStart = 0x7301AD;
  Mode.fldRegs[1].vStart = 0x7501AF;
  Vi_mode_req = Mode;
}

void Movie_vi_mode_set(void) {
  Movie_vi_mode_make(Movie_tbl[Movie_playing].Stride, Movie_tbl[Movie_playing].Buf_height);
  Vi_mode_cur = Vi_mode_req;
  osViSetMode(&Vi_mode_cur);
  osViSetSpecialFeatures(2);
  osViSetSpecialFeatures(8);
  osViSetSpecialFeatures(0x20);
  osViSetSpecialFeatures(0x40);
}

static __inline__ ulong Count(RING *r) {
  if (r->Head == r->Tail) return 0;
  if (r->Tail < r->Head) return r->Head - r->Tail;
  return r->Size - (r->Tail - r->Head);
}
static __inline__ ulong *Peek(RING *r, ulong i) {
  ulong k;
  if (Count(r) < i) return 0;
  k = i + 1;
  k = r->Head < k ? r->Size - (k - r->Head) : r->Head - k;
  return &r->Buf[k];
}
static __inline__ ulong Flag(ulong *p, ushort m) {
  if (p != 0) return ((ushort *)p)[1] & m;
  return 0;
}
void Movie_pad_open(void) {
  pMovie_pad = Pad_cont_get(Pad_ring, 0);
}

ulong Movie_pad_count(void) {
  RING *r;
  ulong i;
  ushort m;

  Pad_buf_update(Pad_ring);
  r = *(RING **)pMovie_pad;
  m = 0x1000;
  i = 0;
  while (Flag(Peek(r, i), m)) {
    i++;
  }
  return i;
}

void Movie_play(void) {
  long Missing;
  long Last;
  long Mode;
  long More;
  long Idx;

  View_bak = View_get();
  Fb_side_cleared[1] = 0;
  Fb_side_cleared[0] = 0;
  pUnzip_heap = pZbuf;
  Part_no = 0;
  Se_cue = 0;
  Bgm_cue = 0;
  Se_handle = -1;
  Se_handle_old = -1;
  Bgm_handle = -1;
  Fb_shown = Fb_cur != 0;
  Movie_pad_open();
  Movie_disp_init();
  G.System_flg |= SYS_MOVIE_LOAD;
  do {
    Missing = 0;
    if (Movie_tbl[Movie_playing].Part_file[Part_no] == -1 ||
        !File_check(Movie_tbl[Movie_playing].Part_file[Part_no])) {
      Missing = 1;
    }
    if (Missing) {
      Movie_tbl[Movie_playing].Part_file[Part_no] = (Idx = Part_no, 0x9AF);
      Movie_tbl[Movie_playing].Part_wait[Idx] = 0x10;
    }
    Movie_part_open(Movie_tbl[Movie_playing].Part_file[Part_no]);
    if (!Part_no) {
      Mode = 1;
    } else {
      Last = 0;
      if (Movie_tbl[Movie_playing].Part_file[Part_no + 1] == -1 || Part_no + 1 == 40) {
        Last = 1;
      }
      Mode = Last ? 4 : 2;
    }
    Movie_part_play(Mode, Movie_tbl[Movie_playing].Part_wait[Part_no], Movie_tbl[Movie_playing].Part_skip[Part_no]);
    Part_no++;
    More = 0;
    if (!Movie_stop) {
      More = Movie_tbl[Movie_playing].Part_file[Part_no] != -1;
    }
  } while (More);
  Movie_snd_stop();
  Fb_shown_addr = Fb_addr[Fb_shown];
  Movie_end();
  View_set(View_bak);
  Movie_disp_state = 4;
}
