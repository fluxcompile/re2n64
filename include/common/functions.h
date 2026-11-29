#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H

ENEMY_WORK *Set_enemy_work(uchar Id);

VCUT *Ccut_serach(ulong Fc);

char Console_roll_up(void);

long Dir_pos_ck(VECTOR *pV, VECTOR *pP, short Hed_dir, short Hani_dir);

long Goto00_ck(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir);

long Goto01_ck(ENEMY_WORK *pEm, short Dir, short Add_dir);

long L_pos_ckXZ(VECTOR *pV, VECTOR *pP, ulong Ll);

long L_pos_ckXZM(MATRIX *pM, VECTOR *pP, ulong Ll, SVECTOR *pSv);

long Mess_set(ulong Pos_xy, ushort Attr, ulong Mess_no, ulong Stop_data);

long Print14(ulong x, ulong y, ulong c, ulong p, uchar *pPtr, ...);

long Sca_get_curve_high(VECTOR *pPos, long Low_y, long High_y, SCA_DATA *pT_xz);

long Sca_get_dir_super(VECTOR *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, ulong Flg);

long Sca_get_ground(VECTOR *pPos, long R, ulong Att, ulong Flg);

long Sca_get_high(SCA_DATA *pSca_dat);

long Sca_get_low(SCA_DATA *pSca_dat);

long Sca_get_pos(long Dir, SCA_DATA *pSca_dat);

long Sca_get_slope_high(long Pos_x, long Pos_z, long R, SCA_DATA *pT_xz);

long Search_item(ulong type);

long Search_item_id(ulong id);

long Water_ck(long Pos_x, long Pos_z);

short Direction_ck(short Hontai_x, short Hontai_z, short Target_x, short Target_z);

long Rot_3D(long Vx, long Vz);

short Snd_se_dir_ck(long B_x, long B_z, long T_x, long T_z);

uchar Cdir_ck(ENEMY_WORK *pEm, ENEMY_WORK *pT);

long Esp_call(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec);
uchar Esp_kill(uchar id, uchar tp, MATRIX *pmat);

long Esp_call2(ulong bit, ulong dir_y_id2, MATRIX *pmat, SVECTOR *svec);

ulong Swap32(ulong x);

long Esp_call3(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec);

long Esp_call3D(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv);
long Esp_call3D2(ulong bit, ulong dir_y_id2, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv);

uchar Rnd(void);

uchar Rnd_area(void);

uchar Root_ck(ENEMY_WORK *pEm, VECTOR *Dest, uchar Dest_area, uchar Mode);
ushort Guide_check(short target_x, short target_z);

uchar Spl_sce_mv01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

uchar Spl_sce_mv03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

uchar pl_bow_init(ENEMY_WORK *pEm, ulong No);

ulong Add_aspeed(SCE_TASK *pSce);

ulong Add_speed(SCE_TASK *pSce);

ulong Aida_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

ulong Aot_set(SCE_TASK *pSce);

ulong Aot_set_4p(SCE_TASK *pSce);

ulong Approach(VECTOR *pPos, VECTOR *pDest, short Spd);
long SquareRoot0(long a);

ulong Approach_one(long *pX, long Dx, short Spd);

ulong Break_point(SCE_TASK *pSce);

ulong Calc(SCE_TASK *pSce);

ulong Calc2(SCE_TASK *pSce);

ulong Case(SCE_TASK *pSce);

ulong Ck(SCE_TASK *pSce);

ulong Ck_em_id(ENEMY_WORK *pEm, ENEMY_WORK **ppWk, ulong Id, ulong Max);

ulong Copy(SCE_TASK *pSce);

ulong Cprint(ulong Speed, uchar *pMess, ulong *Mend);

ulong Cut_auto(SCE_TASK *pSce);

ulong Cut_be_set(SCE_TASK *pSce);

ulong Cut_old(SCE_TASK *pSce);

ulong Default(SCE_TASK *pSce);

ulong Dir_ck(SCE_TASK *pSce);

ulong Dir_set(SCE_TASK *pSce);

ulong Door_aot_set(SCE_TASK *pSce);

ulong Door_aot_set_4p(SCE_TASK *pSce);

ulong Else_ck(SCE_TASK *pSce);

ulong Endif(SCE_TASK *pSce);

ulong Eswitch(SCE_TASK *pSce);

ulong Evt_chain(SCE_TASK *pSce);

ulong Evt_exec(SCE_TASK *pSce);

ulong Evt_kill(SCE_TASK *pSce);

ulong Evt_next(SCE_TASK *pSce);

