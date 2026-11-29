#include "common/common.h"
#include "block0/sce.h"

MATRIX *Get_matrix(char Work_kind, char Work_no);

void Snd_master_vol_apply(long a);
extern long View_no;

void Snd_bgm_tbl_set(ulong a);

void Init_movie_work(ulong Id);
void Xa_play(ulong mode, ulong no);
typedef struct {
  uchar Com;
  uchar Nop;
  char Em_no;
  uchar Id;
  ushort Type;
  uchar nFloor;
  uchar Sound_flg;
  uchar Model_type;
  uchar Em_set_flg;
  short Pos_x;
  short Pos_y;
  short Pos_z;
  short Cdir_y;
  short Motion;
  short Ctr_flg;
} SCE_EM_SET_WORK;
void Em_bin_load(long Id);
ulong Em_kind_search(ulong Id);
ulong Emd_load(ulong Id, ENEMY_WORK *pEm, ulong Mem_top);
ulong Model_copy(ENEMY_WORK *pMoto, ENEMY_WORK *pEm, ulong Mem_top);
void Sa_dat_set(ENEMY_WORK *pEm, ulong *pSa_dat);

uchar Subpl_walk_80115130[32][2] = {
  {20, 16},
  {70, 48},
  {20, 16},
  {70, 48},
  {60, 48},
  {50, 48},
  {60, 48},
  {65, 48},
  {60, 48},
  {65, 48},
  {30, 16},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {50, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {70, 48},
  {75, 48},
  {75, 48},
  {70, 48},
  {50, 48}
};
uchar Subpl_back_80115170[32][2] = {
  {25, 16},
  {55, 48},
  {25, 16},
  {55, 48},
  {55, 48},
  {35, 48},
  {55, 48},
  {55, 48},
  {55, 48},
  {55, 48},
  {25, 16},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {35, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {65, 48},
  {70, 48},
  {70, 48},
  {55, 48},
  {35, 48}
};
uchar Subpl_dir_801151B0[32][2] = {
  {0, 32},
  {0, 88},
  {0, 32},
  {0, 88},
  {0, 88},
  {0, 80},
  {0, 88},
  {0, 88},
  {0, 88},
  {0, 88},
  {0, 32},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 80},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 96},
  {0, 88},
  {0, 80}
};
uchar Subpl_ato_801151F0[32][2] = {
  {10, 8},
  {45, 48},
  {10, 8},
  {45, 48},
  {40, 48},
  {30, 40},
  {40, 48},
  {40, 40},
  {40, 40},
  {40, 40},
  {10, 8},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {30, 40},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {45, 48},
  {40, 48},
  {40, 48},
  {45, 48},
  {30, 40}
};
uchar Subpl_run_80115230[32][2] = {
  {30, 30},
  {220, 72},
  {30, 30},
  {220, 72},
  {190, 72},
  {120, 64},
  {190, 72},
  {170, 72},
  {160, 60},
  {170, 72},
  {30, 30},
  {0, 0},
  {0, 0},
  {0, 0},
  {0, 0},
  {120, 64},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {210, 72},
  {200, 72},
  {200, 72},
  {220, 72},
  {120, 64}
};
uchar Em4a_zobiparts_tbl_80115270[8][2] = {
  {8, 17}, {12, 18}, {13, 15}, {14, 19}, {9, 20}, {10, 21}, {11, 22}, {0, 0},
};
long Col_chg_cnt = 0;
SCE_EM_SET_WORK *pSce_em = 0;
ulong D_80115288[2] = {
  0x00000000, 0x00000000
};

ulong Se_on(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;
  ulong D1;
  ulong D2;
  ulong Pos_x;
  ulong Pos_y;
  ulong Pos_z;
  ENEMY_WORK *pW;
  VECTOR Vec;

  pData = pSce->Data;
  D2 = *(short *)(pData + 4);
  D0 = pData[1];
  D1 = *(short *)(pData + 2);
  switch (D2 >> 8) {
    case SCE_WK_NONE:
      Pos_x = 0;
      Pos_y = 0;
      Pos_z = 0;
      goto set;
    case SCE_WK_PLAYER:
      pW = G.pEnemy[0];
      break;
    case SCE_WK_PARTNER:
      pW = G.pEnemy[1];
      break;
    case SCE_WK_ENEMY:
      pW = G.pEnemy[(D2 & 0xff) + 2];
      break;
    case SCE_WK_OBJECT:
      pW = (ENEMY_WORK *)&G.Ob_model[D2 & 0xff];
      break;
  }
  Pos_x = pW->Pos_x;
  Pos_y = pW->Pos_y;
  Pos_z = pW->Pos_z;
set:
  Vec.vx = *(short *)(pData + 6) + Pos_x;
  Vec.vy = *(short *)(pData + 8) + Pos_y;
  Vec.vz = *(short *)(pData + 10) + Pos_z;
  Snd_se_stad(D0 << 24 | (D1 >> 8) << 16 | (D1 & 0xff), &Vec);
  pSce->Data = pData + 12;
  return 1;
}

ulong Sca_id_set(SCE_TASK *pSce) {
  uchar *pData;
  SCA_DATA *D1;
  ulong D0;

  pData = pSce->Data;
  D0 = pData[1] + 1;
  D1 = G.pRoom->pSca + D0;
  D1->Id = (D1->Id & 0x7f) | (*(ushort *)(pData + 2) & 0xff80);
  pSce->Data = pData + 4;
  return 1;
}

