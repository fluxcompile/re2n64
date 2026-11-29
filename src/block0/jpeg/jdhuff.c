#include "common/common.h"
#include "common/jpeglib.h"

/* jdhuff.c: the IJG JPEG library's (release 5) Huffman entropy decoder */

#define HUFF_LOOKAHEAD 8
#define MAX_COMPS_IN_SCAN 4
#define JERR_NO_HUFF_TABLE 0x2A
#define MEMZERO(target, size) jmem_fill(target, 0, size)
#define MIN_GET_BITS 25
#define GETJOCTET(value) (value)
#define JWRN_HIT_MARKER 0x68
#define check_bit_buffer(state, nbits, action) \
  { \
    if ((state).cur.bits_left < (nbits)) { \
      if (!fill_bit_buffer(&(state), nbits)) { \
        action; \
      } \
    } \
  }
#define get_bits(state, nbits) \
  (((long)((state).cur.get_buffer >> ((state).cur.bits_left -= (nbits)))) & ((1 << (nbits)) - 1))
#define JWRN_HUFF_BAD_CODE 0x69
#define ASSIGN_STATE(dest, src) ((dest) = (src))
#define peek_bits(state, nbits) \
  (((long)((state).cur.get_buffer >> ((state).cur.bits_left - (nbits)))) & ((1 << (nbits)) - 1))
#define drop_bits(state, nbits) ((state).cur.bits_left -= (nbits))
#define huff_EXTEND(x, s) ((x) < extend_test[s] ? (x) + extend_offset[s] : (x))
#define huff_DECODE(result, state, htbl, donelabel) \
  { \
    if (state.cur.bits_left < HUFF_LOOKAHEAD) { \
      if (!fill_bit_buffer(&state, 0)) { \
        return 0; \
      } \
      if (state.cur.bits_left < HUFF_LOOKAHEAD) { \
        if ((result = slow_DECODE(&state, htbl, 1)) < 0) { \
          return 0; \
        } \
        goto donelabel; \
      } \
    } \
    { \
      long nb, look; \
      look = peek_bits(state, HUFF_LOOKAHEAD); \
      if ((nb = htbl->look_nbits[look]) != 0) { \
        drop_bits(state, nb); \
        result = htbl->look_sym[look]; \
      } else { \
        if ((result = slow_DECODE(&state, htbl, HUFF_LOOKAHEAD + 1)) < 0) { \
          return 0; \
        } \
      } \
    } \
  donelabel:; \
  }

typedef struct {
  long mincode[17];
  long maxcode[18];
  long valptr[17];
  JHUFF_TBL *pub;
  long look_nbits[1 << HUFF_LOOKAHEAD];
  uchar look_sym[1 << HUFF_LOOKAHEAD];
} D_DERIVED_TBL;

typedef struct {
  long get_buffer;
  long bits_left;
  long last_dc_val[MAX_COMPS_IN_SCAN];
} savable_state;

typedef struct {
  struct jpeg_entropy_decoder pub;
  savable_state saved;
  ulong restarts_to_go;
  long printed_eod;
  D_DERIVED_TBL *dc_derived_tbls[NUM_HUFF_TBLS];
  D_DERIVED_TBL *ac_derived_tbls[NUM_HUFF_TBLS];
} huff_entropy_decoder;

typedef huff_entropy_decoder *huff_entropy_ptr;

typedef struct {
  long unread_marker;
  uchar *next_input_byte;
  ulong bytes_in_buffer;
  savable_state cur;
  j_decompress_ptr cinfo;
} working_state;

static const long extend_test[16] = {
  0x0000, 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040,
  0x0080, 0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000,
};

static const long extend_offset[16] = {
  0, -1, -3, -7, -15, -31, -63, -127,
  -255, -511, -1023, -2047, -4095, -8191, -16383, -32767,
};

static const long ZAG[64 + 16] = {
  0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5,
  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
  35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
  58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void start_pass_huff_decoder(j_decompress_ptr cinfo);
long decode_mcu(j_decompress_ptr cinfo, JBLOCK **MCU_data);
void fix_huff_tbl(j_decompress_ptr cinfo, JHUFF_TBL *htbl, D_DERIVED_TBL **pdtbl);

void start_pass_huff_decoder(j_decompress_ptr cinfo) {
  huff_entropy_ptr entropy = (huff_entropy_ptr)cinfo->entropy;
  long ci;
  long dctbl;
  long actbl;
  jpeg_component_info *compptr;

  for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
    compptr = cinfo->cur_comp_info[ci];
    dctbl = compptr->dc_tbl_no;
    actbl = compptr->ac_tbl_no;

    if (dctbl < 0 || dctbl >= NUM_HUFF_TBLS || cinfo->dc_huff_tbl_ptrs[dctbl] == NULL) {
      ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, dctbl);
    }
    if (actbl < 0 || actbl >= NUM_HUFF_TBLS || cinfo->ac_huff_tbl_ptrs[actbl] == NULL) {
      ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, actbl);
    }

    fix_huff_tbl(cinfo, cinfo->dc_huff_tbl_ptrs[dctbl], & entropy->dc_derived_tbls[dctbl]);
    fix_huff_tbl(cinfo, cinfo->ac_huff_tbl_ptrs[actbl], & entropy->ac_derived_tbls[actbl]);

    entropy->saved.last_dc_val[ci] = 0;
  }

  entropy->saved.bits_left = 0;
  entropy->printed_eod = 0;

  entropy->restarts_to_go = cinfo->restart_interval;
}

