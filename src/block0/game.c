#include "common/common.h"
#define F3DEX_GBI_2
#include "block0/n64gfx.h"

extern short Snd_door_ready;
void Door_main(void);
void Cut_set(long Cut);
void func_8009B21C(void);
extern long Pl_emd_overflow;
extern long Dbg_retrace_flg;
extern long Frame_retraces;
extern long View_cur_no;
extern long Dbg_info_flg;
extern const char *pBuild_stamp;
extern long Free_work_min;
extern long Dl1_max_used;
extern long Dl2_max_used;
extern long Dl_max_used;
void Windows(void);
void Title();
void Pollhost_wait(void);

static const char Str_FixedList_SubMenuFxn_800BA250[] = "cFixedList_ tSubMenuFxn add failed.\n";
static const char Str_FixedList_Vptr_800BA278[] = "cFixedList_ tVptr add failed.\n";
static const char Str_FixedList_Cptr_800BA298[] = "cFixedList_ tCptr add failed.\n";
static const char Str_DevMenuUI_Working_800BA2B8[] = "cDevMenuUI_State_Working";
static const char Str_DevMenuUI_Selecting_800BA2D4[] = "cDevMenuUI_State_Selecting";

ulong Hide_work_no = 255;
char Timer_digit_tbl[9] = {0, 3, 6, 1, 4, 7, 2, 5, 9};
char Rnd_option_bak = -1;
ushort D_801314C6 = 0x0000;
long Door_anim_flg = 1;
long Disp_resume_flg = 1;
Vtx D_801314D0[8] = {
  {{{-549, 0, -297}, 0, {0, 0}, {255, 0, 0, 0}}},
  {{{549, 0, -297}, 0, {0, 0}, {0, 0, 255, 0}}},
  {{{549, -3024, -297}, 0, {0, 0}, {255, 0, 0, 0}}},
  {{{-549, -3024, -297}, 0, {0, 0}, {0, 255, 0, 0}}},
  {{{-549, 0, 297}, 0, {0, 0}, {0, 0, 255, 0}}},
  {{{549, 0, 297}, 0, {0, 0}, {255, 0, 0, 0}}},
  {{{549, -3024, 297}, 0, {0, 0}, {0, 0, 255, 0}}},
  {{{-549, -3024, 297}, 0, {0, 0}, {255, 0, 0, 0}}}
};
GEOM Geom = {{0}};
GAME Game = {
  0, 0, 0, {0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
  },
  0, 0, 0, 0, 0,
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0
  },
  0, 0
};
int Stop_bak BSS = {0};
ulong Status_flg_old BSS = {0};
uchar D_8013A3F8[0x8] BSS = {0};
VECTOR V BSS = {0};
VECTOR Kpos BSS = {0};
SVECTOR Kofs BSS = {0};
uchar D_8013A428[0x8] BSS = {0};

void func_800995E0(void) {
  func_8009B21C();
}

