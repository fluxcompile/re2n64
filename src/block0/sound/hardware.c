#include "common/common.h"
#include "common/ultra.h"
#include <PR/mbi.h>
#include "block0/musyx.h"

typedef struct SND_NODE {
  struct SND_NODE *Next;
  struct SND_NODE *Prev;
  ulong Id;
  ulong Key;
  ulong Len;
  uchar *Buf;
} SND_NODE;

typedef struct SND_BUF {
  struct SND_BUF *Next;
  struct SND_BUF *Prev;
  uchar *Buf;
  ulong Id;
  ushort State;
} SND_BUF;

extern u64 rspbootTextStart[];

extern u64 rspbootTextEnd[];

extern u64 Snd_ucode_text[];

extern u64 Snd_ucode_data[];

ulong Snd_dcache_create(ulong a0, ulong a1);

typedef struct {
  uchar Play;
  uchar Hold;
  uchar unk_02[0x20];
  ushort Dcy_time;
  float Sus_level;
  ushort Rel_time;
  uchar unk_2a[0x1E];
  ushort Len;
  float Cur;
  ulong Pos;
  float Target;
  float Start;
  uchar State;
} SND_ENV;

typedef struct {
  short *Buf;
  ulong Len;
  ushort Num;
  ushort Out;
  ulong Tap[8];
  ushort Gain[8];
  ushort unk_3c[2];
  short Coef[4];
} SND_RVB;

typedef struct {
  uchar *pBuf[2];
  ushort Len[2];
} SND_SPAN;

void snd_buf_init(long n);

void Sample_cache_init(ushort n);

void bzero(void *p, int n);

long osAiSetNextBuffer(void *p, ulong n);

typedef struct {
  uchar Play;
  uchar Hold;
  uchar unk_02[2];
  ushort Pitch;
  double Pos;
  uchar unk_10[0x20];
  ulong Len;
  ulong Loop_pos;
  ulong Loop_len;
  ulong Tail;
} SND_SMP;

double Snd_dtrunc(double x);
void snd_audio_task_start(void);
void Voice_pos_step(SND_SMP *v, ushort Time);
uchar *snd_buf_get(ulong Id);
void snd_env_step(SND_ENV *e, ushort Time, uchar *pOn);
void snd_frame_setup(ushort Frames, ulong Rate, uchar Mode);
void Snd_thread(void *p);
void Snd_reverb_set(SND_RVB_CFG *c);
SND_NODE *Sample_cache_alloc(ulong Key);
void Sample_cache_find(SND_SPAN *pOut, ulong Addr, ulong Len, ulong Key);

typedef struct {
  uchar Play;
  uchar Hold;
  ushort Flags;
  ushort Pitch;
  double Pos;
  ulong Pos_cur;
  long Pos_prev;
  short Vol[4];
  uchar unk_20[0xc];
  ulong Base;
  ulong End;
  ulong Loop;
  ulong Loop_len;
  ulong Tail;
  short Vol_tgt[4];
  uchar unk_48[4];
  float Scale;
  uchar unk_50[0xd];
  uchar Fmt;
  uchar unk_5e[2];
  uchar Ch;
} SND_VCE;

typedef struct {
  long Vol[4];
  long Step[4];
  ushort Frac;
  ushort Pitch;
  SND_SPAN Span[2];
  uchar Blocks[2];
  uchar Sub[2];
  union {
    ulong Book;
    ushort Len[2];
  } Src;
  ulong pOut;
  ushort End;
  ushort Loop;
  ushort unk_4c;
  ushort Start;
} SND_ENT;

typedef struct {
  ushort n;
  ushort Rvb_pos;
  ulong Reset_mask;
  void *pState;
  long pReverb;
  SND_ENT Ent[32];
} SND_FRAME;
void Voice_frame(SND_VCE *p, ushort Ofs, uchar Ch);

typedef struct {
  uchar Play;
  uchar Hold;
  ushort Flags;
  short Pitch;
  double Pos;
  ulong Pos_cur;
  long Pos_prev;
  short Vol[4];
  ushort Atk_time;
  ushort Dcy_time;
  float Sus_level;
  ushort Rel_time;
  ulong Base;
  ulong End;
  ulong Loop;
  ulong Loop_len;
  ulong Tail;
  short Vol_tgt[4];
  ushort Len;
  float Env;
  float Env_pos;
  float Target;
  float Start;
  uchar State;
  uchar Fmt;
  uchar unk_5e[2];
  uchar Ch;
  uchar Brk;
} SND_VOICE;

void salCalcVolume(short *, short *, long, long, long, short *, long, short *);

void Snd_drv_setup(long *, ushort, ushort, uchar);

void drv_mesg_init(void);

void Snd_drv_frame(void);

void drv_yield(void);

extern void (*pStream_read_func)(void);

extern void (*pStream_frame_func)(void);

extern ulong synthNumSamples;

extern SND_PLAYBACKINFO synthPbInfo;

static const uchar Snd_mixer_name[] = "N64 RSP mixer V1.1";

void s3dHandle(void);

void seqHandle(void);

void synthHandle(void);

void stream_slots_update(void);

void stream_refill(void);

void Snd_drv_unlock(void);

void Voice_tbl_init(ushort n, ulong Rate);
void Snd_drv_subframe(void *Arg0, ushort Arg1);
void Voice_pos_save(void);
void Snd_drv_setup(long *pFreq, ushort a, ushort b, uchar Mode);
void Snd_drv_lock(void);

