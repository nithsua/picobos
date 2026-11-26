ENTRY(Reset_Handler)

MEMORY {
    FLASH (rx) : ORIGIN = 0x10000000, LENGTH = 4096K
    RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 520K
}

KERNAL_STACK_SIZE = 8K;

SECTIONS {
    .vectors : {
        . = ALIGN(4);
        _svectors = .;
        KEEP( * ( .vectors ) )
        . = ALIGN(4);
    } > FLASH

    .picobin_block : {
        . = ALIGN(4);
        KEEP(*(.picobin_block))
        . = ALIGN(4);
        ASSERT(. <= 0x10001000, "IMAGE_DEF should reside within the first 4KB of the QSI flash");
    } > FLASH

    .text : {
        . = ALIGN(4);
        *( .text *)
        *( .rodata *)
        KEEP( * ( .init ) )
        KEEP( * ( .fini ) )
        . = ALIGN(4);
    } > FLASH

    .ARM.extab : {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    .ARM.exidx : {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exix_end = .;
    } > FLASH

    .preinit_array : {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
    } > FLASH

    .init_array : {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
        KEEP(*(.init_array .ctors))
        PROVIDE_HIDDEN(__init_array_end = .);
    } > FLASH

    _sidata = LOADADDR(.data);
    .data : {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) : {
        . = ALIGN(4);
        _sbss = .;
        __bss_Start__ = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = .;
    } > RAM

    _sheap = ALIGN(4);
    _estack = ORIGIN(RAM) + LENGTH(RAM);
    _sstack = _estack - KERNAL_STACK_SIZE;
    _eheap = _sstack;
}
