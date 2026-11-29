#ifndef JPEGLIB_H
#define JPEGLIB_H

#include "common/ultra.h"

typedef struct jpeg_common_struct *j_common_ptr;
typedef struct jpeg_decompress_struct *j_decompress_ptr;

struct jpeg_error_mgr {
  void (*error_exit)(j_common_ptr cinfo);
  void (*emit_message)(j_common_ptr cinfo, long msg_level);
  void (*output_message)(j_common_ptr cinfo);
  void (*format_message)(j_common_ptr cinfo, char *buffer);
  void (*reset_error_mgr)(j_common_ptr cinfo);
  long msg_code;
  union {
    long i[8];
    char s[80];
  } msg_parm;
  long trace_level;
  long num_warnings;
  const char *const *jpeg_message_table;
  long last_jpeg_message;
  const char *const *addon_message_table;
  long first_addon_message;
  long last_addon_message;
};

#define JMSG_LENGTH_MAX 200

struct jpeg_memory_mgr {
  void *(*alloc_small)(j_common_ptr cinfo, long pool_id, ulong sizeofobject);
  void *(*alloc_large)(j_common_ptr cinfo, long pool_id, ulong sizeofobject);
  void *alloc_sarray;
  void *alloc_barray;
  void *request_virt_sarray;
  void *request_virt_barray;
  void *realize_virt_arrays;
  void *access_virt_sarray;
  void *access_virt_barray;
  void (*free_pool)(j_common_ptr cinfo, long pool_id);
  void (*self_destruct)(j_common_ptr cinfo);
  long max_memory_to_use;
};

#define jpeg_common_fields \
  struct jpeg_error_mgr *err; \
  struct jpeg_memory_mgr *mem; \
  void *progress; \
  long is_decompressor; \
  long global_state

struct jpeg_common_struct {
  jpeg_common_fields;
};

typedef struct {
  long component_id;
  long component_index;
  long h_samp_factor;
  long v_samp_factor;
  long quant_tbl_no;
  long dc_tbl_no;
  long ac_tbl_no;
  ulong width_in_blocks;
  ulong height_in_blocks;
  long DCT_scaled_size;
  ulong downsampled_width;
  ulong downsampled_height;
  long component_needed;
  long MCU_width;
  long MCU_height;
  long MCU_blocks;
  long MCU_sample_width;
  long last_col_width;
  long last_row_height;
  void *dct_table;
} jpeg_component_info;

#define JCS_UNKNOWN 0
#define JCS_GRAYSCALE 1
#define JCS_RGB 2
#define JCS_YCbCr 3
#define JCS_CMYK 4
#define JCS_YCCK 5

typedef struct {
  ushort quantval[64];
  long sent_table;
} JQUANT_TBL;

typedef struct {
  uchar bits[17];
  uchar huffval[256];
  long sent_table;
} JHUFF_TBL;

#define NUM_QUANT_TBLS 4
#define NUM_HUFF_TBLS 4
#define JPOOL_PERMANENT 0
#define JPOOL_IMAGE 1
#define JPOOL_NUMPOOLS 2
#define CSTATE_START 100
#define DSTATE_START 200
#define JPEG_APP0 0xE0
#define JPEG_COM 0xFE

#define JERR_OUT_OF_MEMORY 0x2E
#define JERR_UNKNOWN_MARKER 0x3C

typedef long (*jpeg_marker_parser_method)(j_decompress_ptr cinfo);

struct jpeg_source_mgr {
  uchar *next_input_byte;
  ulong bytes_in_buffer;
  void (*init_source)(j_decompress_ptr cinfo);
  long (*fill_input_buffer)(j_decompress_ptr cinfo);
  void (*skip_input_data)(j_decompress_ptr cinfo, long num_bytes);
  long (*resync_to_restart)(j_decompress_ptr cinfo);
  void (*term_source)(j_decompress_ptr cinfo);
};

struct jpeg_decomp_master {
  void (*prepare_for_pass)(j_decompress_ptr cinfo);
  void (*finish_pass)(j_decompress_ptr cinfo);
  long is_last_pass;
  long eoi_processed;
};

struct jpeg_d_main_controller {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
  void (*process_data)(j_decompress_ptr cinfo, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail);
  ulong num_chunks;
};

struct jpeg_d_coef_controller {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
  long (*decompress_data)(j_decompress_ptr cinfo, uchar ***output_buf);
};

typedef short JBLOCK[64];

struct jpeg_d_post_controller {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
  void (*post_process_data)(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                            ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail);
};