ushort Sample_cache_blocks[6] = {3, 4, 8, 12, 16, 0};
long hwIrqLevel = 0;
ulong func_80135CB0_code[9] __asm__("Snd_dcache_create") = {
  0x00041025, 0x24420010, 0x0045082B, 0x1420FFFD,
  0xBC4DFFF0, 0x03E00008, 0x00000000, 0x47112010,
  0x20011234
};
OSTask Audio_task BSS = {0};
OSThread Snd_os_thread BSS = {0};
void *pSnd_thread_stack BSS = {0};
uchar D_80143E54[0xC] BSS = {0};
OSMesgQueue Snd_thread_mq BSS = {0};
uchar D_80143E78[0x8] BSS = {0};
OSMesg Snd_thread_msg[4] BSS = {0};
uchar Snd_ai_msg BSS = {0};
uchar D_80143E91 BSS = {0};
ushort D_80143E92 BSS = {0};
uchar D_80143E94[0xC] BSS = {0};
uchar *Snd_buf[24] BSS = {0};
volatile uchar salAIBufferIndex BSS = {0};
uchar D_80143F01 BSS = {0};
ushort D_80143F02 BSS = {0};
long Snd_out_rate BSS = {0};
uchar Snd_halted BSS = {0};
uchar D_80143F09 BSS = {0};
ushort Snd_buf_num BSS = {0};
SND_VOICE *Hw_voice BSS = {0};
SND_VOICE *Hw_voice_mem BSS = {0};
ushort salNumVoices BSS = {0};
uchar salFrame BSS = {0};
uchar D_80143F17 BSS = {0};
ulong Seq_tick_cnt BSS = {0};
ulong Seq_tick_len BSS = {0};
ushort Snd_frame_samples BSS = {0};
ushort D_80143F22 BSS = {0};
ulong D_80143F24 BSS = {0};
uchar D_80143F28[0x8] BSS = {0};
OSMesgQueue Snd_dma_mq BSS = {0};
OSMesg Snd_dma_msg[1] BSS = {0};
volatile uchar Audio_task_busy BSS = {0};
uchar Audio_task_run BSS = {0};
ushort Snd_frame_max BSS = {0};
SND_FRAME *Snd_frame BSS = {0};
ushort *pSnd_frame_no BSS = {0};
void *Snd_frame_buf[2] BSS = {0};
short Snd_frame_cnt[2] BSS = {0};
void *Snd_state BSS = {0};
SND_RVB *Hw_reverb BSS = {0};
long Hw_reverb_pos BSS = {0};
void *Hw_reverb_buf BSS = {0};
long Hw_reverb_len BSS = {0};
SND_BUF *Snd_buf_nodes BSS = {0};
uchar *Snd_buf_data BSS = {0};
long D_80143F80 BSS = {0};
SND_BUF *pSnd_buf_cache BSS = {0};
SND_BUF *pSnd_buf_free BSS = {0};
uchar *Sample_cache_buf BSS = {0};
SND_NODE *Sample_cache_nodes BSS = {0};
SND_NODE *Sample_cache_head BSS = {0};
SND_NODE *Sample_cache_tail BSS = {0};
SND_NODE *Sample_cache_free BSS = {0};
ushort Snd_buf_fill BSS = {0};
volatile ushort Snd_buf_wait BSS = {0};
uchar D_80143FA4[0xC] BSS = {0};
OSMesgQueue Snd_drv_mq BSS = {0};
OSMesg Snd_drv_msg[1] BSS = {0};
ushort Snd_dma_cnt BSS = {0};
ushort D_80143FCE BSS = {0};
ulong Snd_dma_ptr BSS = {0};
void (*pStream_read_func)(void) BSS = {0};
void (*pStream_frame_func)(void) BSS = {0};
ulong Snd_dma_line BSS = {0};
ulong Snd_frame_ptr BSS = {0};
ulong Snd_frame_line BSS = {0};
uchar Snd_25fps BSS = {0};
uchar D_80143FE9 BSS = {0};
ushort D_80143FEA BSS = {0};
SND_DMA *Snd_dma BSS = {0};
SND_HOOKS salHooks BSS = {0};

void Snd_thread(void *p) {
  OSMesg Msg;
  uchar Done;
  long i;

  Snd_buf_num = Snd_25fps ? 0x18 : 0x10;
  if ((ulong)Snd_out_rate < 0x5623) {
    Snd_buf_num >>= 1;
  }
  Snd_buf[0] = salHooks.Alloc(Snd_buf_num * 0x300, 0x80);
  for (i = 1; i < Snd_buf_num; i++) {
    Snd_buf[i] = Snd_buf[i - 1] + 0x300;
  }
  Done = 0;
  bzero(Snd_buf[0], Snd_buf_num * 0x300);
  osWritebackDCache(Snd_buf[0], Snd_buf_num * 0x300);
  salAIBufferIndex = 0;
  osAiSetNextBuffer(Snd_buf[0], 0x300);
  do {
    osRecvMesg(&Snd_thread_mq, &Msg, OS_MESG_BLOCK);
    if (!Snd_halted) {
      switch (*(uchar *)Msg) {
        case 1:
          salAIBufferIndex = (salAIBufferIndex + 1) % Snd_buf_num;
          osAiSetNextBuffer(Snd_buf[salAIBufferIndex], 0x300);
          break;
        case 0xff:
          Done = 1;
          break;
      }
    }
  } while (!Done);
}

/* sets up the reverb from c and hands it to the driver */
void Snd_reverb_set(SND_RVB_CFG *c) {
  SND_RVB *r;
  ulong n;
  ulong i;

  if (!Hw_reverb_buf) {
    return;
  }
  n = (ulong)(c->Delay * Snd_out_rate) / 1000;
  n = n / 192 * 192 + 192;
  r = salHooks.Alloc(sizeof(SND_RVB), 0);
  r->Buf = Hw_reverb_buf;
  bzero(r->Buf, n * 2);
  osWritebackDCache(r->Buf, n * 2);
  r->Len = n | ((ulong)n >> 31 >> 1);
  r->Out = c->Out << 8;
  r->Num = c->Num;
  for (i = 0; i < c->Num; i++) {
    r->Tap[i] = ((ulong)(Snd_out_rate * c->Tap[i]) / 1000 + 3) & 0xfffc;
    r->Gain[i] = c->Gain[i] << 8;
  }
  if (c->Filter == 1) {
    for (i = 0; i < 4; i++) {
      r->Coef[i] = c->Coef[i];
    }
  } else {
    r->Coef[0] = 0;
    r->Coef[1] = 0;
    r->Coef[2] = 0;
    r->Coef[3] = 0x7fff;
  }
  osWritebackDCache(r, sizeof(SND_RVB));
  hwDisableIrq();
  Hw_reverb_pos = 0;
  Hw_reverb = r;
  hwEnableIrq();
}

void Voice_tbl_init(ushort n, ulong Rate) {
  ushort i;

  salNumVoices = n;
  Hw_voice = Hw_voice_mem = salHooks.Alloc(salNumVoices * sizeof(SND_VOICE), 0);
  salFrame = 0;
  for (i = 0; i < salNumVoices; i++) {
    Hw_voice_mem[i].Play = 0;
    Hw_voice_mem[i].Brk = 0;
    Hw_voice_mem[i].Ch = 0xff;
  }
  if (!Snd_25fps) {
    Snd_frame_max = (ulong)(Rate / 50.0f / 192.0f * 1.2f) + 1;
  } else {
    Snd_frame_max = (ulong)(Rate / 25.0f / 192.0f * 1.2f) + 1;
  }
  Snd_frame_buf[0] = salHooks.Alloc(Snd_frame_max * 0xa10, 0);
  Snd_frame_buf[1] = salHooks.Alloc(Snd_frame_max * 0xa10, 0);
  Snd_frame_cnt[0] = Snd_frame_cnt[1] = 0;
  Snd_state = salHooks.Alloc(0x298, 0);
  bzero(Snd_state, 0x298);
  osWritebackDCache(Snd_state, 0x298);
}

