.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

nonmatching __osExceptionPreamble, 0x624

glabel __osExceptionPreamble
    /* 1240 800006C0 3C1A8000 */  lui        $k0, %hi(__osException) /* handwritten instruction */
    /* 1244 800006C4 275A06D0 */  addiu      $k0, $k0, %lo(__osException) /* handwritten instruction */
    /* 1248 800006C8 03400008 */  jr         $k0
    /* 124C 800006CC 00000000 */   nop
  alabel __osException
    /* 1250 800006D0 3C1A8001 */  lui        $k0, %hi(__osThreadSave) /* handwritten instruction */
    /* 1254 800006D4 275A5000 */  addiu      $k0, $k0, %lo(__osThreadSave) /* handwritten instruction */
    /* 1258 800006D8 FF410020 */  sd         $at, 0x20($k0) /* handwritten instruction */
    /* 125C 800006DC 401B6000 */  mfc0       $k1, $12 /* handwritten instruction */
    /* 1260 800006E0 AF5B0118 */  sw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1264 800006E4 2401FFFC */  addiu      $at, $zero, -0x4
    /* 1268 800006E8 0361D824 */  and        $k1, $k1, $at
    /* 126C 800006EC 409B6000 */  mtc0       $k1, $12 /* handwritten instruction */
    /* 1270 800006F0 FF480058 */  sd         $t0, 0x58($k0) /* handwritten instruction */
    /* 1274 800006F4 FF490060 */  sd         $t1, 0x60($k0) /* handwritten instruction */
    /* 1278 800006F8 FF4A0068 */  sd         $t2, 0x68($k0) /* handwritten instruction */
    /* 127C 800006FC AF400018 */  sw         $zero, 0x18($k0) /* handwritten instruction */
    /* 1280 80000700 40086800 */  mfc0       $t0, $13 /* handwritten instruction */
    /* 1284 80000704 3C018001 */  lui        $at, %hi(D_80012140)
    /* 1288 80000708 64212140 */  daddiu     $at, $at, %lo(D_80012140)
    /* 128C 8000070C 8C290000 */  lw         $t1, 0x0($at)
    /* 1290 80000710 11200013 */  beqz       $t1, .L80000760
    /* 1294 80000714 8C2A0004 */   lw        $t2, 0x4($at)
    /* 1298 80000718 012A502A */  slt        $t2, $t1, $t2
    /* 129C 8000071C 11400010 */  beqz       $t2, .L80000760
    /* 12A0 80000720 00000000 */   nop
    /* 12A4 80000724 212A0010 */  addi       $t2, $t1, 0x10 /* handwritten instruction */
    /* 12A8 80000728 AC2A0000 */  sw         $t2, 0x0($at)
    /* 12AC 8000072C 34010001 */  ori        $at, $zero, 0x1
    /* 12B0 80000730 400A4800 */  mfc0       $t2, $9 /* handwritten instruction */
    /* 12B4 80000734 AD210008 */  sw         $at, 0x8($t1)
    /* 12B8 80000738 AD2A0004 */  sw         $t2, 0x4($t1)
    /* 12BC 8000073C 3C01A430 */  lui        $at, %hi(D_A4300004)
    /* 12C0 80000740 8C210004 */  lw         $at, %lo(D_A4300004)($at)
    /* 12C4 80000744 00010C00 */  sll        $at, $at, 16
    /* 12C8 80000748 3C0AFF00 */  lui        $t2, (0xFF00FFFF >> 16)
    /* 12CC 8000074C 354AFFFF */  ori        $t2, $t2, (0xFF00FFFF & 0xFFFF)
    /* 12D0 80000750 01485024 */  and        $t2, $t2, $t0
    /* 12D4 80000754 01415025 */  or         $t2, $t2, $at
    /* 12D8 80000758 AD2A000C */  sw         $t2, 0xC($t1)
    /* 12DC 8000075C AD3B0000 */  sw         $k1, 0x0($t1) /* handwritten instruction */
  .L80000760:
    /* 12E0 80000760 03404025 */  or         $t0, $k0, $zero
    /* 12E4 80000764 3C1A8001 */  lui        $k0, %hi(__osRunningThread) /* handwritten instruction */
    /* 12E8 80000768 8F5A2950 */  lw         $k0, %lo(__osRunningThread)($k0) /* handwritten instruction */
    /* 12EC 8000076C DD090020 */  ld         $t1, 0x20($t0)
    /* 12F0 80000770 FF490020 */  sd         $t1, 0x20($k0) /* handwritten instruction */
    /* 12F4 80000774 DD090118 */  ld         $t1, 0x118($t0)
    /* 12F8 80000778 FF490118 */  sd         $t1, 0x118($k0) /* handwritten instruction */
    /* 12FC 8000077C DD090058 */  ld         $t1, 0x58($t0)
    /* 1300 80000780 FF490058 */  sd         $t1, 0x58($k0) /* handwritten instruction */
    /* 1304 80000784 DD090060 */  ld         $t1, 0x60($t0)
    /* 1308 80000788 FF490060 */  sd         $t1, 0x60($k0) /* handwritten instruction */
    /* 130C 8000078C DD090068 */  ld         $t1, 0x68($t0)
    /* 1310 80000790 FF490068 */  sd         $t1, 0x68($k0) /* handwritten instruction */
    /* 1314 80000794 FF420028 */  sd         $v0, 0x28($k0) /* handwritten instruction */
    /* 1318 80000798 FF430030 */  sd         $v1, 0x30($k0) /* handwritten instruction */
    /* 131C 8000079C FF440038 */  sd         $a0, 0x38($k0) /* handwritten instruction */
    /* 1320 800007A0 FF450040 */  sd         $a1, 0x40($k0) /* handwritten instruction */
    /* 1324 800007A4 FF460048 */  sd         $a2, 0x48($k0) /* handwritten instruction */
    /* 1328 800007A8 FF470050 */  sd         $a3, 0x50($k0) /* handwritten instruction */
    /* 132C 800007AC FF4B0070 */  sd         $t3, 0x70($k0) /* handwritten instruction */
    /* 1330 800007B0 FF4C0078 */  sd         $t4, 0x78($k0) /* handwritten instruction */
    /* 1334 800007B4 FF4D0080 */  sd         $t5, 0x80($k0) /* handwritten instruction */
    /* 1338 800007B8 FF4E0088 */  sd         $t6, 0x88($k0) /* handwritten instruction */
    /* 133C 800007BC FF4F0090 */  sd         $t7, 0x90($k0) /* handwritten instruction */
    /* 1340 800007C0 FF500098 */  sd         $s0, 0x98($k0) /* handwritten instruction */
    /* 1344 800007C4 FF5100A0 */  sd         $s1, 0xA0($k0) /* handwritten instruction */
    /* 1348 800007C8 FF5200A8 */  sd         $s2, 0xA8($k0) /* handwritten instruction */
    /* 134C 800007CC FF5300B0 */  sd         $s3, 0xB0($k0) /* handwritten instruction */
    /* 1350 800007D0 FF5400B8 */  sd         $s4, 0xB8($k0) /* handwritten instruction */
    /* 1354 800007D4 FF5500C0 */  sd         $s5, 0xC0($k0) /* handwritten instruction */
    /* 1358 800007D8 FF5600C8 */  sd         $s6, 0xC8($k0) /* handwritten instruction */
    /* 135C 800007DC FF5700D0 */  sd         $s7, 0xD0($k0) /* handwritten instruction */
    /* 1360 800007E0 FF5800D8 */  sd         $t8, 0xD8($k0) /* handwritten instruction */
    /* 1364 800007E4 FF5900E0 */  sd         $t9, 0xE0($k0) /* handwritten instruction */
    /* 1368 800007E8 FF5C00E8 */  sd         $gp, 0xE8($k0) /* handwritten instruction */
    /* 136C 800007EC FF5D00F0 */  sd         $sp, 0xF0($k0) /* handwritten instruction */
    /* 1370 800007F0 FF5E00F8 */  sd         $fp, 0xF8($k0) /* handwritten instruction */
    /* 1374 800007F4 FF5F0100 */  sd         $ra, 0x100($k0) /* handwritten instruction */
    /* 1378 800007F8 00004012 */  mflo       $t0
    /* 137C 800007FC FF480108 */  sd         $t0, 0x108($k0) /* handwritten instruction */
    /* 1380 80000800 00004010 */  mfhi       $t0
    /* 1384 80000804 FF480110 */  sd         $t0, 0x110($k0) /* handwritten instruction */
    /* 1388 80000808 8F5B0118 */  lw         $k1, 0x118($k0) /* handwritten instruction */
    /* 138C 8000080C 3369FF00 */  andi       $t1, $k1, 0xFF00 /* handwritten instruction */
    /* 1390 80000810 11200013 */  beqz       $t1, .L80000860
    /* 1394 80000814 00000000 */   nop
    /* 1398 80000818 3C088001 */  lui        $t0, %hi(__OSGlobalIntMask)
    /* 139C 8000081C 250828D0 */  addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    /* 13A0 80000820 8D080000 */  lw         $t0, 0x0($t0)
    /* 13A4 80000824 2401FFFF */  addiu      $at, $zero, -0x1
    /* 13A8 80000828 01015026 */  xor        $t2, $t0, $at
    /* 13AC 8000082C 314AFF00 */  andi       $t2, $t2, 0xFF00
    /* 13B0 80000830 012A6025 */  or         $t4, $t1, $t2
    /* 13B4 80000834 3C01FFFF */  lui        $at, (0xFFFF00FF >> 16)
    /* 13B8 80000838 342100FF */  ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    /* 13BC 8000083C 03615824 */  and        $t3, $k1, $at
    /* 13C0 80000840 016C5825 */  or         $t3, $t3, $t4
    /* 13C4 80000844 AF4B0118 */  sw         $t3, 0x118($k0) /* handwritten instruction */
    /* 13C8 80000848 3108FF00 */  andi       $t0, $t0, 0xFF00
    /* 13CC 8000084C 01284824 */  and        $t1, $t1, $t0
    /* 13D0 80000850 3C01FFFF */  lui        $at, (0xFFFF00FF >> 16)
    /* 13D4 80000854 342100FF */  ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    /* 13D8 80000858 0361D824 */  and        $k1, $k1, $at
    /* 13DC 8000085C 0369D825 */  or         $k1, $k1, $t1
  .L80000860:
    /* 13E0 80000860 3C09A430 */  lui        $t1, %hi(D_A430000C)
    /* 13E4 80000864 8D29000C */  lw         $t1, %lo(D_A430000C)($t1)
    /* 13E8 80000868 1120000B */  beqz       $t1, .L80000898
    /* 13EC 8000086C 00000000 */   nop
    /* 13F0 80000870 3C088001 */  lui        $t0, %hi(__OSGlobalIntMask)
    /* 13F4 80000874 250828D0 */  addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    /* 13F8 80000878 8D080000 */  lw         $t0, 0x0($t0)
    /* 13FC 8000087C 00084402 */  srl        $t0, $t0, 16
    /* 1400 80000880 2401FFFF */  addiu      $at, $zero, -0x1
    /* 1404 80000884 01014026 */  xor        $t0, $t0, $at
    /* 1408 80000888 3108003F */  andi       $t0, $t0, 0x3F
    /* 140C 8000088C 8F4C0128 */  lw         $t4, 0x128($k0) /* handwritten instruction */
    /* 1410 80000890 010C4024 */  and        $t0, $t0, $t4
    /* 1414 80000894 01284825 */  or         $t1, $t1, $t0
  .L80000898:
    /* 1418 80000898 AF490128 */  sw         $t1, 0x128($k0) /* handwritten instruction */
    /* 141C 8000089C 40087000 */  mfc0       $t0, $14 /* handwritten instruction */
    /* 1420 800008A0 AF48011C */  sw         $t0, 0x11C($k0) /* handwritten instruction */
    /* 1424 800008A4 8F480018 */  lw         $t0, 0x18($k0) /* handwritten instruction */
    /* 1428 800008A8 11000029 */  beqz       $t0, .L80000950
    /* 142C 800008AC 00000000 */   nop
    /* 1430 800008B0 4448F800 */  cfc1       $t0, $31
    /* 1434 800008B4 00000000 */  nop
    /* 1438 800008B8 AF48012C */  sw         $t0, 0x12C($k0) /* handwritten instruction */
    /* 143C 800008BC F7400130 */  sdc1       $fv0, 0x130($k0)
    /* 1440 800008C0 F7420138 */  sdc1       $fv1, 0x138($k0)
    /* 1444 800008C4 F7440140 */  sdc1       $ft0, 0x140($k0)
    /* 1448 800008C8 F7460148 */  sdc1       $ft1, 0x148($k0)
    /* 144C 800008CC F7480150 */  sdc1       $ft2, 0x150($k0)
    /* 1450 800008D0 F74A0158 */  sdc1       $ft3, 0x158($k0)
    /* 1454 800008D4 F74C0160 */  sdc1       $fa0, 0x160($k0)
    /* 1458 800008D8 F74E0168 */  sdc1       $fa1, 0x168($k0)
    /* 145C 800008DC F7500170 */  sdc1       $ft4, 0x170($k0)
    /* 1460 800008E0 F7520178 */  sdc1       $ft5, 0x178($k0)
    /* 1464 800008E4 F7540180 */  sdc1       $fs0, 0x180($k0)
    /* 1468 800008E8 F7560188 */  sdc1       $fs1, 0x188($k0)
    /* 146C 800008EC F7580190 */  sdc1       $fs2, 0x190($k0)
    /* 1470 800008F0 F75A0198 */  sdc1       $fs3, 0x198($k0)
    /* 1474 800008F4 F75C01A0 */  sdc1       $fs4, 0x1A0($k0)
    /* 1478 800008F8 F75E01A8 */  sdc1       $fs5, 0x1A8($k0)
    /* 147C 800008FC 8F490118 */  lw         $t1, 0x118($k0) /* handwritten instruction */
    /* 1480 80000900 3C080400 */  lui        $t0, (0x4000000 >> 16)
    /* 1484 80000904 01094024 */  and        $t0, $t0, $t1
    /* 1488 80000908 11000011 */  beqz       $t0, .L80000950
    /* 148C 8000090C 00000000 */   nop
    /* 1490 80000910 F74101B0 */  sdc1       $fv0f, 0x1B0($k0)
    /* 1494 80000914 F74301B8 */  sdc1       $fv1f, 0x1B8($k0)
    /* 1498 80000918 F74501C0 */  sdc1       $ft0f, 0x1C0($k0)
    /* 149C 8000091C F74701C8 */  sdc1       $ft1f, 0x1C8($k0)
    /* 14A0 80000920 F74901D0 */  sdc1       $ft2f, 0x1D0($k0)
    /* 14A4 80000924 F74B01D8 */  sdc1       $ft3f, 0x1D8($k0)
    /* 14A8 80000928 F74D01E0 */  sdc1       $fa0f, 0x1E0($k0)
    /* 14AC 8000092C F74F01E8 */  sdc1       $fa1f, 0x1E8($k0)
    /* 14B0 80000930 F75101F0 */  sdc1       $ft4f, 0x1F0($k0)
    /* 14B4 80000934 F75301F8 */  sdc1       $ft5f, 0x1F8($k0)
    /* 14B8 80000938 F7550200 */  sdc1       $fs0f, 0x200($k0)
    /* 14BC 8000093C F7570208 */  sdc1       $fs1f, 0x208($k0)
    /* 14C0 80000940 F7590210 */  sdc1       $fs2f, 0x210($k0)
    /* 14C4 80000944 F75B0218 */  sdc1       $fs3f, 0x218($k0)
    /* 14C8 80000948 F75D0220 */  sdc1       $fs4f, 0x220($k0)
    /* 14CC 8000094C F75F0228 */  sdc1       $fs5f, 0x228($k0)
  .L80000950:
    /* 14D0 80000950 40086800 */  mfc0       $t0, $13 /* handwritten instruction */
    /* 14D4 80000954 AF480120 */  sw         $t0, 0x120($k0) /* handwritten instruction */
    /* 14D8 80000958 24090002 */  addiu      $t1, $zero, 0x2
    /* 14DC 8000095C A7490010 */  sh         $t1, 0x10($k0) /* handwritten instruction */
    /* 14E0 80000960 3109007C */  andi       $t1, $t0, 0x7C
    /* 14E4 80000964 240A0024 */  addiu      $t2, $zero, 0x24
    /* 14E8 80000968 112A00B9 */  beq        $t1, $t2, .L80000C50
    /* 14EC 8000096C 00000000 */   nop
    /* 14F0 80000970 240A002C */  addiu      $t2, $zero, 0x2C
    /* 14F4 80000974 112A010A */  beq        $t1, $t2, .L80000DA0
    /* 14F8 80000978 00000000 */   nop
    /* 14FC 8000097C 240A0000 */  addiu      $t2, $zero, 0x0
    /* 1500 80000980 152A00CC */  bne        $t1, $t2, .L80000CB4
    /* 1504 80000984 00000000 */   nop
    /* 1508 80000988 03688024 */  and        $s0, $k1, $t0
  .L8000098C:
    /* 150C 8000098C 3209FF00 */  andi       $t1, $s0, 0xFF00
    /* 1510 80000990 00095302 */  srl        $t2, $t1, 12
    /* 1514 80000994 15400003 */  bnez       $t2, .L800009A4
    /* 1518 80000998 00000000 */   nop
    /* 151C 8000099C 00095202 */  srl        $t2, $t1, 8
    /* 1520 800009A0 214A0010 */  addi       $t2, $t2, 0x10 /* handwritten instruction */
  .L800009A4:
    /* 1524 800009A4 3C018001 */  lui        $at, %hi(D_80011950)
    /* 1528 800009A8 002A0821 */  addu       $at, $at, $t2
    /* 152C 800009AC 902A1950 */  lbu        $t2, %lo(D_80011950)($at)
    /* 1530 800009B0 3C018001 */  lui        $at, %hi(jtbl_80011970)
    /* 1534 800009B4 002A0821 */  addu       $at, $at, $t2
    /* 1538 800009B8 8C2A1970 */  lw         $t2, %lo(jtbl_80011970)($at)
    /* 153C 800009BC 01400008 */  jr         $t2
    /* 1540 800009C0 00000000 */   nop
  .L800009C4:
    /* 1544 800009C4 2401DFFF */  addiu      $at, $zero, -0x2001
    /* 1548 800009C8 1000FFF0 */  b          .L8000098C
    /* 154C 800009CC 02018024 */   and       $s0, $s0, $at
  .L800009D0:
    /* 1550 800009D0 2401BFFF */  addiu      $at, $zero, -0x4001
    /* 1554 800009D4 1000FFED */  b          .L8000098C
    /* 1558 800009D8 02018024 */   and       $s0, $s0, $at
  .L800009DC:
    /* 155C 800009DC 40095800 */  mfc0       $t1, $11 /* handwritten instruction */
    /* 1560 800009E0 40895800 */  mtc0       $t1, $11 /* handwritten instruction */
    /* 1564 800009E4 24040018 */  addiu      $a0, $zero, 0x18
    /* 1568 800009E8 0C000339 */  jal        send_mesg
    /* 156C 800009EC 00000000 */   nop
    /* 1570 800009F0 3C01FFFF */  lui        $at, (0xFFFF7FFF >> 16)
    /* 1574 800009F4 34217FFF */  ori        $at, $at, (0xFFFF7FFF & 0xFFFF)
    /* 1578 800009F8 1000FFE4 */  b          .L8000098C
    /* 157C 800009FC 02018024 */   and       $s0, $s0, $at
  .L80000A00:
    /* 1580 80000A00 24040010 */  addiu      $a0, $zero, 0x10
    /* 1584 80000A04 2401F7FF */  addiu      $at, $zero, -0x801
    /* 1588 80000A08 02018024 */  and        $s0, $s0, $at
    /* 158C 80000A0C 3C1D8001 */  lui        $sp, %hi(leoDiskStack)
    /* 1590 80000A10 27BD51B0 */  addiu      $sp, $sp, %lo(leoDiskStack)
    /* 1594 80000A14 27BD0FF0 */  addiu      $sp, $sp, 0xFF0
    /* 1598 80000A18 240A0004 */  addiu      $t2, $zero, 0x4
    /* 159C 80000A1C 3C018001 */  lui        $at, %hi(D_80012120)
    /* 15A0 80000A20 002A0821 */  addu       $at, $at, $t2
    /* 15A4 80000A24 8C2A2120 */  lw         $t2, %lo(D_80012120)($at)
    /* 15A8 80000A28 11400007 */  beqz       $t2, .L80000A48
    /* 15AC 80000A2C 00000000 */   nop
    /* 15B0 80000A30 0140F809 */  jalr       $t2
    /* 15B4 80000A34 00000000 */   nop
    /* 15B8 80000A38 10400003 */  beqz       $v0, .L80000A48
    /* 15BC 80000A3C 24040010 */   addiu     $a0, $zero, 0x10
    /* 15C0 80000A40 10000089 */  b          .L80000C68
    /* 15C4 80000A44 00000000 */   nop
  .L80000A48:
    /* 15C8 80000A48 0C000339 */  jal        send_mesg
    /* 15CC 80000A4C 00000000 */   nop
    /* 15D0 80000A50 1000FFCE */  b          .L8000098C
    /* 15D4 80000A54 00000000 */   nop
  .L80000A58:
    /* 15D8 80000A58 3C11A430 */  lui        $s1, %hi(D_A4300008)
    /* 15DC 80000A5C 8E310008 */  lw         $s1, %lo(D_A4300008)($s1)
    /* 15E0 80000A60 3C088001 */  lui        $t0, %hi(__OSGlobalIntMask)
    /* 15E4 80000A64 250828D0 */  addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    /* 15E8 80000A68 8D080000 */  lw         $t0, 0x0($t0)
    /* 15EC 80000A6C 00084402 */  srl        $t0, $t0, 16
    /* 15F0 80000A70 02288824 */  and        $s1, $s1, $t0
    /* 15F4 80000A74 32290001 */  andi       $t1, $s1, 0x1
    /* 15F8 80000A78 11200014 */  beqz       $t1, .L80000ACC
    /* 15FC 80000A7C 00000000 */   nop
    /* 1600 80000A80 3231003E */  andi       $s1, $s1, 0x3E
    /* 1604 80000A84 3C0CA404 */  lui        $t4, %hi(D_A4040010)
    /* 1608 80000A88 8D8C0010 */  lw         $t4, %lo(D_A4040010)($t4)
    /* 160C 80000A8C 24090008 */  addiu      $t1, $zero, 0x8
    /* 1610 80000A90 3C01A404 */  lui        $at, %hi(D_A4040010)
    /* 1614 80000A94 AC290010 */  sw         $t1, %lo(D_A4040010)($at)
    /* 1618 80000A98 318C0300 */  andi       $t4, $t4, 0x300
    /* 161C 80000A9C 11800007 */  beqz       $t4, .L80000ABC
    /* 1620 80000AA0 00000000 */   nop
    /* 1624 80000AA4 0C000339 */  jal        send_mesg
    /* 1628 80000AA8 24040020 */   addiu     $a0, $zero, 0x20
    /* 162C 80000AAC 1220003A */  beqz       $s1, .L80000B98
    /* 1630 80000AB0 00000000 */   nop
    /* 1634 80000AB4 10000005 */  b          .L80000ACC
    /* 1638 80000AB8 00000000 */   nop
  .L80000ABC:
    /* 163C 80000ABC 0C000339 */  jal        send_mesg
    /* 1640 80000AC0 24040058 */   addiu     $a0, $zero, 0x58
    /* 1644 80000AC4 12200034 */  beqz       $s1, .L80000B98
    /* 1648 80000AC8 00000000 */   nop
  .L80000ACC:
    /* 164C 80000ACC 32290008 */  andi       $t1, $s1, 0x8
    /* 1650 80000AD0 11200008 */  beqz       $t1, .L80000AF4
    /* 1654 80000AD4 00000000 */   nop
    /* 1658 80000AD8 32310037 */  andi       $s1, $s1, 0x37
    /* 165C 80000ADC 3C01A440 */  lui        $at, %hi(D_A4400010)
    /* 1660 80000AE0 AC200010 */  sw         $zero, %lo(D_A4400010)($at)
    /* 1664 80000AE4 0C000339 */  jal        send_mesg
    /* 1668 80000AE8 24040038 */   addiu     $a0, $zero, 0x38
    /* 166C 80000AEC 1220002A */  beqz       $s1, .L80000B98
    /* 1670 80000AF0 00000000 */   nop
  .L80000AF4:
    /* 1674 80000AF4 32290004 */  andi       $t1, $s1, 0x4
    /* 1678 80000AF8 11200009 */  beqz       $t1, .L80000B20
    /* 167C 80000AFC 00000000 */   nop
    /* 1680 80000B00 3231003B */  andi       $s1, $s1, 0x3B
    /* 1684 80000B04 24090001 */  addiu      $t1, $zero, 0x1
    /* 1688 80000B08 3C01A450 */  lui        $at, %hi(D_A450000C)
    /* 168C 80000B0C AC29000C */  sw         $t1, %lo(D_A450000C)($at)
    /* 1690 80000B10 0C000339 */  jal        send_mesg
    /* 1694 80000B14 24040030 */   addiu     $a0, $zero, 0x30
    /* 1698 80000B18 1220001F */  beqz       $s1, .L80000B98
    /* 169C 80000B1C 00000000 */   nop
  .L80000B20:
    /* 16A0 80000B20 32290002 */  andi       $t1, $s1, 0x2
    /* 16A4 80000B24 11200008 */  beqz       $t1, .L80000B48
    /* 16A8 80000B28 00000000 */   nop
    /* 16AC 80000B2C 3231003D */  andi       $s1, $s1, 0x3D
    /* 16B0 80000B30 3C01A480 */  lui        $at, %hi(D_A4800018)
    /* 16B4 80000B34 AC200018 */  sw         $zero, %lo(D_A4800018)($at)
    /* 16B8 80000B38 0C000339 */  jal        send_mesg
    /* 16BC 80000B3C 24040028 */   addiu     $a0, $zero, 0x28
    /* 16C0 80000B40 12200015 */  beqz       $s1, .L80000B98
    /* 16C4 80000B44 00000000 */   nop
  .L80000B48:
    /* 16C8 80000B48 32290010 */  andi       $t1, $s1, 0x10
    /* 16CC 80000B4C 11200009 */  beqz       $t1, .L80000B74
    /* 16D0 80000B50 00000000 */   nop
    /* 16D4 80000B54 3231002F */  andi       $s1, $s1, 0x2F
    /* 16D8 80000B58 24090002 */  addiu      $t1, $zero, 0x2
    /* 16DC 80000B5C 3C01A460 */  lui        $at, %hi(D_A4600010)
    /* 16E0 80000B60 AC290010 */  sw         $t1, %lo(D_A4600010)($at)
    /* 16E4 80000B64 0C000339 */  jal        send_mesg
    /* 16E8 80000B68 24040040 */   addiu     $a0, $zero, 0x40
    /* 16EC 80000B6C 1220000A */  beqz       $s1, .L80000B98
    /* 16F0 80000B70 00000000 */   nop
  .L80000B74:
    /* 16F4 80000B74 32290020 */  andi       $t1, $s1, 0x20
    /* 16F8 80000B78 11200007 */  beqz       $t1, .L80000B98
    /* 16FC 80000B7C 00000000 */   nop
    /* 1700 80000B80 3231001F */  andi       $s1, $s1, 0x1F
    /* 1704 80000B84 24090800 */  addiu      $t1, $zero, 0x800
    /* 1708 80000B88 3C01A430 */  lui        $at, %hi(D_A4300000)
    /* 170C 80000B8C AC290000 */  sw         $t1, %lo(D_A4300000)($at)
    /* 1710 80000B90 0C000339 */  jal        send_mesg
    /* 1714 80000B94 24040048 */   addiu     $a0, $zero, 0x48
  .L80000B98:
    /* 1718 80000B98 2401FBFF */  addiu      $at, $zero, -0x401
    /* 171C 80000B9C 1000FF7B */  b          .L8000098C
    /* 1720 80000BA0 02018024 */   and       $s0, $s0, $at
  .L80000BA4:
    /* 1724 80000BA4 8F5B0118 */  lw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1728 80000BA8 2401EFFF */  addiu      $at, $zero, -0x1001
    /* 172C 80000BAC 0361D824 */  and        $k1, $k1, $at
    /* 1730 80000BB0 AF5B0118 */  sw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1734 80000BB4 3C098001 */  lui        $t1, %hi(__osShutdown)
    /* 1738 80000BB8 252928CC */  addiu      $t1, $t1, %lo(__osShutdown)
    /* 173C 80000BBC 8D2A0000 */  lw         $t2, 0x0($t1)
    /* 1740 80000BC0 11400004 */  beqz       $t2, .L80000BD4
    /* 1744 80000BC4 00000000 */   nop
    /* 1748 80000BC8 2401EFFF */  addiu      $at, $zero, -0x1001
    /* 174C 80000BCC 10000026 */  b          .L80000C68
    /* 1750 80000BD0 02018024 */   and       $s0, $s0, $at
  .L80000BD4:
    /* 1754 80000BD4 240A0001 */  addiu      $t2, $zero, 0x1
    /* 1758 80000BD8 AD2A0000 */  sw         $t2, 0x0($t1)
    /* 175C 80000BDC 0C000339 */  jal        send_mesg
    /* 1760 80000BE0 24040070 */   addiu     $a0, $zero, 0x70
    /* 1764 80000BE4 2401EFFF */  addiu      $at, $zero, -0x1001
    /* 1768 80000BE8 02018024 */  and        $s0, $s0, $at
    /* 176C 80000BEC 3C0A8001 */  lui        $t2, %hi(__osRunQueue)
    /* 1770 80000BF0 8D4A2948 */  lw         $t2, %lo(__osRunQueue)($t2)
    /* 1774 80000BF4 8D5B0118 */  lw         $k1, 0x118($t2) /* handwritten instruction */
    /* 1778 80000BF8 2401EFFF */  addiu      $at, $zero, -0x1001
    /* 177C 80000BFC 0361D824 */  and        $k1, $k1, $at
    /* 1780 80000C00 10000019 */  b          .L80000C68
    /* 1784 80000C04 AD5B0118 */   sw        $k1, 0x118($t2) /* handwritten instruction */
  .L80000C08:
    /* 1788 80000C08 2401FDFF */  addiu      $at, $zero, -0x201
    /* 178C 80000C0C 01014024 */  and        $t0, $t0, $at
    /* 1790 80000C10 40886800 */  mtc0       $t0, $13 /* handwritten instruction */
    /* 1794 80000C14 24040008 */  addiu      $a0, $zero, 0x8
    /* 1798 80000C18 0C000339 */  jal        send_mesg
    /* 179C 80000C1C 00000000 */   nop
    /* 17A0 80000C20 2401FDFF */  addiu      $at, $zero, -0x201
    /* 17A4 80000C24 1000FF59 */  b          .L8000098C
    /* 17A8 80000C28 02018024 */   and       $s0, $s0, $at
  .L80000C2C:
    /* 17AC 80000C2C 2401FEFF */  addiu      $at, $zero, -0x101
    /* 17B0 80000C30 01014024 */  and        $t0, $t0, $at
    /* 17B4 80000C34 40886800 */  mtc0       $t0, $13 /* handwritten instruction */
    /* 17B8 80000C38 24040000 */  addiu      $a0, $zero, 0x0
    /* 17BC 80000C3C 0C000339 */  jal        send_mesg
    /* 17C0 80000C40 00000000 */   nop
    /* 17C4 80000C44 2401FEFF */  addiu      $at, $zero, -0x101
    /* 17C8 80000C48 1000FF50 */  b          .L8000098C
    /* 17CC 80000C4C 02018024 */   and       $s0, $s0, $at
  .L80000C50:
    /* 17D0 80000C50 24090001 */  addiu      $t1, $zero, 0x1
    /* 17D4 80000C54 A7490012 */  sh         $t1, 0x12($k0) /* handwritten instruction */
    /* 17D8 80000C58 0C000339 */  jal        send_mesg
    /* 17DC 80000C5C 24040050 */   addiu     $a0, $zero, 0x50
    /* 17E0 80000C60 10000001 */  b          .L80000C68
    /* 17E4 80000C64 00000000 */   nop
  .L80000C68:
    /* 17E8 80000C68 8F490004 */  lw         $t1, 0x4($k0) /* handwritten instruction */
    /* 17EC 80000C6C 3C0A8001 */  lui        $t2, %hi(__osRunQueue)
    /* 17F0 80000C70 8D4A2948 */  lw         $t2, %lo(__osRunQueue)($t2)
    /* 17F4 80000C74 8D4B0004 */  lw         $t3, 0x4($t2)
    /* 17F8 80000C78 012B082A */  slt        $at, $t1, $t3
    /* 17FC 80000C7C 10200007 */  beqz       $at, .L80000C9C
    /* 1800 80000C80 00000000 */   nop
    /* 1804 80000C84 03402825 */  or         $a1, $k0, $zero
    /* 1808 80000C88 3C048001 */  lui        $a0, %hi(__osRunQueue)
    /* 180C 80000C8C 0C0003C2 */  jal        __osEnqueueThread
    /* 1810 80000C90 24842948 */   addiu     $a0, $a0, %lo(__osRunQueue)
    /* 1814 80000C94 080003D8 */  j          __osDispatchThread
    /* 1818 80000C98 00000000 */   nop
  .L80000C9C:
    /* 181C 80000C9C 3C098001 */  lui        $t1, %hi(__osRunQueue)
    /* 1820 80000CA0 25292948 */  addiu      $t1, $t1, %lo(__osRunQueue)
    /* 1824 80000CA4 8D2A0000 */  lw         $t2, 0x0($t1)
    /* 1828 80000CA8 AF4A0000 */  sw         $t2, 0x0($k0) /* handwritten instruction */
    /* 182C 80000CAC 080003D8 */  j          __osDispatchThread
    /* 1830 80000CB0 AD3A0000 */   sw        $k0, 0x0($t1) /* handwritten instruction */
  .L80000CB4:
    /* 1834 80000CB4 3C018001 */  lui        $at, %hi(__osFaultedThread)
    /* 1838 80000CB8 AC3A2954 */  sw         $k0, %lo(__osFaultedThread)($at) /* handwritten instruction */
    /* 183C 80000CBC 24090001 */  addiu      $t1, $zero, 0x1
    /* 1840 80000CC0 A7490010 */  sh         $t1, 0x10($k0) /* handwritten instruction */
    /* 1844 80000CC4 24090002 */  addiu      $t1, $zero, 0x2
    /* 1848 80000CC8 A7490012 */  sh         $t1, 0x12($k0) /* handwritten instruction */
    /* 184C 80000CCC 400A4000 */  mfc0       $t2, $8 /* handwritten instruction */
    /* 1850 80000CD0 AF4A0124 */  sw         $t2, 0x124($k0) /* handwritten instruction */
    /* 1854 80000CD4 0C000339 */  jal        send_mesg
    /* 1858 80000CD8 24040060 */   addiu     $a0, $zero, 0x60
    /* 185C 80000CDC 080003D8 */  j          __osDispatchThread
    /* 1860 80000CE0 00000000 */   nop
