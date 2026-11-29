/* gethdr.c, header decoding */

#include "common/common.h"
#include "block1/mpeg2dec.h"

int Headers(void) {
  int ret;

  ld = &base;

  /* return when end of sequence (0) or picture header has been parsed (1) */
  ret = Get_Hdr();

  if (Two_Streams) {
    ld = &enhan;
    Get_Hdr();
    ld = &base;
  }

  return ret;
}

/* decode headers from one input stream until an End of Sequence or picture start code
   is found */
int Get_Hdr(void) {
  unsigned int code;

  for (;;) {
    /* look for next_start_code */
    next_start_code();
    code = Get_Bits32();

    switch (code) {
      case SEQUENCE_HEADER_CODE:
        sequence_header();
        break;
      case GROUP_START_CODE:
        group_of_pictures_header();
        break;
      case PICTURE_START_CODE:
        picture_header();
        return 1;
        break;
      case SEQUENCE_END_CODE:
        return 0;
        break;
      default:
        break;
    }
  }
}

/* align to start of next next_start_code */
void next_start_code(void) {
  /* byte align */
  Flush_Buffer(ld->Incnt & 7);
  while (Show_Bits(24) != 0x01L) {
    Flush_Buffer(8);
  }
}

void sequence_header(void) {
  int i;

  horizontal_size = Get_Bits(12);
  vertical_size = Get_Bits(12);
  Get_Bits(4);  /* aspect_ratio_information */
  Get_Bits(4);  /* frame_rate_code */
  Get_Bits(18); /* bit_rate_value */
  Flush_Buffer(1);
  Get_Bits(10); /* vbv_buffer_size */
  Get_Bits(1);  /* constrained_parameters_flag */

  if (Get_Bits(1)) { /* load_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  } else {
    for (i = 0; i < 64; i++) {
      ld->intra_quantizer_matrix[i] = default_intra_quantizer_matrix[i];
    }
  }

  if (Get_Bits(1)) { /* load_non_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->non_intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  } else {
    for (i = 0; i < 64; i++) {
      ld->non_intra_quantizer_matrix[i] = 16;
    }
  }

  /* copy luminance to chrominance matrices */
  for (i = 0; i < 64; i++) {
    ld->chroma_intra_quantizer_matrix[i] = ld->intra_quantizer_matrix[i];

    ld->chroma_non_intra_quantizer_matrix[i] = ld->non_intra_quantizer_matrix[i];
  }

  extension_and_user_data();
}

/* decode group of pictures header */
/* ISO/IEC 13818-2 section 6.2.2.6 */
void group_of_pictures_header(void) {
  Get_Bits(1); /* drop_flag */
  Get_Bits(5); /* hour */
  Get_Bits(6); /* minute */
  Flush_Buffer(1);
  Get_Bits(6); /* sec */
  Get_Bits(6); /* frame */
  Get_Bits(1); /* closed_gop */
  Get_Bits(1); /* broken_link */

  extension_and_user_data();
}

/* decode picture header */
/* ISO/IEC 13818-2 section 6.2.3 */
void picture_header(void) {
  /* unless later overwritten by picture_spatial_scalable_extension() */
  ld->pict_scal = 0;

  Get_Bits(10); /* temporal_reference */
  picture_coding_type = Get_Bits(3);
  Get_Bits(16); /* vbv_delay */

  if (picture_coding_type == P_TYPE || picture_coding_type == B_TYPE) {
    full_pel_forward_vector = Get_Bits(1);
    forward_f_code = Get_Bits(3) - 1;
  }
  if (picture_coding_type == B_TYPE) {
    full_pel_backward_vector = Get_Bits(1);
    backward_f_code = Get_Bits(3) - 1;
  }

  extra_bit_information();
  extension_and_user_data();
}

/* decode slice header */
/* ISO/IEC 13818-2 section 6.2.4 */
int slice_header(void) {
  int slice_vertical_position_extension;
  int quantizer_scale_code;

  slice_vertical_position_extension = (ld->MPEG2_Flag && vertical_size > 2800) ? Get_Bits(3) : 0;

  if (ld->scalable_mode == SC_DP) {
    ld->priority_breakpoint = Get_Bits(7);
  }

  quantizer_scale_code = Get_Bits(5);
  ld->quantizer_scale = ld->MPEG2_Flag
                            ? (ld->q_scale_type ? Non_Linear_quantizer_scale[quantizer_scale_code]
                                                : quantizer_scale_code << 1)
                            : quantizer_scale_code;

  /* slice_id introduced in March 1995 as part of the video corridendum
     (after the IS was drafted in November 1994) */
  if (Get_Bits(1)) {
    Get_Bits(1);     /* intra_slice */
    Flush_Buffer(7); /* slice_picture_id_enable, slice_picture_id */
    extra_bit_information();
  }

  return slice_vertical_position_extension;
}

/* decode extension and user data */
/* ISO/IEC 13818-2 section 6.2.2.2 */
void extension_and_user_data(void) {
  int code, ext_ID;

  next_start_code();

  while ((code = Show_Bits(32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
    if (code == EXTENSION_START_CODE) {
      Flush_Buffer32();
      ext_ID = Get_Bits(4);
      switch (ext_ID) {
        case SEQUENCE_EXTENSION_ID:
          sequence_extension();
          break;
        case SEQUENCE_DISPLAY_EXTENSION_ID:
          sequence_display_extension();
          break;
        case QUANT_MATRIX_EXTENSION_ID:
          quant_matrix_extension();
          break;
        case SEQUENCE_SCALABLE_EXTENSION_ID:
          sequence_scalable_extension();
          break;
        case PICTURE_DISPLAY_EXTENSION_ID:
          picture_display_extension();
          break;
        case PICTURE_CODING_EXTENSION_ID:
          picture_coding_extension();
          break;
        case PICTURE_SPATIAL_SCALABLE_EXTENSION_ID:
          picture_spatial_scalable_extension();
          break;
        case PICTURE_TEMPORAL_SCALABLE_EXTENSION_ID:
          picture_temporal_scalable_extension();
          break;
      }
    } else {
      Flush_Buffer32(); /* user data */
    }
    next_start_code();
  }
}

void sequence_extension(void) {
  int horizontal_size_extension;
  int vertical_size_extension;

  ld->MPEG2_Flag = 1;

  ld->scalable_mode = SC_NONE; /* unless overwritten by sequence_scalable_extension() */

  Get_Bits(8); /* profile_and_level_indication */
  progressive_sequence = Get_Bits(1);
  chroma_format = Get_Bits(2);
  horizontal_size_extension = Get_Bits(2);
  vertical_size_extension = Get_Bits(2);
  Get_Bits(12); /* bit_rate_extension */
  Flush_Buffer(1);
  Get_Bits(8); /* vbv_buffer_size_extension */
  Get_Bits(1); /* low_delay */
  Get_Bits(2); /* frame_rate_extension_n */
  Get_Bits(5); /* frame_rate_extension_d */

  horizontal_size = (horizontal_size_extension << 12) | (horizontal_size & 0x0fff);
  vertical_size = (vertical_size_extension << 12) | (vertical_size & 0x0fff);
}

/* decode sequence display extension */
void sequence_display_extension(void) {
  Get_Bits(3); /* video_format */
  if (Get_Bits(1)) { /* color_description */
    Get_Bits(8); /* color_primaries */
    Get_Bits(8); /* transfer_characteristics */
    matrix_coefficients = Get_Bits(8);
  }

  Get_Bits(14); /* display_horizontal_size */
  Flush_Buffer(1);
  Get_Bits(14); /* display_vertical_size */
}

void quant_matrix_extension(void) {
  int i;

  if (Get_Bits(1)) { /* load_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->chroma_intra_quantizer_matrix[scan[ZIG_ZAG][i]] =
          ld->intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  }

  if (Get_Bits(1)) { /* load_non_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->chroma_non_intra_quantizer_matrix[scan[ZIG_ZAG][i]] =
          ld->non_intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  }

  if (Get_Bits(1)) { /* load_chroma_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->chroma_intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  }

  if (Get_Bits(1)) { /* load_chroma_non_intra_quantizer_matrix */
    for (i = 0; i < 64; i++) {
      ld->chroma_non_intra_quantizer_matrix[scan[ZIG_ZAG][i]] = Get_Bits(8);
    }
  }
}

/* decode sequence scalable extension */
/* ISO/IEC 13818-2 section 6.2.2.5 */
void sequence_scalable_extension(void) {
  /* values (without the +1 offset) of scalable_mode are defined in
     Table 6-10 of ISO/IEC 13818-2 */
  ld->scalable_mode = Get_Bits(2) + 1; /* add 1 to make SC_DP != SC_NONE */

  Get_Bits(4); /* layer_id */

  if (ld->scalable_mode == SC_SPAT) {
    lower_layer_prediction_horizontal_size = Get_Bits(14);
    Flush_Buffer(1);
    lower_layer_prediction_vertical_size = Get_Bits(14);
    horizontal_subsampling_factor_m = Get_Bits(5);
    horizontal_subsampling_factor_n = Get_Bits(5);
    vertical_subsampling_factor_m = Get_Bits(5);
    vertical_subsampling_factor_n = Get_Bits(5);
  }
}

/* decode sequence extension */
/* ISO/IEC 13818-2 section 6.2.2.3 */

void picture_display_extension(void) {
  int i;
  int number_of_frame_center_offsets;
  short frame_center_horizontal_offset[3];
  short frame_center_vertical_offset[3];

  /* derive number_of_frame_center_offsets */
  if (progressive_sequence) {
    number_of_frame_center_offsets = 1;
  } else {
    if (picture_structure != FRAME_PICTURE) {
      number_of_frame_center_offsets = 1;
    } else {
      if (repeat_first_field) {
        number_of_frame_center_offsets = 3;
      } else {
        number_of_frame_center_offsets = 2;
      }
    }
  }

  /* now parse */
  for (i = 0; i < number_of_frame_center_offsets; i++) {
    frame_center_horizontal_offset[i] = Get_Bits(16);
    Flush_Buffer(1);
    frame_center_vertical_offset[i] = Get_Bits(16);
    Flush_Buffer(1);
  }
}

/* decode picture coding extension */
void picture_coding_extension(void) {
  f_code_0_0 = Get_Bits(4) - 1;
  f_code_0_1 = Get_Bits(4) - 1;
  f_code_1_0 = Get_Bits(4) - 1;
  f_code_1_1 = Get_Bits(4) - 1;

  intra_dc_precision = Get_Bits(2);
  picture_structure = Get_Bits(2);
  top_field_first = Get_Bits(1);
  frame_pred_frame_dct = Get_Bits(1);
  concealment_motion_vectors = Get_Bits(1);
  ld->q_scale_type = Get_Bits(1);
  intra_vlc_format = Get_Bits(1);
  ld->alternate_scan = Get_Bits(1);
  repeat_first_field = Get_Bits(1);
  Get_Bits(1); /* chroma_420_type */
  progressive_frame = Get_Bits(1);

  if (Get_Bits(1)) { /* composite_display_flag */
    Get_Bits(1); /* v_axis */
    Get_Bits(3); /* field_sequence */
    Get_Bits(1); /* sub_carrier */
    Get_Bits(7); /* burst_amplitude */
    Get_Bits(8); /* sub_carrier_phase */
  }
}

void picture_spatial_scalable_extension(void) {
  ld->pict_scal = 1; /* use spatial scalability in this picture */

  lower_layer_temporal_reference = Get_Bits(10);
  Flush_Buffer(1);
  lower_layer_horizontal_offset = Get_Bits(15);
  if (lower_layer_horizontal_offset >= 16384) {
    lower_layer_horizontal_offset -= 32768;
  }
  Flush_Buffer(1);
  lower_layer_vertical_offset = Get_Bits(15);
  if (lower_layer_vertical_offset >= 16384) {
    lower_layer_vertical_offset -= 32768;
  }
  spatial_temporal_weight_code_table_index = Get_Bits(2);
  lower_layer_progressive_frame = Get_Bits(1);
  lower_layer_deinterlaced_field_select = Get_Bits(1);
}

/* decode temporal scalable extension */
/* ISO/IEC 13818-2 section 6.2.3.4. */
void picture_temporal_scalable_extension(void) {
}

/* decode extra bit information */
/* ISO/IEC 13818-2 section 6.2.3.4. */
void extra_bit_information(void) {
  while (Get_Bits1()) {
    Flush_Buffer(8);
  }
}
