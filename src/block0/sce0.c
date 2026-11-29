#include "common/common.h"
#include "block0/sce.h"

extern ulong (*Sce_jmp_tbl[])(SCE_TASK *pSce);

ulong Fb_width = 0x00000000;
long Fb_height = 0;
ulong D_801137F8[2] = {0, 0};
uchar em_se_tbl[148] = {
  3, 0, 5, 0, 6, 0, 36, 0, 46, 0, 47, 0, 12, 0, 13, 0, 14, 0, 51, 0, 15, 0, 16, 0, 18, 0, 19, 0, 48, 0, 50, 0, 20, 0,
  22, 0, 23, 0, 24, 0, 28, 0, 33, 0, 35, 0, 34, 0, 38, 0, 39, 0, 26, 0, 40, 0, 0, 29, 0, 30, 0, 31, 0, 32, 1, 2, 3, 4,
  3, 6, 3, 42, 3, 10, 3, 31, 3, 32, 4, 6, 5, 6, 5, 10, 5, 17, 5, 31, 5, 32, 6, 43, 6, 31, 6, 32, 7, 8, 7, 41, 9, 41, 9,
  11, 9, 45, 37, 31, 37, 32, 42, 43, 42, 44, 46, 32, 47, 32, 20, 21, 18, 32, 28, 32, 35, 31, 35, 32, 49, 40, 16, 31, 16,
  32, 22, 31, 22, 32, 23, 40, 19, 31, 19, 32, 255, 0, 0, 0
};

void Sce_test_init(void) {
  ulong i;
  SCE_TASK *pSce;

  pSce = Sce.Sce_task;
  for (i = SCE_TASK_MAX; i != 0;) {
    i--;
    pSce->Task_level = i;
    pSce->Status = 0;
    pSce->Sub_ctr = 0;
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
    pSce++;
  }
  Sce.Random_base = 0x138201c3;
}

void func_8006D0F8(void) {
}

void func_8006D100(ulong Code) {
}

ulong Em_kind_search(ulong Id) {
  ulong r;

  r = 0x10;
  if (Id == EM_ZOMBIE) {
    return r;
  }
  return 0x80;
}

void Sce_se_set(void) {
  SCENARIO *pS;
  uchar *A0;
  ulong i;
  ulong D0;
  ulong Flg;
  ENEMY_WORK **ppEm;
  ENEMY_WORK *pEm;
  SCENARIO *pS2;

  pS = &Sce;
  if (!pS->Se_tmp0 && !pS->Se_tmp1) {
  none:
    G.Em_se_set_no = 0xff;
    return;
  }
  Flg = 0;
  A0 = em_se_tbl;
  D0 = pS->Se_tmp0;
  for (i = 0; *A0 != 0xff; i++) {
    pS2 = &Sce;
    if (*A0 == D0 && (pS2->Se_tmp1 == 0 || pS2->Se_tmp1 == A0[1])) {
      goto found;
    }
    if (A0[1] == D0 && (pS2->Se_tmp1 == 0 || pS2->Se_tmp1 == *A0)) {
      goto found2;
    }
    A0 += 2;
  }
  goto none;
found2:
  Flg = 1;
found:
  G.Em_se_set_no = i;
  for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
    pEm = *ppEm;
    if (pEm->Be_flg & BE_ACTIVE) {
      if (pEm->Se_type == Sce.Se_tmp0) {
        if (Flg == 1) {
          pEm->Be_flg |= BE_SE_ALT;
        }
      } else if (pEm->Se_type == Sce.Se_tmp1) {
        if (!Flg) {
          pEm->Be_flg |= BE_SE_ALT;
        }
      }
    }
  }
}

void Sce_rnd_set(void) {
  ulong D0;
  ulong D1;

  D0 = Sce.Random_base << 1;
  D1 = Sce.Random_base + (D0 >> 0x10) & 0xffff;
  D1 += D0 & 0xffff0000;
  Sce.Random_base = D1;
  G.Sce_random = D1;
}

void Sce_model_init(void) {
  ulong i;
  GLOBAL *pG;
  OBJ_MODEL_WORK *pOm;

  pG = &G;
  G.pOld_tim = 0;
  G.pOld_tmd = 0;
  pOm = pG->Ob_model;
  for (i = 32; i != 0; i--) {
    pOm->Be_flg = 0;
    pOm->Free0 = 0;
    pOm++;
  }
  i = pG->pRoom->nOmodel;
  if (i) {
    do {
    } while (--i);
  }
}

