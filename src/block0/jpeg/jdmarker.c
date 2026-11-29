#include "common/common.h"
#include "common/jpeglib.h"

/* jdmarker.c: the IJG JPEG library's (release 5) JPEG marker reader */

#define M_SOI 0xD8
#define JERR_BAD_LENGTH 0x09
#define JERR_NO_SOI 0x2D
#define JERR_SOI_DUPLICATE 0x35
#define JTRC_DRI 0x4A
#define JTRC_MISC_MARKER 0x53
#define JTRC_SOI 0x5E
#define JWRN_EXTRANEOUS_DATA 0x67
#define JFIF_LEN 14
#define JERR_JFIF_MAJOR 0x26
#define JTRC_APP0 0x45
#define JTRC_JFIF 0x4F
#define JTRC_JFIF_BADTHUMBNAILSIZE 0x50
#define JTRC_JFIF_MINOR 0x51
#define JTRC_JFIF_THUMBNAIL 0x52
#define JERR_DAC_INDEX 0x15
#define JERR_DAC_VALUE 0x16
#define JTRC_DAC 0x47
#define NUM_ARITH_TBLS 16
#define JTRC_RST 0x5A
#define JTRC_RECOVERY_ACTION 0x59
#define JWRN_MUST_RESYNC 0x6B
#define JPEG_HEADER_OK 0
#define JPEG_HEADER_TABLES_ONLY 1
#define JERR_SOF_UNSUPPORTED 0x34
#define JTRC_EOI 0x4D
#define JTRC_PARMLESS_MARKER 0x54
#define M_TEM 0x1
#define M_SOF0 0xC0
#define M_SOF1 0xC1
#define M_SOF2 0xC2
#define M_SOF3 0xC3
#define M_DHT 0xC4
#define M_SOF5 0xC5
#define M_SOF6 0xC6
#define M_SOF7 0xC7
#define M_JPG 0xC8
#define M_SOF9 0xC9
#define M_SOF10 0xCA
#define M_SOF11 0xCB
#define M_DAC 0xCC
#define M_SOF13 0xCD
#define M_SOF14 0xCE
#define M_SOF15 0xCF
#define M_RST0 0xD0
#define M_RST1 0xD1
#define M_RST2 0xD2
#define M_RST3 0xD3
#define M_RST4 0xD4
#define M_RST5 0xD5
#define M_RST6 0xD6
#define M_RST7 0xD7
#define M_EOI 0xD9
#define M_SOS 0xDA
#define M_DQT 0xDB
#define M_DNL 0xDC
#define M_DRI 0xDD
#define M_APP0 0xE0
#define M_APP1 0xE1
#define M_APP2 0xE2
#define M_APP3 0xE3
#define M_APP4 0xE4
#define M_APP5 0xE5
#define M_APP6 0xE6
#define M_APP7 0xE7
#define M_APP8 0xE8
#define M_APP9 0xE9
#define M_APP10 0xEA
#define M_APP11 0xEB
#define M_APP12 0xEC
#define M_APP13 0xED
#define M_APP14 0xEE
#define M_APP15 0xEF
#define M_COM 0xFE
#define ADOBE_LEN 12
#define GETJOCTET(value) (value)
#define JTRC_ADOBE 0x44
#define JTRC_APP14 0x46
#define JTRC_DQT 0x49
#define JERR_DQT_INDEX 0x19
#define JTRC_QUANTVALS 0x55
#define DCTSIZE2 64
#define MAX_COMPS_IN_SCAN 4
#define JERR_SOS_NO_SOF 0x36
#define JTRC_SOS 0x5F
#define JERR_BAD_COMPONENT_ID 0x05
#define JTRC_SOS_COMPONENT 0x60
#define JWRN_NOT_SEQUENTIAL 0x6C
#define JTRC_SOF 0x5C
#define JERR_SOF_DUPLICATE 0x32
#define JERR_EMPTY_IMAGE 0x1A
#define JERR_IMAGE_TOO_BIG 0x23
#define JERR_BAD_PRECISION 0x0C
#define JERR_COMPONENT_COUNT 0x13
#define JTRC_SOF_COMPONENT 0x5D
#define JPEG_MAX_DIMENSION 65500L
#define BITS_IN_JSAMPLE 8
#define MAX_COMPONENTS 10
#define JTRC_DHT 0x48
#define JTRC_HUFFBITS 0x4E
#define JERR_DHT_COUNTS 0x17
#define JERR_DHT_INDEX 0x18
#define MEMCOPY(dest, src, size) memcpy(dest, src, size)

