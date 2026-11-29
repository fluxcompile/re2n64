#include "table0.h"
#include <PR/os_pi.h>

typedef struct {
    u8 pad[0x58];
} Inflater;

extern u32 Boot_heap_base[];
extern u32 rspbootTextStart[];
extern u32 Block0_bss_start[];
extern u8 Block0_bss_end[];
extern u32 Door_busy;
extern u32 Rumble_tick_flg;
extern s32 osTvType;

const char Build_stamp[] = "RE.093099.1542";
const char *pBuild_stamp = Build_stamp;

extern void Watch_set(u32 watch);
extern Table0Entry *Table0_entry(s32 block);
extern void Unzip_init_heap(Inflater *z, u8 *work);
extern void Unzip_inflate(Inflater *z, u8 *src, u32 dst, u32 size);
extern void Unzip_end(Inflater *z, s32 mode);
extern void Idle_start(void);
extern void osInitialize(void);

void Block0_load(void);

void Boot_main(void) {
    u32 *p = Boot_heap_base;
    s32 n = rspbootTextStart - Boot_heap_base;

    n--;
    while (n != -1) {
        *p++ = 0;
        n--;
    }
    Watch_set(0);
    osInitialize();
    if (osTvType == 0) {
        s32 stop = 0;

        while (stop == 0) {
        }
    }
    Block0_load();
}

void Block0_load(void) {
    Inflater z;
    Table0Entry *e = Table0_entry(1);
    u8 *buf = Block0_bss_end;
    u32 size;
    u32 *p;
    s32 n;

    buf = (u8 *)(((u32)buf + 7) & ~7);
    Door_busy = 0;
    Rumble_tick_flg = 0;
    size = e->size + (e->size & 1);
    while (osPiGetStatus() & 7) {
    }
    osPiRawStartDma(OS_READ, e->rom & 0x0FFFFFFF, buf, size);
    while (osPiGetStatus() & 7) {
    }
    Unzip_init_heap(&z, (u8 *)(((u32)(buf + size) + 7) & ~7));
    Unzip_inflate(&z, buf, e->vram, e->size);
    Unzip_end(&z, 2);
    p = Block0_bss_start;
    n = (u32 *)Block0_bss_end - Block0_bss_start;
    n--;
    while (n != -1) {
        *p++ = 0;
        n--;
    }
    Idle_start();
}
