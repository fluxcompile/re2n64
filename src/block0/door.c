#include "common/common.h"
#define F3DEX_GBI_2
#include "block0/n64gfx.h"
#include "block0/sce.h"

extern ulong (*Sce_jmp_tbl[])(SCE_TASK *pSce);

void Snd_door_bank_load(void);

void Door_Trans(void);

void Door_model_init(DOOR_WORK *pTmpDwork, ulong Model_no);

typedef struct {
  ulong unk_0;
  ulong unk_4;
  ulong ndiv;
  ulong pih;
  ulong piv;
  uchar unk_14[0x216];
  ushort Ctr2;
  SVECTOR V0;
  SVECTOR V1;
  SVECTOR V2;
  ushort Sound_flg;
  ushort Div_max;
  MODEL_GFX Gw;
} DOOR;

void Door_init(void);
void Door_move(void);
void Door_scheduler_main(void);
void Door_exit(void);
extern long Dbg_info_flg;
extern long Dma_req_max;
extern long Model_mode;

int sprintf(char *s, const char *fmt, ...);
long Print8(ulong x, ulong y, ulong c, ulong p, uchar *pPtr, ...);
void RotMatrix(SVECTOR *r, MATRIX *m);
void Model_draw_add(long *p);

static const char Str_TM_RT_800BA3D0[] = "TM_RT: Warning: %x vs %x\n";

long Pak_use_flg = 0;
ulong D_80131F14[3] = {0, 0, 0};
uchar Door_mes_data[60] = {
  44, 72, 65, 61, 79, 65, 0, 83, 61, 69, 80, 0, 61, 0, 73, 69, 74, 81, 80, 65, 1, 254, 0, 48, 68, 65, 0, 79, 69, 64, 65,
  0, 76, 61, 63, 71, 0, 69, 79, 0, 62, 65, 69, 74, 67, 254, 0, 65, 77, 81, 69, 76, 76, 65, 64, 1, 254, 0, 0, 0
};
ushort Door_mes_ofs[20] = {0, 23, 47, 0, 0x3070, 0x60E0, 0xC374, 0xC0B8, 0xDCD8, 0xA114, 0x36B0, 0x68B0, 0x12C0, 0, 0,
                           0, 0, 0, 0, 0};