long read_markers(j_decompress_ptr cinfo);
long read_restart_marker(j_decompress_ptr cinfo);
long skip_variable(j_decompress_ptr cinfo);
long get_app0(j_decompress_ptr cinfo);
long get_app14(j_decompress_ptr cinfo);

long get_soi(j_decompress_ptr cinfo) {
  long i;

  TRACEMS(cinfo, 1, JTRC_SOI);
  if (cinfo->marker->saw_SOI) {
    ERREXIT(cinfo, JERR_SOI_DUPLICATE);
  }
  for (i = 0; i < 16; i++) {
    cinfo->arith_dc_L[i] = 0;
    cinfo->arith_dc_U[i] = 1;
    cinfo->arith_ac_K[i] = 5;
  }
  cinfo->restart_interval = 0;
  cinfo->jpeg_color_space = JCS_UNKNOWN;
  cinfo->CCIR601_sampling = 0;
  cinfo->saw_JFIF_marker = 0;
  cinfo->density_unit = 0;
  cinfo->X_density = 1;
  cinfo->Y_density = 1;
  cinfo->saw_Adobe_marker = 0;
  cinfo->Adobe_transform = 0;
  cinfo->marker->saw_SOI = 1;
  return 1;
}

long get_sof(j_decompress_ptr cinfo) {
  long length;
  long c;
  long ci;
  jpeg_component_info *compptr;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);

  INPUT_BYTE(cinfo, cinfo->data_precision, return 0);
  INPUT_2BYTES(cinfo, cinfo->image_height, return 0);
  INPUT_2BYTES(cinfo, cinfo->image_width, return 0);
  INPUT_BYTE(cinfo, cinfo->num_components, return 0);

  length -= 8;

  TRACEMS4(cinfo, 1, JTRC_SOF, cinfo->unread_marker, (long)cinfo->image_width, (long)cinfo->image_height,
           cinfo->num_components);

  if (cinfo->marker->saw_SOF) {
    ERREXIT(cinfo, JERR_SOF_DUPLICATE);
  }

  if (cinfo->image_height <= 0 || cinfo->image_width <= 0 || cinfo->num_components <= 0) {
    ERREXIT(cinfo, JERR_EMPTY_IMAGE);
  }

  if ((long)cinfo->image_height > (long)JPEG_MAX_DIMENSION || (long)cinfo->image_width > (long)JPEG_MAX_DIMENSION) {
    ERREXIT1(cinfo, JERR_IMAGE_TOO_BIG, (ulong)JPEG_MAX_DIMENSION);
  }

  if (cinfo->data_precision != BITS_IN_JSAMPLE) {
    ERREXIT1(cinfo, JERR_BAD_PRECISION, cinfo->data_precision);
  }

  if (cinfo->num_components > MAX_COMPONENTS) {
    ERREXIT2(cinfo, JERR_COMPONENT_COUNT, cinfo->num_components, MAX_COMPONENTS);
  }

  if (length != (cinfo->num_components * 3)) {
    ERREXIT(cinfo, JERR_BAD_LENGTH);
  }

  if (cinfo->comp_info == NULL) {
    cinfo->comp_info = (jpeg_component_info *)(*cinfo->mem->alloc_small)(
        (j_common_ptr)cinfo, JPOOL_IMAGE, cinfo->num_components * sizeof(jpeg_component_info));
  }

  ci = 0;
  compptr = cinfo->comp_info;
  while (1) {
    if (!(ci < cinfo->num_components)) {
      break;
    }
    compptr->component_index = ci;
    INPUT_BYTE(cinfo, compptr->component_id, return 0);
    INPUT_BYTE(cinfo, c, return 0);
    compptr->h_samp_factor = (c >> 4) & 15;
    compptr->v_samp_factor = (c) & 15;
    INPUT_BYTE(cinfo, compptr->quant_tbl_no, return 0);

    TRACEMS4(cinfo, 1, JTRC_SOF_COMPONENT, compptr->component_id, compptr->h_samp_factor, compptr->v_samp_factor,
             compptr->quant_tbl_no);
    ci++;
    compptr++;
  }

  cinfo->marker->saw_SOF = 1;

  INPUT_SYNC(cinfo);
  return 1;
}

