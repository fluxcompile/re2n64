#include "common/common.h"

ulong Swap32(ulong x); /* byte-swaps a word */
ushort Swap16(short x); /* byte-swaps a halfword */
void Esp_pos(ulong Flg);

void Esp_pos_calc(void);

void Esp_light_set(ulong a, ulong b, ulong c);

void Blood_color_conv(ushort *pDst, ushort *pSrc, ulong n, long d);

extern ulong Kage_rgb_tbl[2];

uchar *Esp_data_set0(uchar *pData, uchar *pTex, long Flg);

extern uchar Esp_core_list[];

void Esp_03();
void Esp_05();
void Esp_06();
void Esp_0a();
void Esp_0b();
void Esp_0c();
void Esp_0e();
void Esp_0f();
void Esp_11();
void Esp_13();
void Esp_16();
void Esp_18();
void Esp_19();
void Esp_1c();
void Esp_1d();
void Esp_20();
void Esp_22();
void Esp_24();
void Esp_28();
void Esp_2c();
void Esp_2d();
void Esp_2e();
void Esp_2f();
void Esp_30();
void Esp_31();
void Esp_33();
void Esp_35();
void Esp_36();
void Esp_38();
void Esp_39();
void Esp_3a();
void Esp_3d();
void Esp_3e();
void Esp_44();
void Esp_46();
void Esp_47();
void Esp_4b();
void Esp_4c();
void Esp_4e();
void Esp_4f();
void Esp_50();
void Esp_54();
void Esp_55();
void Esp_56();
void Esp_57();
void Esp_58();
void Esp_59();
void Esp_5a();
void Esp_5b();
void Esp_5c();
void Esp_5d();
void Esp_5e();
void Esp_5f();
void (*Esp_tblj[96])() = {
  dummy, Esp_01, Esp_02, Esp_03, Esp_04, Esp_05, Esp_06, Esp_07, Esp_08, Esp_09, Esp_0a, Esp_0b, Esp_0c, Esp_0d, Esp_0e,
  Esp_0f, Esp_10, Esp_11, Esp_12, Esp_13, Esp_14, Esp_15, Esp_16, Esp_17, Esp_18, Esp_19, Esp_1a, Esp_1b, Esp_1c,
  Esp_1d, Esp_1e, Esp_1f, Esp_20, Esp_21, Esp_22, Esp_23, Esp_24, Esp_25, Esp_26, Esp_27, Esp_28, Esp_29, Esp_2a,
  Esp_2b, Esp_2c, Esp_2d, Esp_2e, Esp_2f, Esp_30, Esp_31, Esp_32, Esp_33, Esp_34, Esp_35, Esp_36, Esp_37, Esp_38,
  Esp_39, Esp_3a, Esp_3b, Esp_3c, Esp_3d, Esp_3e, Esp_3f, Esp_40, Esp_41, Esp_42, Esp_43, Esp_44, Esp_45, Esp_46,
  Esp_47, Esp_48, Esp_49, Esp_4a, Esp_4b, Esp_4c, Esp_4d, Esp_4e, Esp_4f, Esp_50, Esp_51, Esp_52, Esp_53, Esp_54,
  Esp_55, Esp_56, Esp_57, Esp_58, Esp_59, Esp_5a, Esp_5b, Esp_5c, Esp_5d, Esp_5e, Esp_5f
};
ushort Esp_file_tbl[50] = {
  0x1E94, 0x1E95, 0x1E96, 0x1E97, 0x1E98, 0x1E99, 0x1E9A, 0x1E9B, 0x1E9C, 0x1E9D, 0x1E9E, 0x1E9F, 0x1EA0, 0x1EA1,
  0x1EA2, 0x1EA3, 0x1EA4, 0x1EA5, 0x1EA6, 0x1EA7, 0x1EA8, 0x1EA9, 0x1EAA, 0x1EAB, 0x1EAC, 0x1EAD, 0x1EAE, 0xFFFF,
  0x1EAF, 0x1EB0, 0x1EB1, 0x1EB2, 0x1EB3, 0x1EB4, 0x1EB5, 0x1EB6, 0x1EB7, 0xFFFF, 0x1EB8, 0x1EB9, 0x1EBA, 0x1EBB,
  0x1EBC, 0x1EBD, 0x1EBE, 0x1EBF, 0xFFFF, 0x1EC0, 0x1EC1, 0
};
ESP_WORK *pESP = 0;
uchar Espid[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
ulong *pEspdt[64] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
ulong *pEspmv[64] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

long Esp_init_C(void) {
  ulong D0;

  for (D0 = 96; D0 != 0;) {
    D0--;
    Esp[D0].Be_flg = 0;
  }
  for (D0 = 16; D0 != 0;) {
    D0--;
    Espid[D0] = 0xff;
  }
  for (D0 = 64; D0 != 0;) {
    D0--;
    pEspdt[D0] = (ulong *)-1;
    pEspmv[D0] = (ulong *)-1;
  }
  Esp_data_set0(Esp_core_list, pWork_buf->Esp_buf, 0);
  return 0;
}

uchar Esp_init_R(void) {
  ulong cnt0;
  ulong cnt1;

  for (cnt0 = 96; cnt0 != 0; ) {
    cnt0--;
    Esp[cnt0].Be_flg = 0;
  }
  cnt0 = 8;
  do {
    cnt1 = Espid[cnt0];
    if (cnt1 == 0xff) {
      cnt0 = 16;
    } else {
      pEspdt[cnt1] = (ulong *)-1;
      pEspmv[cnt1] = (ulong *)-1;
      Espid[cnt0] = 0xff;
      cnt0++;
    }
  } while (cnt0 < 16);
  if (G.pRoom->pEsp_hed) {
    if (*G.pRoom->pEsp_hed != 0xffffffff) {
      G.pFree_work = Esp_data_set0((uchar *)G.pRoom->pEsp_hed, G.pFree_work, 8);
    }
    Esp_data_set1(G.pRoom->pEsp_tim_end, G.pRoom->pEsp_tim);
    return 0;
  }
  return 0;
}

uchar *Esp_data_set0(uchar *ptr8, uchar *pFree, long type) {
  ulong D0;
  ulong D1;
  ushort id;
  ulong cnt0;
  ulong *addres;
  ulong Mask;
  ushort File;
  ushort Lo;

  cnt0 = 0;
  Mask = ~7;
  for (; cnt0 < 8;) {
    Espid[cnt0 + type] = ptr8[cnt0];
    id = Espid[cnt0 + type];
    if (id == 0xff) {
      goto end;
    }
    cnt0++;
    pFree = (uchar *)(((ulong)pFree + 7) & Mask);
    addres = (ulong *)pFree;
    pEspmv[id] = addres;
    File = Esp_file_tbl[id];
    pFree += File_read(File, addres, 1, "EFF");
    pEspdt[id] = addres;
    D0 = *addres;
    D0 = Swap32(D0);
    D1 = D0 >> 16;
    Lo = D0;
    D0 = Lo * 2;
    D0 += D1;
    D0 += 2;
    D0 *= 4;
    pEspmv[id] = (ulong *)((uchar *)addres + D0);
  }
  return (uchar *)(((ulong)pFree + 7) & Mask);
end:
  return pFree;
}

void Esp_data_set1(ulong *plong, ulong *ptr) {
  ulong D0;
  ulong D1;
  ulong *pU32;
  SPRITEGp *pSpgp;
  ulong Min;

  for (D0 = 0; D0 < 16; D0++) {
    if (D0 >= 8 && Espid[D0] == 0xff) {
      break;
    }
    pU32 = pEspdt[Espid[D0]];
    Min = 0x7fffffff;
    pSpgp = (SPRITEGp *)&pU32[(short)Swap16(*(short *)pU32) * 2 + 2];
    D1 = Swap32(*pU32) >> 16;
    do {
      D1--;
      if (pSpgp->V < Min) {
        Min = pSpgp->V;
      }
      pSpgp++;
    } while (D1);
    pSpgp = (SPRITEGp *)&pU32[(short)Swap16(*(short *)pU32) * 2 + 2];
    D1 = Swap32(*pU32) >> 16;
    do {
      pSpgp->V -= Min;
      pSpgp++;
    } while (--D1);
  }
}

long Esp_call(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec) {
  ushort *pU16;
  ulong *pAddr2;
  ulong *pAddr;
  ESP_WORK *pEsp;
  ulong wk;
  ulong b_wk;
  ulong cnt;
  ulong id;
  ulong tp;
  ulong nseq;
  ulong nmvgp;

  id = bit >> 24;
  if (!(G.Option_flg & OPT_VIOLENCE_MASK) &&
      (id == ESP_BLOOD || id == ESP_GORE || id == ESP_FLESH || id == ESP_G_BLOOD || id == ESP_BLOOD2)) {
    return;
  }
  tp = (uchar)(bit >> 16);
  wk = 96;
  pAddr = pEspmv[id];
  pAddr += (short)Swap16(((short *)pAddr)[tp & 7]);
  nmvgp = (short)Swap16(*(short *)pAddr);
  pAddr++;
  pU16 = (ushort *)pEspdt[id];
  nseq = (short)Swap16(*(short *)pU16) * 4 + 4;
  while (wk) {
    wk--;
    if (!Esp[wk].Be_flg) {
      pEsp = &Esp[wk];
      pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
      pEsp->Wk_no = 0;
      pEsp->Padd0 = 0;
      goto found;
    }
  }
  return -1;
found:
  *(ulong *)&pEsp->Id = Swap32((tp << 16) | id);
  *(ushort *)&pEsp->Anm_time = Swap16(((uchar *)pU16)[10]);
  pEsp->DirY = dir_y;
  *(ulong *)&pEsp->Mov_x = 0;
  *(ulong *)&pEsp->Mov_z = Swap32(Swap16(pU16[3]) << 16);
  b_wk = wk;
  if (svec) {
    *(ulong *)&pEsp->Hot_x = *(ulong *)&svec->vx;
    *(ulong *)&pEsp->Hot_z = *(ulong *)&svec->vz;
  } else {
    *(ulong *)&pEsp->Hot_x = 0;
    *(ulong *)&pEsp->Hot_z = 0;
  }
  pEsp->Clut = pU16[2] + (tp >> 3) * 64;
  *(ulong *)&pEsp->Pos_x = 0;
  pEsp->Pos_z = 0;
  pEsp->Mag = bit;
  *(ulong *)&pEsp->Old_x = 0;
  *(ulong *)&pEsp->Old_z = 0x100;
  *(ulong *)&pEsp->Cdir_x = 0;
  *(ulong *)&pEsp->Cdir_z = 0;
  *(MATRIX *)pEsp->m = *pmat;
  pEsp->pMat = pmat;
  pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
  pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
  pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 1);
  *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
  pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
  pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
  *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
  pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
  pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
  pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
  pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
  pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
  pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  for (nmvgp--; nmvgp != 0; nmvgp--) {
    while (wk) {
      wk--;
      if (!Esp[wk].Be_flg) {
        pEsp = &Esp[wk];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
        pEsp->Padd0 = 0;
        goto found2;
      }
    }
    return -2;
  found2:
    *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&Esp[b_wk].Be_flg;
    pEsp->Wk_no = b_wk;
    pAddr2 = pAddr;
    cnt = nmvgp;
    do {
      pAddr2 += (short)Swap16(*(short *)pAddr2) * 6 + 1;
    } while (--cnt);
    pAddr2++;
    pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
    *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
    pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
    pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
    *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
    pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
    pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
    pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
    pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
    pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
    pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  }
  return b_wk;
}

