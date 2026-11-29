/* the GSM 06.10 decoder's C half (libgsm's Gsm_Decoder) and the MORT frame reader */

#include "common/common.h"
#include "common/ultra.h"
#include "block0/stream.h"

void Gsm_RPE_Decoding(short xmaxcr, short Mcr, short *xMcr, short *erp);
void Gsm_Long_Term_Synthesis_Filtering(MORT_STATE *S, short Ncr, short bcr, short *erp);
void Gsm_Short_Term_Synthesis_Filter(MORT_STATE *S, const short *LARc, short *wt, short *s);
void Short_term_synthesis_sections(MORT_STATE *S, short *wt, short *s);

void Gsm_Short_Term_Synthesis_Filter(MORT_STATE *S, const short *LARc, short *wt, short *s) {
  short *LARpp = S->LARpp[S->j];

#define STEP(i, B, MIC, INVA) \
  LARpp[i] = (((((LARc[i] + (MIC)) << 10) - ((B) << 1)) * (INVA) + 16384) >> 15) << 1;

  STEP(0, 0, -32, 13107);
  STEP(1, 0, -32, 13107);
  STEP(2, 2048, -16, 13107);
  STEP(3, -2560, -16, 13107);
  STEP(4, 94, -8, 19223);
  STEP(5, -1792, -8, 17476);
  STEP(6, -341, -4, 31454);
  STEP(7, -1144, -4, 29708);
#undef STEP
  Short_term_synthesis_sections(S, wt, s);
  S->j ^= 1;
}

inline void Gsm_Decoder(MORT_STATE *S, short *LARcr, short *Ncr, short *bcr, short *Mcr, short *xmaxcr, short *xMcr,
                        short *s) {
  long j;
  short erp[40];

  for (j = 0; j <= 3; j++, xmaxcr++, bcr++, Ncr++, Mcr++, xMcr += 13) {
    Gsm_RPE_Decoding(*xmaxcr, *Mcr, xMcr, erp);
    Gsm_Long_Term_Synthesis_Filtering(S, *Ncr, *bcr, erp);
  }
  Gsm_Short_Term_Synthesis_Filter(S, LARcr, S->dp0, s);
}

long gsm_decode(MORT_STATE *S, uchar *c, short *target) {
  short LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[13 * 4];
  long i;

  LARc[0] = (c[0] & 0xF) << 2 | c[1] >> 6;
  LARc[1] = c[1] & 0x3F;
  LARc[2] = c[2] >> 3;
  LARc[3] = (c[2] & 0x7) << 2 | c[3] >> 6;
  LARc[4] = (c[3] >> 2) & 0xF;
  LARc[5] = (c[3] & 0x3) << 2 | c[4] >> 6;
  LARc[6] = (c[4] >> 3) & 0x7;
  LARc[7] = c[4] & 0x7;
  for (i = 0; i < 4; i++) {
    Nc[i] = c[i * 7 + 5] >> 1;
    bc[i] = (c[i * 7 + 5] & 0x1) << 1 | c[i * 7 + 6] >> 7;
    Mc[i] = (c[i * 7 + 6] >> 5) & 0x3;
    xmaxc[i] = (c[i * 7 + 6] & 0x1F) << 1 | c[i * 7 + 7] >> 7;
    xmc[i * 13 + 0] = (c[i * 7 + 7] >> 4) & 0x7;
    xmc[i * 13 + 1] = (c[i * 7 + 7] >> 1) & 0x7;
    xmc[i * 13 + 2] = (c[i * 7 + 7] & 0x1) << 2 | c[i * 7 + 8] >> 6;
    xmc[i * 13 + 3] = (c[i * 7 + 8] >> 3) & 0x7;
    xmc[i * 13 + 4] = c[i * 7 + 8] & 0x7;
    xmc[i * 13 + 5] = c[i * 7 + 9] >> 5;
    xmc[i * 13 + 6] = (c[i * 7 + 9] >> 2) & 0x7;
    xmc[i * 13 + 7] = (c[i * 7 + 9] & 0x3) << 1 | c[i * 7 + 10] >> 7;
    xmc[i * 13 + 8] = (c[i * 7 + 10] >> 4) & 0x7;
    xmc[i * 13 + 9] = (c[i * 7 + 10] >> 1) & 0x7;
    xmc[i * 13 + 10] = (c[i * 7 + 10] & 0x1) << 2 | c[i * 7 + 11] >> 6;
    xmc[i * 13 + 11] = (c[i * 7 + 11] >> 3) & 0x7;
    xmc[i * 13 + 12] = c[i * 7 + 11] & 0x7;
  }
  Gsm_Decoder(S, LARc, Nc, bc, Mc, xmaxc, xmc, target);
  return 0;
}

