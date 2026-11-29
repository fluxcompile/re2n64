#include "common/common.h"
#include "common/ultra.h"
#include <PR/sptask.h>
#include "block0/pak.h"

#define SCHED_AUDIO_CRIT_DUE 0x1
#define SCHED_AUDIO_LATE 0x2
#define SCHED_BG_RSP_DONE 0x4
#define SCHED_AUDIO_PRI_DUE 0x8
#define SCHED_RUMBLE_TICK 0x80
#define SCHED_SWAP_DEFER 0x100

extern OSMesgQueue Sys_mq;
extern OSMesg Sys_msgs[20];

extern OSThread Main_os_thread;

extern u64 Main_thread_stack[];

extern OSMesgQueue Swap_mq;

extern OSMesgQueue Vsync_mq;

extern OSMesgQueue Dl0_done_mq;

extern OSMesgQueue Dl2_done_mq;

extern OSMesgQueue Dl3_done_mq;

extern OSMesgQueue Sub_thread_mq;

extern long Prof_limit;

extern long Vi_swap_on;

extern volatile long Vi_count;

extern long Dl0_done_cnt;

extern long Dl2_done_cnt;

extern long Dl3_done_cnt;

extern uchar Vi_features;

extern long Rsp_task;

extern uchar Rsp_task_state;

extern long Sub_thread_pend;

extern uchar Sched_state[];

extern volatile long Retrace_cnt;

extern long Vsync_base;

extern ulong Sched_flg;

extern volatile long Dl1_done_cnt;

extern OSMesgQueue Dl1_done_mq;

extern OSViMode Vi_mode_cur;

extern OSViMode Vi_mode_req;

extern volatile long Audio_task_pending;

extern uchar Sched_audio_cpu;

extern void (*Sub_thread_func)(void);

extern long Movie_disp_state;

extern long Screen_w;

extern long Sub_thread_on;

extern long Sub_thread_pri_hi;

extern OSThread Sub_thread;

extern OSThread Sched_thread;

extern OSThread Task_thread0;

extern OSThread Task_thread1;

extern long Audio_task_ptr;

extern OSMesgQueue Audio_done_mq;

extern OSTask Sched_task[4];

extern OSMesg Swap_msg;

extern OSMesg Vsync_msg;

extern OSMesg Dl0_done_msg;

extern OSMesg Dl1_done_msg;

extern OSMesg Dl2_done_msg;

extern OSMesg Dl3_done_msg;

extern OSMesg Sub_thread_msgs[20];

extern OSMesg Audio_done_msgs[20];

extern ulong Sched_thread_stack[];

extern ulong Sub_thread_stack[];

extern ulong Task_thread0_stack[];

extern ulong Task_thread1_stack[];

extern ulong Pak_thread_stack[];

extern OSThread Pak_os_thread;

extern OSTimer Rumble_tick_timer;

extern OSTimer Audio_pri_timer;

extern OSTimer Audio_crit_timer;

extern long Rumble_tick;

extern long Audio_pri_delay;

extern long Audio_crit_delay;

extern long Audio_pri_timer_on;

extern long Audio_crit_timer_on;

extern volatile long Rumble_tick_flg;

extern uchar Sched_task_dp;

extern uchar Sched_task_cur;

extern uchar Sched_task_yield;

extern PAK_MSG Cont_read_req;

extern PAK_MSG Cont_read_info;

extern u32 Dp_counters[4];

extern OSContPad Cont_pad[];

extern uchar Rumble_queue_sel;

extern long osTvType;

void main(void *);

void Pak_thread(void *);

void Sub_thread_main(void *Arg);

void Snd_heap_init(void);

void Gfx_init(OSTask *pTask0, OSTask *pTask1, OSTask *pTask2, OSTask *pTask3);

void Rsp_task_done(void);

void Rsp_display_state(void);

void snd_halt(void);

void Rumble_reset_req(long a);

void Rumble_req(long Ch, ulong Time, ulong On, ulong Off, ulong Cnt);

void Main_thread(void *pArg);

void Sched_task_start(void);

void Vi_swap_request(long a);

void Thread_pri_set(void);

void Vi_features_set(void);

void Prof_limit_set(long a);

void Prof_slot(long, long, long);

void Vi_mode_set(void *);

extern ulong Screen_ofs_l;

extern ulong Screen_ofs_t;

extern ulong Screen_ofs_r;

extern ulong Screen_ofs_b;

extern long Vi_mode_idx[];

typedef struct {
  uchar State;
  u64 Start;
  u64 End;
  s64 Sum;
  u64 Min;
  u64 Max;
  ulong Count;
  ulong unk_34;
} PERF_SLOT;

extern PERF_SLOT Perf_slots[][3];