long Esp_call3D(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv) {
  ushort *pU16;
  ulong *pAddr2;
  ulong *pAddr;
  ESP_WORK *pEsp;
  ulong wk;
  ulong b_wk;
  ulong cnt;
  ulong id;
  ulong tp;
  ulong nseq;
  ulong nmvgp;

  id = bit >> 24;
  tp = (uchar)(bit >> 16);
  wk = 96;
  pAddr = pEspmv[id];
  pAddr += (short)Swap16(((short *)pAddr)[tp & 7]);
  nmvgp = (short)Swap16(*(short *)pAddr);
  pAddr++;
  pU16 = (ushort *)pEspdt[id];
  nseq = (short)Swap16(*(short *)pU16) * 4 + 4;
  while (wk) {
    wk--;
    if (!Esp[wk].Be_flg) {
      pEsp = &Esp[wk];
      pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
      pEsp->Wk_no = 0;
      pEsp->Padd0 = 0;
      goto found;
    }
  }
  return -1;
found:
  *(ulong *)&pEsp->Id = Swap32((tp << 16) | id);
  *(ushort *)&pEsp->Anm_time = Swap16(((uchar *)pU16)[10]);
  pEsp->DirY = dir_y;
  *(ulong *)&pEsp->Mov_x = 0;
  *(ulong *)&pEsp->Mov_z = Swap32(Swap16(pU16[3]) << 16);
  b_wk = wk;
  if (svec) {
    *(ulong *)&pEsp->Hot_x = *(ulong *)&svec->vx;
    *(ulong *)&pEsp->Hot_z = *(ulong *)&svec->vz;
  } else {
    *(ulong *)&pEsp->Hot_x = 0;
    *(ulong *)&pEsp->Hot_z = 0;
  }
  pEsp->Clut = pU16[2] + (tp >> 3) * 64;
  *(ulong *)&pEsp->Pos_x = 0;
  pEsp->Pos_z = 0;
  pEsp->Mag = bit;
  *(ulong *)&pEsp->Old_x = 0;
  *(ulong *)&pEsp->Old_z = 0x100;
  *(ulong *)&pEsp->Cdir_x = 0;
  *(ulong *)&pEsp->Cdir_z = 0;
  *(MATRIX *)pEsp->m = *pmat;
  pEsp->pMat = pmat;
  pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
  pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
  pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 1);
  *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
  pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
  pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
  *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
  pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
  pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
  pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
  pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
  pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
  pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  *(ulong *)&pEsp->Cdir_x = *(ulong *)&dsv->vx;
  pEsp->Cdir_z = dsv->vz;
  for (nmvgp--; nmvgp != 0; nmvgp--) {
    while (wk) {
      wk--;
      if (!Esp[wk].Be_flg) {
        pEsp = &Esp[wk];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
        pEsp->Padd0 = 0;
        goto found2;
      }
    }
    return -2;
  found2:
    *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&Esp[b_wk].Be_flg;
    pEsp->Wk_no = b_wk;
    pAddr2 = pAddr;
    cnt = nmvgp;
    do {
      pAddr2 += (short)Swap16(*(short *)pAddr2) * 6 + 1;
    } while (--cnt);
    pAddr2++;
    pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
    *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
    pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
    pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
    *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
    pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
    pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
    pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
    pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
    pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
    pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
    *(ulong *)&pEsp->Cdir_x = *(ulong *)&dsv->vx;
    pEsp->Cdir_z = dsv->vz;
  }
  return b_wk;
}