ulong Sce_espr_on(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;
  long D1;
  SVECTOR Svec;
  MATRIX *pmat;

  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  D1 = *(ushort *)(pData + 4);
  pmat = Get_matrix((char)(D1 >> 8), (char)D1);
  D1 = *(ushort *)(pData + 6);
  Svec.vx = *(short *)(pData + 8);
  Svec.vy = *(short *)(pData + 10);
  Svec.vz = *(short *)(pData + 12);
  Esp_call(ESP_BIT(D0 >> 8, D0 & 0xff, D1), *(ushort *)(pData + 14), pmat, &Svec);
  pSce->Data = pData + 16;
  return 1;
}

ulong Sce_espr_on2(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;
  ulong D2;
  long D1;
  SVECTOR Svec;
  MATRIX *pmat;

  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  D1 = *(ushort *)(pData + 4);
  pmat = Get_matrix((char)(D1 >> 8), (char)D1);
  D1 = *(ushort *)(pData + 6);
  Svec.vx = *(short *)(pData + 8);
  Svec.vy = *(short *)(pData + 10);
  Svec.vz = *(short *)(pData + 12);
  D2 = *(ushort *)(pData + 14) << 16 | pData[1];
  Esp_call2(ESP_BIT(D0 >> 8, D0 & 0xff, D1), D2, pmat, &Svec);
  pSce->Data = pData + 16;
  return 1;
}

ulong Sce_espr3d_on(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;
  long D1;
  SVECTOR Svec;
  SVECTOR Svec2;
  MATRIX *D2;

  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  D1 = *(short *)(pData + 4);
  D2 = Get_matrix((char)(D1 >> 8), (char)D1);
  D1 = *(ushort *)(pData + 6);
  Svec.vx = *(short *)(pData + 8);
  Svec.vy = *(short *)(pData + 10);
  Svec.vz = *(short *)(pData + 12);
  Svec2.vx = *(short *)(pData + 14);
  Svec2.vy = *(short *)(pData + 16);
  Svec2.vz = *(short *)(pData + 18);
  Esp_call3D(ESP_BIT(D0 >> 8, D0 & 0xff, D1), *(ushort *)(pData + 20), D2, &Svec, &Svec2);
  pSce->Data = pData + 22;
  return 1;
}

ulong Sce_espr3d_on2(SCE_TASK *pSce) {
  uchar *pData;
  ulong D0;
  ulong D2;
  long D1;
  SVECTOR Svec;
  SVECTOR Svec2;
  MATRIX *pmat;

  pData = pSce->Data;
  D0 = *(ushort *)(pData + 2);
  D1 = *(short *)(pData + 4);
  pmat = Get_matrix((char)(D1 >> 8), (char)D1);
  D1 = *(ushort *)(pData + 6);
  Svec.vx = *(short *)(pData + 8);
  Svec.vy = *(short *)(pData + 10);
  Svec.vz = *(short *)(pData + 12);
  Svec2.vx = *(short *)(pData + 14);
  Svec2.vy = *(short *)(pData + 16);
  Svec2.vz = *(short *)(pData + 18);
  D2 = *(ushort *)(pData + 20) << 16 | pData[1];
  Esp_call3D2(ESP_BIT(D0 >> 8, D0 & 0xff, D1), D2, pmat, &Svec, &Svec2);
  pSce->Data = pData + 22;
  return 1;
}

ulong Sce_espr_kill(SCE_TASK *pSce) {
  Esp_kill(pSce->Data[1], pSce->Data[2], Get_matrix((char)pSce->Data[3], (char)pSce->Data[4]));
  pSce->Data += 5;
  return 1;
}

ulong Sce_espr_kill2(SCE_TASK *pSce) {
  Esp_kill2(pSce->Data[1]);
  pSce->Data += 2;
  return 1;
}

ulong Sce_espr_kill_mat(SCE_TASK *pSce) {
  MATRIX *pMat;
  ulong i;

  if (pSce->Data[1] != 6) {
    pMat = Get_matrix(pSce->Data[1], pSce->Data[2]);
    for (i = 0; i < 96; i++) {
      if (Esp[i].pMat == pMat) {
        Esp[i].Routine1 = 0;
        Esp[i].Routine0 = 0;
        Esp[i].Be_flg = 0;
      }
    }
  } else {
    Esp_all_clr();
  }
  pSce->Data += 3;
  return 1;
}

ulong Sce_espr_control(SCE_TASK *pSce) {
  uchar *pData;

  pData = pSce->Data;
  Esp_ctrl(pData[1], pData[2], pData[3], Get_matrix((char)pData[4], (char)pData[5]));
  pSce->Data = pData + 6;
  return 1;
}

MATRIX *Get_matrix(char Work_kind, char Work_no) {
  PARTS_W *pParts;
  ENEMY_WORK *pEm;

  if (!(Work_kind & SCE_WK_PARTS)) {
    switch (Work_kind) {
      case SCE_WK_NONE:
        return &GsIDMATRIX;
      case SCE_WK_PLAYER:
        return (MATRIX *)G.pEnemy[0]->M;
      case SCE_WK_PARTNER:
        return (MATRIX *)G.pEnemy[1]->M;
      case SCE_WK_ENEMY:
        return (MATRIX *)G.pEnemy[Work_no + 2]->M;
      case SCE_WK_OBJECT:
        return &G.Ob_model[Work_no].Workm;
    }
  } else {
    switch ((Work_kind & 0x60) >> 5) {
      case 0:
        pEm = G.pEnemy[0];
        break;
      case 1:
        pEm = G.pEnemy[1];
        break;
      case 2:
        pEm = G.pEnemy[Work_no + 2];
        break;
    }
    pParts = &pEm->pSin_parts_ptr[Work_kind & 0x1f];
    return &pParts->Workm;
  }
}

