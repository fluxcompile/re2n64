#include "common/common.h"
#include "block0/sce.h"

ulong Sce_at_check(ENEMY_WORK *pEm, ulong attribute, ulong auto_flg);
extern ulong (*Sce_at_jump_tbl[])(void *);

ulong Hit_ck_box(VECTOR *p, void *q);
void Hikidashi_entrance(void);
void Item_box_entrance(void);

typedef struct {
  short Data0;
  short Data1;
  short Data2;
  uchar Om_no;
  uchar Free;
} SCE_ITEM_DATA;

void Key_lost(void);

ulong Sce_Damage(void *pAot);
ulong Sce_Door(void *pAot);
ulong Sce_Hikidashi(void *pAot);
ulong Sce_Item(SCE_ITEM_DATA *pAot);
ulong Sce_Itembox(void *pAot);
ulong Sce_Normal(void *pAot);
ulong Sce_Windows(void *pAot);

ulong (*Sce_at_jump_tbl[15])(void *) = {
  Nothing, Sce_Door, Sce_Item, Sce_Normal, Sce_Message, Sce_Event, Sce_Flg_chg, Sce_Water, Sce_Move, Sce_Save,
  Sce_Itembox, Sce_Damage, Sce_Status, Sce_Hikidashi, Sce_Windows
};
SCE_AOT *pCAot = 0;
unsigned long Old_Fatari = 0;
unsigned long Old_Uatari = 0;
ulong D_801152D8[2] = {0, 0};

long Key_work_8013A120 BSS = {0};
short At_Dir_spd BSS = {0};
short At_Spd_add BSS = {0};
OBJ_MODEL_WORK *At_pOwork BSS = {0};
long Key_work_8013A12C BSS = {0};
SCE_ITEM_DATA *pItem_dat BSS = {0};
SCE_AOT *pAot BSS = {0};
uchar D_8013A138[0x8] BSS = {0};

ulong Sce_at_check(ENEMY_WORK *pEm, ulong attribute, ulong auto_flg) {
  SVECTOR Svec;
  VECTOR Vec;
  ulong Hit_flg;
  ulong i;
  ulong D0;
  short Work[10];
  SCE_AOT *pAot;
  ulong j;

  Svec.vx = 620;
  Svec.vz = 0;
  Rot_vector(pEm->Cdir_y, &Svec, &Svec);
  Vec.vx = Svec.vx + pEm->Pos_x;
  Vec.vz = Svec.vz + pEm->Pos_z;
  G.pEm = pEm;
  D0 = G.nSce_aot;
  for (i = 0, j = 0; i < D0; ) {
    pCAot = pAot = G.Sce_aot[j++];
    if (!pAot) {
      continue;
    }
    Old_Fatari = G.F_atari;
    Old_Uatari = G.U_atari;
    i++;
    if (!(pAot->Type & attribute)) {
      continue;
    }
    if ((pAot->Type & SAT_ACTION) != auto_flg) {
      continue;
    }
    if (!(pAot->nFloor & SAT_FLOOR_ANY) && pEm->nFloor != pAot->nFloor) {
      continue;
    }
    if (pAot->Super & SAT_SUPER_ON) {
      if (pAot->Super & SAT_SUPER_ENEMY) {
        Work[0] = G.pEnemy[pAot->Super & 0x3f]->Pos_x;
        Work[1] = G.pEnemy[pAot->Super & 0x3f]->Pos_z;
      } else {
        Work[0] = G.Ob_model[pAot->Super & 0x3f].Pos_x;
        Work[1] = G.Ob_model[pAot->Super & 0x3f].Pos_z;
      }
    } else {
      *(ulong *)Work = 0;
    }
    if (pAot->Type & SAT_4P) {
      Work[2] = Work[0] + pAot->X;
      Work[3] = Work[1] + pAot->Z;
      Work[4] = Work[0] + pAot->W;
      Work[5] = Work[1] + pAot->D;
      Work[6] = Work[0] + pAot->Data[0];
      Work[7] = Work[1] + pAot->Data[1];
      Work[8] = Work[0] + pAot->Data[2];
      Work[9] = Work[1] + pAot->Data[3];
    } else {
      Work[2] = Work[0] + pAot->X;
      Work[3] = Work[1] + pAot->Z;
      Work[4] = pAot->W;
      Work[5] = pAot->D;
    }
    if (pAot->Type & SAT_UNDER) {
      if (pAot->Type & SAT_4P) {
        Hit_flg = Hit_ck_point4((VECTOR *)&pEm->Pos_x, (VCUT *)Work);
      } else {
        Hit_flg = Hit_ck_box((VECTOR *)&pEm->Pos_x, (void *)&Work[2]);
      }
      if (Hit_flg) {
        G.U_atari = j - 1;
        goto hit;
      }
    }
    if (!(pAot->Type & SAT_FRONT)) {
      continue;
    }
    if (pAot->Type & SAT_4P) {
      Hit_flg = Hit_ck_point4(&Vec, (VCUT *)Work);
    } else {
      Hit_flg = Hit_ck_box(&Vec, (void *)&Work[2]);
    }
    if (!Hit_flg) {
      continue;
    }
    G.F_atari = j - 1;
  hit:
    if (auto_flg) {
      if (!pAot->Id) {
        continue;
      }
      pEm->At_sce_no = j - 1;
      if (pAot->Type & SAT_4P) {
        return Sce_at_jump_tbl[pAot->Id](&pAot->Data[4]);
      }
      return Sce_at_jump_tbl[pAot->Id](pAot->Data);
    }
    pEm->At_sce_no = j - 1;
    if (pAot->Type & SAT_4P) {
      Sce_at_jump_tbl[pAot->Id](&pAot->Data[4]);
    } else {
      Sce_at_jump_tbl[pAot->Id](pAot->Data);
    }
  }
  return 0;
}

