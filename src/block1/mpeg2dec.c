/* mpeg2dec.c, main(), initialization, option processing */

#include "common/common.h"
#include "block1/mpeg2dec.h"

extern volatile long Rsp_disp_state; /* 3 when it has shown everything */
extern volatile long Rsp_state;
extern volatile long Dl_ready;
extern volatile long Movie_wait_cnt;
extern volatile long Fb_draw;
extern char Retrace_mq[];
extern volatile long Fb_side_cleared[2];

unsigned char scan[2][64] = {
  { /* Zig-Zag scan pattern  */
    0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,
    12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,
    35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,
    58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63
  },
  { /* Alternate scan pattern */
    0,8,16,24,1,9,2,10,17,25,32,40,48,56,57,49,
    41,33,26,18,3,11,4,12,19,27,34,42,50,58,35,43,
    51,59,20,28,5,13,6,14,21,29,36,44,52,60,37,45,
    53,61,22,30,7,15,23,31,38,46,54,62,39,47,55,63
  }
};

unsigned char default_intra_quantizer_matrix[64] = {
  8, 16, 19, 22, 26, 27, 29, 34,
  16, 16, 22, 24, 27, 29, 34, 37,
  19, 22, 26, 27, 29, 34, 34, 38,
  22, 22, 26, 27, 29, 34, 37, 40,
  22, 26, 27, 29, 32, 35, 40, 48,
  26, 27, 29, 32, 35, 40, 48, 58,
  26, 27, 29, 34, 38, 46, 56, 69,
  27, 29, 35, 38, 46, 56, 69, 83
};

unsigned char Non_Linear_quantizer_scale[32] = {
   0, 1, 2, 3, 4, 5, 6, 7,
   8,10,12,14,16,18,20,22,
  24,28,32,36,40,44,48,52,
  56,64,72,80,88,96,104,112
};

int Inverse_Table_6_9[8][4] = {
  {117504, 138453, 13954, 34903}, /* no sequence_display_extension */
  {117504, 138453, 13954, 34903}, /* ITU-R Rec. 709 (1990) */
  {104597, 132201, 25675, 53279}, /* unspecified */
  {104597, 132201, 25675, 53279}, /* reserved */
  {104448, 132798, 24759, 53109}, /* FCC */
  {104597, 132201, 25675, 53279}, /* ITU-R Rec. 624-4 System B, G */
  {104597, 132201, 25675, 53279}, /* SMPTE 170M */
  {117579, 136230, 16907, 35559}  /* SMPTE 240M (1987) */
};

int Table_6_20[3] = {6, 8, 12};

uchar D_8018560C[0x104] = {0};
unsigned char *backward_reference_frame[3] = {0};
unsigned char *forward_reference_frame[3] = {0};
unsigned char *auxframe[3] = {0};
unsigned char *current_frame[3] = {0};
unsigned char *Clip = 0;
int horizontal_size = 0;
int vertical_size = 0;
int mb_width = 0;
int mb_height = 0;
int Coded_Picture_Width = 0;
int Coded_Picture_Height = 0;
int chroma_format = 0;
int Chroma_Width = 0;
int Chroma_Height = 0;
int block_count = 0;
int picture_coding_type = 0;
int forward_f_code = 0;
int backward_f_code = 0;
int full_pel_forward_vector = 0;
int full_pel_backward_vector = 0;
int Fault_Flag = 0;
int D_80185784 = 0;
int progressive_sequence = 0;
int f_code_0_0 = 0;
int f_code_0_1 = 0;
int f_code_1_0 = 0;
int f_code_1_1 = 0;
int intra_dc_precision = 0;
int picture_structure = 0;
int top_field_first = 0;
int frame_pred_frame_dct = 0;
int concealment_motion_vectors = 0;
int intra_vlc_format = 0;
int repeat_first_field = 0;
int progressive_frame = 0;
int Second_Field = 0;
int spatial_temporal_weight_code_table_index = 0;
int lower_layer_prediction_horizontal_size = 0;
int lower_layer_prediction_vertical_size = 0;
int horizontal_subsampling_factor_m = 0;
int horizontal_subsampling_factor_n = 0;
int vertical_subsampling_factor_m = 0;
int vertical_subsampling_factor_n = 0;
int lower_layer_temporal_reference = 0;
int lower_layer_horizontal_offset = 0;
int lower_layer_vertical_offset = 0;
int lower_layer_progressive_frame = 0;
int lower_layer_deinterlaced_field_select = 0;
unsigned char *llframe0[3] = {0};
unsigned char *llframe1[3] = {0};
short *lltmp = 0;
int D_8018580C = 0;
int Two_Streams = 0;
int D_80185814 = 0;
int matrix_coefficients = 0;
int System_Stream_Flag = 0;
int No_Write_Flag = 0;
struct layer_data base = {0};
struct layer_data enhan = {0};
struct layer_data *ld = 0;
int Bitstream_Framenum = 0;

void Decode_Picture(int bitstream_framenum);
void Frame_side_clear(ulong *p);
void Movie_cue_set(void);
void Movie_vi_mode_set(void);
ulong Movie_pad_count(void);
void osRecvMesg(void *Mq, void *Msg, long Flag);
void osViSwapBuffer(void *Buf);
int biniosim_close(int fd);

#define CHROMA420 1
#define CHROMA444 3
void *Movie_alloc(ulong Size);
void Initialize_Fast_IDCT(void);

/* The first statement's empty do/while keeps the register saves in a basic block of their own, so the
   scheduler leaves the argument after them. */
