// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_006C8E58_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: three passing-on routines under RSA's crypto library, to the program's own
   "free", text length and text copy functions. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses the library to scramble, unscramble and check its data; the player sees only the check's progress.
   Syphon Filter's decomp has the same bytes under the names of its own sound functions (the // src: tags below);
   those names do not fit this code, so the tags only record where the matching C came from.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern void func_006B1498(void *p);                              /* free */
extern u32 func_006C8EF8(const char *s);                         /* strlen */
extern char *func_006C8EC8(char *dst, const char *src);          /* strcpy */

/* Frees a block of memory through the program's "free" function (func_006B1498); nothing when no block is given.
   Runs during the DNAS check, whenever the library frees memory. Probably RSA's T_free: netdnas's copy has that
   name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_destroy
void func_006C8E58(void *p) {
    if (p != 0) {
        func_006B1498(p);
    }
}

/* Gives the length of a text, in letters (bytes) before its closing zero, through the program's own function. No
   caller was found in the C or the asm. Probably RSA's T_strlen: netdnas's copy has that name, and the same C builds
   these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_channel
u32 func_006C8E80(const char *s) {
    return func_006C8EF8(s);
}

/* Copies a text, with its closing zero, through the program's own function. Out: where it was copied to. No caller
   was found in the C or the asm. Probably RSA's T_strcpy: netdnas's copy has that name, and the same C builds these
   bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_players
char *func_006C8E98(char *dst, const char *src) {
    return func_006C8EC8(dst, src);
}