/* decodes one 160-sample frame of a MORT stream: run-length headers (silence or speech runs), then GSM 06.10's
 * 260-bit frame read LSB first, then GSM synthesis */
long Mort_decode_frame(STREAM_RD *p, short *pOut) {
  ulong *Ring = (ulong *)p->Data;
  long Pos = p->Bitpos;
  ulong Word;
  long Left;
  long i, v;
  long Mask = 0x3FF;
  short LARc[8], Nc[4], Mc[4], bc[4], xmaxc[4], xmc[13 * 4];

/* reads n bits, least significant first */
#define GETBITS(var, n)                                        \
  if (Left > (n)) {                                            \
    var = Word & ((1 << (n)) - 1);                             \
    Word >>= (n);                                              \
    Left -= (n);                                               \
  } else {                                                     \
    var = Word & ((1 << Left) - 1);                            \
    Pos += 32;                                                 \
    Word = Ring[(Pos >> 5) & Mask];                            \
    if (Left != (n)) {                                         \
      var |= (Word & ((1 << ((n) - Left)) - 1)) << Left;       \
    }                                                          \
    Word >>= (n) - Left;                                       \
    Left += 32 - (n);                                          \
  }

  Word = Ring[(Pos >> 5) & Mask] >> (Pos & 0x1F);
  Left = 32 - (Pos & 0x1F);
  if (!p->Dec.Speech_left && !p->Dec.Silence_left) {
    GETBITS(v, 1);
    if (v) {
      GETBITS(p->Dec.Silence_left, 4);
      p->Dec.Silence_left++;
    } else {
      GETBITS(p->Dec.Speech_left, 7);
      p->Dec.Speech_left++;
    }
  }
  if (p->Dec.Silence_left) {
    bzero(pOut, 160 * sizeof(short));
    p->Dec.Silence_left--;
  } else {
    GETBITS(LARc[0], 6);
    GETBITS(LARc[1], 6);
    GETBITS(LARc[2], 5);
    GETBITS(LARc[3], 5);
    GETBITS(LARc[4], 4);
    GETBITS(LARc[5], 4);
    GETBITS(LARc[6], 3);
    GETBITS(LARc[7], 3);
    for (i = 0; i < 4; i++) {
      GETBITS(Nc[i], 7);
      GETBITS(bc[i], 2);
      GETBITS(Mc[i], 2);
      GETBITS(xmaxc[i], 6);
      GETBITS(xmc[i * 13 + 0], 3);
      GETBITS(xmc[i * 13 + 1], 3);
      GETBITS(xmc[i * 13 + 2], 3);
      GETBITS(xmc[i * 13 + 3], 3);
      GETBITS(xmc[i * 13 + 4], 3);
      GETBITS(xmc[i * 13 + 5], 3);
      GETBITS(xmc[i * 13 + 6], 3);
      GETBITS(xmc[i * 13 + 7], 3);
      GETBITS(xmc[i * 13 + 8], 3);
      GETBITS(xmc[i * 13 + 9], 3);
      GETBITS(xmc[i * 13 + 10], 3);
      GETBITS(xmc[i * 13 + 11], 3);
      GETBITS(xmc[i * 13 + 12], 3);
    }
    p->Dec.Speech_left--;
    Gsm_Decoder(&p->Dec, LARc, Nc, bc, Mc, xmaxc, xmc, pOut);
  }
#undef GETBITS
  p->Bitpos = (Pos & ~0x1F) + (32 - Left);
  return 0;
}
