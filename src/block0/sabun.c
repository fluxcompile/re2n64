#include "common/common.h"

void Sa_pos_set(ENEMY_WORK *pEm, short *pPos);
void Sa_morph_blend(ENEMY_WORK *pEm, short *pPos, long Rate2, long Rate);

long Sabun_none_flg = 0;
ulong D_80112564[87] = {
  0x00000000, 0x00000000, 0x00000000, 0x14104630,
  0x14104630, 0x3C303230, 0x3C304130, 0x3C304130,
  0x1E100000, 0x00000000, 0x00003230, 0x4B304630,
  0x4B304630, 0x4B304630, 0x4B304630, 0x4B304630,
  0x4B304630, 0x4B304B30, 0x46303230, 0x19103730,
  0x19103730, 0x37302330, 0x37303730, 0x37303730,
  0x19100000, 0x00000000, 0x00002330, 0x46304130,
  0x46304130, 0x46304130, 0x46304130, 0x46304130,
  0x46304130, 0x46304630, 0x37302330, 0x00200058,
  0x00200058, 0x00580050, 0x00580058, 0x00580058,
  0x00200000, 0x00000000, 0x00000050, 0x00600060,
  0x00600060, 0x00600060, 0x00600060, 0x00600060,
  0x00600060, 0x00600060, 0x00580050, 0x0A082D30,
  0x0A082D30, 0x28301E28, 0x28302828, 0x28282828,
  0x0A080000, 0x00000000, 0x00001E28, 0x28302D30,
  0x28302D30, 0x28302D30, 0x28302D30, 0x28302D30,
  0x28302D30, 0x28302830, 0x2D301E28, 0x1E1EDC48,
  0x1E1EDC48, 0xBE487840, 0xBE48AA48, 0xA03CAA48,
  0x1E1E0000, 0x00000000, 0x00007840, 0xC848D248,
  0xC848D248, 0xC848D248, 0xC848D248, 0xC848D248,
  0xC848D248, 0xC848C848, 0xDC487840, 0x08110C12,
  0x0D0F0E13, 0x09140A15, 0x0B160000
};

void Sa_pos_set(ENEMY_WORK *pEm, short *pPos) {
  long *pHead;
  long *pList;
  ushort *pIdx;
  uchar *pData;
  long *pGroup;
  uchar *pTbl[10];
  long i;
  long x;
  long y;
  long z;
  ulong n;
  short *p;

  pHead = (long *)pEm->Gw.pPacket;
  pData = (uchar *)pHead[3];
  if (!pData) {
    return;
  }
  pIdx = (ushort *)pData;
  pList = (long *)pIdx;
  pGroup = (long *)pHead[1];
  for (i = 0; i < pHead[0]; i++) {
    pTbl[i] = (uchar *)*pGroup;
    pGroup += 4;
  }
  for (; i < 10; i++) {
    pTbl[i] = 0;
  }
  i = *pList++;
  pIdx += i * 2 + 2;
  do {
    x = *pPos++;
    y = *pPos++;
    z = *pPos++;
    n = *(ushort *)pList++;
    while (1) {
      ushort g;
      ushort k;

      if ((ushort)n-- == 0) break;
      g = *pIdx++;
      k = *pIdx++;
      p = (short *)(pTbl[g] + k * 16);
      p[0] = x;
      p[1] = y;
      p[2] = z;
    }
  } while (--i);
}

void Sa_morph_blend(ENEMY_WORK *pEm, short *pPos, long Rate2, long Rate) {
  long *pHead;
  long *pList;
  ushort *pIdx;
  uchar *pData;
  long *pGroup;
  uchar *pTbl[10];
  long i;
  long x;
  long y;
  long z;
  ulong n;
  short *p;

  pHead = (long *)pEm->Gw.pPacket;
  pData = (uchar *)pHead[3];
  if (!pData) {
    return;
  }
  pIdx = (ushort *)pData;
  pList = (long *)pIdx;
  pGroup = (long *)pHead[1];
  for (i = 0; i < pHead[0]; i++) {
    pTbl[i] = (uchar *)*pGroup;
    pGroup += 4;
  }
  for (; i < 10; i++) {
    pTbl[i] = 0;
  }
  i = *pList++;
  pIdx += i * 2 + 2;
  do {
    x = *pPos++ * Rate;
    y = *pPos++ * Rate;
    z = *pPos++ * Rate;
    n = *(ushort *)pList;
    pList++;
    if (n) {
      ushort g;
      ushort k;

      g = *pIdx++;
      k = *pIdx++;
      p = (short *)(pTbl[g] + k * 16);
      p[0] = p[0] * Rate2 + x >> 12;
      p[1] = p[1] * Rate2 + y >> 12;
      p[2] = p[2] * Rate2 + z >> 12;
      n--;
    }
    for (;;) {
      ushort g;
      ushort k;
      short *q;

      if ((ushort)n-- == 0) break;
      g = *pIdx++;
      k = *pIdx++;
      q = (short *)(pTbl[g] + k * 16);
      q[0] = p[0];
      q[1] = p[1];
      q += 2;
      do {
      } while (0);
      *q = p[2];
    }
  } while (--i);
}

