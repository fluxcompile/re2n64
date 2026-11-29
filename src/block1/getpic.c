/* getpic.c, picture decoding */

#include "common/common.h"
#include "block1/mpeg2dec.h"

/* macroblock_type */
#define MACROBLOCK_INTRA 1
#define MACROBLOCK_PATTERN 2
#define MACROBLOCK_MOTION_BACKWARD 4
#define MACROBLOCK_MOTION_FORWARD 8
#define MACROBLOCK_QUANT 16
#define MB_WEIGHT 32
#define MB_CLASS4 64

/* motion_type */
#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8 2
#define MC_DMV 3

/* mv_format */
#define MV_FIELD 0
#define MV_FRAME 1

unsigned char stwc_table[3][4] = {{6, 3, 7, 4}, {2, 1, 5, 4}, {2, 5, 7, 4}};
unsigned char stwclass_table[9] = {0, 1, 2, 1, 1, 2, 3, 3, 4};
extern int No_Write_Flag;
extern unsigned char *Clip;

extern int mb_width;
extern int mb_height;
extern int block_count;

void motion_vectors(int PMV[2][2][2], int dmvector[2], int motion_vertical_field_select[2][2], int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);
void motion_vector(int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale, int full_pel_vector);
void form_predictions(int bx, int by, int macroblock_type, int motion_type, int PMV[2][2][2],
                      int motion_vertical_field_select[2][2], int dmvector[2], int stwtype);
void Decode_MPEG2_Intra_Block(int comp, int dc_dct_pred[]);
void Decode_MPEG1_Intra_Block(int comp, int dc_dct_pred[]);
void Decode_MPEG2_Non_Intra_Block(int comp);
void Decode_MPEG1_Non_Intra_Block(int comp);
void Fast_IDCT(short *block);

#define CHROMA420 1
#define CHROMA422 2
#define CHROMA444 3

void picture_data(int framenum);

/* decode one frame or field picture; on N64 Update_Picture_Buffers and frame_reorder are
   written into it, and there is no frame buffer substitution or spatial prediction */
void Decode_Picture(int bitstream_framenum) {
  int cc;             /* color component index */
  unsigned char *tmp; /* temporary swap pointer */
  int PT, SF, PS, CW, CH;

  if (picture_structure == FRAME_PICTURE && Second_Field) {
    /* recover from illegal number of field pictures */
    Second_Field = 0;
  }

  /* IMPLEMENTATION: update picture buffer pointers */
  PT = picture_coding_type;
  SF = Second_Field;
  PS = picture_structure;
  CW = Coded_Picture_Width;
  CH = Chroma_Width;
  for (cc = 0; cc < 3; cc++) {
    /* B pictures do not need to be save for future reference */
    if (PT == B_TYPE) {
      current_frame[cc] = auxframe[cc];
    } else {
      /* only update at the beginning of the coded frame */
      if (!SF) {
        tmp = forward_reference_frame[cc];

        /* the previously decoded reference frame is stored coincident with the location
           where the backward reference frame is stored (backwards prediction is not
           needed in P pictures) */
        forward_reference_frame[cc] = backward_reference_frame[cc];

        /* update pointer for potential future B pictures */
        backward_reference_frame[cc] = tmp;
      }

      /* can erase over old backward reference frame since it is not used in a P picture,
         and since any subsequent B pictures will use the previously decoded I or P frame as
         the backward_reference_frame */
      current_frame[cc] = backward_reference_frame[cc];
    }

    /* IMPLEMENTATION: one-time folding of a line offset into the pointer which stores the
       memory address of the current frame */
    if (PS == BOTTOM_FIELD) {
      { unsigned char **p = &current_frame[cc]; unsigned char *x = *p; if (cc == 0) x += CW; else x += CH; *p = x; }
    }
  }

  /* decode picture data ISO/IEC 13818-2 section 6.2.3.7 */
  picture_data(bitstream_framenum);

  /* write or display current or previously decoded reference frame */
  /* ISO/IEC 13818-2 section 6.1.1.11: Frame reordering */
  if (bitstream_framenum != 0) {
    if (picture_structure == FRAME_PICTURE || Second_Field) {
      if (!No_Write_Flag) {
        if (picture_coding_type == B_TYPE) {
          Write_Frame(auxframe);
        } else {
          Write_Frame(forward_reference_frame);
        }
      }
    }
  }

  if (picture_structure != FRAME_PICTURE) {
    Second_Field = !Second_Field;
  }
}

