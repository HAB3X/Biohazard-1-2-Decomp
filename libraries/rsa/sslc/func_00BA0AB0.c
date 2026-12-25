// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0AB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0AB0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - any-kind holder: a record that holds one packed value of any kind, with its kind number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void ASN1_TYPE_component_free(ASN1_TYPE *a);

/* Frees an any-kind holder and the value it holds.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0AB0.c func_00BA0AB0
void ASN1_TYPE_free(ASN1_TYPE *a) {
    if (a == 0) {
        return;
    }
    ASN1_TYPE_component_free(a);
    R_free((char *)((char *)((char *)a)));
}
