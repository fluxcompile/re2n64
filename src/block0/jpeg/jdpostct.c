#include "common/common.h"
#include "common/jpeglib.h"

/* jdpostct.c: the IJG JPEG library's (release 5) postprocessing controller */

typedef struct {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
  void (*post_process_data)();
  void *whole_image;
  uchar **buffer;
  ulong strip_height;
  ulong starting_row;
  ulong next_row;
} my_post_controller;

void post_process_1pass(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail);

void start_pass_dpost(j_decompress_ptr cinfo, long pass_mode) {
  my_post_controller *post = (my_post_controller *)cinfo->post;

  switch (pass_mode) {
    case 0:
      if (cinfo->quantize_colors) {
        post->post_process_data = post_process_1pass;
      } else {
        post->post_process_data = cinfo->upsample->upsample;
      }
      break;
    default:
      ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
      break;
  }
  post->starting_row = post->next_row = 0;
}

void post_process_1pass(j_decompress_ptr cinfo, uchar ***input_buf, ulong *in_row_group_ctr,
                        ulong in_row_groups_avail, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail) {
  my_post_controller *post = (my_post_controller *)cinfo->post;
  ulong num_rows;
  ulong max_rows;

  max_rows = out_rows_avail - *out_row_ctr;
  if (max_rows > post->strip_height) {
    max_rows = post->strip_height;
  }
  num_rows = 0;
  (*cinfo->upsample->upsample)(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, post->buffer, &num_rows,
                               max_rows);
  (*cinfo->cquantize->color_quantize)(cinfo, post->buffer, output_buf + *out_row_ctr, num_rows);
  *out_row_ctr += num_rows;
}

void jinit_d_post_controller(j_decompress_ptr cinfo, long need_full_buffer) {
  my_post_controller *post;

  post = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_post_controller));
  cinfo->post = post;
  post->start_pass = start_pass_dpost;
  post->whole_image = NULL;
  if (cinfo->quantize_colors) {
    post->strip_height = cinfo->max_v_samp_factor;
    if (need_full_buffer) {
      ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
    } else {
      post->buffer = ((uchar **(*)(j_common_ptr, long, ulong, ulong))cinfo->mem->alloc_sarray)(
          (j_common_ptr)cinfo, JPOOL_IMAGE, cinfo->output_width * cinfo->out_color_components, post->strip_height);
    }
  }
}

void start_pass_upsample(void) {
}

void sep_upsample(void) {
}

void fullsize_upsample(void) {
}

void noop_upsample(void *a, void *b, void *c, ulong *p) {
  *p = 0;
}

void int_upsample(void) {
}

void h2v1_upsample(void) {
}

void h2v2_upsample(void) {
}

void h2v1_fancy_upsample(void) {
}

void h2v2_fancy_upsample(void) {
}

/* compiled out: only the merged upsampler is used */
void jinit_upsampler(void) {
}
