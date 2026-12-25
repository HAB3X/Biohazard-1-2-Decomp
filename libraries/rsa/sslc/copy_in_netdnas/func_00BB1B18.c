// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB1B18.c */
/* netdnas: sets one component of a Diffie-Hellman object in its item list.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EFE08(void *eitems, u32 group, s32 key, u32 type, void *value, u32 length,
                         u32 flags); /* R_EITEMS_add */

/* Adds one named value to a Diffie-Hellman key record's list: group 0x12 (18, the Diffie-Hellman values), the given
   number, kind 2 (a whole number), with flags 0x12 (replace an older one, keep an own copy). Out: 0, or an error.
   SSL-C's DH_set: the disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives DH_set
   this address. That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1B18.c func_00BB1B18
s32 func_006E1FE0(SslcDh *dh, s32 key, void *value, u32 auxiliary) {
    return func_006EFE08(dh->unk04, 0x12, key, 2, value, auxiliary, 0x12);
}