long get_sos(j_decompress_ptr cinfo) {
  long length;
  long i;
  long ci;
  long n;
  long c;
  long cc;
  long ccc;
  jpeg_component_info *compptr;
  INPUT_VARS(cinfo);

  if (!cinfo->marker->saw_SOF) {
    ERREXIT(cinfo, JERR_SOS_NO_SOF);
  }

  INPUT_2BYTES(cinfo, length, return 0);

  INPUT_BYTE(cinfo, n, return 0);

  if (length != (n * 2 + 6) || n < 1 || n > MAX_COMPS_IN_SCAN) {
    ERREXIT(cinfo, JERR_BAD_LENGTH);
  }

  TRACEMS1(cinfo, 1, JTRC_SOS, n);

  cinfo->comps_in_scan = n;

  i = 0;
  while (1) {
    if (!(i < n)) {
      break;
    }
    INPUT_BYTE(cinfo, cc, return 0);
    INPUT_BYTE(cinfo, c, return 0);

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
      if (cc == compptr->component_id) {
        goto id_found;
      }
    }

    ERREXIT1(cinfo, JERR_BAD_COMPONENT_ID, cc);

  id_found:

    cinfo->cur_comp_info[i] = compptr;
    compptr->dc_tbl_no = (c >> 4) & 15;
    compptr->ac_tbl_no = (c) & 15;

    TRACEMS3(cinfo, 1, JTRC_SOS_COMPONENT, cc, compptr->dc_tbl_no, compptr->ac_tbl_no);
    i++;
  }

  INPUT_BYTE(cinfo, c, return 0);
  INPUT_BYTE(cinfo, cc, return 0);
  INPUT_BYTE(cinfo, ccc, return 0);
  if (c != 0 || cc != DCTSIZE2 - 1 || ccc != 0) {
    WARNMS(cinfo, JWRN_NOT_SEQUENTIAL);
  }

  cinfo->marker->next_restart_num = 0;

  INPUT_SYNC(cinfo);
  return 1;
}

long get_app0(j_decompress_ptr cinfo) {
  long length;
  uchar b[JFIF_LEN];
  long buffp;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  length -= 2;

  if (length >= JFIF_LEN) {
    for (buffp = 0; buffp < JFIF_LEN; buffp++) {
      INPUT_BYTE(cinfo, b[buffp], return 0);
    }
    length -= JFIF_LEN;

    if (b[0] == 0x4A && b[1] == 0x46 && b[2] == 0x49 && b[3] == 0x46 && b[4] == 0) {
      if (b[5] != 1) {
        ERREXIT2(cinfo, JERR_JFIF_MAJOR, b[5], b[6]);
      }

      if (b[6] > 2) {
        TRACEMS2(cinfo, 1, JTRC_JFIF_MINOR, b[5], b[6]);
      }

      cinfo->saw_JFIF_marker = 1;
      cinfo->density_unit = b[7];
      cinfo->X_density = (b[8] << 8) + b[9];
      cinfo->Y_density = (b[10] << 8) + b[11];
      TRACEMS3(cinfo, 1, JTRC_JFIF, cinfo->X_density, cinfo->Y_density, cinfo->density_unit);
      if (b[12] | b[13]) {
        TRACEMS2(cinfo, 1, JTRC_JFIF_THUMBNAIL, b[12], b[13]);
      }
      if (length != ((long)b[12] * (long)b[13] * (long)3)) {
        TRACEMS1(cinfo, 1, JTRC_JFIF_BADTHUMBNAILSIZE, (long)length);
      }
    } else {
      TRACEMS1(cinfo, 1, JTRC_APP0, (long)length + JFIF_LEN);
    }
  } else {
    TRACEMS1(cinfo, 1, JTRC_APP0, (long)length);
  }

  INPUT_SYNC(cinfo);
  if (length > 0) {
    (*cinfo->src->skip_input_data)(cinfo, (long)length);
  }

  return 1;
}

long get_app14(j_decompress_ptr cinfo) {
  long length;
  uchar b[ADOBE_LEN];
  long buffp;
  ulong version;
  ulong flags0;
  ulong flags1;
  ulong transform;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  length -= 2;

  if (length >= ADOBE_LEN) {
    for (buffp = 0; buffp < ADOBE_LEN; buffp++) {
      INPUT_BYTE(cinfo, b[buffp], return 0);
    }
    length -= ADOBE_LEN;

    if (b[0] == 0x41 && b[1] == 0x64 && b[2] == 0x6F && b[3] == 0x62 && b[4] == 0x65) {
      version = (b[5] << 8) + b[6];
      flags0 = (b[7] << 8) + b[8];
      flags1 = (b[9] << 8) + b[10];
      transform = b[11];
      TRACEMS4(cinfo, 1, JTRC_ADOBE, version, flags0, flags1, transform);
      cinfo->saw_Adobe_marker = 1;
      cinfo->Adobe_transform = (uchar)transform;
    } else {
      TRACEMS1(cinfo, 1, JTRC_APP14, (long)length + ADOBE_LEN);
    }
  } else {
    TRACEMS1(cinfo, 1, JTRC_APP14, (long)length);
  }

  INPUT_SYNC(cinfo);
  if (length > 0) {
    (*cinfo->src->skip_input_data)(cinfo, (long)length);
  }

  return 1;
}

