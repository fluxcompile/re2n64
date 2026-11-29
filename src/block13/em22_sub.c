#include "common/common.h"
#include "block13/em22.h"

ulong Wall_turn_ck(ENEMY_WORK *pEm, SVECTOR *pSv) {
  VECTOR Vec;
  SVECTOR Svec;
  short Gnd;

  Rot_vector_super(pEm->Cdir_y, pEm->pSuper, pSv, &Svec);
  Vec.vx = pEm->Pos_x + Svec.vx;
  Vec.vy = pEm->Pos_y + Svec.vy;
  Vec.vz = pEm->Pos_z + Svec.vz;
  if (!Get_axis(pEm->pSuper)) {
    Sca_ck_hit(&Vec, 10, 1 << pEm->nFloor, 512);
    return G.pSca_hit_data[0] != 0;
  }
  G.pSca_hit_data[0] = 0;
  Gnd = Sca_get_ground(&Vec, 0, 0x600, 0);
  if (Ground_in_flg) {
    Gnd = Ground_in_pos;
  }
  if (Gnd < Vec.vy) {
    EM22_FP(pEm)->Dest_y = Gnd;
    return 1;
  }
  if (Ceiling_in_pos > Ceiling) {
    Ceiling = Ceiling_in_pos;
  }
  if (Vec.vy < Ceiling) {
    EM22_FP(pEm)->Dest_y = Ceiling;
    return 1;
  }
  return 0;
}

void Wall_turn_init(ENEMY_WORK *pEm) {
  short Dir;
  SVECTOR Add_vec = { 2210, 0, 0 };
  VECTOR Vec;

  if (G.pSca_hit_data[0]) {
    EM22_FP(pEm)->pSca_dat = G.pSca_hit_data[0];
    Vec.vx = pEm->Pos_x;
    Vec.vy = pEm->Pos_y;
    Vec.vz = pEm->Pos_z;
    Sca_get_pos_super((VECTOR *)&pEm->Pos_x, EM22_FP(pEm)->pSca_dat, pEm->pSuper, &Vec);
    Dir = Sca_get_dir_super((VECTOR *)&pEm->Pos_x, EM22_FP(pEm)->pSca_dat, pEm->pSuper, 0);
    Rot_vector(Dir << 10, &Add_vec, &Add_vec);
    EM22_FP(pEm)->Dest_x = Vec.vx + Add_vec.vx;
    EM22_FP(pEm)->Dest_z = Vec.vz + Add_vec.vz;
    EM22_FP(pEm)->Attribute &= ~EM22_ATTR_TURN_XZ_DONE;
    EM22_FP(pEm)->Attribute |= EM22_ATTR_TURN_Y_DONE;
  } else {
    EM22_FP(pEm)->Dest_x = pEm->Pos_x;
    EM22_FP(pEm)->Dest_z = pEm->Pos_z;
    switch (Get_axis(pEm->pSuper)) {
      case 1:
        if (pEm->Pos_y < EM22_FP(pEm)->Dest_y) {
          Dir = 1;
          EM22_FP(pEm)->Dest_y -= 2200;
        } else {
          Dir = 3;
          EM22_FP(pEm)->Dest_y += 2200;
        }
        break;
      case 2:
        if (pEm->Pos_y < EM22_FP(pEm)->Dest_y) {
          Dir = 2;
          EM22_FP(pEm)->Dest_y -= 2200;
        } else {
          Dir = 0;
          EM22_FP(pEm)->Dest_y += 2200;
        }
        break;
    }
    EM22_FP(pEm)->Attribute &= ~EM22_ATTR_TURN_Y_DONE;
    EM22_FP(pEm)->Attribute |= EM22_ATTR_TURN_XZ_DONE;
  }
  EM22_FP(pEm)->Wall_dir_new = Dir ^ 2;
  pEm->Be_flg |= BE_NO_SCA;
}

