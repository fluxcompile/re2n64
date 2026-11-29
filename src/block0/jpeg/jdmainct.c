#include "common/common.h"
#include "common/jpeglib.h"

/* jdmainct.c: the IJG JPEG library's (release 5) main buffer controller */

#define MAX_COMPONENTS 10
#define CTX_PREPARE_FOR_IMCU 0
#define JBUF_PASS_THRU 0x0
#define CTX_PROCESS_IMCU 1
#define CTX_POSTPONED_ROW 2

typedef struct {
  void (*start_pass)(j_decompress_ptr cinfo, long pass_mode);
  void (*process_data)();
  ulong num_chunks;
  uchar **buffer[MAX_COMPONENTS];
  long buffer_full;
  ulong rowgroup_ctr;
  uchar ***xbuffer[2];
  long whichptr;
  long context_state;
  ulong rowgroups_avail;
  ulong iMCU_row_ctr;
} my_main_controller;

typedef my_main_controller *my_main_ptr;

void start_pass_main(j_decompress_ptr cinfo, long pass_mode);
void process_data_simple_main();
void process_data_context_main();

void make_funny_pointers(j_decompress_ptr cinfo) {
  my_main_ptr main = (my_main_ptr)cinfo->main;
  long ci;
  long i;
  long rgroup;
  long M = cinfo->min_DCT_scaled_size;
  jpeg_component_info *compptr;
  uchar **buf;
  uchar **xbuf0;
  uchar **xbuf1;

  main->xbuffer[0] = (uchar ***)(*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE,
                                                           cinfo->num_components * 2 * sizeof(uchar **));
  main->xbuffer[1] = main->xbuffer[0] + cinfo->num_components;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;

    xbuf0 = (uchar **)(*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE,
                                                 2 * (rgroup * (M + 4)) * sizeof(uchar *));
    xbuf0 += rgroup;
    main->xbuffer[0][ci] = xbuf0;
    xbuf1 = xbuf0 + (rgroup * (M + 4));
    main->xbuffer[1][ci] = xbuf1;

    buf = main->buffer[ci];
    for (i = 0; i < rgroup * (M + 2); i++) {
      xbuf0[i] = xbuf1[i] = buf[i];
    }

    for (i = 0; i < rgroup * 2; i++) {
      xbuf1[rgroup * (M - 2) + i] = buf[rgroup * M + i];
      xbuf1[rgroup * M + i] = buf[rgroup * (M - 2) + i];
    }

    for (i = 0; i < rgroup; i++) {
      xbuf0[i - rgroup] = xbuf0[0];
    }
  }
}

void set_wraparound_pointers(j_decompress_ptr cinfo) {
  my_main_ptr main = (my_main_ptr)cinfo->main;
  long ci;
  long i;
  long rgroup;
  long M = cinfo->min_DCT_scaled_size;
  jpeg_component_info *compptr;
  uchar **xbuf0;
  uchar **xbuf1;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
    xbuf0 = main->xbuffer[0][ci];
    xbuf1 = main->xbuffer[1][ci];
    for (i = 0; i < rgroup; i++) {
      xbuf0[i - rgroup] = xbuf0[rgroup * (M + 1) + i];
      xbuf1[i - rgroup] = xbuf1[rgroup * (M + 1) + i];
      xbuf0[rgroup * (M + 2) + i] = xbuf0[i];
      xbuf1[rgroup * (M + 2) + i] = xbuf1[i];
    }
  }
}

void set_bottom_pointers(j_decompress_ptr cinfo) {
  my_main_ptr main = (my_main_ptr)cinfo->main;
  long ci;
  long i;
  long rgroup;
  long iMCUheight;
  long rows_left;
  jpeg_component_info *compptr;
  uchar **xbuf;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    iMCUheight = compptr->v_samp_factor * compptr->DCT_scaled_size;
    rgroup = iMCUheight / cinfo->min_DCT_scaled_size;

    rows_left = (long)(compptr->downsampled_height % (ulong)iMCUheight);
    if (rows_left == 0) {
      rows_left = iMCUheight;
    }

    if (ci == 0) {
      main->rowgroups_avail = (ulong)((rows_left - 1) / rgroup + 1);
    }

    xbuf = main->xbuffer[main->whichptr][ci];
    for (i = 0; i < rgroup * 2; i++) {
      xbuf[rows_left + i] = xbuf[rows_left - 1];
    }
  }
}