ulong Flg_ck(ulong *p, ulong x);

ulong Flr_set(SCE_TASK *pSce);

ulong Get_axis(MATRIX *pM);

ulong Get_axis2(MATRIX *pM);

ulong Get_moji_code(uchar Moji);

ulong Gosub(SCE_TASK *pSce);

ulong Goto(SCE_TASK *pSce);

ulong Hit_ck_point4(VECTOR *p, VCUT *cp);

ulong Ifel_ck(SCE_TASK *pSce);

ulong J_seq2(ulong Kan_t_ptr, ulong Seq_t_ptr, ulong *pSeq_ptr, ulong Late_flg);

ulong Jh_set(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh, ulong Mem_top);

ulong Joint_move(ENEMY_WORK *pEm, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg);
ulong Joint_move_p(JOINT_P *pJp, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg);

ulong Joint_move2(ENEMY_WORK *pEm, ulong Kan_t_ptr, ulong Seq_t_ptr, ulong Late_flg);

ulong Keep_Item_ck(SCE_TASK *pSce);

ulong Keyboard(void);

ulong Keyboard_Input(ulong Length, ulong Flg);

ulong Kg_Jh_init(ENEMY_WORK *pEm, ulong Mem_top);

ulong Light_color_set(SCE_TASK *pSce);

ulong Light_color_set2(SCE_TASK *pSce);

ulong Light_pos_set(SCE_TASK *pSce);

ulong Light_pos_set2(SCE_TASK *pSce);

ulong Mirror_set(SCE_TASK *pSce);

ulong Mot_play(ENEMY_WORK *pEm, ulong No, ulong Hokan, ulong Flg);

ulong Mot_play2(ENEMY_WORK *pEm, ulong No, ulong Hokan, ulong Flg);

ulong Mot_play2_sp(ENEMY_WORK *pEm, ulong No, ulong Hokan, ulong Flg);

ulong Mot_play_sp(ENEMY_WORK *pEm, ulong No, ulong Hokan, ulong Flg);

ulong Nop(SCE_TASK *pSce);

ulong Nothing(void *pAot);

ulong Oba_ck_hit(ENEMY_WORK *pEm1, ENEMY_WORK *pEm2);

ulong Pl_life_down(long Down_life, ulong Mode);

ulong Pl_life_up(long Up_life);

ulong Plc_cnt(SCE_TASK *pSce);

ulong Plc_flg(SCE_TASK *pSce);

ulong Plc_gun(SCE_TASK *pSce);

ulong Plc_gun_eff(SCE_TASK *pSce);

ulong Plc_ret(SCE_TASK *pSce);

ulong Plc_rot(SCE_TASK *pSce);

ulong Plc_stop(SCE_TASK *pSce);

ulong Pos_set(SCE_TASK *pSce);

ulong Return(SCE_TASK *pSce);

ulong Save(SCE_TASK *pSce);

ulong Sca_ck_circle(VECTOR *pPos, long R, SCA_DATA *pT_xz);

ulong Sca_ck_hit(VECTOR *pPos, long R, ulong Floor, ulong Flg);

ulong Sca_ck_koban_x(VECTOR *pPos, long R, SCA_DATA *pT_xz);

ulong Sca_ck_koban_z(VECTOR *pPos, long R, SCA_DATA *pT_xz);

ulong Sca_ck_line(VECTOR *pV1, VECTOR *pV2, ulong Att, ulong Flg);

ulong Sca_get_area(long X, long Z, long Sx, long Sz);

ulong Sca_hit_box(ENEMY_WORK *pEm, long R, SCA_DATA *pScd);