void Game_loop(void) {
  GLOBAL *pG;
  short Time_cnt;
  short Time2;
  char Buf[24];
  ulong Col;
  ulong Ck;
  KAGE_WORK *pKage;
  ENEMY_WORK *pPl;
  long x;
  long z;
  ENEMY_WORK *pEm;
  ENEMY_WORK **ppEm;

  pG = &G;
  Title_game_init();
  Bg_buf0_no = -1;
  Bg_buf1_no = -1;
  func_800995E0();
  if (pG->System_flg & SYS_DEMO) {
    Rumble_reset_flg = 1;
  }
  Task_sleep(1);
  Time_cnt = 0;
  Time2 = 8;
  pG->Stop_flg = 0;
  Stop_bak = 0;
  Pad_menu_flg <<= 1;
  goto Door_in;
  while (1) {
    if (!(G.System_flg & SYS_GAME)) {
      break;
    }
    if (Pl_emd_overflow) {
      Print8(10, 50, 0, 0, "PL EMD AREA overflow by %d bytes", Pl_emd_overflow);
    }
    if (0) {
      Print8(10, 60, 0, 0, "ROOM AREA overflow by %d bytes", 0);
    }
    if (Dbg_retrace_flg) {
      switch (Frame_retraces) {
        case 0:
        case 1:
        case 2:
          sprintf(Buf, "%2d:     ", View_cur_no);
          break;
        case 3:
          sprintf(Buf, "%2d:  XXX", View_cur_no);
          break;
        case 4:
          sprintf(Buf, "%2d: XXXX", View_cur_no);
          break;
        default:
          sprintf(Buf, "%2d:XXXXX", View_cur_no);
          break;
      }
      Print8(200, 20, 0, 0, "%s", Buf);
    }
    if (Dbg_info_flg) {
      sprintf(Buf, "%1x%02x%1x", G.Stage_no + 1, G.Room_no, G.Cut_no);
      Print8(190, 35, 0, 0, Buf);
      sprintf(Buf, "%s", pBuild_stamp);
      Print8(190, 50, 0, 0, Buf);
      sprintf(Buf, "0x%08x", Heap_remain());
      Print8(190, 65, 0, 0, Buf);
      sprintf(Buf, "0x%08x", Free_work_min);
      Print8(190, 80, 0, 0, Buf);
      sprintf(Buf, "0x%08x", Free_work_min);
      Print8(190, 80, 0, 0, Buf);
      sprintf(Buf, "%04x %04x", Dl_max_used, Dl1_max_used);
      Print8(190, 95, 0, 0, Buf);
      sprintf(Buf, "%04x", Dl2_max_used);
      Print8(190, 110, 0, 0, Buf);
    }
    Game.Move_flg = 0;
    if (Main.Padoff_stop_flg) {
      goto Trans;
    }
    if (G.System_flg & SYS_TIME_UP) {
      do { Time_cnt++; } while (0);
      if (Time_cnt != 16) {
        goto Trans;
      }
      Task_lexecute(1, LD_TASK_DIE_DEMO);
      Moji.Mess_flg = 0;
      Time_cnt = -30000;
      goto Trans;
    }
    if ((G.System_flg & SYS_DEMO) && !Game.Doordemo_flg && pG->Pdemo_cnt > Game.Pdemo_len) {
      pG->Key_idx = Game.Key_idx_save;
      G.Stop_flg |= STOP_ALL;
      if (Main.Pdemo_skip) {
        Fade_set(512, 0x800, 7, 1);
      } else {
        Fade_set(512, 512, 7, 1);
      }
      Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    }
    switch (Game.Doordemo_flg) {
      case DOORDEMO_REQ:
        if (Moji.Mess_flg & MESSF_ACTIVE) {
          break;
        }
        if (!Fade_status(0)) {
          break;
        }
        G.Stop_flg |= STOP_ALL;
        if (!(G.Status_flg & STAT_STATUS_SCREEN) && !(G.System_flg & SYS_SAVE)) {
          G.System_flg |= SYS_DOOR_FADE;
          Bg_set_mode(1, 0);
          pG->Stop_flg = 0;
          Stop_bak = 0;
          G.System_flg |= SYS_ROOM_CHG;
          Set_door();
          goto Door_out;
        }
        Fade_set(512, 6144, 7, 1);
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
      case DOORDEMO_FADE_OUT:
        if (!Fade_status(0)) {
          break;
        }
        Fade_set(512, 0, 7, 1);
        Fade_adjust(0, 32767, 0xffff, 0);
        Task_sleep(2);
        if ((G.System_flg & SYS_DEMO) && pG->Pdemo_cnt > Game.Pdemo_len) {
          Snd_se_voice_clr();
          goto Exit;
        }
        pG->Stop_flg = 0;
        Stop_bak = 0;
        G.System_flg |= SYS_ROOM_CHG;
        if (G.Status_flg & STAT_STATUS_SCREEN) {
          if (G.System_flg & SYS_CONFIG) {
            G.System_flg &= ~SYS_CONFIG;
            Rumble_clear();
            Rumble_reset_flg = 1;
            Task_lexecute(1, LD_TASK_CONFIG);
          } else {
            Rumble_clear();
            Rumble_reset_flg = 1;
            Task_lexecute(1, LD_TASK_STATUS);
            Task_sleep(1);
          }
          Stop_bak = Game.Stop_bak;
          Game.Stop_bak = 0;
          G.Status_flg &= ~STAT_STATUS_LOCK;
          G.Status_flg &= ~STAT_STATUS_SCREEN;
        } else if (G.System_flg & SYS_SAVE) {
          G.System_flg &= ~SYS_SAVE;
          Task_lexecute(1, LD_TASK_MEM_CARD);
          Stop_bak = Game.Stop_bak;
          Game.Stop_bak = 0;
          Task_sleep(1);
          Game.Doordemo_flg = DOORDEMO_ENTER;
          G.System_flg &= ~SYS_CARD_LOAD;
          goto Door_in;
        }
        Task_sleep(1);
        Game.Doordemo_flg = DOORDEMO_ENTER;
      case DOORDEMO_ENTER:
      Door_in:
        pG->pEm = (ENEMY_WORK *)&pG->Player;
        SET_ROUTINE(&pG->Player, RT_INIT, 0, 0, 0);
        Player_move((ENEMY_WORK *)&pG->Player);
      Door_out:
        Stop_bak |= pG->Stop_flg;
        G.System_flg &= ~SYS_ROOM_CHG;
        G.Stop_flg |= (STOP_ALL & ~STOP_ESP);
        if (!Movie_fade_ck()) {
          Fade_set(512, -6144, 7, 1);
        }
        if ((G.System_flg & SYS_SURVIVOR) && pG->Stage_no == 0 && pG->Room_no == 0x1c) {
          if (Time_cnt == 0) {
            pG->Count_down_timer--;
            Time_cnt = 29;
          } else {
            do { Time_cnt--; } while (0);
          }
          Time2 = Time_cnt;
        }
        Game.Doordemo_flg = DOORDEMO_FADE_IN;
        break;
      case DOORDEMO_STOP:
        Game.Doordemo_flg = DOORDEMO_FADE_IN;
        G.Stop_flg |= STOP_ALL;
        break;
      case DOORDEMO_FADE_IN:
        if (!Fade_status(0)) {
          pG->Stop_flg = Stop_bak;
          Game.Doordemo_flg = DOORDEMO_NONE;
        }
        break;
      case DOORDEMO_HOLD:
        while (Game.Doordemo_flg == DOORDEMO_HOLD) {
          Task_sleep(1);
        }
        break;
      case DOORDEMO_WINDOWS:
        Task_execute(1, Windows);
        Game.Doordemo_flg = DOORDEMO_NONE;
        goto Next;
    }
    if (!(G.Status_flg & STAT_TIMER_OFF)) {
      if (G.Status_flg & STAT_TIMER) {
        Col = 1;
        if (G.System_flg & SYS_SURVIVOR) {
          if (Time_cnt >= 30 || !(Status_flg_old & STAT_TIMER)) {
            pG->Count_down_timer++;
            Time_cnt = 0;
            Time2 = 0;
          }
          Print14(104, 32, 0, 2, "%2d^%d%d=%d%d", (short)(pG->Count_down_timer / 60),
                  (short)(pG->Count_down_timer % 60 / 10),
                  (short)(pG->Count_down_timer % 60 % 10), (short)(Time_cnt / 3), Timer_digit_tbl[(short)(Time2 % 9)]);
          if (pG->Count_down_timer == 5999 && Time_cnt == 27) {
            Time2 = 8;
          } else if (!Game.Doordemo_flg && Fade_status(0) && (pG->Stage_no != 0 || pG->Room_no != 0x1c)) {
            Time_cnt++;
            Time2 = Time_cnt;
          }
        } else {
          if (Time_cnt >= 30 || !(Status_flg_old & STAT_TIMER)) {
            Time_cnt = 0;
            pG->Count_down_timer--;
            Time2 = 8;
          }
          if (pG->Count_down_timer < 60) {
            Col = 2;
          }
          if (pG->Count_down_timer >= 0) {
            Print14(104, 32, Col, 2, "%2d^%d%d=%d%d", (short)(pG->Count_down_timer / 60),
                    (short)(pG->Count_down_timer % 60 / 10), (short)(pG->Count_down_timer % 60 % 10),
                    9 - (short)(Time_cnt / 3), Time2);
          } else {
            Print14(104, 32, 2, 0, " 0^00=00");
          }
          if (pG->Count_down_timer < 0) {
            Ck = !Game.Doordemo_flg && Fade_status(0) && !Task_status(1);
            if (Ck) {
              G.Status_flg &= ~STAT_TIMER;
              G.System_flg |= SYS_TIME_UP;
              Time_cnt = 0;
              Time2 = 0;
            }
            goto Trans;
          }
          if (!Game.Doordemo_flg && Fade_status(0)) {
            Time_cnt++;
            Time2 -= 3;
            if (Time2 <= 0) {
              Time2 = 8;
            }
          }
        }
      }
      Status_flg_old = pG->Status_flg;
      if (pG->Front_func) {
        pG->Front_func();
      }
      if (!(G.Status_flg & STAT_CUT_LOCK)) {
        Cut_check(0);
      }
      Sce_scheduler();
      if (!Task_status(1) && !Main.Bg_chg_flg && !Game.Doordemo_flg && !(G.Status_flg & STAT_STATUS_LOCK) &&
          !(G.Stop_flg & STOP_PAD) && !pG->Player.Damage_cnt && !(G.System_flg & (SYS_PL_DEAD | SYS_MOVIE))) {
        if ((G.Padd1_trg & PAD_C_UP) && !(G.Status_flg & STAT_STATUS_SCREEN)) {
          G.System_flg |= SYS_CONFIG;
          G.Status_flg |= STAT_STATUS_SCREEN;
        }
        if ((G.Key_trg & KEY_STATUS) && !(G.Status_flg & STAT_EVENT)) {
          G.Status_flg |= STAT_STATUS_SCREEN;
        }
        if ((G.Padd1_trg & PAD_C_LEFT) && !(G.Status_flg & STAT_EVENT)) {
          G.Status_flg |= STAT_STATUS_SCREEN;
          St.St_type = ST_TYPE_MAP;
        }
        if (G.Status_flg & STAT_STATUS_SCREEN) {
          G.Status_flg |= STAT_STATUS_LOCK;
          Game.Stop_bak = pG->Stop_flg;
          Game.Doordemo_flg = DOORDEMO_REQ;
          G.Stop_flg |= STOP_ALL;
          if (St.St_type != ST_TYPE_PICKUP) {
            Snd_se_stad(SE_BIT(SE_CORE, 6, 0), 0);
          }
          goto Trans;
        }
      }
      SetSpadStack();
      Game.Move_flg |= GMOVEF_MOVED;
      pPl = (ENEMY_WORK *)&pG->Player;
      pG->Room_enemy_flg &= 0xff;
      for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
        pEm = *ppEm;
        pG->pEm = pEm;
        if ((pEm->Be_flg & BE_ACTIVE) && !(pEm->Type & TYPE_NO_MOVE)) {
          x = pEm->Pos_x - pPl->Pos_x;
          z = pEm->Pos_z - pPl->Pos_z;
          pEm->L_pl = SquareRoot0(x * x + z * z);
          pG->Em_move_tbl[pEm->Id - 0x10](pEm);
        }
      }
      pG->pEm = pEm = (ENEMY_WORK *)&pG->Player;
      if (!(pEm->Type & TYPE_NO_MOVE)) {
        Player_move(pEm);
        Oba_ck_em2(pEm);
        Sca_ck_em(pEm, 0x8000);
        Set_front_pos(pEm);
        V.vx = pEm->Fpos_x;
        V.vz = pEm->Fpos_z;
        pEm->Sca_info |= Sca_ck_hit(&V, 450, 1 << pEm->nFloor, 0x8000) << 16;
      }
      Om_move();
      Sce_at();
      if (pG->Back_func) {
        pG->Back_func();
      }
    }
    if ((G.System_flg & SYS_PL_DEAD) && !Task_status(1) && !Main.Bg_chg_flg) {
      Task_lexecute(1, LD_TASK_DIE_DEMO);
      G.System_flg &= ~SYS_PL_DEAD;
    }
  Trans:
    if (G.Status_flg & STAT_MIRROR) {
      Mirror_matrix_set();
    }
    if (!(G.System_flg & SYS_DIE_SPR)) {
      Psp_trans();
    }
    if (Game.Plight_flg & PLIGHT_ON) {
      Gun_light_set();
    }
    {
      ENEMY_WORK *pEm;
      ENEMY_WORK **ppEm;

      Gfx_3d_start(0);
      ppEm = &pG->pEnemy[0];
      while (1) {
        if (ppEm == pG->ppEnemy_end) {
          break;
        }
        pEm = *ppEm;
        pG->pEm = pEm;
        if (pEm->Work_no != Hide_work_no && (pEm->Be_flg & BE_ACTIVE)) {
          ENEMY_WORK *pP;
          long f;

          pKage = pEm->pKage_work;
          pP = (ENEMY_WORK *)&pG->Player;
          do {
            do {
              do {
                f = pEm == pP;
              } while (0);
            } while (0);
          } while (0);
          if (f) {
            Kofs.vx = pEm->Kage_ofs;
            Kofs.vz = 0;
            Rot_vector(pEm->Cdir_y, &Kofs, &Kofs);
            Kpos.vx = pKage->pPos->vx + Kofs.vx;
            Kpos.vy = pKage->pPos->vy;
            Kpos.vz = pKage->pPos->vz + Kofs.vz;
            pEm->Ground = Sca_get_ground(&Kpos, 0, pEm->Sc_id << 8, 0);
          } else {
            pEm->Ground = Sca_get_ground(pKage->pPos, 0, pEm->Sc_id << 8, 0);
          }
          if (pEm->pTbefore_func) {
            pEm->pTbefore_func(pEm);
          }
          Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->Pos_x);
          if (G.Status_flg & STAT_MIRROR) {
            Mirror_trans(pEm);
          }
          MulKage(pKage, (short)(pEm->Ground + 2), pEm->Cdir_y, (pEm->Be_flg & BE_NO_SHADOW) >> 9);
          if (pEm->pTafter_func) {
            pEm->pTafter_func(pEm);
          }
          pEm->Old_x = pEm->Pos_x;
          pEm->Old_y = pEm->Pos_y;
          pEm->Old_z = pEm->Pos_z;
          pEm->Old_x2 = pEm->Atd[0].X;
          pEm->Old_y2 = pEm->Atd[0].Y;
          pEm->Old_z2 = pEm->Atd[0].Z;
        }
        ppEm++;
      }
    }
    Om_trans();
    Model_flush();
    if (Game.Plight_flg) {
      Gun_light_reset();
    }
    Gfx_frame_start();
    if (Game.Move_flg) {
      Esp_move();
    }
    Prim_trans();
    Kage_work_sort();
    Scr_effect();
  Next:
    if (G.System_flg & SYS_ENDING) {
      Bg_set_mode(2, 1);
    }
    Task_sleep(1);
    if (G.System_flg & SYS_ENDING) {
      Task_lchain(LD_TASK_ENDING);
    }
  }
  if (!(G.System_flg & SYS_SURVIVOR) && !(G.Status_flg & STAT_SCENARIO_B) &&
      (G.System_flg & (SYS_NEW_GAME | 0x80)) == SYS_NEW_GAME &&
      !Flg_ck(pG->Common_flg, COM_HALL_ENTERED) && !pG->Save_cnt) {
    G.System_flg |= 0x80;
  }
