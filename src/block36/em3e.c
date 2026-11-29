#include "common/common.h"
#include "block36/em3e.h"

ushort Em23_life = 240;
ushort Em23_life_easy = 240;
ushort Em2a_life[10] = {250, 450, 300, 300, 220, 300, 400, 300, 400, 350};
ushort Em2a_life_easy[10] = {180, 340, 220, 240, 175, 240, 310, 240, 310, 300};
ushort Em2b_life = 250;
ushort Em2b_life_easy = 200;
void (*Em3e_routine_0[4])(ENEMY_WORK *pEm, ulong Kan, ulong Seq) = {Em3e_init, Em3e_move, Em3e_wait, Em3e_sce};

void Em13e(ENEMY_WORK *pEm) {
  if (!(G.Stop_flg & STOP_ENEMY)) {
    Em3e_routine_0[pEm->Routine_0](pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
  }
}

void Em3e_init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SET_ROUTINE(pEm, EM3E_RT_WAIT, 0, 0, 0);
  SET_MOTION(pEm, EM3E_MOT_SLIDE_TO_2, 0, 0, 0);
  Joint_move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr, 0);
  pEm->Neck_no = 0;
  pEm->nOba = 0;
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0, 0, (VECTOR *)&pEm->Pos_x);
  pEm->pKage_work->Be_flg = 0;
  pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
  pEm->Type |= TYPE_SCE;
  pEm->Free[0] = 0;
  pEm->Free[1] = 0;
  pEm->Free[2] = 0;
  pEm->Free[3] = 0;
  pEm->Free[4] = 0;
  pEm->Free[5] = 0;
  pEm->Free[6] = 0;
  pEm->Free[7] = 0;
  pEm->Free[8] = 0;
  pEm->Free[9] = 0;
}

void Em3e_move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_1) {
    case EM3E_MV_PAIR:
      pEm->Free[1] = 1;
      SET_MOTION(pEm, EM3E_MOT_SLIDE_TO_2, 0, 7, 0);
      pEm->Free[0] = 0;
      pEm->Routine_1 = EM3E_MV_PAIR_FIRST;
      goto Start;
    case EM3E_MV_PAIR_BACK:
      pEm->Free[0] = 1;
      SET_MOTION(pEm, EM3E_MOT_SLIDE_TO_3, 0, 7, 0);
      pEm->Free[1] = 0;
      pEm->Routine_1 = EM3E_MV_PAIR_FIRST;
    case EM3E_MV_PAIR_FIRST:
    Start:
      if (!Joint_move(pEm, Kan, Seq, pEm->Free[0] << 16 | 0x200)) {
        break;
      }
      pEm->Routine_1 = EM3E_MV_PLAY;
      *(ulong *)&pEm->Move_no = (pEm->Free[1] << 24) + 0x700;
    case EM3E_MV_PLAY:
    Play:
      if (Joint_move(pEm, Kan, Seq, pEm->Free[0] << 16 | 0x200)) {
        pEm->Routine_0 = EM3E_RT_WAIT;
      }
      break;
    default:
      pEm->Free[0] = pEm->Routine_1;
      pEm->Free[0] &= 1;
      *(ulong *)&pEm->Move_no = ((pEm->Routine_1 >> 1) << 24) + 0x700;
      pEm->Routine_1 = EM3E_MV_PLAY;
      goto Play;
  }
}

void Em3e_wait(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}

void Em3e_sce(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
}