ulong Sca_hit_box2(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong Sca_hit_circle(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong Sca_hit_koban_x(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong Sca_hit_koban_z(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong Sca_hit_stairs(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

ulong Sca_hosei_box(ENEMY_WORK *pEm, SVECTOR *pOld, long X, long Z);

ulong Sca_id_set(SCE_TASK *pSce);

ulong Sce_Event(void *pAot);

ulong Sce_Flg_chg(void *pAot);

ulong Sce_Message(void *pAot);

ulong Sce_Move(void *pAot);

ulong Sce_Save(void *pAot);

ulong Sce_Status(void *pAot);

ulong Sce_Water(void *pAot);

ulong Sce_rnd(SCE_TASK *pSce);

ulong Sce_scr_move(SCE_TASK *pSce);

ulong Se_vol(SCE_TASK *pSce);

ulong Speed_set(SCE_TASK *pSce);

ulong Spl_life_down(ENEMY_WORK *pEm, long Down_life, ulong Mode);

ulong Splc_sce(SCE_TASK *pSce);

ulong Tama_ck_i(ulong id);

ulong Tama_decrease_i(ulong id, ulong flag);

ulong Task_lexecute(ulong Level, ulong Task_no);
void Task_lchain(ulong Task_no);

ulong Work_copy(SCE_TASK *pSce);

ulong Wsleep(SCE_TASK *pSce);

unsigned long Fade_status(unsigned long No);

ushort Sca_get_dir(VECTOR *pPos, SCA_DATA *pT_xz);
void Sca_search(ulong Floor, ulong Type, ulong Id);

ushort Sca_get_dir_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd);

void Add_speedXYZ(ENEMY_WORK *pEm, long muki_y, long muki_z);

void Add_speedXYZsuper(ENEMY_WORK *pEm, long muki_y, long muki_z);

void Add_speedXZ(ENEMY_WORK *pEm, long muki);

void Aida_Jh_move(ENEMY_WORK *pEm);

void Aida_Jh_sort(ENEMY_WORK *pEm);

void Aida_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_Move_type0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_after(ENEMY_WORK *pEm);

void Aida_before(ENEMY_WORK *pEm);

void Aida_mv04_br(ENEMY_WORK *pEm);

void Aida_mv05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv05_w1(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv05_w1_t0(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv05_w1_t0_br(ENEMY_WORK *pEm);

void Aida_mv05_w1_t5(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv06_br(ENEMY_WORK *pEm);

void Aida_mv07_br(ENEMY_WORK *pEm);

void Aida_mv0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Aida_mv0b_br(ENEMY_WORK *pEm);

void Aida_mv0b_br_1(ENEMY_WORK *pEm);

void Aida_mv0c_br(ENEMY_WORK *pEm);

void Aida_mv0c_br_1(ENEMY_WORK *pEm);

void Bg_set_mode(ulong Mode, ulong Rgb);

void Bow_3D(SVECTOR *pTs, SVECTOR *pRot);

void Calc_branch(ulong Exp, short *Ans, long Num);

void Col_chg_init(ulong Col_wk_no, CC_PARTS_WORK *pCcp);

void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2);

void Console_clr(void);

void Console_put(uchar Moji);

void Em_dead_flg_on(ENEMY_WORK *pEm);

void Em_init_super(ENEMY_WORK *pEm);

void Em_seq_sound(ENEMY_WORK *pEm);

void Esp_01(void);

void Esp_02(void);

void Esp_04(void);

void Esp_07(void);

void Esp_08(void);

void Esp_09(void);

void Esp_0d(void);

void Esp_10(void);

void Esp_12(void);

void Esp_14(void);

void Esp_15(void);

void Esp_17(void);

void Esp_1a(void);

void Esp_1b(void);

void Esp_1e(void);

void Esp_1f(void);

void Esp_21(void);

void Esp_23(void);

void Esp_25(void);

void Esp_26(void);

void Esp_27(void);

void Esp_29(void);

void Esp_2a(void);

void Esp_2b(void);

void Esp_32(void);

void Esp_34(void);

void Esp_37(void);

void Esp_3b(void);

void Esp_3c(void);

void Esp_3f(void);

void Esp_40(void);

void Esp_41(void);

void Esp_42(void);

void Esp_43(void);

void Esp_45(void);

void Esp_48(void);

void Esp_49(void);

void Esp_4a(void);

void Esp_4d(void);

void Esp_51(void);

void Esp_52(void);

void Esp_53(void);

void Esp_die(void);

void Event_exec(ulong Task_level, ulong Evt_no);

void Event_init(SCE_TASK *pSce, ulong Evt_no);

void Fade_adjust(ulong No, ulong Kido, ulong Rgb, RECT *Rect);

void Fade_off(unsigned long No);

void Fade_set(ushort A0, short Add, ulong Mask, ulong Pri);

void Flg_off(ulong *p, ulong x);

void Flg_on(ulong *p, ulong x);

void Foot_set_pl(ENEMY_WORK *pEm, ulong Mode, ulong Foot_no);

void Gat_lp_st(ENEMY_WORK *pEm);

void Gat_rot(ENEMY_WORK *pEm);

void Goto00(ENEMY_WORK *pEm, long Vec_x, long Vec_z, short Add_dir);

void Goto00_super(ENEMY_WORK *pEm, VECTOR *pVec, short Add_dir);

void Goto01(ENEMY_WORK *pEm, short Dir, short Add_dir);

void Goto01_super(ENEMY_WORK *pEm, long Dir, short Add_dir);

void HMatrix(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, ulong Late);

void Jh_sort(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Joint_pos_trans(ENEMY_WORK *pEm);

void Kage_work_set(ulong *pK, ulong Off, ulong Half, ulong Color, VECTOR *pPos);
void Kage_work9_color_set(KAGE_WORK *pKage, ulong Rgb);

void Kami_rot05(PARTS_W *pP_ptr, MATRIX *opw, short jyu, short mg, short ow, short air_u, short z_under, short jyu_x,
                short mg_x, short ow_x, short air_u_x, short x_under, short now_y);

void Kg_Jh_move(ENEMY_WORK *pEm);

void Kill_enemy_work(ENEMY_WORK *pEm);

void Late_set(MODEL_WORK *pMw, ushort Late);

void Mapping_tim(ulong *pTim_Adr);

void Memclr(void *p, long r);

void Memcpy(void *p, void *q, long r);

void Mess_print(ulong Pos_x, ulong Pos_y, uchar *pMess, ulong Attr);

void Mot_play_init(ENEMY_WORK *pEm, ulong Routine_bak);

void MulJh(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh);

void MulLMatrix(MATRIX *lwm, MATRIX *klwm, MATRIX *nlm);

void Neck_Dir_ZY(VECTOR *pSv0, VECTOR *pSv1, SVECTOR *pRot, short Front_dir_y);

void Null_pos_set(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg);

void Oba_ck_em(ENEMY_WORK *pEm);

void Oba_set_ofs(ENEMY_WORK *pEm, VECTOR *pPos);

void Op_PartsSort00(ENEMY_WORK *pEm);

void Op_PartsSort05(ENEMY_WORK *pEm);
void Op_PartsSort06(ENEMY_WORK *pEm);

void Pad_rep_set(unsigned long Mask, unsigned short Data);

void Parts_down(PARTS_W *pP_ptr, MATRIX *wm);

void Pix_clear(ulong set_no);

void Pix_move(ulong base, ulong object);

void Pix_trans(ulong set_no, ulong *data_addr);

void Pl_water(ENEMY_WORK *pEm);

void Rot_add_matrix(long *pPos, short *pDir, MATRIX *pM, SVECTOR *Add_dir);

void Rot_neck(ENEMY_WORK *pPm, short Cdir_y);

void Rot_neck_em(ENEMY_WORK *pPm, short Cdir_y);

void Rot_vector(short dir, SVECTOR *p, SVECTOR *q);

void Rumble_pulse(ulong Time, ulong Delay);

void Rumble_ramp(long Time, long From, long To, ulong Delay);

void Rumble_set(ulong Time, ulong Power, ulong Delay);

void Sa_parts_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Sa_parts_offset_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Save_entrance(void);

void Sca_ck_em(ENEMY_WORK *pEm, ulong Sc_id);

void Sce_aot_init(void);

void Sce_col_chg_init(void);

void Sce_rnd_set(void);

void Sce_test_init(void);

void Sce_work_clr(void);

void Set_base_pos(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg);

void Set_item(ulong id, ulong num, ulong *adr);

void Set_iwork(ulong no, ulong id, ulong num, ulong size);

void Set_iwork_num(ulong no, ulong num);

void Set_stage(void);

void Set_view(long *pVp, long *pVr);

void Sherry_Move_type00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type05(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type07(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type08(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type09(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_Move_type0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_mv06(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Sherry_mv0b_br(ENEMY_WORK *pEm);

void Shift_item(ulong type);

void Snd_bgm_ctr(ulong code);

void Snd_se_enem(uchar SENo, ENEMY_WORK *pEm);

void Snd_se_stad(ulong bits, VECTOR *pVec);

void Snd_se_walk(ushort no, ushort lr, ENEMY_WORK *pEm);

void Snd_sys_Allvoff(void);

void Snd_sys_init2(void);

void Sort_item(void);

void Spd_get(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong R_flg);

void Spl_Scenario(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_in4b(ENEMY_WORK *pEm);

void Spl_sce00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce01(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce02(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce03(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce0a(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce0b(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce0c(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce0d(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce_mv00(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void Spl_sce_mv04(ENEMY_WORK *pEm, ulong Kan, ulong Seq);

void SsUtAllKeyOff(short mode);

void Status(void);

void Tama_reload(void);

void Task_exit(void);

void Task_signal(ulong Level);

void Task_sleep(ulong Sleep_counter);

void Task_suspend(ulong Level);

void Tex_chg_init(ulong Col_wk_no, CC_PARTS_WORK *pCcp);

void dummy(void);

void get_null_pos(SVECTOR *pSv, ulong R_flg, ulong Kan, ulong Seq);

void init_Weapon_at(ENEMY_WORK *pEm, ATTACK_WEAPON_TBL *At_tbl_top);

void ko_joint_trans3(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ulong be_flg, MATRIX *wm);

void mapModelingData(ulong *pHead);

void pl_mv05_pad(ENEMY_WORK *pEm, ulong Key, ulong Key_trg);

void pl_mv05_w0(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w0_t6(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w1(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w2(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w3(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w4(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_mv05_w5(ENEMY_WORK *pEm, ulong Kan, ulong Seq, ulong Key);

void pl_w01_t2_move(ENEMY_WORK *pEm);

void pl_w02_t2_init(ENEMY_WORK *pEm);

void pl_w02_t2_move(ENEMY_WORK *pEm);

void pl_w03_t2_init(ENEMY_WORK *pEm);

void pl_w03_t2_move(ENEMY_WORK *pEm);

void pl_w04_t2_init(ENEMY_WORK *pEm);

void pl_w04_t2_move(ENEMY_WORK *pEm);

void pl_w05_t2_init(ENEMY_WORK *pEm);

void pl_w05_t2_move(ENEMY_WORK *pEm);

void pl_w06_t2_init(ENEMY_WORK *pEm);

void pl_w06_t2_move(ENEMY_WORK *pEm);

void pl_w07_t2_init(ENEMY_WORK *pEm);

void pl_w07_t2_move(ENEMY_WORK *pEm);

void pl_w08_t2_init(ENEMY_WORK *pEm);

void pl_w08_t2_move(ENEMY_WORK *pEm);

void pl_w09_t2_init(ENEMY_WORK *pEm);

void pl_w0a_t2_init(ENEMY_WORK *pEm);

void pl_w0b_t2_init(ENEMY_WORK *pEm);

void pl_w0c_t2_init(ENEMY_WORK *pEm);

void pl_w0c_t2_move(ENEMY_WORK *pEm);

void pl_w0d_t2_init(ENEMY_WORK *pEm);

void pl_w11_t2_init(ENEMY_WORK *pEm);

void pl_w11_t2_move(ENEMY_WORK *pEm);

void pl_w12_t2_init(ENEMY_WORK *pEm);

void Cut_change(ulong Fc);

float Fm_atan2_tab(float y, float x);

void Gfx_sprite_reset(void);

uchar Mirror_in_view(RCUT *pCut, uchar Mirror_flg, long *pPos);

ulong PartsWork_link(ENEMY_WORK *pEm, ulong Packet_top, ulong *pKan_t_ptr, ulong Flg);

ulong PartsWork_set(ENEMY_WORK *pEm, ulong work_top);

void St_fade_out_set();

void St_fade_out_wait();

void Sub_thread_mode_set(long a);

long View_get(void);

ulong Seq_load(ushort Id, ulong Mem_top);

ulong Kan_load(ushort Id, ulong Mem_top);

void Zbuf_clear_set(void);

void Model_flush(void);

void hwDisableIrq(void);

void hwEnableIrq(void);

ushort sndRand(void);

float sqrtf(float x);

ulong synthSendKeyOff(ulong Id);

ulong vidGetInternalId(ulong Id);

ulong File_check(int fd);

long File_read(long Id, void *pDst, long n, void *p);

void *Heap_alloc(ulong Size);

uchar *PresetObjectGT3_neo(uchar *pBuf, void * * *ppTex, long * *ppHandle, long Id, struct MODEL_GFX *pW);

void Rsp_dl_start(ulong *p, ulong Fb);

void SortGT3_neo(MATRIX *m, long *d);

void Tex_slot_free_range(void *pLo, void *pHi, long a2);

ulong __osDisableInt(void);

void __osRestoreInt(ulong Mask);

ulong Model_vtx_alloc(struct MODEL_GFX *p, ulong pBuf);

void jmem_fill(uchar *p, long v, long n);

void *malloc(ulong Size);

long sndSeqPlay(ushort Id, ushort Sub, ulong a, ulong b);

void Vi_screen_set(long a, long b, long c, long d, long e, long f, long g, long h, long i, long j, long k, long l);

void Bg_request(long a);

long Mapping_tmd(struct MODEL_GFX *pGw, long Clut);

void View_fit(long n);

void setRGB0(uchar *p, long r, long g, long b);

void setSemiTrans(void *p, ushort On);

void setUV0(SPRT *p, ushort u, ushort v);

void setWH(SPRT *p, ushort w, ushort h);

void setXY0(SPRT *p, ushort x, ushort y);

#endif