void snd_frame_setup(ushort Frames, ulong Rate, uchar Mode) {
  if (!Snd_25fps) {
    Snd_frame_samples = Frames * ((ushort)(ulong)(Rate / 50.0f * 1.2f / 192.0f) + 1);
  } else {
    Snd_frame_samples = Frames * ((ushort)(ulong)(Rate / 25.0f * 1.2f / 192.0f) + 1);
  }
  D_80143F24 = 784;
  D_80143F24 = Snd_frame_samples * D_80143F24 * 0.9f;
  D_80143F24 = ((D_80143F24 + 63) / 64 * 40 + 15) & 0xfff0;
  Snd_dma = salHooks.Alloc(Snd_frame_samples * 24, 0);
  osCreateMesgQueue(&Snd_dma_mq, Snd_dma_msg, 1);
  Audio_task_busy = 0;
  snd_buf_init(Snd_frame_samples);
  Sample_cache_init(Sample_cache_blocks[Mode] * Frames);
}

void snd_audio_task_start(void) {
  ulong n = *pSnd_frame_no;
  u64 *Data = (u64 *)Snd_frame;

  if (n) {
    Audio_task.t.type = M_AUDTASK;
    Audio_task.t.flags = 0;
    Audio_task.t.ucode_boot = rspbootTextStart;
    Audio_task.t.ucode_boot_size = (uchar *)rspbootTextEnd - (uchar *)rspbootTextStart;
    Audio_task.t.ucode = Snd_ucode_text;
    Audio_task.t.ucode_size = 0x1000;
    Audio_task.t.ucode_data = Snd_ucode_data;
    Audio_task.t.ucode_data_size = 0x800;
    Audio_task.t.data_ptr = Data;
    Audio_task.t.data_size = n;
    osWritebackDCache(Data, n * 0xA10);
    salHooks.Task(&Audio_task);
    Audio_task_run = 1;
  }
}

void snd_env_step(SND_ENV *e, ushort Time, uchar *pOn) {
  ulong Step;
  float f;

  Step = (ulong)(Time * 125 << 8) / Snd_out_rate << 11;
  if (!e->Hold && e->State != 3) {
    e->State = 3;
    e->Target = 0.0f;
    e->Pos = 0;
    e->Start = e->Cur;
    e->Len = e->Rel_time;
  } else if (e->Pos >> 16 >= e->Len) {
    switch (e->State) {
      case 0:
        e->State = 1;
        e->Pos = 0;
        e->Start = 1.0f;
        e->Target = e->Sus_level;
        e->Len = e->Dcy_time;
        break;
      case 1:
        e->State = 2;
        e->Start = e->Sus_level;
        e->Target = e->Sus_level;
        e->Cur = e->Sus_level;
        return;
      case 3:
        *pOn = 0;
        e->Cur = 0.0f;
        return;
    }
  }
  if (e->Len) {
    f = e->Pos / (e->Len * 65536.0f);
  } else {
    f = 1.0f;
  }
  e->Cur = (e->Target - e->Start) * f + e->Start;
  e->Pos += Step;
}

void Voice_pos_step(SND_SMP *v, ushort Time) {
  double d;
  double p;

  d = (double)(v->Pitch * Time) * (1.0 / 4096);
  if (v->Loop_len && (v->Hold || !v->Tail) && (double)(v->Loop_pos + v->Loop_len) >= Snd_dtrunc(v->Pos)) {
    p = (double)(v->Loop_pos + v->Loop_len);
    if (v->Pos + d < p) {
      v->Pos = v->Pos + d;
      return;
    }
    d -= p - v->Pos;
    d -= Snd_dtrunc(d / v->Loop_len) * v->Loop_len;
    v->Pos = v->Loop_pos + d;
    return;
  }
  p = v->Pos + d;
  if (v->Len <= p) {
    p = v->Len - 1;
  }
  v->Pos = p;
}

void snd_buf_init(long n) {
  SND_BUF *p;
  SND_BUF *q;
  uchar *Buf;
  long i;

  Snd_buf_nodes = salHooks.Alloc(n * sizeof(SND_BUF), 0);
  Snd_buf_data = salHooks.Alloc(n << 8, 0);
  osInvalDCache(Snd_buf_data, n << 8);
  p = Snd_buf_nodes;
  Buf = Snd_buf_data;
  pSnd_buf_cache = 0;
  pSnd_buf_free = p;
  p->Buf = Buf;
  p->Prev = NULL;
  i = 1;
  if (i < n) {
    q = p;
    for (; i < n; i++) {
      q[i].Prev = &q[i - 1];
      q[i].Buf = Buf + i * 0x100;
      q[i - 1].Next = &q[i];
    }
  }
  D_80143F80 = 0;
  Snd_buf_nodes[i - 1].Next = NULL;
}

uchar *snd_buf_get(ulong Id) {
  SND_BUF *p;

  for (p = pSnd_buf_cache; p; p = p->Next) {
    if (p->Id == Id) {
      p->State = 2;
      return p->Buf;
    }
  }
  if (pSnd_buf_free) {
    p = pSnd_buf_free;
    pSnd_buf_free = p->Next;
    if (pSnd_buf_free) {
      pSnd_buf_free->Prev = NULL;
    }
    if (pSnd_buf_cache) {
      pSnd_buf_cache->Prev = p;
    }
    p->Next = pSnd_buf_cache;
    pSnd_buf_cache = p;
  } else {
    for (p = pSnd_buf_cache; p; p = p->Next) {
      if (!p->State) {
        break;
      }
    }
  }
  p->State = 2;
  p->Id = Id;
  Snd_dma_ptr += 12;
  Snd_dma_line = Snd_dcache_create(Snd_dma_line, Snd_dma_ptr);
  Snd_dma[Snd_dma_cnt].Src = Id;
  Snd_dma[Snd_dma_cnt].Size = 0x100;
  Snd_dma[Snd_dma_cnt++].pDst = p->Buf;
  return p->Buf;
}

void Sample_cache_init(ushort n) {
  SND_NODE *p;
  uchar *Buf;
  long i;

  Sample_cache_buf = salHooks.Alloc(n * 0x600, 0);
  osInvalDCache(Sample_cache_buf, n * 0x600);
  Sample_cache_nodes = p = salHooks.Alloc(n * sizeof(SND_NODE), 0);
  Buf = Sample_cache_buf;
  Sample_cache_head = NULL;
  Sample_cache_tail = NULL;
  Sample_cache_free = p;
  p->Prev = NULL;
  p->Buf = Buf;
  for (i = 1; i < n; i++) {
    p[i - 1].Next = &p[i];
    p[i].Prev = &p[i - 1];
    p[i].Buf = Buf + i * 0x600;
  }
  Sample_cache_nodes[i - 1].Next = NULL;
}