MATRIX D_COLORMATRIX = {{{0x640, 0x640, 0x640}, {0x640, 0x640, 0x640}, {0x640, 0x640, 0x640}}, {0, 0, 0}};
long Door_type_force = -1;
ushort Door_scd_file[56] = {
  0x759, 0x75A, 0x75B, 0x75C, 0x75D, 0x75E, 0x75F, 0x760, 0x761, 0x762, 0x763, 0x764, 0x765, 0x766, 0x787, 0x787, 0x767,
  0x768, 0x787, 0x769, 0x76A, 0x76B, 0x786, 0x76C, 0x76D, 0x76E, 0x76F, 0x770, 0x771, 0x772, 0x773, 0x774, 0x789, 0x789,
  0x775, 0x776, 0x777, 0x778, 0x779, 0x77A, 0x77B, 0x77C, 0x77D, 0x77E, 0x77F, 0x780, 0x781, 0x782, 0x783, 0x779, 0x788,
  0x784, 0x788, 0x785, 0x78A, 0
};
ushort Door_mdl_file[56] = {
  0x78B, 0x78C, 0x78D, 0x78E, 0x78F, 0x790, 0x791, 0x792, 0x793, 0x794, 0x795, 0x796, 0x797, 0x798, 0x799, 0x79A, 0x79B,
  0x79C, 0x79D, 0x79E, 0x79F, 0x7A0, 0x7A1, 0x7A2, 0x7A3, 0x7A4, 0x7A5, 0x7A6, 0x7A7, 0x7A8, 0x7A9, 0x7AA, 0x78B, 0x78B,
  0x7AB, 0x7AC, 0x7AD, 0x7AE, 0x7AF, 0x7B0, 0x7B1, 0x7B2, 0x7B3, 0x7B4, 0x7B5, 0x7B6, 0x7B7, 0x7B8, 0x7B9, 0x7BA, 0x78B,
  0x7A9, 0x78B, 0x7A9, 0x78B, 0
};
ushort Door_tmd_tbl[56] = {
  0x7D0, 0x7D6, 0x7DC, 0x7E2, 0x7E8, 0x7EE, 0x7F4, 0x7FA, 0x801, 0x807, 0x80D, 0x813, 0x819, 0x820, 0x854, 0x859, 0x85D,
  0x860, 0x866, 0x826, 0x86A, 0x86F, 0x876, 0x879, 0x87F, 0x885, 0x88B, 0x892, 0x899, 0x8A0, 0x82D, 0x8A7, 0x7D0, 0x7D0,
  0x832, 0x8AD, 0x8B4, 0x837, 0x8BA, 0x8C3, 0x8CB, 0x8CF, 0x83C, 0x8D6, 0x8DA, 0x8E2, 0x8EE, 0x841, 0x847, 0x84B, 0x7D0,
  0x82D, 0x7D0, 0x82D, 0x7D0, 0
};
long Door_buf_base = 0;
uchar *pDoor_buf = 0;
long Door_tex_top = 0;
long Door_tex_end = 0;
ulong D_80132108 = 0x00000000;
long Door_sched_on = 1;
long Door_busy = 0;
long Door_buf_max = 0;
DOOR_WORK *pDwork[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
DOOR *pDoor BSS = {0};
uchar D_8013A434[0xC] BSS = {0};

void Door_main(void) {
  Door_init();
  Door_move();
  Door_exit();
}

void Door_init(void) {
  long Ctr;
  short *a0;
  SCE_TASK *pSce;
  long Id;
  RCUT Camera = {0, 0x642d, {10000, 0, 0}, {0, 0, 0}, 0};

  Ctr = 0;
  pDoor_buf = (uchar *)((ulong)(pWork_buf->Scr + 0x5007) & ~7);
  G.System_flg |= SYS_DOOR;
  pDoor = (DOOR *)pDoor_buf;
  pDoor_buf += 0x2f0;
  for (; Ctr < 10; Ctr++) {
    pDwork[Ctr] = (DOOR_WORK *)pDoor_buf;
    pDoor_buf += 0x1e8;
  }
  for (a0 = (short *)pDwork[0]; a0 <= (short *)&pDwork[9]->Model_no; a0++) {
    *a0 = 0;
  }
  pDoor->Gw.pTmd = (ulong)pDoor_buf;
  pDoor_buf += File_read(Door_mdl_file[Door_type_force != -1 ? Door_type_force : G.pSce_aot_on->Dtex_type],
                          (void *)pDoor->Gw.pTmd, 0, "DOOR_MDL");
  Mapping_tim((ulong *)pDoor->Gw.pTmd);
  Id = Door_tmd_tbl[Door_type_force != -1 ? Door_type_force : G.pSce_aot_on->Dtex_type];
  Mapping_tmd(&pDoor->Gw, Id);
  Door_tex_top = (long)pDoor_buf;
  Door_tex_end = (long)(pDoor_buf = PresetObjectGT3_neo(pDoor_buf, (void ***)&pDoor->Gw.pTex,
                                                        (long **)&pDoor->Gw.pHandle,
                                                       Id, &pDoor->Gw));
  pDoor->ndiv = 3;
  pDoor->pih = 320;
  pDoor->piv = 240;
  pDoor->Ctr2 = 0;
  for (Ctr = SCE_TASK_DOOR; Ctr < SCE_TASK_MAX; Ctr++) {
    pSce = &Sce.Sce_task[Ctr];
    pSce->Task_level = Ctr;
    pSce->Status = 0;
    pSce->Sub_ctr = 0;
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
  }
  Sce.pCScd = pWork_buf->Scr;
  File_read(Door_scd_file[Door_type_force != -1 ? Door_type_force : G.pSce_aot_on->Dtex_type], Sce.pCScd, 0,
            "DOOR_SCD");
  Event_init(&Sce.Sce_task[SCE_TASK_DOOR], 0);
  SetGeomScreen(290);
  Set_view(Camera.View_p, Camera.View_r);
  pDoor->Gw.Poly_rgba = -1;
  Bg_set_mode(4, 1);
  View_fit(12);
  Rumble_reset_flg = 1;
  Task_sleep(1);
  G.DSce_work[0] = G.pSce_aot_on->Door_type & ~DOOR_TYPE_ALT;
  G.DSce_work[1] = 0;
  G.DSce_work[2] = G.pSce_aot_on->Door_type & DOOR_TYPE_ALT;
  G.DSce_work[3] = Door_type_force == -1 ? G.pSce_aot_on->Dtex_type : (ushort)Door_type_force;
  pDoor->Sound_flg = 0;
}

void Door_move(void) {
  ulong Flg;

  while (G.System_flg & SYS_DOOR_FADE) {
    Task_sleep(1);
  }
  Snd_door_bank_load();
  Flg = 1;
  if (pDwork[0]->Attribute2 & DOOR_A2_SLOW) {
    Flg = 0;
  }
  Door_busy = 1;
  for (;;) {
    long Dummy;

    if (!Sce.Sce_task[SCE_TASK_DOOR].Status) {
      break;
    }
    if (Door_sched_on) {
      Door_scheduler_main();
      if (Flg) {
        Door_scheduler_main();
      }
    }
    Gfx_3d_start(0);
    gDPSetColorDither((Gfx *)G.pOt0++, G_CD_MAGICSQ);
    gDPSetAlphaDither((Gfx *)G.pOt0++, G_AD_NOTPATTERN);
    Door_Trans();
    if (pDoor->Ctr2 >= 41 && pDoor->Ctr2 < 260) {
      if (G.DSce_work[3] == DTEX_COSTUME) {
        Mess_print(32, 200, Door_mes_data + Door_mes_ofs[0], MESA_PROP);
      }
      if (G.DSce_work[3] == DTEX_SIDE_PACK) {
        Mess_print(32, 184, Door_mes_data + Door_mes_ofs[1], MESA_PROP);
        Mess_print(32, 200, Door_mes_data + Door_mes_ofs[2], MESA_PROP);
      }
    }
    Model_flush();
    pDoor->Ctr2++;
    Task_sleep(1);
  }
  Door_busy = 0;
}

void Door_scheduler_main(void) {
  ulong D0;
  ulong Level;
  SCE_TASK *pSce;

  Sce.Type = SCE_TYPE_DOOR;
  Sce.pCScd = pWork_buf->Scr;
  for (Level = SCE_TASK_DOOR; Level < SCE_TASK_MAX; Level++) {
    pSce = &Sce.Sce_task[Level];
    if (!pSce->Status) {
      continue;
    }
  loop:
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
}

void Door_exit(void) {
  while (!Fade_status(0)) {
    Task_sleep(1);
  }
  Fade_set(0x200, 0, 7, 1);
  Fade_adjust(0, 0x7fff, 0xffff, 0);
  if (pDoor->Sound_flg) {
    Snd_se_stad(SE_BIT(SE_DOOR, 1, 0), (VECTOR *)&G.Player.Pos_x);
  }
  Tex_slot_free_range(Door_tex_top, Door_tex_end, "Door");
  G.System_flg &= ~SYS_DOOR;
  Task_exit();
}

static inline char *Dbg_fmt(void) {
  char *g;

  do {
    g = "%d: %d %d %d %d %d";
  } while (0);
  return g;
}

static inline void Draw_time_max(long n) {
  if (Door_buf_max < n) {
    Door_buf_max = n;
  }
}

static inline void Model_draw_mode(long n) {
  Model_mode = n;
}

void Door_Trans(void) {
  DOOR_WORK *pCdwork = pDwork[0];
  long Ctr;
  MATRIX *r2;
  MATRIX *r3;
  MATRIX Temp_matrix;
  SVECTOR Sv;
  char Str[152];

  Draw_time_max(pDoor_buf - Door_buf_base);
  if (Dbg_info_flg) {
    sprintf(Str, Dbg_fmt(), Dma_req_max, Dbg_cnt[0], Dbg_cnt[1], Dbg_cnt[2], Dbg_cnt[3], Dbg_cnt[4]);
    Print8(50, 35, 0, 0, (uchar *)Str);
  }
  Model_draw_mode(6);
  for (Ctr = 0; Ctr < 10; Ctr++, pCdwork = pCdwork + 1) {
    r3 = (MATRIX *)pCdwork->M;
    if (pCdwork->Be_flg) {
      RotMatrix((SVECTOR *)&pCdwork->Cdir_x, r3);
      r2 = &pCdwork->Workm;
      CompM(pCdwork->pSuper, r3, r2);
      SortGT3_neo(r2, (long *)pCdwork->Gw.Mtx1);
      Model_draw_add((long *)&pCdwork->Gw);
    }
  }
}

void Door_model_init(DOOR_WORK *pTmpDwork, ulong Model_no) {
  DOOR *pD;
  SUB_LIGHTS *pL;
  long i;
  long j;

  pD = pDoor;
  pTmpDwork->Gw.pTex = pD->Gw.pTex;
  pTmpDwork->Gw.pHandle = pD->Gw.pHandle;
  pTmpDwork->Gw.pVtx = pD->Gw.pVtx;
  pTmpDwork->Gw.pTmd = pD->Gw.pTmd;
  pTmpDwork->Gw.Tex_w = pD->Gw.Tex_w;
  pTmpDwork->Gw.Tex_h = pD->Gw.Tex_h;
  pTmpDwork->Gw.Poly_rgba = pD->Gw.Poly_rgba;
  pTmpDwork->Gw.pModel = pD->Gw.pModel;
  pTmpDwork->Gw.pModel = ((long *)pD->Gw.pTmd)[2] + Model_no * 16;
  pTmpDwork->Gw.Poly_rgba = -1;
  pL = &pTmpDwork->Gw.Lights;
  i = 0;
  for (;;) {
    float x;
    float y;
    float z;
    float Len;

    if (i >= 3) {
      break;
    }
    for (j = 0; j < 3; j++) {
      pL->L[i].Col[j] = D_COLORMATRIX.m[j][i] >> 4;
      pL->L[i].Colc[j] = D_COLORMATRIX.m[j][i] >> 4;
    }
    x = LIGHTMATRIX.m[0][i];
    y = LIGHTMATRIX.m[1][i];
    z = LIGHTMATRIX.m[2][i];
    Len = sqrtf(x * x + y * y + z * z);
    if (Len > 1.0f) {
      Len = 120.0f / Len;
    } else {
      Len = 0.0f;
    }
    pL->L[i].Dir[0] = Len * x;
    pL->L[i].Dir[1] = Len * y;
    pL->L[i].Dir[2] = Len * z;
    pL->Col[i] = 0x7d;
    pL->Colc[i] = 0x7d;
    i++;
  }
  pL->Num = 3;
}

ulong Door_model_set(SCE_TASK *pSce) {
  ulong D1;
  DOOR_WORK *A0;
  uchar *pData;

  pData = pSce->Data;
  A0 = pDwork[pData[1]];
  A0->Id = pData[2];
  A0->Type = pData[3];
  A0->Be_flg = pData[4];
  A0->Model_no = pData[5];
  D1 = A0->Attribute2 = *(ushort *)(pData + 6);
  A0->Attribute = *(short *)(pData + 8);
  A0->Pos_x = *(short *)(pData + 10);
  A0->Pos_y = *(short *)(pData + 12);
  A0->Pos_z = *(short *)(pData + 14);
  A0->Cdir_x = *(short *)(pData + 16);
  A0->Cdir_y = *(short *)(pData + 18);
  A0->Cdir_z = *(short *)(pData + 20);
  if (D1 & DOOR_A2_PARENT) {
    A0->pSuper = &pDwork[D1 & DOOR_A2_PARENT_NO]->Workm;
  } else {
    A0->pSuper = &GsIDMATRIX;
  }
  if (D1 & DOOR_A2_EXIT_SE) {
    pDoor->Sound_flg = 1;
  }
  pSce->Data = pData + 22;
  Door_model_init(A0, A0->Model_no);
  return 1;
}