ulong Plc_motion(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ENEMY_WORK *pEw;

  pEw = pSce->pWork;
  D0 = pSce->Data[2];
  D1 = pSce->Data[3];
  SET_ROUTINE(pEw, RT_SCE, pSce->Data[1], 0, 0);
  pEw->Move_cnt = 0;
  pEw->Sce_free0 = 0;
  pEw->Sce_free1 = 0;
  pEw->Move_no = D0;
  pEw->Sce_flg = D1;
  pSce->Data += 4;
  return 1;
}

ulong Plc_dest(SCE_TASK *pSce) {
  ENEMY_WORK *pEw;
  uchar *pData;
  ulong Type;
  ulong Id;

  pEw = pSce->pWork;
  pData = pSce->Data;
  Id = pEw->Id;
  Type = pData[2];
  if (!(pEw->Sce_flg & SCEF_LOOP) || pEw->Routine_1 != Type) {
    SET_ROUTINE(pEw, RT_SCE, Type, 0, 0);
  }
  if (Id < 16) {
    switch (Type) {
      case 4:
      case 18:
        pEw->Sce_free0 = Subpl_walk_80115130[Id + 16][1];
        break;
      case 5:
        pEw->Sce_free0 = Subpl_run_80115230[Id + 16][1];
        break;
      case 7:
        pEw->Sce_free0 = Subpl_back_80115170[Id + 16][1];
        break;
      case 8:
        pEw->Sce_free0 = Subpl_ato_801151F0[Id + 16][1];
        break;
      case 9:
        pEw->Sce_free0 = Subpl_dir_801151B0[Id + 16][1];
        break;
    }
  } else {
    switch (Type) {
      case 4:
      case 18:
        pEw->Sce_free0 = Subpl_walk_80115130[Id - 64][1];
        break;
      case 5:
        pEw->Sce_free0 = Subpl_run_80115230[Id - 64][1];
        break;
      case 7:
        pEw->Sce_free0 = Subpl_back_80115170[Id - 64][1];
        break;
      case 8:
        pEw->Sce_free0 = Subpl_ato_801151F0[Id - 64][1];
        break;
      case 9:
        pEw->Sce_free0 = Subpl_dir_801151B0[Id - 64][1];
        break;
    }
  }
  pEw->Set_flg_no = pData[3];
  pEw->Sce_flg = 0;
  pEw->Sce_free1 = 0;
  pEw->Dest_x = *(short *)(pData + 4);
  pEw->Dest_z = *(short *)(pData + 6);
  pEw->Sce_free2 = pEw->Dest_x;
  pEw->Sce_free3 = pEw->Dest_z;
  pSce->Data = pData + 8;
  return 1;
}

ulong Plc_gun(SCE_TASK *pSce) {
  ENEMY_WORK *pEw;

  pEw = pSce->pWork;
  SET_ROUTINE(pEw, RT_SCE, pSce->Data[1], 0, 0);
  pEw->Sce_free0 = 0;
  pEw->Sce_free1 = 0;
  pSce->Data += 2;
  return 1;
}

ulong Plc_gun_eff(SCE_TASK *pSce) {
  VECTOR tvec;

  tvec.vx = 140;
  tvec.vy = 605;
  tvec.vz = 0;
  tvec.vx = 145;
  tvec.vy = 500;
  tvec.vz = -25;
  tvec.vx = 145;
  tvec.vy = 265;
  tvec.vz = -50;
  pSce->Data++;
  return 1;
}

ulong Plc_neck(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  long S0;
  long S1;
  long S2;
  ENEMY_WORK *pEw;
  PARTS_W *pP_ptr;

  pEw = pSce->pWork;
  D0 = pSce->Data[1];
  pP_ptr = &pEw->pSin_parts_ptr[8];
  pEw->Neck_flg = NECK_SCE;
  S0 = *(short *)(pSce->Data + 2);
  S1 = *(short *)(pSce->Data + 4);
  S2 = *(short *)(pSce->Data + 6);
  D1 = *(ushort *)(pSce->Data + 8);
  D1 = (short)D1;
  switch (D0) {
    case 0:
      pEw->Neck_flg |= NECK_FORWARD;
      break;
    case 2:
      pEw->Neck_flg |= NECK_SET_DIR;
      break;
    case 3:
      pEw->Neck_flg |= (NECK_NOD | NECK_SET_DIR | NECK_NO_YAW);
      break;
    case 4:
      pEw->Neck_flg |= (NECK_SHAKE | NECK_SET_DIR | NECK_NO_PITCH);
      break;
    case 1:
    case 5:
      pEw->Neck_flg |= NECK_LOOK_POINT;
      break;
    case 6:
      pEw->Neck_flg = 0;
      break;
  }
  pEw->Neck_point_x = S0;
  pEw->Neck_point_y = S1;
  pEw->Neck_point_z = S2;
  if (D0 == 5) {
    switch (pEw->Neck_point_x) {
      case 1:
        pEw->Neck_point_x = 0;
        break;
      case 2:
        pEw->Neck_point_x = 1;
        break;
      default:
        pEw->Neck_point_x = pEw->Neck_point_y + 2;
        break;
    }
    pEw->Neck_point_y = -0x8000;
  }
  NECK_FP(pP_ptr)->Sce_add_dir_y = D1 >> 8;
  NECK_FP(pP_ptr)->Sce_add_dir_z = D1;
  pSce->Data += 10;
  return 1;
}

