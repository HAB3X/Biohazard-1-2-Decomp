// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_006C8E58_f2.c */
/* insdnas: three wrappers of the C library in the crypto engine's platform layer (free only for a block, strlen,
   strcpy). Syphon Filter's decomp matched the same bytes under names from its own library; those names do not fit
   this code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern void func_006B1498(void *p);                              /* free */
extern u32 func_006C8EF8(const char *s);                         /* strlen */
extern char *func_006C8EC8(char *dst, const char *src);          /* strcpy */

/* Frees a block of memory through the library's "free" function; nothing when no block is given.
   likely: T_free (high; the same C as netdnas's T_free builds these bytes; that copy has the name)
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_destroy
void func_006C8E58(void *p) {
    if (p != 0) {
        func_006B1498(p);
    }
}

/* likely: T_strlen (high; the same C as netdnas's T_strlen builds these bytes; that copy has the name) */
/* Gives the length of a text, through the library's own function.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_channel
u32 func_006C8E80(const char *s) {
    return func_006C8EF8(s);
}

/* likely: T_strcpy (high; the same C as netdnas's T_strcpy builds these bytes; that copy has the name) */
/* Copies a text, through the library's own function.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_players
char *func_006C8E98(char *dst, const char *src) {
    return func_006C8EC8(dst, src);
}
