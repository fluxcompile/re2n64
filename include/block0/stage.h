#ifndef BLOCK0_STAGE_H
#define BLOCK0_STAGE_H

typedef struct {
  ushort Page_max;
  ushort Back_h;
} FILE_DATA;

typedef struct {
  uchar U;
  uchar V;
  uchar W;
  uchar H;
  short C_pos_x;
  short C_pos_y;
  short B_pos_x;
  short B_pos_y;
  uchar Map_flg;
  uchar Change_flag;
  uchar Pl0_flg;
  uchar Pl1_flg;
} MAP_DATA;

typedef struct {
  MAP_DATA *pMap_data;
  uchar Room_num;
  uchar Map;
  ushort File_no;
} MAP_STAGE_INFO;

#endif