ulong Nothing(void *pAot) {
  G.F_atari = Old_Fatari;
  G.U_atari = Old_Uatari;
  return 0;
}

ulong Sce_Door(void *pAot) {
  IN_DOOR_WORK *pDoor;
  GLOBAL *pG;
  ulong Key_type;
  long Key_work;

  pDoor = (IN_DOOR_WORK *)pAot;
  pG = &G;
  if (pG->Player.pOn_om) {
    return 0;
  }
  if ((pG->Status_flg & (STAT_CLAIRE | STAT_SUB_PLAYER)) == (STAT_CLAIRE | STAT_SUB_PLAYER) &&
      (pG->pEnemy[1]->Be_flg & BE_ACTIVE) &&
      (SPL_FP(pG->pEnemy[1])->Move_flg & MOVEF_SEPARATED)) {
    Mess_set(0, MESA_SYS, SYSMES_SHERRY_ALONE, 0xff000000);
    return 0;
  }
  if ((pDoor->Key_id & DOOR_KEY_LOCK) && !Flg_ck(pG->Key_flg, pDoor->Key_id & DOOR_KEY_FLG)) {
    Key_type = pDoor->Key_type;
    if (Key_type == DOOR_KEY_UNLOCK) {
      Mess_set(0, MESA_SYS, SYSMES_UNLOCKED, 0xff000000);
      Snd_se_stad(SE_BIT(SE_ROOM, 38, 0), 0);
      goto unlock;
    }
    if (Key_type == DOOR_KEY_INSIDE) {
      Snd_se_stad(SE_BIT(SE_ROOM, 22, 0), 0);
      Mess_set(0, MESA_SYS, SYSMES_LOCKED_INSIDE, 0xff000000);
    } else {
      Key_work = Search_item_id(Key_type);
      if (Key_work >= 0) {
        Moji.Mess_item = Key_type;
        Mess_set(0, MESA_SYS, SYSMES_ITEM_USED, 0xff000000);
        Snd_se_stad(SE_BIT(SE_ROOM, 37, 0), 0);
        pG->Front_func = Key_lost;
        pG->Front_func_rtn = Key_work + 1;
      unlock:
        Flg_on(pG->Key_flg, pDoor->Key_id & DOOR_KEY_FLG);
      } else {
        Snd_se_stad(SE_BIT(SE_ROOM, 22, 0), 0);
        Mess_set(0, MESA_SYS, Key_type - ITEM_SPADE_KEY + SYSMES_LOCKED_SPADE, 0xff000000);
      }
    }
    return 0;
  }
  Game.Doordemo_flg = DOORDEMO_REQ;
  G.pSce_aot_on = (IN_DOOR_WORK *)pAot;
  G.Stop_flg |= STOP_ALL;
  return 0;
}

