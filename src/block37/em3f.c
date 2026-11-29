#include "common/common.h"
#include "block37/em3f.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em3f_routine_0[4])(ENEMY_WORK *pEm) = {Em3f_init, Em3f_main, Em3f_wait, Em3f_end};

void Em13f(ENEMY_WORK *pEm) {
  if (!(G.Stop_flg & STOP_ENEMY)) {
    Em3f_routine_0[pEm->Routine_0](pEm);
    if (pEm->Sce_free0 == EM3F_CUE_FOLDED) {
      SET_ROUTINE(pEm, EM3F_RT_END, 0, 0, 0);
      pEm->Sce_free0 = 0;
    }
  }
}

void Em3f_init(ENEMY_WORK *pEm) {
  SET_ROUTINE(pEm, EM3F_RT_WAIT, 0, 0, 0);
  SET_MOTION(pEm, EM3F_MOT_FOLD_IN, 0, 0, 0);
  Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
  pEm->Neck_no = 0;
  pEm->nOba = 0;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0, 0, (VECTOR *)&pEm->Pos_x);
  pEm->pKage_work->Be_flg = 0;
  pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
  pEm->Type |= TYPE_SCE;
}

void Em3f_main(ENEMY_WORK *pEm) {
  PARTS_W *pParts;

  switch (pEm->Routine_1) {
    case 0:
      SET_MOTION(pEm, EM3F_MOT_FOLD_IN, 0, 0, 0);
      pEm->Routine_1++;
    case 1:
      pParts = pEm->pSin_parts_ptr;
      if (pEm->Move_cnt < 10) {
        pParts[1].Pos_y += 11;
      }
      if (pEm->Move_cnt >= 10 && pEm->Move_cnt < 23) {
        pParts[1].Pos_y += 12;
      }
      if (pEm->Move_cnt >= 23 && pEm->Move_cnt < 30) {
        pParts[1].Pos_y += 11;
      }
      if (pEm->Move_cnt == 40) {
        pParts[2].Pos_y -= 12;
      }
      if (pEm->Move_cnt >= 41 && pEm->Move_cnt < 48) {
        pParts[2].Pos_y -= 13;
      }
      if (pEm->Move_cnt >= 47 && pEm->Move_cnt < 54) {
        pParts[4].Pos_y += 12;
        pParts[6].Pos_y += 12;
        pParts[8].Pos_y += 12;
        pParts[10].Pos_y += 12;
      }
      if (pEm->Move_cnt >= 54 && pEm->Move_cnt < 60) {
        pParts[4].Pos_y += 11;
        pParts[6].Pos_y += 11;
        pParts[8].Pos_y += 11;
        pParts[10].Pos_y += 11;
      }
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0)) {
        SET_ROUTINE(pEm, EM3F_RT_WAIT, 0, 0, 0);
      }
      break;
  }
}

void Em3f_wait(ENEMY_WORK *pEm) {
}

void Em3f_end(ENEMY_WORK *pEm) {
  PARTS_W *pParts;

  switch (pEm->Routine_1) {
    case 0:
      pParts = pEm->pSin_parts_ptr;
      SET_MOTION(pEm, EM3F_MOT_FOLD_IN, 59, 0, 0);
      pParts[1].Pos_y = 94;
      pParts[2].Pos_y = -103;
      pParts[4].Pos_y = 112;
      pParts[6].Pos_y = 112;
      pParts[8].Pos_y = 112;
      pParts[10].Pos_y = 112;
      pEm->Routine_1++;
    case 1:
      if (Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0)) {
        SET_ROUTINE(pEm, EM3F_RT_WAIT, 0, 0, 0);
      }
      break;
  }
}