void fix_huff_tbl(j_decompress_ptr cinfo, JHUFF_TBL *htbl, D_DERIVED_TBL **pdtbl) {
  D_DERIVED_TBL *dtbl;
  long p;
  long i;
  long l;
  long si;
  long lookbits;
  long ctr;
  uchar huffsize[257];
  ulong huffcode[257];
  ulong code;

  if (*pdtbl == NULL) {
    *pdtbl = (D_DERIVED_TBL *)(*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(D_DERIVED_TBL));
  }
  dtbl = *pdtbl;
  dtbl->pub = htbl;

  p = 0;
  for (l = 1; l <= 16; l++) {
    for (i = 1; i <= (long)htbl->bits[l]; i++) {
      huffsize[p++] = (char)l;
    }
  }
  huffsize[p] = 0;

  code = 0;
  si = huffsize[0];
  p = 0;
  while (huffsize[p]) {
    while (((long)huffsize[p]) == si) {
      huffcode[p++] = code;
      code++;
    }
    code <<= 1;
    si++;
  }

  p = 0;
  for (l = 1; l <= 16; l++) {
    if (htbl->bits[l]) {
      dtbl->valptr[l] = p;
      dtbl->mincode[l] = huffcode[p];
      p += htbl->bits[l];
      dtbl->maxcode[l] = huffcode[p - 1];
    } else {
      dtbl->maxcode[l] = -1;
    }
  }
  dtbl->maxcode[17] = 0xFFFFFL;

  MEMZERO(dtbl->look_nbits, sizeof(dtbl->look_nbits));

  p = 0;
  for (l = 1; l <= HUFF_LOOKAHEAD; l++) {
    for (i = 1; i <= (long)htbl->bits[l]; i++, p++) {
      lookbits = huffcode[p] << (HUFF_LOOKAHEAD - l);
      for (ctr = 1 << (HUFF_LOOKAHEAD - l); ctr > 0; ctr--) {
        dtbl->look_nbits[lookbits] = l;
        dtbl->look_sym[lookbits] = htbl->huffval[p];
        lookbits++;
      }
    }
  }
}

long fill_bit_buffer(working_state *state, long nbits) {
  const uchar *next_input_byte = state->next_input_byte;
  ulong bytes_in_buffer = state->bytes_in_buffer;
  long get_buffer = state->cur.get_buffer;
  long bits_left = state->cur.bits_left;
  long c;

  while (bits_left < MIN_GET_BITS) {
    if (state->unread_marker != 0) {
      goto no_more_data;
    }

    if (bytes_in_buffer == 0) {
      if (!(*state->cinfo->src->fill_input_buffer)(state->cinfo)) {
        return 0;
      }
      next_input_byte = state->cinfo->src->next_input_byte;
      bytes_in_buffer = state->cinfo->src->bytes_in_buffer;
    }
    bytes_in_buffer--;
    c = GETJOCTET(*next_input_byte++);

    if (c == 0xFF) {
      do {
        if (bytes_in_buffer == 0) {
          if (!(*state->cinfo->src->fill_input_buffer)(state->cinfo)) {
            return 0;
          }
          next_input_byte = state->cinfo->src->next_input_byte;
          bytes_in_buffer = state->cinfo->src->bytes_in_buffer;
        }
        bytes_in_buffer--;
        c = GETJOCTET(*next_input_byte++);
      } while (c == 0xFF);

      if (c == 0) {
        c = 0xFF;
      } else {
        state->unread_marker = c;

      no_more_data:

        if (bits_left >= nbits) {
          break;
        }

        if (!((huff_entropy_ptr)state->cinfo->entropy)->printed_eod) {
          WARNMS(state->cinfo, JWRN_HIT_MARKER);
          ((huff_entropy_ptr)state->cinfo->entropy)->printed_eod = 1;
        }
        c = 0;
      }
    }

    get_buffer = (get_buffer << 8) | c;
    bits_left += 8;
  }

  state->next_input_byte = next_input_byte;
  state->bytes_in_buffer = bytes_in_buffer;
  state->cur.get_buffer = get_buffer;
  state->cur.bits_left = bits_left;

  return 1;
}