PERF_SLOT *Perf_slot_get(long a, long b) {
  return &Perf_slots[a][b];
}

ulong Time_diff(ulong a, ulong b) {
  if (a < b) {
    return b - a;
  }
  return b - a;
}

void Prof_limit_set(long a) {
  Prof_limit = a;
}

void Prof_init(void) {
  long i;

  i = 0;
  for (;;) {
    long j;

    if (i >= 5) {
      break;
    }
    for (j = 0; j < 3; j++) {
      Prof_slot(i, j, 0);
    }
    i++;
  }
}

void Prof_slot(long a, long b, long Mode) {
  s64 d;
  u64 t;

  if (b == 3) {
    Prof_slot(a, 1, Mode);
    Prof_slot(a, 2, Mode);
  }
  switch (Mode) {
    case 0:
      Perf_slots[a][b].State = 1;
      break;
    case 1:
      if (Perf_slots[a][b].State == 1) {
        Perf_slots[a][b].State = 2;
      }
      Perf_slots[a][b].Start = (osGetTime() << 6) / 3000;
      break;
    case 2:
      t = osGetTime();
      Perf_slots[a][b].End = t = (t << 6) / 3000;
      d = (long)Time_diff(Perf_slots[a][b].Start, Perf_slots[a][b].End);
      if (Perf_slots[a][b].State == 2) {
        Perf_slots[a][b].Sum = d;
        Perf_slots[a][b].Count = 1;
        Perf_slots[a][b].Min = d;
        Perf_slots[a][b].Max = d;
        Perf_slots[a][b].State = 0;
      } else if (Perf_slots[a][b].Count < Prof_limit) {
        Perf_slots[a][b].Sum += d;
        if (Perf_slots[a][b].Max < d) {
          Perf_slots[a][b].Max = d;
        }
        if (d < Perf_slots[a][b].Min) {
          Perf_slots[a][b].Min = d;
        }
        Perf_slots[a][b].Count++;
      }
      break;
  }
}

static inline void Sched_task_go(long Gfx, long Aud, uchar Gfx_b, short Last) {
  if (Gfx == 11) {
    osSpTaskLoad((OSTask *)Rsp_task);
    osSpTaskStartGo((OSTask *)Rsp_task);
    Rsp_task_state = 6;
    Sched_task_cur = Gfx;
  } else if (Aud != 10) {
    Sched_state[4] = 6;
    Sched_task_cur = 4;
    osWritebackDCacheAll();
    osSpTaskLoad((OSTask *)Audio_task_ptr);
    osSpTaskStartGo((OSTask *)Audio_task_ptr);
    Prof_slot(Aud, 1, 1);
  } else if (Gfx != Aud && (Last == Aud || Gfx == Last)) {
    Sched_state[Gfx] = 6;
    Sched_task_cur = Gfx;
    osWritebackDCacheAll();
    osSpTaskLoad(&Sched_task[Gfx]);
    osSpTaskStartGo(&Sched_task[Gfx]);
    Prof_slot(Gfx, 3, 1);
    Sched_task_dp = Gfx_b;
    osDpSetStatus(0x3c0);
  }
}

void Sched_task_start(void) {
  OSIntMask Mask;
  uchar a;
  uchar g;
  long Last;

  Mask = __osDisableInt();
  if (Sched_task_cur == 5) {
    __osRestoreInt(Mask);
    return;
  }
  a = 10;
  if (Sched_state[4] == 4) {
    a = 4;
  }
  if (Rsp_task_state == 4) {
    g = 11;
  } else if (Sched_state[3] == 4) {
    g = 3;
  } else if (Sched_state[0] == 4) {
    g = 0;
  } else if (Sched_state[1] == 4) {
    g = 1;
  } else if (Sched_state[2] == 4) {
    g = 2;
  } else {
    g = 10;
  }
  if (Sched_state[Last = Sched_task_dp] == 4) {
    g = Last;
  }
  if (Sched_task_cur != 10) {
    __osRestoreInt(Mask);
    return;
  }
  Sched_task_go(g, a, g, Last);
  __osRestoreInt(Mask);
}

void Thread_pri_set(void) {
  if (!Sub_thread_on) {
    osStopThread(&Sub_thread);
  } else {
    osStartThread(&Sub_thread);
  }
  if (Sub_thread_pri_hi) {
    osSetThreadPri(&Sub_thread, 30);
    osSetThreadPri(&Sched_thread, 20);
    osSetThreadPri(&Task_thread0, 21);
    osSetThreadPri(&Task_thread1, 21);
  } else if (Sched_flg & SCHED_AUDIO_PRI_DUE) {
    osSetThreadPri(&Sub_thread, 30);
    osSetThreadPri(&Sched_thread, 20);
    osSetThreadPri(&Task_thread0, 21);
    osSetThreadPri(&Task_thread1, 21);
  } else {
    osSetThreadPri(&Sched_thread, 30);
    osSetThreadPri(&Task_thread0, 31);
    osSetThreadPri(&Task_thread1, 31);
    osSetThreadPri(&Sub_thread, 20);
  }
}

