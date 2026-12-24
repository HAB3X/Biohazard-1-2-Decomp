// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > sscanf_0_eofread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sscanf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"

int eofread(void *cookie, char *buf, int len);

/* A "read" step that always answers "end of data". Reading values out of a text in memory uses it, since there is
   nothing more to fetch once the text has been used up. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/sscanf.c eofread
int eofread(void *cookie, char *buf, int len)  {
    return 0;
}