void Key_lost(void) {
  GLOBAL *pG;
  ulong Rtn;

  pG = &G;
  Rtn = G.Front_func_rtn;
  if (!Rtn) {
    if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
      if (!(Moji.Mess_flg & MESSF_SEL_NO)) {
        pG->Item_work[Key_work_8013A120].Id = ITEM_NONE;
        pG->Item_work[Key_work_8013A120].Size = 0;
        Sort_item();
      } else {
        pG->Item_work[Key_work_8013A120].Num = 1;
      }
      pG->Front_func = 0;
    }
  } else {
    Key_work_8013A120 = Rtn - 1;
    if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
      if (!--pG->Item_work[Key_work_8013A120].Num) {
        Mess_set(0, MESA_SYS, SYSMES_KEY_DISCARD, 0xff000000);
        G.Stop_flg |= STOP_ALL;
      } else {
        G.Front_func = 0;
      }
      pG->Front_func_rtn = 0;
    }
  }
}

ulong Sce_Item(SCE_ITEM_DATA *pAot) {
  uchar Id;
  SCE_AOT *p;

  p = pCAot;
  Id = pAot->Data0;
  Moji.Mess_item = Id;
  G.Get_item_id = Id;
  G.pAot_data = p;
  if ((G.System_flg & SYS_US) && Id == ITEM_INK_RIBBON) {
    pAot->Data1 = 2;
  }
  if (pAot->Free & 1) {
    G.Player.Routine_1 = PL_MV_PICKUP;
    G.Player.Routine_2 = 0;
    return 1;
  }
  St.St_type = ST_TYPE_PICKUP;
  Game.Doordemo_flg = DOORDEMO_REQ;
  Game.Stop_bak = G.Stop_flg;
  G.Status_flg |= STAT_STATUS_SCREEN;
  return 0;
}

ulong Sce_Normal(void *pAot) {
  return 0;
}

ulong Sce_Message(void *pAot) {
  Mess_set(0, ((ushort *)pAot)[1] + MESA_ROOM, ((ushort *)pAot)[0], ((ushort *)pAot)[2] << 16);
  return 0;
}

ulong Sce_Event(void *pAot) {
  if ((G.Stop_flg & STOP_SCE) == 0) {
    Event_exec(((ushort *)pAot)[0], ((uchar *)pAot)[3]);
  }
  return 0;
}

ulong Sce_Flg_chg(void *pAot) {
  ulong *pFlg;

  pFlg = &Flg_addr[((ushort *)pAot)[0]][(((ushort *)pAot)[1] >> 5) & 7];
  if (((ushort *)pAot)[2]) {
    *pFlg |= 0x80000000 >> (((ushort *)pAot)[1] & 0x1f);
  } else {
    *pFlg &= ~(0x80000000 >> (((ushort *)pAot)[1] & 0x1f));
  }
  return 0;
}

ulong Sce_Water(void *pAot) {
  G.pEm->Water = *(ushort *)pAot;
  return 0;
}

ulong Sce_Move(void *pAot) {
  ENEMY_WORK *pEm;
  long *pPos;

  pEm = G.pEm;
  pEm->Pos_x += ((short *)pAot)[0];
  pPos = &pEm->Pos_x;
  pPos[1] += ((short *)pAot)[1];
  pPos[2] += ((short *)pAot)[2];
  G.pEm->Be_flg |= 0x20000;
  return 0;
}

ulong Sce_Save(void *pAot) {
  G.Back_func = Save_entrance;
  G.Back_func_rtn = 0;
  G.Save_area = pCAot->Data[0];
  Game.Stop_bak = G.Stop_flg;
  G.Stop_flg |= STOP_ALL;
  return 0;
}

void Save_entrance(void) {
  GLOBAL *pG;

  pG = &G;
  switch (pG->Back_func_rtn) {
    case 0:
      if (Search_item_id(ITEM_INK_RIBBON) >= 0) {
        Mess_set(0, MESA_SYS, SYSMES_TYPEWRITER_RIBBON, 0xff000000);
        pG->Back_func_rtn = 1;
      } else {
        pG->Stop_flg = Game.Stop_bak;
        Mess_set(0, MESA_SYS, SYSMES_TYPEWRITER, 0xff000000);
        pG->Back_func = 0;
        pG->Back_func_rtn = 0;
      }
      break;
    case 1:
      if (!(Moji.Mess_flg & MESSF_ACTIVE)) {
        if (!(Moji.Mess_flg & MESSF_SEL_NO)) {
          Game.Doordemo_flg = DOORDEMO_REQ;
          pG->System_flg |= SYS_SAVE;
        } else {
          pG->Stop_flg = Game.Stop_bak;
        }
        pG->Back_func = 0;
        pG->Back_func_rtn = 0;
      }
      break;
  }
}