long Esp_call3D2(ulong bit, ulong dir_y_id2, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv) {
  ushort *pU16;
  ulong *pAddr2;
  ulong *pAddr;
  ESP_WORK *pEsp;
  ulong wk;
  ulong b_wk;
  ulong cnt;
  ulong id;
  ulong tp;
  ulong nseq;
  ulong nmvgp;

  id = bit >> 24;
  tp = (uchar)(bit >> 16);
  wk = 96;
  pAddr = pEspmv[id];
  pAddr += (short)Swap16(((short *)pAddr)[tp & 7]);
  nmvgp = (short)Swap16(*(short *)pAddr);
  pAddr++;
  pU16 = (ushort *)pEspdt[id];
  nseq = (short)Swap16(*(short *)pU16) * 4 + 4;
  while (wk) {
    wk--;
    if (!Esp[wk].Be_flg) {
      pEsp = &Esp[wk];
      pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
      pEsp->Wk_no = 0;
      pEsp->Padd0 = 0;
      goto found;
    }
  }
  return -1;
found:
  *(ulong *)&pEsp->Id = Swap32(id + (ushort)(dir_y_id2 << 8) + (tp << 16));
  *(ushort *)&pEsp->Anm_time = Swap16(((uchar *)pU16)[10]);
  pEsp->DirY = dir_y_id2 >> 16;
  *(ulong *)&pEsp->Mov_x = 0;
  *(ulong *)&pEsp->Mov_z = Swap32(Swap16(pU16[3]) << 16);
  b_wk = wk;
  if (svec) {
    *(ulong *)&pEsp->Hot_x = *(ulong *)&svec->vx;
    *(ulong *)&pEsp->Hot_z = *(ulong *)&svec->vz;
  } else {
    *(ulong *)&pEsp->Hot_x = 0;
    *(ulong *)&pEsp->Hot_z = 0;
  }
  pEsp->Clut = pU16[2] + (tp >> 3) * 64;
  *(ulong *)&pEsp->Pos_x = 0;
  pEsp->Pos_z = 0;
  pEsp->Mag = bit;
  *(ulong *)&pEsp->Old_x = 0;
  *(ulong *)&pEsp->Old_z = 0x100;
  *(ulong *)&pEsp->Cdir_x = 0;
  *(ulong *)&pEsp->Cdir_z = 0;
  *(MATRIX *)pEsp->m = *pmat;
  pEsp->pMat = pmat;
  pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
  pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
  pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 1);
  *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
  pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
  pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
  *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
  pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
  pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
  pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
  pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
  pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
  pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  *(ulong *)&pEsp->Cdir_x = *(ulong *)&dsv->vx;
  pEsp->Cdir_z = dsv->vz;
  for (nmvgp--; nmvgp != 0; nmvgp--) {
    while (wk) {
      wk--;
      if (!Esp[wk].Be_flg) {
        pEsp = &Esp[wk];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
        pEsp->Padd0 = 0;
        goto found2;
      }
    }
    return -2;
  found2:
    *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&Esp[b_wk].Be_flg;
    pEsp->Wk_no = b_wk;
    pAddr2 = pAddr;
    cnt = nmvgp;
    do {
      pAddr2 += (short)Swap16(*(short *)pAddr2) * 6 + 1;
    } while (--cnt);
    pAddr2++;
    pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
    *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
    pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
    pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
    *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
    pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
    pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
    pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
    pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
    pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
    pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
    *(ulong *)&pEsp->Cdir_x = *(ulong *)&dsv->vx;
    pEsp->Cdir_z = dsv->vz;
  }
  return b_wk;
}