SND_NODE *Sample_cache_alloc(ulong Key) {
  SND_NODE *p;
  SND_NODE *Tail;

  if (Sample_cache_free != NULL) {
    p = Sample_cache_free;
    if ((Sample_cache_free = p->Next) != NULL) {
      Sample_cache_free->Prev = NULL;
    }
    if (Sample_cache_tail == NULL) {
      if ((p->Next = Sample_cache_head) != NULL) {
        Sample_cache_head->Prev = p;
      }
      Sample_cache_head = p;
      Sample_cache_tail = p;
    } else {
      p->Next = NULL;
      p->Prev = Sample_cache_tail;
      Sample_cache_tail->Next = p;
      Sample_cache_tail = p;
    }
    return p;
  }
  p = Sample_cache_head;
  Tail = Sample_cache_tail;
  p->Next->Prev = NULL;
  Sample_cache_head = p->Next;
  Sample_cache_tail = p;
  Tail->Next = p;
  p->Prev = Tail;
  p->Next = NULL;
  return p;
}

void Sample_cache_find(SND_SPAN *pOut, ulong Addr, ulong Len, ulong Key) {
  SND_NODE *p;
  SND_NODE *pPrev;
  SND_NODE *pTail;
  uchar *Ram[2];
  ulong Size[2];
  ulong Src[2];
  ushort n;
  ulong Part;
  ulong i;
  ulong j;
  ulong Hi;
  ulong Lo;
  ulong Step;

  n = 0;
  Hi = Addr + Len;
  Lo = Addr - 0x600;
  for (p = Sample_cache_tail; p; p = pPrev) {
    pPrev = p->Prev;
    if (p->Key != Key || !(p->Id < Hi) || !(Lo < p->Id)) {
      continue;
    }
    if (p->Len != 0x600 && p->Id + p->Len < Addr + Len) {
      Part = Addr + Len;
      if (Part >= p->Id + 0x600) {
        Part = 0x600 - p->Len;
      } else {
        Part = (Part - (p->Id + p->Len) + 0xff) & ~0xff;
      }
      Snd_dma_ptr += 12;
      Snd_dma_line = Snd_dcache_create(Snd_dma_line, Snd_dma_ptr);
      Snd_dma[Snd_dma_cnt].Src = p->Id + p->Len;
      Snd_dma[Snd_dma_cnt].Size = Part;
      Snd_dma[Snd_dma_cnt++].pDst = p->Buf + p->Len;
      p->Len += Part;
    }
    if (p != Sample_cache_tail) {
      if (p->Next) {
        p->Next->Prev = p->Prev;
      }
      if (p->Prev) {
        p->Prev->Next = p->Next;
      } else {
        Sample_cache_head = p->Next;
      }
      pTail = Sample_cache_tail;
      Sample_cache_tail = p;
      pTail->Next = p;
      p->Prev = pTail;
      p->Next = NULL;
    }
    if (Addr < p->Id) {
      Ram[n] = p->Buf;
      Src[n] = p->Id;
      Size[n] = Len - (p->Id - Addr);
      Len -= Size[n];
      n++;
    } else if (p->Id + p->Len < Addr + Len) {
      Ram[n] = p->Buf + (Addr - p->Id);
      Src[n] = Addr;
      Size[n] = p->Id + p->Len - Addr;
      Len -= Size[n];
      Addr = p->Id + p->Len;
      n++;
    } else {
      Ram[n] = p->Buf + (Addr - p->Id);
      Src[n] = Addr;
      Size[n] = Len;
      Len = 0;
      n++;
      break;
    }
  }
  if (Len) {
    Part = (Addr - Key) % 0x600;
    do {
      p = Sample_cache_alloc(Key);
      p->Key = Key;
      p->Id = Addr - Part;
      if (Len + Part > 0x600) {
        p->Len = 0x600;
        Snd_dma_ptr += 12;
        Snd_dma_line = Snd_dcache_create(Snd_dma_line, Snd_dma_ptr);
        i = n;
        n++;
        Len -= 0x600 - Part;
        Step = Part - 0x600;
        Addr -= Step;
        Snd_dma[Snd_dma_cnt].Src = p->Id;
        Snd_dma[Snd_dma_cnt].Size = 0x600;
        Snd_dma[Snd_dma_cnt++].pDst = p->Buf;
        Ram[i] = p->Buf + Part;
        Src[i] = p->Id + Part;
        Size[i] = 0x600 - Part;
      } else {
        p->Len = (Len + Part + 0xff) & ~0xff;
        Snd_dma_ptr += 12;
        Snd_dma_line = Snd_dcache_create(Snd_dma_line, Snd_dma_ptr);
        j = n;
        n++;
        Snd_dma[Snd_dma_cnt].Src = p->Id;
        Snd_dma[Snd_dma_cnt].Size = p->Len;
        Snd_dma[Snd_dma_cnt++].pDst = p->Buf;
        Ram[j] = p->Buf + Part;
        Src[j] = p->Id + Part;
        Size[j] = Len;
        Len = 0;
      }
      Part = 0;
    } while (Len);
  }
  if (n == 1) {
    pOut->pBuf[0] = Ram[0];
    pOut->Len[0] = Size[0];
    pOut->Len[1] = 0;
  } else if (Src[0] < Src[1]) {
    pOut->pBuf[0] = Ram[0];
    pOut->pBuf[1] = Ram[1];
    pOut->Len[0] = Size[0];
    pOut->Len[1] = Size[1];
  } else {
    pOut->pBuf[0] = Ram[1];
    pOut->pBuf[1] = Ram[0];
    pOut->Len[0] = Size[1];
    pOut->Len[1] = Size[0];
  }
}