void Sub_thread_func_set(void (*pFunc)(void)) {
  Sub_thread_func = pFunc;
}

void Sub_thread_func_clr(void) {
  Sub_thread_func = NULL;
}

void Audio_task_request(long a) {
  Audio_task_ptr = a;
  Audio_task_pending = 1;
}

void Audio_done_wait(void) {
  OSMesg Msg;

  osRecvMesg(&Audio_done_mq, &Msg, OS_MESG_BLOCK);
}

void Vi_swap_on_set(long a) {
  Vi_swap_on = a;
}

void Sub_thread_step(void) {
  osRecvMesg(&Sub_thread_mq, NULL, OS_MESG_BLOCK);
  if (Sched_state[4] == 0) {
    Audio_task_pending = 0;
    Prof_slot(4, 0, 1);
    Sched_audio_cpu = 4;
    Sched_state[4] = 1;
    if (Sub_thread_func) {
      Sub_thread_func();
    }
    Sched_state[4] = 4;
    if (Audio_task_pending == 0) {
      Sched_state[4] = 8;
    }
    Sched_audio_cpu = 10;
    Sched_task_start();
    Thread_pri_set();
    Prof_slot(4, 0, 2);
  }
}

void Sub_thread_main(void *Arg) {
  for (;;) {
    Sub_thread_step();
  }
}

long VSync(long Mode) {
  long Cnt, n;

  if (Mode == 1) {
    return 0;
  }
  if (Mode < 0) {
    return Retrace_cnt;
  }
  n = Mode;
  if (n == 0) {
    n = 1;
    Vsync_base = Retrace_cnt;
  }
  do {
    osRecvMesg(&Vsync_mq, (OSMesg *)&Cnt, OS_MESG_BLOCK);
  } while (Cnt < n + Vsync_base);
  Vsync_base = Retrace_cnt;
}

void DrawSync(void) {
  osRecvMesg(&Swap_mq, NULL, OS_MESG_BLOCK);
}

void Vsync_wait(void) {
  for (;;) {
    long Cnt = Dl0_done_cnt;

    if (Cnt == Vi_count) {
      break;
    }
    osRecvMesg(&Dl0_done_mq, (OSMesg *)&Dl0_done_cnt, OS_MESG_BLOCK);
  }
}

long Dl1_done_wait(long NoWait) {
  if (NoWait) {
    return 0;
  }
  if (Dl1_done_cnt == Vi_count) {
    return 1;
  }
  while (Dl1_done_cnt != Vi_count) {
    osRecvMesg(&Dl1_done_mq, (OSMesg *)&Dl1_done_cnt, OS_MESG_BLOCK);
  }
  return 1;
}

void Gfx_done_wait(long n) {
  for (;;) {
    long Cnt = Dl2_done_cnt;

    if (Cnt == Vi_count + n) {
      break;
    }
    osRecvMesg(&Dl2_done_mq, (OSMesg *)&Dl2_done_cnt, OS_MESG_BLOCK);
  }
}

void Dl3_done_wait(long n) {
  for (;;) {
    long Cnt = Dl3_done_cnt;

    if (Cnt == Vi_count + n) {
      break;
    }
    osRecvMesg(&Dl3_done_mq, (OSMesg *)&Dl3_done_cnt, OS_MESG_BLOCK);
  }
}

void Sched_init(void) {
  Sched_state[0] = 8;
  Sched_state[1] = 8;
  Sched_state[2] = 8;
  Sched_state[3] = 8;
  Sched_state[6] = 8;
  Sched_state[4] = 0;
  Sched_state[5] = 0;
  Retrace_cnt = 0;
  Sched_flg |= SCHED_AUDIO_CRIT_DUE;
  Sched_flg &= ~SCHED_AUDIO_LATE;
  Sched_flg &= ~0x10;
  Sched_flg &= ~0x20;
  Vi_features &= ~8;
}

void Vi_features_set(void) {
  osViSetSpecialFeatures((Vi_features & 1) ? OS_VI_GAMMA_ON : OS_VI_GAMMA_OFF);
  osViSetSpecialFeatures((Vi_features & 2) ? OS_VI_GAMMA_DITHER_ON : OS_VI_GAMMA_DITHER_OFF);
  osViSetSpecialFeatures((Vi_features & 4) ? OS_VI_DIVOT_ON : OS_VI_DIVOT_OFF);
  osViSetSpecialFeatures((Vi_features & 8) ? OS_VI_DITHER_FILTER_ON : OS_VI_DITHER_FILTER_OFF);
}

