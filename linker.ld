ENTRY(_start)

SECTIONS
{
    /* Endereço inicial onde o código vai carregar */
    . = 0x00100000;

    .text : {
        *(.multiboot)
        KEEP(*(.text.boot))
        *(.text)
    }

    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .bss : {
        __bss_start = .;
        *(COMMON)
        *(.bss)
        __bss_end = .;
    }

    __kernel_end = .;
}