ulong Plc_ret(SCE_TASK *pSce) {
  ENEMY_WORK *pEw;

  pEw = pSce->pWork;
  SET_ROUTINE(pEw, RT_MOVE, 0, 0, 0);
  if (pEw->Id < 16) {
    pEw->Type &= 0xfff;
  }
  pEw->Neck_flg = 0;
  pEw->Type &= ~(TYPE_SCE | TYPE_DIRECT);
  pSce->Data++;
  return 1;
}

ulong Plc_stop(SCE_TASK *pSce) {
  if (*(ulong *)&pSce->pWork->Routine_0 == ROUTINE(RT_SCE, 20, 0, 0)) {
    *(ulong *)&pSce->pWork->Routine_0 = pSce->R_no_bak;
  } else {
    pSce->R_no_bak = *(ulong *)&pSce->pWork->Routine_0;
    SET_ROUTINE(pSce->pWork, RT_SCE, 20, 0, 0);
  }
  pSce->Data++;
  return 1;
}

ulong Plc_flg(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;

  D0 = pSce->Data[1];
  D1 = *(ushort *)(pSce->Data + 2);
  switch (D0) {
    case 0:
      pSce->pWork->Sce_flg |= D1;
      break;
    case 1:
      pSce->pWork->Sce_flg = D1;
      break;
    case 2:
      pSce->pWork->Sce_flg ^= D1;
      break;
  }
  pSce->Data += 4;
  return 1;
}

ulong Plc_rot(SCE_TASK *pSce) {
  switch (pSce->Data[1]) {
    case 0:
      pSce->pWork->Sce_free0 = *(ushort *)(pSce->Data + 2);
      break;
    case 1:
      pSce->pWork->Sce_free1 = *(ushort *)(pSce->Data + 2);
      break;
  }
  pSce->Data += 4;
  return 1;
}

ulong Plc_cnt(SCE_TASK *pSce) {
  pSce->pWork->Move_cnt = pSce->Data[1];
  pSce->Data += 2;
  return 1;
}

ulong Sce_em_set(SCE_TASK *pSce) {
  GLOBAL *pG;
  long Em_no;
  ulong Mem_top;
  ulong Kind;
  ENEMY_WORK *pEm;
  ENEMY_WORK *pT;
  ulong *A0;

  pG = &G;
  pSce_em = (SCE_EM_SET_WORK *)pSce->Data;
  if (G.Stage_no >= 3 || (G.Status_flg & STAT_SURVIVOR)) {
    A0 = G.Enemy_flg2;
  } else {
    A0 = G.Enemy_flg;
  }
  if (pSce_em->Em_set_flg == 0xff || !Flg_ck(A0, pSce_em->Em_set_flg)) {
    Em_bin_load(pSce_em->Id);
    Em_no = pSce_em->Em_no + 2;
    if (Em_no != 1) {
      pG->Enemy_num++;
    }
    pG->pFree_work = (uchar *)(((ulong)pG->pFree_work + 7) & ~7);
    pEm = pG->pEnemy[Em_no] = (ENEMY_WORK *)pG->pFree_work;
    pEm->Work_no = Em_no;
    pG->pFree_work += 0x300;
    if (pG->ppEnemy_end < &pG->pEnemy[Em_no + 1]) {
      pG->ppEnemy_end = &pG->pEnemy[Em_no + 1];
    }
    Mem_top = (ulong)pG->pFree_work;
    pEm->Be_flg = 1;
    pEm->Se_type = pSce_em->Sound_flg;
    if (Sce.Se_tmp0 != pSce_em->Sound_flg) {
      if (Sce.Se_tmp0) {
        Sce.Se_tmp1 = pSce_em->Sound_flg;
      } else {
        Sce.Se_tmp0 = pSce_em->Sound_flg;
      }
    }
    pEm->Pos_x = pEm->Old_x = pSce_em->Pos_x;
    pEm->Pos_y = pEm->Old_y = pSce_em->Pos_y;
    pEm->Pos_z = pEm->Old_z = pSce_em->Pos_z;
    pEm->Sca_old_x = pSce_em->Pos_x;
    pEm->Sca_old_z = pSce_em->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = pSce_em->Cdir_y;
    pEm->Cdir_z = 0;
    pEm->Id = pSce_em->Id;
    pEm->Type = pSce_em->Type;
    pEm->Em_set_flg = pSce_em->Em_set_flg;
    pEm->Model_type = pSce_em->Model_type;
    pEm->nFloor = pSce_em->nFloor;
    pEm->Ground = pSce_em->nFloor * -1800;
    SET_ROUTINE(pEm, RT_INIT, 0, 0, 0);
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = 0;
    pEm->Kage_ofs = 0;
    pEm->Water = 0;
    pEm->L_pl = 0;
    pEm->L_spl = 0;
    if (pEm->Id < 0x40) {
      pEm->Sc_id = 4;
    } else {
      pEm->Sc_id = 0x80;
    }
    pEm->nOba = 0;
    pEm->Atd[0].Ofs_y = -1530;
    pEm->Atd[0].At_w = 450;
    pEm->Atd[0].At_h = 1530;
    pEm->Atd[0].At_d = 450;
    pEm->Atd[0].W = 450;
    pEm->Atd[0].D = 450;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Root_ck_cnt = Em_no & 7;
    if (pEm->Id != Sce.C_id) {
      Sce.C_id = pEm->Id;
      Sce.C_model_type = pEm->Model_type;
      pT = Sce.pC_em;
      Sce.pC_em = pEm;
      Kind = Em_kind_search(pEm->Id);
      if (Kind != Sce.C_kind) {
        pEm->Model_type &= 0x7f;
      }
      Sce.C_kind = Kind;
      Mem_top = Emd_load(Sce.C_id, pEm, Mem_top);
      Sce.Type = 0;
      Sce.pCScd = G.pRoom->pScd;
      if (pEm->Model_type & 0x80) {
        pEm->pSub0_kan_t_ptr = pT->pSub0_kan_t_ptr;
        pEm->pSub0_seq_t_ptr = pT->pSub0_seq_t_ptr;
        pEm->pSub1_kan_t_ptr = pT->pSub1_kan_t_ptr;
        pEm->pSub1_seq_t_ptr = pT->pSub1_seq_t_ptr;
      }
    } else {
      pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
      pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
      pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
      pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
      pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
      pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
      pEm->pSa_dat = Sce.pC_em->pSa_dat;
      Mem_top = Model_copy(Sce.pC_em, pEm, Mem_top);
      pEm->Tpage = Sce.pC_em->Tpage;
      pEm->Clut = Sce.pC_em->Clut;
    }
    Mem_top = PartsWork_set(pEm, Mem_top);
    Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (uchar *)Mem_top;
    pEm->Move_no = 0;
    pEm->Timer0 = pSce_em->Motion;
    pEm->Timer1 = pSce_em->Ctr_flg;
    if (pEm->Type & TYPE_SCE) {
      pEm->Neck_flg = (NECK_FORWARD | NECK_SCE);
    }
  }
  pSce->Data += 22;
  return 1;
}