/* Initialize_Decoder's clip table and Initialize_Sequence, without their error checks, then the IDCT tables */
void Initialize_Sequence(void) {
  int i;
  int cc;
  int size;

  do {
    Clip = (unsigned char *)Movie_alloc(1024) + 384;
  } while (0);
  for (i = -384; i < 640; i++) {
    Clip[i] = (i < 0) ? 0 : ((i > 255) ? 255 : i);
  }

  /* force MPEG-1 parameters for proper decoder behavior */
  if (!base.MPEG2_Flag) {
    progressive_sequence = 1;
    progressive_frame = 1;
    picture_structure = FRAME_PICTURE;
    frame_pred_frame_dct = 1;
    chroma_format = CHROMA420;
    matrix_coefficients = 5;
  }

  /* round to nearest multiple of coded macroblocks */
  mb_width = (horizontal_size + 15) / 16;
  mb_height = (base.MPEG2_Flag && !progressive_sequence) ? 2 * ((vertical_size + 31) / 32) : (vertical_size + 15) / 16;

  Coded_Picture_Width = 16 * mb_width;
  Coded_Picture_Height = 16 * mb_height;

  Chroma_Width = (chroma_format == CHROMA444) ? Coded_Picture_Width : Coded_Picture_Width >> 1;
  Chroma_Height = (chroma_format != CHROMA420) ? Coded_Picture_Height : Coded_Picture_Height >> 1;

  block_count = Table_6_20[chroma_format - 1];

  for (cc = 0; cc < 3; cc++) {
    if (cc == 0) {
      size = Coded_Picture_Width * Coded_Picture_Height;
    } else {
      size = Chroma_Width * Chroma_Height;
    }

    backward_reference_frame[cc] = (unsigned char *)Movie_alloc(size);
    forward_reference_frame[cc] = (unsigned char *)Movie_alloc(size);
    auxframe[cc] = (unsigned char *)Movie_alloc(size);

    if (base.scalable_mode == SC_SPAT) {
      /* this assumes lower layer is 4:2:0 */
      llframe0[cc] = (unsigned char *)Movie_alloc(
          (lower_layer_prediction_horizontal_size * lower_layer_prediction_vertical_size) / (cc ? 4 : 1));
      llframe1[cc] = (unsigned char *)Movie_alloc(
          (lower_layer_prediction_horizontal_size * lower_layer_prediction_vertical_size) / (cc ? 4 : 1));
    }
  }

  /* SCALABILITY: Spatial */
  if (base.scalable_mode == SC_SPAT) {
    lltmp = (short *)Movie_alloc(lower_layer_prediction_horizontal_size *
                                        ((lower_layer_prediction_vertical_size * vertical_subsampling_factor_n) /
                                         vertical_subsampling_factor_m) *
                                        sizeof(short));
  }

  Initialize_Fast_IDCT();
}

void Error(void) {
}

void Print_Bits(void) {
}

/* decode the picture whose header has been read, then read the next header */
int Decode_frame(void) {
  Decode_Picture(Bitstream_Framenum);
  Bitstream_Framenum++;
  return Headers();
}

/* blank the frame on either side of the picture */
void Frame_side_clear(ulong *p) {
  ulong y, x, Side;
  MOVIE_SCREEN *Tbl;

  Side = (Movie_tbl[Movie_playing].Stride - Movie_tbl[Movie_playing].Width) >> 1;
  y = 0;
  Tbl = Movie_tbl;
  while (1) {
    if (y >= Tbl[Movie_playing].Height) {
      break;
    }
    for (x = 0; x < Side; x++) {
      p[x] = 0;
      p[x + Side + Tbl[Movie_playing].Width] = 0;
    }
    y++;
    p += Tbl[Movie_playing].Stride;
  }
}

/* decodes and shows one part of the movie */
void Movie_part_play(long Mode, long Wait, uchar Skip) {
  long Stop;

  Initialize_Buffer();
  if (!Headers()) {
    goto end;
  }
  Initialize_Sequence();
  Bitstream_Framenum = 0;
  Decode_frame();
  if (Mode == 1) {
    Decode_frame();
    Dl_ready = 1;
    Fb_draw = Fb_shown ^ 1;
    Rsp_dl_start(display_frame, Fb_addr[Fb_shown ^ 1]);
    osRecvMesg(Retrace_mq, 0, 1);
    if (!Fb_side_cleared[Fb_draw]) {
      Frame_side_clear((ulong *)Fb_addr[Fb_draw]);
      Fb_side_cleared[Fb_draw] = 1;
    }
    Movie_vi_mode_set();
    osViSwapBuffer((void *)Fb_addr[Fb_shown ^ 1]);
  }
  while (Decode_frame()) {
    Movie_cue_set();
    Dl_ready = 1;
    if (!Rsp_disp_state) {
      Rsp_state = 4;
    }
    Stop = 0;
    if (!(Movie_tbl[Movie_playing].Attr & 0x8000)) {
      Stop = Movie_pad_count() != 0;
    }
    if (Stop) {
      Movie_stop = 1;
      while (Rsp_disp_state != 3) {
      }
      goto end;
    }
    osRecvMesg(Retrace_mq, 0, 1);
    if (!Fb_side_cleared[Fb_draw]) {
      Frame_side_clear((ulong *)Fb_addr[Fb_draw]);
      Fb_side_cleared[Fb_draw] = 1;
    }
    if (Skip != 0xFF) {
      Skip -= 2;
      if (!Skip) {
        goto done;
      }
    }
  }
  Dl_ready = 1;
  Write_Frame(backward_reference_frame);
  osRecvMesg(Retrace_mq, 0, 1);
  if (Mode == 4 && !Wait) {
    while (Rsp_disp_state != 3) {
    }
  }
done:
  if (Wait) {
    Movie_wait_cnt = Wait * 2;
    while (Rsp_disp_state != 3) {
    }
    while (Rsp_disp_state == 3) {
      Movie_cue_set();
    }
  }
end:
  biniosim_close(base.Infile);
}
