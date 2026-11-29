.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

nonmatching func_80000480, 0x6C

glabel func_80000480
    /* 1000 80000480 3C1D803F */  lui        $sp, (0x803FFFF0 >> 16)
    /* 1004 80000484 37BDFFF0 */  ori        $sp, $sp, (0x803FFFF0 & 0xFFFF)
    /* 1008 80000488 3C088001 */  lui        $t0, %hi(Boot_heap_base)
    /* 100C 8000048C 250838A0 */  addiu      $t0, $t0, %lo(Boot_heap_base)
    /* 1010 80000490 3C098002 */  lui        $t1, %hi(rspbootTextStart)
    /* 1014 80000494 25298A80 */  addiu      $t1, $t1, %lo(rspbootTextStart)
    /* 1018 80000498 11090005 */  beq        $t0, $t1, .L800004B0
    /* 101C 8000049C 00000000 */   nop
  .L800004A0:
    /* 1020 800004A0 25080004 */  addiu      $t0, $t0, 0x4
    /* 1024 800004A4 0109082B */  sltu       $at, $t0, $t1
    /* 1028 800004A8 1420FFFD */  bnez       $at, .L800004A0
    /* 102C 800004AC AD00FFFC */   sw        $zero, -0x4($t0)
  .L800004B0:
    /* 1030 800004B0 3C088001 */  lui        $t0, %hi(Boot_heap_base)
    /* 1034 800004B4 250838A0 */  addiu      $t0, $t0, %lo(Boot_heap_base)
    /* 1038 800004B8 3C098001 */  lui        $t1, %hi(Boot_heap_base)
    /* 103C 800004BC 252938A0 */  addiu      $t1, $t1, %lo(Boot_heap_base)
    /* 1040 800004C0 11090005 */  beq        $t0, $t1, .L800004D8
    /* 1044 800004C4 00000000 */   nop
  .L800004C8:
    /* 1048 800004C8 25080004 */  addiu      $t0, $t0, 0x4
    /* 104C 800004CC 0109082B */  sltu       $at, $t0, $t1
    /* 1050 800004D0 1420FFFD */  bnez       $at, .L800004C8
    /* 1054 800004D4 AD00FFFC */   sw        $zero, -0x4($t0)
  .L800004D8:
    /* 1058 800004D8 3C1C0000 */  lui        $gp, (0x0 >> 16)
    /* 105C 800004DC 279C0000 */  addiu      $gp, $gp, 0x0
    /* 1060 800004E0 0C000148 */  jal        Boot_main
    /* 1064 800004E4 00000000 */   nop
    /* 1068 800004E8 0001008D */  break      1, 2
endlabel func_80000480
    /* 106C 800004EC 00000000 */  nop

/* Handwritten function */