void Wall_turning(ENEMY_WORK *pEm) {
  VECTOR Vec;

  Vec.vx = EM22_FP(pEm)->Dest_x;
  Vec.vz = EM22_FP(pEm)->Dest_z;
  if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_TURN_XZ_DONE) && Approach((VECTOR *)&pEm->Pos_x, &Vec, 48)) {
    EM22_FP(pEm)->Attribute |= EM22_ATTR_TURN_XZ_DONE;
  }
  if (!(EM22_FP(pEm)->Attribute & EM22_ATTR_TURN_Y_DONE) && Approach_one(&pEm->Pos_y, EM22_FP(pEm)->Dest_y, 48)) {
    EM22_FP(pEm)->Attribute |= EM22_ATTR_TURN_XZ_DONE;
  }
  Goto01_super(pEm, EM22_FP(pEm)->Wall_dir_new << 10, 32);
}

void Wall_turn_end(ENEMY_WORK *pEm) {
  SVECTOR Ofs = {2200, -1693, 0};
  ulong Axis;

  Rot_vector_super(pEm->Cdir_y, pEm->pSuper, &Ofs, &Ofs);
  pEm->Pos_x = EM22_FP(pEm)->Dest_x + Ofs.vx;
  pEm->Pos_y += Ofs.vy;
  pEm->Pos_z = EM22_FP(pEm)->Dest_z + Ofs.vz;
  Axis = Get_axis2(pEm->pSuper);
  Em22_add_dir.vx = Axis_add_tbl[Axis][EM22_FP(pEm)->Wall_dir_new][0];
  Em22_add_dir.vy = Axis_add_tbl[Axis][EM22_FP(pEm)->Wall_dir_new][1];
  Em22_add_dir.vz = Axis_add_tbl[Axis][EM22_FP(pEm)->Wall_dir_new][2];
  pEm->Be_flg &= ~BE_NO_SCA;
}

ulong Em22_wall_hosei(ENEMY_WORK *pEm, SVECTOR *pFront_pos) {
  SCA_DATA **ppSca_data;
  SVECTOR Ck_pos;
  VECTOR Ck_posV;
  uchar Wall_dir;
  ulong Floor;
  ulong Hit_flg;

  Rot_vector_super(pEm->Cdir_y, pEm->pSuper, pFront_pos, &Ck_pos);
  pEm->Timer2 = ((Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 256) & 0xc00) >> 10;
  Ck_posV.vx = Ck_pos.vx + pEm->Pos_x;
  Ck_posV.vy = Ck_pos.vy;
  Ck_posV.vz = Ck_pos.vz + pEm->Pos_z;
  Floor = 1 << (pEm->Pos_y / -1800);
  Sca_ck_hit(&Ck_posV, 10, Floor, 512);
  ppSca_data = G.pSca_hit_data;
  Hit_flg = 0x80000000;
  if (!*ppSca_data) {
    return 0x40000000;
  }
  Sca_ck_hit(&Ck_posV, 10, Floor, 0x600);
  do {
    if ((*ppSca_data)->Id & 0x200) {
      Wall_dir = Sca_get_dir(&Ck_posV, *ppSca_data);
      if (*ppSca_data != EM22_FP(pEm)->pSca_dat) {
        EM22_FP(pEm)->pSca_dat = *ppSca_data;
        if ((Wall_dir ^ (uchar)pEm->Timer3) & 1) {
          EM22_FP(pEm)->pSca_dat = *ppSca_data;
          return Wall_dir;
        }
      } else if ((uchar)pEm->Timer3 & 1) {
        pEm->Pos_z = Sca_get_pos((uchar)pEm->Timer3, *ppSca_data);
      } else {
        pEm->Pos_x = Sca_get_pos((uchar)pEm->Timer3, *ppSca_data);
      }
    } else {
      Hit_flg |= 0x20000000;
    }
  } while (*++ppSca_data);
  return Hit_flg;
}