void start_pass_main(j_decompress_ptr cinfo, long pass_mode) {
  my_main_ptr main = (my_main_ptr)cinfo->main;

  main->num_chunks = cinfo->output_height;

  switch (pass_mode) {
    case JBUF_PASS_THRU:

      if (cinfo->raw_data_out) {
        return;
      }
      if (cinfo->upsample->need_context_rows) {
        main->process_data = process_data_context_main;
        make_funny_pointers(cinfo);
        main->whichptr = 0;
        main->context_state = CTX_PREPARE_FOR_IMCU;
        main->iMCU_row_ctr = 0;
      } else {
        main->process_data = process_data_simple_main;
      }
      main->buffer_full = 0;
      main->rowgroup_ctr = 0;
      break;
    default:
      ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
      break;
  }
}

void process_data_simple_main(j_decompress_ptr cinfo, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail) {
  my_main_ptr main = (my_main_ptr)cinfo->main;
  ulong rowgroups_avail;

  if (!main->buffer_full) {
    if (!(*cinfo->coef->decompress_data)(cinfo, main->buffer)) {
      return;
    }
    main->buffer_full = 1;
  }

  rowgroups_avail = (ulong)cinfo->min_DCT_scaled_size;

  (*cinfo->post->post_process_data)(cinfo, main->buffer, &main->rowgroup_ctr, rowgroups_avail, output_buf, out_row_ctr,
                                    out_rows_avail);

  if (main->rowgroup_ctr >= rowgroups_avail) {
    main->buffer_full = 0;
    main->rowgroup_ctr = 0;
  }
}

void process_data_context_main(j_decompress_ptr cinfo, uchar **output_buf, ulong *out_row_ctr, ulong out_rows_avail) {
  my_main_ptr main = (my_main_ptr)cinfo->main;

  if (!main->buffer_full) {
    if (!(*cinfo->coef->decompress_data)(cinfo, main->xbuffer[main->whichptr])) {
      return;
    }
    main->buffer_full = 1;
    main->iMCU_row_ctr++;
  }

  switch (main->context_state) {
    case CTX_POSTPONED_ROW:

      (*cinfo->post->post_process_data)(cinfo, main->xbuffer[main->whichptr], &main->rowgroup_ctr,
                                        main->rowgroups_avail,
                                        output_buf, out_row_ctr, out_rows_avail);
      if (main->rowgroup_ctr < main->rowgroups_avail) {
        return;
      }
      main->context_state = CTX_PREPARE_FOR_IMCU;
      if (*out_row_ctr >= out_rows_avail) {
        return;
      }

    case CTX_PREPARE_FOR_IMCU:

      main->rowgroup_ctr = 0;
      main->rowgroups_avail = (ulong)(cinfo->min_DCT_scaled_size - 1);

      if (main->iMCU_row_ctr == cinfo->total_iMCU_rows) {
        set_bottom_pointers(cinfo);
      }
      main->context_state = CTX_PROCESS_IMCU;

    case CTX_PROCESS_IMCU:

      (*cinfo->post->post_process_data)(cinfo, main->xbuffer[main->whichptr], &main->rowgroup_ctr,
                                        main->rowgroups_avail,
                                        output_buf, out_row_ctr, out_rows_avail);
      if (main->rowgroup_ctr < main->rowgroups_avail) {
        return;
      }

      if (main->iMCU_row_ctr == 1) {
        set_wraparound_pointers(cinfo);
      }

      main->whichptr ^= 1;
      main->buffer_full = 0;

      main->rowgroup_ctr = (ulong)(cinfo->min_DCT_scaled_size + 1);
      main->rowgroups_avail = (ulong)(cinfo->min_DCT_scaled_size + 2);
      main->context_state = CTX_POSTPONED_ROW;
  }
}

void jinit_d_main_controller(j_decompress_ptr cinfo, long need_full_buffer) {
  my_main_ptr main;
  long ci;
  long rgroup;
  long ngroups;
  jpeg_component_info *compptr;

  main = (*cinfo->mem->alloc_small)((j_common_ptr)cinfo, JPOOL_IMAGE, sizeof(my_main_controller));
  cinfo->main = main;
  main->start_pass = start_pass_main;
  if (need_full_buffer) {
    ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
  }
  if (cinfo->raw_data_out) {
    return;
  }
  if (cinfo->upsample->need_context_rows) {
    if (cinfo->min_DCT_scaled_size < 2) {
      ERREXIT(cinfo, JERR_NOTIMPL);
    }
    ngroups = cinfo->min_DCT_scaled_size + 2;
  } else {
    ngroups = cinfo->min_DCT_scaled_size;
  }
  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
    rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
    main->buffer[ci] = ((uchar **(*)(j_common_ptr, long, ulong, ulong))cinfo->mem->alloc_sarray)(
        (j_common_ptr)cinfo, JPOOL_IMAGE, compptr->width_in_blocks * compptr->DCT_scaled_size, rgroup * ngroups);
  }
}
