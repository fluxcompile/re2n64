#include "table0.h"

#define STAT_XA_PLAY 0x20

typedef struct {
    u32 offset;
    u32 size;
} FileEntry;

extern struct {
    u8 pad[0x19A5C];
    u32 Status_flg;
} G;

extern u16 *pVo_id;
extern u8 Volume_Vo;

extern Table0Entry *Table0_entry(s32 block);
extern void Vram_clr(u32 rom, void *ram, u32 size);
extern u8 *Heap_alloc(u32 size);
extern s32 voice_start(s32 id, s32 rate, s32 pan, u8 vol, s32 prio, s32 a5, s32 a6);
void Xa_control(void);
s32 File_read(s32 id, void *dst, s32 n, char *name);
u32 *Kan_unpack(u16 id, u32 *dst);
u32 *Seq_unpack(u16 id, u32 *dst);
typedef struct {
    u32 w[0x16];
} Unzip;

extern u8 *pZbuf;
extern Unzip *Unzip_init(Unzip *u);
extern void Unzip_end(Unzip *u, s32 flags);
extern u32 Unzip_inflate(Unzip *u, u32 src, void *dst, u32 size);
s32 Rle_decode8(u8 *dst, u8 *src);
s32 Rle_decode16(u16 *dst, u16 *src);
s32 Rle_decode32(u32 *dst, s32 *src);
extern u32 pRoom_buf;
extern u8 voice_checkactive(s32 handle);
extern void voice_stop(s32 handle);

void Xa_control_stop(void);
void Xa_control_init(void);
void Xa_control_play(void);
void Xa_control_end(void);

u8 *pFile_dir = NULL;
u32 File_dir_size = 0;
u32 File_num = 0;
char *pFile_dir_name = "Not Loaded";
u32 D_80012870 = 0;
FileEntry *pFile_entry = NULL;
s32 Xa_voice = -1;
s32 D_8001287C = 0;
s32 D_80012880 = 0;
u32 Xa_rtn_no = 0;
u8 Cd_vol = 0;
void (*xa_control_tbl[])(void) = { Xa_control_stop, Xa_control_init, Xa_control_play, Xa_control_end };
u16 *pBits_src = NULL;
u32 Bits_buf = 0;
s32 Bits_cnt = 32;
u32 File_rom_base = 0;
u32 File_tmp_top = 0;

u32 File_rom_addr(s32 i) {
    return File_rom_base + pFile_entry[i].offset;
}

void File_dir_init(void) {
    u32 buf[0x40];
    u32 *hdr;
    u32 size;
    u32 n;
    Table0Entry *e = Table0_entry(0x43);

    hdr = (u32 *)(((u32)buf + 7) & ~7);
    File_rom_base = e->rom;
    Vram_clr(File_rom_base, hdr, 0x28);
    n = hdr[0];
    File_num = n;
    size = n * 8 + 0x28;
    File_dir_size = size;
    pFile_dir = Heap_alloc(size);
    Vram_clr(File_rom_base, pFile_dir, size);
    D_80012870 = 0;
    pFile_entry = (FileEntry *)(pFile_dir + 0x28);
    pFile_dir_name = (char *)(pFile_dir + 8);
    G.Status_flg &= ~STAT_XA_PLAY;
}

void Cd_init(void) {
    Xa_rtn_no = 0;
    G.Status_flg &= ~STAT_XA_PLAY;
}

void Cd_system_control(void) {
    Xa_control();
}

void Xa_play(s32 unused, s32 i) {
    if (pVo_id == NULL) {
        return;
    }
    do {
        G.Status_flg |= STAT_XA_PLAY;
    } while (0);
    Xa_rtn_no = 1;
    i = pVo_id[i];
    if (i & 0x8000) {
        Xa_voice = voice_start(i & 0x7FFF, 8000, 0x7F, (u32)(Cd_vol * Volume_Vo) / 100, 0x3F, 0, 0);
    } else {
        Xa_voice = voice_start((u16)i, 16000, 0x7F, (u32)(Cd_vol * Volume_Vo) / 100, 0x3F, 0, 0);
    }
}

