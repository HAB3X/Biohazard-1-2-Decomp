// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB1DB8.c */
/* netdnas: duplicates a Diffie-Hellman object's parameters, leaving out items 3 and 4.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern SslcDh *func_006E1D98(void *method);                           /* DH_new_meth */
extern void *func_006EFBE8(void *to, void *from, u32 group);          /* R_EITEMS_dup */
extern s32 func_006EFFB0(void *eitems, u32 group, s32 key, s32 type); /* R_EITEMS_delete */

/* Makes a copy of a Diffie-Hellman key record's settings: it copies all its named values, then deletes values 3 (the
   public value) and 4 (the secret), so only the shared numbers remain. Out: the copy, or 0 on failure. SSL-C's
   DH_params_dup: the disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives
   DH_params_dup this address. That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1DB8.c func_00BB1DB8
SslcDh *func_006E2280(SslcDh *source) {
    SslcDh *copy = func_006E1D98(source->unk08);

    if (copy) {
        if (func_006EFBE8(copy->unk04, source->unk04, 0x12)) {
            func_006EFFB0(copy->unk04, 0x12, 3, 0);
            func_006EFFB0(copy->unk04, 0x12, 4, 0);
            return copy;
        }
        func_006E1EF0(copy);
    }
    return 0;
}