void Sa_dat_set(ENEMY_WORK *pEm, ulong *pSa) {
  ulong i;
  ulong j;
  ulong k;
  ulong *pBit;
  PARTS_W *pP_ptr;
  ushort *p0;
  ushort *p1;
  ulong n;

  pEm->pSa_dat = pSa;
  pBit = pSa;
  if (pBit && *pBit) {
    j = 0;
    pSa += 3;
    pP_ptr = pEm->pSin_parts_ptr;
    i = ((ulong *)pEm->Gw.pTmd)[1];
    do {
      pP_ptr->pSa_dat_head = 0;
      if (*pBit & (1 << j)) {
        pP_ptr->pSa_dat_head = (SA_HEAD *)pSa;
        n = pSa[2];
        p0 = (ushort *)(pSa + 3);
        p1 = (ushort *)pSa + 7;
        k = n;
        for (;;) {
          ushort a;
          ushort c;

          if (--k == -1) {
            break;
          }
          a = *p1;
          c = *p0;
          *p0 = a;
          *p1 = c;
          p1 += 2;
          p0 += 2;
        }
        pSa += n + 3;
      }
      pP_ptr++;
      i--;
      j++;
    } while (i);
  }
}

void Sa_parts_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  long i;
  long k;
  long j;
  long P0;
  long P1;
  long Data_byte;
  long Data_byte1;
  PARTS_W *pO;
  PARTS_W *pP;
  SVECTOR SA_sv0;
  short *S_dat0;
  short *S_dat_or;
  short *S_dat2;
  short *S_dat3;
  short *S;
  ulong *ko_link_ptr;
  ulong *link_ptr;
  ulong Max_parts;
  uchar *kodata;
  uchar *pKo;
  uchar P_no;
  ulong Sabun_num;
  ulong Sabun_no;
  ulong *pU;
  short *pRate;
  short sx;
  short sy;
  short sz;
  ulong *pSa_dat_head;
  ulong *pSa_dat;
  ulong v;

  Sabun_no = 1;
  if (!*(long *)(pP_ptr->pModel + 0xc)) {
    if (!Sabun_none_flg) {
      Sabun_none_flg = 1;
    }
    return;
  }
  pSa_dat_head = (ulong *)pP_ptr->pSa_dat_head;
  pSa_dat = pEm->pSa_dat;
  S_dat_or = S_dat0 = (short *)(pSa_dat_head[0] + (ulong)pSa_dat);
  Sa_pos_set(pP_ptr, S_dat0);
  Sabun_num = ((ushort *)pSa_dat_head)[5];
  Data_byte = pSa_dat_head[1] >> 1;
  pO = pEm->pSin_parts_ptr;
  ko_link_ptr = (ulong *)((uchar *)pEm->pKan_t_ptr + (((ushort *)pEm->pKan_t_ptr)[1] & 0xfffc));
  link_ptr = ko_link_ptr + pP_ptr->Parts_no;
  pKo = kodata = (uchar *)ko_link_ptr + (*link_ptr >> 16);
  S_dat2 = (short *)(pSa_dat[1] + (ulong)pSa_dat);
  Max_parts = ((ushort *)pEm->pKan_t_ptr)[3];
  P_no = pP_ptr->Parts_no;
  if (P_no < Max_parts) {
    j = i = *link_ptr & 0xffff;
    while (--i != -1) {
      k = *(uchar *)((ulong)kodata ^ 3);
      pP = &pO[k];
      pP->Pos_x = S_dat2[k * 3];
      pP->Pos_y = S_dat2[k * 3 + 1];
      pP->Pos_z = S_dat2[k * 3 + 2];
      kodata++;
    }
  }
  Data_byte1 = pSa_dat[2];
  do {
    v = Sabun_no << 2;
    pU = (ulong *)(v + (ulong)pSa_dat_head);
    pRate = (short *)(pU + 2);
    P1 = *pRate;
    P0 = 0x1000 - P1;
    if (P1) {
      S_dat0 = S_dat_or + Sabun_no * Data_byte;
      Sa_morph_blend(pP_ptr, S_dat0, P0, P1);
      if (P_no + 1 <= Max_parts) {
        kodata = pKo;
        S_dat3 = (short *)((uchar *)S_dat2 + Data_byte1 * pRate[1]);
        i = j;
        while (1) {
          if (--i == -1) {
            break;
          }
          k = *(uchar *)((ulong)kodata ^ 3);
          pP = &pO[k];
          S = &S_dat3[k * 3];
          sx = *S++;
          sy = *S++;
          sz = *S;
          pP->Pos_x = pP->Pos_x * P0 + sx * P1 >> 12;
          pP->Pos_y = pP->Pos_y * P0 + sy * P1 >> 12;
          pP->Pos_z = pP->Pos_z * P0 + sz * P1 >> 12;
          kodata++;
        }
        Sabun_no++;
      } else {
        Sabun_no++;
      }
    } else {
      Sabun_no++;
    }
  } while (--Sabun_num);
}