endlabel __osExceptionPreamble

/* Handwritten function */

nonmatching send_mesg, 0xF0

glabel send_mesg
    /* 1864 80000CE4 03E09025 */  or         $s2, $ra, $zero
    /* 1868 80000CE8 3C0A8001 */  lui        $t2, %hi(__osEventStateTab)
    /* 186C 80000CEC 254A7730 */  addiu      $t2, $t2, %lo(__osEventStateTab)
    /* 1870 80000CF0 01445021 */  addu       $t2, $t2, $a0
    /* 1874 80000CF4 8D490000 */  lw         $t1, 0x0($t2)
    /* 1878 80000CF8 11200027 */  beqz       $t1, .L80000D98
    /* 187C 80000CFC 00000000 */   nop
    /* 1880 80000D00 8D2B0008 */  lw         $t3, 0x8($t1)
    /* 1884 80000D04 8D2C0010 */  lw         $t4, 0x10($t1)
    /* 1888 80000D08 016C082A */  slt        $at, $t3, $t4
    /* 188C 80000D0C 10200022 */  beqz       $at, .L80000D98
    /* 1890 80000D10 00000000 */   nop
    /* 1894 80000D14 8D2D000C */  lw         $t5, 0xC($t1)
    /* 1898 80000D18 01AB6821 */  addu       $t5, $t5, $t3
    /* 189C 80000D1C 01AC001A */  div        $zero, $t5, $t4
    /* 18A0 80000D20 15800002 */  bnez       $t4, .L80000D2C
    /* 18A4 80000D24 00000000 */   nop
    /* 18A8 80000D28 0007000D */  break      7
  .L80000D2C:
    /* 18AC 80000D2C 2401FFFF */  addiu      $at, $zero, -0x1
    /* 18B0 80000D30 15810004 */  bne        $t4, $at, .L80000D44
    /* 18B4 80000D34 3C018000 */   lui       $at, (0x80000000 >> 16)
    /* 18B8 80000D38 15A10002 */  bne        $t5, $at, .L80000D44
    /* 18BC 80000D3C 00000000 */   nop
    /* 18C0 80000D40 0006000D */  break      6
  .L80000D44:
    /* 18C4 80000D44 00006810 */  mfhi       $t5
    /* 18C8 80000D48 8D2C0014 */  lw         $t4, 0x14($t1)
    /* 18CC 80000D4C 000D6880 */  sll        $t5, $t5, 2
    /* 18D0 80000D50 018D6021 */  addu       $t4, $t4, $t5
    /* 18D4 80000D54 8D4D0004 */  lw         $t5, 0x4($t2)
    /* 18D8 80000D58 AD8D0000 */  sw         $t5, 0x0($t4)
    /* 18DC 80000D5C 256A0001 */  addiu      $t2, $t3, 0x1
    /* 18E0 80000D60 AD2A0008 */  sw         $t2, 0x8($t1)
    /* 18E4 80000D64 8D2A0000 */  lw         $t2, 0x0($t1)
    /* 18E8 80000D68 8D4B0000 */  lw         $t3, 0x0($t2)
    /* 18EC 80000D6C 1160000A */  beqz       $t3, .L80000D98
    /* 18F0 80000D70 00000000 */   nop
    /* 18F4 80000D74 0C0003D4 */  jal        __osPopThread
    /* 18F8 80000D78 01202025 */   or        $a0, $t1, $zero
    /* 18FC 80000D7C 00405025 */  or         $t2, $v0, $zero
    /* 1900 80000D80 01402825 */  or         $a1, $t2, $zero
    /* 1904 80000D84 3C048001 */  lui        $a0, %hi(__osRunQueue)
    /* 1908 80000D88 0C0003C2 */  jal        __osEnqueueThread
    /* 190C 80000D8C 24842948 */   addiu     $a0, $a0, %lo(__osRunQueue)
    /* 1910 80000D90 00000000 */  nop
    /* 1914 80000D94 00000000 */  nop
  .L80000D98:
    /* 1918 80000D98 02400008 */  jr         $s2
    /* 191C 80000D9C 00000000 */   nop
  .L80000DA0:
    /* 1920 80000DA0 3C013000 */  lui        $at, (0x30000000 >> 16)
    /* 1924 80000DA4 01014824 */  and        $t1, $t0, $at
    /* 1928 80000DA8 00094F02 */  srl        $t1, $t1, 28
    /* 192C 80000DAC 240A0001 */  addiu      $t2, $zero, 0x1
    /* 1930 80000DB0 152AFFC0 */  bne        $t1, $t2, .L80000CB4
    /* 1934 80000DB4 00000000 */   nop
    /* 1938 80000DB8 24090001 */  addiu      $t1, $zero, 0x1
    /* 193C 80000DBC AF490018 */  sw         $t1, 0x18($k0) /* handwritten instruction */
    /* 1940 80000DC0 8F5B0118 */  lw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1944 80000DC4 3C012000 */  lui        $at, (0x20000000 >> 16)
    /* 1948 80000DC8 0361D825 */  or         $k1, $k1, $at
    /* 194C 80000DCC 1000FFB3 */  b          .L80000C9C
    /* 1950 80000DD0 AF5B0118 */   sw        $k1, 0x118($k0) /* handwritten instruction */