long get_dac(j_decompress_ptr cinfo) {
  long length;
  long index;
  long val;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  length -= 2;

  while (length > 0) {
    INPUT_BYTE(cinfo, index, return 0);
    INPUT_BYTE(cinfo, val, return 0);

    length -= 2;

    TRACEMS2(cinfo, 1, JTRC_DAC, index, val);

    if (index < 0 || index >= (2 * NUM_ARITH_TBLS)) {
      ERREXIT1(cinfo, JERR_DAC_INDEX, index);
    }

    if (index >= NUM_ARITH_TBLS) {
      cinfo->arith_ac_K[index - NUM_ARITH_TBLS] = (uchar)val;
    } else {
      cinfo->arith_dc_L[index] = (uchar)(val & 0x0F);
      cinfo->arith_dc_U[index] = (uchar)(val >> 4);
      if (cinfo->arith_dc_L[index] > cinfo->arith_dc_U[index]) {
        ERREXIT1(cinfo, JERR_DAC_VALUE, val);
      }
    }
  }

  INPUT_SYNC(cinfo);
  return 1;
}

long get_dht(j_decompress_ptr cinfo) {
  long length;
  uchar bits[17];
  uchar huffval[256];
  long i;
  long index;
  long count;
  JHUFF_TBL **htblptr;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  length -= 2;

  while (1) {
    if (!(length > 0)) {
      break;
    }
    INPUT_BYTE(cinfo, index, return 0);

    TRACEMS1(cinfo, 1, JTRC_DHT, index);

    bits[0] = 0;
    count = 0;
    for (i = 1; i <= 16; i++) {
      INPUT_BYTE(cinfo, bits[i], return 0);
      count += bits[i];
    }

    length -= 1 + 16;

    TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[1], bits[2], bits[3], bits[4], bits[5], bits[6], bits[7], bits[8]);
    TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[9], bits[10], bits[11], bits[12], bits[13], bits[14], bits[15], bits[16]);

    if (count > 256 || ((long)count) > length) {
      ERREXIT(cinfo, JERR_DHT_COUNTS);
    }

    for (i = 0; i < count; i++) {
      INPUT_BYTE(cinfo, huffval[i], return 0);
    }

    length -= count;

    if (index & 0x10) {
      index -= 0x10;
      htblptr = &cinfo->ac_huff_tbl_ptrs[index];
    } else {
      htblptr = &cinfo->dc_huff_tbl_ptrs[index];
    }

    if (index < 0 || index >= NUM_HUFF_TBLS) {
      ERREXIT1(cinfo, JERR_DHT_INDEX, index);
    }

    if (*htblptr == NULL) {
      *htblptr = jpeg_alloc_huff_table((j_common_ptr)cinfo);
    }

    MEMCOPY((*htblptr)->bits, bits, sizeof((*htblptr)->bits));
    MEMCOPY((*htblptr)->huffval, huffval, sizeof((*htblptr)->huffval));
  }

  INPUT_SYNC(cinfo);
  return 1;
}

