#include "bss.h"

u8 leoDiskStack[OS_PIM_STACKSIZE] BSS = {0};

OSPiHandle LeoDiskHandle BSS = {0};
OSPiHandle *__osDiskHandle BSS = 0;
u32 D_80016228[2] BSS = {0};

OSPifRam _MotorStartData[MAXCONTROLLERS] BSS = {0};
u8 _motorstartbuf[32] BSS = {0};
OSPifRam _MotorStopData[MAXCONTROLLERS] BSS = {0};
u8 _motorstopbuf[32] BSS = {0};

OSPifRam __osPfsPifRam BSS = {0};