void Xa_stop(void) {
    if (voice_checkactive(Xa_voice)) {
        voice_stop(Xa_voice);
    }
    Xa_rtn_no = 3;
}

void Xa_control(void) {
    xa_control_tbl[Xa_rtn_no]();
}

void Xa_control_stop(void) {
    Xa_rtn_no = 0;
    G.Status_flg &= ~STAT_XA_PLAY;
}

void Xa_control_init(void) {
    Xa_rtn_no = 2;
}

void func_80004C24(void) {
}

void func_80004C2C(void) {
}

void Xa_control_play(void) {
    if (!voice_checkactive(Xa_voice)) {
        Xa_rtn_no = 3;
    }
}

void Xa_control_end(void) {
    Xa_rtn_no = 0;
    G.Status_flg &= ~STAT_XA_PLAY;
}

u32 File_check(s32 i) {
    u32 trailer[2];
    u32 size = pFile_entry[i].size;
    u32 rom = File_rom_base + pFile_entry[i].offset;

    if (size == 0) {
        return 0;
    }
    if (size & 1) {
        size++;
    }
    Vram_clr(rom + size, trailer, 8);
    return trailer[1];
}

s32 File_read(s32 id, void *dst, s32 n, char *name) {
    Unzip u;
    u16 trailer[4];
    u32 size;
    u32 rom;

    Unzip_init(&u);
    if (id == 0xFFFF || id == -1 || (size = pFile_entry[id].size) == 0) {
        Unzip_end(&u, 2);
        return 0;
    }
    rom = File_rom_base;
    if ((s32)pFile_entry[id].offset < 0) {
        __asm__ volatile("break 0");
    }
    rom += pFile_entry[id].offset;
    if (size & 1) {
        size++;
    }
    Vram_clr(rom + size, trailer, 8);
    switch ((s16)(trailer[0] - 1)) {
        case 0:
            Vram_clr(rom, dst, size);
            size = pFile_entry[id].size;
            break;
        case 1:
            Vram_clr(rom, pZbuf, size);
            size = Rle_decode8(dst, pZbuf);
            break;
        case 3:
            Vram_clr(rom, pZbuf, size);
            size = Rle_decode16(dst, (u16 *)pZbuf);
            break;
        case 7:
            Vram_clr(rom, pZbuf, size);
            size = Rle_decode32(dst, (s32 *)pZbuf);
            break;
        case 15:
            size = Unzip_inflate(&u, rom, dst, pFile_entry[id].size);
            break;
    }
    Unzip_end(&u, 2);
    return size;
}

s32 File_read_sabun(s32 id, void *dst, s32 n, char *name) {
    return File_read(id, dst, n, name);
}

u32 File_read_part(s32 id, void *dst, u32 offset, u32 size) {
    u32 rom;
    u32 fsize;

    if (id == 0xFFFF || id == -1) {
        return 0;
    }
    rom = File_rom_base;
    fsize = pFile_entry[id].size;
    if ((s32)pFile_entry[id].offset < 0 || fsize == 0) {
        __asm__ volatile("break 0");
    }
    rom += pFile_entry[id].offset + offset;
    if (fsize & 1) {
        fsize++;
    }
    Vram_clr(rom, dst, size);
    return fsize;
}

void Cd_seek(void) {
}

void Cd_cdsync_cb(void) {
}

void Cd_ready_cb(void) {
}

void Cd_set_stereo_80004F98(void) {
}

void Set_volume(u8 vol) {
    Cd_vol = vol;
}

void Change_volume(void) {
}

s32 Rle_decode8(u8 *dst, u8 *src) {
    u8 *start = dst;
    s8 n;

    do {
        n = *src++;
        if (n > 0) {
            n--;
            while (n != -1) {
                *dst++ = *src++;
                n--;
            }
        } else if (n < 0) {
            u8 v = *src++;

            n++;
            while (n != 1) {
                *dst++ = v;
                n++;
            }
        }
    } while (n != 0);
    return dst - start;
}