long Esp_call2(ulong bit, ulong dir_y_id2, MATRIX *pmat, SVECTOR *svec) {
  ushort *pU16;
  ulong *pAddr2;
  ulong *pAddr;
  ESP_WORK *pEsp;
  ulong wk;
  ulong b_wk;
  ulong cont;
  ulong id;
  ulong tp;
  ulong nseq;
  ulong nmvgp;

  id = bit >> 24;
  tp = (uchar)(bit >> 16);
  wk = 96;
  pAddr = pEspmv[id];
  pAddr += (short)Swap16(((short *)pAddr)[tp & 7]);
  nmvgp = (short)Swap16(*(short *)pAddr);
  pAddr++;
  pU16 = (ushort *)pEspdt[id];
  nseq = (short)Swap16(*(short *)pU16) * 4 + 4;
  while (wk) {
    wk--;
    if (!Esp[wk].Be_flg) {
      pEsp = &Esp[wk];
      pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
      pEsp->Wk_no = 0;
      pEsp->Padd0 = 0;
      goto found;
    }
  }
  return -1;
found:
  *(ulong *)&pEsp->Id = Swap32(id + (ushort)(dir_y_id2 << 8) + (tp << 16));
  *(ushort *)&pEsp->Anm_time = Swap16(((uchar *)pU16)[10]);
  pEsp->DirY = dir_y_id2 >> 16;
  *(ulong *)&pEsp->Mov_x = 0;
  *(ulong *)&pEsp->Mov_z = Swap32(Swap16(pU16[3]) << 16);
  b_wk = wk;
  if (svec) {
    *(ulong *)&pEsp->Hot_x = *(ulong *)&svec->vx;
    *(ulong *)&pEsp->Hot_z = *(ulong *)&svec->vz;
  } else {
    *(ulong *)&pEsp->Hot_x = 0;
    *(ulong *)&pEsp->Hot_z = 0;
  }
  pEsp->Clut = pU16[2] + (tp >> 3) * 64;
  *(ulong *)&pEsp->Pos_x = 0;
  pEsp->Pos_z = 0;
  pEsp->Mag = bit;
  *(ulong *)&pEsp->Old_x = 0;
  *(ulong *)&pEsp->Old_z = 0x100;
  *(ulong *)&pEsp->Cdir_x = 0;
  *(ulong *)&pEsp->Cdir_z = 0;
  *(MATRIX *)pEsp->m = *pmat;
  pEsp->pMat = pmat;
  pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
  pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
  pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 1);
  *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
  pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
  pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
  *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
  pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
  pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
  pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
  pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
  pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
  pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  for (nmvgp--; nmvgp != 0; nmvgp--) {
    while (wk) {
      wk--;
      if (!Esp[wk].Be_flg) {
        pEsp = &Esp[wk];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
        pEsp->Padd0 = 0;
        goto found2;
      }
    }
    return -2;
  found2:
    *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&Esp[b_wk].Be_flg;
    pEsp->Wk_no = b_wk;
    pAddr2 = pAddr;
    cont = nmvgp;
    do {
      pAddr2 += *(ushort *)pAddr2 * 6 + 1;
    } while (--cont);
    pAddr2++;
    pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
    *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
    pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
    pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
    *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
    pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
    pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
    pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
    pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
    pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
    pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  }
  return b_wk;
}