void Voice_frame(SND_VCE *p, ushort Ofs, uchar Ch) {
  ulong Src[2];
  ulong Len[2];
  ulong Len6[2];
  uchar Flag;
  SND_ENT *pE;
  ulong Num;
  ulong Pos;
  ulong End;
  ulong Rest;
  ulong Ll;
  ulong L2;
  ulong Lp;
  long Mode;
  ulong Lofs;
  ushort Sub0;
  ushort Sub1;
  ulong Frac;
  double D;

  pE = &Snd_frame[*pSnd_frame_no].Ent[Snd_frame[*pSnd_frame_no].n];
  Snd_frame_ptr += 0x50;
  Snd_frame_line = Snd_dcache_create(Snd_frame_line, Snd_frame_ptr);
  Num = (ulong)(p->Pitch * 192 + 0xfff) >> 12;
  D = Snd_dtrunc(p->Pos);
  Num += 6;
  Pos = D;
  Flag = 2;
  L2 = p->Loop_len;
  Lp = ((volatile SND_VCE *)p)->Loop;
  Ll = L2 | ((ulong)L2 >> 31 >> 1);
  do { End = Lp + L2; } while (0);
  if (Ll && (p->Hold || !p->Tail) && !(End < Pos)) {
    if (!(End < Pos + Num)) {
      goto single;
    }
    if (!(p->Loop < Pos)) {
      Src[0] = Pos;
      Len[0] = p->Loop - Pos + p->Loop_len;
      Len[1] = 0;
      Mode = p->Loop - Pos;
      Lofs = 0;
    } else {
      Rest = Num - (End - Pos);
      if (Ll < Rest || !(Rest < Pos - p->Loop)) {
        Lofs = Pos - p->Loop;
        Src[0] = p->Loop;
        Mode = 0;
        Len[0] = p->Loop_len;
        Len[1] = 0;
      } else {
        Lofs = 0;
        Mode = Lofs;
        Src[0] = Pos;
        Len[0] = End - Pos;
        Src[1] = p->Loop;
        Len[1] = Rest - 6;
      }
    }
  } else if (!(Pos + Num < p->End)) {
    Lofs = 0;
    Src[0] = Pos;
    Mode = -2;
    Len[0] = p->End - Pos + 0x20;
    Len[1] = 0;
    Flag = 0;
  } else {
  single:
    Lofs = 0;
    Mode = -1;
    Src[0] = Pos;
    Len[0] = Num - 6;
    Len[1] = 0;
  }
  Len6[0] = Len[0] + 6;
  if (Len[1]) {
    Len6[1] = Len[1] + 6;
  }
  if (p->Flags & 1) {
    switch (p->Fmt) {
      case 3:
          if (Len[1]) {
            Sub1 = (uchar)(Src[1] & 0x3f);
            Sample_cache_find(&pE->Span[1], p->Base + 0x100 + (Src[1] >> 6) * 40,
                          ((((Len6[1] + (Sub1 & 0x1f) + 0x1f) >> 5) + (Sub1 >> 5) + 1) >> 1) * 40, p->Base + 0x100);
            pE->Sub[1] = Sub1;
            Sub1 &= 0x1f;
            pE->Blocks[1] = (Sub1 + Len6[1] + 0x1f) >> 5;
          } else {
            pE->Span[1].pBuf[0] = 0;
            pE->Blocks[1] = 0;
          }
          Sub0 = (uchar)(Src[0] & 0x3f);
          Sample_cache_find(&pE->Span[0], p->Base + 0x100 + (Src[0] >> 6) * 40,
                        ((((Len6[0] + (Sub0 & 0x1f) + 0x1f) >> 5) + (Sub0 >> 5) + 1) >> 1) * 40, p->Base + 0x100);
          pE->Src.Book = (ulong)snd_buf_get(p->Base);
          goto tail3;
      case 0:
          if (Len[1]) {
            Sub1 = (uchar)(Src[1] & 3);
            Sample_cache_find(&pE->Span[1], p->Base + (Src[1] & 0xfffc) * 2, ((Sub1 + Len6[1] + 3) & 0xfffc) * 2,
                              p->Base);
            pE->Src.Len[1] = Len6[1];
            pE->Sub[1] = Sub1;
          } else {
            pE->Span[1].pBuf[0] = 0;
            pE->Src.Len[1] = 0;
          }
          Sub0 = (uchar)(Src[0] & 3);
          Sample_cache_find(&pE->Span[0], p->Base + (Src[0] & 0xfffc) * 2, ((Sub0 + Len6[0] + 3) & 0xfffc) * 2,
                            p->Base);
          goto tail0;
    }
  } else {
    switch (p->Fmt) {
      case 3:
          if (Len[1]) {
            Sub1 = (uchar)(Src[1] & 0x3f);
            pE->Span[1].pBuf[0] = (uchar *)(p->Base + 0x100 + (Src[1] >> 6) * 40);
            pE->Span[1].Len[0] = ((((Len6[1] + (Sub1 & 0x1f) + 0x1f) >> 5) + (Sub1 >> 5) + 1) >> 1) * 40;
            pE->Span[1].Len[1] = 0;
            pE->Sub[1] = Sub1;
            Sub1 &= 0x1f;
            pE->Blocks[1] = (Sub1 + Len6[1] + 0x1f) >> 5;
          } else {
            pE->Span[1].pBuf[0] = 0;
            pE->Blocks[1] = 0;
          }
          Sub0 = (uchar)(Src[0] & 0x3f);
          pE->Span[0].pBuf[0] = (uchar *)(p->Base + 0x100 + (Src[0] >> 6) * 40);
          pE->Span[0].Len[0] = ((((Len6[0] + (Sub0 & 0x1f) + 0x1f) >> 5) + (Sub0 >> 5) + 1) >> 1) * 40;
          pE->Span[0].Len[1] = 0;
          pE->Src.Book = p->Base;
        tail3:
          pE->Sub[0] = Sub0;
          Sub0 &= 0x1f;
          pE->Blocks[0] = (Sub0 + Len6[0] + 0x1f) >> 5;
        break;
      case 0:
          if (Len[1]) {
            Sub1 = (uchar)(Src[1] & 3);
            pE->Span[1].pBuf[0] = (uchar *)(p->Base + (Src[1] & 0xfffc) * 2);
            pE->Span[1].Len[0] = ((Sub1 + Len6[1] + 3) & 0xfffc) * 2;
            pE->Span[1].Len[1] = 0;
            pE->Src.Len[1] = Len6[1];
            pE->Sub[1] = Sub1;
          } else {
            pE->Span[1].pBuf[0] = 0;
            pE->Src.Len[1] = 0;
          }
          Sub0 = (uchar)(Src[0] & 3);
          pE->Span[0].pBuf[0] = (uchar *)(p->Base + (Src[0] & 0xfffc) * 2);
          pE->Span[0].Len[0] = ((Sub0 + Len6[0] + 3) & 0xfffc) * 2;
          pE->Span[0].Len[1] = 0;
        tail0:
          pE->Src.Len[0] = Len6[0];
          pE->Blocks[0] = 0;
          pE->Sub[0] = Sub0;
        break;
    }
  }
  pE->Start = Lofs;
  if (Mode == -1) {
    pE->End = 0x4000;
  } else if (Mode == -2) {
    pE->End = Sub0 + Len[0];
    pE->Loop = Sub0 + Len[0] - 0x20;
  } else {
    pE->End = Sub0 + Len[0];
    if (pE->Span[1].pBuf[0]) {
      pE->Loop = (Sub1 + Mode) | 0x8000;
    } else {
      pE->Loop = Sub0 + Mode;
    }
  }
  p->Ch = Ch;
  snd_env_step((SND_ENV *)p, 0xc0, &Flag);
  if (p->Play == 1) {
    pE->Vol[0] = (p->Vol[0] = p->Vol_tgt[0] * p->Scale) << 16;
    pE->Vol[1] = (p->Vol[1] = p->Vol_tgt[1] * p->Scale) << 16;
    pE->Vol[2] = (p->Vol[2] = p->Vol_tgt[2] * p->Scale) << 16;
    pE->Vol[3] = (p->Vol[3] = p->Vol_tgt[3] * p->Scale) << 16;
    pE->Step[3] = 0;
    pE->Step[2] = 0;
    pE->Step[1] = 0;
    pE->Step[0] = 0;
  } else {
    pE->Vol[0] = p->Vol[0] << 16;
    pE->Vol[1] = p->Vol[1] << 16;
    pE->Vol[2] = p->Vol[2] << 16;
    pE->Vol[3] = p->Vol[3] << 16;
    pE->Step[0] = (((p->Vol[0] = p->Vol_tgt[0] * p->Scale) << 16) - pE->Vol[0]) / 192;
    pE->Step[1] = (((p->Vol[1] = p->Vol_tgt[1] * p->Scale) << 16) - pE->Vol[1]) / 192;
    pE->Step[2] = (((p->Vol[2] = p->Vol_tgt[2] * p->Scale) << 16) - pE->Vol[2]) / 192;
    pE->Step[3] = (((p->Vol[3] = p->Vol_tgt[3] * p->Scale) << 16) - pE->Vol[3]) / 192;
  }
  pE->Pitch = p->Pitch;
  Frac = (p->Pos - Snd_dtrunc(p->Pos)) * 65536.0;
  pE->Frac = Frac;
  pE->unk_4c = Frac + (p->Pitch << 4) * Len6[0];
  pE->pOut = 0;
  Snd_frame[*pSnd_frame_no].n++;
  Voice_pos_step((SND_SMP *)p, 0xc0);
  p->Play = Flag;
}

