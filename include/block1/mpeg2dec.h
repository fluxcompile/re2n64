#ifndef BLOCK1_MPEG2DEC_H
#define BLOCK1_MPEG2DEC_H
#include "block0/movie_tbl.h"

/* Block 1, the movie player: the MPEG Software Simulation Group's mpeg2decode v1.2, adapted for N64. */

#define I_TYPE 1
#define P_TYPE 2
#define B_TYPE 3
#define D_TYPE 4

#define SC_NONE 0
#define SC_DP 1
#define SC_SPAT 2
#define SC_SNR 3
#define SC_TEMP 4

#define SEQUENCE_END_CODE 0x1B7

struct layer_data {
  unsigned char *Rdbfr;
  int Infile;
  unsigned char *Rdptr;
  unsigned int Bfr;
  int Incnt;
  int Bitcnt;
  unsigned char *Rdmax;
  int intra_quantizer_matrix[64];
  int non_intra_quantizer_matrix[64];
  int chroma_intra_quantizer_matrix[64];
  int chroma_non_intra_quantizer_matrix[64];
  int MPEG2_Flag;
  int scalable_mode;
  int q_scale_type;
  int alternate_scan;
  int pict_scal;
  int priority_breakpoint;
  int quantizer_scale;
  short block[12][64];
};

typedef struct {
  char val, len;
} VLCtab;

typedef struct {
  unsigned char run, level, len;
} DCTtab;

extern struct layer_data base, enhan, *ld;
extern int System_Stream_Flag;
extern int Two_Streams;
extern int Fault_Flag;
extern int picture_coding_type;
extern int horizontal_size, vertical_size;
extern int chroma_format;
extern int forward_f_code, backward_f_code;
extern int full_pel_forward_vector, full_pel_backward_vector;
extern int progressive_sequence;
extern int picture_structure;
extern int repeat_first_field;
extern int top_field_first;
extern int f_code_0_0, f_code_0_1, f_code_1_0, f_code_1_1;
extern int intra_dc_precision;
extern int frame_pred_frame_dct;
extern int concealment_motion_vectors;
extern int intra_vlc_format;
extern int progressive_frame;
extern unsigned char scan[2][64];
extern unsigned char default_intra_quantizer_matrix[64];
extern int matrix_coefficients;
extern unsigned char *backward_reference_frame[3];
extern unsigned char *forward_reference_frame[3];
extern unsigned char *auxframe[3];
extern unsigned char *current_frame[3];
extern unsigned char *display_frame[3];
extern int Second_Field;
extern int Coded_Picture_Width, Chroma_Width;
extern int lower_layer_prediction_horizontal_size, lower_layer_prediction_vertical_size;
extern int horizontal_subsampling_factor_m, horizontal_subsampling_factor_n;
extern int vertical_subsampling_factor_m, vertical_subsampling_factor_n;
extern int spatial_temporal_weight_code_table_index;
extern int lower_layer_temporal_reference;
extern int lower_layer_horizontal_offset, lower_layer_vertical_offset;
extern int lower_layer_progressive_frame, lower_layer_deinterlaced_field_select;
extern unsigned char Non_Linear_quantizer_scale[32];

#define TOP_FIELD 1
#define BOTTOM_FIELD 2
#define FRAME_PICTURE 3

#define ZIG_ZAG 0

#define EXTENSION_START_CODE 0x1B5
#define USER_DATA_START_CODE 0x1B2

#define SEQUENCE_EXTENSION_ID 1
#define SEQUENCE_DISPLAY_EXTENSION_ID 2
#define QUANT_MATRIX_EXTENSION_ID 3
#define COPYRIGHT_EXTENSION_ID 4
#define SEQUENCE_SCALABLE_EXTENSION_ID 5
#define PICTURE_DISPLAY_EXTENSION_ID 7
#define PICTURE_CODING_EXTENSION_ID 8
#define PICTURE_SPATIAL_SCALABLE_EXTENSION_ID 9
#define PICTURE_TEMPORAL_SCALABLE_EXTENSION_ID 10

#define PICTURE_START_CODE 0x100
#define SEQUENCE_HEADER_CODE 0x1B3
#define GROUP_START_CODE 0x1B8

/* getbits.c */
void Initialize_Buffer(void);
void Fill_Buffer(void);
int Get_Byte(void);
int Get_Word(void);
int Get_Long(void);
void Next_Packet(void);
unsigned int Show_Bits(int N);
unsigned int Get_Bits1(void);
void Flush_Buffer(int N);
void Flush_Buffer32(void);
unsigned int Get_Bits(int N);
unsigned int Get_Bits32(void);

/* n64glue.c */
void Write_Frame(unsigned char *src[]);

/* getpic.c */
void Output_Last_Frame_of_Sequence(int Framenum);

/* gethdr.c */
int Headers(void);
int Get_Hdr(void);
void next_start_code(void);
void sequence_header(void);
void group_of_pictures_header(void);
void picture_header(void);
int slice_header(void);
void extension_and_user_data(void);
void sequence_extension(void);
void sequence_display_extension(void);
void quant_matrix_extension(void);
void sequence_scalable_extension(void);
void picture_display_extension(void);
void picture_coding_extension(void);
void picture_spatial_scalable_extension(void);
void picture_temporal_scalable_extension(void);
void extra_bit_information(void);

/* getvlc.c */
int Get_macroblock_type(void);
int Get_I_macroblock_type(void);
int Get_P_macroblock_type(void);
int Get_B_macroblock_type(void);
int Get_D_macroblock_type(void);
int Get_I_Spatial_macroblock_type(void);
int Get_P_Spatial_macroblock_type(void);
int Get_B_Spatial_macroblock_type(void);
int Get_SNR_macroblock_type(void);
int Get_motion_code(void);
int Get_dmvector(void);
int Get_coded_block_pattern(void);
int Get_macroblock_address_increment(void);
int Get_Luma_DC_dct_diff(void);
int Get_Chroma_DC_dct_diff(void);

/* the movie player: block 0's table of movies (0x112 bytes each) and the one playing */

extern MOVIE_SCREEN Movie_tbl[];
extern volatile ulong Movie_playing;

#endif
