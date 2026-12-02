#include <stdint.h>

// Empty ROM pack ("ROMP", count=0) matching firmware/scripts/embed_data.py.
__asm__(
    ".section .rodata\n"
    ".balign 4\n"
    ".globl _binary_data_roms_bin_start\n"
    ".globl _binary_data_roms_bin_end\n"
    "_binary_data_roms_bin_start:\n"
    "  .ascii \"ROMP\"\n"
    "  .long 0\n"
    "_binary_data_roms_bin_end:\n"
    ".globl _binary_data_logo_png_start\n"
    ".globl _binary_data_logo_png_end\n"
    "_binary_data_logo_png_start:\n"
    "  .byte 0\n"
    "_binary_data_logo_png_end:\n"
    ".previous\n"
);