ulong Sce_Itembox(void *pAot) {
  GLOBAL *pG = &G;
  SCE_AOT *pAot2;

  pAot2 = pCAot;
  pG->Ibox_Futa_no = pAot2->Data[0];
  St.Itembox_tpage = pAot2->Data[1];
  pG->Back_func = Item_box_entrance;
  pG->Back_func_rtn = 0;
  return 0;
}

void Item_box_entrance(void) {
  GLOBAL *pG;

  pG = &G;
  switch (pG->Back_func_rtn) {
    case 0:
      At_Dir_spd = 1;
      At_Spd_add = 3;
      Game.Stop_bak = pG->Stop_flg;
      pG->Stop_flg |= (STOP_ALL & ~STOP_PLAYER);
      Snd_se_stad(SE_BIT(SE_ROOM, 21, 0), 0);
      pG->Back_func_rtn = 1;
      At_pOwork = &pG->Ob_model[pG->Ibox_Futa_no];
    case 1:
      At_pOwork->Cdir_z -= At_Dir_spd;
      At_Dir_spd += At_Spd_add;
      if (At_pOwork->Cdir_z < -399) {
        pG->Back_func_rtn = 2;
        At_Spd_add *= -1;
      }
      break;
    case 2:
      At_pOwork->Cdir_z -= At_Dir_spd;
      At_Dir_spd += At_Spd_add;
      if (At_Dir_spd > 0) {
        break;
      }
      St.St_type = ST_TYPE_ITEMBOX;
      Game.Doordemo_flg = DOORDEMO_REQ;
      At_Dir_spd = 0;
      pG->Back_func_rtn = 3;
      pG->Status_flg |= STAT_STATUS_SCREEN;
    case 3:
      if (++At_Dir_spd < 7) {
        break;
      }
      At_pOwork->Cdir_z = 0;
      pG->Back_func_rtn = 0;
      pG->Back_func = 0;
      break;
  }
}

ulong Sce_Damage(void *pAot) {
  long Dir;

  if (!(G.pEm->Damage_cnt & DAMAGE_LOCK)) {
    if (G.pEm->Status_flg & ACT_DAMAGE_SKIP) {
      G.pEm->Status_flg &= ~ACT_DAMAGE_SKIP;
    } else {
      G.pEm->Damage_cnt |= DAMAGE_LOCK;
      G.pEm->Life -= ((short *)pAot)[1];
      if (G.pEm->Life < 0) {
        if (G.pEm->Routine_0 != RT_DIE) {
          G.pEm->Routine_0 = RT_DIE;
          G.pEm->Routine_1 = 0;
          G.pEm->Routine_2 = 0;
          G.pEm->Routine_3 = 0;
        }
      } else {
        G.pEm->Routine_0 = RT_DAMAGE;
        G.pEm->Routine_1 = ((uchar *)pAot)[1];
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        Dir = Direction_ck(pCAot->X + (pCAot->W >> 1), pCAot->Z + (pCAot->D >> 1), G.pEm->Pos_x, G.pEm->Pos_z);
        Dir -= G.pEm->Cdir_y;
        G.pEm->Spd_x = 200;
        Add_speedXZ(G.pEm, Dir);
        Rumble_pulse(4, 0);
        Rumble_set(10, 150, 0);
      }
    }
  }
  return 1;
}

ulong Sce_Status(void *pAot) {
  St.St_type = ST_TYPE_MENU;
  Game.Doordemo_flg = DOORDEMO_REQ;
  Game.Stop_bak = G.Stop_flg;
  G.Status_flg |= STAT_STATUS_SCREEN;
  return 0;
}