endlabel send_mesg

/* Handwritten function */

nonmatching __osEnqueueAndYield, 0x134

glabel __osEnqueueAndYield
    /* 1954 80000DD4 3C058001 */  lui        $a1, %hi(__osRunningThread)
    /* 1958 80000DD8 8CA52950 */  lw         $a1, %lo(__osRunningThread)($a1)
    /* 195C 80000DDC 40086000 */  mfc0       $t0, $12 /* handwritten instruction */
    /* 1960 80000DE0 35080002 */  ori        $t0, $t0, 0x2
    /* 1964 80000DE4 ACA80118 */  sw         $t0, 0x118($a1)
    /* 1968 80000DE8 FCB00098 */  sd         $s0, 0x98($a1)
    /* 196C 80000DEC FCB100A0 */  sd         $s1, 0xA0($a1)
    /* 1970 80000DF0 FCB200A8 */  sd         $s2, 0xA8($a1)
    /* 1974 80000DF4 FCB300B0 */  sd         $s3, 0xB0($a1)
    /* 1978 80000DF8 FCB400B8 */  sd         $s4, 0xB8($a1)
    /* 197C 80000DFC FCB500C0 */  sd         $s5, 0xC0($a1)
    /* 1980 80000E00 FCB600C8 */  sd         $s6, 0xC8($a1)
    /* 1984 80000E04 FCB700D0 */  sd         $s7, 0xD0($a1)
    /* 1988 80000E08 FCBC00E8 */  sd         $gp, 0xE8($a1)
    /* 198C 80000E0C FCBD00F0 */  sd         $sp, 0xF0($a1)
    /* 1990 80000E10 FCBE00F8 */  sd         $fp, 0xF8($a1)
    /* 1994 80000E14 FCBF0100 */  sd         $ra, 0x100($a1)
    /* 1998 80000E18 ACBF011C */  sw         $ra, 0x11C($a1)
    /* 199C 80000E1C 8CBB0018 */  lw         $k1, 0x18($a1) /* handwritten instruction */
    /* 19A0 80000E20 13600015 */  beqz       $k1, .L80000E78 /* handwritten instruction */
    /* 19A4 80000E24 00000000 */   nop
    /* 19A8 80000E28 445BF800 */  cfc1       $k1, $31
    /* 19AC 80000E2C 00000000 */  nop
    /* 19B0 80000E30 ACBB012C */  sw         $k1, 0x12C($a1) /* handwritten instruction */
    /* 19B4 80000E34 F4B40180 */  sdc1       $fs0, 0x180($a1)
    /* 19B8 80000E38 F4B60188 */  sdc1       $fs1, 0x188($a1)
    /* 19BC 80000E3C F4B80190 */  sdc1       $fs2, 0x190($a1)
    /* 19C0 80000E40 F4BA0198 */  sdc1       $fs3, 0x198($a1)
    /* 19C4 80000E44 F4BC01A0 */  sdc1       $fs4, 0x1A0($a1)
    /* 19C8 80000E48 F4BE01A8 */  sdc1       $fs5, 0x1A8($a1)
    /* 19CC 80000E4C 8CBB0118 */  lw         $k1, 0x118($a1) /* handwritten instruction */
    /* 19D0 80000E50 3C080400 */  lui        $t0, (0x4000000 >> 16)
    /* 19D4 80000E54 011B4024 */  and        $t0, $t0, $k1
    /* 19D8 80000E58 11000008 */  beqz       $t0, .L80000E7C
    /* 19DC 80000E5C 00000000 */   nop
    /* 19E0 80000E60 F4B50200 */  sdc1       $fs0f, 0x200($a1)
    /* 19E4 80000E64 F4B70208 */  sdc1       $fs1f, 0x208($a1)
    /* 19E8 80000E68 F4B90210 */  sdc1       $fs2f, 0x210($a1)
    /* 19EC 80000E6C F4BB0218 */  sdc1       $fs3f, 0x218($a1)
    /* 19F0 80000E70 F4BD0220 */  sdc1       $fs4f, 0x220($a1)
    /* 19F4 80000E74 F4BF0228 */  sdc1       $fs5f, 0x228($a1)
  .L80000E78:
    /* 19F8 80000E78 8CBB0118 */  lw         $k1, 0x118($a1) /* handwritten instruction */
  .L80000E7C:
    /* 19FC 80000E7C 3369FF00 */  andi       $t1, $k1, 0xFF00 /* handwritten instruction */
    /* 1A00 80000E80 1120000D */  beqz       $t1, .L80000EB8
    /* 1A04 80000E84 00000000 */   nop
    /* 1A08 80000E88 3C088001 */  lui        $t0, %hi(__OSGlobalIntMask)
    /* 1A0C 80000E8C 250828D0 */  addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    /* 1A10 80000E90 8D080000 */  lw         $t0, 0x0($t0)
    /* 1A14 80000E94 2401FFFF */  addiu      $at, $zero, -0x1
    /* 1A18 80000E98 01014026 */  xor        $t0, $t0, $at
    /* 1A1C 80000E9C 3108FF00 */  andi       $t0, $t0, 0xFF00
    /* 1A20 80000EA0 01284825 */  or         $t1, $t1, $t0
    /* 1A24 80000EA4 3C01FFFF */  lui        $at, (0xFFFF00FF >> 16)
    /* 1A28 80000EA8 342100FF */  ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    /* 1A2C 80000EAC 0361D824 */  and        $k1, $k1, $at
    /* 1A30 80000EB0 0369D825 */  or         $k1, $k1, $t1
    /* 1A34 80000EB4 ACBB0118 */  sw         $k1, 0x118($a1) /* handwritten instruction */
  .L80000EB8:
    /* 1A38 80000EB8 3C1BA430 */  lui        $k1, %hi(D_A430000C) /* handwritten instruction */
    /* 1A3C 80000EBC 8F7B000C */  lw         $k1, %lo(D_A430000C)($k1) /* handwritten instruction */
    /* 1A40 80000EC0 1360000B */  beqz       $k1, .L80000EF0 /* handwritten instruction */
    /* 1A44 80000EC4 00000000 */   nop
    /* 1A48 80000EC8 3C1A8001 */  lui        $k0, %hi(__OSGlobalIntMask) /* handwritten instruction */
    /* 1A4C 80000ECC 275A28D0 */  addiu      $k0, $k0, %lo(__OSGlobalIntMask) /* handwritten instruction */
    /* 1A50 80000ED0 8F5A0000 */  lw         $k0, 0x0($k0) /* handwritten instruction */
    /* 1A54 80000ED4 001AD402 */  srl        $k0, $k0, 16
    /* 1A58 80000ED8 2401FFFF */  addiu      $at, $zero, -0x1
    /* 1A5C 80000EDC 0341D026 */  xor        $k0, $k0, $at
    /* 1A60 80000EE0 335A003F */  andi       $k0, $k0, 0x3F /* handwritten instruction */
    /* 1A64 80000EE4 8CA80128 */  lw         $t0, 0x128($a1)
    /* 1A68 80000EE8 0348D024 */  and        $k0, $k0, $t0
    /* 1A6C 80000EEC 037AD825 */  or         $k1, $k1, $k0
  .L80000EF0:
    /* 1A70 80000EF0 10800003 */  beqz       $a0, .L80000F00
    /* 1A74 80000EF4 ACBB0128 */   sw        $k1, 0x128($a1) /* handwritten instruction */
    /* 1A78 80000EF8 0C0003C2 */  jal        __osEnqueueThread
    /* 1A7C 80000EFC 00000000 */   nop
  .L80000F00:
    /* 1A80 80000F00 080003D8 */  j          __osDispatchThread
    /* 1A84 80000F04 00000000 */   nop
