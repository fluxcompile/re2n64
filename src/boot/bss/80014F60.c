#include "bss.h"

OSTimer __osEepromTimer BSS = {0};
OSMesgQueue __osEepromTimerQ BSS = {0};
OSMesg __osEepromTimerMsg BSS = 0;
u8 __osMaxControllers BSS = 0;
OSPifRam __osContPifRam BSS = {0};
u8 __osContLastCmd BSS = 0;
u8 D_80014FE4[0xC] BSS = {0};
u32 __osFinalrom BSS = 0;
