#ifndef COMMON_GLOBALS_H
#define COMMON_GLOBALS_H

extern CD Cd;

extern RECT Rect;

extern JH_HEAD Aida_jh0_head[1];

extern JH_HEAD Aida_jh1_head[1];

extern JH_HEAD Aida_jh2_head[1];

extern JH_HEAD Aida_jh4_head[1];

extern JH_HEAD Aida_jh5_head[1];

extern JH_HEAD Kg_jh0_head[1];

extern ESP_WORK *pESP;

extern ESP_WORK Esp[96];

extern void (*Esp_tblj[96])();

extern GAME Game;

extern int Stop_bak;

extern VECTOR V;

extern long mode;

extern GLOBAL G;

extern GEOM Geom;

extern MATRIX GsWSMATRIX;

extern MAIN Main;

extern MATRIX GsIDMATRIX;

extern short Bomb_tbl[2][30];

extern MOJIDISP Moji;

extern short Time;

extern long Hit_flg;

extern CC_WORK Cc_work;

extern short Ground;

extern SVECTOR Add_dir;

extern unsigned short Key_type[16];

extern COM_WORK *pCom_work;

extern char Wait;

extern unsigned long Mend;

extern unsigned char *pM1;

extern unsigned char *pM2;

extern unsigned char M1;

extern unsigned char M2;

extern void (*pl_mv05_w0_tbl[7])();

extern void (*pl_mv05_w1_tbl[6])();

extern void (*pl_mv05_w2_tbl[6])();

extern void (*pl_mv05_w3_tbl[6])();

extern void (*pl_mv05_w4_tbl[6])();

extern void (*pl_mv05_w5_tbl[6])();

extern long Ground_in_flg;

extern SCA_DATA Tmp_Scd;

extern long Old_x;

extern long Old_z;

extern SCE_AOT *pCAot;

extern unsigned long Old_Fatari;

extern unsigned long Old_Uatari;

extern SCE_AOT *pAot;

extern SCENARIO Sce;

extern unsigned long *Flg_addr[36];

extern unsigned char Volume_Se;

extern unsigned char Volume_Bgm;

extern ENEMY_WORK *pSpl_near_em[3];

extern unsigned short Em_l[3];

extern void (*Aida_mv_br_type00[14])();

extern void (*Aida_mv_type00[14])();

extern void (*Aida_mv_br_type01[14])();

extern void (*Aida_mv_br_type02[14])();

extern void (*Aida_mv_br_type03[14])();

extern void (*Aida_mv_br_type04[14])();

extern void (*Aida_mv_br_type05[14])();

extern void (*Aida_mv_br_type06[14])();

extern void (*Aida_mv_br_type07[14])();

extern void (*Aida_mv_br_type08[14])();

extern void (*Aida_mv_br_type09[14])();

extern void (*Aida_mv_br_type0a[14])();

extern void (*Aida_mv05_w1_tbl[6])();

extern void (*Sherry_mv_br_type00[14])();

extern void (*Sherry_mv_br_type01[14])();

extern void (*Sherry_mv_br_type02[14])();

extern void (*Sherry_mv_br_type03[14])();

extern void (*Sherry_mv_br_type04[14])();

extern void (*Sherry_mv_br_type05[14])();

extern void (*Sherry_mv_br_type06[14])();

extern void (*Sherry_mv_br_type07[14])();

extern void (*Sherry_mv_br_type08[14])();

extern void (*Sherry_mv_br_type09[14])();

extern void (*Sherry_mv_br_type0a[14])();

extern void (*Spl_sce[33])();

extern STATUS St;

extern short Cursol0_pos_tbl[9][2];
extern short Cursol1_pos_tbl[9][2];

extern unsigned char timer;

extern unsigned char add[12];

extern ITEM_DATA Item_data_tbl[101];

extern unsigned char num[4];

extern SVECTOR Svec;

extern SVECTOR Dir;

extern short Speed;

extern uchar Cd_vol;

extern uchar *pRoom_buf;

extern WORK_BUF *pWork_buf;

extern long Rumble_reset_flg;

extern long Bg_buf0_no;

extern long Bg_buf1_no;

extern uchar Dbg_cnt[];

extern long Sub_thread_hold;

extern uchar File2_flg;

extern uchar synthVoiceNum;

extern long synthMixFrq;

extern volatile uchar Fb_shown;

extern volatile long Movie_stop;

extern uchar Rumble_power[2];

extern long View_tbl[][10];

extern volatile uchar Voice_check_busy;

extern uchar sndActive;

extern ulong Cfb_draw;

extern long Me_tex_no;

extern ulong pBg_buf0;

extern ulong Fb_addr[2];

extern ulong Screen_h;

extern ATTACK_WEAPON_EM *pEnemy_damage_tbl[48];

extern volatile long pUnzip_heap;

extern MATRIX LIGHTMATRIX;

extern long Main_bg_cur_no;

extern ulong Pad_menu_flg;

extern long Fb_height;

extern ulong Fb_width;

extern MATRIX GsMWSMATRIX;

extern short Ident_rot[3][3];

extern ushort Item_img_file[108];

extern long Pad_ring;

#endif