void Sce_work_clr(void) {
  G.F_atari = -1;
  G.U_atari = -1;
  G.Use_id = -1;
  G.Get_id = -1;
  G.Room_flg[1] = 0;
  G.Use_flg[0] = 0;
  G.Use_flg[1] = 0;
  G.Use_flg[2] = 0;
  G.Use_flg[3] = 0;
  Sce.Mizu_div_ctr = 0;
}

void Sce_work_clr_at(void) {
  ENEMY_WORK **ppEw;
  OBJ_MODEL_WORK *pOm;
  OBJ_MODEL_WORK *pOm2;

  *(ushort *)&G.Player.At_obj_no = 0xffff;
  for (ppEw = &G.pEnemy[2]; ppEw != G.ppEnemy_end; ppEw++) {
    if ((*ppEw)->Be_flg & BE_ACTIVE) {
      *(ushort *)&(*ppEw)->At_obj_no = 0xffff;
    }
  }
  pOm = G.Ob_model;
  pOm2 = &G.Ob_model[G.pRoom->nOmodel];
  while (pOm < pOm2) {
    if (pOm->Be_flg & BE_ACTIVE) {
      *(ushort *)&pOm->At_obj_no = 0xffff;
    }
    pOm++;
  }
}

void Sce_work_clr_set(void) {
  ulong i;
  GLOBAL *pG;
  ulong *A0;
  SCE_TASK *pSce;

  pG = &G;
  pSce = Sce.Sce_task;
  for (i = 0; i < SCE_TASK_NUM; i++) {
    pSce->Task_level = i;
    pSce->Status = 0;
    pSce->Sub_ctr = 0;
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
    pSce++;
  }
  Sce_aot_init();
  pG->Room_flg[0] = 0;
  Sce.Mizu_div_max = 0;
  Sce.Mizu_div_ctr = 0;
  Sce.Rbj_reset_flg = 0;
  Cd_vol = 120;
  G.Status_flg &= ~0x800;
  G.Status_flg &= ~0x400;
  pG->Room_enemy_flg = 0;
  pG->Room_player_flg = 0;
  pG->Def_em_set = -1;
  A0 = G.Pri_be_flg[0];
  i = 64;
  pG->Def_aot_set = -1;
  Sce.C_id = 0xff;
  Sce.C_model_type = 0xff;
  Sce.C_kind = 0xff;
  Sce.Se_tmp0 = 0;
  Sce.Se_tmp1 = 0;
  Sce.Se_vol = 0xff;
  Sce.pC_em = G.pEnemy[2];
  do {
    *A0++ = -1;
  } while (--i);
  if (G.Player.Be_flg & BE_NO_SHADOW) {
    G.Player.Be_flg &= ~BE_NO_SHADOW;
  }
  G.Player.Type &= 0xfff;
}

void Sce_aot_init(void) {
  ulong i;
  ulong *pAot;

  pAot = (ulong *)G.Sce_aot;
  for (i = 0x20; i != 0; i--) {
    *pAot++ = 0;
  }
  G.nSce_aot = 0;
}

void Event_init(SCE_TASK *pSce, ulong Evt_no) {
  uchar *pScd;
  ulong D0;

  pScd = Sce.pCScd;
  D0 = ((ushort *)pScd)[Evt_no];
  pSce->Status = 1;
  pSce->pS_SP = pSce->Stack[pSce->Sub_ctr];
  pSce->Routine0 = 0;
  pSce->Ifel_ctr[0] = -1;
  pSce->Loop_ctr[0] = -1;
  pSce->Data = pScd + D0;
}