s32 Rle_decode16(u16 *dst, u16 *src) {
    u16 *start = dst;
    s16 n;

    do {
        n = *src++;
        if (n > 0) {
            n--;
            while (n != -1) {
                *dst++ = *src++;
                n--;
            }
        } else if (n < 0) {
            u16 v = *src++;

            n++;
            while (n != 1) {
                *dst++ = v;
                n++;
            }
        }
    } while (n != 0);
    return (u8 *)dst - (u8 *)start;
}

s32 Rle_decode32(u32 *dst, s32 *src) {
    u32 *start = dst;
    s32 n;

    do {
        n = *src++;
        if (n > 0) {
            n--;
            while (n != -1) {
                *dst++ = *src++;
                n--;
            }
        } else if (n < 0) {
            u32 v = *src++;

            n++;
            while (n != 1) {
                *dst++ = v;
                n++;
            }
        }
    } while (n != 0);
    return (u8 *)dst - (u8 *)start;
}

u32 File_read_top(u16 id) {
    u32 size = File_check(id);

    File_tmp_top = (File_tmp_top - size) & ~7;
    if (File_read(id, (void *)File_tmp_top, 0, NULL) == 0) {
        __asm__ volatile("break 0");
    }
    return size;
}

u32 *Kan_unpack(u16 id, u32 *dst) {
    u32 *out;
    u32 *p;
    u16 *h;
    u16 *src;
    s32 count;
    s32 unit;
    s32 size;

    File_read_top(id);
    out = dst;
    h = (u16 *)File_tmp_top;
    *out++ = h[0] | (h[1] << 16);
    h += 2;
    *out++ = h[0] | (h[1] << 16);
    h += 2;
    src = h;
    count = *src++;
    unit = ((u16 *)dst)[2];
    for (;;) {
        u32 file;
        u32 rep;

        count--;
        if (count == -1) {
            break;
        }
        file = *src++;
        rep = (file >> 12) + 1;
        file &= 0xFFF;
        if (file == 0) {
            s32 n;

            n = ((u32)(rep * unit) >> 2) - 1;
            while (n != -1) {
                *out++ = 0;
                n--;
            }
        } else {
            s32 n;

            p = out;
            out = (u32 *)(((u32)p + 7) & ~7);
            size = File_read(file, out, 0, NULL);
            if (out != p) {
                u32 *q = p;

                n = size >> 2;
                n--;
                while (n != -1) {
                    *q++ = *out++;
                    n--;
                }
                out = p + (size >> 2);
            } else {
                out += size >> 2;
            }
            if (rep >= 2) {
                n = (u32)((rep - 1) * size) >> 2;
                n--;
                while (n != -1) {
                    *out++ = *p++;
                    n--;
                }
            }
        }
    }
    if (File_tmp_top < (u32)out) {
        __asm__ volatile("break 0");
    }
    return out;
}

void Bits_init(u16 *src) {
    pBits_src = src;
    Bits_buf = *pBits_src++;
    Bits_buf |= *pBits_src++ << 16;
    Bits_cnt = 32;
}

static inline u32 getbits(s32 n) {
    u32 v = Bits_buf & ((1 << n) - 1);

    Bits_buf >>= n;
    Bits_cnt -= n;
    if (Bits_cnt < 16) {
        Bits_buf |= *pBits_src++ << Bits_cnt;
        Bits_cnt += 16;
    }
    return v;
}