ulong Sce_Hikidashi(void *pAot) {
  GLOBAL *pG;
  ushort *pDat;
  ulong *Flg_addr;

  pG = &G;
  pDat = pAot;
  if (!pG->Front_func && !pG->Player.Damage_cnt && !(pG->Status_flg & (STAT_STATUS_SCREEN | STAT_STATUS_LOCK))) {
    if (pG->Stage_no >= 4) {
      Flg_addr = pG->Item_flg2;
    } else {
      Flg_addr = pG->Item_flg;
    }
    if (!Flg_ck(Flg_addr, pG->Sce_aot[pDat[1]]->Data[2])) {
      if (!Flg_ck(pG->Key_flg, pDat[0])) {
        if (Search_item_id(ITEM_SMALL_KEY) >= 0 || pG->Item_work[ST_SLOT_SPECIAL].Id == ITEM_LOCKPICK) {
          pG->pAot_data = pCAot;
          pG->Front_func_rtn = 1;
          pG->Front_func = Hikidashi_entrance;
        } else {
          Mess_set(0, MESA_SYS, SYSMES_DESK_LOCKED, 0xff000000);
        }
      } else {
        pG->pAot_data = pCAot;
        Snd_se_stad(SE_BIT(SE_ROOM, 40, 0), 0);
        pG->Ob_model[((SCE_ITEM_DATA *)pG->Sce_aot[pDat[1]]->Data)->Om_no].Be_flg |= BE_ALWAYS_DRAW | BE_ACTIVE;
        Cut_change(pDat[2]);
        Game.Stop_bak = G.Stop_flg;
        G.Stop_flg |= STOP_ALL;
        G.Status_flg |= STAT_STATUS_LOCK;
        pG->Cccut_next->Xz[0][0] = -32700;
        pG->Cccut_next->Xz[1][0] = -32700;
        pG->Cccut_next->Xz[2][0] = -32600;
        pG->Cccut_next->Xz[3][0] = -32600;
        pG->Cccut_next->Xz[0][1] = -32700;
        pG->Cccut_next->Xz[1][1] = -32600;
        pG->Cccut_next->Xz[2][1] = -32600;
        pG->Cccut_next->Xz[3][1] = -32700;
        pG->Front_func_rtn = 35;
        pG->Front_func = Hikidashi_entrance;
      }
    } else {
      Mess_set(0, MESA_SYS, SYSMES_NOTHING_MORE, 0xff000000);
    }
  }
  return 0;
}

void Hikidashi_entrance(void) {
  uchar c;
  GLOBAL *pG;
  ushort *pDat;

  pG = &G;
  pDat = pG->pAot_data->Data;
  switch (pG->Front_func_rtn) {
    case 0:
      break;
    case 1:
      if (pG->Item_work[ST_SLOT_SPECIAL].Id == ITEM_LOCKPICK) {
        Moji.Mess_item = ITEM_LOCKPICK;
      } else {
        Key_work_8013A12C = Search_item_id(ITEM_SMALL_KEY);
        Moji.Mess_item = ITEM_SMALL_KEY;
      }
      Mess_set(0, MESA_SYS, SYSMES_DESK_USE_ITEM, 0xff000000);
      pG->Front_func_rtn = 2;
      break;
    case 2:
      if (Moji.Mess_flg & MESSF_ACTIVE) {
        break;
      }
      if (!(Moji.Mess_flg & MESSF_SEL_NO)) {
        Flg_on(pG->Key_flg, pDat[0]);
        Snd_se_stad(SE_BIT(SE_ROOM, 39, 0), 0);
        if (pG->Item_work[ST_SLOT_SPECIAL].Id == ITEM_LOCKPICK) {
          Moji.Mess_item = ITEM_LOCKPICK;
        } else {
          Moji.Mess_item = ITEM_SMALL_KEY;
          pG->Item_work[Key_work_8013A12C].Num--;
          if (!pG->Item_work[Key_work_8013A12C].Num) {
            pG->Item_work[Key_work_8013A12C].Size = 0;
            pG->Item_work[Key_work_8013A12C].Id = ITEM_NONE;
          }
          Sort_item();
        }
        Mess_set(0, MESA_SYS, SYSMES_ITEM_USED, 0xff000000);
      }
      pG->Front_func = 0;
      pG->Front_func_rtn = 0;
      break;
    case 4:
      if (G.Status_flg & STAT_STATUS_SCREEN) {
        break;
      }
      Cut_change(pG->Cut_no_old);
      G.Status_flg &= ~STAT_CUT_LOCK;
      pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~(BE_ALWAYS_DRAW | BE_ACTIVE);
      pG->Front_func = 0;
      pG->Front_func_rtn = 0;
      break;
    case 5:
      pAot = pG->pAot_data;
      pItem_dat = (SCE_ITEM_DATA *)pG->Sce_aot[pDat[1]]->Data;
      pG->pAot_data = pG->Sce_aot[pDat[1]];
      G.Status_flg = (G.Status_flg & ~STAT_STATUS_LOCK) | STAT_STATUS_SCREEN;
      St.St_type = ST_TYPE_PICKUP;
      Game.Doordemo_flg = DOORDEMO_REQ;
      G.Status_flg |= STAT_CUT_LOCK;
      c = pItem_dat->Data0;
      pG->Get_item_id = Moji.Mess_item = c;
      pG->Front_func_rtn--;
      break;
    default:
      pG->Front_func_rtn--;
      break;
  }
}