long Esp_call3(ulong bit, short dir_y, MATRIX *pmat, SVECTOR *svec) {
  ushort *pU16;
  ulong *pAddr2;
  ulong *pAddr;
  ESP_WORK *pEsp;
  ulong wk;
  ulong b_wk;
  ulong cnt;
  ulong id;
  ulong tp;
  ulong nseq;
  ulong nmvgp;

  id = bit >> 24;
  tp = (uchar)(bit >> 16);
  wk = 96;
  pAddr = pEspmv[id];
  pAddr += (short)Swap16(((short *)pAddr)[tp & 7]);
  nmvgp = (short)Swap16(*(short *)pAddr);
  pAddr++;
  pU16 = (ushort *)pEspdt[id];
  nseq = (short)Swap16(*(short *)pU16) * 4 + 4;
  while (wk) {
    wk--;
    if (!Esp[wk].Be_flg) {
      pEsp = &Esp[wk];
      pEsp->Be_flg = ESPF_NEW;
      pEsp->Wk_no = 0;
      pEsp->Padd0 = 0;
      goto found;
    }
  }
  return -1;
found:
  *(ulong *)&pEsp->Id = Swap32((tp << 16) | id);
  *(ushort *)&pEsp->Anm_time = Swap16(((uchar *)pU16)[10]);
  pEsp->DirY = dir_y;
  *(ulong *)&pEsp->Mov_x = 0;
  *(ulong *)&pEsp->Mov_z = Swap32(Swap16(pU16[3]) << 16);
  b_wk = wk;
  if (svec) {
    *(ulong *)&pEsp->Hot_x = *(ulong *)&svec->vx;
    *(ulong *)&pEsp->Hot_z = *(ulong *)&svec->vz;
  } else {
    *(ulong *)&pEsp->Hot_x = 0;
    *(ulong *)&pEsp->Hot_z = 0;
  }
  pEsp->Clut = pU16[2] + (tp >> 3) * 64;
  *(ulong *)&pEsp->Pos_x = 0;
  pEsp->Pos_z = 0;
  pEsp->Mag = bit;
  *(ulong *)&pEsp->Old_x = 0;
  *(ulong *)&pEsp->Old_z = 0x100;
  *(ulong *)&pEsp->Cdir_x = 0;
  *(ulong *)&pEsp->Cdir_z = 0;
  *(MATRIX *)pEsp->m = *pmat;
  pEsp->pMat = pmat;
  pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
  pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
  pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 1);
  *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
  pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
  pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
  *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
  pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
  pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
  pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
  pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
  pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
  pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  for (nmvgp--; nmvgp != 0; nmvgp--) {
    while (wk) {
      wk--;
      if (!Esp[wk].Be_flg) {
        pEsp = &Esp[wk];
        pEsp->Be_flg = ESPF_NEW;
        pEsp->Padd0 = 0;
        goto found2;
      }
    }
    return -2;
  found2:
    *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&Esp[b_wk].Be_flg;
    pEsp->Wk_no = b_wk;
    pAddr2 = pAddr;
    cnt = nmvgp;
    do {
      pAddr2 += (short)Swap16(*(short *)pAddr2) * 6 + 1;
    } while (--cnt);
    pAddr2++;
    pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
    *(ulong *)&pEsp->Routine0 = *(ulong *)&pEsp->pMoveseq->Routine0;
    pEsp->Transx = Swap16(pEsp->pMoveseq->Transx);
    pEsp->Transy = Swap16(pEsp->pMoveseq->Transy);
    *(ulong *)&pEsp->Add_x = *(ulong *)&pEsp->pMoveseq->Add_x;
    pEsp->Speed_x = Swap16(pEsp->pMoveseq->Speed_x);
    pEsp->Speed_y = Swap16(pEsp->pMoveseq->Speed_y);
    pEsp->Speed_z = Swap16(pEsp->pMoveseq->Speed_z);
    pEsp->Free3 = Swap16(pEsp->pMoveseq->Free3);
    pEsp->Free4 = Swap16(pEsp->pMoveseq->Free4);
    pEsp->Free5 = Swap16(pEsp->pMoveseq->Free5);
  }
  return b_wk;
}