long func_8006BEA0(void) {
  return (Sched_flg & 0x60) != 0;
}

void Sys_halt(void) {
  for (;;) {
  }
}

void Vi_mode_set(void *Frame) {
  Vi_mode_cur = Vi_mode_req;
  osViSetMode(&Vi_mode_cur);
  Vi_features_set();
  if (Vi_swap_on) {
    osViSwapBuffer(Frame);
  }
}

void Vi_swap_request(long a) {
  OSIntMask Mask = __osDisableInt();

  if (Sched_state[1] == 2) {
    if (~Sched_flg & SCHED_RUMBLE_TICK) {
      Sched_state[1] = 3;
    } else {
      Sched_flg |= SCHED_SWAP_DEFER;
    }
    Vi_mode_set((void *)a);
  }
  __osRestoreInt(Mask);
}

void Swap_retrace_check(void) {
  OSIntMask Mask = __osDisableInt();

  if (Sched_state[1] != 3) {
    if (Sched_flg & SCHED_SWAP_DEFER) {
      Sched_state[1] = 3;
      Sched_flg &= ~SCHED_SWAP_DEFER;
    }
    __osRestoreInt(Mask);
  } else {
    __osRestoreInt(Mask);
    osSendMesg(&Swap_mq, NULL, OS_MESG_NOBLOCK);
  }
}

void Rsp_task_request(long a, long b) {
  Rsp_task = a;
  if (b) {
    Rsp_task_state = 5;
  } else {
    Rsp_task_state = 4;
  }
}

void Sub_thread_mode_set(long a) {
  Sub_thread_hold = a;
  if (a == 0) {
    while (Sub_thread_pend != 0) {
      osSendMesg(&Sub_thread_mq, NULL, OS_MESG_NOBLOCK);
      Sub_thread_pend--;
    }
  }
}

