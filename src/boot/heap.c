#include <PR/ultratypes.h>

#define BSS __attribute__((section(".bss")))

typedef struct {
    u8 *addr;
    u32 size;
    u32 used;
} HeapBlock;

u8 *Boot_heap_base BSS;
u8 *Boot_heap_top BSS;
u8 *D_800138A8 BSS;
HeapBlock Boot_heap_blk[128] BSS __attribute__((aligned(16)));
u8 *Boot_heap_end BSS;
u32 Boot_heap_num BSS;

void Boot_heap_init(u8 *base) {
    Boot_heap_base = base;
    D_800138A8 = base;
    Boot_heap_num = 0;
    Boot_heap_top = base;
}

u8 *Boot_heap_alloc(u32 size) {
    u32 i;
    HeapBlock *b;
    u8 *p;

    if (size & 3) {
        size = (size + 7) & ~7;
    }
    for (i = 0; i < Boot_heap_num; i++) {
        b = &Boot_heap_blk[i];
        if (b->used == 0 && b->size >= size) {
            b->used = 1;
            if (i == Boot_heap_num - 1) {
                b->size = size;
            }
            return b->addr;
        }
    }
    {
        HeapBlock *t = Boot_heap_blk;

        b = &t[Boot_heap_num];
    }
    b->addr = Boot_heap_top;
    b->size = size;
    b->used = 1;
    Boot_heap_num++;
    Boot_heap_top += size;
    Boot_heap_end = Boot_heap_top;
    return b->addr;
}

void Boot_heap_free(u8 *addr) {
    u32 i;

    for (i = 0; i < Boot_heap_num; i++) {
        if (addr == Boot_heap_blk[i].addr) {
            Boot_heap_blk[i].used = 0;
            if (i == Boot_heap_num) {
                Boot_heap_num = i - 1;
            }
            return;
        }
    }
}

void func_80001508(void) {
}