long Em22_tongue_move(ENEMY_WORK *pEm) {
  PARTS_W *pP_ptr;

  pP_ptr = &pEm->pSin_parts_ptr[22];
  switch (EM22_FP(pEm)->Tongue_Rno) {
    case 0:
      break;
    case 1:
      EM22_FP(pEm)->Sa_step = 0;
      EM22_FP(pEm)->Tongue_Rno++;
    case 2:
      if (++EM22_FP(pEm)->Sa_step == 17) {
        EM22_FP(pEm)->Tongue_Rno++;
      }
      break;
    case 3:
      pP_ptr->Be_flg = 1;
      pP_ptr->pSa_dat_head->Ent[0].Rate += 0x800;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pP_ptr->pSa_dat_head->Ent[0].Rate >= 0x1000) {
        EM22_FP(pEm)->Tongue_Rno++;
      }
      break;
    case 4:
      pP_ptr->pSa_dat_head->Ent[1].Rate += 0x400;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pP_ptr->pSa_dat_head->Ent[1].Rate >= 0x1000) {
        EM22_FP(pEm)->Sa_step = 4;
        EM22_FP(pEm)->Tongue_Rno++;
      }
      break;
    case 5:
      ((short *)pP_ptr->pSa_dat_head)[EM22_FP(pEm)->Sa_step * 2 + 2] += 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
      if (((short *)pP_ptr->pSa_dat_head)[EM22_FP(pEm)->Sa_step * 2 + 2] >= 0x1000 &&
          ++EM22_FP(pEm)->Sa_step == 11) {
        EM22_FP(pEm)->Tongue_Rno++;
        pP_ptr->pSa_dat_head->Ent[0].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[1].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[2].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[3].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[4].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[5].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[6].Rate = 0;
        pP_ptr->pSa_dat_head->Ent[7].Rate = 0;
      }
      break;
    case 6:
      pP_ptr->pSa_dat_head->Ent[8].Rate -= 0x1000;
      Sa_parts_allmv(pEm, pP_ptr);
      if (pP_ptr->pSa_dat_head->Ent[8].Rate <= 0) {
        EM22_FP(pEm)->Tongue_Rno = 0;
        Tongue_flg = 0;
        pP_ptr->Be_flg = 0;
      }
      break;
  }
  return 0;
}

void Shadow_move(ENEMY_WORK *pEm) {
  KAGE_WORK *pKage;
  PARTS_W *pP_ptr;
  SVECTOR Sv;
  long H;

  pKage = pEm->pKage_work;
  pP_ptr = pEm->pSin_parts_ptr;
  memset(&Sv, 0, sizeof(Sv));
  switch (EM22_FP(pEm)->Kage_Rno) {
    case 0:
      H = 9000 - (pEm->Ground - pP_ptr->Workm.t[1]);
      if (H < 0) {
        H = 0;
      }
      pKage->Half_x = EM22_FP(pEm)->Kage_x * H / 9000;
      pKage->Half_z = EM22_FP(pEm)->Kage_z * H / 9000;
      break;
    case 1:
      pKage->pPos = (VECTOR *)pP_ptr[2].Workm.t;
      pEm->Timer1 = 0;
      pEm->Be_flg |= (BE_NO_SCA | BE_NO_OBA);
      EM22_FP(pEm)->Kage_Rno++;
    case 2:
      if (pEm->Timer1 < 0x70) {
        if (++pEm->Timer1 < 16) {
          pKage->Prim[0].r0 = (G.Kage_rgb >> 24) * (pEm->Timer1 + 1) >> 4;
          pKage->Prim[0].g0 = ((G.Kage_rgb >> 16) & 0xff) * (pEm->Timer1 + 1) >> 4;
          pKage->Prim[0].b0 = ((G.Kage_rgb >> 8) & 0xff) * (pEm->Timer1 + 1) >> 4;
        }
        pKage->Half_x += 4;
        pKage->Half_z += 4;
      }
      break;
  }
  if (pEm->Life > 0 && !(Rnd() & 0x1f)) {
    Esp_call(ESP_BIT(ESP_BLOOD, 0x15, 0x800), 0, &pP_ptr[9].Workm, &Sv);
  }
}