void Main_thread(void *pArg) {
  OSMesg Msg;
  OSIntMask Mask;
  OSIntMask m;
  ulong On;

  Sched_init();
  Snd_heap_init();
  Gfx_init(&Sched_task[0], &Sched_task[1], &Sched_task[2], &Sched_task[3]);
  osViSetEvent(&Sys_mq, (OSMesg)3, 1);
  osRecvMesg(&Sys_mq, &Msg, OS_MESG_BLOCK);
  osSendMesg(&Sys_mq, NULL, OS_MESG_NOBLOCK);
  osCreateMesgQueue(&Swap_mq, &Swap_msg, 1);
  osCreateMesgQueue(&Vsync_mq, &Vsync_msg, 1);
  osCreateMesgQueue(&Dl0_done_mq, &Dl0_done_msg, 1);
  osCreateMesgQueue(&Dl1_done_mq, &Dl1_done_msg, 1);
  osCreateMesgQueue(&Dl3_done_mq, &Dl3_done_msg, 1);
  osCreateMesgQueue(&Dl2_done_mq, &Dl2_done_msg, 1);
  Sched_thread.context.fpcsr |= 0x400;
  osCreateThread(&Sched_thread, 2, main, NULL, Sched_thread_stack + 2048, 30);
  osStartThread(&Sched_thread);
  osSetTimer(&Rumble_tick_timer, Rumble_tick, 0, &Sys_mq, (OSMesg)15);
  Sched_flg &= ~SCHED_RUMBLE_TICK;
  osCreateMesgQueue(&Sub_thread_mq, Sub_thread_msgs, 20);
  osCreateMesgQueue(&Audio_done_mq, Audio_done_msgs, 20);
  osCreateThread(&Sub_thread, 3, Sub_thread_main, NULL, Sub_thread_stack + 512, 20);
  if (Sub_thread_on) {
    osStartThread(&Sub_thread);
  }
  osCreateThread(&Task_thread0, 4, (void (*)(void *))Sys_halt, NULL, Task_thread0_stack + 2048, 31);
  osCreateThread(&Task_thread1, 5, (void (*)(void *))Sys_halt, NULL, Task_thread1_stack + 1024, 31);
  osCreateThread(&Pak_os_thread, 8, Pak_thread, NULL, Pak_thread_stack + 512, 50);
  osStartThread(&Pak_os_thread);
  Cont_read_req.Type = 1;
  Cont_read_req.pData = &Cont_read_info;
  Cont_read_info.Type = 4;
  Cont_read_info.pData = &Sys_mq;
  for (;;) {
    osRecvMesg(&Sys_mq, &Msg, OS_MESG_BLOCK);
    switch ((ulong)Msg) {
      case 0:
        Mask = __osDisableInt();
        Pak_request(&Cont_read_req);
        __osRestoreInt(Mask);
        break;
      case 15:
        Rumble_tick_flg = 1;
        m = __osDisableInt();
        Sched_flg |= SCHED_RUMBLE_TICK;
        __osRestoreInt(m);
        break;
      case 5:
        Mask = __osDisableInt();
        Sched_flg |= SCHED_AUDIO_CRIT_DUE;
        Sched_task_start();
        Thread_pri_set();
        __osRestoreInt(Mask);
        break;
      case 6:
        Mask = __osDisableInt();
        Sched_flg |= SCHED_AUDIO_PRI_DUE;
        Sched_task_start();
        Thread_pri_set();
        __osRestoreInt(Mask);
        break;
      case 1:
        Mask = __osDisableInt();
        if (Sched_task_cur == 5) {
          if (!osSpTaskYielded(&Sched_task[Sched_task_yield])) {
            Sched_task_cur = Sched_task_yield;
            Sched_state[Sched_task_cur] = 6;
          }
          Sched_task_yield = 10;
        }
        Prof_slot(Sched_task_cur, 1, 2);
        switch (Sched_task_cur) {
          case 0:
            Sched_state[0] = 7;
            break;
          case 1:
            Sched_state[1] = 7;
            break;
          case 2:
            Sched_state[2] = 7;
            break;
          case 3:
            Sched_state[3] = 7;
            Sched_flg |= SCHED_BG_RSP_DONE;
            break;
          case 11:
            Rsp_task_state = 8;
            Rsp_task_done();
            break;
          case 4:
            if (Rsp_task_state == 5) {
              Rsp_task_state = 4;
            }
            osSendMesg(&Audio_done_mq, (OSMesg)1, OS_MESG_NOBLOCK);
            Sched_flg &= ~SCHED_BG_RSP_DONE;
            if (~Sched_flg & SCHED_AUDIO_LATE) {
              Sched_state[4] = 8;
            } else {
              Sched_state[4] = 0;
              Sched_flg &= ~SCHED_AUDIO_LATE;
            }
            break;
        }
        Sched_task_cur = 10;
        Sched_task_start();
        Thread_pri_set();
        __osRestoreInt(Mask);
        break;
      case 2:
        Mask = __osDisableInt();
        Prof_slot(Sched_task_dp, 2, 2);
        switch (Sched_task_dp) {
          case 0:
            if (Sched_task_yield == 0) {
              Sched_task_yield = 10;
            }
            Sched_state[0] = 8;
            while (osRecvMesg(&Dl0_done_mq, NULL, OS_MESG_NOBLOCK) != -1) {
            }
            osSendMesg(&Dl0_done_mq, (OSMesg)Vi_count, OS_MESG_NOBLOCK);
            Cd_set_stereo();
            break;
          case 1:
            if (Sched_task_yield == 1) {
              Sched_task_yield = 10;
            }
            Sched_state[1] = 2;
            while (osRecvMesg(&Dl1_done_mq, NULL, OS_MESG_NOBLOCK) != -1) {
            }
            osSendMesg(&Dl1_done_mq, (OSMesg)Vi_count, OS_MESG_NOBLOCK);
            Cd_set_stereo();
            break;
          case 2:
            osDpGetCounters(Dp_counters);
            if (Sched_task_yield == 2) {
              Sched_task_yield = 10;
            }
            Sched_state[2] = 8;
            while (osRecvMesg(&Dl2_done_mq, NULL, OS_MESG_NOBLOCK) != -1) {
            }
            osSendMesg(&Dl2_done_mq, (OSMesg)Vi_count, OS_MESG_NOBLOCK);
            break;
          case 3:
            if (Sched_task_yield == 3) {
              Sched_task_yield = 10;
            }
            Sched_state[3] = 8;
            while (osRecvMesg(&Dl3_done_mq, NULL, OS_MESG_NOBLOCK) != -1) {
            }
            osSendMesg(&Dl3_done_mq, (OSMesg)Vi_count, OS_MESG_NOBLOCK);
            break;
        }
        Sched_task_dp = 10;
        Sched_task_start();
        Thread_pri_set();
        __osRestoreInt(Mask);
        break;
      case 3:
        Mask = __osDisableInt();
        Retrace_cnt++;
        On = Rumble_power[Rumble_queue_sel] * 781250 / 127;
        if (On > 781250) {
          On = 781250;
        }
        Rumble_req(0, 0, On, 781250 - On, 2);
        Rumble_queue_sel ^= 1;
        osStopTimer(&Rumble_tick_timer);
        osSetTimer(&Rumble_tick_timer, Rumble_tick, 0, &Sys_mq, (OSMesg)15);
        Sched_flg &= ~SCHED_RUMBLE_TICK;
        if (Retrace_cnt & 1) {
          if (Audio_pri_timer_on) {
            osStopTimer(&Audio_pri_timer);
            osSetTimer(&Audio_pri_timer, Audio_pri_delay, 0, &Sys_mq, (OSMesg)6);
            Sched_flg &= ~SCHED_AUDIO_PRI_DUE;
          } else {
            Sched_flg |= SCHED_AUDIO_PRI_DUE;
          }
          if (Audio_crit_timer_on) {
            osStopTimer(&Audio_crit_timer);
            osSetTimer(&Audio_crit_timer, Audio_crit_delay, 0, &Sys_mq, (OSMesg)5);
            Sched_flg &= ~SCHED_AUDIO_CRIT_DUE;
          } else {
            Sched_flg |= SCHED_AUDIO_CRIT_DUE;
          }
          if (Sched_state[4] == 8) {
            Sched_state[4] = 0;
          } else {
            Sched_flg |= SCHED_AUDIO_LATE;
          }
          if (!Sub_thread_hold) {
            osSendMesg(&Sub_thread_mq, NULL, OS_MESG_NOBLOCK);
          } else {
            Sub_thread_pend++;
          }
        }
        osSendMesg(&Sys_mq, NULL, OS_MESG_NOBLOCK);
        if ((ulong)Movie_disp_state >= 2) {
          if (Movie_disp_state == 3) {
            Rsp_display_state();
            Sched_task_start();
            Thread_pri_set();
          }
        } else {
          Sched_task_start();
          Thread_pri_set();
          while (osRecvMesg(&Vsync_mq, NULL, OS_MESG_NOBLOCK) != -1) {
          }
          osSendMesg(&Vsync_mq, (OSMesg)Retrace_cnt, OS_MESG_NOBLOCK);
          __osRestoreInt(Mask);
          Swap_retrace_check();
          Snd_volume_update();
        }
        break;
      case 4:
        osContGetReadData(Cont_pad);
        break;
      case 8:
        Mask = __osDisableInt();
        osViSetYScale(1.0f);
        osViSetXScale(1.0f);
        osViSetMode(osTvType == 2 ? &osViModeTable[OS_VI_MPAL_LAN1] : &osViModeTable[OS_VI_NTSC_LAN1]);
        osViBlack(1);
        osStopThread(&Sched_thread);
        osStopThread(&Task_thread0);
        osStopThread(&Task_thread1);
        osStopThread(&Sub_thread);
        snd_halt();
        __osRestoreInt(Mask);
        Rumble_reset_req(0);
        osStopThread(&Main_os_thread);
        break;
    }
  }
}

