// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/getenv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/newlib/newlib_reent.h"
#include "dw4/newlib/newlib_env.h"


// src: DW4 src/newlib/getenv.c _findenv
char *_findenv(const char *name, int *offset) {
    return _findenv_r(_REENT, name, offset);
}


// src: DW4 src/newlib/getenv.c getenv
char *getenv(const char *name) {
    int offset;

    return _findenv_r(_REENT, name, &offset);
}