ulong Sce_key_ck(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;

  D0 = pSce->Data[1];
  D1 = *(ushort *)(pSce->Data + 2);
  pSce->Data += 4;
  if (G.Key & D1) {
    return D0;
  }
  return D0 ^ 1;
}

ulong Sce_trg_ck(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;

  D0 = pSce->Data[1];
  D1 = *(ushort *)(pSce->Data + 2);
  pSce->Data += 4;
  if (G.Key_trg & D1) {
    return D0;
  }
  return D0 ^ 1;
}

ulong Sce_bgm_control(SCE_TASK *pSce) {
  uchar *pData;

  pData = pSce->Data;
  Snd_bgm_ctr((uint)pData[1] << 0x1c | (uint)pData[2] << 0x18 | pData[3] << 0x10 |
              pData[4] << 8 | pData[5]);
  pSce->Data = pData + 6;
  return 1;
}

ulong Sce_bgmtbl_set(SCE_TASK *pSce) {
  ulong D0;
  ulong D1;
  ulong D2;

  D0 = *(ushort *)(pSce->Data + 2);
  D1 = *(ushort *)(pSce->Data + 4);
  D2 = *(ushort *)(pSce->Data + 6);
  Snd_bgm_tbl_set(D0 << 0x10 | D1 | D2);
  pSce->Data += 8;
  return 1;
}

ulong Sce_fade_set(SCE_TASK *pSce) {
  uchar *pData;
  short Add;
  ulong No;
  ulong Hi;
  ulong Mask;
  ushort D2;
  FADE *pF;
  RECT Rect;

  pData = pSce->Data;
  No = pData[1];
  Hi = pData[2];
  Mask = pData[3];
  D2 = *(ushort *)(pData + 4);
  Rect.x = 0;
  Rect.y = 0;
  Rect.w = 320;
  Rect.h = 240;
  Add = D2;
  Fade_set(No | Hi << 8, Add, Mask, 7);
  Fade_adjust(No, 0, 0, &Rect);
  pF = &Main.Fade[No];
  if (Add) {
    if (Add <= 0) {
      pF->Kido = D2 + 0x8000;
    } else {
      pF->Kido = 0;
    }
  }
  pSce->Data = pData + 6;
  return 1;
}

ulong Sce_fade_adjust(SCE_TASK *pSce) {
  uchar *pData;

  pData = pSce->Data;
  Fade_adjust(pData[1], *(short *)(pData + 2), 0, 0);
  pSce->Data = pData + 4;
  return 1;
}

ulong Xa_on(SCE_TASK *pSce) {
  Xa_play(pSce->Data[1], *(ushort *)(pSce->Data + 2));
  G.Status_flg |= STAT_XA_PLAY;
  pSce->Data += 4;
  return 1;
}

ulong Xa_vol(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  if (D0 < 0x80) {
    Cd_vol = D0;
  }
  pSce->Data += 2;
  return 1;
}

ulong Se_vol(SCE_TASK *pSce) {
  if (Sce.Se_vol == 0xff) {
    Sce.Se_vol = Volume_Se;
    Volume_Se = Volume_Se * pSce->Data[1] / 100;
  } else {
    Volume_Se = Sce.Se_vol;
    Sce.Se_vol = 0xff;
  }
  Snd_master_vol_apply(0);
  pSce->Data += 2;
  return 1;
}

