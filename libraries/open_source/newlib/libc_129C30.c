// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_129C30.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_129C30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

/* Finds the last place a character appears in a text (the C library's strrchr). In: `s`, the text; `i`, the character.
   Out: that place, or 0 when it does not appear. Looking for the end mark gives the end of the text.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_129C30.c strrchr
char* strrchr(const char* s, int i) {
    const char* last = 0;
    char c = i;
    while (*s) {
        if (*s == c)
            last = s;
        s++;
    }
    if (*s == c)
        return (char*)s;
    return (char*)last;
}


/* merge_units: end func_00129C30 */

/* merge_units: begin func_00129C80 */

/* Finds the first place one text appears inside another (the C library's strstr). In: `searchee`, the text to look in;
   `lookfor`, the text to find. Out: that place, or 0 when it does not appear.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_129C30.c strstr
char* strstr(const char* searchee, const char* lookfor) {
    /* An empty text holds only an empty text. */
    if (*searchee == 0) {
        if (*lookfor) return (char*)0;
        return (char*)searchee;
    }
    /* Try each starting place in turn, comparing character by character. */
    while (*searchee) {
        unsigned int i;
        i = 0;
        while (1) {
            if (lookfor[i] == 0) return (char*)searchee;
            if (lookfor[i] != searchee[i]) break;
            i++;
        }
        searchee++;
    }
    return (char*)0;
}

