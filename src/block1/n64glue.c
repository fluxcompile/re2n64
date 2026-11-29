#include "common/common.h"
#include "block1/mpeg2dec.h"

ulong Bin_ofs = 0;
ulong Bin_buf = 0;
ulong Bin_buf_left = 0;
ulong Bin_file_left = 0;
ulong Fb_addr[2] = {0};
volatile uchar Fb_shown = 0;
unsigned char *display_frame[3] = {0};

void *Movie_alloc(ulong Size);
void osInvalDCache(void *Addr, ulong Size);
void File_read_part(int fd, void *Addr, ulong Ofs, ulong Size, ulong, void *Mq);
void osWritebackDCacheAll();
void biniosim_refresh_buffer(int fd);

extern ulong pFrame_buf;
extern ulong pFrame_buf2;
void Movie_alloc_init(void);
void Rsp_area_setup(ulong Width, ulong Height, ulong Stride, ulong a, ulong b);
void Rsp_fb_copy_task_set(ulong Width, ulong Height, ulong Stride, ulong a, ulong b);

void biniosim_init(void) {
  Bin_ofs = 0;
  Bin_buf_left = 0;
  Bin_buf = (ulong)Movie_alloc(0x1000);
}

void biniosim_refresh_buffer(int fd) {
  if (!Bin_buf_left) {
    osInvalDCache((void *)Bin_buf, 0x1000);
    File_read_part(fd, (void *)Bin_buf, Bin_ofs, 0x1000, 0, "biniosim_refresh_buffer: read error.");
    Bin_buf_left = 0x1000;
    Bin_ofs += Bin_buf_left;
  }
}

int biniosim_open(int fd) {
  Bin_file_left = File_check(fd);
  biniosim_refresh_buffer(fd);
  return fd;
}

int biniosim_read(int fd, unsigned char **pBuf, int Size) {
  if (!Bin_buf_left) {
    biniosim_refresh_buffer(fd);
  }
  *pBuf = (unsigned char *)(Bin_buf + (0x1000 - Bin_buf_left));
  Bin_buf_left -= Size;
  if (Bin_file_left < Size) {
    Size = Bin_file_left;
  }
  Bin_file_left -= Size;
  return Size;
}

int biniosim_close(void) {
  return 0;
}

void Mem_fill64(unsigned long long *p, ulong Size, ulong Val) {
  ulong i;

  Size >>= 3;
  for (i = 0; i < Size; i++) {
    *p++ = Val;
  }
  osWritebackDCacheAll();
}

void Write_Frame(unsigned char *src[]) {
  display_frame[0] = src[0];
  display_frame[1] = src[1];
  display_frame[2] = src[2];
}

void Movie_part_open(int fd) {
  Movie_alloc_init();
  biniosim_init();
  ld = &base;
  Fb_addr[0] = pFrame_buf;
  Fb_addr[1] = pFrame_buf2;
  base.Infile = biniosim_open(fd);
  Rsp_area_setup(Movie_tbl[Movie_playing].Width, Movie_tbl[Movie_playing].Height, Movie_tbl[Movie_playing].Stride,
                Movie_tbl[Movie_playing].Buf_height, 1);
  Rsp_fb_copy_task_set(Movie_tbl[Movie_playing].Width, Movie_tbl[Movie_playing].Height, Movie_tbl[Movie_playing].Stride,
                Movie_tbl[Movie_playing].Buf_height, 1);
}

void func_8017B7A0(void) {
}
