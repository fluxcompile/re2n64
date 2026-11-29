/* getblk.c, DCT block decoding */

#include "common/common.h"
#include "block1/mpeg2dec.h"

#define CHROMA420 1

extern DCTtab DCTtabfirst[12], DCTtabnext[12], DCTtab0[60], DCTtab0a[252];
extern DCTtab DCTtab1[8], DCTtab1a[8], DCTtab2[16], DCTtab3[16], DCTtab4[16], DCTtab5[16], DCTtab6[16];

void Decode_MPEG1_Intra_Block(int comp, int dc_dct_pred[]) {
  int val, i, j, sign;
  unsigned int code;
  DCTtab *tab;
  short *bp;
  unsigned int Bfr;
  int Incnt;

  bp = ld->block[comp];

  /* ISO/IEC 11172-2 section 2.4.3.7: Block layer. */
  /* decode DC coefficients */
  if (comp < 4) {
    bp[0] = (dc_dct_pred[0] += Get_Luma_DC_dct_diff()) << 3;
  } else if (comp == 4) {
    bp[0] = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff()) << 3;
  } else {
    bp[0] = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff()) << 3;
  }

  if (Fault_Flag) {
    return;
  }

  Incnt = ld->Incnt;
  Bfr = ld->Bfr;

  /* decode AC coefficients */
  for (i = 1;; i++) {
    code = Bfr >> 16;
    if (code >= 16384) {
      tab = &DCTtabnext[(code >> 12) - 4];
    } else if (code >= 1024) {
      tab = &DCTtab0[(code >> 8) - 4];
    } else if (code >= 512) {
      tab = &DCTtab1[(code >> 6) - 8];
    } else if (code >= 256) {
      tab = &DCTtab2[(code >> 4) - 16];
    } else if (code >= 128) {
      tab = &DCTtab3[(code >> 3) - 16];
    } else if (code >= 64) {
      tab = &DCTtab4[(code >> 2) - 16];
    } else if (code >= 32) {
      tab = &DCTtab5[(code >> 1) - 16];
    } else if (code >= 16) {
      tab = &DCTtab6[code - 16];
    } else {
      Fault_Flag = 1;
      return;
    }

    Bfr <<= tab->len;
    Incnt -= tab->len;
    if (Incnt <= 24) {
      if (System_Stream_Flag && ld->Rdptr >= ld->Rdmax - 4) {
        do {
          if (ld->Rdptr >= ld->Rdmax) {
            Next_Packet();
          }
          Bfr |= Get_Byte() << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      } else if (ld->Rdptr < ld->Rdbfr + 2044) {
        do {
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      } else {
        do {
          if (ld->Rdptr >= ld->Rdbfr + 2048) {
            Fill_Buffer();
          }
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      }
    }

    if (tab->run == 64) { /* end_of_block */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      return;
    }

    if (tab->run == 65) { /* escape */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      i += Get_Bits(6);

      val = Get_Bits(8);
      if (val == 0) {
        val = Get_Bits(8);
      } else if (val == 128) {
        val = Get_Bits(8) - 256;
      } else if (val > 128) {
        val -= 256;
      }

      if ((sign = (val < 0))) {
        val = -val;
      }
      Incnt = ld->Incnt;
      Bfr = ld->Bfr;
    } else {
      sign = Bfr >> 31;
      Bfr <<= 1;
      Incnt--;
      i += tab->run;
      val = tab->level;
    }

    j = scan[ZIG_ZAG][i];
    val = (val * ld->quantizer_scale * ld->intra_quantizer_matrix[j]) >> 3;

    /* mismatch control ('oddification') */
    val = (val - 1) | 1;

    bp[j] = val;
    if (sign) {
      bp[j] = -val;
    }
  }
}

void Decode_MPEG1_Non_Intra_Block(int comp) {
  int val, i, j, sign;
  unsigned int code;
  DCTtab *tab;
  short *bp;
  int Incnt;
  unsigned int Bfr;
  unsigned char *Rdptr;

  bp = ld->block[comp];

  Incnt = ld->Incnt;
  Bfr = ld->Bfr;
  Rdptr = ld->Rdptr;

  /* decode AC coefficients */
  for (i = 0;; i++) {
    code = Bfr >> 16;
    if (code >= 16384) {
      if (i == 0) {
        tab = &DCTtabfirst[(code >> 12) - 4];
      } else {
        tab = &DCTtabnext[(code >> 12) - 4];
      }
    } else if (code >= 1024) {
      tab = &DCTtab0[(code >> 8) - 4];
    } else if (code >= 512) {
      tab = &DCTtab1[(code >> 6) - 8];
    } else if (code >= 256) {
      tab = &DCTtab2[(code >> 4) - 16];
    } else if (code >= 128) {
      tab = &DCTtab3[(code >> 3) - 16];
    } else if (code >= 64) {
      tab = &DCTtab4[(code >> 2) - 16];
    } else if (code >= 32) {
      tab = &DCTtab5[(code >> 1) - 16];
    } else if (code < 16) {
      Fault_Flag = 1;
      return;
    } else {
      tab = &DCTtab6[code - 16];
    }

    Bfr <<= tab->len;
    Incnt -= tab->len;
    if (Incnt <= 24) {
      if (System_Stream_Flag && Rdptr >= ld->Rdmax - 4) {
        ld->Rdptr = Rdptr;
        do {
          if (ld->Rdptr >= ld->Rdmax) {
            Next_Packet();
          }
          Bfr |= Get_Byte() << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
        Rdptr = ld->Rdptr;
      } else if (Rdptr < ld->Rdbfr + 2044) {
        do {
          Bfr |= *Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      } else {
        do {
          if (Rdptr >= ld->Rdbfr + 2048) {
            Fill_Buffer();
            Rdptr = ld->Rdptr;
          }
          Bfr |= *Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      }
    }

    if (tab->run == 64) { /* end_of_block */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      ld->Rdptr = Rdptr;
      return;
    }

    if (tab->run == 65) { /* escape */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      ld->Rdptr = Rdptr;
      i += Get_Bits(6);

      val = Get_Bits(8);
      if (val == 0) {
        val = Get_Bits(8);
      } else if (val == 128) {
        val = Get_Bits(8) - 256;
      } else if (val > 128) {
        val -= 256;
      }

      if ((sign = (val < 0))) {
        val = -val;
      }
      Incnt = ld->Incnt;
      Bfr = ld->Bfr;
      Rdptr = ld->Rdptr;
    } else {
      sign = Bfr >> 31;
      Bfr <<= 1;
      Incnt--;
      i += tab->run;
      val = tab->level;
    }

    j = scan[ZIG_ZAG][i];
    val = (((val << 1) + 1) * ld->quantizer_scale * ld->non_intra_quantizer_matrix[j]) >> 4;

    /* mismatch control ('oddification') */
    val = (val - 1) | 1;

    bp[j] = val;
    if (sign) {
      bp[j] = -val;
    }
  }
}

void Decode_MPEG2_Intra_Block(int comp, int dc_dct_pred[]) {
  struct layer_data *e;
  int val, i, j, sign, nc;
  unsigned int code;
  DCTtab *tab;
  short *bp;
  int *qmat;
  struct layer_data *ld1;
  int Incnt;
  unsigned int Bfr;

  /* with data partitioning, data always goes to base layer */
  ld1 = (ld->scalable_mode == SC_DP) ? &base : ld;
  bp = ld1->block[comp];

  if (base.scalable_mode == SC_DP) {
    if (base.priority_breakpoint < 64) {
      ld = &enhan;
    } else {
      ld = &base;
    }
  }

  qmat = (comp < 4 || chroma_format == CHROMA420) ? ld1->intra_quantizer_matrix
                                                  : ld1->chroma_intra_quantizer_matrix;

  /* ISO/IEC 13818-2 section 7.2.1: decode DC coefficients */
  if (comp < 4) {
    val = (dc_dct_pred[0] += Get_Luma_DC_dct_diff());
  } else if (!(comp & 1)) {
    val = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff());
  } else {
    val = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff());
  }

  if (Fault_Flag) {
    return;
  }

  bp[0] = val << (3 - intra_dc_precision);

  nc = 0;

  Incnt = ld->Incnt;
  Bfr = ld->Bfr;

  /* decode AC coefficients */
  for (i = 1;; i++) {
    code = Bfr >> 16;
    if (code >= 16384 && !intra_vlc_format) {
      tab = &DCTtabnext[(code >> 12) - 4];
    } else if (code >= 1024) {
      if (intra_vlc_format) {
        tab = &DCTtab0a[(code >> 8) - 4];
      } else {
        tab = &DCTtab0[(code >> 8) - 4];
      }
    } else if (code >= 512) {
      if (intra_vlc_format) {
        tab = &DCTtab1a[(code >> 6) - 8];
      } else {
        tab = &DCTtab1[(code >> 6) - 8];
      }
    } else if (code >= 256) {
      tab = &DCTtab2[(code >> 4) - 16];
    } else if (code >= 128) {
      tab = &DCTtab3[(code >> 3) - 16];
    } else if (code >= 64) {
      tab = &DCTtab4[(code >> 2) - 16];
    } else if (code >= 32) {
      tab = &DCTtab5[(code >> 1) - 16];
    } else if (code >= 16) {
      tab = &DCTtab6[code - 16];
    } else {
      Fault_Flag = 1;
      return;
    }

    /* Flush_Buffer(tab->len) */
    Bfr <<= tab->len;
    Incnt -= tab->len;
    if (Incnt <= 24) {
      if (ld->Rdptr < ld->Rdbfr + 2044) {
        do {
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      } else {
        do {
          if (ld->Rdptr >= ld->Rdbfr + 2048) {
            Fill_Buffer();
          }
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      }
    }

    if (tab->run == 64) { /* end_of_block */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      return;
    }

    if (tab->run == 65) { /* escape */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      i += Get_Bits(6);

      val = Get_Bits(12);
      if ((val & 2047) == 0) {
        Fault_Flag = 1;
        return;
      }
      if ((sign = (val >= 2048))) {
        val = 4096 - val;
      }
      Incnt = ld->Incnt;
      Bfr = ld->Bfr;
    } else {
      sign = Bfr >> 31;
      Bfr <<= 1;
      Incnt--;
      i += tab->run;
      val = tab->level;
    }

    j = (ld1->alternate_scan ? scan[1] : scan[0])[i];
    val = (val * ld1->quantizer_scale * qmat[j]) >> 4;
    bp[j] = val;
    if (sign) {
      bp[j] = -val;
    }
    nc++;
    if (base.scalable_mode == SC_DP && nc == base.priority_breakpoint - 63) {
      e = &enhan;
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      ld = e;
      Incnt = e->Incnt;
      Bfr = e->Bfr;
    }
  }
}

void Decode_MPEG2_Non_Intra_Block(int comp) {
  int val, i, j, sign, nc;
  unsigned int code;
  DCTtab *tab;
  short *bp;
  int *qmat;
  struct layer_data *ld1;
  unsigned int Bfr;
  int Incnt;
  struct layer_data *e;

  /* with data partitioning, data always goes to base layer */
  ld1 = (ld->scalable_mode == SC_DP) ? &base : ld;
  bp = ld1->block[comp];

  if (base.scalable_mode == SC_DP) {
    if (base.priority_breakpoint < 64) {
      ld = &enhan;
    } else {
      ld = &base;
    }
  }

  qmat = (comp < 4 || chroma_format == CHROMA420) ? ld1->non_intra_quantizer_matrix
                                                  : ld1->chroma_non_intra_quantizer_matrix;

  nc = 0;

  Incnt = ld->Incnt;
  Bfr = ld->Bfr;

  /* decode AC coefficients */
  for (i = 0;; i++) {
    code = Bfr >> 16;
    if (code >= 16384) {
      if (i == 0) {
        tab = &DCTtabfirst[(code >> 12) - 4];
      } else {
        tab = &DCTtabnext[(code >> 12) - 4];
      }
    } else if (code >= 1024) {
      tab = &DCTtab0[(code >> 8) - 4];
    } else if (code >= 512) {
      tab = &DCTtab1[(code >> 6) - 8];
    } else if (code >= 256) {
      tab = &DCTtab2[(code >> 4) - 16];
    } else if (code >= 128) {
      tab = &DCTtab3[(code >> 3) - 16];
    } else if (code >= 64) {
      tab = &DCTtab4[(code >> 2) - 16];
    } else if (code >= 32) {
      tab = &DCTtab5[(code >> 1) - 16];
    } else if (code >= 16) {
      tab = &DCTtab6[code - 16];
    } else {
      Fault_Flag = 1;
      return;
    }

    /* Flush_Buffer(tab->len) */
    Bfr <<= tab->len;
    Incnt -= tab->len;
    if (Incnt <= 24) {
      if (ld->Rdptr < ld->Rdbfr + 2044) {
        do {
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      } else {
        do {
          if (ld->Rdptr >= ld->Rdbfr + 2048) {
            Fill_Buffer();
          }
          Bfr |= *ld->Rdptr++ << (24 - Incnt);
          Incnt += 8;
        } while (Incnt <= 24);
      }
    }

    if (tab->run == 64) { /* end_of_block */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      return;
    }

    if (tab->run == 65) { /* escape */
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      i += Get_Bits(6);

      val = Get_Bits(12);
      if ((val & 2047) == 0) {
        Fault_Flag = 1;
        return;
      }
      if ((sign = (val >= 2048))) {
        val = 4096 - val;
      }
      Incnt = ld->Incnt;
      Bfr = ld->Bfr;
    } else {
      sign = Bfr >> 31;
      Bfr <<= 1;
      Incnt--;
      i += tab->run;
      val = tab->level;
    }

    j = (ld1->alternate_scan ? scan[1] : scan[0])[i];
    val = (((val << 1) + 1) * ld1->quantizer_scale * qmat[j]) >> 5;
    bp[j] = val;
    if (sign) {
      bp[j] = -val;
    }
    nc++;
    if (base.scalable_mode == SC_DP && nc == base.priority_breakpoint - 63) {
      e = &enhan;
      ld->Incnt = Incnt;
      ld->Bfr = Bfr;
      ld = e;
      Incnt = e->Incnt;
      Bfr = e->Bfr;
    }
  }
}
