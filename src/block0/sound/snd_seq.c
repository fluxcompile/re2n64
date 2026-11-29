#include "common/common.h"
#include "block0/snd.h"

extern SND_SEQ_SLOT Seq_slot[];

void sndSilence(void); /* silences every voice */
void sndMasterVolume(uchar Vol, ushort Time, uchar Music, uchar Fx);

ulong sndSeqGetValid(ulong Id);

void Snd_seq_vol_apply(short Seq);

short SsIsEos(short Seq, short Sep);

void SsSeqPause(short Seq);

void SsSeqSetVol(short Seq, short l, short r);

void SsSeqReplay(short Seq);

void Snd_seq_fadeout(short Seq, long a, long Time);
void sndSeqStop(long a);

void sndSeqContinue(ulong Id);

void SsSeqStop(short Seq);

void SsSeqClose(short Seq);

void sndSeqPause(ulong Id);
void sndSeqVolume(uchar Vol, ushort Time, ulong Id, uchar Mode);

#define SEQ_PART(Seq, i) ((SND_SEQ_SLOT *)((Seq) * 60 + (i) * 4 + (char *)Seq_slot))

void Snd_master_vol_set(short v, short b);

void SsUtAllKeyOff(short mode) {
  sndSilence();
}

void SsSeqClose(short Seq) {
  long i;
  SND_SEQ_SLOT *q;

  if (!Seq_slot[Seq].State) {
    return;
  }
  for (i = 0; i < 4; i++) {
    q = SEQ_PART(Seq, i);
    if (!q->Part_used[0]) {
      break;
    }
    if ((uchar)sndSeqGetValid(q->Lib_id[0])) {
      sndSeqStop(q->Lib_id[0]);
    }
    q->Lib_id[0] = -1;
  }
  Seq_slot[Seq].State = 0;
}

void SsSeqPlay(short Seq, uchar Mode, short a, short Mute) {
  long i;

  if (!Seq_slot[Seq].State) {
    return;
  }
  if (Seq_slot[Seq].State > 0) {
    for (i = 0; i < 4; i++) {
      if (!Seq_slot[Seq].Part_used[i]) {
        break;
      }
      if (Seq_slot[Seq].Lib_id[i] != -1 && (uchar)sndSeqGetValid(Seq_slot[Seq].Lib_id[i])) {
        sndSeqStop(Seq_slot[Seq].Lib_id[i]);
      }
      Seq_slot[Seq].Lib_id[i] = sndSeqPlay(Seq_slot[Seq].Desc.Pkt, Seq_slot[Seq].Desc.Tone[i],
                              Seq_slot[Seq].Part_used[i], 0);
      Seq_slot[Seq].State = -2;
      if (Mute) {
        Seq_slot[Seq].Part_vol[i] = 0;
      } else {
        Seq_slot[Seq].Part_vol[i] = 0x7f;
      }
    }
    Snd_seq_vol_apply(Seq);
  }
  i = 0;
  if (Mode == 0) {
    while (i < 4) {
      if (!Seq_slot[Seq].Part_used[i]) {
        break;
      }
      if (Seq_slot[Seq].State == -2 && (uchar)sndSeqGetValid(Seq_slot[Seq].Lib_id[i])) {
        sndSeqPause(Seq_slot[Seq].Lib_id[i]);
      }
      i++;
    }
    Seq_slot[Seq].State = -1;
  } else if (Mode == 1) {
    while (i < 4) {
      if (!Seq_slot[Seq].Part_used[i]) {
        break;
      }
      if (Seq_slot[Seq].State == -1 && (uchar)sndSeqGetValid(Seq_slot[Seq].Lib_id[i])) {
        sndSeqContinue(Seq_slot[Seq].Lib_id[i]);
      }
      i++;
    }
    Seq_slot[Seq].State = -2;
  }
}

void Snd_seq_fadeout(short Seq, long a, long Time) {
  long i;
  SND_SEQ_SLOT *q;

  if (!Seq_slot[Seq].State) {
    return;
  }
  i = 0;
  Time <<= 4;
  while (i < 4) {
    q = SEQ_PART(Seq, i);
    if (!q->Part_used[0]) {
      return;
    }
    if ((uchar)sndSeqGetValid(q->Lib_id[0])) {
      sndSeqVolume(0, Time, q->Lib_id[0], 1);
      Seq_slot[Seq].State = 1;
    }
    i++;
  }
}

void SsSeqReplay(short Seq) {
  long i;
  SND_SEQ_SLOT *q;

  if (!Seq_slot[Seq].State) {
    return;
  }
  i = 0;
  if (Seq_slot[Seq].State == -1) {
    while (i < 4) {
      q = SEQ_PART(Seq, i);
      if (!q->Part_used[0]) {
        break;
      }
      if ((uchar)sndSeqGetValid(q->Lib_id[0])) {
        sndSeqContinue(q->Lib_id[0]);
      }
      i++;
    }
  }
  Seq_slot[Seq].State = -2;
}

void SsSeqStop(short Seq) {
  long i;
  SND_SEQ_SLOT *q;

  if (!Seq_slot[Seq].State) {
    return;
  }
  for (i = 0; i < 4; i++) {
    q = SEQ_PART(Seq, i);
    if (!q->Part_used[0]) {
      break;
    }
    if ((uchar)sndSeqGetValid(q->Lib_id[0])) {
      sndSeqStop(q->Lib_id[0]);
    }
    q->Lib_id[0] = -1;
  }
  Seq_slot[Seq].State = 1;
}

void SsSeqPause(short Seq) {
  long i;
  SND_SEQ_SLOT *q;

  if (!Seq_slot[Seq].State) {
    return;
  }
  for (i = 0; i < 4; i++) {
    q = SEQ_PART(Seq, i);
    if (!q->Part_used[0]) {
      return;
    }
    if (Seq_slot[Seq].State == -2 && (uchar)sndSeqGetValid(q->Lib_id[0])) {
      sndSeqPause(q->Lib_id[0]);
    }
    Seq_slot[Seq].State = -1;
  }
}

void Snd_seq_vol_apply(short Seq) {
  long i;
  long n;
  SND_SEQ_SLOT *q;
  ulong v;

  if (!Seq_slot[Seq].State) {
    return;
  }
  n = Seq * 60;
  i = 0;
  while (i < 4) {
    q = (SND_SEQ_SLOT *)(n + i * 4 + (char *)Seq_slot);
    if (!q->Part_used[0]) {
      return;
    }
    v = (ulong)((ushort)Seq_slot[Seq].Vol_r * ((SND_SEQ_SLOT *)(i + n + (char *)Seq_slot))->Part_vol[0]) >> 7;
    if ((uchar)sndSeqGetValid(q->Lib_id[0])) {
      sndSeqVolume(v, 0, q->Lib_id[0], 0);
    }
    i++;
  }
}

void SsSeqSetVol(short Seq, short l, short r) {
  if (Seq_slot[Seq].State) {
    Seq_slot[Seq].Vol_l = Seq_slot[Seq].Vol_r = (l + r) >> 1;
    Snd_seq_vol_apply(Seq);
  }
}

void Snd_master_vol_set(short v, short b) {
  sndMasterVolume(Volume_Se * v >> 7, 0, 0, 1);
  sndMasterVolume(Volume_Bgm * v >> 7, 0, 1, 0);
}

short SsIsEos(short Seq, short Sep) {
  SND_SEQ_SLOT *pTbl = Seq_slot;
  SND_SEQ_SLOT *p = &pTbl[Seq];

  if (!p->State) {
    return 0;
  }
  return (uchar)sndSeqGetValid(p->Lib_id[0]);
}
