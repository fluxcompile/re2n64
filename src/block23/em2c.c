#include "common/common.h"
#include "block23/em2c.h"

void Em12c(ENEMY_WORK *pEm) {
  switch (pEm->Routine_0) {
    case 0:
      Em2c_Init(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
      break;
    case 1:
      Em2c_Move(pEm, (ulong)pEm->pKan_t_ptr, (ulong)pEm->pSeq_t_ptr);
      break;
  }
}

void Em2c_Init(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  SET_ROUTINE(pEm, RT_MOVE, EM2C_MV_WAIT, 0, 0);
  Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
  pEm->Damage_cnt = DAMAGE_LOCK;
  pEm->Be_flg |= (BE_NO_SHADOW | BE_NO_OMA | BE_NO_SCA | BE_NO_OBA);
  Kage_work_set((ulong *)&pEm->pKage_work, 0, 0, 0, (VECTOR *)&pEm->Pos_x);
  Em2c_Esp_set(pEm);
}

void Em2c_Move(ENEMY_WORK *pEm, ulong Kan, ulong Seq) {
  switch (pEm->Routine_1) {
    case 0:
      if (!pEm->Sce_free0) {
        break;
      }
      pEm->Routine_1++;
      SET_MOTION(pEm, 0, 0, 0, 0);
    case 1:
      pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_BLEND(1));
      break;
    case 2:
      break;
  }
}

void Em2c_Esp_set(ENEMY_WORK *pEm) {
  SVECTOR Sv;
  PARTS_W *pParts;

  pParts = pEm->pSin_parts_ptr;
  Sv.vx = 0;
  Sv.vy = 0;
  Sv.vz = 0;
  Esp_call(ESP_BIT(ESP_FIRE, 0x1, 0x1600), 0, &pParts[0].Workm, &Sv);
  Sv.vx = 0;
  Sv.vy = 500;
  Sv.vz = 0;
  Sv.vx = 0;
  Sv.vy = 200;
  Sv.vz = 0;
  Esp_call(ESP_BIT(ESP_FIRE, 0x1, 0x1600), 0, &pParts[1].Workm, &Sv);
  Sv.vx = 0;
  Sv.vy = 0;
  Sv.vz = -100;
  Esp_call(ESP_BIT(ESP_FIRE, 0x1, 0x1200), 0, &pParts[2].Workm, &Sv);
}