uchar Esp_kill(uchar id, uchar tp, MATRIX *pmat) {
  ulong wk_no;
  ESP_WORK *pEsp;

  if (pmat) {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat) {
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
      }
    }
  } else {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp) {
        pEsp->Routine1 = 0;
        pEsp->Routine0 = 0;
        pEsp->Be_flg = 0;
      }
    }
  }
  return 0;
}

uchar Esp_kill2(ulong id2) {
  ESP_WORK *pEsp;
  ESP_WORK *pEsp_end;

  pEsp_end = &Esp[95];
  pEsp = pEsp_end - 96;
  do {
    pEsp++;
    if (pEsp->Id2 == id2) {
      pEsp->Routine1 = 0;
      pEsp->Routine0 = 0;
      pEsp->Be_flg = 0;
    }
  } while (pEsp != pEsp_end);
  return 0;
}

void Esp_die(void) {
  ulong flg;
  ESP_WORK *pEsp;
  ESP_WORK *pEsp_end;

  pEsp_end = &Esp[95];
  pEsp = pEsp_end - 96;
  do {
    pEsp++;
    flg = 1;
    if (!pEsp->Id) {
      flg = 0;
    } else if (pEsp->Id == ESP_FIRE) {
      if (pEsp->Type == 2) {
        flg = 0;
      }
      if (pEsp->Type == 3) {
        flg = 0;
      }
    }
    if (flg) {
      pEsp->Routine1 = 0;
      pEsp->Routine0 = 0;
      pEsp->Be_flg = 0;
    }
  } while (pEsp != pEsp_end);
}

