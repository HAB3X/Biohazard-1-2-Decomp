// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sscanf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/newlib/newlib_stdio.h"
#include "dw4/string.h"

int eofread(void *cookie, char *buf, int len);


// src: DW4 src/newlib/sscanf.c eofread
int eofread(void *cookie, char *buf, int len) {
    return 0;
}

int sscanf(const char *str, const char *fmt, ...);