void Sys_init(void) {
  osCreateViManager(OS_PRIORITY_VIMGR);
  osCreateMesgQueue(&Sys_mq, Sys_msgs, 20);
  osSetEventMesg(OS_EVENT_SP, &Sys_mq, (OSMesg)1);
  osSetEventMesg(OS_EVENT_DP, &Sys_mq, (OSMesg)2);
  osSetEventMesg(OS_EVENT_AI, &Sys_mq, (OSMesg)10);
  osSetEventMesg(OS_EVENT_PRENMI, &Sys_mq, (OSMesg)8);
  osCreateThread(&Main_os_thread, 1, Main_thread, NULL, Main_thread_stack + 256, 40);
  osStartThread(&Main_os_thread);
}

void func_8006CC50(void) {
}

void Vi_mode_shift_x(long *p, long n) {
  p[7] = (((long)(((ulong)p[7] >> 16) + n) % 0xffff) << 16) | ((long)((p[7] & 0xffff) + n) % 0xffff);
}

void Vi_mode_shift_y(long *p, long n) {
  long w;

  w = p[12];
  p[12] = (((long)(((ulong)w >> 16) + n) % 0xffff) << 16) | ((long)((w & 0xffff) + n) % 0xffff);
  w = p[17];
  p[17] = (((long)(((ulong)w >> 16) + n) % 0xffff) << 16) | ((long)((w & 0xffff) + n) % 0xffff);
}

void Vi_mode_shift(long *p, long a, long b) {
  if (a) {
    Vi_mode_shift_x(p, a);
  }
  if (b) {
    Vi_mode_shift_y(p, b);
  }
}