void Esp_all_clr(void) {
  ESP_WORK *pEnd = &Esp[95];
  ESP_WORK *p = Esp - 1;

  do {
    p++;
    p->Routine1 = 0;
    p->Routine0 = 0;
    p->Be_flg = 0;
  } while (p != pEnd);
}

uchar Esp_ctrl(uchar id, uchar tp, ushort rtn, MATRIX *pmat) {
  ulong wk_no;
  ESP_WORK *pEsp;

  if (pmat) {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat) {
        pEsp->Routine0 = rtn;
      }
    }
  } else {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp) {
        pEsp->Routine0 = rtn;
      }
    }
  }
  return 0;
}

uchar Esp_ctrl2(ushort wk_no, ushort rtn) {
  Esp[wk_no].Routine0 = rtn;
  return 0;
}

uchar Esp_ctrl3(uchar id, uchar tp, ushort magx, ushort sinx, MATRIX *pmat) {
  ulong wk_no;
  ESP_WORK *pEsp;

  if (pmat) {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat) {
        pEsp->Transx = magx;
        pEsp->Free2 = sinx;
      }
    }
  } else {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp) {
        pEsp->Transx = magx;
        pEsp->Free2 = sinx;
      }
    }
  }
  return 0;
}

uchar Esp_ctrl4(uchar id, uchar tp, ushort magy, ushort siny, MATRIX *pmat) {
  ulong wk_no;
  ESP_WORK *pEsp;

  if (pmat) {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp && pEsp->pMat == pmat) {
        pEsp->Transy = magy;
        pEsp->Free3 = siny;
      }
    }
  } else {
    for (wk_no = 0; wk_no < 96; wk_no++) {
      pEsp = &Esp[wk_no];
      if (pEsp->Id == id && pEsp->Type == tp) {
        pEsp->Transy = magy;
        pEsp->Free3 = siny;
      }
    }
  }
  return 0;
}

void Esp_move(void) {
  ESP_WORK *pEsp_st;
  ESP_WORK *pEsp_ed;

  pEsp_st = Esp;
  pEsp_ed = &Esp[96];
  if (G.Stop_flg & STOP_ESP) {
    pESP = pEsp_st;
    do {
      if (pESP->Id == 26 || pESP->Id == 28 || pESP->Id == 40 || pESP->Id == 21 || pESP->Id == 22) {
        if (pESP->Be_flg & ESPF_ON) {
          if (pESP->Wk_no && !Esp[pESP->Wk_no].Be_flg) {
            pESP->Be_flg = pESP->Routine0 = pESP->Routine1 = 0;
          }
          Esp_tblj[pESP->Routine0]();
        }
      }
      pESP++;
    } while (pESP < pEsp_ed);
    pESP = pEsp_st;
    do {
      if (pESP->Id == 26 || pESP->Id == 28 || pESP->Id == 40 || pESP->Id == 21 || pESP->Id == 22) {
        if (pESP->Be_flg & ESPF_NEW) {
          pESP->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
          Esp_tblj[pESP->Routine0]();
        }
        if (pESP->Be_flg & ESPF_ON) {
          Esp_pos(0);
        }
      }
      pESP++;
    } while (pESP < pEsp_ed);
  } else {
    pESP = pEsp_st;
    do {
      if (pESP->Be_flg & ESPF_ON) {
        if (pESP->Wk_no && !Esp[pESP->Wk_no].Be_flg) {
          pESP->Be_flg = pESP->Routine0 = pESP->Routine1 = 0;
        }
        Esp_tblj[pESP->Routine0]();
      }
      pESP++;
    } while (pESP < pEsp_ed);
    pESP = pEsp_st;
    do {
      if (pESP->Be_flg & ESPF_NEW) {
        pESP->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
        Esp_tblj[pESP->Routine0]();
      }
      if (pESP->Be_flg & ESPF_ON) {
        Esp_pos(0);
      }
      pESP++;
    } while (pESP < pEsp_ed);
  }
}

