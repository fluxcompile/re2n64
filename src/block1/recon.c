/* recon.c, motion compensation routines */

#include "common/common.h"
#include "block1/mpeg2dec.h"

#define CHROMA420 1
#define CHROMA444 3

#define MACROBLOCK_MOTION_BACKWARD 4
#define MACROBLOCK_MOTION_FORWARD 8

#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8 2
#define MC_DMV 3

void form_prediction(unsigned char *src[], int sfield, unsigned char *dst[], int dfield, int lx,
                     int lx2, int w, int h, int x, int y, int dx, int dy, int average_flag);
void Dual_Prime_Arithmetic(int DMV[][2], int *dmvector, int mvx, int mvy);

void pred_copy_16(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_copy_8(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_copy_16_avg(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_copy_8_avg(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_h_16(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_h_8(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_h_16_avg(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_h_8_avg(unsigned char *s, unsigned char *d, int lx2, int h);
void pred_v_16(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_v_8(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_v_16_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_v_8_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_hv_16(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_hv_8(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_hv_16_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void pred_hv_8_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h);
void form_component_prediction(unsigned char *src, unsigned char *dst, int lx, int lx2, int w,
                               int h, int x, int y, int dx, int dy, int average_flag);

void form_predictions(int bx, int by, int macroblock_type, int motion_type, int PMV[2][2][2],
                      int motion_vertical_field_select[2][2], int dmvector[2], int stwtype) {
  int currentfield;
  unsigned char **predframe;
  int DMV[2][2];
  int stwtop, stwbot;

  stwtop = stwtype%3; /* 0:temporal, 1:(spat+temp)/2, 2:spatial */
  stwbot = stwtype/3;

  if ((macroblock_type & MACROBLOCK_MOTION_FORWARD) 
   || (picture_coding_type==P_TYPE))
  {
    if (picture_structure==FRAME_PICTURE)
    {
      if ((motion_type==MC_FRAME) 
        || !(macroblock_type & MACROBLOCK_MOTION_FORWARD))
      {
        /* frame-based prediction (broken into top and bottom halves
             for spatial scalability prediction purposes) */
        if (stwtop<2)
          form_prediction(forward_reference_frame,0,current_frame,0,
            Coded_Picture_Width,Coded_Picture_Width<<1,16,8,bx,by,
            PMV[0][0][0],PMV[0][0][1],stwtop);

        if (stwbot<2)
          form_prediction(forward_reference_frame,1,current_frame,1,
            Coded_Picture_Width,Coded_Picture_Width<<1,16,8,bx,by,
            PMV[0][0][0],PMV[0][0][1],stwbot);
      }
      else if (motion_type==MC_FIELD) /* field-based prediction */
      {
        /* top field prediction */
        if (stwtop<2)
          form_prediction(forward_reference_frame,motion_vertical_field_select[0][0],
            current_frame,0,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
            bx,by>>1,PMV[0][0][0],PMV[0][0][1]>>1,stwtop);

        /* bottom field prediction */
        if (stwbot<2)
          form_prediction(forward_reference_frame,motion_vertical_field_select[1][0],
            current_frame,1,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
            bx,by>>1,PMV[1][0][0],PMV[1][0][1]>>1,stwbot);
      }
      else if (motion_type==MC_DMV) /* dual prime prediction */
      {
        /* calculate derived motion vectors */
        Dual_Prime_Arithmetic(DMV,dmvector,PMV[0][0][0],PMV[0][0][1]>>1);

        if (stwtop<2)
        {
          /* predict top field from top field */
          form_prediction(forward_reference_frame,0,current_frame,0,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by>>1,
            PMV[0][0][0],PMV[0][0][1]>>1,0);

          /* predict and add to top field from bottom field */
          form_prediction(forward_reference_frame,1,current_frame,0,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by>>1,
            DMV[0][0],DMV[0][1],1);
        }

        if (stwbot<2)
        {
          /* predict bottom field from bottom field */
          form_prediction(forward_reference_frame,1,current_frame,1,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by>>1,
            PMV[0][0][0],PMV[0][0][1]>>1,0);

          /* predict and add to bottom field from top field */
          form_prediction(forward_reference_frame,0,current_frame,1,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by>>1,
            DMV[1][0],DMV[1][1],1);
        }
      }
    }
    else /* TOP_FIELD or BOTTOM_FIELD */
    {
      /* field picture */
      currentfield = (picture_structure==BOTTOM_FIELD);

      /* determine which frame to use for prediction */
      if ((picture_coding_type==P_TYPE) && Second_Field
         && (currentfield!=motion_vertical_field_select[0][0]))
        predframe = backward_reference_frame; /* same frame */
      else
        predframe = forward_reference_frame; /* previous frame */

      if ((motion_type==MC_FIELD)
        || !(macroblock_type & MACROBLOCK_MOTION_FORWARD))
      {
        /* field-based prediction */
        if (stwtop<2)
          form_prediction(predframe,motion_vertical_field_select[0][0],current_frame,0,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,16,bx,by,
            PMV[0][0][0],PMV[0][0][1],stwtop);
      }
      else if (motion_type==MC_16X8)
      {
        if (stwtop<2)
        {
          form_prediction(predframe,motion_vertical_field_select[0][0],current_frame,0,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by,
            PMV[0][0][0],PMV[0][0][1],stwtop);

          /* determine which frame to use for lower half prediction */
          if ((picture_coding_type==P_TYPE) && Second_Field
             && (currentfield!=motion_vertical_field_select[1][0]))
            predframe = backward_reference_frame; /* same frame */
          else
            predframe = forward_reference_frame; /* previous frame */

          form_prediction(predframe,motion_vertical_field_select[1][0],current_frame,0,
            Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,bx,by+8,
            PMV[1][0][0],PMV[1][0][1],stwtop);
        }
      }
      else if (motion_type==MC_DMV) /* dual prime prediction */
      {
        if (Second_Field)
          predframe = backward_reference_frame; /* same frame */
        else
          predframe = forward_reference_frame; /* previous frame */

        /* calculate derived motion vectors */
        Dual_Prime_Arithmetic(DMV,dmvector,PMV[0][0][0],PMV[0][0][1]);

        /* predict from field of same parity */
        form_prediction(forward_reference_frame,currentfield,current_frame,0,
          Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,16,bx,by,
          PMV[0][0][0],PMV[0][0][1],0);

        /* predict from field of opposite parity */
        form_prediction(predframe,!currentfield,current_frame,0,
          Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,16,bx,by,
          DMV[0][0],DMV[0][1],1);
      }
    }
    stwtop = stwbot = 1;
  }

  if (macroblock_type & MACROBLOCK_MOTION_BACKWARD)
  {
    if (picture_structure==FRAME_PICTURE)
    {
      if (motion_type==MC_FRAME)
      {
        /* frame-based prediction */
        if (stwtop<2)
          form_prediction(backward_reference_frame,0,current_frame,0,
            Coded_Picture_Width,Coded_Picture_Width<<1,16,8,bx,by,
            PMV[0][1][0],PMV[0][1][1],stwtop);

        if (stwbot<2)
          form_prediction(backward_reference_frame,1,current_frame,1,
            Coded_Picture_Width,Coded_Picture_Width<<1,16,8,bx,by,
            PMV[0][1][0],PMV[0][1][1],stwbot);
      }
      else /* field-based prediction */
      {
        /* top field prediction */
        if (stwtop<2)
          form_prediction(backward_reference_frame,motion_vertical_field_select[0][1],
            current_frame,0,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
            bx,by>>1,PMV[0][1][0],PMV[0][1][1]>>1,stwtop);

        /* bottom field prediction */
        if (stwbot<2)
          form_prediction(backward_reference_frame,motion_vertical_field_select[1][1],
            current_frame,1,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
            bx,by>>1,PMV[1][1][0],PMV[1][1][1]>>1,stwbot);
      }
    }
    else /* TOP_FIELD or BOTTOM_FIELD */
    {
      /* field picture */
      if (motion_type==MC_FIELD)
      {
        /* field-based prediction */
        form_prediction(backward_reference_frame,motion_vertical_field_select[0][1],
          current_frame,0,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,16,
          bx,by,PMV[0][1][0],PMV[0][1][1],stwtop);
      }
      else if (motion_type==MC_16X8)
      {
        form_prediction(backward_reference_frame,motion_vertical_field_select[0][1],
          current_frame,0,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
          bx,by,PMV[0][1][0],PMV[0][1][1],stwtop);

        form_prediction(backward_reference_frame,motion_vertical_field_select[1][1],
          current_frame,0,Coded_Picture_Width<<1,Coded_Picture_Width<<1,16,8,
          bx,by+8,PMV[1][1][0],PMV[1][1][1],stwtop);
      }
    }
  }
}

/* src: prediction source buffer, sfield: source field number (0 or 1), dst: destination
   buffer, dfield: destination field number (0 or 1), lx and lx2: line strides, w and h:
   block/sub-block width and height, x and y: pixel co-ordinates of the top-left sample in the
   current MB, dx and dy: horizontal and vertical prediction address, average_flag: add the
   prediction error to the prediction? */
void form_prediction(unsigned char *src[], int sfield, unsigned char *dst[], int dfield, int lx,
                     int lx2, int w, int h, int x, int y, int dx, int dy, int average_flag) {
  /* Y */
  form_component_prediction(src[0] + (sfield ? lx2 >> 1 : 0), dst[0] + (dfield ? lx2 >> 1 : 0),
                            lx, lx2, w, h, x, y, dx, dy, average_flag);

  if (chroma_format != CHROMA444) {
    lx >>= 1;
    lx2 >>= 1;
    w >>= 1;
    x >>= 1;
    dx /= 2;
  }

  if (chroma_format == CHROMA420) {
    h >>= 1;
    y >>= 1;
    dy /= 2;
  }

  /* Cb */
  form_component_prediction(src[1] + (sfield ? lx2 >> 1 : 0), dst[1] + (dfield ? lx2 >> 1 : 0),
                            lx, lx2, w, h, x, y, dx, dy, average_flag);

  /* Cr */
  form_component_prediction(src[2] + (sfield ? lx2 >> 1 : 0), dst[2] + (dfield ? lx2 >> 1 : 0),
                            lx, lx2, w, h, x, y, dx, dy, average_flag);
}

/* lx: raster line increment; average_flag signals bi-directional or Dual-Prime averaging
   (7.6.7.1 and 7.6.7.4) */
void form_component_prediction(unsigned char *src, unsigned char *dst, int lx, int lx2, int w,
                               int h, int x, int y, int dx, int dy, int average_flag) {
  int xint;         /* horizontal integer sample vector: analogous to int_vec[0] */
  int yint;         /* vertical integer sample vectors: analogous to int_vec[1] */
  int xh;           /* horizontal half sample flag: analogous to half_flag[0]  */
  int yh;           /* vertical half sample flag: analogous to half_flag[1]  */
  unsigned char *s; /* source pointer: analogous to pel_ref[][]   */
  unsigned char *d; /* destination pointer:  analogous to pel_pred[][]  */

  /* half pel scaling for integer vectors */
  xint = dx >> 1;
  yint = dy >> 1;

  /* derive half pel flags */
  xh = dx & 1;
  yh = dy & 1;

  /* compute the linear address of pel_ref[][] and pel_pred[][] based on cartesian/raster
     cordinates provided */
  s = src + lx * (y + yint) + x + xint;
  d = dst + lx * y + x;

  if (!xh) {
    if (!yh) {
      if (average_flag) {
        if (w != 8) {
          pred_copy_16_avg(s, d, lx2, h);
        } else {
          pred_copy_8_avg(s, d, lx2, h);
        }
      } else {
        if (w != 8) {
          pred_copy_16(s, d, lx2, h);
        } else {
          pred_copy_8(s, d, lx2, h);
        }
      }
    } else {
      if (average_flag) {
        if (w != 8) {
          pred_v_16_avg(s, d, lx, lx2, h);
        } else {
          pred_v_8_avg(s, d, lx, lx2, h);
        }
      } else {
        if (w != 8) {
          pred_v_16(s, d, lx, lx2, h);
        } else {
          pred_v_8(s, d, lx, lx2, h);
        }
      }
    }
  } else {
    if (!yh) {
      if (average_flag) {
        if (w != 8) {
          pred_h_16_avg(s, d, lx2, h);
        } else {
          pred_h_8_avg(s, d, lx2, h);
        }
      } else {
        if (w != 8) {
          pred_h_16(s, d, lx2, h);
        } else {
          pred_h_8(s, d, lx2, h);
        }
      }
    } else {
      if (average_flag) {
        if (w != 8) {
          pred_hv_16_avg(s, d, lx, lx2, h);
        } else {
          pred_hv_8_avg(s, d, lx, lx2, h);
        }
      } else {
        if (w != 8) {
          pred_hv_16(s, d, lx, lx2, h);
        } else {
          pred_hv_8(s, d, lx, lx2, h);
        }
      }
    }
  }
}

/* whole-pel x, 16 wide */
void pred_copy_16(unsigned char *s, unsigned char *d, int lx2, int h) {
  int j;

  for (j = 0; j < h; j++) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];

    s += lx2;
    d += lx2;
  }
}

/* whole-pel x, 8 wide */
void pred_copy_8(unsigned char *s, unsigned char *d, int lx2, int h) {
  int j;

  for (j = 0; j < h; j++) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];

    s += lx2;
    d += lx2;
  }
}

/* whole-pel x, 16 wide, averaged with d */
void pred_copy_16_avg(unsigned char *s, unsigned char *d, int lx2, int h) {
  int j;

  for (j = 0; j < h; j++) {
    d[0] = (unsigned int)(d[0] + s[0] + 1) >> 1;
    d[1] = (unsigned int)(d[1] + s[1] + 1) >> 1;
    d[2] = (unsigned int)(d[2] + s[2] + 1) >> 1;
    d[3] = (unsigned int)(d[3] + s[3] + 1) >> 1;
    d[4] = (unsigned int)(d[4] + s[4] + 1) >> 1;
    d[5] = (unsigned int)(d[5] + s[5] + 1) >> 1;
    d[6] = (unsigned int)(d[6] + s[6] + 1) >> 1;
    d[7] = (unsigned int)(d[7] + s[7] + 1) >> 1;
    d[8] = (unsigned int)(d[8] + s[8] + 1) >> 1;
    d[9] = (unsigned int)(d[9] + s[9] + 1) >> 1;
    d[10] = (unsigned int)(d[10] + s[10] + 1) >> 1;
    d[11] = (unsigned int)(d[11] + s[11] + 1) >> 1;
    d[12] = (unsigned int)(d[12] + s[12] + 1) >> 1;
    d[13] = (unsigned int)(d[13] + s[13] + 1) >> 1;
    d[14] = (unsigned int)(d[14] + s[14] + 1) >> 1;
    d[15] = (unsigned int)(d[15] + s[15] + 1) >> 1;

    s += lx2;
    d += lx2;
  }
}

/* whole-pel x, 8 wide, averaged with d */
void pred_copy_8_avg(unsigned char *s, unsigned char *d, int lx2, int h) {
  int j;

  for (j = 0; j < h; j++) {
    d[0] = (unsigned int)(d[0] + s[0] + 1) >> 1;
    d[1] = (unsigned int)(d[1] + s[1] + 1) >> 1;
    d[2] = (unsigned int)(d[2] + s[2] + 1) >> 1;
    d[3] = (unsigned int)(d[3] + s[3] + 1) >> 1;
    d[4] = (unsigned int)(d[4] + s[4] + 1) >> 1;
    d[5] = (unsigned int)(d[5] + s[5] + 1) >> 1;
    d[6] = (unsigned int)(d[6] + s[6] + 1) >> 1;
    d[7] = (unsigned int)(d[7] + s[7] + 1) >> 1;

    s += lx2;
    d += lx2;
  }
}

/* half-pel x, 16 wide */
void pred_h_16(unsigned char *s, unsigned char *d, int lx2, int h) {
  unsigned int a, b;
  int j;
  unsigned char *p = s;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    q[0] = (a + (b = p[1]) + 1) >> 1;
    q[1] = (b + (a = p[2]) + 1) >> 1;
    q[2] = (a + (b = p[3]) + 1) >> 1;
    q[3] = (b + (a = p[4]) + 1) >> 1;
    q[4] = (a + (b = p[5]) + 1) >> 1;
    q[5] = (b + (a = p[6]) + 1) >> 1;
    q[6] = (a + (b = p[7]) + 1) >> 1;
    q[7] = (b + (a = p[8]) + 1) >> 1;
    q[8] = (a + (b = p[9]) + 1) >> 1;
    q[9] = (b + (a = p[10]) + 1) >> 1;
    q[10] = (a + (b = p[11]) + 1) >> 1;
    q[11] = (b + (a = p[12]) + 1) >> 1;
    q[12] = (a + (b = p[13]) + 1) >> 1;
    q[13] = (b + (a = p[14]) + 1) >> 1;
    q[14] = (a + (b = p[15]) + 1) >> 1;
    q[15] = (b + p[16] + 1) >> 1;

    p += lx2;
    q += lx2;
  }
}

/* half-pel x, 8 wide */
void pred_h_8(unsigned char *s, unsigned char *d, int lx2, int h) {
  unsigned int a, b;
  int j;
  unsigned char *p = s;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    q[0] = (a + (b = p[1]) + 1) >> 1;
    q[1] = (b + (a = p[2]) + 1) >> 1;
    q[2] = (a + (b = p[3]) + 1) >> 1;
    q[3] = (b + (a = p[4]) + 1) >> 1;
    q[4] = (a + (b = p[5]) + 1) >> 1;
    q[5] = (b + (a = p[6]) + 1) >> 1;
    q[6] = (a + (b = p[7]) + 1) >> 1;
    q[7] = (b + p[8] + 1) >> 1;

    p += lx2;
    q += lx2;
  }
}

/* half-pel x, 16 wide, averaged with d */
void pred_h_16_avg(unsigned char *s, unsigned char *d, int lx2, int h) {
  unsigned int a, b;
  int j;
  unsigned char *p = s;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    q[0] = (q[0] + ((a + (b = p[1]) + 1) >> 1) + 1) >> 1;
    q[1] = (q[1] + ((b + (a = p[2]) + 1) >> 1) + 1) >> 1;
    q[2] = (q[2] + ((a + (b = p[3]) + 1) >> 1) + 1) >> 1;
    q[3] = (q[3] + ((b + (a = p[4]) + 1) >> 1) + 1) >> 1;
    q[4] = (q[4] + ((a + (b = p[5]) + 1) >> 1) + 1) >> 1;
    q[5] = (q[5] + ((b + (a = p[6]) + 1) >> 1) + 1) >> 1;
    q[6] = (q[6] + ((a + (b = p[7]) + 1) >> 1) + 1) >> 1;
    q[7] = (q[7] + ((b + (a = p[8]) + 1) >> 1) + 1) >> 1;
    q[8] = (q[8] + ((a + (b = p[9]) + 1) >> 1) + 1) >> 1;
    q[9] = (q[9] + ((b + (a = p[10]) + 1) >> 1) + 1) >> 1;
    q[10] = (q[10] + ((a + (b = p[11]) + 1) >> 1) + 1) >> 1;
    q[11] = (q[11] + ((b + (a = p[12]) + 1) >> 1) + 1) >> 1;
    q[12] = (q[12] + ((a + (b = p[13]) + 1) >> 1) + 1) >> 1;
    q[13] = (q[13] + ((b + (a = p[14]) + 1) >> 1) + 1) >> 1;
    q[14] = (q[14] + ((a + (b = p[15]) + 1) >> 1) + 1) >> 1;
    q[15] = (q[15] + ((b + p[16] + 1) >> 1) + 1) >> 1;

    p += lx2;
    q += lx2;
  }
}

/* half-pel x, 8 wide, averaged with d */
void pred_h_8_avg(unsigned char *s, unsigned char *d, int lx2, int h) {
  unsigned int a, b;
  int j;
  unsigned char *p = s;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    q[0] = (q[0] + ((a + (b = p[1]) + 1) >> 1) + 1) >> 1;
    q[1] = (q[1] + ((b + (a = p[2]) + 1) >> 1) + 1) >> 1;
    q[2] = (q[2] + ((a + (b = p[3]) + 1) >> 1) + 1) >> 1;
    q[3] = (q[3] + ((b + (a = p[4]) + 1) >> 1) + 1) >> 1;
    q[4] = (q[4] + ((a + (b = p[5]) + 1) >> 1) + 1) >> 1;
    q[5] = (q[5] + ((b + (a = p[6]) + 1) >> 1) + 1) >> 1;
    q[6] = (q[6] + ((a + (b = p[7]) + 1) >> 1) + 1) >> 1;
    q[7] = (q[7] + ((b + p[8] + 1) >> 1) + 1) >> 1;

    p += lx2;
    q += lx2;
  }
}

/* whole-pel x, half-pel y, 16 wide */
void pred_v_16(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    q[0] = (unsigned int)(p[0] + p2[0] + 1) >> 1;
    q[1] = (unsigned int)(p[1] + p2[1] + 1) >> 1;
    q[2] = (unsigned int)(p[2] + p2[2] + 1) >> 1;
    q[3] = (unsigned int)(p[3] + p2[3] + 1) >> 1;
    q[4] = (unsigned int)(p[4] + p2[4] + 1) >> 1;
    q[5] = (unsigned int)(p[5] + p2[5] + 1) >> 1;
    q[6] = (unsigned int)(p[6] + p2[6] + 1) >> 1;
    q[7] = (unsigned int)(p[7] + p2[7] + 1) >> 1;
    q[8] = (unsigned int)(p[8] + p2[8] + 1) >> 1;
    q[9] = (unsigned int)(p[9] + p2[9] + 1) >> 1;
    q[10] = (unsigned int)(p[10] + p2[10] + 1) >> 1;
    q[11] = (unsigned int)(p[11] + p2[11] + 1) >> 1;
    q[12] = (unsigned int)(p[12] + p2[12] + 1) >> 1;
    q[13] = (unsigned int)(p[13] + p2[13] + 1) >> 1;
    q[14] = (unsigned int)(p[14] + p2[14] + 1) >> 1;
    q[15] = (unsigned int)(p[15] + p2[15] + 1) >> 1;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* whole-pel x, half-pel y, 8 wide */
void pred_v_8(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    q[0] = (unsigned int)(p[0] + p2[0] + 1) >> 1;
    q[1] = (unsigned int)(p[1] + p2[1] + 1) >> 1;
    q[2] = (unsigned int)(p[2] + p2[2] + 1) >> 1;
    q[3] = (unsigned int)(p[3] + p2[3] + 1) >> 1;
    q[4] = (unsigned int)(p[4] + p2[4] + 1) >> 1;
    q[5] = (unsigned int)(p[5] + p2[5] + 1) >> 1;
    q[6] = (unsigned int)(p[6] + p2[6] + 1) >> 1;
    q[7] = (unsigned int)(p[7] + p2[7] + 1) >> 1;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* whole-pel x, half-pel y, 16 wide, averaged with d */
void pred_v_16_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    q[0] = (q[0] + ((unsigned int)(p[0] + p2[0] + 1) >> 1) + 1) >> 1;
    q[1] = (q[1] + ((unsigned int)(p[1] + p2[1] + 1) >> 1) + 1) >> 1;
    q[2] = (q[2] + ((unsigned int)(p[2] + p2[2] + 1) >> 1) + 1) >> 1;
    q[3] = (q[3] + ((unsigned int)(p[3] + p2[3] + 1) >> 1) + 1) >> 1;
    q[4] = (q[4] + ((unsigned int)(p[4] + p2[4] + 1) >> 1) + 1) >> 1;
    q[5] = (q[5] + ((unsigned int)(p[5] + p2[5] + 1) >> 1) + 1) >> 1;
    q[6] = (q[6] + ((unsigned int)(p[6] + p2[6] + 1) >> 1) + 1) >> 1;
    q[7] = (q[7] + ((unsigned int)(p[7] + p2[7] + 1) >> 1) + 1) >> 1;
    q[8] = (q[8] + ((unsigned int)(p[8] + p2[8] + 1) >> 1) + 1) >> 1;
    q[9] = (q[9] + ((unsigned int)(p[9] + p2[9] + 1) >> 1) + 1) >> 1;
    q[10] = (q[10] + ((unsigned int)(p[10] + p2[10] + 1) >> 1) + 1) >> 1;
    q[11] = (q[11] + ((unsigned int)(p[11] + p2[11] + 1) >> 1) + 1) >> 1;
    q[12] = (q[12] + ((unsigned int)(p[12] + p2[12] + 1) >> 1) + 1) >> 1;
    q[13] = (q[13] + ((unsigned int)(p[13] + p2[13] + 1) >> 1) + 1) >> 1;
    q[14] = (q[14] + ((unsigned int)(p[14] + p2[14] + 1) >> 1) + 1) >> 1;
    q[15] = (q[15] + ((unsigned int)(p[15] + p2[15] + 1) >> 1) + 1) >> 1;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* whole-pel x, half-pel y, 8 wide, averaged with d */
void pred_v_8_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    q[0] = (q[0] + ((unsigned int)(p[0] + p2[0] + 1) >> 1) + 1) >> 1;
    q[1] = (q[1] + ((unsigned int)(p[1] + p2[1] + 1) >> 1) + 1) >> 1;
    q[2] = (q[2] + ((unsigned int)(p[2] + p2[2] + 1) >> 1) + 1) >> 1;
    q[3] = (q[3] + ((unsigned int)(p[3] + p2[3] + 1) >> 1) + 1) >> 1;
    q[4] = (q[4] + ((unsigned int)(p[4] + p2[4] + 1) >> 1) + 1) >> 1;
    q[5] = (q[5] + ((unsigned int)(p[5] + p2[5] + 1) >> 1) + 1) >> 1;
    q[6] = (q[6] + ((unsigned int)(p[6] + p2[6] + 1) >> 1) + 1) >> 1;
    q[7] = (q[7] + ((unsigned int)(p[7] + p2[7] + 1) >> 1) + 1) >> 1;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* half-pel x and y, 16 wide */
void pred_hv_16(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  unsigned int a, b, c, e;
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    c = p2[0];
    q[0] = (a + (b = p[1]) + c + (e = p2[1]) + 2) >> 2;
    q[1] = (b + (a = p[2]) + e + (c = p2[2]) + 2) >> 2;
    q[2] = (a + (b = p[3]) + c + (e = p2[3]) + 2) >> 2;
    q[3] = (b + (a = p[4]) + e + (c = p2[4]) + 2) >> 2;
    q[4] = (a + (b = p[5]) + c + (e = p2[5]) + 2) >> 2;
    q[5] = (b + (a = p[6]) + e + (c = p2[6]) + 2) >> 2;
    q[6] = (a + (b = p[7]) + c + (e = p2[7]) + 2) >> 2;
    q[7] = (b + (a = p[8]) + e + (c = p2[8]) + 2) >> 2;
    q[8] = (a + (b = p[9]) + c + (e = p2[9]) + 2) >> 2;
    q[9] = (b + (a = p[10]) + e + (c = p2[10]) + 2) >> 2;
    q[10] = (a + (b = p[11]) + c + (e = p2[11]) + 2) >> 2;
    q[11] = (b + (a = p[12]) + e + (c = p2[12]) + 2) >> 2;
    q[12] = (a + (b = p[13]) + c + (e = p2[13]) + 2) >> 2;
    q[13] = (b + (a = p[14]) + e + (c = p2[14]) + 2) >> 2;
    q[14] = (a + (b = p[15]) + c + (e = p2[15]) + 2) >> 2;
    q[15] = (b + p[16] + e + p2[16] + 2) >> 2;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* half-pel x and y, 8 wide */
void pred_hv_8(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  unsigned int a, b, c, e;
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    a = p[0];
    c = p2[0];
    q[0] = (a + (b = p[1]) + c + (e = p2[1]) + 2) >> 2;
    q[1] = (b + (a = p[2]) + e + (c = p2[2]) + 2) >> 2;
    q[2] = (a + (b = p[3]) + c + (e = p2[3]) + 2) >> 2;
    q[3] = (b + (a = p[4]) + e + (c = p2[4]) + 2) >> 2;
    q[4] = (a + (b = p[5]) + c + (e = p2[5]) + 2) >> 2;
    q[5] = (b + (a = p[6]) + e + (c = p2[6]) + 2) >> 2;
    q[6] = (a + (b = p[7]) + c + (e = p2[7]) + 2) >> 2;
    q[7] = (b + p[8] + e + p2[8] + 2) >> 2;

    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* half-pel x and y, 16 wide, averaged with d */
void pred_hv_16_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  unsigned int a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, t, m, n, c, e;
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    c = p2[0];
    m = p[0];
    t = (n = p[1]) + (e = p2[1]) + 2;
    q[0] = (q[0] + ((m + c + t) >> 2) + 1) >> 1;
    a2 = (m = p[2]) + (c = p2[2]);
    q[1] = (q[1] + ((a2 + t) >> 2) + 1) >> 1;
    t = a2 + 2;
    a3 = (n = p[3]) + (e = p2[3]);
    q[2] = (q[2] + ((a3 + t) >> 2) + 1) >> 1;
    t = a3 + 2;
    a4 = (m = p[4]) + (c = p2[4]);
    q[3] = (q[3] + ((a4 + t) >> 2) + 1) >> 1;
    t = a4 + 2;
    a5 = (n = p[5]) + (e = p2[5]);
    q[4] = (q[4] + ((a5 + t) >> 2) + 1) >> 1;
    t = a5 + 2;
    a6 = (m = p[6]) + (c = p2[6]);
    q[5] = (q[5] + ((a6 + t) >> 2) + 1) >> 1;
    t = a6 + 2;
    a7 = (n = p[7]) + (e = p2[7]);
    q[6] = (q[6] + ((a7 + t) >> 2) + 1) >> 1;
    t = a7 + 2;
    a8 = (m = p[8]) + (c = p2[8]);
    q[7] = (q[7] + ((a8 + t) >> 2) + 1) >> 1;
    t = a8 + 2;
    a9 = (n = p[9]) + (e = p2[9]);
    q[8] = (q[8] + ((a9 + t) >> 2) + 1) >> 1;
    t = a9 + 2;
    a10 = (m = p[10]) + (c = p2[10]);
    q[9] = (q[9] + ((a10 + t) >> 2) + 1) >> 1;
    t = a10 + 2;
    a11 = (n = p[11]) + (e = p2[11]);
    q[10] = (q[10] + ((a11 + t) >> 2) + 1) >> 1;
    t = a11 + 2;
    a12 = (m = p[12]) + (c = p2[12]);
    q[11] = (q[11] + ((a12 + t) >> 2) + 1) >> 1;
    t = a12 + 2;
    a13 = (n = p[13]) + (e = p2[13]);
    q[12] = (q[12] + ((a13 + t) >> 2) + 1) >> 1;
    t = a13 + 2;
    a14 = (m = p[14]) + (c = p2[14]);
    q[13] = (q[13] + ((a14 + t) >> 2) + 1) >> 1;
    t = a14 + 2;
    a15 = (n = p[15]) + (e = p2[15]);
    q[14] = (q[14] + ((a15 + t) >> 2) + 1) >> 1;
    t = a15 + 2;
    q[15] = (q[15] + ((t + p[16] + p2[16]) >> 2) + 1) >> 1;
    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}

/* half-pel x and y, 8 wide, averaged with d */
void pred_hv_8_avg(unsigned char *s, unsigned char *d, int lx, int lx2, int h) {
  unsigned int a2, a3, a4, a5, a6, a7, t, m, n, c, e;
  int j;
  unsigned char *p = s;
  unsigned char *p2 = s + lx;
  unsigned char *q = d;

  for (j = 0; j < h; j++) {
    c = p2[0];
    m = p[0];
    t = (n = p[1]) + (e = p2[1]) + 2;
    q[0] = (q[0] + ((m + c + t) >> 2) + 1) >> 1;
    a2 = (m = p[2]) + (c = p2[2]);
    q[1] = (q[1] + ((a2 + t) >> 2) + 1) >> 1;
    t = a2 + 2;
    a3 = (n = p[3]) + (e = p2[3]);
    q[2] = (q[2] + ((a3 + t) >> 2) + 1) >> 1;
    t = a3 + 2;
    a4 = (m = p[4]) + (c = p2[4]);
    q[3] = (q[3] + ((a4 + t) >> 2) + 1) >> 1;
    t = a4 + 2;
    a5 = (n = p[5]) + (e = p2[5]);
    q[4] = (q[4] + ((a5 + t) >> 2) + 1) >> 1;
    t = a5 + 2;
    a6 = (m = p[6]) + (c = p2[6]);
    q[5] = (q[5] + ((a6 + t) >> 2) + 1) >> 1;
    t = a6 + 2;
    a7 = (n = p[7]) + (e = p2[7]);
    q[6] = (q[6] + ((a7 + t) >> 2) + 1) >> 1;
    t = a7 + 2;
    q[7] = (q[7] + ((p[8] + p2[8] + t) >> 2) + 1) >> 1;
    p += lx2;
    p2 += lx2;
    q += lx2;
  }
}
