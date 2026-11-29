#include "table0.h"

#define TABLE0_BLOCKS(X) \
    X(00) X(01) X(02) X(03) X(04) X(05) X(06) X(07) \
    X(08) X(09) X(10) X(11) X(12) X(13) X(14) X(15) \
    X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) \
    X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31) \
    X(32) X(33) X(34) X(35) X(36) X(37) X(38) X(39) \
    X(40) X(41) X(42) X(43) X(44) X(45) X(46) X(47) \
    X(48) X(49) X(50) X(51) X(52) X(53) X(54) X(55) \
    X(56) X(57) X(58) X(59) X(60) X(61) X(62) X(63) \
    X(64) X(65)

#define TABLE0_EXTERN(n) \
  extern u8 table0_##n##_rom[], table0_##n##_size[], table0_##n##_vram[], table0_##n##_vram_end[];
#define TABLE0_ENTRY(n) \
  {(u32)table0_##n##_rom, (u32)table0_##n##_size, (u32)table0_##n##_vram, (u32)table0_##n##_vram_end}

TABLE0_BLOCKS(TABLE0_EXTERN)
extern u8 table0_end_rom[];

Table0Entry Table0_tbl[] = {
    {0x4F564552, 0x4C415954, 0x41424C45, 0x4E554D43},
    TABLE0_ENTRY(00),
    TABLE0_ENTRY(01),
    TABLE0_ENTRY(02),
    TABLE0_ENTRY(03),
    TABLE0_ENTRY(04),
    TABLE0_ENTRY(05),
    TABLE0_ENTRY(06),
    TABLE0_ENTRY(07),
    TABLE0_ENTRY(08),
    TABLE0_ENTRY(09),
    TABLE0_ENTRY(10),
    TABLE0_ENTRY(11),
    TABLE0_ENTRY(12),
    TABLE0_ENTRY(13),
    TABLE0_ENTRY(14),
    TABLE0_ENTRY(15),
    TABLE0_ENTRY(16),
    TABLE0_ENTRY(17),
    TABLE0_ENTRY(18),
    TABLE0_ENTRY(19),
    TABLE0_ENTRY(20),
    TABLE0_ENTRY(21),
    TABLE0_ENTRY(22),
    TABLE0_ENTRY(23),
    TABLE0_ENTRY(24),
    TABLE0_ENTRY(25),
    TABLE0_ENTRY(26),
    TABLE0_ENTRY(27),
    TABLE0_ENTRY(28),
    TABLE0_ENTRY(29),
    TABLE0_ENTRY(30),
    TABLE0_ENTRY(31),
    TABLE0_ENTRY(32),
    TABLE0_ENTRY(33),
    TABLE0_ENTRY(34),
    TABLE0_ENTRY(35),
    TABLE0_ENTRY(36),
    TABLE0_ENTRY(37),
    TABLE0_ENTRY(38),
    TABLE0_ENTRY(39),
    TABLE0_ENTRY(40),
    TABLE0_ENTRY(41),
    TABLE0_ENTRY(42),
    TABLE0_ENTRY(43),
    TABLE0_ENTRY(44),
    TABLE0_ENTRY(45),
    TABLE0_ENTRY(46),
    TABLE0_ENTRY(47),
    TABLE0_ENTRY(48),
    TABLE0_ENTRY(49),
    TABLE0_ENTRY(50),
    TABLE0_ENTRY(51),
    TABLE0_ENTRY(52),
    TABLE0_ENTRY(53),
    TABLE0_ENTRY(54),
    TABLE0_ENTRY(55),
    TABLE0_ENTRY(56),
    TABLE0_ENTRY(57),
    TABLE0_ENTRY(58),
    TABLE0_ENTRY(59),
    TABLE0_ENTRY(60),
    TABLE0_ENTRY(61),
    TABLE0_ENTRY(62),
    TABLE0_ENTRY(63),
    TABLE0_ENTRY(64),
    TABLE0_ENTRY(65),
    {(u32)table0_end_rom, 0xCDCDCDCD, 0, 0},
};

Table0Entry *Table0_entry(s32 block) {
    return &Table0_tbl[block];
}
