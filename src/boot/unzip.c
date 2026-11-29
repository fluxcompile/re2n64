#include <string.h>
#include <PR/ultratypes.h>
#include "zlib/zlib.h"

#define UNZIP_BUF_SIZE 0x8000

typedef struct {
    z_stream z;
    s32 end;
    u32 size;
    s32 status;
    u8 *src;
    u32 left;
    u8 *buf;
    u8 *dst;
} Unzip;

extern u8 *pZbuf;
extern u32 Door_busy;
extern u32 Rumble_tick_flg;

extern void Boot_heap_init(u8 *base);
extern u8 *Boot_heap_alloc(u32 size);
extern void Boot_heap_free(u8 *addr);
extern void Task_sleep(s32 arg);
extern void Vram_clr(u8 *rom, u8 *ram, u32 size);
extern void Heap_free_lock(Unzip *u);

u32 Unzip_fill(Unzip *u);
u32 Unzip_flush(Unzip *u);

u8 *pUnzip_heap = NULL;

Unzip *Unzip_init(Unzip *u) {
    u->z.zalloc = Z_NULL;
    u->z.zfree = Z_NULL;
    u->z.opaque = Z_NULL;
    if (pUnzip_heap == NULL) {
        pUnzip_heap = pZbuf;
    }
    Boot_heap_init(pUnzip_heap);
    u->buf = Boot_heap_alloc(UNZIP_BUF_SIZE);
    return u;
}

Unzip *Unzip_init_heap(Unzip *u, u8 *heap) {
    u->z.zalloc = Z_NULL;
    u->z.zfree = Z_NULL;
    u->z.opaque = Z_NULL;
    Boot_heap_init(heap);
    u->buf = Boot_heap_alloc(UNZIP_BUF_SIZE);
    return u;
}

void Unzip_end(Unzip *u, s32 flags) {
    Boot_heap_free(u->buf);
    if (flags & 1) {
        Heap_free_lock(u);
    }
}

u32 Unzip_inflate(Unzip *u, u8 *src, u8 *dst, u32 size) {
    u->src = src;
    u->dst = dst;
    u->z.avail_out = UNZIP_BUF_SIZE;
    u->status = Z_OK;
    u->z.avail_in = 0;
    u->end = FALSE;
    u->size = size;
    u->left = size;
    u->z.next_out = u->dst;
    inflateInit(&u->z);
    for (;;) {
        s32 poll = Door_busy && Rumble_tick_flg;

        if (poll) {
            Task_sleep(1);
            Rumble_tick_flg = 0;
        }
        if (u->end) {
            goto done;
        }
        if (Unzip_fill(u) == 0) {
            break;
        }
        u->status = inflate(&u->z, Z_NO_FLUSH);
        Unzip_flush(u);
        if (u->status != Z_OK) {
            break;
        }
    }
    while (!u->end) {
        u->status = inflate(&u->z, Z_FINISH);
        if (Unzip_flush(u) == 0 || u->status != Z_OK) {
            break;
        }
    }
done:
    inflateEnd(&u->z);
    if (!u->end && (u32)u->status < 2) {
        u->status = Z_OK;
    }
    if (u->status != Z_OK) {
        __asm__ volatile("break 0");
    }
    return u->z.total_out;
}

u32 Unzip_fill(Unzip *u) {
    if (u->z.avail_in == 0) {
        u->z.next_in = u->buf;
        if (u->left > UNZIP_BUF_SIZE) {
            if ((u32)u->src & 0x30000000) {
                Vram_clr(u->src, u->buf, UNZIP_BUF_SIZE);
            } else {
                memcpy(u->buf, u->src, UNZIP_BUF_SIZE);
            }
            u->z.avail_in = UNZIP_BUF_SIZE;
            u->src += UNZIP_BUF_SIZE;
            u->left -= UNZIP_BUF_SIZE;
        } else {
            if ((u32)u->src & 0x30000000) {
                Vram_clr(u->src, u->buf, u->left + (u->left & 1));
            } else {
                memcpy(u->buf, u->src, u->left + (u->left & 1));
            }
            u->z.avail_in = u->left;
            u->src += u->left;
            u->left = 0;
        }
    }
    return u->z.avail_in;
}

u32 Unzip_flush(Unzip *u) {
    u32 n = UNZIP_BUF_SIZE - u->z.avail_out;

    if (n != 0) {
        u->z.avail_out = UNZIP_BUF_SIZE;
        u->dst += n;
        u->z.next_out = u->dst;
    }
    return n;
}
