.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

nonmatching Watch_set, 0x10

glabel Watch_set
    /* 1070 800004F0 40849000 */  mtc0       $a0, $18 /* handwritten instruction */
    /* 1074 800004F4 40809800 */  mtc0       $zero, $19 /* handwritten instruction */
    /* 1078 800004F8 03E00008 */  jr         $ra
    /* 107C 800004FC 00000000 */   nop
endlabel Watch_set

/* Handwritten function */

nonmatching Count_get, 0xC

glabel Count_get
    /* 1080 80000500 40024800 */  mfc0       $v0, $9 /* handwritten instruction */
    /* 1084 80000504 03E00008 */  jr         $ra
    /* 1088 80000508 00000000 */   nop
endlabel Count_get

/* Handwritten function */

nonmatching Count_set, 0xC

glabel Count_set
    /* 108C 8000050C 40844800 */  mtc0       $a0, $9 /* handwritten instruction */
    /* 1090 80000510 03E00008 */  jr         $ra
    /* 1094 80000514 00000000 */   nop
endlabel Count_set

nonmatching Idle_loop, 0x8

glabel Idle_loop
    /* 1098 80000518 1000FFFF */  b          Idle_loop
    /* 109C 8000051C 64840001 */   daddiu    $a0, $a0, 0x1
endlabel Idle_loop