Exit:
  Rumble_clear();
  Bg_set_mode(2, 1);
  Pad_menu_flg >>= 1;
  if ((G.System_flg & SYS_DEMO) && !Main.Pdemo_skip) {
    Game_state_clr();
    Main.Pollhost_flg = 0;
    G.System_flg |= SYS_OPENING_MOVIE;
    Task_execute(1, Pollhost_wait);
  } else {
    Main.Pdemo_skip = 1;
    Game_state_clr();
    Task_chain(Title);
    return;
  }
  Task_chain(Title);
}

void Pollhost_wait(void) {
  while (!Main.Pollhost_flg) {
    Task_sleep(1);
  }
  Main.Pollhost_flg = 0;
  Task_exit();
}

void Set_door(void) {
  Rumble_clear();
  while (G.System_flg & SYS_DOOR_FADE) {
    Task_sleep(1);
  }
  if (Door_anim_flg) {
    Snd_door_ready = 0;
    Task_execute(1, Door_main);
  }
  Task_sleep(1);
  G.Player.Pos_x = G.Player.Sca_old_x = G.Player.Old_x = G.pSce_aot_on->Next_pos_x;
  G.Player.Pos_y = G.Player.Old_y = G.pSce_aot_on->Next_pos_y;
  G.Player.Pos_z = G.Player.Sca_old_z = G.Player.Old_z = G.pSce_aot_on->Next_pos_z;
  G.Player.Cdir_y = G.pSce_aot_on->Next_cdir_y;
  G.Player.nFloor = G.pSce_aot_on->Next_nfloor;
  G.Player.Ground = G.Player.nFloor * -1800;
  Cut_set(G.pSce_aot_on->Next_cut);
  G.Room_no_old = G.Room_no + (G.Stage_no + 1) * 0x100;
  G.Room_no = G.pSce_aot_on->Next_room;
  if (G.Stage_no != G.pSce_aot_on->Next_stage) {
    G.Stage_no = G.pSce_aot_on->Next_stage;
    Set_stage();
  }
  Snd_bgm_room_set();
  Kage_work_init();
  Set_room();
  while (G.System_flg & SYS_DOOR) {
    Task_sleep(1);
  }
  Cut_change(G.Cut_no);
  Pl_view_dir_set();
  Bg_set_mode(0, 0);
  Cut_check(1);
  Main.Bg_chg_flg = 1;
  Task_sleep(1);
  if (G.Status_flg & 0x400000) {
    G.Status_flg &= ~0x400000;
  }
}

