/* getbits.c, bit level routines */

#include "common/common.h"
#include "block1/mpeg2dec.h"

#define PACK_START_CODE 0x1BA
#define SYSTEM_START_CODE 0x1BB
#define VIDEO_ELEMENTARY_STREAM 0x1E0
#define ISO_END_CODE 0x1B9

int biniosim_read(int fd, unsigned char **pBuf, int Size);

/* initialize buffer, call once before first getbits or showbits */
void Initialize_Buffer(void) {
  ld->Incnt = 0;
  ld->Rdptr = ld->Rdbfr + 2048;
  ld->Rdmax = ld->Rdptr;
  ld->Bitcnt = 0;
  ld->Bfr = 0;
  Flush_Buffer(0); /* fills valid data into bfr */
}

void Fill_Buffer(void) {
  int Buffer_Level;

  Buffer_Level = biniosim_read(ld->Infile, &ld->Rdbfr, 2048);
  ld->Rdptr = ld->Rdbfr;

  if (System_Stream_Flag) {
    ld->Rdmax -= 2048;
  }

  /* end of the bitstream file */
  if (Buffer_Level < 2048) {
    /* just to be safe */
    if (Buffer_Level < 0) {
      Buffer_Level = 0;
    }

    while (Buffer_Level & 3) {
      ld->Rdbfr[Buffer_Level++] = 0;
    }

    /* pad the buffer with sequence end codes */
    while (Buffer_Level < 2048) {
      ld->Rdbfr[Buffer_Level++] = SEQUENCE_END_CODE >> 24;
      ld->Rdbfr[Buffer_Level++] = SEQUENCE_END_CODE >> 16;
      ld->Rdbfr[Buffer_Level++] = SEQUENCE_END_CODE >> 8;
      ld->Rdbfr[Buffer_Level++] = SEQUENCE_END_CODE & 0xff;
    }
  }
}

/* MPEG-1 system layer demultiplexer */
int Get_Byte(void) {
  while (ld->Rdptr >= ld->Rdbfr + 2048) {
    biniosim_read(ld->Infile, &ld->Rdbfr, 2048);
    ld->Rdptr -= 2048;
    ld->Rdmax -= 2048;
  }
  return *ld->Rdptr++;
}

/* extract a 16-bit word from the bitstream buffer */
int Get_Word(void) {
  int Val;

  Val = Get_Byte();
  return (Val << 8) | Get_Byte();
}

int Get_Long(void) {
  int i;

  i = Get_Word();
  return (i << 16) | Get_Word();
}

/* parse system layer, ignore everything we don't need */
void Next_Packet(void) {
  unsigned int code;
  int l;

  for (;;) {
    code = Get_Long();

    switch (code) {
      case PACK_START_CODE: /* pack header */
        /* skip pack header (system_clock_reference and mux_rate) */
        ld->Rdptr += 8;
        break;
      case VIDEO_ELEMENTARY_STREAM:
        code = Get_Word(); /* packet_length */
        ld->Rdmax = ld->Rdptr + code;

        /* parse MPEG-1 packet header */
        while ((code = Get_Byte()) == 0xFF) {
        }

        /* stuffing bytes */
        if (code >= 0x40) {
          /* skip STD_buffer_scale */
          ld->Rdptr++;
          code = Get_Byte();
        }

        if (code >= 0x30) {
          /* skip presentation and decoding time stamps */
          ld->Rdptr += 9;
        } else if (code >= 0x20) {
          /* skip presentation time stamps */
          ld->Rdptr += 4;
        }
        return;
      case ISO_END_CODE: /* end */
        /* simulate a buffer full of sequence end codes */
        l = 0;
        while (l < 2048) {
          ld->Rdbfr[l++] = SEQUENCE_END_CODE >> 24;
          ld->Rdbfr[l++] = SEQUENCE_END_CODE >> 16;
          ld->Rdbfr[l++] = SEQUENCE_END_CODE >> 8;
          ld->Rdbfr[l++] = SEQUENCE_END_CODE & 0xff;
        }
        ld->Rdptr = ld->Rdbfr;
        ld->Rdmax = ld->Rdbfr + 2048;
        return;
      default:
        if (code >= SYSTEM_START_CODE) {
          /* skip system headers and non-video packets */
          code = Get_Word();
          ld->Rdptr += code;
        }
        break;
    }
  }
}

/* return next n bits (right adjusted) without advancing */
unsigned int Show_Bits(int N) {
  return ld->Bfr >> (32 - N);
}

/* return next bit (could be made faster than Get_Bits(1)) */
unsigned int Get_Bits1(void) {
  return Get_Bits(1);
}

/* advance by n bits */
void Flush_Buffer(int N) {
  int Incnt;

  ld->Bfr <<= N;

  Incnt = ld->Incnt -= N;

  if (Incnt <= 24) {
    if (System_Stream_Flag && (ld->Rdptr >= ld->Rdmax - 4)) {
      do {
        if (ld->Rdptr >= ld->Rdmax) {
          Next_Packet();
        }
        ld->Bfr |= Get_Byte() << (24 - Incnt);
        Incnt += 8;
      } while (Incnt <= 24);
    } else if (ld->Rdptr < ld->Rdbfr + 2044) {
      do {
        ld->Bfr |= *ld->Rdptr++ << (24 - Incnt);
        Incnt += 8;
      } while (Incnt <= 24);
    } else {
      do {
        if (ld->Rdptr >= ld->Rdbfr + 2048) {
          Fill_Buffer();
        }
        ld->Bfr |= *ld->Rdptr++ << (24 - Incnt);
        Incnt += 8;
      } while (Incnt <= 24);
    }
    ld->Incnt = Incnt;
  }
}

void Flush_Buffer32(void) {
  int Incnt;

  ld->Bfr = 0;

  Incnt = ld->Incnt;
  Incnt -= 32;

  if (System_Stream_Flag && (ld->Rdptr >= ld->Rdmax - 4)) {
    while (Incnt <= 24) {
      if (ld->Rdptr >= ld->Rdmax) {
        Next_Packet();
      }
      ld->Bfr |= Get_Byte() << (24 - Incnt);
      Incnt += 8;
    }
  } else {
    while (Incnt <= 24) {
      if (ld->Rdptr >= ld->Rdbfr + 2048) {
        Fill_Buffer();
      }
      ld->Bfr |= *ld->Rdptr++ << (24 - Incnt);
      Incnt += 8;
    }
  }
  ld->Incnt = Incnt;
}

/* return next n bits (right adjusted) */
unsigned int Get_Bits(int N) {
  unsigned int Val;

  Val = Show_Bits(N);
  Flush_Buffer(N);

  return Val;
}

unsigned int Get_Bits32(void) {
  unsigned int l;

  l = Show_Bits(32);
  Flush_Buffer32();

  return l;
}
