// What the menu needs inside the program (menu_look.cpp): its icon and Inter's three weights (externals/inter, OFL).
// Paths from the repository's folder, which native/CMakeLists.txt gives the assembler.
#if defined(_WIN32)
    .section .rdata,"dr"
#elif defined(__APPLE__)
    .section __TEXT,__const
#else
    .section .note.GNU-stack,"",%progbits
    .section .rodata
#endif
#ifdef __APPLE__
    .macro file name, path
    .globl _\name
    .globl _\name\()_end
    .balign 16
_\name:
    .incbin "\path"
_\name\()_end:
    .byte 0
    .endm
#else
    .macro file name, path
    .globl \name
    .globl \name\()_end
    .balign 16
\name:
    .incbin "\path"
\name\()_end:
    .byte 0
    .endm
#endif
    file nl_menu_icon, "tools/package/3dnewland.png"
    file nl_menu_regular, "externals/inter/Inter-Regular.ttf"
    file nl_menu_semibold, "externals/inter/Inter-SemiBold.ttf"
    file nl_menu_bold, "externals/inter/Inter-Bold.ttf"