struct jpeg_color_deconverter {
  void (*start_pass)(j_decompress_ptr cinfo);
  void (*color_convert)(j_decompress_ptr cinfo, uchar ***input_buf, ulong input_row, uchar **output_buf,
                        long num_rows);
};

struct jpeg_upsampler {
  void (*start_pass)(j_decompress_ptr cinfo);
  void (*upsample)();
  long need_context_rows;
};

struct jpeg_color_quantizer {
  void (*start_pass)(j_decompress_ptr cinfo, long is_pre_scan);
  void (*color_quantize)(j_decompress_ptr cinfo, uchar **input_buf, uchar **output_buf, long num_rows);
  void (*finish_pass)(j_decompress_ptr cinfo);
};

struct jpeg_progress_mgr {
  void (*progress_monitor)(j_common_ptr cinfo);
  long pass_counter;
  long pass_limit;
  long completed_passes;
  long total_passes;
};

struct jpeg_entropy_decoder {
  void (*start_pass)(j_decompress_ptr cinfo);
  long (*decode_mcu)(j_decompress_ptr cinfo, void *MCU_data);
};

#define DSTATE_INHEADER 201
#define DSTATE_READY 202
#define DSTATE_SCANNING 203
#define DSTATE_RAW_OK 204
#define DSTATE_STOPPING 205
#define JPEG_SUSPENDED 2
#define JPEG_REACHED_SOS 0
#define JPEG_REACHED_EOI 1

#define JERR_BAD_BUFFER_MODE 0x04
#define JERR_BAD_DCTSIZE 0x06
#define JERR_BUFFER_SIZE 0x10
#define JERR_EMPTY_IMAGE 0x11
#define JWRN_TOO_MUCH_DATA 0x6D
#define JERR_BAD_STATE 0x0E
#define JERR_NO_IMAGE 0x2B
#define JERR_SOF_NO_SOS 0x33
#define JERR_NOTIMPL 0x27
#define JERR_NOT_COMPILED 0x28
#define JERR_NO_QUANT_TABLE 0x2C
#define JERR_EOI_EXPECTED 0x1D
#define JERR_TOO_LITTLE_DATA 0x3B

struct jpeg_marker_reader {
  void (*reset_marker_reader)(j_decompress_ptr cinfo);
  long (*read_markers)(j_decompress_ptr cinfo);
  long (*read_restart_marker)(j_decompress_ptr cinfo);
  jpeg_marker_parser_method process_COM;
  jpeg_marker_parser_method process_APPn[16];
  long saw_SOI;
  long saw_SOF;
  long next_restart_num;
  ulong discarded_bytes;
};

struct jpeg_decompress_struct {
  jpeg_common_fields;
  struct jpeg_source_mgr *src;
  ulong image_width;
  ulong image_height;
  long num_components;
  long jpeg_color_space;
  long out_color_space;
  ulong scale_num;
  ulong scale_denom;
  double output_gamma;
  long raw_data_out;
  long quantize_colors;
  long two_pass_quantize;
  long dither_mode;
  long desired_number_of_colors;
  long dct_method;
  long do_fancy_upsampling;
  ulong output_width;
  ulong output_height;
  long out_color_components;
  long output_components;
  long rec_outbuf_height;
  long actual_number_of_colors;
  uchar **colormap;
  ulong output_scanline;
  JQUANT_TBL *quant_tbl_ptrs[NUM_QUANT_TBLS];
  JHUFF_TBL *dc_huff_tbl_ptrs[NUM_HUFF_TBLS];
  JHUFF_TBL *ac_huff_tbl_ptrs[NUM_HUFF_TBLS];
  long data_precision;
  jpeg_component_info *comp_info;
  uchar arith_dc_L[16];
  uchar arith_dc_U[16];
  uchar arith_ac_K[16];
  long arith_code;
  ulong restart_interval;
  long saw_JFIF_marker;
  uchar density_unit;
  ushort X_density;
  ushort Y_density;
  long saw_Adobe_marker;
  uchar Adobe_transform;
  long CCIR601_sampling;
  long max_h_samp_factor;
  long max_v_samp_factor;
  long min_DCT_scaled_size;
  ulong total_iMCU_rows;
  uchar *sample_range_limit;
  long comps_in_scan;
  jpeg_component_info *cur_comp_info[4];
  ulong MCUs_per_row;
  ulong MCU_rows_in_scan;
  long blocks_in_MCU;
  long MCU_membership[10];
  long unread_marker;
  struct jpeg_decomp_master *master;
  struct jpeg_d_main_controller *main;
  struct jpeg_d_coef_controller *coef;
  struct jpeg_d_post_controller *post;
  struct jpeg_marker_reader *marker;
  struct jpeg_entropy_decoder *entropy;
  void *idct;
  struct jpeg_upsampler *upsample;
  struct jpeg_color_deconverter *cconvert;
  struct jpeg_color_quantizer *cquantize;
};