ENEMY_WORK *Em22_search_lv0(ENEMY_WORK *pEm) {
  if (G.Player.Life >= 0) {
    if (pEm->Routine_0 == RT_DEAD) {
      EM22_FP(pEm)->Sence_lv = 0;
    } else {
      if (EM22_FP(pEm)->Attribute & EM22_ATTR_JUST_HIT) {
        return (ENEMY_WORK *)&G.Player;
      }
      if (pEm->At_em_no < 2) {
        EM22_FP(pEm)->Sence_lv = 1;
        return G.pEnemy[pEm->At_em_no];
      }
      switch (Branch(pEm->L_pl, 3000, 9000, 9100)) {
        case 0:
          if (((G_ROOM_FLG *)&G)->Room_flg & 0x17) {
            EM22_FP(pEm)->Sence_lv = 1;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
        case 1:
          if (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_SHOT)) {
            EM22_FP(pEm)->Sence_lv = 1;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
        case 2:
        case 3:
          if (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_SHOT)) {
            EM22_FP(pEm)->Sence_lv = 1;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
      }
    }
  }
  return 0;
}

ENEMY_WORK *Em22_search_lv1(ENEMY_WORK *pEm) {
  if (G.Player.Life >= 0) {
    if (pEm->Routine_0 == RT_DEAD) {
      EM22_FP(pEm)->Sence_lv = 0;
    } else {
      if (EM22_FP(pEm)->Attribute & EM22_ATTR_JUST_HIT) {
        EM22_FP(pEm)->Sence_lv = 1;
        return (ENEMY_WORK *)&G.Player;
      }
      if (pEm->At_em_no < 2) {
        EM22_FP(pEm)->Sence_lv = 2;
        return G.pEnemy[pEm->At_em_no];
      }
      switch (Branch(pEm->L_pl, 3000, 5000, 7000)) {
        case 0:
          if (G.Player.Routine_1) {
            EM22_FP(pEm)->Sence_lv = 2;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
        case 1:
          if (((G_ROOM_FLG *)&G)->Room_flg & 0x17) {
            EM22_FP(pEm)->Sence_lv = 2;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
        case 2:
        case 3:
          if (G.Room_player_flg & (ROOM_PL_RUN | ROOM_PL_SHOT)) {
            EM22_FP(pEm)->Sence_lv = 2;
            return (ENEMY_WORK *)&G.Player;
          }
          break;
      }
    }
  }
  return 0;
}

void Em22_Atd_set_1(ENEMY_WORK *pEm) {
  pEm->nOba = 2;
  pEm->Atd[0].Ofs_x = 672;
  pEm->Atd[0].Ofs_y = 0;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Eff_at_r = 700;
  pEm->Atd[0].At_w = 592;
  pEm->Atd[0].At_h = 600;
  pEm->Atd[0].At_d = 592;
  pEm->Atd[0].D = 1000;
  pEm->Atd[0].W = 1000;
  pEm->Atd[1].Ofs_x = -96;
  pEm->Atd[1].Ofs_y = -384;
  pEm->Atd[1].Ofs_z = 0;
  pEm->Atd[1].At_w = pEm->Atd[1].W = 384;
  pEm->Atd[1].At_h = 384;
  pEm->Atd[1].At_d = pEm->Atd[1].D = 384;
}

void Em22_Atd_set_2(ENEMY_WORK *pEm) {
  pEm->nOba = 3;
  pEm->Atd[0].Ofs_x = 672;
  pEm->Atd[0].Ofs_y = -200;
  pEm->Atd[0].Ofs_z = 0;
  pEm->Eff_at_r = 484;
  pEm->Atd[0].At_w = pEm->Atd[0].W = 384;
  pEm->Atd[0].At_h = 600;
  pEm->Atd[0].At_d = pEm->Atd[0].D = 384;
  pEm->Atd[1].Ofs_x = -96;
  pEm->Atd[1].Ofs_y = -384;
  pEm->Atd[1].Ofs_z = 0;
  pEm->Atd[1].At_w = pEm->Atd[1].W = 384;
  pEm->Atd[1].At_h = 384;
  pEm->Atd[1].At_d = pEm->Atd[1].D = 384;
  pEm->Atd[2].Ofs_x = 1024;
  pEm->Atd[2].Ofs_y = 112;
  pEm->Atd[2].Ofs_z = 0;
  pEm->Atd[2].At_w = pEm->Atd[2].W = 896;
  pEm->Atd[2].At_h = 384;
  pEm->Atd[2].At_d = pEm->Atd[2].D = 896;
}

void Em22_Foot_set(ENEMY_WORK *pEm, ulong Foot_no) {
  PARTS_W *pP_ptr;
  MATRIX M;

  pP_ptr = pEm->pSin_parts_ptr;
  RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
  CompM((MATRIX *)pEm->M, (MATRIX *)pP_ptr->M, &M);
  pP_ptr += Foot_no * 4 + 16;
  CompM(&M, (MATRIX *)pP_ptr[-2].M, &M);
  CompM(&M, (MATRIX *)pP_ptr[-1].M, &M);
  CompM(&M, (MATRIX *)pP_ptr->M, &M);
  pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
  pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
}

long Blood_move(ENEMY_WORK *pEm, WEP_BLOOD *pWb, ulong Front_flg) {
  uchar Bp_no;
  PARTS_W *pParts;
  BLOOD_DATA *pBd;
  ulong No;
  ulong Range;
  ulong Ofs;

  No = pWb->Num;
  pParts = pEm->pSin_parts_ptr;
  Range = pWb->Range;
  if (Front_flg) {
    Ofs = pWb->Ofs_b;
  } else {
    Ofs = pWb->Ofs_f;
  }
  while (No) {
    No--;
    Bp_no = Rnd() & (Range - 1);
    pBd = &Blood_point_tbl[Ofs + Bp_no];
    Esp_call(ESP_BIT(pWb->Id, pWb->Type, pWb->Zoom), 0, &pParts[pBd->Parts_no].Workm, (SVECTOR *)pBd);
  }
  EM22_FP(pEm)->Dm_eff_rtn = 0;
  switch (EM22_FP(pEm)->Wep_no) {
    case 1:
      break;
    case 11:
      if ((uchar)pParts->Poly_rgb == 72) {
        break;
      }
      Color_chg(pEm, 22, 88, 88, 88);
      break;
    case 14:
      Dm_eff_spark(pEm);
      Color_chg(pEm, 22, 72, 72, 72);
      break;
    case 10:
    case 16:
    case 17:
    case 19:
      Color_chg(pEm, 22, 72, 72, 72);
      break;
  }
}

void Dm_eff_spark(ENEMY_WORK *pEm) {
  PARTS_W *pParts;
  MATRIX *pMat;

  pParts = pEm->pSin_parts_ptr;
  if (!EM22_FP(pEm)->Dm_eff_rtn) {
    pEsp2 = Spark_tbl;
    EM22_FP(pEm)->Dm_eff_func = Dm_eff_spark;
    EM22_FP(pEm)->Dm_eff_rtn++;
  } else {
    do {
      if (!(pEsp2->Next_flg & 2)) {
        pMat = &pParts[pEsp2->Parts].Workm;
        Esp_call(ESP_BIT(ESP_SPARK, 0x0, Rnd() * 2 + 0x1000), 0, pMat, pEsp2);
      }
    } while (pEsp2++->Next_flg & 1);
    if (EM22_FP(pEm)->Dm_eff_rtn == 16) {
      EM22_FP(pEm)->Dm_eff_func = 0;
    }
    EM22_FP(pEm)->Dm_eff_rtn++;
  }
}

void Gunarea_chg(ENEMY_WORK *pEm, ulong Id) {
  switch (Id) {
    case 0:
      pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0x10000000;
      break;
    case 1:
      pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0x18000000;
      break;
    case 2:
      pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0x8000000;
      break;
    case 3:
      pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0xc000000;
      break;
    case 4:
      if (G.Player.Type == ITEM_SHOTGUN || G.Player.Type == ITEM_CUSTOM_SHOTGUN) {
        pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0xc000000;
      } else {
        pEm->Be_flg = (pEm->Be_flg & ~BE_JTG_MASK) | 0x4000000;
      }
      break;
    case 5:
      pEm->Be_flg &= ~BE_JTG_MASK;
      break;
  }
}

void Color_chg(ENEMY_WORK *pEm, ulong Num, ulong r, ulong g, ulong b) {
  PARTS_W *pParts;
  ulong i;

  pParts = pEm->pSin_parts_ptr;
  for (i = 0; i < Num; i++) {
    pParts[i].Poly_rgb = (pParts[i].Poly_rgb & 0xff000000) | (b << 16 | g << 8 | r);
  }
}
