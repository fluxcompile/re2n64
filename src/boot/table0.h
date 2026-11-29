#ifndef BOOT_TABLE0_H
#define BOOT_TABLE0_H

#include <PR/ultratypes.h>

typedef struct {
    u32 rom;
    u32 size;
    u32 vram;
    u32 vram_end;
} Table0Entry;

#endif