long slow_DECODE(working_state *state, D_DERIVED_TBL *htbl, long min_bits) {
  long l = min_bits;
  long code;

  check_bit_buffer(*state, l, return -1);
  code = get_bits(*state, l);

  while (code > htbl->maxcode[l]) {
    code <<= 1;
    check_bit_buffer(*state, 1, return -1);
    code |= get_bits(*state, 1);
    l++;
  }

  if (l > 16) {
    WARNMS(state->cinfo, JWRN_HUFF_BAD_CODE);
    return 0;
  }

  return htbl->pub->huffval[htbl->valptr[l] + ((long)(code - htbl->mincode[l]))];
}

long process_restart(j_decompress_ptr cinfo) {
  huff_entropy_decoder *entropy = (huff_entropy_decoder *)cinfo->entropy;
  long ci;

  cinfo->marker->discarded_bytes += entropy->saved.bits_left / 8;
  entropy->saved.bits_left = 0;
  if (!(*cinfo->marker->read_restart_marker)(cinfo)) {
    return 0;
  }
  for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
    entropy->saved.last_dc_val[ci] = 0;
  }
  entropy->restarts_to_go = cinfo->restart_interval;
  entropy->printed_eod = 0;
  return 1;
}

long decode_mcu(j_decompress_ptr cinfo, JBLOCK **MCU_data) {
  huff_entropy_ptr entropy = (huff_entropy_ptr)cinfo->entropy;
  long s, k, r;
  long blkn, ci;
  JBLOCK *block;
  working_state state;
  D_DERIVED_TBL *dctbl;
  D_DERIVED_TBL *actbl;
  jpeg_component_info *compptr;

  if (cinfo->restart_interval) {
    if (entropy->restarts_to_go == 0) {
      if (!process_restart(cinfo)) {
        return 0;
      }
    }
  }
  state.unread_marker = cinfo->unread_marker;
  state.next_input_byte = cinfo->src->next_input_byte;
  state.bytes_in_buffer = cinfo->src->bytes_in_buffer;
  ASSIGN_STATE(state.cur, entropy->saved);
  state.cinfo = cinfo;
  blkn = 0;
  while (1) {
    if (!(blkn < cinfo->blocks_in_MCU)) {
      break;
    }
    block = MCU_data[blkn];
    ci = cinfo->MCU_membership[blkn];
    compptr = cinfo->cur_comp_info[ci];
    dctbl = entropy->dc_derived_tbls[compptr->dc_tbl_no];
    actbl = entropy->ac_derived_tbls[compptr->ac_tbl_no];
    huff_DECODE(s, state, dctbl, label1);
    if (s) {
      check_bit_buffer(state, s, return 0);
      r = get_bits(state, s);
      s = huff_EXTEND(r, s);
    }
    if (!compptr->component_needed) {
      goto skip_ACs;
    }
    s += state.cur.last_dc_val[ci];
    state.cur.last_dc_val[ci] = s;
    (*block)[0] = (short)s;
    if (compptr->DCT_scaled_size > 1) {
      k = 1;
      while (1) {
        if (!(k < 64)) {
          break;
        }
        huff_DECODE(s, state, actbl, label2);
        r = s >> 4;
        s &= 15;
        if (s) {
          k += r;
          check_bit_buffer(state, s, return 0);
          r = get_bits(state, s);
          s = huff_EXTEND(r, s);
          (*block)[ZAG[k]] = (short)s;
        } else {
          if (r != 15) {
            break;
          }
          k += 15;
        }
        k++;
      }
    } else {
    skip_ACs:
      k = 1;
      while (1) {
        if (!(k < 64)) {
          break;
        }
        huff_DECODE(s, state, actbl, label3);
        r = s >> 4;
        s &= 15;
        if (s) {
          k += r;
          check_bit_buffer(state, s, return 0);
          drop_bits(state, s);
        } else {
          if (r != 15) {
            break;
          }
          k += 15;
        }
        k++;
      }
    }
    blkn++;
  }
  cinfo->unread_marker = state.unread_marker;
  cinfo->src->next_input_byte = state.next_input_byte;
  cinfo->src->bytes_in_buffer = state.bytes_in_buffer;
  ASSIGN_STATE(entropy->saved, state.cur);
  entropy->restarts_to_go--;
  return 1;
}

void jinit_huff_decoder(j_decompress_ptr cinfo) {
  huff_entropy_decoder *entropy;
  long i;

  entropy = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(huff_entropy_decoder));
  cinfo->entropy = &entropy->pub;
  entropy->pub.start_pass = start_pass_huff_decoder;
  entropy->pub.decode_mcu = decode_mcu;
  for (i = 0; i < NUM_HUFF_TBLS; i++) {
    entropy->dc_derived_tbls[i] = entropy->ac_derived_tbls[i] = NULL;
  }
}