void Sa_parts_offset_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
  long i;
  long P0;
  long P1;
  long Data_byte1;
  PARTS_W *pO;
  SVECTOR SA_sv0;
  short *S_dat2;
  short *S_dat3;
  short *S;
  ulong Max_parts;
  ulong Sabun_num;
  ulong Sabun_no;
  ulong h_no;
  short sx;
  short sy;
  short sz;
  ulong *pSa_dat_head;
  ulong *pSa_dat;
  ulong *pU;
  long k;

  pSa_dat = pEm->pSa_dat;
  Max_parts = ((ushort *)pEm->pKan_t_ptr)[3];
  pO = pEm->pSin_parts_ptr;
  S_dat2 = (short *)(pSa_dat[1] + (ulong)pSa_dat);
  Sabun_no = 1;
  pSa_dat_head = (ulong *)pP_ptr->pSa_dat_head;
  if (pP_ptr->Parts_no + 1 < Max_parts) {
    i = Max_parts - 1;
    pP_ptr = pO + 1;
    h_no = 1;
    while (--i != -1) {
      pP_ptr->Pos_x = S_dat2[h_no * 3];
      pP_ptr->Pos_y = S_dat2[h_no * 3 + 1];
      pP_ptr->Pos_z = S_dat2[h_no * 3 + 2];
      pP_ptr++;
      h_no++;
    }
  }
  Sabun_num = ((ushort *)pSa_dat_head)[5];
  Data_byte1 = pSa_dat[2];
  do {
    pU = &pSa_dat_head[Sabun_no];
    P1 = *(short *)&pU[2];
    P0 = 0x1000 - P1;
    S_dat3 = (short *)((uchar *)S_dat2 + Data_byte1 * ((short *)&pU[2])[1]);
    i = Max_parts - 1;
    pP_ptr = pO + 1;
    k = 3;
    while (1) {
      if (--i == -1) {
        break;
      }
      S = &S_dat3[k];
      sx = *S++;
      sy = *S++;
      sz = *S;
      pP_ptr->Pos_x = pP_ptr->Pos_x * P0 + sx * P1 >> 12;
      pP_ptr->Pos_y = pP_ptr->Pos_y * P0 + sy * P1 >> 12;
      pP_ptr->Pos_z = pP_ptr->Pos_z * P0 + sz * P1 >> 12;
      k += 3;
      pP_ptr++;
    }
    Sabun_no++;
  } while (--Sabun_num);
}

void Sa_parts_vtx_morph(ENEMY_WORK *pEm, void *p, long a2, ulong *pSa) {
  SVECTOR SA_sv0;
  short *S_dat0;
  short *pV;
  ulong Num;
  ulong Step;
  long i;
  long Rate;
  long Rate2;

  i = 1;
  pV = S_dat0 = (short *)(pSa[0] + (ulong)pEm->pSa_dat);
  Sa_pos_set(p, S_dat0);
  Num = ((ushort *)pSa)[5];
  Step = pSa[1] >> i;
  do {
    Rate = *(short *)&pSa[i + 2];
    Rate2 = 0x1000 - Rate;
    if (Rate) {
      S_dat0 = pV + i * Step;
      Sa_morph_blend(p, S_dat0, Rate2, Rate);
      i++;
    } else {
      i++;
    }
  } while (--Num);
}