long get_dqt(j_decompress_ptr cinfo) {
  long length;
  long n;
  long i;
  long prec;
  ulong tmp;
  JQUANT_TBL *quant_ptr;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  length -= 2;

  while (1) {
    if (!(length > 0)) {
      break;
    }
    INPUT_BYTE(cinfo, n, return 0);
    prec = n >> 4;
    n &= 0x0F;

    TRACEMS2(cinfo, 1, JTRC_DQT, n, prec);

    if (n >= NUM_QUANT_TBLS) {
      ERREXIT1(cinfo, JERR_DQT_INDEX, n);
    }

    if (cinfo->quant_tbl_ptrs[n] == NULL) {
      cinfo->quant_tbl_ptrs[n] = jpeg_alloc_quant_table((j_common_ptr)cinfo);
    }
    quant_ptr = cinfo->quant_tbl_ptrs[n];

    for (i = 0; i < DCTSIZE2; i++) {
      if (prec) {
        INPUT_2BYTES(cinfo, tmp, return 0);
      } else {
        INPUT_BYTE(cinfo, tmp, return 0);
      }
      quant_ptr->quantval[i] = (ushort)tmp;
    }

    i = 0;
    while (1) {
      if (!(i < DCTSIZE2)) {
        break;
      }
      TRACEMS8(cinfo, 2, JTRC_QUANTVALS, quant_ptr->quantval[i], quant_ptr->quantval[i + 1],
               quant_ptr->quantval[i + 2], quant_ptr->quantval[i + 3], quant_ptr->quantval[i + 4],
               quant_ptr->quantval[i + 5], quant_ptr->quantval[i + 6], quant_ptr->quantval[i + 7]);
      i += 8;
    }

    length -= DCTSIZE2 + 1;
    if (prec) {
      length -= DCTSIZE2;
    }
  }

  INPUT_SYNC(cinfo);
  return 1;
}

long get_dri(j_decompress_ptr cinfo) {
  long length;
  ulong tmp;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  if (length != 4) {
    ERREXIT(cinfo, JERR_BAD_LENGTH);
  }
  INPUT_2BYTES(cinfo, tmp, return 0);
  TRACEMS1(cinfo, 1, JTRC_DRI, tmp);
  cinfo->restart_interval = tmp;
  INPUT_SYNC(cinfo);
  return 1;
}

long skip_variable(j_decompress_ptr cinfo) {
  long length;
  INPUT_VARS(cinfo);

  INPUT_2BYTES(cinfo, length, return 0);
  TRACEMS2(cinfo, 1, JTRC_MISC_MARKER, cinfo->unread_marker, length);
  INPUT_SYNC(cinfo);
  (*cinfo->src->skip_input_data)(cinfo, length - 2);
  return 1;
}

long next_marker(j_decompress_ptr cinfo) {
  long c;
  INPUT_VARS(cinfo);

  for (;;) {
    INPUT_BYTE(cinfo, c, return 0);
    while (c != 0xFF) {
      cinfo->marker->discarded_bytes++;
      INPUT_SYNC(cinfo);
      INPUT_BYTE(cinfo, c, return 0);
    }
    do {
      INPUT_BYTE(cinfo, c, return 0);
    } while (c == 0xFF);
    if (c != 0) {
      break;
    }
    cinfo->marker->discarded_bytes += 2;
    INPUT_SYNC(cinfo);
  }
  if (cinfo->marker->discarded_bytes != 0) {
    WARNMS2(cinfo, JWRN_EXTRANEOUS_DATA, cinfo->marker->discarded_bytes, c);
    cinfo->marker->discarded_bytes = 0;
  }
  cinfo->unread_marker = c;
  INPUT_SYNC(cinfo);
  return 1;
}

long first_marker(j_decompress_ptr cinfo) {
  long c;
  long c2;
  INPUT_VARS(cinfo);

  INPUT_BYTE(cinfo, c, return 0);
  INPUT_BYTE(cinfo, c2, return 0);
  if (c != 0xFF || c2 != M_SOI) {
    ERREXIT2(cinfo, JERR_NO_SOI, c, c2);
  }
  cinfo->unread_marker = c2;
  INPUT_SYNC(cinfo);
  return 1;
}