ulong Sce_Windows(void *pAot) {
  uchar no;

  no = ((uchar *)pAot)[3] * 16 + ((uchar *)pAot)[1];
  Game.Doordemo_flg = DOORDEMO_WINDOWS;
  G.Window_no = no;
  return 0;
}

void Sce_at(void) {
  ENEMY_WORK **ppEw;
  ENEMY_WORK *pEw;
  ENEMY_WORK *pEw2;

  if (G.Player.Life < 0) {
    return;
  }
  G.Player.Water = 0;
  if (G.Status_flg & STAT_ACTION_TRG) {
    Sce_at_check((ENEMY_WORK *)&G.Player, SAT_PLAYER, SAT_ACTION);
  }
  Sce_at_check((ENEMY_WORK *)&G.Player, SAT_PLAYER, 0);
  for (ppEw = &G.pEnemy[2]; ppEw != G.ppEnemy_end; ppEw++) {
    pEw = *ppEw;
    if (pEw->Be_flg & BE_ACTIVE) {
      pEw->Water = 0;
      Sce_at_check(pEw, SAT_ENEMY, 0);
    }
  }
  pEw = (ENEMY_WORK *)G.Ob_model;
  pEw2 = (ENEMY_WORK *)&G.Ob_model[G.pRoom->nOmodel];
  while (pEw < pEw2) {
    if (pEw->Be_flg & BE_ACTIVE) {
      pEw->Water = 0;
      Sce_at_check(pEw, SAT_OBJECT, 0);
    }
    pEw = (ENEMY_WORK *)((OBJ_MODEL_WORK *)pEw + 1);
  }
  if (G.pEnemy[1]->Be_flg & BE_ACTIVE) {
    G.pEnemy[1]->Water = 0;
    Sce_at_check(G.pEnemy[1], SAT_PARTNER, 0);
  }
}

long Water_ck(long Pos_x, long Pos_z) {
  VECTOR Vec;
  ulong i;
  ulong D0;
  SCE_AOT *pAot;
  short Work[10];
  ulong j;

  D0 = G.nSce_aot;
  Vec.vx = Pos_x;
  Vec.vy = 0;
  Vec.vz = Pos_z;
  for (i = 0, j = 0; i < D0; ) {
    pAot = G.Sce_aot[j++];
    if (pAot) {
      i++;
      if (pAot->Id == AOT_ID_WATER) {
        if (pAot->Type & SAT_4P) {
          Work[2] = pAot->X;
          Work[3] = pAot->Z;
          Work[4] = pAot->W;
          Work[5] = pAot->D;
          Work[6] = pAot->Data[0];
          Work[7] = pAot->Data[1];
          Work[8] = pAot->Data[2];
          Work[9] = pAot->Data[3];
          if (Hit_ck_point4(&Vec, (VCUT *)Work)) {
            return (short)pAot->Data[4];
          }
        } else if (Hit_ck_box(&Vec, (void *)&pAot->X)) {
          return (short)pAot->Data[0];
        }
      }
    }
  }
  return 0;
}

uchar Floor_check(long check_x, long check_z, ulong nfloor) {
  short *A0;
  long D0;
  ulong D1;
  VECTOR Vec;

  A0 = G.pRoom->pFloor;
  D0 = *A0++;
  Vec.vx = check_x;
  Vec.vz = check_z;
  A0 += D0 * 6;
  while (D0--) {
    A0 -= 6;
    D1 = A0[5];
    if (!(D1 & 0x80) && nfloor == (D1 & 0x7f) && Hit_ck_box(&Vec, A0)) {
      return *((uchar *)&A0[4] + 1);
    }
  }
  return 29;
}
