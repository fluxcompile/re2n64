#include "common/common.h"

extern SP_WORK Init_work_tbl[364];

extern uchar Com_img[];

void Windows(void) {
  extern ulong Pad_menu_flg;

  Task_suspend(0);
  Fade_off(0);
  Pad_menu_flg = Pad_menu_flg << 1 | 1;
  while (1) {
    switch (G.Window_no & 3) {
      case 0:
        Computer200();
        break;
      case 1:
        Computer613();
        break;
      default:
        goto exit;
    }
    Task_sleep(1);
  }
exit:
  Pad_menu_flg <<= 1;
  Task_signal(0);
  Main.Vloop = 2;
  Task_exit();
}

ulong Keyboard_Input(ulong Length, ulong Flg) {
  COM_WORK *pCom;
  ulong i;
  ulong Mend;

  pCom = pCom_work;
  Mend = 0;
  if (!Keyboard()) {
    return 0;
  }
  pCom->Key_input_flg = 1;
  if (pCom->Moji_code == 1) {
    pCom->nMoji = 0;
    goto Enter;
  }
  if (!Length) {
    switch (Flg) {
      case 0:
        pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
        if (pCom->Moji_code == 26) {
          pCom->nMoji = 1;
          Console_put('Y');
          goto Enter;
        }
        if (pCom->Moji_code == 15) {
          pCom->nMoji = 1;
          Console_put('N');
          goto Enter;
        }
        return 0;
      case 1:
        pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
        if (pCom->Moji_code == 2) {
          pCom->nMoji = 1;
          Console_put('A');
          goto Enter;
        }
        if (pCom->Moji_code == 3) {
          pCom->nMoji = 1;
          Console_put('B');
          goto Enter;
        }
        if (pCom->Moji_code == 4) {
          pCom->nMoji = 1;
          Console_put('C');
          goto Enter;
        }
        if (pCom->Moji_code == 5) {
          pCom->nMoji = 1;
          Console_put('D');
          goto Enter;
        }
        return 0;
      case 2:
        pCom->nMoji = 1;
        goto Enter;
    }
    return 0;
  }
  switch (pCom->Moji_code) {
    case 28:
    Enter:
      Cprint(0, "]", &Mend);
      for (i = 0; i < pCom->nMoji; i++) {
        pCom->In_buf[i] = Get_moji_code(pCom->In_buf[i]);
      }
      pCom->In_buf[i] = 0;
      pCom->nMoji = 0;
      return 1;
    case 29:
      if (pCom->nMoji) {
        pCom->Cx--;
        pCom->nMoji--;
        Console_put(' ');
      }
      break;
    default:
      if (pCom->nMoji < Length) {
        if (Flg) {
          Console_put('*');
        } else {
          Console_put(Get_moji_code(pCom->Moji_code));
        }
        pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
        pCom->Cx++;
        pCom->nMoji++;
      }
      break;
  }
  return 0;
}

void Keyboard_set(ulong Flg, ulong W, ulong H, ulong Col) {
  COM_WORK *pCom;
  SP_WORK *pSp;
  SP_WORK *pInit;

  pCom = pCom_work;
  do {
    pSp = &pCom->Sp_work[0];
    pSp->Col = Col;
  } while (0);
  pInit = &Init_work_tbl[0];
  pSp->Be_flg = Flg;
  pSp->Pos_x = pInit->Pos_x + 0x30;
  pSp->Pos_y = pInit->Pos_y + 0x8e;
  pSp->W = W;
  pSp->H = H;
  pCom->Sp_work[1].Be_flg = Flg;
  pCom->Kx = 1;
  pCom->Ky = 0;
  pCom->Key_input_flg = 0;
}