endlabel __osEnqueueAndYield

nonmatching __osEnqueueThread, 0x48

glabel __osEnqueueThread
    /* 1A88 80000F08 0080C825 */  or         $t9, $a0, $zero
    /* 1A8C 80000F0C 8C980000 */  lw         $t8, 0x0($a0)
    /* 1A90 80000F10 8CAF0004 */  lw         $t7, 0x4($a1)
    /* 1A94 80000F14 8F0E0004 */  lw         $t6, 0x4($t8)
    /* 1A98 80000F18 01CF082A */  slt        $at, $t6, $t7
    /* 1A9C 80000F1C 14200007 */  bnez       $at, .L80000F3C
    /* 1AA0 80000F20 00000000 */   nop
  .L80000F24:
    /* 1AA4 80000F24 0300C825 */  or         $t9, $t8, $zero
    /* 1AA8 80000F28 8F180000 */  lw         $t8, 0x0($t8)
    /* 1AAC 80000F2C 8F0E0004 */  lw         $t6, 0x4($t8)
    /* 1AB0 80000F30 01CF082A */  slt        $at, $t6, $t7
    /* 1AB4 80000F34 1020FFFB */  beqz       $at, .L80000F24
    /* 1AB8 80000F38 00000000 */   nop
  .L80000F3C:
    /* 1ABC 80000F3C 8F380000 */  lw         $t8, 0x0($t9)
    /* 1AC0 80000F40 ACB80000 */  sw         $t8, 0x0($a1)
    /* 1AC4 80000F44 AF250000 */  sw         $a1, 0x0($t9)
    /* 1AC8 80000F48 03E00008 */  jr         $ra
    /* 1ACC 80000F4C ACA40008 */   sw        $a0, 0x8($a1)
