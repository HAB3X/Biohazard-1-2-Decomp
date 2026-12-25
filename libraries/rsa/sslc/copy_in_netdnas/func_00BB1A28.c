// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB1A28.c */
/* netdnas: drops one reference to a Diffie-Hellman object and frees it with its two owned parts when none is left. The
   source path it passes to the lock routine is ./pubkey/dh/dh_meth.c. RCOM 1.1.0, the crypto library under the
   overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB1A28.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define func_006EDD20 func_006DD458
#define func_006F0730 func_006DFE68
#define D_00775FC0 f2_D_0074C2C0
#endif

#include "ssl/netdnas_sslc.h"

extern void func_006EDD20(void *context); /* likely PK_CTX_free */
extern void func_006EFD58(void *items);   /* likely R_EITEMS_free */
extern char D_00775FC0[]; /* "./pubkey/dh/../../pubkey/dh/dh_meth.c" */

/* Lets go of a Diffie-Hellman key record: counts one user out (with the library's lock held) and, when nobody is left,
   frees the record's PK record (unk0C), its list of named values (unk04) and the record itself. SSL-C's DH_free: the
   disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives DH_free this address. That
   list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1A28.c func_00BB1A28
void func_006E1EF0(SslcDh *dh) {
    if (dh != NULL) {
        if (func_006F0730(&dh->references, -1, 0x17, D_00775FC0, 0x70) <= 0) {
            if (dh->unk0C != 0) {
                func_006EDD20(dh->unk0C);
            }
            if (dh->unk04 != 0) {
                func_006EFD58(dh->unk04);
            }
            func_006F0A40(dh);
        }
    }
}