ulong Sce_shake_on(SCE_TASK *pSce) {
  long X;
  long Y;

  X = (char)pSce->Data[1];
  Y = (char)pSce->Data[2];
  Vi_screen_set(View_tbl[View_no][0], View_tbl[View_no][1], View_tbl[View_no][2],
                View_tbl[View_no][3], View_tbl[View_no][4], View_tbl[View_no][5],
                View_tbl[View_no][6] - X, View_tbl[View_no][7] - X, View_tbl[View_no][8] - Y,
                View_tbl[View_no][9] - Y, 0, 0);
  pSce->Data += 3;
  return 1;
}

ulong Sce_line_start(SCE_TASK *pSce) {
  pSce->Data += 4;
  return 1;
}

ulong Sce_line_main(SCE_TASK *pSce) {
  pSce->Data += 6;
  return 1;
}

ulong Sce_line_end(SCE_TASK *pSce) {
  pSce->Data += 1;
  return 1;
}

ulong Mizu_div_set(SCE_TASK *pSce) {
  pSce->Data += 2;
  return 1;
}

ulong Keep_Item_ck(SCE_TASK *pSce) {
  ulong D0;

  D0 = pSce->Data[1];
  pSce->Data += 2;
  if (Search_item_id(D0) < 0) {
    return 0;
  }
  return 1;
}

ulong Sce_item_num_ck(SCE_TASK *pSce) {
  uchar *pData;
  ulong Num;
  ulong D0;

  pData = pSce->Data;
  if (St.Equip_item_no & ST_EQUIP_NONE) {
    Num = 0;
  } else {
    Num = G.Item_work[St.Equip_item_no].Num;
  }
  pSce->Data += 3;
  D0 = pData[2];
  switch (pData[1]) {
    case 0:
      return Num == D0;
    case 1:
      return Num > D0;
    case 2:
      return Num >= D0;
    case 3:
      return Num < D0;
    case 4:
      return Num <= D0;
    case 5:
      return Num != D0;
    case 6:
      return (Num & D0) != 0;
  }
  return 1;
}

ulong Sce_Item_lost(SCE_TASK *pSce) {
  long D0;

  D0 = Search_item_id(pSce->Data[1]);
  if (D0 >= 0) {
    G.Item_work[D0].Id = ITEM_NONE;
    G.Item_work[D0].Num = 0;
    G.Item_work[D0].Size = 0;
  }
  Sort_item();
  pSce->Data += 2;
  return 1;
}

ulong Sce_item_take(SCE_TASK *pSce) {
  uchar *pData;
  long no;

  pData = pSce->Data;
  pSce->Data = pData + 3;
  no = Search_item_id(pData[1]);
  if (no < 0) {
    return 1;
  }
  G.Item_work[no].Num -= pData[2];
  if (!G.Item_work[no].Num) {
    G.Item_work[no].Id = ITEM_NONE;
    G.Item_work[no].Num = 0;
    G.Item_work[no].Size = 0;
  }
  Sort_item();
  return 1;
}

ulong Weapon_chg(SCE_TASK *pSce) {
  ulong Id;
  ENEMY_WORK *pEm;

  pEm = (ENEMY_WORK *)&G.Player;
  Id = pSce->Data[1];
  pEm->Type = (pEm->Type & 0xf000) | Id;
  if (Id) {
    St.Equip_item_no = Search_item_id(Id);
    St.Equip_item_id = Id;
  } else {
    St.Equip_item_no = ST_EQUIP_NONE;
    St.Equip_item_id = ITEM_NONE;
  }
  Weapon_cls(pEm);
  Pl_weapon_ch(pEm);
  Zbuf_clear_set();
  pSce->Data += 2;
  return 1;
}

ulong Sce_item_get(SCE_TASK *pSce) {
  ulong Id;

  Id = pSce->Data[1];
  G.pFree_work = (void *)(((ulong)G.pFree_work + 7) & ~7);
  File_read(Item_img_file[Id], G.pFree_work, 0, "ITP");
  Set_item(Id, pSce->Data[2], (ulong *)G.pFree_work);
  pSce->Data += 3;
  return 1;
}

ulong Kage_set(SCE_TASK *pSce) {
  KAGE_WORK *pKw;

  switch (pSce->Data[1]) {
    case 1:
      pKw = G.pEnemy[0]->pKage_work;
      break;
    case 2:
      pKw = G.pEnemy[1]->pKage_work;
      break;
    case 3:
      pKw = (KAGE_WORK *)G.pEnemy[(char)pSce->Data[2] + 2]->pKage_work;
      break;
  }
  if ((pSce->Data[3] | pSce->Data[4] << 8 | pSce->Data[5] << 16) == 0xbfbf10) {
    Kage_work9_color_set(pKw, G.Kage_rgb);
  } else {
    Kage_work9_color_set(pKw, pSce->Data[3] << 24 | pSce->Data[4] << 16 | pSce->Data[5] << 8);
  }
  pKw->Half_x = *(ushort *)(pSce->Data + 6);
  pKw->Half_z = *(ushort *)(pSce->Data + 8);
  pKw->Off_x = *(ushort *)(pSce->Data + 0xa);
  pKw->Off_z = *(ushort *)(pSce->Data + 0xc);
  pSce->Data += 0xe;
  return 1;
}

ulong Light_pos_set(SCE_TASK *pSce) {
  ushort *pPos_work;
  uchar *pData;

  pData = pSce->Data;
  pPos_work = G.pRoom->pLight[G.Cut_no].Pos[pData[2]];
  switch (pData[3]) {
    case 11:
      pPos_work[0] = *(ushort *)(pData + 4);
      break;
    case 12:
      pPos_work[1] = *(ushort *)(pData + 4);
      break;
    case 13:
      pPos_work[2] = *(ushort *)(pData + 4);
      break;
  }
  pSce->Data = pData + 6;
  return 1;
}