void Vi_screen_set(long w, long h, long L, long R, long T, long B, long Hs, long He, long Vs, long Ve, long A, long C) {
  OSViMode Mode;
  long n;
  long m;
  uchar *p;
  long x;
  long a;
  ulong xo;
  ulong xr;
  ulong yo;
  ulong yr;

  Screen_ofs_l = L;
  Screen_ofs_r = R;
  Screen_w = w - L - R;
  Screen_ofs_t = T;
  Screen_ofs_b = B;
  Screen_h = h - T - B;
  n = C * 4 + A * 8;
  p = (uchar *)Vi_mode_idx;
  if (h > 240) {
    n += 0x10;
  }
  m = n;
  if (osTvType != 2) {
    m += 0x20;
  }
  Mode = *(*(long *)(m + p) + osViModeTable);
  x = Screen_w;
  Mode.comRegs.width = x;
  a = x * 2 - 8;
  Mode.fldRegs[0].origin = a;
  if (h > 240) {
    Mode.fldRegs[1].origin = x * 4 - 8;
  } else {
    Mode.fldRegs[1].origin = a;
  }
  xo = Screen_ofs_l * 640 / w;
  xr = Screen_ofs_r * 640 / w;
  yo = Screen_ofs_t * 480 / h;
  yr = Screen_ofs_b * 480 / h;
  Mode.comRegs.xScale = (w << 10) / 640;
  Mode.fldRegs[1].yScale = Mode.fldRegs[0].yScale = (h << 10) / 240;
  Mode.comRegs.hStart = (Hs + xo) << 16 | (He - xr);
  Mode.fldRegs[0].vStart = (Vs + yo) << 16 | (Ve - yr);
  yo += 2;
  yr -= 2;
  Mode.fldRegs[1].vStart = (Vs + yo) << 16 | (Ve - yr);
  Vi_mode_req = Mode;
}