ulong Keyboard(void) {
  COM_WORK *pCom;
  ulong Key_flg;

  pCom = pCom_work;
  Key_flg = 0;
  Pad_rep_set(0xf000, 0xa02);
  if (G.System_flg & SYS_PAD_REPEAT) {
    if (G.Padd1 & PAD_UP) {
      pCom->Ky--;
      Key_flg = 1;
      if (*(ushort *)&pCom->Kx == 0x901) {
        pCom->Ky = 0;
      }
      if (pCom->Ky < 0) {
        pCom->Ky = 2;
      }
    }
    if (G.Padd1 & PAD_DOWN) {
      Key_flg = 1;
      if (++pCom->Ky >= 3) {
        pCom->Ky = 0;
      }
    }
    if (G.Padd1 & PAD_LEFT) {
      Key_flg = 1;
      if (--pCom->Kx < 0) {
        pCom->Kx = 9;
      }
    }
    if (G.Padd1 & PAD_RIGHT) {
      Key_flg = 1;
      if (++pCom->Kx >= 10) {
        pCom->Kx = 0;
      }
    }
    if (Key_flg) {
      Snd_se_stad(SE_BIT(SE_ROOM, 16, 0), 0);
    }
  }
  pCom->Kcursor_disp += pCom->Kcursor_add;
  if (pCom->Kcursor_disp == 96 || pCom->Kcursor_disp == 64) {
    pCom->Kcursor_add *= -1;
  }
  pCom->Sp_work[1].Col = pCom->Kcursor_disp;
  pCom->Sp_work[1].W = 24;
  pCom->Sp_work[1].Pos_x = pCom->Kx * 24 + 52;
  pCom->Sp_work[1].Pos_y = pCom->Ky * 24 + 154;
  pCom->Sp_work[1].U = pCom->Kx * 24 + 4;
  pCom->Sp_work[1].V = pCom->Ky * 24 + 42 - pCom->Key_input_flg;
  pCom->Sp_work[1].H = 23 - pCom->Key_input_flg;
  if (pCom->Kx == 9 && pCom->Ky > 0) {
    pCom->Sp_work[1].Pos_y = 178;
    pCom->Sp_work[1].V = 66 - pCom->Key_input_flg;
    pCom->Sp_work[1].H = 47 - pCom->Key_input_flg;
  }
  pCom->Key_input_flg = 0;
  if (G.Key_trg & KEY_CONFIRM) {
    Snd_se_stad(SE_BIT(SE_ROOM, 9, 0), 0);
    pCom->Moji_code = pCom->Ky * 10 + pCom->Kx;
    if (pCom->Moji_code == 9) {
      pCom->Moji_code = 30;
    }
    if (pCom->Moji_code < 9) {
      pCom->Moji_code++;
    }
    if (pCom->Moji_code == 19) {
      pCom->Moji_code = 29;
    }
    if (pCom->Moji_code >= 20) {
      pCom->Moji_code--;
    }
    pCom->Cursor_disp = 16;
  } else {
    pCom->Moji_code = 0;
  }
  if (G.Key_trg & KEY_CANCEL) {
    pCom->Moji_code = 1;
  }
  return pCom->Moji_code;
}

ulong Wframe_in_out(void) {
  switch (G.Up_key_rtn) {
    case 1:
      Snd_se_stad(SE_BIT(SE_ROOM, 6, 0), 0);
    case 5:
      G.Up_wnd_rtn = 0;
      G.Up_key_rtn = 5;
      if (Wframe_move(48, 142, 247, 87)) {
        return 1;
      }
      Keyboard_set(1, 247, 87, 128);
      break;
    case 2:
      Snd_se_stad(SE_BIT(SE_ROOM, 7, 0), 0);
    case 6:
      Keyboard_set(0, 0, 0, 128);
      G.Up_wnd_rtn = 1;
      G.Up_key_rtn = 6;
      if (Wframe_move(48, 142, 247, 87)) {
        return 1;
      }
      break;
    case 3:
      Snd_se_stad(SE_BIT(SE_ROOM, 6, 0), 0);
    case 7:
      G.Up_wnd_rtn = 0;
      G.Up_key_rtn = 7;
      if (Wframe_move(16, 21, 240, 120)) {
        return 1;
      }
      break;
    case 4:
      Snd_se_stad(SE_BIT(SE_ROOM, 7, 0), 0);
    case 8:
      G.Up_wnd_rtn = 1;
      G.Up_key_rtn = 8;
      if (Wframe_move(16, 21, 240, 120)) {
        return 1;
      }
      break;
  }
  G.Up_key_rtn = 0;
  return 0;
}