void Gun_light_set(void) {
  LIGHT_CUT_DATA *pLight;
  SVECTOR Sv;

  pLight = &G.pRoom->pLight[G.Cut_no];
  Memcpy(Game.Plight_bak, pLight, sizeof(LIGHT_CUT_DATA));
  pLight->Mode[2] = 0;
  pLight->L[2] = 1;
  if (!(Game.Plight_flg & PLIGHT_POS_SET)) {
    Sv.vx = 1200;
    Sv.vy = 0;
    Sv.vz = 0;
    Rot_vector(G.Player.Cdir_y, &Sv, &Sv);
    Game.Plight_pos.vy = -2400;
    Game.Plight_col[0] = 255;
    Game.Plight_col[1] = 230;
    Game.Plight_col[2] = 160;
    Game.Plight_pos.vx = G.Player.Pos_x + Sv.vx;
    Game.Plight_pos.vz = G.Player.Pos_z + Sv.vz;
  }
  switch (Game.Plight_cnt) {
    case 0:
      if (pLight->Col[2][0] < Game.Plight_col[0]) {
        pLight->Col[2][0] = Game.Plight_col[0];
      }
      if (pLight->Col[2][1] < Game.Plight_col[1]) {
        pLight->Col[2][1] = Game.Plight_col[1];
      }
      if (pLight->Col[2][2] < Game.Plight_col[2]) {
        pLight->Col[2][2] = Game.Plight_col[2];
      }
      Game.Plight_cnt++;
      break;
    case 1:
      if (pLight->Col[2][0] < Game.Plight_col[0] >> 1) {
        pLight->Col[2][0] = Game.Plight_col[0] >> 1;
      }
      if (pLight->Col[2][1] < Game.Plight_col[1] >> 1) {
        pLight->Col[2][1] = Game.Plight_col[1] >> 1;
      }
      if (pLight->Col[2][2] < Game.Plight_col[2] >> 1) {
        pLight->Col[2][2] = Game.Plight_col[2] >> 1;
      }
      Game.Plight_cnt++;
      break;
  }
  pLight->Pos[2][0] = Game.Plight_pos.vx;
  pLight->Pos[2][1] = Game.Plight_pos.vy;
  pLight->Pos[2][2] = Game.Plight_pos.vz;
  pLight->L[2] = 6000;
}

void Gun_light_reset(void) {
  Memcpy(&G.pRoom->pLight[G.Cut_no], Game.Plight_bak, sizeof(LIGHT_CUT_DATA));
  if (Game.Plight_cnt > 1) {
    Game.Plight_flg = 0;
    Game.Plight_cnt = 0;
  }
}

void Rnd_option_keep(void) {
  if (Rnd_option_bak == -1) {
    Rnd_option_bak = G.Option_flg >> OPT_RANDOM_SHIFT;
  } else {
    G.Option_flg = (G.Option_flg & (OPT_BLOOD_MASK | OPT_VIOLENCE_MASK)) | ((Rnd_option_bak & 0xf) << OPT_RANDOM_SHIFT);
  }
}

void func_8009B21C(void) {
}

ulong Movie_fade_ck(void) {
  return Flg_ck(G.Common_flg, COM_MOVIE_FADE_IN) != 0;
}