static const char Str_DRAW3DA[] = "DRAW3DA";
static const char Str_DRAW3DB[] = "DRAW3DB";
static const char Str_HUD[] = "HUD";
static const char Str_BG[] = "BG";
static const char Str_AUDIO_A[] = "AUDIO_A";
static const char Str_AUDIO_B[] = "AUDIO_B";
static const char Str_DMOVE_YIELDING[] = "DMOVE (CPU) / YIELDING (RSP)";
static const char Str_NDMOVE[] = "NDMOVE";
static const char Str_TASK0[] = "TASK0";
static const char Str_TASK1[] = "TASK1";
static const char Str_IDLE[] = "IDLE";
static const char Str_AMP_TASK[] = "TODD'S FUCKIN' HUGE AMP TASK";
static const char Str_NOT_STARTED[] = "NOT STARTED";
static const char Str_IN_PROGRESS_CPU[] = "IN PROGRESS CPU";
static const char Str_WAITING_TO_SWAP[] = "WAITING TO SWAP";
static const char Str_WAITING_FOR_SWAP[] = "WAITING FOR SWAP";
static const char Str_WAITING_FOR_RSP[] = "WAITING FOR RSP";
static const char Str_WAITING_FOR_TASK[] = "WAITING FOR TASK";
static const char Str_IN_PROGRESS_RSP[] = "IN PROGRESS RSP";
static const char Str_IN_PROGRESS_RDP[] = "IN PROGRESS RDP";
static const char Str_COMPLETE[] = "COMPLETE";
static const char Str_DMOVE_WARNING[] = "DMOVE WARNING";
static const char Str_RSP_DONE[] = "RSP DONE";
static const char Str_RDP_DONE[] = "RDP DONE";
static const char Str_RETRACE[] = "RETRACE";
static const char Str_INPUT_RECEIVED[] = "INPUT RECEIVED";
static const char Str_RCP_AUDIO_CRITICAL[] = "RCP AUDIO CRITICAL";
static const char Str_AUDIO_SWAP[] = "AUDIO SWAP";
static const char Str_CPU[] = "CPU";
static const char Str_RSP[] = "RSP";
static const char Str_RDP[] = "RDP";
static const char D_800B94C4[] = "";
SCA_DATA *pStairs = 0;
ulong D_8011271C = 0;
const char *Prof_slot_names[22] = {
  Str_DRAW3DA, Str_DRAW3DB, Str_HUD, Str_BG, Str_AUDIO_A, Str_AUDIO_B,
  Str_DMOVE_YIELDING, Str_NDMOVE, Str_TASK0, Str_TASK1, Str_IDLE, Str_AMP_TASK,
  Str_NOT_STARTED, Str_IN_PROGRESS_CPU, Str_WAITING_TO_SWAP, Str_WAITING_FOR_SWAP, Str_WAITING_FOR_RSP,
  Str_WAITING_FOR_TASK,
  Str_IN_PROGRESS_RSP, Str_IN_PROGRESS_RDP, Str_COMPLETE, 0
};
long Rsp_task = 0;
uchar Rsp_task_state = 10;
uchar Sched_task_dp = 10;
uchar Sched_task_cur = 10;
uchar Sched_task_yield = 10;
uchar Sched_task_cpu = 0x0A;
uchar Sched_audio_cpu = 10;
long Sub_thread_hold = 0;
long Sub_thread_pend = 0;
ulong Prof_event_names[7] = {
  (ulong)Str_DMOVE_WARNING, (ulong)Str_RSP_DONE, (ulong)Str_RDP_DONE, (ulong)Str_RETRACE,
  (ulong)Str_INPUT_RECEIVED, (ulong)Str_RCP_AUDIO_CRITICAL, (ulong)Str_AUDIO_SWAP
};
uchar Rumble_queue_sel = 0;
long Audio_crit_delay = 0x1142F2;
long Audio_pri_delay = 0x1142F2;
long Rumble_tick = 0xB52FC;
long Vi_swap_on = 1;
ulong Prof_unit_names[3] = {
  (ulong)Str_CPU, (ulong)Str_RSP, (ulong)Str_RDP
};
long Sub_thread_on = 1;
long Sub_thread_pri_hi = 1;
long Audio_pri_timer_on = 1;
long Audio_crit_timer_on = 1;
void (*Sub_thread_func)(void) = 0;
long Vsync_base = 0;
volatile long Vi_count = 0;
long Dl0_done_cnt = 0;
volatile long Dl1_done_cnt = 0;
long Dl2_done_cnt = 0;
long Dl3_done_cnt = 0;
uchar Vi_features = 0;
float Screen_scale_x = 1.0f;
float Screen_scale_y = 1.0f;
long Vi_mode_idx[22] = {28, 29, 30, 31, 36, 37, 38, 39, 0, 1, 2, 3, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0};
u32 Dp_counters[4] = {0, 0, 0, 0};
OSTask Sched_task[4] = {
  {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}
};
uchar Sched_state[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
uchar Rumble_power[2] = {0, 0};
OSViMode Vi_mode_cur = {0, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}}};
OSViMode Vi_mode_req = {0, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}}};
volatile long Rumble_tick_flg = 0;
volatile long Retrace_cnt = 0;
long Audio_task_ptr = 0;
OSMesgQueue Sub_thread_mq = {0, 0, 0, 0, 0, 0};
OSThread Main_os_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSThread Sched_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSThread Sub_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSThread Task_thread0 = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSThread Task_thread1 = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSThread Pak_os_thread = {
  0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
    {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
  }
};
OSContPad Cont_pad[4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
PAK_MSG Cont_read_req = {0, 0};
PAK_MSG Cont_read_info = {0, 0};
PERF_SLOT Perf_slots[5][3] = {
  {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
  {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}}
};
long Prof_limit = 0;
volatile long Audio_task_pending = 0;
long Screen_w = 0;
ulong Screen_h = 0;
ulong Screen_ofs_l = 0;
ulong Screen_ofs_t = 0;
ulong Screen_ofs_r = 0;
ulong Screen_ofs_b = 0;
ulong Sched_flg BSS = {0};
uchar D_80139E64[0xC] BSS = {0};
OSTimer Audio_crit_timer BSS = {0};
OSTimer Audio_pri_timer BSS = {0};
uchar D_80139EB0[0x40] BSS = {0};
OSTimer Rumble_tick_timer BSS = {0};
OSMesgQueue Sys_mq BSS = {0};
uchar D_80139F28[0x8] BSS = {0};
OSMesgQueue Swap_mq BSS = {0};
uchar D_80139F48[0x8] BSS = {0};
OSMesgQueue Vsync_mq BSS = {0};
uchar D_80139F68[0x8] BSS = {0};
OSMesgQueue Dl0_done_mq BSS = {0};
uchar D_80139F88[0x8] BSS = {0};
OSMesgQueue Dl1_done_mq BSS = {0};
uchar D_80139FA8[0x8] BSS = {0};
OSMesgQueue Dl2_done_mq BSS = {0};
uchar D_80139FC8[0x8] BSS = {0};
OSMesgQueue Audio_done_mq BSS = {0};
uchar D_80139FE8[0x8] BSS = {0};
OSMesg Sys_msgs[20] BSS = {0};
OSMesg Swap_msg BSS = {0};
OSMesg Vsync_msg BSS = {0};
OSMesg Dl0_done_msg BSS = {0};
OSMesg Dl1_done_msg BSS = {0};
OSMesg Dl2_done_msg BSS = {0};
uchar D_8013A054[0xC] BSS = {0};
OSMesg Sub_thread_msgs[20] BSS = {0};
OSMesg Audio_done_msgs[20] BSS = {0};
OSMesgQueue Dl3_done_mq BSS = {0};
OSMesg Dl3_done_msg BSS = {0};
