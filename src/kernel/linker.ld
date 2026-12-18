ENTRY(_start)
/*OUTPUT_FORMAT(binary)*/

SECTIONS
{
    . = 0x7E00;

    .text   : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss    : ALIGN(4)
    {
      bss_start = .;
      *(.bss)
      *(.bss*)
      *(COMMON)
      . = ALIGN(4);
      bss_end = .;
    }

    /DISCARD/ : { *(.eh_frame*) *(.note*) *(.comment) }
}
