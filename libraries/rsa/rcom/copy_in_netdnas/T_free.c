// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > T_free.c */
/* NETDNAS.BIN, the DNAS program: three passing-on routines under RSA's crypto library, to the program's own "free",
   text length and text copy functions. DNAS is Sony's disc and network check, run before the game goes online; the
   player sees only the check's progress. The T_ names are RSA's, from the RCOM 1.1.0 source in open-bn (the
   published source of Sony's BB Navigator). Syphon Filter's decomp has the same bytes under the names of its own
   sound functions (the // src: tags below); those names do not fit this code, so the tags only record where the
   matching C came from.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

extern void func_006C9CE8(void *p);                              /* free */
extern u32 func_00728520(const char *s);                         /* strlen */
extern char *func_007284F0(char *dst, const char *src);          /* strcpy */

/* Frees a block of the crypto library's memory through the program's "free" function; nothing when no block is
   given.
   Runs during the DNAS check, whenever the library frees memory.
   Name: RSA's, from the RCOM source in open-bn.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_destroy
void T_free(void *p) {
    if (p != 0) {
        func_006C9CE8(p);
    }
}

/* Gives the length of a text, in letters (bytes) before its closing zero, through the program's own function. Runs
   during the DNAS check, when the library sizes a name.
   Name: RSA's, from the RCOM source in open-bn.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_channel
u32 T_strlen(const char *s) {
    return func_00728520(s);
}

/* Copies a text, with its closing zero, through the program's own function. Out: where it was copied to. Runs during
   the DNAS check, when the library copies a name.
   Name: RSA's, from the RCOM source in open-bn.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_players
char *T_strcpy(char *dst, const char *src) {
    return func_007284F0(dst, src);
}