endlabel __osEnqueueThread

nonmatching __osPopThread, 0x10

glabel __osPopThread
    /* 1AD0 80000F50 8C820000 */  lw         $v0, 0x0($a0)
    /* 1AD4 80000F54 8C590000 */  lw         $t9, 0x0($v0)
    /* 1AD8 80000F58 03E00008 */  jr         $ra
    /* 1ADC 80000F5C AC990000 */   sw        $t9, 0x0($a0)
endlabel __osPopThread

/* Handwritten function */

nonmatching __osDispatchThread, 0x218

glabel __osDispatchThread
    /* 1AE0 80000F60 3C048001 */  lui        $a0, %hi(__osRunQueue)
    /* 1AE4 80000F64 0C0003D4 */  jal        __osPopThread
    /* 1AE8 80000F68 24842948 */   addiu     $a0, $a0, %lo(__osRunQueue)
    /* 1AEC 80000F6C 3C018001 */  lui        $at, %hi(__osRunningThread)
    /* 1AF0 80000F70 AC222950 */  sw         $v0, %lo(__osRunningThread)($at)
    /* 1AF4 80000F74 24080004 */  addiu      $t0, $zero, 0x4
    /* 1AF8 80000F78 A4480010 */  sh         $t0, 0x10($v0)
    /* 1AFC 80000F7C 0040D025 */  or         $k0, $v0, $zero
    /* 1B00 80000F80 8F5B0118 */  lw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1B04 80000F84 3C088001 */  lui        $t0, %hi(__OSGlobalIntMask)
    /* 1B08 80000F88 250828D0 */  addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    /* 1B0C 80000F8C 8D080000 */  lw         $t0, 0x0($t0)
    /* 1B10 80000F90 3108FF00 */  andi       $t0, $t0, 0xFF00
    /* 1B14 80000F94 3369FF00 */  andi       $t1, $k1, 0xFF00 /* handwritten instruction */
    /* 1B18 80000F98 01284824 */  and        $t1, $t1, $t0
    /* 1B1C 80000F9C 3C01FFFF */  lui        $at, (0xFFFF00FF >> 16)
    /* 1B20 80000FA0 342100FF */  ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    /* 1B24 80000FA4 0361D824 */  and        $k1, $k1, $at
    /* 1B28 80000FA8 0369D825 */  or         $k1, $k1, $t1
    /* 1B2C 80000FAC 409B6000 */  mtc0       $k1, $12 /* handwritten instruction */
    /* 1B30 80000FB0 3C018001 */  lui        $at, %hi(D_80012140)
    /* 1B34 80000FB4 64212140 */  daddiu     $at, $at, %lo(D_80012140)
    /* 1B38 80000FB8 8C230000 */  lw         $v1, 0x0($at)
    /* 1B3C 80000FBC 1060000B */  beqz       $v1, .L80000FEC
    /* 1B40 80000FC0 8C240004 */   lw        $a0, 0x4($at)
    /* 1B44 80000FC4 0064282A */  slt        $a1, $v1, $a0
    /* 1B48 80000FC8 10A00008 */  beqz       $a1, .L80000FEC
    /* 1B4C 80000FCC 00000000 */   nop
    /* 1B50 80000FD0 40044800 */  mfc0       $a0, $9 /* handwritten instruction */
    /* 1B54 80000FD4 AC7A000C */  sw         $k0, 0xC($v1) /* handwritten instruction */
    /* 1B58 80000FD8 34020002 */  ori        $v0, $zero, 0x2
    /* 1B5C 80000FDC AC620008 */  sw         $v0, 0x8($v1)
    /* 1B60 80000FE0 AC640004 */  sw         $a0, 0x4($v1)
    /* 1B64 80000FE4 20630010 */  addi       $v1, $v1, 0x10 /* handwritten instruction */
    /* 1B68 80000FE8 AC230000 */  sw         $v1, 0x0($at)
  .L80000FEC:
    /* 1B6C 80000FEC 8F5B0018 */  lw         $k1, 0x18($k0) /* handwritten instruction */
    /* 1B70 80000FF0 13600028 */  beqz       $k1, .L80001094 /* handwritten instruction */
    /* 1B74 80000FF4 00000000 */   nop
    /* 1B78 80000FF8 8F5B012C */  lw         $k1, 0x12C($k0) /* handwritten instruction */
    /* 1B7C 80000FFC 44DBF800 */  ctc1       $k1, $31
    /* 1B80 80001000 D7400130 */  ldc1       $fv0, 0x130($k0)
    /* 1B84 80001004 D7420138 */  ldc1       $fv1, 0x138($k0)
    /* 1B88 80001008 D7440140 */  ldc1       $ft0, 0x140($k0)
    /* 1B8C 8000100C D7460148 */  ldc1       $ft1, 0x148($k0)
    /* 1B90 80001010 D7480150 */  ldc1       $ft2, 0x150($k0)
    /* 1B94 80001014 D74A0158 */  ldc1       $ft3, 0x158($k0)
    /* 1B98 80001018 D74C0160 */  ldc1       $fa0, 0x160($k0)
    /* 1B9C 8000101C D74E0168 */  ldc1       $fa1, 0x168($k0)
    /* 1BA0 80001020 D7500170 */  ldc1       $ft4, 0x170($k0)
    /* 1BA4 80001024 D7520178 */  ldc1       $ft5, 0x178($k0)
    /* 1BA8 80001028 D7540180 */  ldc1       $fs0, 0x180($k0)
    /* 1BAC 8000102C D7560188 */  ldc1       $fs1, 0x188($k0)
    /* 1BB0 80001030 D7580190 */  ldc1       $fs2, 0x190($k0)
    /* 1BB4 80001034 D75A0198 */  ldc1       $fs3, 0x198($k0)
    /* 1BB8 80001038 D75C01A0 */  ldc1       $fs4, 0x1A0($k0)
    /* 1BBC 8000103C D75E01A8 */  ldc1       $fs5, 0x1A8($k0)
    /* 1BC0 80001040 8F5B0118 */  lw         $k1, 0x118($k0) /* handwritten instruction */
    /* 1BC4 80001044 3C080400 */  lui        $t0, (0x4000000 >> 16)
    /* 1BC8 80001048 011B4024 */  and        $t0, $t0, $k1
    /* 1BCC 8000104C 11000011 */  beqz       $t0, .L80001094
    /* 1BD0 80001050 00000000 */   nop
    /* 1BD4 80001054 D74101B0 */  ldc1       $fv0f, 0x1B0($k0)
    /* 1BD8 80001058 D74301B8 */  ldc1       $fv1f, 0x1B8($k0)
    /* 1BDC 8000105C D74501C0 */  ldc1       $ft0f, 0x1C0($k0)
    /* 1BE0 80001060 D74701C8 */  ldc1       $ft1f, 0x1C8($k0)
    /* 1BE4 80001064 D74901D0 */  ldc1       $ft2f, 0x1D0($k0)
    /* 1BE8 80001068 D74B01D8 */  ldc1       $ft3f, 0x1D8($k0)
    /* 1BEC 8000106C D74D01E0 */  ldc1       $fa0f, 0x1E0($k0)
    /* 1BF0 80001070 D74F01E8 */  ldc1       $fa1f, 0x1E8($k0)
    /* 1BF4 80001074 D75101F0 */  ldc1       $ft4f, 0x1F0($k0)
    /* 1BF8 80001078 D75301F8 */  ldc1       $ft5f, 0x1F8($k0)
    /* 1BFC 8000107C D7550200 */  ldc1       $fs0f, 0x200($k0)
    /* 1C00 80001080 D7570208 */  ldc1       $fs1f, 0x208($k0)
    /* 1C04 80001084 D7590210 */  ldc1       $fs2f, 0x210($k0)
    /* 1C08 80001088 D75B0218 */  ldc1       $fs3f, 0x218($k0)
    /* 1C0C 8000108C D75D0220 */  ldc1       $fs4f, 0x220($k0)
    /* 1C10 80001090 D75F0228 */  ldc1       $fs5f, 0x228($k0)
  .L80001094:
    /* 1C14 80001094 DF5B0108 */  ld         $k1, 0x108($k0) /* handwritten instruction */
    /* 1C18 80001098 DF410020 */  ld         $at, 0x20($k0) /* handwritten instruction */
    /* 1C1C 8000109C DF420028 */  ld         $v0, 0x28($k0) /* handwritten instruction */
    /* 1C20 800010A0 DF430030 */  ld         $v1, 0x30($k0) /* handwritten instruction */
    /* 1C24 800010A4 DF440038 */  ld         $a0, 0x38($k0) /* handwritten instruction */
    /* 1C28 800010A8 DF450040 */  ld         $a1, 0x40($k0) /* handwritten instruction */
    /* 1C2C 800010AC DF460048 */  ld         $a2, 0x48($k0) /* handwritten instruction */
    /* 1C30 800010B0 DF470050 */  ld         $a3, 0x50($k0) /* handwritten instruction */
    /* 1C34 800010B4 DF480058 */  ld         $t0, 0x58($k0) /* handwritten instruction */
    /* 1C38 800010B8 DF490060 */  ld         $t1, 0x60($k0) /* handwritten instruction */
    /* 1C3C 800010BC 03600013 */  mtlo       $k1
    /* 1C40 800010C0 DF4A0068 */  ld         $t2, 0x68($k0) /* handwritten instruction */
    /* 1C44 800010C4 DF4B0070 */  ld         $t3, 0x70($k0) /* handwritten instruction */
    /* 1C48 800010C8 DF5B0110 */  ld         $k1, 0x110($k0) /* handwritten instruction */
    /* 1C4C 800010CC DF4C0078 */  ld         $t4, 0x78($k0) /* handwritten instruction */
    /* 1C50 800010D0 DF4D0080 */  ld         $t5, 0x80($k0) /* handwritten instruction */
    /* 1C54 800010D4 DF4E0088 */  ld         $t6, 0x88($k0) /* handwritten instruction */
    /* 1C58 800010D8 DF4F0090 */  ld         $t7, 0x90($k0) /* handwritten instruction */
    /* 1C5C 800010DC DF500098 */  ld         $s0, 0x98($k0) /* handwritten instruction */
    /* 1C60 800010E0 DF5100A0 */  ld         $s1, 0xA0($k0) /* handwritten instruction */
    /* 1C64 800010E4 DF5200A8 */  ld         $s2, 0xA8($k0) /* handwritten instruction */
    /* 1C68 800010E8 DF5300B0 */  ld         $s3, 0xB0($k0) /* handwritten instruction */
    /* 1C6C 800010EC DF5400B8 */  ld         $s4, 0xB8($k0) /* handwritten instruction */
    /* 1C70 800010F0 03600011 */  mthi       $k1
    /* 1C74 800010F4 DF5500C0 */  ld         $s5, 0xC0($k0) /* handwritten instruction */
    /* 1C78 800010F8 DF5600C8 */  ld         $s6, 0xC8($k0) /* handwritten instruction */
    /* 1C7C 800010FC DF5700D0 */  ld         $s7, 0xD0($k0) /* handwritten instruction */
    /* 1C80 80001100 DF5800D8 */  ld         $t8, 0xD8($k0) /* handwritten instruction */
    /* 1C84 80001104 DF5900E0 */  ld         $t9, 0xE0($k0) /* handwritten instruction */
    /* 1C88 80001108 DF5C00E8 */  ld         $gp, 0xE8($k0) /* handwritten instruction */
    /* 1C8C 8000110C DF5D00F0 */  ld         $sp, 0xF0($k0) /* handwritten instruction */
    /* 1C90 80001110 DF5E00F8 */  ld         $fp, 0xF8($k0) /* handwritten instruction */
    /* 1C94 80001114 DF5F0100 */  ld         $ra, 0x100($k0) /* handwritten instruction */
    /* 1C98 80001118 8F5B011C */  lw         $k1, 0x11C($k0) /* handwritten instruction */
    /* 1C9C 8000111C 409B7000 */  mtc0       $k1, $14 /* handwritten instruction */
    /* 1CA0 80001120 8F5B0128 */  lw         $k1, 0x128($k0) /* handwritten instruction */
    /* 1CA4 80001124 3C1A8001 */  lui        $k0, %hi(__OSGlobalIntMask) /* handwritten instruction */
    /* 1CA8 80001128 275A28D0 */  addiu      $k0, $k0, %lo(__OSGlobalIntMask) /* handwritten instruction */
    /* 1CAC 8000112C 8F5A0000 */  lw         $k0, 0x0($k0) /* handwritten instruction */
    /* 1CB0 80001130 001AD402 */  srl        $k0, $k0, 16
    /* 1CB4 80001134 037AD824 */  and        $k1, $k1, $k0
    /* 1CB8 80001138 001BD840 */  sll        $k1, $k1, 1
    /* 1CBC 8000113C 3C1A8001 */  lui        $k0, %hi(__osRcpImTable) /* handwritten instruction */
    /* 1CC0 80001140 275A1BC0 */  addiu      $k0, $k0, %lo(__osRcpImTable) /* handwritten instruction */
    /* 1CC4 80001144 037AD821 */  addu       $k1, $k1, $k0
    /* 1CC8 80001148 977B0000 */  lhu        $k1, 0x0($k1) /* handwritten instruction */
    /* 1CCC 8000114C 3C1AA430 */  lui        $k0, %hi(D_A430000C) /* handwritten instruction */
    /* 1CD0 80001150 275A000C */  addiu      $k0, $k0, %lo(D_A430000C) /* handwritten instruction */
    /* 1CD4 80001154 AF5B0000 */  sw         $k1, 0x0($k0) /* handwritten instruction */
    /* 1CD8 80001158 00000000 */  nop
    /* 1CDC 8000115C 00000000 */  nop
    /* 1CE0 80001160 00000000 */  nop
    /* 1CE4 80001164 00000000 */  nop
    /* 1CE8 80001168 42000018 */  eret /* handwritten instruction */
  alabel __osCleanupThread
    /* 1CEC 8000116C 00002025 */  or         $a0, $zero, $zero
    /* 1CF0 80001170 0C001B8C */  jal        osDestroyThread
    /* 1CF4 80001174 00000000 */   nop