void Snd_drv_subframe(void *Arg0, ushort Arg1) {
  ushort i;
  uchar n;
  ulong Mask;
  SND_FRAME *pF;

  n = 0;
  i = 0;
  Mask = 0;
  for (; i < salNumVoices; i++) {
    if (Hw_voice[i].Brk) {
      Hw_voice[i].Brk = 0;
      Mask |= 1 << Hw_voice[i].Ch;
    }
    if (Hw_voice[i].Play) {
      Voice_frame((SND_VCE *)&Hw_voice[i], Arg1, n);
      n++;
    }
  }
  if (!Snd_frame[*pSnd_frame_no].n) {
    Snd_frame[*pSnd_frame_no].Ent[0].Span[0].Len[0] = 0;
    pF = (SND_FRAME *)(*pSnd_frame_no * sizeof(SND_FRAME) + (ulong)Snd_frame);
  } else {
    pF = (SND_FRAME *)((uchar *)&Snd_frame[*pSnd_frame_no] + (Snd_frame[*pSnd_frame_no].n - 1) * 0x50);
  }
  *(void **)&pF->Ent[0].pOut = Arg0;
  Snd_frame[*pSnd_frame_no].pState = Snd_state;
  Snd_frame[*pSnd_frame_no].Reset_mask = Mask;
  Snd_frame[*pSnd_frame_no].pReverb = (long)Hw_reverb;
  if (Hw_reverb) {
    Snd_frame[*pSnd_frame_no].Rvb_pos = Hw_reverb_pos / 192;
    Hw_reverb_pos += 0xc0;
    if (Hw_reverb_pos == ((long *)Hw_reverb)[1]) {
      Hw_reverb_pos = 0;
    }
  }
  (*pSnd_frame_no)++;
  if (*pSnd_frame_no < Snd_frame_max) {
    Snd_frame_line = ((ulong)&Snd_frame[*pSnd_frame_no] + 0x10) & ~0xf;
    Snd_frame_ptr = (ulong)&Snd_frame[*pSnd_frame_no] + 0x10;
    Snd_frame[*pSnd_frame_no].n = 0;
  }
}

void Voice_pos_save(void) {
  long i;

  for (i = 0; i < salNumVoices; i++) {
    if (Hw_voice[i].Play) {
      Hw_voice[i].Pos_prev = Hw_voice[i].Pos_cur;
      Hw_voice[i].Pos_cur = Hw_voice[i].Pos;
    }
  }
}

/* shut the driver down: as snd_drv_stop, then end the sound thread (0xFF) and free its
   buffers and stack */

void Snd_drv_frame(void) {
  OSIntMask Mask;
  long end;
  ushort i;
  ushort n;
  ushort off;
  SND_BUF *p;
  uchar k;
  ulong fn;
  ulong t;

  if (pStream_frame_func) {
    pStream_frame_func();
  }
  Snd_drv_lock();
  Mask = __osDisableInt();
  end = (*(uchar *)&salAIBufferIndex == 0 ? Snd_buf_num : *(uchar *)&salAIBufferIndex) - 1;
  __osRestoreInt(Mask);
  if (sndActive) {
    s3dHandle();
  }
  if (Snd_buf_fill != 0xffff) {
    if (Audio_task_busy) {
      osRecvMesg(&Snd_dma_mq, NULL, OS_MESG_BLOCK);
      Audio_task_busy = 0;
      osYieldThread();
    }
    Snd_dma_cnt = 0;
    Snd_dma_line = (ulong)Snd_dma & ~0xf;
    Snd_dma_ptr = (ulong)Snd_dma;
    if (pStream_read_func) {
      pStream_read_func();
    }
    for (p = pSnd_buf_cache; p; p = p->Next) {
      if (p->State) {
        p->State--;
      }
    }
    k = salFrame;
    pSnd_frame_no = (ushort *)&Snd_frame_cnt[k];
    Snd_frame = Snd_frame_buf[k];
    Snd_frame_line = ((ulong)Snd_frame + 0x10) & ~0xf;
    Snd_frame_ptr = (ulong)Snd_frame + 0x10;
    *pSnd_frame_no = 0;
    *(short *)Snd_frame = 0;
    if (Snd_buf_fill != (ushort)end) {
      Voice_pos_save();
      off = 0;
      n = 0;
      t = Snd_buf_fill;
      if (t < (ushort)end) {
        i = t;
        for (;;) {
          ushort j;

          if (!(n < Snd_frame_max)) {
            break;
          }
          j = i++;
          if (sndActive && --Seq_tick_cnt == 0) {
            Seq_tick_cnt = Seq_tick_len;
            seqHandle();
            synthHandle();
          }
          Snd_drv_subframe(((void **)&Snd_buf)[j], off);
          off += 0xc0;
          n++;
          if (!(i < (ushort)end)) {
            goto out;
          }
        }
      } else {
        for (i = Snd_buf_fill; i < Snd_buf_num;) {
          ushort j;

          if (!(n < Snd_frame_max)) {
            break;
          }
          j = i++;
          if (sndActive && --Seq_tick_cnt == 0) {
            Seq_tick_cnt = Seq_tick_len;
            seqHandle();
            synthHandle();
          }
          Snd_drv_subframe(((void **)&Snd_buf)[j], off);
          off += 0xc0;
          n++;
        }
        for (i = 0; i < (ushort)end;) {
          ushort j;

          if (!(n < Snd_frame_max)) {
            break;
          }
          j = i++;
          if (sndActive && --Seq_tick_cnt == 0) {
            Seq_tick_cnt = Seq_tick_len;
            seqHandle();
            synthHandle();
          }
          Snd_drv_subframe(((void **)&Snd_buf)[j], off);
          off += 0xc0;
          n++;
        }
      }
    out:
      if (Snd_dma_cnt) {
        Audio_task_busy = 1;
        fn = (ulong)salHooks.Dma;
        fn |= fn >> 31 >> 1;
        ((void (*)(void *, ushort, OSMesgQueue *))fn)(Snd_dma, Snd_dma_cnt, &Snd_dma_mq);
      }
      Snd_buf_fill = i;
      Snd_buf_wait -= n;
    }
    stream_slots_update();
    k = salFrame ^ 1;
    pSnd_frame_no = (ushort *)&Snd_frame_cnt[k];
    Snd_frame = Snd_frame_buf[k];
    if (Audio_task_run) {
      salHooks.Yield();
      osYieldThread();
      Audio_task_run = 0;
    }
    snd_audio_task_start();
    salFrame ^= 1;
    if (sndActive) {
      stream_refill();
    }
  } else {
    Snd_buf_fill = end;
  }
  Snd_drv_unlock();
}

