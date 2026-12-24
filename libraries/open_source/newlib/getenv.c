// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > getenv.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/getenv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_reent.h"
#include "libc/newlib_env.h"


/* Looks up a named setting in the program's list of settings (its "environment"). In: `name`; `offset`, where to put
   the setting's place in the list. Out: the setting's value, or 0.
   Games: Both games; File 2 also has its own copy in locale_f2.c.
   Versions: Japanese. */
// src: DW4 src/newlib/getenv.c _findenv
char *_findenv(const char *name, int *offset) {
    return _findenv_r(_REENT, name, offset);
}


/* Gives the value of a named setting from the program's list of settings, or 0 when there is none (the C library's
   getenv).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/getenv.c getenv
char *getenv(const char *name) {
    int offset;

    return _findenv_r(_REENT, name, &offset);
}
