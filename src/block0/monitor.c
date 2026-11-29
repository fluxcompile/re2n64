#include "common/common.h"
#include "common/ultra.h"

typedef struct {
  ushort Tcb_status;
  short Tcb_sleep_ctr;
  uchar unk_4[4];
  OSThread Tcb_th;
  void (*pTcb_pc)();
  OSId Tcb_id;
  void *pTcb_sp;
  short unk_1c4;
  short unk_1c6;
} TASK;

typedef struct {
  TASK Task[2];
  TASK *pCtcb;
} MONITOR;

typedef struct {
  uchar File_no;
  void (*Func)();
} LD_TASK;

extern char Title[];
extern char Ovl_area[];
void Em23f();
void Game_loop();
void Movie_task();
LD_TASK Ld_task_tbl[9] = {
  {2, (void *)0x80180CD0},
  {3, (void *)&Title},
  {4, (void *)&Ovl_area},
  {10, (void *)&Ovl_area},
  {5, (void *)0x8017B4A4},
  {8, Movie_task},
  {7, Em23f},
  {6, Game_loop},
  {9, Status}
};
volatile MONITOR Monitor = {
  {
    {
      0, 0, {0, 0, 0, 0},
      {
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        {
          0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
        }
      },
      0, 0, 0, 0, 0
    },
    {
      0, 0, {0, 0, 0, 0},
      {
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        {
          0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}},
          {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}, {{0.0f, 0.0f}}
        }
      },
      0, 0, 0, 0, 0
    }
  },
  0
};
OSMesg Sched_back_msg[1] BSS = {0};
uchar D_80139B24[0xC] BSS = {0};
OSMesgQueue Sched_back_mq BSS = {0};
uchar D_80139B48[0x48] BSS = {0};

void func_8004CA10(void) {
  for (;;) {
  }
}

extern OSThread Sched_thread;

extern ulong Task_thread0_stack[], Task_thread1_stack[];

void *Table0_entry(ulong File_no); /* the file's ROM entry */
typedef struct {
  long Pos;
  long Size;
  void *pDst;
} CD_READ;

ulong Rom_read(CD_READ *p); /* loads it, returning its size */
void Task_execute(ulong Level, void *pFuncall);

void Task_chain(void *pFuncall);

void Unzip_init_heap(void *pWork, void *p);

void Unzip_inflate(void *pWork, long Pos, void *pDst, long Size);

void Unzip_end(void *pWork, long a);

void Init_scheduler(void) {
  osCreateMesgQueue(&Sched_back_mq, Sched_back_msg, 1);
  Monitor.Task[0].Tcb_id = 4;
  Monitor.Task[1].Tcb_id = 5;
  Monitor.Task[0].pTcb_sp = Task_thread0_stack + 2048;
  Monitor.Task[1].pTcb_sp = Task_thread1_stack + 1024;
  Monitor.Task[0].Tcb_status = 0;
  Monitor.Task[1].Tcb_status = 0;
  Monitor.Task[0].unk_1c4 = 0;
  Monitor.Task[1].unk_1c4 = 0;
}

static inline void Th_create(OSId Id, void (*pPc)(void *), void *pSp, OSPri Pri) {
  osCreateThread(&Monitor.pCtcb->Tcb_th, Id, pPc, NULL, pSp, Pri);
}

void Scheduler(void) {
  long i;

  i = 0;
  for (;;) {
    OSIntMask Mask;
    OSMesg Msg;

    if (i >= 2) {
      break;
    }
    Monitor.pCtcb = &Monitor.Task[i];
    switch (Monitor.pCtcb->Tcb_status) {
      case 2:
        Mask = __osDisableInt();
        Th_create(Monitor.pCtcb->Tcb_id, Monitor.pCtcb->pTcb_pc, Monitor.pCtcb->pTcb_sp,
                  osGetThreadPri(&Sched_thread) + 1);
        __osRestoreInt(Mask);
        Monitor.pCtcb->Tcb_status = 0x7f;
        osStartThread(&Monitor.pCtcb->Tcb_th);
        osRecvMesg(&Sched_back_mq, &Msg, OS_MESG_BLOCK);
        break;
      case 1:
        if (--Monitor.pCtcb->Tcb_sleep_ctr > 0) {
          break;
        }
      case 4:
        Monitor.pCtcb->Tcb_status = 0x7f;
        osStartThread(&Monitor.pCtcb->Tcb_th);
        osRecvMesg(&Sched_back_mq, &Msg, OS_MESG_BLOCK);
        break;
    }
    i++;
  }
}

ulong Rom_read(CD_READ *p) {
  long Work[0x16];
  ulong n;

  if (p->Size) {
    Unzip_init_heap(Work, Cfb_draw);
    Unzip_inflate(Work, p->Pos, p->pDst, p->Size);
    n = Work[5];
    Unzip_end(Work, 2);
    return n;
  }
  return 0;
}

void Ld_task_run(ulong Task_no) {
  Rom_read(Table0_entry(Ld_task_tbl[Task_no].File_no));
  Ld_task_tbl[Task_no].Func();
}

ulong Task_lexecute(ulong Level, ulong Task_no) {
  ulong Size;

  Size = Rom_read(Table0_entry(Ld_task_tbl[Task_no].File_no));
  Task_execute(Level, Ld_task_tbl[Task_no].Func);
  return Size;
}

void Task_lchain(ulong Task_no) {
  Rom_read(Table0_entry(Ld_task_tbl[Task_no].File_no));
  Task_chain(Ld_task_tbl[Task_no].Func);
}

void Task_execute(ulong Level, void *pFuncall) {
  Monitor.Task[Level].pTcb_pc = pFuncall;
  Monitor.Task[Level].Tcb_status = 2;
}

void Task_sleep(ulong Sleep_counter) {
  Monitor.pCtcb->Tcb_sleep_ctr = Sleep_counter;
  Monitor.pCtcb->Tcb_status = 1;
  osJamMesg(&Sched_back_mq, NULL, OS_MESG_NOBLOCK);
  osStopThread(NULL);
}

void Task_exit(void) {
  Monitor.pCtcb->Tcb_status = 0;
  osJamMesg(&Sched_back_mq, NULL, OS_MESG_NOBLOCK);
  osStopThread(NULL);
}

void Task_kill(ulong Level) {
  Monitor.Task[Level].Tcb_status = 0;
}

void Task_chain(void *pFuncall) {
  TASK *pCt = Monitor.pCtcb;

  if (pCt) {
    pCt->pTcb_pc = pFuncall;
    pCt->Tcb_status = 2;
    osJamMesg(&Sched_back_mq, NULL, OS_MESG_NOBLOCK);
    osStopThread(NULL);
  }
}

void Task_suspend(ulong Level) {
  Monitor.Task[Level].Tcb_status |= 0x40;
}

void Task_signal(ulong Level) {
  Monitor.Task[Level].Tcb_status &= ~0x40;
}

ulong Task_status(ulong Level) {
  return Monitor.Task[Level].Tcb_status;
}