endlabel __osDispatchThread
    /* 1CF8 80001178 00000000 */  nop
    /* 1CFC 8000117C 00000000 */  nop

.section .rodata, "a"

dlabel D_80011950
    /* 124D0 80011950 */ .byte 0x00
    /* 124D1 80011951 */ .byte 0x14
    /* 124D2 80011952 */ .byte 0x18
    /* 124D3 80011953 */ .byte 0x18
    /* 124D4 80011954 */ .byte 0x1C
    /* 124D5 80011955 */ .byte 0x1C
    /* 124D6 80011956 */ .byte 0x1C
    /* 124D7 80011957 */ .byte 0x1C
    /* 124D8 80011958 */ .byte 0x20
    /* 124D9 80011959 */ .byte 0x20
    /* 124DA 8001195A */ .byte 0x20
    /* 124DB 8001195B */ .byte 0x20
    /* 124DC 8001195C */ .byte 0x20
    /* 124DD 8001195D */ .byte 0x20
    /* 124DE 8001195E */ .byte 0x20
    /* 124DF 8001195F */ .byte 0x20
    /* 124E0 80011960 */ .byte 0x00
    /* 124E1 80011961 */ .byte 0x04
    /* 124E2 80011962 */ .byte 0x08
    /* 124E3 80011963 */ .byte 0x08
    /* 124E4 80011964 */ .byte 0x0C
    /* 124E5 80011965 */ .byte 0x0C
    /* 124E6 80011966 */ .byte 0x0C
    /* 124E7 80011967 */ .byte 0x0C
    /* 124E8 80011968 */ .byte 0x10
    /* 124E9 80011969 */ .byte 0x10
    /* 124EA 8001196A */ .byte 0x10
    /* 124EB 8001196B */ .byte 0x10
    /* 124EC 8001196C */ .byte 0x10
    /* 124ED 8001196D */ .byte 0x10
    /* 124EE 8001196E */ .byte 0x10
    /* 124EF 8001196F */ .byte 0x10