long read_markers(j_decompress_ptr cinfo) {
  for (;;) {
    if (cinfo->unread_marker == 0) {
      if (!cinfo->marker->saw_SOI) {
        if (!first_marker(cinfo)) {
          return JPEG_SUSPENDED;
        }
      } else {
        if (!next_marker(cinfo)) {
          return JPEG_SUSPENDED;
        }
      }
    }

    switch (cinfo->unread_marker) {
      case M_SOI:
        if (!get_soi(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_SOF0:
      case M_SOF1:
        cinfo->arith_code = 0;
        if (!get_sof(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_SOF9:
        cinfo->arith_code = 1;
        if (!get_sof(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_SOF2:
      case M_SOF3:
      case M_SOF5:
      case M_SOF6:
      case M_SOF7:
      case M_JPG:
      case M_SOF10:
      case M_SOF11:
      case M_SOF13:
      case M_SOF14:
      case M_SOF15:
        ERREXIT1(cinfo, JERR_SOF_UNSUPPORTED, cinfo->unread_marker);
        break;

      case M_SOS:
        if (!get_sos(cinfo)) {
          return JPEG_SUSPENDED;
        }
        cinfo->unread_marker = 0;
        return JPEG_HEADER_OK;

      case M_EOI:
        TRACEMS(cinfo, 1, JTRC_EOI);
        cinfo->unread_marker = 0;
        return JPEG_HEADER_TABLES_ONLY;

      case M_DAC:
        if (!get_dac(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_DHT:
        if (!get_dht(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_DQT:
        if (!get_dqt(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_DRI:
        if (!get_dri(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_APP0:
      case M_APP1:
      case M_APP2:
      case M_APP3:
      case M_APP4:
      case M_APP5:
      case M_APP6:
      case M_APP7:
      case M_APP8:
      case M_APP9:
      case M_APP10:
      case M_APP11:
      case M_APP12:
      case M_APP13:
      case M_APP14:
      case M_APP15:
        if (!(*cinfo->marker->process_APPn[cinfo->unread_marker - (long)M_APP0])(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_COM:
        if (!(*cinfo->marker->process_COM)(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      case M_RST0:
      case M_RST1:
      case M_RST2:
      case M_RST3:
      case M_RST4:
      case M_RST5:
      case M_RST6:
      case M_RST7:
      case M_TEM:
        TRACEMS1(cinfo, 1, JTRC_PARMLESS_MARKER, cinfo->unread_marker);
        break;

      case M_DNL:
        if (!skip_variable(cinfo)) {
          return JPEG_SUSPENDED;
        }
        break;

      default:

        ERREXIT1(cinfo, JERR_UNKNOWN_MARKER, cinfo->unread_marker);
        break;
    }

    cinfo->unread_marker = 0;
  }
}

long read_restart_marker(j_decompress_ptr cinfo) {
  if (cinfo->unread_marker == 0) {
    if (!next_marker(cinfo)) {
      return 0;
    }
  }

  if (cinfo->unread_marker == ((long)M_RST0 + cinfo->marker->next_restart_num)) {
    TRACEMS1(cinfo, 2, JTRC_RST, cinfo->marker->next_restart_num);
    cinfo->unread_marker = 0;
  } else {
    if (!(*cinfo->src->resync_to_restart)(cinfo)) {
      return 0;
    }
  }

  cinfo->marker->next_restart_num = (cinfo->marker->next_restart_num + 1) & 7;

  return 1;
}

long jpeg_resync_to_restart(j_decompress_ptr cinfo) {
  long marker = cinfo->unread_marker;
  long desired = cinfo->marker->next_restart_num;
  long action = 1;

  WARNMS2(cinfo, JWRN_MUST_RESYNC, marker, desired);

  for (;;) {
    if (marker < (long)M_SOF0) {
      action = 2;
    } else if (marker < (long)M_RST0 || marker > (long)M_RST7) {
      action = 3;
    } else {
      if (marker == ((long)M_RST0 + ((desired + 1) & 7)) || marker == ((long)M_RST0 + ((desired + 2) & 7))) {
        action = 3;
      } else if (marker == ((long)M_RST0 + ((desired - 1) & 7)) || marker == ((long)M_RST0 + ((desired - 2) & 7))) {
        action = 2;
      } else {
        action = 1;
      }
    }
    TRACEMS2(cinfo, 4, JTRC_RECOVERY_ACTION, marker, action);
    switch (action) {
      case 1:

        cinfo->unread_marker = 0;
        return 1;
      case 2:

        if (!next_marker(cinfo)) {
          return 0;
        }
        marker = cinfo->unread_marker;
        break;
      case 3:

        return 1;
    }
  }
}

void reset_marker_reader(j_decompress_ptr cinfo) {
  cinfo->unread_marker = 0;
  cinfo->marker->saw_SOI = 0;
  cinfo->marker->saw_SOF = 0;
  cinfo->marker->discarded_bytes = 0;
  cinfo->comp_info = NULL;
}

void jinit_marker_reader(j_decompress_ptr cinfo) {
  long i;

  if (cinfo->marker == NULL) {
    cinfo->marker = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_PERMANENT, sizeof(struct jpeg_marker_reader));
  }
  cinfo->marker->reset_marker_reader = reset_marker_reader;
  cinfo->marker->read_markers = read_markers;
  cinfo->marker->read_restart_marker = read_restart_marker;
  cinfo->marker->process_COM = skip_variable;
  for (i = 0; i < 16; i++) {
    cinfo->marker->process_APPn[i] = skip_variable;
  }
  cinfo->marker->process_APPn[0] = get_app0;
  cinfo->marker->process_APPn[14] = get_app14;
  reset_marker_reader(cinfo);
}
