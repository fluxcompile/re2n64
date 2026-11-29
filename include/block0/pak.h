#ifndef BLOCK0_PAK_H
#define BLOCK0_PAK_H

#include "common/ultra.h"

typedef struct {
  ulong Type;
  void *pData;
} PAK_MSG;

typedef struct {
  long Ch;
  long *pResult;
  OSMesgQueue *pMq;
} PAK_MOTOR_INIT;

typedef struct {
  long Ch;
  ulong Time;
  ulong On;
  ulong Off;
  ulong Cnt;
  OSMesgQueue *pMq;
} RUMBLE_JOB;

void Pak_request(PAK_MSG *pMsg);

#endif