ulong Light_kido_set(SCE_TASK *pSce) {
  uchar *pData;

  pData = pSce->Data;
  G.pRoom->pLight[G.Cut_no].L[pData[1]] = *(ushort *)(pData + 2);
  pSce->Data = pData + 4;
  return 1;
}

ulong Light_color_set(SCE_TASK *pSce) {
  uchar *pData;
  uchar *pCol;

  pData = pSce->Data;
  pCol = G.pRoom->pLight[G.Cut_no].Col[pData[1]];
  pCol[0] = pData[2];
  pCol[1] = pData[3];
  pCol[2] = pData[4];
  pSce->Data = pData + 6;
  return 1;
}

ulong Light_pos_set2(SCE_TASK *pSce) {
  ushort *pPos_work;
  uchar *pData;

  pData = pSce->Data;
  pPos_work = G.pRoom->pLight[pData[1]].Pos[pData[2]];
  switch (pData[3]) {
    case 11:
      pPos_work[0] = *(ushort *)(pData + 4);
      break;
    case 12:
      pPos_work[1] = *(ushort *)(pData + 4);
      break;
    case 13:
      pPos_work[2] = *(ushort *)(pData + 4);
      break;
  }
  pSce->Data = pData + 6;
  return 1;
}

ulong Light_kido_set2(SCE_TASK *pSce) {
  uchar *pData;

  pData = pSce->Data;
  G.pRoom->pLight[pData[2]].L[pData[3]] = *(ushort *)(pData + 4);
  pSce->Data = pData + 6;
  return 1;
}

ulong Light_color_set2(SCE_TASK *pSce) {
  uchar *pData;
  uchar *pCol;

  pData = pSce->Data;
  pCol = G.pRoom->pLight[pData[1]].Col[pData[2]];
  pCol[0] = pData[3];
  pCol[1] = pData[4];
  pCol[2] = pData[5];
  pSce->Data = pData + 6;
  return 1;
}

ulong Sce_scr_move(SCE_TASK *pSce) {
  G.Scrl_y = *(short *)(pSce->Data + 2);
  pSce->Data += 4;
  return 1;
}

ulong Flr_set(SCE_TASK *pSce) {
  ushort *A0;
  ulong D0;
  ushort *pFlr;

  A0 = (ushort *)G.pRoom->pFloor;
  D0 = pSce->Data[1];
  if (D0 < *A0) {
    pFlr = A0 + D0 * 6;
    A0 = pFlr + 6;
    pFlr += 6;
    if (pSce->Data[2] == 1) {
      *A0 &= ~0x80;
    } else {
      *A0 |= 0x80;
    }
  }
  pSce->Data += 3;
  return 1;
}

ulong Movie_on(SCE_TASK *pSce) {
  Init_movie_work(pSce->Data[1]);
  pSce->Data += 2;
  return 1;
}

ulong Splc_ret(SCE_TASK *pSce) {
  ENEMY_WORK *pEm;
  GLOBAL *pG = &G;

  pEm = pSce->pWork;
  SET_ROUTINE(pEm, RT_MOVE, AIDA_MV_IDLE, 0, 0);
  pEm->pEnemy_neck = (ulong *)&G.Player;
  pEm->Neck_flg = 0;
  pEm->Type = (pEm->Type & ~(TYPE_SCE | TYPE_DIRECT)) | TYPE_PARTNER;
  pG->Status_flg |= STAT_SUB_PLAYER;
  pEm->Life = pG->Partner_life;
  pEm->Max_life = 200;
  if (pEm->Id == SPL_SHERRY || pEm->Id == SPL_SHERRY2) {
    SPL_FP(pEm)->Move_flg &= ~MOVEF_SEPARATED;
  }
  pSce->Data++;
  return 1;
}

ulong Splc_sce(SCE_TASK *pSce) {
  ENEMY_WORK *pEw;

  pEw = pSce->pWork;
  SET_ROUTINE(pEw, RT_SCE, 6, 0, 0);
  pEw->Neck_flg = (NECK_FORWARD | NECK_SCE);
  pEw->pEnemy_neck = &pEw->Be_flg;
  pEw->Type = (pEw->Type | TYPE_SCE | TYPE_DIRECT) & ~TYPE_PARTNER;
  G.Status_flg &= ~STAT_SUB_PLAYER;
  pEw->Life = -1;
  pEw->Max_life = -1;
  pSce->Data++;
  return 1;
}

ulong Sce_partner_life_set(SCE_TASK *pSce) {
  GLOBAL *pG;

  pG = &G;
  pG->Partner_poison = 0;
  pG->Partner_life = 200;
  pG->pEnemy[1]->Life = 200;
  pG->pEnemy[1]->Max_life = 200;
  pSce->Data++;
  return 1;
}

ulong Mirror_set(SCE_TASK *pSce) {
  G.Status_flg |= STAT_MIRROR;
  G.Mirror_flg = pSce->Data[1];
  G.Mirror_pos = *(short *)(pSce->Data + 2);
  G.Mirror_min = *(short *)(pSce->Data + 4);
  G.Mirror_max = *(short *)(pSce->Data + 6);
  pSce->Data += 8;
  return 1;
}

