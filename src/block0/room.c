#include "common/common.h"

void Set_stage(void) {
  extern uchar *pRoom_buf;

  Bs_tbl_clear();
  G.pFree_work_head = pRoom_buf;
  Task_sleep(1);
}

void Replace_rdt(void) {
  ulong Ofs_tbl;
  ulong nRbj;
  ulong nRbj_old;
  ulong Now_head;
  ulong Move_ofs;
  ulong Move_size;
  ulong i;
  GLOBAL *pG;

  pG = &G;
  if (!G.pRoom->pRbj) {
    return;
  }
  nRbj_old = G.pRoom->pRbj[1];
  Now_head = *(ulong *)((ulong)G.pRoom->pRbj + *G.pRoom->pRbj);
  i = 0;
  nRbj = 0;
  while (1) {
    if (i >= nRbj_old) {
      break;
    }
    Ofs_tbl = *(ulong *)((ulong)G.pRoom->pRbj + i * 8 + *G.pRoom->pRbj);
    if ((long)G.Rbj_set_flg >= 0) {
      if (Now_head != Ofs_tbl) {
        if (i == nRbj_old - 1) {
          Move_size = *G.pRoom->pRbj - Ofs_tbl;
        } else {
          Move_size = *(ulong *)((ulong)G.pRoom->pRbj + i * 8 + *G.pRoom->pRbj + 12) - Ofs_tbl;
        }
        Memcpy((void *)((ulong)G.pRoom->pRbj + Now_head), (void *)((ulong)G.pRoom->pRbj + Ofs_tbl), Move_size);
        Move_ofs = Ofs_tbl - Now_head;
        *(ulong *)((ulong)G.pRoom->pRbj + nRbj * 8 + *G.pRoom->pRbj) = *(ulong *)((ulong)G.pRoom->pRbj + i * 8 + *G.pRoom->pRbj) - Move_ofs;
        *(ulong *)(*G.pRoom->pRbj + ((ulong)G.pRoom->pRbj + nRbj * 8) + 4) = *(ulong *)(*G.pRoom->pRbj + ((ulong)G.pRoom->pRbj + i * 8) + 4) - Move_ofs;
      }
      if (i != nRbj_old - 1) {
        Now_head += *(ulong *)((ulong)G.pRoom->pRbj + i * 8 + *G.pRoom->pRbj + 8) - Ofs_tbl;
      } else {
        Now_head += *G.pRoom->pRbj - Ofs_tbl;
      }
      nRbj++;
    }
    G.Rbj_set_flg <<= 1;
    i++;
  }
  Memcpy((void *)((ulong)pG->pRoom->pRbj + Now_head), (void *)((ulong)pG->pRoom->pRbj + *pG->pRoom->pRbj), nRbj * 8);
  pG->pRoom->pRbj[0] = Now_head;
  pG->pRoom->pRbj[1] = nRbj;
  Snd_sys_pset();
}

void Em_init_move(void) {
  ENEMY_WORK *pEm;
  ENEMY_WORK **ppEm;
  ulong D0;
  ulong D1;
  ulong D2;

  if (G.Stop_flg & 0x20000000) {
    G.Stop_flg &= ~0x20000000;
    D2 = 1;
  } else {
    D2 = 0;
  }
  for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
    pEm = *ppEm;
    G.pEm = pEm;
    if (pEm->Be_flg & 1) {
      D0 = pEm->Type & 0x8000;
      pEm->Type &= 0x7fff;
      D1 = pEm->Timer0;
      G.Em_move_tbl[pEm->Id - 0x10](pEm);
      if (D1) {
        *(ulong *)&pEm->Routine_0 = (((D1 & 0xff00) - 0x100) << 8) | 0x04000000;
        pEm->Move_no = D1;
        pEm->Sce_flg = pEm->Timer1;
        G.Em_move_tbl[pEm->Id - 0x10](pEm);
      }
      pEm->Type |= D0;
    }
  }
  if (D2) {
    G.Stop_flg |= 0x20000000;
  }
}