void Esp_pos(ulong Flg) {
  SSEQUENCE *pAnm;

  if (Flg) {
    Esp_tblj[pESP->Routine0]();
  }
  if ((*(ulong *)&pESP->Id & 0xff00ff00) == 0x4001d00) {
    Esp_light_set(0xff, 0xff, 200);
  }
  Esp_pos_calc();
  Esp_tblj[pESP->Routine1]();
  if (pESP->Be_flg & ESPF_MOVE) {
    pESP->Mov_x += pESP->Speed_x;
    pESP->Mov_y += pESP->Speed_y;
    pESP->Mov_z += pESP->Speed_z;
    pESP->Speed_x += pESP->Add_x;
    pESP->Speed_y += pESP->Add_y;
    pESP->Speed_z += pESP->Add_z;
  }
  if (pESP->Be_flg & ESPF_ANIM) {
    if (!pESP->Anm_time) {
      pESP->Anm_cnt += pESP->Be_flg & ESPF_ANIM;
      pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
      if (!pAnm->Time) {
        if (!pAnm->pGp) {
          pESP->Be_flg = pESP->Routine0 = pESP->Routine1 = 0;
        }
      } else if (pAnm->Time == 0xff) {
        pESP->Anm_cnt = pAnm->pGp;
        pAnm = pESP->pAnmseq;
        pAnm += pESP->Anm_cnt;
      }
      pESP->Anm_time = pAnm->Time;
    }
    pESP->Anm_time--;
  }
}

void Esp_pos_calc(void) {
  MATRIX m;
  SVECTOR sv;
  VECTOR v;

  if (pESP->Be_flg & ESPF_FOLLOW) {
    *(MATRIX *)pESP->m = *pESP->pMat;
  }
  m = GsIDMATRIX;
  *(ulong *)&pESP->Old_x = *(ulong *)&pESP->Pos_x;
  pESP->Old_z = pESP->Pos_z;
  if (pESP->Be_flg & ESPF_LOCAL) {
    ApplyMatrix(&m, (SVECTOR *)&pESP->Mov_x, &v);
    sv.vx = v.vx + pESP->Hot_x;
    sv.vy = v.vy + pESP->Hot_y;
    sv.vz = v.vz + pESP->Hot_z;
    ApplyMatrix((MATRIX *)pESP->m, &sv, &v);
    pESP->Pos_x = pESP->t[0] + v.vx;
    pESP->Pos_y = pESP->t[1] + v.vy;
    pESP->Pos_z = pESP->t[2] + v.vz;
  } else {
    RotMatrixY(pESP->DirY, &m);
    ApplyMatrix(&m, (SVECTOR *)&pESP->Mov_x, &v);
    pESP->Pos_x = v.vx;
    pESP->Pos_y = v.vy;
    pESP->Pos_z = v.vz;
    ApplyMatrix((MATRIX *)pESP->m, (SVECTOR *)&pESP->Hot_x, &v);
    pESP->Pos_x += pESP->t[0] + v.vx;
    pESP->Pos_y += pESP->t[1] + v.vy;
    pESP->Pos_z += pESP->t[2] + v.vz;
  }
}

void Blood_color_conv(ushort *pDst, ushort *pSrc, ulong n, long d) {
  ushort c;
  ulong *pFmt;
  ulong Fmt;

  Fmt = *(ulong *)&G;
  pFmt = Kage_rgb_tbl;
  if (Fmt == pFmt[0]) {
    while (n) {
      pSrc--;
      pDst--;
      c = *pSrc;
      n--;
      *pDst = (c >> 10) | ((c << 10) & 0xf800) | (c & 0x7c1);
    }
    return;
  }
  if (Fmt == pFmt[1]) {
    while (n) {
      pSrc--;
      pDst--;
      c = *pSrc;
      n--;
      *pDst = (c >> 5) | ((c << 5) & 0x7c0) | (c & 0x3f);
    }
    return;
  }
  while (n) {
    pSrc--;
    pDst--;
    n--;
    *pDst = *pSrc;
  }
}

void memcpy16_rev(ushort *pDst, ushort *pSrc, ulong n, long d, long Type) {
  n >>= 1;
  pDst += n;
  pSrc += n;
  if (Type == 0 || Type == 8 || Type == 9 || Type == 0x1f || Type == 0x26) {
    Blood_color_conv(pDst, pSrc, n, d);
  } else if (n) {
    do {
      pSrc--;
      pDst--;
      *pDst = *pSrc;
    } while (--n);
  }
}