void Output_Last_Frame_of_Sequence(int Framenum) {
  Write_Frame(backward_reference_frame);
}

void picture_data(int framenum) {
  int dc_dct_pred[3];
  int PMV[2][2][2];
  int motion_vertical_field_select[2][2];
  int dmvector[2];
  int macroblock_type, stwtype, stwclass, motion_type;
  int motion_vector_count, mv_format, dmv, mvscale, dct_type;
  int SNRmacroblock_type, dummy, SNRdct_type;
  int MBA, MBAmax, MBAinc, SNRMBA, SNRMBAinc;
  int code, slice_vert_pos_ext, comp, quantizer_scale_code;
  int coded_block_pattern, SNRcoded_block_pattern;
  int bx, by;

  MBAmax = mb_width * mb_height;
  if (picture_structure != FRAME_PICTURE) {
    MBAmax >>= 1;
  }
  MBA = 0;
  MBAinc = 0;
  if (Two_Streams && enhan.scalable_mode == SC_SNR) {
    SNRMBA = 0;
    SNRMBAinc = 0;
  }
  Fault_Flag = 0;

  for (;;) {
    ld = &base;
    if (MBAinc == 0) {
      if (base.scalable_mode == SC_DP && base.priority_breakpoint == 1) {
        ld = &enhan;
      }
      if (!Show_Bits(23) || Fault_Flag) {
      resync:
        Fault_Flag = 0;
        ld = &base;
        if (MBA >= MBAmax) {
          return;
        }
        next_start_code();
        code = Show_Bits(32);
        if (code < 0x101 || code > 0x1AF) {
          return;
        }
        Flush_Buffer32();
        slice_vert_pos_ext = slice_header();
        if (base.scalable_mode == SC_DP) {
          ld = &enhan;
          next_start_code();
          code = Show_Bits(32);
          if (code < 0x101 || code > 0x1AF) {
            return;
          }
          Flush_Buffer32();
          slice_vert_pos_ext = slice_header();
          if (base.priority_breakpoint != 1) {
            ld = &base;
          }
        }
        MBAinc = Get_macroblock_address_increment();
        if (Fault_Flag) {
          goto resync;
        }
        MBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * mb_width + MBAinc - 1;
        MBAinc = 1;
        dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
      } else {
        if (MBA >= MBAmax) {
          return;
        }
        if (base.scalable_mode == SC_DP && base.priority_breakpoint == 1) {
          ld = &enhan;
        }
        MBAinc = Get_macroblock_address_increment();
        if (Fault_Flag) {
          goto resync;
        }
      }
    }

    if (MBA >= MBAmax) {
      return;
    }

    if (MBAinc == 1) {
      if (base.scalable_mode == SC_DP) {
        if (base.priority_breakpoint <= 2) {
          ld = &enhan;
        } else {
          ld = &base;
        }
      }
      macroblock_modes(&macroblock_type, &stwtype, &stwclass, &motion_type, &motion_vector_count, &mv_format, &dmv,
                       &mvscale, &dct_type);
      if (Fault_Flag) {
        goto resync;
      }
      if (macroblock_type & MACROBLOCK_QUANT) {
        quantizer_scale_code = Get_Bits(5);
        if (ld->MPEG2_Flag) {
          ld->quantizer_scale =
              ld->q_scale_type ? Non_Linear_quantizer_scale[quantizer_scale_code] : (quantizer_scale_code << 1);
        } else {
          ld->quantizer_scale = quantizer_scale_code;
        }
        if (base.scalable_mode == SC_DP) {
          base.quantizer_scale = ld->quantizer_scale;
        }
      }
      if ((macroblock_type & MACROBLOCK_MOTION_FORWARD) ||
          ((macroblock_type & MACROBLOCK_INTRA) && concealment_motion_vectors)) {
        if (ld->MPEG2_Flag) {
          motion_vectors(PMV, dmvector, motion_vertical_field_select, 0, motion_vector_count, mv_format, f_code_0_0,
                         f_code_0_1, dmv, mvscale);
        } else {
          motion_vector(PMV[0][0], dmvector, forward_f_code, forward_f_code, 0, 0, full_pel_forward_vector);
        }
      }
      if (Fault_Flag) {
        goto resync;
      }
      if (macroblock_type & MACROBLOCK_MOTION_BACKWARD) {
        if (ld->MPEG2_Flag) {
          motion_vectors(PMV, dmvector, motion_vertical_field_select, 1, motion_vector_count, mv_format, f_code_1_0,
                         f_code_1_1, 0, mvscale);
        } else {
          motion_vector(PMV[0][1], dmvector, backward_f_code, backward_f_code, 0, 0, full_pel_backward_vector);
        }
      }
      if (Fault_Flag) {
        goto resync;
      }
      if ((macroblock_type & MACROBLOCK_INTRA) && concealment_motion_vectors) {
        Flush_Buffer(1);
      }
      if (base.scalable_mode == SC_DP && base.priority_breakpoint == 3) {
        ld = &enhan;
      }
      if (macroblock_type & MACROBLOCK_PATTERN) {
        coded_block_pattern = Get_coded_block_pattern();
        if (chroma_format == CHROMA422) {
          coded_block_pattern = (coded_block_pattern << 2) | Get_Bits(2);
        } else if (chroma_format == CHROMA444) {
          coded_block_pattern = (coded_block_pattern << 6) | Get_Bits(6);
        }
      } else {
        coded_block_pattern = (macroblock_type & MACROBLOCK_INTRA) ? (1 << block_count) - 1 : 0;
      }
      if (Fault_Flag) {
        goto resync;
      }
      for (comp = 0; comp < block_count; comp++) {
        if (base.scalable_mode == SC_DP) {
          ld = &base;
        }
        Clear_Block(comp);
        if ((coded_block_pattern >> (block_count - 1 - comp)) & 1) {
          if (macroblock_type & MACROBLOCK_INTRA) {
            if (ld->MPEG2_Flag) {
              Decode_MPEG2_Intra_Block(comp, dc_dct_pred);
            } else {
              Decode_MPEG1_Intra_Block(comp, dc_dct_pred);
            }
          } else {
            if (ld->MPEG2_Flag) {
              Decode_MPEG2_Non_Intra_Block(comp);
            } else {
              Decode_MPEG1_Non_Intra_Block(comp);
            }
          }
          if (Fault_Flag) {
            goto resync;
          }
        }
      }
      if (!(macroblock_type & MACROBLOCK_INTRA)) {
        dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
      } else if (!concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
      }
      if (picture_coding_type == P_TYPE && !(macroblock_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_INTRA))) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (picture_structure == FRAME_PICTURE) {
          motion_type = MC_FRAME;
        } else {
          motion_type = MC_FIELD;
          motion_vertical_field_select[0][0] = (picture_structure == BOTTOM_FIELD);
        }
      }
      if (stwclass == 4) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
      }
    } else {
      if (base.scalable_mode == SC_DP) {
        ld = &base;
      }
      for (comp = 0; comp < block_count; comp++) {
        Clear_Block(comp);
      }
      dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
      if (picture_coding_type == P_TYPE) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
      }
      if (picture_structure == FRAME_PICTURE) {
        motion_type = MC_FRAME;
      } else {
        motion_type = MC_FIELD;
        motion_vertical_field_select[0][0] = motion_vertical_field_select[0][1] = (picture_structure == BOTTOM_FIELD);
      }
      stwtype = (picture_coding_type == I_TYPE) ? 8 : 0;
      macroblock_type &= ~MACROBLOCK_INTRA;
      coded_block_pattern = 0;
    }

    SNRcoded_block_pattern = 0;
    if (Two_Streams && enhan.scalable_mode == SC_SNR) {
      ld = &enhan;
      if (SNRMBAinc == 0) {
        if (!Show_Bits(23)) {
          next_start_code();
          code = Show_Bits(32);
          if (code < 0x101 || code > 0x1AF) {
            return;
          }
          Flush_Buffer32();
          slice_vert_pos_ext = slice_header();
          SNRMBAinc = Get_macroblock_address_increment();
          SNRMBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * mb_width + SNRMBAinc - 1;
          SNRMBAinc = 1;
        } else {
          if (SNRMBA >= MBAmax) {
            return;
          }
          SNRMBAinc = Get_macroblock_address_increment();
        }
      }
      if (SNRMBA != MBA) {
        return;
      }
      if (SNRMBAinc == 1) {
        macroblock_modes(&SNRmacroblock_type, &dummy, &dummy, &dummy, &dummy, &dummy, &dummy, &dummy, &SNRdct_type);
        if (SNRmacroblock_type & MACROBLOCK_PATTERN) {
          dct_type = SNRdct_type;
        }
        if (SNRmacroblock_type & MACROBLOCK_QUANT) {
          quantizer_scale_code = Get_Bits(5);
          ld->quantizer_scale =
              ld->q_scale_type ? Non_Linear_quantizer_scale[quantizer_scale_code] : (quantizer_scale_code << 1);
        }
        if (SNRmacroblock_type & MACROBLOCK_PATTERN) {
          SNRcoded_block_pattern = Get_coded_block_pattern();
          if (chroma_format == CHROMA422) {
            SNRcoded_block_pattern = (SNRcoded_block_pattern << 2) | Get_Bits(2);
          } else if (chroma_format == CHROMA444) {
            SNRcoded_block_pattern = (SNRcoded_block_pattern << 6) | Get_Bits(6);
          }
        } else {
          SNRcoded_block_pattern = 0;
        }
        for (comp = 0; comp < block_count; comp++) {
          Clear_Block(comp);
          if ((SNRcoded_block_pattern >> (block_count - 1 - comp)) & 1) {
            Decode_MPEG2_Non_Intra_Block(comp);
          }
        }
      } else {
        for (comp = 0; comp < block_count; comp++) {
          Clear_Block(comp);
        }
      }
      ld = &base;
    }

    bx = 16 * (MBA % mb_width);
    by = 16 * (MBA / mb_width);
    if (!(macroblock_type & MACROBLOCK_INTRA)) {
      form_predictions(bx, by, macroblock_type, motion_type, PMV, motion_vertical_field_select, dmvector, stwtype);
    }
    if (base.scalable_mode == SC_DP) {
      ld = &base;
    }
    comp = 0;
    while (comp < block_count) {
      if (((coded_block_pattern | SNRcoded_block_pattern) >> (block_count - 1 - comp)) & 1) {
        if (Two_Streams && enhan.scalable_mode == SC_SNR &&
            ((SNRcoded_block_pattern >> (block_count - 1 - comp)) & 1)) {
          Sum_Block(comp);
        }
        Fast_IDCT(ld->block[comp]);
        Add_Block(comp, bx, by, dct_type, (macroblock_type & MACROBLOCK_INTRA) == 0);
      }
      comp++;
    }
    MBA++;
    MBAinc--;
    if (Two_Streams && enhan.scalable_mode == SC_SNR) {
      SNRMBA++;
      SNRMBAinc--;
    }
  }
}