void Snd_drv_setup(long *pFreq, ushort a, ushort b, uchar Mode) {
  ulong n;
  ulong x;
  uchar i;
  float f;
  ulong fn;

  if (a > 0x20) {
    a = 0x20;
  }
  Audio_task_run = 0;
  Voice_tbl_init(a, *pFreq);
  snd_frame_setup(a, *pFreq, Mode);
  x = *pFreq;
  if (b) {
    n = x * b / 1000;
    n = n / 192 * 192 + 192;
    Hw_reverb = 0;
    Hw_reverb_len = n;
    Hw_reverb_buf = salHooks.Alloc(n * 2, 0);
  } else {
    Hw_reverb_buf = 0;
  }
  Snd_buf_fill = 0xffff;
  pStream_read_func = 0;
  pStream_frame_func = 0;
  fn = (ulong)salHooks.FrameSet;
  fn |= fn >> 31 >> 1;
  ((void (*)(void (*)(void)))fn)(Snd_drv_frame);
  f = (float)(ulong)*pFreq / 60.0f;
  Seq_tick_len = f / 192.0f + 0.5f;
  Seq_tick_cnt = Seq_tick_len;
  synthNumSamples = Seq_tick_len * 192;
  synthPbInfo.frq = *pFreq;
  synthPbInfo.bits = 0x10;
  synthPbInfo.stereo = 1;
  for (i = 0; Snd_mixer_name[i]; i++) {
    synthPbInfo.versionText[i] = Snd_mixer_name[i];
  }
  synthPbInfo.versionText[i] = 0;
}

long Snd_drv_init_thread(long *pFreq, ushort a, ushort b, ulong Flags) {
  uchar Mode;

  Snd_halted = 0;
  drv_mesg_init();
  Snd_25fps = (Flags >> 20) & 1;
  Snd_ai_msg = 1;
  osCreateMesgQueue(&Snd_thread_mq, Snd_thread_msg, 4);
  osSetEventMesg(OS_EVENT_AI, &Snd_thread_mq, (OSMesg)&Snd_ai_msg);
  *pFreq = Snd_out_rate = osAiSetFrequency(*pFreq);
  pSnd_thread_stack = salHooks.Alloc(0x400, 0x80);
  osCreateThread(&Snd_os_thread, 0, Snd_thread, NULL, pSnd_thread_stack + 0x400, 0x7A);
  osStartThread(&Snd_os_thread);
  if (Flags & 0x10000) {
    Mode = 2;
  } else if (Flags & 0x20000) {
    Mode = 3;
  } else if (Flags & 0x40000) {
    Mode = 4;
  } else if (Flags & 0x80000) {
    Mode = 0;
  } else {
    Mode = 1;
  }
  Snd_drv_setup(pFreq, a, b, Mode);

  return 0;
}

void snd_drv_exit(void) {
  uchar Msg;

  if (sndActive) {
    Snd_buf_wait = Snd_buf_num;
    while ((short)Snd_buf_wait > 0) {
    }
    salHooks.FrameClr(Snd_drv_frame);
    if (Audio_task_run) {
      salHooks.Yield();
      osYieldThread();
      Audio_task_run = 0;
    }
    if (Hw_reverb) {
      drv_yield();
      salHooks.Free((void *)Hw_reverb);
      Hw_reverb = 0;
    }
    if (Hw_reverb_buf) {
      salHooks.Free(Hw_reverb_buf);
    }
    while (Audio_task_busy) {
    }
    salHooks.Free(Snd_dma);
    salHooks.Free(Snd_buf_data);
    salHooks.Free(Snd_buf_nodes);
    salHooks.Free(Sample_cache_nodes);
    salHooks.Free(Sample_cache_buf);
    salHooks.Free(Snd_frame_buf[0]);
    salHooks.Free(Snd_frame_buf[1]);
    salHooks.Free(Hw_voice_mem);
    salHooks.Free(Snd_state);
    Msg = 0xFF;
    osSendMesg(&Snd_thread_mq, (OSMesg)&Msg, OS_MESG_BLOCK);
    salHooks.Free(Snd_buf[0]);
    salHooks.Free(pSnd_thread_stack);
  }
}

void snd_drv_stop(void) {
  if (sndActive) {
    Snd_buf_wait = Snd_buf_num;
    while ((short)Snd_buf_wait > 0) {
    }
    salHooks.FrameClr(Snd_drv_frame);
    if (Audio_task_run) {
      salHooks.Yield();
      osYieldThread();
      Audio_task_run = 0;
    }
    if (Hw_reverb) {
      drv_yield();
      salHooks.Free((void *)Hw_reverb);
      Hw_reverb = 0;
    }
    if (Hw_reverb_buf) {
      salHooks.Free(Hw_reverb_buf);
    }
    while (Audio_task_busy) {
    }
    salHooks.Free(Snd_dma);
    salHooks.Free(Snd_buf_data);
    salHooks.Free(Snd_buf_nodes);
    salHooks.Free(Sample_cache_nodes);
    salHooks.Free(Sample_cache_buf);
    salHooks.Free(Snd_frame_buf[0]);
    salHooks.Free(Snd_frame_buf[1]);
    salHooks.Free(Hw_voice_mem);
    salHooks.Free(Snd_state);
  }
}

