#ifndef BLOCK0_ST_WORK_H
#define BLOCK0_ST_WORK_H

/* the status screen's layout of pWork_buf->Scr: offsets of its regions */
#define ST_WORK(off) (pWork_buf->Scr + (off))

#define ST_ITEM_IMG_SIZE 1200

#define ST_ITEM_IMG      0x0000  /* the item pictures Item_img_load reads, ST_ITEM_IMG_SIZE bytes each */
#define ST_ITEMBOX_FT4   0x0000  /* the item box: 6 ST_FT4 */
#define ST_ITEMBOX_TILE  0x00F0  /* 2 ST_TILE */
#define ST_ITEMBOX_LINE  0x0110  /* 6 LINE_F2 */
#define ST_ITEMBOX_SPRT  0x0170  /* SPRTs */
#define ST_ECG_SPRT      0x0000  /* the ECG: SPRTs */
#define ST_ECG_LINE      0x0028  /* LINE_F2s */
#define ST_FACE_SPRT     0x0228  /* the face: SPRTs */
#define ST_FACE_SPRT2    0x032C
#define ST_NUM_SPRT      0x0364  /* the numbers' SPRTs */
#define ST_FRAME_SPRT    0x03F4  /* the frame's SPRTs */
#define ST_WALL_SPRT     0x0548  /* the wall's SPRTs */
#define ST_LIST          0x0804  /* the item and file lists */
#define ST_ITP_SPRT      0x4000  /* the item picture's SPRTs */
#define ST_FILE_SPRT     0x4100  /* the files' SPRTs */
#define ST_ITP_SPRT2     0x4300
#define ST_MAP_SPRT      0x5000  /* the map's SPRTs */
#define ST_TEX           0x9000  /* textures (items, map, doors), to ST_TEX_END */
#define ST_TEX_END       0x18618

#endif
