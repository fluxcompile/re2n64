#include "common/common.h"
#include "block1/mpeg2dec.h"

volatile long Part_no = 0;
volatile long Se_cue = 0;
volatile long Bgm_cue = 0;
volatile long Movie_stop = 0;
volatile long Se_handle = 0;
volatile long Se_handle_old = 0;
volatile long Bgm_handle = 0;
long View_bak = 0;
volatile long Fb_side_cleared[2] = {0};
void *pMovie_pad = 0;

extern volatile long Disp_frame;

void Pl_set_packet(ulong No, ulong a, ulong b);
void sndSeqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode);
void sndSeqStop(long a);
void Cd_read_s(ulong a, ulong b);
void voice_stop(long Handle);
void sndSilence(void);
long voice_start(long No, ulong Bank, ulong Pri, uchar Vol, ulong a, ulong b, ulong c);

/* loads the movie's sound bank and starts its sequence at the BGM volume */
long Movie_bgm_play(File, No, Bank)
ulong File;
ushort No;
ushort Bank;
{
  long Handle;

  File_read(File, (ulong)(pWork_buf->Scr + 0x7) & ~7, 0, 0);
  Pl_set_packet(No, 8, 1);
  Handle = sndSeqPlay(No, Bank, (ulong)(pWork_buf->Scr + 0x7) & ~7, 0);
  sndSeqVolume((ulong)(Volume_Bgm * 127) / 100, 0, Handle, 0);
  return Handle;
}

void Movie_bgm_stop(long Handle) {
  sndSeqStop(Handle);
  Cd_read_s(8, 1);
}

void Movie_cue_set(void) {
  long Handle;

  if ((Disp_frame & ~1) == Movie_tbl[Movie_playing].Se_time[Se_cue]) {
    if (Se_handle_old != -1) {
      voice_stop(Se_handle_old);
    }
    Handle = voice_start(Movie_tbl[Movie_playing].Se_no[Se_cue], Movie_tbl[Movie_playing].Se_bank,
                             0x7F, (ulong)(Movie_tbl[Movie_playing].Se_vol * Volume_Bgm) / 100, 0x3F, 0x3F,
                         0);
    Se_handle_old = Se_handle;
    Se_handle = Handle;
    Se_cue++;
  }
  if ((Disp_frame & ~1) == Movie_tbl[Movie_playing].Bgm_time[Bgm_cue]) {
    if (Bgm_handle != -1) {
      Movie_bgm_stop(Bgm_handle);
    }
    Bgm_handle = Movie_bgm_play(Movie_tbl[Movie_playing].Bgm_file[Bgm_cue], Movie_tbl[Movie_playing].Bgm_no[Bgm_cue],
                               Movie_tbl[Movie_playing].Bgm_bank[Bgm_cue]);
    Bgm_cue++;
  }
}

void Movie_snd_stop(void) {
  if (Se_handle != -1) {
    voice_stop(Se_handle);
    Se_handle = -1;
  }
  if (Se_handle_old != -1) {
    voice_stop(Se_handle_old);
    Se_handle_old = -1;
  }
  if (Bgm_handle != -1) {
    Movie_bgm_stop(Bgm_handle);
    Bgm_handle = -1;
  }
  if (Movie_tbl[Movie_playing].Id == 3) {
    sndSilence();
  }
}