void Event_exec(ulong Task_level, ulong Evt_no) {
  ulong *pSpd;
  ulong i;
  SCENARIO *pSce;
  SCE_TASK *pTask;

  pSce = &Sce;
  if (Sce.Type == SCE_TYPE_ROOM) {
    if (Task_level >= SCE_TASK_NUM) {
      Task_level = SCE_TASK_FREE;
      pTask = &pSce->Sce_task[SCE_TASK_FREE];
      if (pTask->Status) {
        for (;;) {
          if (Task_level == SCE_TASK_NUM - 1) {
            goto set;
          }
          Task_level++;
          if (Task_level >= SCE_TASK_NUM) {
            return;
          }
          pTask++;
          if (!pTask->Status) {
            goto set;
          }
        }
      }
    }
  } else if (Task_level >= SCE_TASK_MAX) {
    Task_level = SCE_TASK_DOOR;
    pTask = &pSce->Sce_task[SCE_TASK_DOOR];
    if (pTask->Status) {
      for (;;) {
        if (Task_level == SCE_TASK_MAX - 1) {
          goto set;
        }
        Task_level++;
        if (Task_level >= SCE_TASK_MAX) {
          return;
        }
        pTask++;
        if (!pTask->Status) {
          goto set;
        }
      }
    }
  }
set:
  pTask = &pSce->Sce_task[Task_level];
  pTask->Sub_ctr = 0;
  pSpd = (ulong *)&pTask->Spd_x;
  for (i = 6; i != 0; i--) {
    *pSpd++ = 0;
  }
  Event_init(pTask, Evt_no);
}

void Sce_col_chg_init(void) {
  ulong D0;
  ulong i;
  CC_PARTS_WORK *pCc;

  D0 = Cc_work.Ccol_no;
  for (i = 0; i < D0; i++) {
    pCc = &Cc_work.Cc_parts[i];
    if (pCc->Cc_ctr & 0x80) {
      Col_chg_init(i, pCc);
    } else if (pCc->Cc_ctr & 0x40) {
      Tex_chg_init(i, pCc);
    }
  }
}

void Sce_mirror_init(void) {
}

void Sce_kirakira_set(void) {
  ulong Cnt;
  ulong i;
  ulong D1;
  SVECTOR Svec;
  OBJ_MODEL_WORK *pOm;

  Cnt = G.pRoom->nOmodel;
  for (i = 0; i < Cnt; ) {
    pOm = &G.Ob_model[i];
    i++;
    if (!(pOm->Be_flg & BE_ACTIVE)) {
      continue;
    }
    D1 = pOm->Free0;
    if (!(pOm->Free0 & 0x80)) {
      continue;
    }
    D1 = (D1 & 0x60) >> 5;
    Svec.vx = 0;
    Svec.vy = -90;
    Svec.vz = 0;
    if (!D1) {
      D1 = 1;
    }
    Esp_call(ESP_BIT(ESP_FIRE, D1 * 8 + 7, 0x2800), 0, (MATRIX *)pOm->M, &Svec);
  }
}

void Sce_bow_gas_fade(void) {
  if (G.Status_flg & STAT_BOW_GAS) {
    Fade_set(0x102, -0x8000, 2, 7);
    Fade_adjust(2, 0x1800, 0, 0);
  }
}

void Sce_scheduler_set(void) {
  Sce_rnd_set();
  Sce_work_clr();
  Sce_work_clr_set();
  Sce.Type = SCE_TYPE_ROOM;
  Sce.pCScd = (uchar *)G.pRoom->pScdx;
  Event_exec(0, 0);
  Sce.pCScd = G.pRoom->pScd;
  Event_exec(1, 0);
  Sce_scheduler_main();
  Sce_se_set();
  Sce_col_chg_init();
  Sce_mirror_init();
  Sce_kirakira_set();
}

void Sce_scheduler(void) {
  Sce_bow_gas_fade();
  if ((G.Stop_flg & STOP_SCE) == 0) {
    Sce_rnd_set();
    Sce.Type = SCE_TYPE_ROOM;
    Sce.pCScd = G.pRoom->pScd;
    Event_exec(0, 1);
    Sce_scheduler_main();
  }
}

void Sce_scheduler_main(void) {
  ulong D0;
  ulong Level;
  SCE_TASK *pSce;

  for (Level = 0; Level < SCE_TASK_NUM; Level++) {
    pSce = &Sce.Sce_task[Level];
    if (!pSce->Status) {
      continue;
    }
  loop:
    func_8006D100(*pSce->Data);
    D0 = Sce_jmp_tbl[*pSce->Data](pSce);
    if (D0 == 1) {
      goto loop;
    }
    if (D0 != 2 && pSce->Ifel_ctr[pSce->Sub_ctr] >= 0) {
      pSce->Data = (uchar *)*--pSce->pS_SP;
      pSce->Ifel_ctr[pSce->Sub_ctr]--;
      goto loop;
    }
  }
  Sce_work_clr();
  Sce_work_clr_at();
}
