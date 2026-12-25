// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BC6730.c */
/* netdnas: drops one reference to an RSA key object and frees it with its owned parts when none is left. The source
   path is ./pubkey/rsa/rsa_pk.c. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6730.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - lock: a mark that stops two jobs changing the same record at once.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006EDD20 func_006DD458
#define func_006F0730 func_006DFE68
#define func_006F0A40 func_006E0178
#define D_00777618 f2_D_0074D918
#endif

#include "ssl/netdnas_sslc.h"

extern void func_006EDD20(void *context); /* likely PK_CTX_free */
extern void func_006EFD58(void *items);   /* likely R_EITEMS_free */
extern char D_00777618[]; /* "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c" */

/* Lets go of an RSA key record. The record counts its users: this takes one away, holding the RSA records' lock so no
   other job changes the count at the same time. When no user is left it frees the record's three parts (two working
   areas and an extra-data area, not yet named) and the record.
   Likely library name: RSA_free (the library's published source, kept in open-bn, has the same function; the
   certificate-record release, func_006FD3A0, frees its spare RSA keys with it).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6730.c func_00BC6730
void func_006F66E8(SslcRsa *rsa) {
    if (rsa != NULL) {
        if (func_006F0730(&rsa->references, -1, 9, D_00777618, 0xDB) <= 0) {
            if (rsa->unk0C != 0) {
                func_006EDD20(rsa->unk0C);
            }
            if (rsa->unk04 != 0) {
                func_006EFD58(rsa->unk04);
            }
            if (rsa->unk18 != NULL) {
                func_006F0A40(rsa->unk18);
            }
            func_006F0A40(rsa);
        }
    }
}