void Wframe_set(long x0, long y0, long x1, long y1) {
  short *p = (short *)((uchar *)pCom_work + 0x52a0 + G.Cbuf_id * 64);
  long v = -0x100;
  long i;

  for (i = 3; i >= 0; i--) {
    *(long *)(p + i * 8) = v;
  }
  p[2] = x0;
  p[4] = x1;
  p[10] = x0;
  p[12] = x1;
  p[18] = x0;
  p[20] = x0;
  p[26] = x1;
  p[28] = x1;
  p[3] = y0;
  p[5] = y0;
  p[11] = y1;
  p[13] = y1;
  p[19] = y0;
  p[21] = y1;
  p[27] = y0;
  p[29] = y1;
  i = 3;
  do {
    i--;
  } while (i >= 0);
}

ulong Wframe_move(ulong X, ulong Y, ulong W, ulong H) {
  COM_WORK *pCom;

  pCom = pCom_work;
  switch (G.Up_wnd_rtn) {
    case 0:
      if (pCom->Key_timer >= 13) {
        pCom->Key_timer = 0;
        G.Up_wnd_rtn = 0;
        return 0;
      }
      Wframe_set(X, Y, X + pCom->Key_timer * (W / 12), Y + pCom->Key_timer * (H / 12));
      pCom->Key_timer++;
      return 1;
    case 1:
      if (pCom->Key_timer >= 13) {
        pCom->Key_timer = 0;
        G.Up_wnd_rtn = 0;
        return 0;
      }
      Wframe_set(X, Y, X + W - pCom->Key_timer * W / 12, Y + H - pCom->Key_timer * H / 12);
      pCom->Key_timer++;
      return 1;
  }
}

ulong Get_moji_code(uchar Moji) {
  return Moji + 0x3f;
}

ulong Cprint(ulong Speed, uchar *pMess, ulong *Mend) {
  uchar *pBuf;
  uchar Ret_flg;
  COM_WORK *pCom;

  pCom = pCom_work;
  if (*Mend) {
    return 0;
  }
  if (pCom->pMess_start != pMess) {
    pCom->pMess_start = pMess;
    pCom->pMess = pMess;
    pCom->Wait = 1;
  }
  if (--pCom->Wait) {
    return 0;
  }
  pCom->Wait = Speed;
  Ret_flg = 0;
  while (*pCom->pMess) {
    switch (*pCom->pMess) {
      case ']':
        pCom->Cx = 0;
        pCom->Cy++;
        break;
      case '[':
        pCom->Wait = (*++pCom->pMess - '0') * 100;
        pCom->Wait += (*++pCom->pMess - '0') * 10;
        pCom->Wait += *++pCom->pMess - '0';
        pCom->pMess++;
        return 0;
      case '^':
        pCom->Cx -= (*++pCom->pMess - '0') * 10 + (*++pCom->pMess - '0');
        break;
      case '|':
        pCom->pMess++;
        pCom->Ccol = *pCom->pMess - '0';
        break;
      default:
        Ret_flg = 1;
        pBuf = &pCom->Con_buf[pCom->Cy][pCom->Cx];
        *pBuf = *pCom->pMess;
        pBuf = &pCom->Con_col_buf[pCom->Cy][pCom->Cx];
        *pBuf = pCom->Ccol;
        pCom->Cursor_disp = 16;
        pCom->Cx++;
        break;
    }
    if (pCom->Cx >= 30) {
      pCom->Cx = 0;
      pCom->Cy++;
    }
    if (pCom->Cy >= 12) {
      pCom->Cy--;
      Console_roll_up();
    }
    Snd_se_stad(SE_BIT(SE_ROOM, 16, 0), 0);
    pCom->pMess++;
    if (Speed && Ret_flg) {
      return 0;
    }
  }
  pCom->pMess_start = 0;
  *Mend = 1;
  return 1;
}

void Console_put(uchar Moji) {
  COM_WORK *pCom;
  ulong ofs;

  pCom = pCom_work;
  ofs = pCom->Cx + pCom->Cy * 30;
  pCom->Con_buf[0][ofs] = Moji;
}