void hwInitSamplePlayback(long n, SND_PARAM *pWave, uchar Reset) {
  SND_VOICE *pV;
  SND_VOICE *pV2;

  pV = &Hw_voice[(ushort)n];
  pV->Pitch = 0x1000;
  pV->Play = 0;
  pV->Flags = 0;
  pV->Hold = 1;
  pV->Vol[0] = 0;
  pV->Vol[1] = 0;
  pV->Vol[2] = 0;
  pV->Vol[3] = 0;
  pV->Vol_tgt[0] = 0;
  pV->Vol_tgt[1] = 0;
  pV->Vol_tgt[2] = 0;
  pV->Vol_tgt[3] = 0;
  if (Reset) {
    Hw_voice[n].Atk_time = 0;
    Hw_voice[n].Dcy_time = 0;
    Hw_voice[n].Sus_level = 1.0f;
    Hw_voice[n].Rel_time = 20;
  }
  Hw_voice[n].Base = pWave->addr;
  Hw_voice[n].Pos = pWave->offset;
  Hw_voice[n].Pos_cur = Hw_voice[n].Pos_prev = pWave->offset;
  Hw_voice[n].End = pWave->length;
  Hw_voice[n].Loop = pWave->loop;
  Hw_voice[n].Loop_len = pWave->loopLength;
  Hw_voice[n].Fmt = pWave->compType;
  pV2 = (SND_VOICE *)(n * sizeof(SND_VOICE) + (ulong)Hw_voice);
  if (pV2->Loop_len == 0 || (pV2->Tail = pV2->End - (pV2->Loop + pV2->Loop_len)) < 10) {
    pV2->Tail = 0;
  }
  if ((pWave->addr & 0xF0000000) != 0x80000000) {
    Hw_voice[n].Flags |= 1;
  }
}

void hwDisableIrq(void) {
  if (hwIrqLevel == 0) {
    osRecvMesg(&Snd_drv_mq, NULL, OS_MESG_BLOCK);
  }
  hwIrqLevel++;
}

void hwEnableIrq(void) {
  if (hwIrqLevel > 0) {
    if (--hwIrqLevel == 0) {
      osSendMesg(&Snd_drv_mq, NULL, OS_MESG_NOBLOCK);
    }
  }
}

void Snd_drv_lock(void) {
  osRecvMesg(&Snd_drv_mq, NULL, OS_MESG_BLOCK);
}

void Snd_drv_unlock(void) {
  osSendMesg(&Snd_drv_mq, NULL, OS_MESG_NOBLOCK);
}

void drv_yield(void) {
  if (Audio_task_run) {
    salHooks.Yield();
    osYieldThread();
    Audio_task_run = 0;
  }
}

void drv_mesg_init(void) {
  osCreateMesgQueue(&Snd_drv_mq, Snd_drv_msg, 1);
  osSendMesg(&Snd_drv_mq, NULL, OS_MESG_NOBLOCK);
}

long Snd_drv_init(long *pFreq, ushort a, ushort b, ulong Flg) {
  uchar Mode;
  uchar z = 0;

  drv_mesg_init();
  Snd_out_rate = osAiSetFrequency(*pFreq);
  *pFreq = Snd_out_rate;
  if (Flg & 0x10000) {
    Mode = 2;
  } else if (Flg & 0x20000) {
    Mode = 3;
  } else if (Flg & 0x40000) {
    Mode = 4;
  } else {
    Mode = (Flg & 0x80000) == z;
  }
  Snd_drv_setup(pFreq, a, b, Mode);
  return 0;
}

long hwIsActive(long n) {
  return Hw_voice[n].Play != 0;
}

long hwGlobalActivity(void) {
  return 0;
}

void hwRelease(long n, uchar Flg) {
  SND_VOICE *tbl = Hw_voice;

  tbl[n].Rel_time = 20;
  if (Flg) {
    tbl[n].State = 3;
    tbl[n].Target = 0;
    tbl[n].Env_pos = 0;
    tbl[n].Start = tbl[n].Env;
    tbl[n].Len = tbl[n].Rel_time;
  }
}

void voice_set_env(long n, ushort *p) {
  Hw_voice[n].Atk_time = p[0];
  Hw_voice[n].Dcy_time = p[1];
  Hw_voice[n].Sus_level = (float)p[2] * (1.0 / 4096);
  Hw_voice[n].Rel_time = p[3];
}

void voice_init_play(ushort n) {
  SND_VOICE *v = &Hw_voice[n];

  v->State = 0;
  v->Env_pos = 0;
  v->Start = 0;
  v->Env = 0;
  v->Target = 1.0f;
  v->Play = 1;
  v->Len = v->Atk_time;
}

void voice_hold_off(long n) {
  Hw_voice[n].Hold = 0;
}

void func_800A59F8(void) {
}

void voice_set_vol(long n, ushort Vol) {
  if (Vol <= 0x2000) {
    Hw_voice[n].Pitch = Vol;
  } else {
    Hw_voice[n].Pitch = 0x2000;
  }
}

void voice_set_mix(long n, long a, long b, long c, long d) {
  SND_VOICE *v = &Hw_voice[n];

  salCalcVolume(&v->Vol_tgt[1], &v->Vol_tgt[0], a, b, c, &v->Vol_tgt[2], d, &v->Vol_tgt[3]);
}

void hwBreak(long n) {
  if (Hw_voice[n].Play) {
    Hw_voice[n].Play = 0;
    Hw_voice[n].Brk = 1;
  }
}

void voice_key_off(long n) {
  SND_VOICE *tbl = Hw_voice;

  if (tbl[n].Play) {
    tbl[n].Rel_time = 20;
    if (tbl[n].Hold) {
      tbl[n].Hold = 0;
    } else {
      tbl[n].State = 3;
      tbl[n].Target = 0;
      tbl[n].Env_pos = 0;
      tbl[n].Start = tbl[n].Env;
      tbl[n].Len = tbl[n].Rel_time;
    }
  }
}

void hwOff(long n) {
  Hw_voice[n].Play = 0;
}

void Snd_reverb_update(void) {
  ((void (*)(void))Snd_reverb_set)();
}

void Snd_reverb_free(void) {
  if (Hw_reverb) {
    drv_yield();
    salHooks.Free((void *)Hw_reverb);
    Hw_reverb = 0;
  }
}

long voice_play_pos(long n) {
  return Hw_voice[n].Pos_prev;
}

void stream_flush(ushort *p, long n) {
  osWritebackDCache(p, n * 2);
}

void stream_wrap_fill(ushort *p, long n) {
  p[n + 0] = p[0];
  p[n + 1] = p[1];
  p[n + 2] = p[2];
  p[n + 3] = p[3];
  osWritebackDCache(&p[n], 8);
}

ulong hwTransAddr(ulong Addr) {
  ulong Seg = Addr & 0xFF000000;

  if (Seg != 0x80000000 && Seg != 0xB0000000) {
    Addr = salHooks.Addr(Addr);
  }
  return Addr;
}

void hwInitSampleMem(void) {
}

void hwSaveSample(void) {
}

void hwRemoveSample(void) {
}

void hwFrameDone(void) {
}

void Snd_drv_halt(void) {
  Snd_halted = 1;
}