/* ISO/IEC 13818-2 section 6.3.17.1: Macroblock modes */
void macroblock_modes(int *pmacroblock_type, int *pstwtype, int *pstwclass, int *pmotion_type,
                      int *pmotion_vector_count, int *pmv_format, int *pdmv, int *pmvscale,
                      int *pdct_type) {
  int macroblock_type;
  int stwtype, stwcode, stwclass;
  int motion_type;
  int motion_vector_count, mv_format, dmv, mvscale;
  int dct_type;

  /* get macroblock_type */
  macroblock_type = Get_macroblock_type();

  if (Fault_Flag) {
    return;
  }

  /* get spatial_temporal_weight_code */
  if (macroblock_type & MB_WEIGHT) {
    if (spatial_temporal_weight_code_table_index == 0) {
      stwtype = 4;
    } else {
      stwcode = Get_Bits(2);
      stwtype = stwc_table[0][stwcode + ((spatial_temporal_weight_code_table_index - 1) << 2)];
    }
  } else {
    stwtype = (macroblock_type & MB_CLASS4) ? 8 : 0;
  }

  /* SCALABILITY: derive spatial_temporal_weight_class (Table 7-18) */
  stwclass = stwclass_table[stwtype];

  /* get frame/field motion type */
  if (macroblock_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD)) {
    if (picture_structure == FRAME_PICTURE) { /* frame_motion_type */
      motion_type = frame_pred_frame_dct ? MC_FRAME : Get_Bits(2);
    } else { /* field_motion_type */
      motion_type = Get_Bits(2);
    }
  } else if ((macroblock_type & MACROBLOCK_INTRA) && concealment_motion_vectors) {
    /* concealment motion vectors */
    motion_type = (picture_structure == FRAME_PICTURE) ? MC_FRAME : MC_FIELD;
  }

  /* derive motion_vector_count, mv_format and dmv, (table 6-17, 6-18) */
  if (picture_structure == FRAME_PICTURE) {
    motion_vector_count = (motion_type == MC_FIELD && stwclass < 2) ? 2 : 1;
    mv_format = (motion_type == MC_FRAME) ? MV_FRAME : MV_FIELD;
  } else {
    motion_vector_count = (motion_type == MC_16X8) ? 2 : 1;
    mv_format = MV_FIELD;
  }

  dmv = (motion_type == MC_DMV); /* dual prime */

  /* field mv predictions in frame pictures have to be scaled
   * ISO/IEC 13818-2 section 7.6.3.1 Decoding the motion vectors */
  mvscale = ((mv_format == MV_FIELD) && (picture_structure == FRAME_PICTURE));

  /* get dct_type (frame DCT / field DCT) */
  dct_type = (picture_structure == FRAME_PICTURE) && (!frame_pred_frame_dct) &&
                     (macroblock_type & (MACROBLOCK_PATTERN | MACROBLOCK_INTRA))
                 ? Get_Bits(1)
                 : 0;

  /* return values */
  *pmacroblock_type = macroblock_type;
  *pstwtype = stwtype;
  *pstwclass = stwclass;
  *pmotion_type = motion_type;
  *pmotion_vector_count = motion_vector_count;
  *pmv_format = mv_format;
  *pdmv = dmv;
  *pmvscale = mvscale;
  *pdct_type = dct_type;
}