ulong Sce_parts_bomb(SCE_TASK *pSce) {
  ENEMY_WORK *pEm;
  uchar *pData;
  PARTS_W *pP_ptr;

  pData = pSce->Data;
  pEm = pSce->pWork;
  pP_ptr = pEm->pSin_parts_ptr + pData[2];
  pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_BURST : 0;
  pP_ptr->Poly_rgb = pData[3] | (pData[4] << 8) | (pData[5] << 16);
  BOMB_FP(pP_ptr)->Cnt0 = 0;
  BOMB_FP(pP_ptr)->V0_x = *(short *)(pData + 6);
  BOMB_FP(pP_ptr)->V0_z = *(short *)(pData + 8);
  BOMB_FP(pP_ptr)->Gxz = *(short *)(pData + 10);
  BOMB_FP(pP_ptr)->V0_y = *(short *)(pData + 12);
  BOMB_FP(pP_ptr)->G = *(short *)(pData + 14);
  pSce->Data += 16;
  return 1;
}

ulong Sce_parts_down(SCE_TASK *pSce) {
  ENEMY_WORK *pEm;
  uchar *pData;
  PARTS_W *pP_ptr;

  pData = pSce->Data;
  pEm = pSce->pWork;
  pP_ptr = pEm->pSin_parts_ptr + pData[1];
  pP_ptr->Be_flg |= (G.Option_flg & OPT_VIOLENCE_HIGH) ? PARTS_FLY_OFF : 0;
  pP_ptr->Timer3 = 0;
  pP_ptr->Old_x = *(short *)(pData + 2);
  pP_ptr->Old_z = *(short *)(pData + 4);
  pP_ptr->Old_y = *(short *)(pData + 6);
  pP_ptr->Timer1 = *(ushort *)(pData + 8);
  pP_ptr->Old_x2 = *(short *)(pData + 10);
  pP_ptr->Old_y2 = *(short *)(pData + 0xc);
  pP_ptr->Old_z2 = *(short *)(pData + 0xe);
  pSce->Data += 0x10;
  return 1;
}

ulong Col_chg_set(SCE_TASK *pSce) {
  CC_PARTS_WORK *pCcp;
  ulong D0;
  ulong i;
  uchar *pData;

  D0 = Cc_work.Ccol_no;
  for (i = 0; i < D0; i++) {
    pCcp = &Cc_work.Cc_parts[i];
    if ((ENEMY_WORK *)pCcp->pOm == pSce->pWork) {
      goto found;
    }
  }
  goto end;
found:
  pData = pSce->Data;
  pCcp->Cc_ctr = pData[1] | (pCcp->Cc_ctr & 0xc0);
  pCcp->Cc_cnt = pData[2];
  pCcp->Cc_wait = pData[3];
  pCcp->Cc_num = pData[4];
end:
  Col_chg_cnt = 1;
  pSce->Data += 5;
  return 1;
}

ulong Sce_pl_heal(SCE_TASK *pSce) {
  pSce->Data++;
  G.Player.Poison_timer = 0;
  G.Player.Poison_down = 0;
  G.Player.Life = G.Player.Max_life;
  return 1;
}

ulong Sce_status_set(SCE_TASK *pSce) {
  St.St_type = ST_TYPE_MAP_VIEW;
  Game.Doordemo_flg = DOORDEMO_REQ;
  Game.Stop_bak = G.Stop_flg;
  G.Status_flg |= STAT_STATUS_SCREEN;
  St.Map_view_no = pSce->Data[1];
  pSce->Data += 2;
  return 1;
}

ulong Sce_em_line_ck(SCE_TASK *pSce) {
  uchar *pData;
  VECTOR a;
  VECTOR b;
  ulong n1;
  ulong n2;

  pData = pSce->Data;
  n1 = pData[1];
  n2 = pData[2];
  a.vx = G.pEnemy[n1]->Pos_x;
  a.vy = G.pEnemy[n1]->Pos_y;
  a.vz = G.pEnemy[n1]->Pos_z;
  b.vx = G.pEnemy[n2]->Pos_x;
  b.vy = G.pEnemy[n2]->Pos_y;
  b.vz = G.pEnemy[n2]->Pos_z;
  pSce->Data += 6;
  return !Sca_ck_line(&a, &b, *(ushort *)(pData + 4), pData[3]);
}

ulong Sce_poison_ck(SCE_TASK *pSce) {
  pSce->Data++;
  return G.Player.Poison_timer != 0;
}

ulong Sce_poison_cure(SCE_TASK *pSce) {
  SET_ROUTINE(&G.Player, RT_MOVE, PL_MV_IDLE, 0, 0);
  pSce->Data++;
  G.Player.Poison_timer = 0;
  G.Player.Poison_down = 0;
  return 1;
}

ulong Sce_rumble_pulse(SCE_TASK *pSce) {
  Rumble_pulse(*(ushort *)(pSce->Data + 2), *(ushort *)(pSce->Data + 4));
  pSce->Data += 6;
  return 1;
}

ulong Sce_rumble_set(SCE_TASK *pSce) {
  Rumble_set(*(ushort *)(pSce->Data + 2), pSce->Data[1], *(ushort *)(pSce->Data + 4));
  pSce->Data += 6;
  return 1;
}

ulong Sce_rumble_ramp(SCE_TASK *pSce) {
  Rumble_ramp(*(ushort *)(pSce->Data + 4), pSce->Data[2], pSce->Data[3], *(ushort *)(pSce->Data + 6));
  pSce->Data += 8;
  return 1;
}