u32 *Seq_unpack(u16 id, u32 *dst) {
    u32 *start;
    u32 *out;
    u32 *tbl;
    s32 n;
    u32 acc;
    s32 count;
    s32 delta;
    s32 rep;
    s32 skip;
    u32 f;
    u32 bits;

    File_read_top(id);
    Bits_init((u16 *)File_tmp_top);
    n = getbits(8);
    start = dst;
    out = dst;
    for (;;) {
        u32 a;
        u32 b;

        n--;
        if (n == -1) {
            break;
        }
        a = getbits(9);
        b = getbits(15);
        *out++ = a | (b << 16);
    }
    tbl = out;
    *out = getbits(12);
    acc = *out++;
    acc <<= 1;
    for (;;) {
        if (Bits_buf & 1) {
            getbits(1);
            count = 1;
        } else if (Bits_buf & 2) {
            getbits(2);
            count = 2;
        } else if (Bits_buf & 4) {
            getbits(3);
            count = 3;
        } else if (Bits_buf & 8) {
            count = getbits(12) >> 4;
        } else if (Bits_buf & 0x10) {
            count = getbits(16) >> 5;
        } else {
            getbits(16);
            break;
        }
        if (Bits_buf & 1) {
            getbits(1);
            delta = 2;
        } else if (Bits_buf & 2) {
            getbits(2);
            delta = 1;
        } else if (Bits_buf & 4) {
            getbits(3);
            delta = 0;
        } else if (Bits_buf & 8) {
            delta = getbits(8) >> 4;
        } else if (Bits_buf & 0x10) {
            delta = getbits(14) >> 5;
        } else if (Bits_buf & 0x20) {
            getbits(6);
            delta = ~getbits(2);
        } else {
            getbits(7);
            delta = getbits(12) | ~0xFFF;
        }
        acc &= ~1;
        count--;
        while (count != -1) {
            acc += delta;
            *out++ = acc >> 1;
            count--;
        }
    }
    for (;;) {
        f = Bits_buf;
        if (f & 1) {
            getbits(1);
            rep = 1;
        } else if (f & 2) {
            rep = getbits(10) >> 2;
        } else {
            getbits(16);
            break;
        }
        f = Bits_buf;
        if (f & 1) {
            skip = getbits(5) >> 1;
        } else if (f & 2) {
            skip = (getbits(8) >> 2) + 0x10;
        } else if (f & 4) {
            skip = (getbits(13) >> 3) + 0x50;
        }
        f = getbits(3);
        bits = 0;
        if (f & 1) {
            bits = getbits(4) << 12;
        }
        if (f & 2) {
            bits |= getbits(8) << 16;
        }
        if (f & 4) {
            bits |= getbits(8) << 24;
        }
        tbl += skip;
        rep--;
        while (rep != -1) {
            *tbl++ |= bits;
            rep--;
        }
        tbl--;
    }
    *out = (u8 *)out - (u8 *)start;
    out++;
    if (File_tmp_top < (u32)out) {
        __asm__ volatile("break 0");
    }
    return out;
}

u32 Seq_load(u16 id, u32 arg1) {
    u32 end;

    if (id == 0xFFFF) {
        return arg1;
    }
    File_tmp_top = pRoom_buf + 0xAF800;
    end = (u32)Seq_unpack(id, (u32 *)arg1);
    if (File_tmp_top < end) {
        __asm__ volatile("break 0");
    }
    return end;
}

u32 Kan_load(u16 id, u32 arg1) {
    u32 end;

    if (id == 0xFFFF) {
        return arg1;
    }
    File_tmp_top = pRoom_buf + 0xAF800;
    end = (u32)Kan_unpack(id, (u32 *)arg1);
    if (File_tmp_top < end) {
        __asm__ volatile("break 0");
    }
    return end;
}

u32 *Rbj_file_load(u16 id, u32 *dst) {
    u32 *tiles[6];
    u32 *heads[6];
    u32 *src;
    u32 *save;
    u32 *base;
    u32 *out;
    s32 count;
    s32 n;
    s32 i;

    if (id == 0xFFFF) {
        return dst;
    }
    File_tmp_top = pRoom_buf + 0xAF800;
    File_read_top(id);
    base = dst;
    out = dst;
    save = (u32 *)File_tmp_top;
    out++;
    src = save;
    count = *src++;
    *out++ = count;
    n = count;
    i = 0;
    for (;;) {
        u32 w;
        u32 v;
        u32 lo;

        n--;
        if (n == -1) {
            break;
        }
        File_tmp_top = (u32)save;
        w = *src++;
        v = *src++;
        heads[i] = out;
        lo = w & 0xFFFF;
        *out++ = v;
        out = Kan_unpack((w >> 16) + 0x49B, out);
        tiles[i] = out;
        out = Seq_unpack(lo + 0x49B, out);
        i++;
    }
    *base = (out - base) << 2;
    for (n = 0; n < count; n++) {
        *out++ = (heads[n] - base) << 2;
        *out++ = (tiles[n] - base) << 2;
    }
    if (File_tmp_top < (u32)out) {
        __asm__ volatile("break 0");
    }
    return out;
}