#define TRACEMS(cinfo, lvl, code) \
  ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)))
#define TRACEMS1(cinfo, lvl, code, p1) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)))
#define TRACEMS2(cinfo, lvl, code, p1, p2) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
   (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)))

#define INPUT_VARS(cinfo) \
  struct jpeg_source_mgr *datasrc = (cinfo)->src; \
  uchar *next_input_byte = datasrc->next_input_byte; \
  ulong bytes_in_buffer = datasrc->bytes_in_buffer
#define INPUT_SYNC(cinfo) \
  (datasrc->next_input_byte = next_input_byte, datasrc->bytes_in_buffer = bytes_in_buffer)
#define INPUT_RELOAD(cinfo) \
  (next_input_byte = datasrc->next_input_byte, bytes_in_buffer = datasrc->bytes_in_buffer)
#define MAKE_BYTE_AVAIL(cinfo, action) \
  if (bytes_in_buffer == 0) { \
    if (!(*datasrc->fill_input_buffer)(cinfo)) { \
      action; \
    } \
    INPUT_RELOAD(cinfo); \
  } \
  bytes_in_buffer--
#define INPUT_BYTE(cinfo, V, action) \
  do { \
    MAKE_BYTE_AVAIL(cinfo, action); \
    V = *next_input_byte++; \
  } while (0)
#define INPUT_2BYTES(cinfo, V, action) \
  do { \
    MAKE_BYTE_AVAIL(cinfo, action); \
    V = ((ulong)*next_input_byte++) << 8; \
    MAKE_BYTE_AVAIL(cinfo, action); \
    V += *next_input_byte++; \
  } while (0)

#define ERREXIT(cinfo, code) \
  ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)((j_common_ptr)(cinfo)))
#define WARNMS1(cinfo, code, p1) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), -1))
#define WARNMS(cinfo, code) \
  ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), -1))
#define TRACEMS3(cinfo, lvl, code, p1, p2, p3) \
  do { \
    long *_mp = (cinfo)->err->msg_parm.i; \
    _mp[0] = (p1); \
    _mp[1] = (p2); \
    _mp[2] = (p3); \
    (cinfo)->err->msg_code = (code); \
    (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)); \
  } while (0)
#define WARNMS2(cinfo, code, p1, p2) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
   (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), -1))
#define ERREXIT2(cinfo, code, p1, p2) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
   (*(cinfo)->err->error_exit)((j_common_ptr)(cinfo)))
#define ERREXIT3(cinfo, code, p1, p2, p3) \
  do { \
    long *_mp = (cinfo)->err->msg_parm.i; \
    _mp[0] = (p1); \
    _mp[1] = (p2); \
    _mp[2] = (p3); \
    (cinfo)->err->msg_code = (code); \
    (*(cinfo)->err->error_exit)((j_common_ptr)(cinfo)); \
  } while (0)
#define ERREXIT4(cinfo, code, p1, p2, p3, p4) \
  do { \
    long *_mp = (cinfo)->err->msg_parm.i; \
    _mp[0] = (p1); \
    _mp[1] = (p2); \
    _mp[2] = (p3); \
    _mp[3] = (p4); \
    (cinfo)->err->msg_code = (code); \
    (*(cinfo)->err->error_exit)((j_common_ptr)(cinfo)); \
  } while (0)
#define TRACEMS4(cinfo, lvl, code, p1, p2, p3, p4) \
  do { \
    long *_mp = (cinfo)->err->msg_parm.i; \
    _mp[0] = (p1); \
    _mp[1] = (p2); \
    _mp[2] = (p3); \
    _mp[3] = (p4); \
    (cinfo)->err->msg_code = (code); \
    (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)); \
  } while (0)
#define TRACEMS8(cinfo, lvl, code, p1, p2, p3, p4, p5, p6, p7, p8) \
  do { \
    long *_mp = (cinfo)->err->msg_parm.i; \
    _mp[0] = (p1); \
    _mp[1] = (p2); \
    _mp[2] = (p3); \
    _mp[3] = (p4); \
    _mp[4] = (p5); \
    _mp[5] = (p6); \
    _mp[6] = (p7); \
    _mp[7] = (p8); \
    (cinfo)->err->msg_code = (code); \
    (*(cinfo)->err->emit_message)((j_common_ptr)(cinfo), (lvl)); \
  } while (0)
#define ERREXIT1(cinfo, code, p1) \
  ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->error_exit)((j_common_ptr)(cinfo)))

#endif