void Clear_Block(int comp) {
  volatile long long *p;

  p = (volatile long long *)ld->block[comp];
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  p[3] = 0;
  p[4] = 0;
  p[5] = 0;
  p[6] = 0;
  p[7] = 0;
  p[8] = 0;
  p[9] = 0;
  p[10] = 0;
  p[11] = 0;
  p[12] = 0;
  p[13] = 0;
  p[14] = 0;
  p[15] = 0;
}

/* SCALABILITY: add SNR enhancement layer block data to base layer */
/* ISO/IEC 13818-2 section 7.8.3.4: Addition of coefficients from the two layers */
void Sum_Block(int comp) {
  short *Block_Ptr1, *Block_Ptr2;
  int i;

  Block_Ptr1 = base.block[comp];
  Block_Ptr2 = enhan.block[comp];

  for (i = 0; i < 64; i++) {
    *Block_Ptr1++ += *Block_Ptr2++;
  }
}

void Add_Block(int comp, int bx, int by, int dct_type, int addflag) {
  int cc, i, iincr;
  unsigned char *rfp;
  short *bp;
  unsigned char *clp;

  clp = Clip;
  if (!addflag) {
    clp += 128;
  }

  /* derive color component index */
  /* equivalent to ISO/IEC 13818-2 Table 7-1 */
  cc = (comp < 4) ? 0 : (comp & 1) + 1; /* color component index */

  if (cc == 0) {
    /* luminance */
    if (picture_structure == FRAME_PICTURE) {
      if (dct_type) {
        /* field DCT coding */
        rfp = current_frame[0] + Coded_Picture_Width * (by + ((comp & 2) >> 1)) + bx +
              ((comp & 1) << 3);
        iincr = Coded_Picture_Width << 1;
      } else {
        /* frame DCT coding */
        rfp = current_frame[0] + Coded_Picture_Width * (by + ((comp & 2) << 2)) + bx +
              ((comp & 1) << 3);
        iincr = Coded_Picture_Width;
      }
    } else {
      /* field picture */
      rfp = current_frame[0] + (Coded_Picture_Width << 1) * (by + ((comp & 2) << 2)) + bx +
            ((comp & 1) << 3);
      iincr = Coded_Picture_Width << 1;
    }
  } else {
    /* chrominance */

    /* scale coordinates */
    if (chroma_format != CHROMA444) {
      bx >>= 1;
    }
    if (chroma_format == CHROMA420) {
      by >>= 1;
    }
    if (picture_structure == FRAME_PICTURE) {
      if (dct_type && (chroma_format != CHROMA420)) {
        /* field DCT coding */
        rfp = current_frame[cc] + Chroma_Width * (by + ((comp & 2) >> 1)) + bx + (comp & 8);
        iincr = Chroma_Width << 1;
      } else {
        /* frame DCT coding */
        rfp = current_frame[cc] + Chroma_Width * (by + ((comp & 2) << 2)) + bx + (comp & 8);
        iincr = Chroma_Width;
      }
    } else {
      /* field picture */
      rfp = current_frame[cc] + (Chroma_Width << 1) * (by + ((comp & 2) << 2)) + bx + (comp & 8);
      iincr = Chroma_Width << 1;
    }
  }

  bp = ld->block[comp];

  if (addflag) {
    for (i = 0; i < 8; i++) {
      rfp[0] = clp[bp[0] + rfp[0]];
      rfp[1] = clp[bp[1] + rfp[1]];
      rfp[2] = clp[bp[2] + rfp[2]];
      rfp[3] = clp[bp[3] + rfp[3]];
      rfp[4] = clp[bp[4] + rfp[4]];
      rfp[5] = clp[bp[5] + rfp[5]];
      rfp[6] = clp[bp[6] + rfp[6]];
      rfp[7] = clp[bp[7] + rfp[7]];
      rfp += iincr;
      bp += 8;
    }
  } else {
    for (i = 0; i < 8; i++) {
      rfp[0] = clp[bp[0]];
      rfp[1] = clp[bp[1]];
      rfp[2] = clp[bp[2]];
      rfp[3] = clp[bp[3]];
      rfp[4] = clp[bp[4]];
      rfp[5] = clp[bp[5]];
      rfp[6] = clp[bp[6]];
      rfp[7] = clp[bp[7]];
      rfp += iincr;
      bp += 8;
    }
  }
}