char Console_roll_up(void) {
  ulong i;
  COM_WORK *pCom;

  pCom = pCom_work;
  for (i = 0; i < 11; i++) {
    Memcpy(pCom->Con_buf[i], pCom->Con_buf[i + 1], 30);
    Memcpy(pCom->Con_col_buf[i], pCom->Con_col_buf[i + 1], 30);
  }
  for (i = 0; i < 30; i++) {
    pCom->Con_buf[11][i] = ' ';
    pCom->Con_col_buf[11][i] = 0;
  }
}

void Console_clr(void) {
  ulong i;
  COM_WORK *pCom;
  uchar *pCon;
  uchar *pCol;

  pCom = pCom_work;
  pCon = pCom->Con_buf[0];
  pCol = pCom->Con_col_buf[0];
  for (i = 0; i < 360; i++) {
    *pCon++ = ' ';
    *pCol++ = 0;
  }
  pCom->Ccol = 0;
  pCom->Cy = 0;
  pCom->Cx = 0;
}

void Console_trans(ulong Be_flg) {
  COM_WORK *pCom;
  uchar *pCon;
  uchar *pCol;
  ushort Uv;
  SP_WORK *pSp;
  SP_WORK *pT;

  Gfx_sprite_reset();
  pCom = pCom_work;
  pCon = pCom->Con_buf[0];
  pCol = pCom->Con_col_buf[0];
  pSp = &pCom->Sp_work[4];
  pT = pSp;
  do {
    pT++;
    Uv = *pCon++ - 32;
    *(ulong *)&pSp->W = 0x8000a;
    Uv = (Uv >> 5) * 2560 | (Uv % 32) << 3;
    *(ulong *)&pSp->U = Swap32(Uv) + (*pCol++ << 5);
    pSp->Be_flg = Be_flg;
    pSp++;
  } while (pT < &pCom->Sp_work[364]);
  pCom->Sp_work[2].Pos_x = pCom->Cx * 8 + 16;
  pCom->Sp_work[2].Pos_y = pCom->Cy * 10 + 21;
  pCom->Cursor_disp = (pCom->Cursor_disp + 1) & 0x1f;
  pCom->Sp_work[2].Clut = pCom->Ccol;
  if (Be_flg) {
    pCom->Sp_work[2].Be_flg = pCom->Cursor_disp & 0x10;
  } else {
    pCom->Sp_work[2].Be_flg = 0;
  }
  pCom->Sp_work[3].Be_flg = Be_flg;
}

void Sprite_Trans(ulong nPacket) {
  SPRT *pP;
  SP_WORK *pSp;
  SP_WORK *pSp_end;
  COM_WORK *pCom;
  SPRT last;

  Gfx_sprite_reset();
  pCom = pCom_work;
  pP = (SPRT *)pCom->Packet[G.Cbuf_id];
  pSp = pCom->Sp_work;
  pSp_end = pSp + nPacket;
  do {
    if (pSp->Be_flg) {
      *(ulong *)&pP->r0 = (pSp->Semi << 24) + 0x64000000 + pSp->Col + (pSp->Col << 8) + (pSp->Col << 16);
      *(ulong *)&pP->x0 = *(ulong *)&pSp->Pos_x;
      *(ulong *)&pP->w = *(ulong *)&pSp->W;
      *(ulong *)&pP->u0 = *(ulong *)&pSp->U;
      if (pSp->Semi) {
        pP->code = 2;
      } else {
        pP->code = 0;
      }
      pP->pImg = Com_img;
      if (pSp == &pCom->Sp_work[2]) {
        last = *pP;
      } else {
        G.pOt0 = Gfx_sprite(G.pOt0, pP, 0, 0);
      }
      pP++;
    }
    pSp++;
  } while (pSp < pSp_end);
  if (pCom->Sp_work[2].Be_flg) {
    G.pOt0 = Gfx_sprite(G.pOt0, &last, 0, 0);
  }
  Dr_mode_set();
}

void Set_sp_work(ulong *pDst, SP_WORK *pSp) {
  pDst[0] = ((ulong *)pSp)[0];
  pDst[1] = ((ulong *)pSp)[1];
  pDst[2] = ((ulong *)pSp)[2] + pSp->Clut;
  pDst[3] = (pSp->Pri << 24) + (pSp->Semi << 16) + (pSp->Col << 8) + pSp->Be_flg;
}

long Dr_mode_set(void) {
  long i = 8;

  do {
    i--;
  } while (i);
}
