SECTIONS
{
    HIDDEN(__romPos = 0);
    header_ROM_START = __romPos;
    header_VRAM = ADDR(.header);
    .header : AT(header_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        header_DATA_START = .;
        build/asm/header.o(.data);
        header_DATA_END = .;
        header_DATA_SIZE = ABSOLUTE(header_DATA_END - header_DATA_START);
    }
    __romPos += SIZEOF(.header);
    header_ROM_END = __romPos;
    header_VRAM_END = .;

    ipl3_ROM_START = __romPos;
    ipl3_VRAM = ADDR(.ipl3);
    .ipl3 : AT(ipl3_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        ipl3_DATA_START = .;
        build/assets/ipl3.o(.data);
        ipl3_DATA_END = .;
        ipl3_DATA_SIZE = ABSOLUTE(ipl3_DATA_END - ipl3_DATA_START);
    }
    __romPos += SIZEOF(.ipl3);
    ipl3_ROM_END = __romPos;
    ipl3_VRAM_END = .;

    boot_ROM_START = __romPos;
    boot_VRAM = ADDR(.boot);
    .boot 0x80000480 : AT(boot_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        boot_TEXT_START = .;
        build/asm/boot/entry.o(.text);
        build/asm/boot/cop0.o(.text);
        build/src/boot/main.o(.text);
        build/asm/boot/exceptasm.o(.text);
        build/src/boot/table.o(.text);
        build/src/boot/zlib/adler32.o(.text);
        build/src/boot/heap.o(.text);
        build/src/boot/zlib/infblock.o(.text);
        build/src/boot/zlib/infcodes.o(.text);
        build/src/boot/zlib/inffast.o(.text);
        build/src/boot/zlib/inflate.o(.text);
        build/src/boot/zlib/inftrees.o(.text);
        build/src/boot/zlib/infutil.o(.text);
        build/src/boot/unzip.o(.text);
        build/src/boot/zlib/zutil.o(.text);
        build/src/boot/file.o(.text);
        build/asm/boot/libgcc_udivdi3.o(.text);
        build/lib/ultralib/src/libc/bzero.o(.text);
        build/lib/ultralib/src/io/contreaddata.o(.text);
        build/lib/ultralib/src/io/controller.o(.text);
        build/lib/ultralib/src/gu/cosf.o(.text);
        build/lib/ultralib/src/os/createmesgqueue.o(.text);
        build/lib/ultralib/src/os/createthread.o(.text);
        build/lib/ultralib/src/os/destroythread.o(.text);
        build/lib/ultralib/src/io/dpctr.o(.text);
        build/lib/ultralib/src/io/dpsetstat.o(.text);
        build/lib/ultralib/src/io/epidma.o(.text);
        build/lib/ultralib/src/os/getcount.o(.text);
        build/lib/ultralib/src/os/getthreadpri.o(.text);
        build/lib/ultralib/src/os/gettime.o(.text);
        build/lib/ultralib/src/os/initialize.o(.text);
        build/lib/ultralib/src/os/getsr.o(.text);
        build/lib/ultralib/src/os/interrupt.o(.text);
        build/lib/ultralib/src/os/invaldcache.o(.text);
        build/lib/ultralib/src/os/invalicache.o(.text);
        build/lib/ultralib/src/os/jammesg.o(.text);
        build/lib/ultralib/src/io/leointerrupt.o(.text);
        build/lib/ultralib/src/io/epirawdma.o(.text);
        build/lib/ultralib/src/io/leodiskinit.o(.text);
        build/lib/ultralib/src/os/maptlbrdb.o(.text);
        build/lib/ultralib/src/io/motor.o(.text);
        build/lib/ultralib/src/io/contramread.o(.text);
        build/lib/ultralib/src/io/contramwrite.o(.text);
        build/lib/ultralib/src/io/crc.o(.text);
        build/lib/ultralib/src/gu/mtxutil.o(.text);
        build/asm/boot/pad_80009260.o(.text);
        build/lib/ultralib/src/gu/perspective.o(.text);
        build/lib/ultralib/src/io/pfsallocatefile.o(.text);
        build/lib/ultralib/src/io/contpfs.o(.text);
        build/lib/ultralib/src/io/pfsfilestate.o(.text);
        build/lib/ultralib/src/io/pfsfreeblocks.o(.text);
        build/lib/ultralib/src/io/pfsgetstatus.o(.text);
        build/lib/ultralib/src/io/pfsinitpak.o(.text);
        build/lib/ultralib/src/io/pfschecker.o(.text);
        build/lib/ultralib/src/io/pfsisplug.o(.text);
        build/lib/ultralib/src/io/pfsreadwritefile.o(.text);
        build/lib/ultralib/src/io/pfssearchfile.o(.text);
        build/lib/ultralib/src/io/pidma.o(.text);
        build/lib/ultralib/src/io/pigetcmdq.o(.text);
        build/lib/ultralib/src/io/pigetstat.o(.text);
        build/lib/ultralib/src/io/pimgr.o(.text);
        build/lib/ultralib/src/io/cartrominit.o(.text);
        build/lib/ultralib/src/io/devmgr.o(.text);
        build/lib/ultralib/src/io/epirawread.o(.text);
        build/lib/ultralib/src/debug/assert.o(.text);
        build/lib/ultralib/src/io/epirawwrite.o(.text);
        build/lib/ultralib/src/io/piacs.o(.text);
        build/lib/ultralib/src/io/pirawdma.o(.text);
        build/lib/ultralib/src/io/pirawread.o(.text);
        build/lib/ultralib/src/os/recvmesg.o(.text);
        build/lib/ultralib/src/os/resetglobalintmask.o(.text);
        build/lib/ultralib/src/os/sendmesg.o(.text);
        build/lib/ultralib/src/os/seteventmesg.o(.text);
        build/lib/ultralib/src/os/setfpccsr.o(.text);
        build/lib/ultralib/src/os/setglobalintmask.o(.text);
        build/lib/ultralib/src/os/setintmask.o(.text);
        build/lib/ultralib/src/os/setsr.o(.text);
        build/lib/ultralib/src/os/setthreadpri.o(.text);
        build/lib/ultralib/src/os/settimer.o(.text);
        build/lib/ultralib/src/io/siacs.o(.text);
        build/lib/ultralib/src/gu/sinf.o(.text);
        build/lib/ultralib/src/io/sirawdma.o(.text);
        build/lib/ultralib/src/io/si.o(.text);
        build/lib/ultralib/src/io/sirawread.o(.text);
        build/lib/ultralib/src/io/sirawwrite.o(.text);
        build/lib/ultralib/src/libc/sprintf.o(.text);
        build/lib/ultralib/src/io/sptask.o(.text);
        build/lib/ultralib/src/libc/bcopy.o(.text);
        build/lib/ultralib/src/io/sp.o(.text);
        build/lib/ultralib/src/io/sprawdma.o(.text);
        build/lib/ultralib/src/io/spsetpc.o(.text);
        build/lib/ultralib/src/io/spsetstat.o(.text);
        build/lib/ultralib/src/io/sptaskyielded.o(.text);
        build/lib/ultralib/src/io/spgetstat.o(.text);
        build/lib/ultralib/src/gu/sqrtf.o(.text);
        build/lib/ultralib/src/os/startthread.o(.text);
        build/lib/ultralib/src/os/stopthread.o(.text);
        build/lib/ultralib/src/os/stoptimer.o(.text);
        build/lib/ultralib/src/os/setcompare.o(.text);
        build/lib/ultralib/src/libc/string.o(.text);
        build/lib/ultralib/src/os/thread.o(.text);
        build/lib/ultralib/src/os/timerintr.o(.text);
        build/lib/ultralib/src/gu/us2dex.o(.text);
        build/lib/ultralib/src/io/viblack.o(.text);
        build/lib/ultralib/src/io/vi.o(.text);
        build/lib/ultralib/src/io/vimgr.o(.text);
        build/lib/ultralib/src/io/vigetcurrcontext.o(.text);
        build/lib/ultralib/src/os/virtualtophysical.o(.text);
        build/lib/ultralib/src/os/probetlb.o(.text);
        build/lib/ultralib/src/io/visetevent.o(.text);
        build/lib/ultralib/src/io/visetmode.o(.text);
        build/lib/ultralib/src/io/visetspecial.o(.text);
        build/lib/ultralib/src/io/visetxscale.o(.text);
        build/lib/ultralib/src/io/visetyscale.o(.text);
        build/lib/ultralib/src/io/viswapbuf.o(.text);
        build/lib/ultralib/src/io/viswapcontext.o(.text);
        build/lib/ultralib/src/os/writebackdcache.o(.text);
        build/lib/ultralib/src/os/writebackdcacheall.o(.text);
        build/lib/ultralib/src/libc/xprintf.o(.text);
        build/lib/ultralib/src/libc/xldtob.o(.text);
        build/lib/ultralib/src/libc/ldiv.o(.text);
        build/asm/boot/libgcc_divdi3.o(.text);
        build/lib/ultralib/src/libc/xlitob.o(.text);
        build/asm/boot/libgcc_umoddi3.o(.text);
        build/lib/ultralib/src/os/yieldthread.o(.text);
        build/lib/ultralib/src/io/aisetfreq.o(.text);
        build/lib/ultralib/src/io/aisetnextbuf.o(.text);
        build/lib/ultralib/src/io/ai.o(.text);
        . = ALIGN(., 16);
        boot_TEXT_END = .;
        boot_TEXT_SIZE = ABSOLUTE(boot_TEXT_END - boot_TEXT_START);
        boot_RODATA_START = .;
        build/src/boot/main.o(.rodata);
        build/src/boot/zlib/infblock.o(.rodata);
        build/src/boot/zlib/infcodes.o(.rodata);
        build/src/boot/zlib/inffast.o(.rodata);
        build/src/boot/zlib/inflate.o(.rodata);
        build/src/boot/zlib/inftrees.o(.rodata);
        build/src/boot/unzip.o(.rodata);
        build/src/boot/zlib/zutil.o(.rodata);
        build/src/boot/file.o(.rodata);
        build/asm/boot/exceptasm.o(.rodata);
        build/asm/boot/libgcc_udivdi3.o(.rodata);
        build/lib/ultralib/src/gu/cosf.o(.rodata);
        build/lib/ultralib/src/gu/libm_vals.o(.rodata);
        build/lib/ultralib/src/gu/perspective.o(.rodata);
        build/lib/ultralib/src/io/devmgr.o(.rodata);
        build/lib/ultralib/src/io/epirawread.o(.rodata);
        build/lib/ultralib/src/io/pirawread.o(.rodata);
        build/lib/ultralib/src/os/setintmask.o(.rodata);
        build/lib/ultralib/src/gu/sinf.o(.rodata);
        build/lib/ultralib/src/io/sirawdma.o(.rodata);
        build/lib/ultralib/src/io/sirawread.o(.rodata);
        build/lib/ultralib/src/io/sirawwrite.o(.rodata);
        build/lib/ultralib/src/io/sprawdma.o(.rodata);
        build/lib/ultralib/src/io/visetxscale.o(.rodata);
        build/lib/ultralib/src/io/viswapcontext.o(.rodata);
        build/lib/ultralib/src/libc/xprintf.o(.rodata);
        build/lib/ultralib/src/libc/xldtob.o(.rodata);
        build/asm/boot/libgcc_divdi3.o(.rodata);
        build/asm/boot/libgcc_umoddi3.o(.rodata);
        build/lib/ultralib/src/io/aisetfreq.o(.rodata);
        . = ALIGN(., 16);
        boot_RODATA_END = .;
        boot_RODATA_SIZE = ABSOLUTE(boot_RODATA_END - boot_RODATA_START);
        boot_DATA_START = .;
        build/src/boot/main.o(.data);
        build/asm/boot/exceptasm.o(.data);
        build/src/boot/table.o(.data);
        build/src/boot/zlib/infblock.o(.data);
        build/src/boot/zlib/inftrees.o(.data);
        build/src/boot/zlib/infutil.o(.data);
        build/src/boot/unzip.o(.data);
        build/src/boot/zlib/zutil.o(.data);
        build/src/boot/file.o(.data);
        build/lib/ultralib/src/io/controller.o(.data);
        build/lib/ultralib/src/os/initialize.o(.data);
        build/lib/ultralib/src/io/motor.o(.data);
        build/lib/ultralib/src/io/pimgr.o(.data);
        build/lib/ultralib/src/io/piacs.o(.data);
        build/lib/ultralib/src/io/siacs.o(.data);
        build/lib/ultralib/src/os/thread.o(.data);
        build/lib/ultralib/src/os/timerintr.o(.data);
        build/lib/ultralib/src/io/vi.o(.data);
        build/lib/ultralib/src/io/vimgr.o(.data);
        build/lib/ultralib/src/vimodes/vimodempallan1.o(.data);
        build/lib/ultralib/src/vimodes/vimodentsclan1.o(.data);
        build/lib/ultralib/src/vimodes/vimodepallan1.o(.data);
        build/lib/ultralib/src/io/vitbl.o(.data);
        build/lib/ultralib/src/libc/xprintf.o(.data);
        build/lib/ultralib/src/libc/xlitob.o(.data);
        build/lib/ultralib/src/io/aisetnextbuf.o(.data);
        . = ALIGN(., 16);
        boot_DATA_END = .;
        boot_DATA_SIZE = ABSOLUTE(boot_DATA_END - boot_DATA_START);
    }
    boot_bss_VRAM = ADDR(.boot_bss);
    .boot_bss (NOLOAD) : SUBALIGN(16)
    {
        FILL(0x00000000);
        boot_BSS_START = .;
        build/src/boot/heap.o(.bss);
        build/src/boot/zlib/inftrees.o(.bss);
        build/src/boot/bss/80014F60.o(.bss);
        build/asm/boot/exceptasm.o(.bss);
        build/src/boot/bss/800151B0.o(.bss);
        build/lib/ultralib/src/io/pimgr.o(.bss);
        build/src/boot/bss/80017680.o(.bss);
        build/lib/ultralib/src/io/piacs.o(.bss);
        build/src/boot/bss/80017710.o(.bss);
        build/lib/ultralib/src/io/siacs.o(.bss);
        build/src/boot/bss/800177C0.o(.bss);
        build/lib/ultralib/src/io/sptask.o(.bss);
        build/src/boot/bss/80017820.o(.bss);
        build/lib/ultralib/src/io/vimgr.o(.bss);
        . = ALIGN(., 16);
        boot_BSS_END = .;
        boot_BSS_SIZE = ABSOLUTE(boot_BSS_END - boot_BSS_START);
    }
    __romPos += SIZEOF(.boot);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    boot_ROM_END = __romPos;
    boot_VRAM_END = .;

    block0_zlib_ROM_START = __romPos;
    block0_zlib_VRAM = ADDR(.block0_zlib);
    .block0_zlib : AT(block0_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block0_zlib_DATA_START = .;
        build/assets/block0_zlib.o(.data);
        block0_zlib_DATA_END = .;
        block0_zlib_DATA_SIZE = ABSOLUTE(block0_zlib_DATA_END - block0_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block0_zlib);
    block0_zlib_ROM_END = __romPos;
    block0_zlib_VRAM_END = .;

    block01_zlib_ROM_START = __romPos;
    block01_zlib_VRAM = ADDR(.block01_zlib);
    .block01_zlib : AT(block01_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block01_zlib_DATA_START = .;
        build/assets/block01_zlib.o(.data);
        block01_zlib_DATA_END = .;
        block01_zlib_DATA_SIZE = ABSOLUTE(block01_zlib_DATA_END - block01_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block01_zlib);
    block01_zlib_ROM_END = __romPos;
    block01_zlib_VRAM_END = .;

    block02_zlib_ROM_START = __romPos;
    block02_zlib_VRAM = ADDR(.block02_zlib);
    .block02_zlib : AT(block02_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block02_zlib_DATA_START = .;
        build/assets/block02_zlib.o(.data);
        block02_zlib_DATA_END = .;
        block02_zlib_DATA_SIZE = ABSOLUTE(block02_zlib_DATA_END - block02_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block02_zlib);
    block02_zlib_ROM_END = __romPos;
    block02_zlib_VRAM_END = .;

    block03_zlib_ROM_START = __romPos;
    block03_zlib_VRAM = ADDR(.block03_zlib);
    .block03_zlib : AT(block03_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block03_zlib_DATA_START = .;
        build/assets/block03_zlib.o(.data);
        block03_zlib_DATA_END = .;
        block03_zlib_DATA_SIZE = ABSOLUTE(block03_zlib_DATA_END - block03_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block03_zlib);
    block03_zlib_ROM_END = __romPos;
    block03_zlib_VRAM_END = .;

    block04_zlib_ROM_START = __romPos;
    block04_zlib_VRAM = ADDR(.block04_zlib);
    .block04_zlib : AT(block04_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block04_zlib_DATA_START = .;
        build/assets/block04_zlib.o(.data);
        block04_zlib_DATA_END = .;
        block04_zlib_DATA_SIZE = ABSOLUTE(block04_zlib_DATA_END - block04_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block04_zlib);
    block04_zlib_ROM_END = __romPos;
    block04_zlib_VRAM_END = .;

    block06_zlib_ROM_START = __romPos;
    block06_zlib_VRAM = ADDR(.block06_zlib);
    .block06_zlib : AT(block06_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block06_zlib_DATA_START = .;
        build/assets/block06_zlib.o(.data);
        block06_zlib_DATA_END = .;
        block06_zlib_DATA_SIZE = ABSOLUTE(block06_zlib_DATA_END - block06_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block06_zlib);
    block06_zlib_ROM_END = __romPos;
    block06_zlib_VRAM_END = .;

    block09_zlib_ROM_START = __romPos;
    block09_zlib_VRAM = ADDR(.block09_zlib);
    .block09_zlib : AT(block09_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block09_zlib_DATA_START = .;
        build/assets/block09_zlib.o(.data);
        block09_zlib_DATA_END = .;
        block09_zlib_DATA_SIZE = ABSOLUTE(block09_zlib_DATA_END - block09_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block09_zlib);
    block09_zlib_ROM_END = __romPos;
    block09_zlib_VRAM_END = .;

    block10_zlib_ROM_START = __romPos;
    block10_zlib_VRAM = ADDR(.block10_zlib);
    .block10_zlib : AT(block10_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block10_zlib_DATA_START = .;
        build/assets/block10_zlib.o(.data);
        block10_zlib_DATA_END = .;
        block10_zlib_DATA_SIZE = ABSOLUTE(block10_zlib_DATA_END - block10_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block10_zlib);
    block10_zlib_ROM_END = __romPos;
    block10_zlib_VRAM_END = .;

    block11_zlib_ROM_START = __romPos;
    block11_zlib_VRAM = ADDR(.block11_zlib);
    .block11_zlib : AT(block11_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block11_zlib_DATA_START = .;
        build/assets/block11_zlib.o(.data);
        block11_zlib_DATA_END = .;
        block11_zlib_DATA_SIZE = ABSOLUTE(block11_zlib_DATA_END - block11_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block11_zlib);
    block11_zlib_ROM_END = __romPos;
    block11_zlib_VRAM_END = .;

    block12_zlib_ROM_START = __romPos;
    block12_zlib_VRAM = ADDR(.block12_zlib);
    .block12_zlib : AT(block12_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block12_zlib_DATA_START = .;
        build/assets/block12_zlib.o(.data);
        block12_zlib_DATA_END = .;
        block12_zlib_DATA_SIZE = ABSOLUTE(block12_zlib_DATA_END - block12_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block12_zlib);
    block12_zlib_ROM_END = __romPos;
    block12_zlib_VRAM_END = .;

    block13_zlib_ROM_START = __romPos;
    block13_zlib_VRAM = ADDR(.block13_zlib);
    .block13_zlib : AT(block13_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block13_zlib_DATA_START = .;
        build/assets/block13_zlib.o(.data);
        block13_zlib_DATA_END = .;
        block13_zlib_DATA_SIZE = ABSOLUTE(block13_zlib_DATA_END - block13_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block13_zlib);
    block13_zlib_ROM_END = __romPos;
    block13_zlib_VRAM_END = .;

    block14_zlib_ROM_START = __romPos;
    block14_zlib_VRAM = ADDR(.block14_zlib);
    .block14_zlib : AT(block14_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block14_zlib_DATA_START = .;
        build/assets/block14_zlib.o(.data);
        block14_zlib_DATA_END = .;
        block14_zlib_DATA_SIZE = ABSOLUTE(block14_zlib_DATA_END - block14_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block14_zlib);
    block14_zlib_ROM_END = __romPos;
    block14_zlib_VRAM_END = .;

    block15_zlib_ROM_START = __romPos;
    block15_zlib_VRAM = ADDR(.block15_zlib);
    .block15_zlib : AT(block15_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block15_zlib_DATA_START = .;
        build/assets/block15_zlib.o(.data);
        block15_zlib_DATA_END = .;
        block15_zlib_DATA_SIZE = ABSOLUTE(block15_zlib_DATA_END - block15_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block15_zlib);
    block15_zlib_ROM_END = __romPos;
    block15_zlib_VRAM_END = .;

    block16_zlib_ROM_START = __romPos;
    block16_zlib_VRAM = ADDR(.block16_zlib);
    .block16_zlib : AT(block16_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block16_zlib_DATA_START = .;
        build/assets/block16_zlib.o(.data);
        block16_zlib_DATA_END = .;
        block16_zlib_DATA_SIZE = ABSOLUTE(block16_zlib_DATA_END - block16_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block16_zlib);
    block16_zlib_ROM_END = __romPos;
    block16_zlib_VRAM_END = .;

    block17_zlib_ROM_START = __romPos;
    block17_zlib_VRAM = ADDR(.block17_zlib);
    .block17_zlib : AT(block17_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block17_zlib_DATA_START = .;
        build/assets/block17_zlib.o(.data);
        block17_zlib_DATA_END = .;
        block17_zlib_DATA_SIZE = ABSOLUTE(block17_zlib_DATA_END - block17_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block17_zlib);
    block17_zlib_ROM_END = __romPos;
    block17_zlib_VRAM_END = .;

    block18_zlib_ROM_START = __romPos;
    block18_zlib_VRAM = ADDR(.block18_zlib);
    .block18_zlib : AT(block18_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block18_zlib_DATA_START = .;
        build/assets/block18_zlib.o(.data);
        block18_zlib_DATA_END = .;
        block18_zlib_DATA_SIZE = ABSOLUTE(block18_zlib_DATA_END - block18_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block18_zlib);
    block18_zlib_ROM_END = __romPos;
    block18_zlib_VRAM_END = .;

    block19_zlib_ROM_START = __romPos;
    block19_zlib_VRAM = ADDR(.block19_zlib);
    .block19_zlib : AT(block19_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block19_zlib_DATA_START = .;
        build/assets/block19_zlib.o(.data);
        block19_zlib_DATA_END = .;
        block19_zlib_DATA_SIZE = ABSOLUTE(block19_zlib_DATA_END - block19_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block19_zlib);
    block19_zlib_ROM_END = __romPos;
    block19_zlib_VRAM_END = .;

    block20_zlib_ROM_START = __romPos;
    block20_zlib_VRAM = ADDR(.block20_zlib);
    .block20_zlib : AT(block20_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block20_zlib_DATA_START = .;
        build/assets/block20_zlib.o(.data);
        block20_zlib_DATA_END = .;
        block20_zlib_DATA_SIZE = ABSOLUTE(block20_zlib_DATA_END - block20_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block20_zlib);
    block20_zlib_ROM_END = __romPos;
    block20_zlib_VRAM_END = .;

    block21_zlib_ROM_START = __romPos;
    block21_zlib_VRAM = ADDR(.block21_zlib);
    .block21_zlib : AT(block21_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block21_zlib_DATA_START = .;
        build/assets/block21_zlib.o(.data);
        block21_zlib_DATA_END = .;
        block21_zlib_DATA_SIZE = ABSOLUTE(block21_zlib_DATA_END - block21_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block21_zlib);
    block21_zlib_ROM_END = __romPos;
    block21_zlib_VRAM_END = .;

    block22_zlib_ROM_START = __romPos;
    block22_zlib_VRAM = ADDR(.block22_zlib);
    .block22_zlib : AT(block22_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block22_zlib_DATA_START = .;
        build/assets/block22_zlib.o(.data);
        block22_zlib_DATA_END = .;
        block22_zlib_DATA_SIZE = ABSOLUTE(block22_zlib_DATA_END - block22_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block22_zlib);
    block22_zlib_ROM_END = __romPos;
    block22_zlib_VRAM_END = .;

    block23_zlib_ROM_START = __romPos;
    block23_zlib_VRAM = ADDR(.block23_zlib);
    .block23_zlib : AT(block23_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block23_zlib_DATA_START = .;
        build/assets/block23_zlib.o(.data);
        block23_zlib_DATA_END = .;
        block23_zlib_DATA_SIZE = ABSOLUTE(block23_zlib_DATA_END - block23_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block23_zlib);
    block23_zlib_ROM_END = __romPos;
    block23_zlib_VRAM_END = .;

    block24_zlib_ROM_START = __romPos;
    block24_zlib_VRAM = ADDR(.block24_zlib);
    .block24_zlib : AT(block24_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block24_zlib_DATA_START = .;
        build/assets/block24_zlib.o(.data);
        block24_zlib_DATA_END = .;
        block24_zlib_DATA_SIZE = ABSOLUTE(block24_zlib_DATA_END - block24_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block24_zlib);
    block24_zlib_ROM_END = __romPos;
    block24_zlib_VRAM_END = .;

    block25_zlib_ROM_START = __romPos;
    block25_zlib_VRAM = ADDR(.block25_zlib);
    .block25_zlib : AT(block25_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block25_zlib_DATA_START = .;
        build/assets/block25_zlib.o(.data);
        block25_zlib_DATA_END = .;
        block25_zlib_DATA_SIZE = ABSOLUTE(block25_zlib_DATA_END - block25_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block25_zlib);
    block25_zlib_ROM_END = __romPos;
    block25_zlib_VRAM_END = .;

    block26_zlib_ROM_START = __romPos;
    block26_zlib_VRAM = ADDR(.block26_zlib);
    .block26_zlib : AT(block26_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block26_zlib_DATA_START = .;
        build/assets/block26_zlib.o(.data);
        block26_zlib_DATA_END = .;
        block26_zlib_DATA_SIZE = ABSOLUTE(block26_zlib_DATA_END - block26_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block26_zlib);
    block26_zlib_ROM_END = __romPos;
    block26_zlib_VRAM_END = .;

    block27_zlib_ROM_START = __romPos;
    block27_zlib_VRAM = ADDR(.block27_zlib);
    .block27_zlib : AT(block27_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block27_zlib_DATA_START = .;
        build/assets/block27_zlib.o(.data);
        block27_zlib_DATA_END = .;
        block27_zlib_DATA_SIZE = ABSOLUTE(block27_zlib_DATA_END - block27_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block27_zlib);
    block27_zlib_ROM_END = __romPos;
    block27_zlib_VRAM_END = .;

    block28_zlib_ROM_START = __romPos;
    block28_zlib_VRAM = ADDR(.block28_zlib);
    .block28_zlib : AT(block28_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block28_zlib_DATA_START = .;
        build/assets/block28_zlib.o(.data);
        block28_zlib_DATA_END = .;
        block28_zlib_DATA_SIZE = ABSOLUTE(block28_zlib_DATA_END - block28_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block28_zlib);
    block28_zlib_ROM_END = __romPos;
    block28_zlib_VRAM_END = .;

    block29_zlib_ROM_START = __romPos;
    block29_zlib_VRAM = ADDR(.block29_zlib);
    .block29_zlib : AT(block29_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block29_zlib_DATA_START = .;
        build/assets/block29_zlib.o(.data);
        block29_zlib_DATA_END = .;
        block29_zlib_DATA_SIZE = ABSOLUTE(block29_zlib_DATA_END - block29_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block29_zlib);
    block29_zlib_ROM_END = __romPos;
    block29_zlib_VRAM_END = .;

    block30_zlib_ROM_START = __romPos;
    block30_zlib_VRAM = ADDR(.block30_zlib);
    .block30_zlib : AT(block30_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block30_zlib_DATA_START = .;
        build/assets/block30_zlib.o(.data);
        block30_zlib_DATA_END = .;
        block30_zlib_DATA_SIZE = ABSOLUTE(block30_zlib_DATA_END - block30_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block30_zlib);
    block30_zlib_ROM_END = __romPos;
    block30_zlib_VRAM_END = .;

    block31_zlib_ROM_START = __romPos;
    block31_zlib_VRAM = ADDR(.block31_zlib);
    .block31_zlib : AT(block31_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block31_zlib_DATA_START = .;
        build/assets/block31_zlib.o(.data);
        block31_zlib_DATA_END = .;
        block31_zlib_DATA_SIZE = ABSOLUTE(block31_zlib_DATA_END - block31_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block31_zlib);
    block31_zlib_ROM_END = __romPos;
    block31_zlib_VRAM_END = .;

    block32_zlib_ROM_START = __romPos;
    block32_zlib_VRAM = ADDR(.block32_zlib);
    .block32_zlib : AT(block32_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block32_zlib_DATA_START = .;
        build/assets/block32_zlib.o(.data);
        block32_zlib_DATA_END = .;
        block32_zlib_DATA_SIZE = ABSOLUTE(block32_zlib_DATA_END - block32_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block32_zlib);
    block32_zlib_ROM_END = __romPos;
    block32_zlib_VRAM_END = .;

    block33_zlib_ROM_START = __romPos;
    block33_zlib_VRAM = ADDR(.block33_zlib);
    .block33_zlib : AT(block33_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block33_zlib_DATA_START = .;
        build/assets/block33_zlib.o(.data);
        block33_zlib_DATA_END = .;
        block33_zlib_DATA_SIZE = ABSOLUTE(block33_zlib_DATA_END - block33_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block33_zlib);
    block33_zlib_ROM_END = __romPos;
    block33_zlib_VRAM_END = .;

    block34_zlib_ROM_START = __romPos;
    block34_zlib_VRAM = ADDR(.block34_zlib);
    .block34_zlib : AT(block34_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block34_zlib_DATA_START = .;
        build/assets/block34_zlib.o(.data);
        block34_zlib_DATA_END = .;
        block34_zlib_DATA_SIZE = ABSOLUTE(block34_zlib_DATA_END - block34_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block34_zlib);
    block34_zlib_ROM_END = __romPos;
    block34_zlib_VRAM_END = .;

    block35_zlib_ROM_START = __romPos;
    block35_zlib_VRAM = ADDR(.block35_zlib);
    .block35_zlib : AT(block35_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block35_zlib_DATA_START = .;
        build/assets/block35_zlib.o(.data);
        block35_zlib_DATA_END = .;
        block35_zlib_DATA_SIZE = ABSOLUTE(block35_zlib_DATA_END - block35_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block35_zlib);
    block35_zlib_ROM_END = __romPos;
    block35_zlib_VRAM_END = .;

    block36_zlib_ROM_START = __romPos;
    block36_zlib_VRAM = ADDR(.block36_zlib);
    .block36_zlib : AT(block36_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block36_zlib_DATA_START = .;
        build/assets/block36_zlib.o(.data);
        block36_zlib_DATA_END = .;
        block36_zlib_DATA_SIZE = ABSOLUTE(block36_zlib_DATA_END - block36_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block36_zlib);
    block36_zlib_ROM_END = __romPos;
    block36_zlib_VRAM_END = .;

    block37_zlib_ROM_START = __romPos;
    block37_zlib_VRAM = ADDR(.block37_zlib);
    .block37_zlib : AT(block37_zlib_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        block37_zlib_DATA_START = .;
        build/assets/block37_zlib.o(.data);
        block37_zlib_DATA_END = .;
        block37_zlib_DATA_SIZE = ABSOLUTE(block37_zlib_DATA_END - block37_zlib_DATA_START);
    }
    __romPos += SIZEOF(.block37_zlib);
    block37_zlib_ROM_END = __romPos;
    block37_zlib_VRAM_END = .;

    blocks38_65_ROM_START = __romPos;
    blocks38_65_VRAM = ADDR(.blocks38_65);
    .blocks38_65 : AT(blocks38_65_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        blocks38_65_DATA_START = .;
        build/assets/blocks38_65.o(.data);
        blocks38_65_DATA_END = .;
        blocks38_65_DATA_SIZE = ABSOLUTE(blocks38_65_DATA_END - blocks38_65_DATA_START);
    }
    __romPos += SIZEOF(.blocks38_65);
    blocks38_65_ROM_END = __romPos;
    blocks38_65_VRAM_END = .;

    build_date_ROM_START = __romPos;
    build_date_VRAM = ADDR(.build_date);
    .build_date : AT(build_date_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        build_date_DATA_START = .;
        build/assets/build_date.o(.data);
        build_date_DATA_END = .;
        build_date_DATA_SIZE = ABSOLUTE(build_date_DATA_END - build_date_DATA_START);
    }
    __romPos += SIZEOF(.build_date);
    build_date_ROM_END = __romPos;
    build_date_VRAM_END = .;

    table1_ROM_START = __romPos;
    table1_VRAM = ADDR(.table1);
    .table1 : AT(table1_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        table1_DATA_START = .;
        build/assets/table1.o(.data);
        table1_DATA_END = .;
        table1_DATA_SIZE = ABSOLUTE(table1_DATA_END - table1_DATA_START);
    }
    __romPos += SIZEOF(.table1);
    table1_ROM_END = __romPos;
    table1_VRAM_END = .;

    assets_0x000D8324_ROM_START = __romPos;
    assets_0x000D8324_VRAM = ADDR(.assets_0x000D8324);
    .assets_0x000D8324 : AT(assets_0x000D8324_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        assets_0x000D8324_DATA_START = .;
        build/assets/assets_0x000D8324.o(.data);
        assets_0x000D8324_DATA_END = .;
        assets_0x000D8324_DATA_SIZE = ABSOLUTE(assets_0x000D8324_DATA_END - assets_0x000D8324_DATA_START);
    }
    __romPos += SIZEOF(.assets_0x000D8324);
    assets_0x000D8324_ROM_END = __romPos;
    assets_0x000D8324_VRAM_END = .;

    video_ROM_START = __romPos;
    video_VRAM = ADDR(.video);
    .video : AT(video_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        video_DATA_START = .;
        build/assets/video.o(.data);
        video_DATA_END = .;
        video_DATA_SIZE = ABSOLUTE(video_DATA_END - video_DATA_START);
    }
    __romPos += SIZEOF(.video);
    video_ROM_END = __romPos;
    video_VRAM_END = .;

    assets_0x02B7D8EA_ROM_START = __romPos;
    assets_0x02B7D8EA_VRAM = ADDR(.assets_0x02B7D8EA);
    .assets_0x02B7D8EA : AT(assets_0x02B7D8EA_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        assets_0x02B7D8EA_DATA_START = .;
        build/assets/assets_0x02B7D8EA.o(.data);
        assets_0x02B7D8EA_DATA_END = .;
        assets_0x02B7D8EA_DATA_SIZE = ABSOLUTE(assets_0x02B7D8EA_DATA_END - assets_0x02B7D8EA_DATA_START);
    }
    __romPos += SIZEOF(.assets_0x02B7D8EA);
    assets_0x02B7D8EA_ROM_END = __romPos;
    assets_0x02B7D8EA_VRAM_END = .;

    jpeg_images_ROM_START = __romPos;
    jpeg_images_VRAM = ADDR(.jpeg_images);
    .jpeg_images : AT(jpeg_images_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        jpeg_images_DATA_START = .;
        build/assets/jpeg_images.o(.data);
        jpeg_images_DATA_END = .;
        jpeg_images_DATA_SIZE = ABSOLUTE(jpeg_images_DATA_END - jpeg_images_DATA_START);
    }
    __romPos += SIZEOF(.jpeg_images);
    jpeg_images_ROM_END = __romPos;
    jpeg_images_VRAM_END = .;

    assets_0x03AF17FE_ROM_START = __romPos;
    assets_0x03AF17FE_VRAM = ADDR(.assets_0x03AF17FE);
    .assets_0x03AF17FE : AT(assets_0x03AF17FE_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        assets_0x03AF17FE_DATA_START = .;
        build/assets/assets_0x03AF17FE.o(.data);
        assets_0x03AF17FE_DATA_END = .;
        assets_0x03AF17FE_DATA_SIZE = ABSOLUTE(assets_0x03AF17FE_DATA_END - assets_0x03AF17FE_DATA_START);
    }
    __romPos += SIZEOF(.assets_0x03AF17FE);
    assets_0x03AF17FE_ROM_END = __romPos;
    assets_0x03AF17FE_VRAM_END = .;

    empty_data_ROM_START = __romPos;
    empty_data_VRAM = ADDR(.empty_data);
    .empty_data : AT(empty_data_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        empty_data_DATA_START = .;
        build/assets/empty_data.o(.data);
        empty_data_DATA_END = .;
        empty_data_DATA_SIZE = ABSOLUTE(empty_data_DATA_END - empty_data_DATA_START);
    }
    __romPos += SIZEOF(.empty_data);
    empty_data_ROM_END = __romPos;
    empty_data_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
