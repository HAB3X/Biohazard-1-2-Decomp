// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA7C0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BUF_strdup: a heap copy of a string; null gives null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA7C0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
u32 strlen_call(s8 *) __asm__("strlen");

void *memcpy_call(void *, void *, u32) __asm__("memcpy");

extern void *memcpy_call(void *, void *, u32);

extern u32 strlen_call(s8 *);

extern void ERR_put_error(s32, s32, s32, s32, s32);

void *R_malloc(u32);

/* Makes a copy of a text in fresh memory. Out: the copy; 0 for no text, or with an error noted when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA7C0.c func_00BAA7C0
s32 BUF_strdup(s32 string) {
    u32 size;
    void *copy;

    if (string == 0) {
        return 0;
    }
    size = strlen_call((s8 *)string) + 1;
    copy = R_malloc(size);
    if (copy == NULL) {
        ERR_put_error(7, 0x66, 0x21, 0, 0);
        return 0;
    }
    memcpy_call(copy, (void *)string, size);
    return (s32)copy;
}
