// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F6E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_STRING_cmp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F6E0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - string record: a record holding a run of bytes, its length and its kind.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

/* Compares two string records: by length, then bytes, then kind. Out: 0 when equal.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F6E0.c func_00B9F6E0
int ASN1_STRING_cmp(ASN1_STRING *a, ASN1_STRING *b) {
    int i;
    i = a->length - b->length;
    if (i == 0) {
        i = memcmp_call(a->data, b->data, a->length);
        if (i == 0) {
            return a->type - b->type;
        } else {
            return i;
        }
    } else {
        return i;
    }
}