dlabel jtbl_80011970
    /* 124F0 80011970 80000C68 */ .word .L80000C68
    /* 124F4 80011974 80000C2C */ .word .L80000C2C
    /* 124F8 80011978 80000C08 */ .word .L80000C08
    /* 124FC 8001197C 80000A58 */ .word .L80000A58
    /* 12500 80011980 80000A00 */ .word .L80000A00
    /* 12504 80011984 80000BA4 */ .word .L80000BA4
    /* 12508 80011988 800009C4 */ .word .L800009C4
    /* 1250C 8001198C 800009D0 */ .word .L800009D0
    /* 12510 80011990 800009DC */ .word .L800009DC
    /* 12514 80011994 00000000 */ .word 0x00000000
    /* 12518 80011998 00000000 */ .word 0x00000000
    /* 1251C 8001199C 00010000 */ .word 0x00010000
    /* 12520 800119A0 00000000 */ .word 0x00000000
    /* 12524 800119A4 01010101 */ .word 0x01010101
    /* 12528 800119A8 01010101 */ .word 0x01010101
    /* 1252C 800119AC 01010101 */ .word 0x01010101
    /* 12530 800119B0 01010100 */ .word 0x01010100
    /* 12534 800119B4 00000000 */ .word 0x00000000
    /* 12538 800119B8 00000000 */ .word 0x00000000
    /* 1253C 800119BC 00000000 */ .word 0x00000000

.section .data, "wa"

dlabel D_80012120
    /* 12CA0 80012120 00000000 */ .word 0x00000000
    /* 12CA4 80012124 00000000 */ .word 0x00000000
    /* 12CA8 80012128 00000000 */ .word 0x00000000
    /* 12CAC 8001212C 00000000 */ .word 0x00000000
    /* 12CB0 80012130 00000000 */ .word 0x00000000
    /* 12CB4 80012134 00000000 */ .word 0x00000000
    /* 12CB8 80012138 00000000 */ .word 0x00000000
    /* 12CBC 8001213C 00000000 */ .word 0x00000000
dlabel D_80012140
    /* 12CC0 80012140 00000000 */ .word 0x00000000
    /* 12CC4 80012144 00000000 */ .word 0x00000000
    /* 12CC8 80012148 00000004 */ .word 0x00000004
    /* 12CCC 8001214C 00000000 */ .word 0x00000000

.section .bss, "wa"

dlabel __osThreadSave
    .space 0x1B0
