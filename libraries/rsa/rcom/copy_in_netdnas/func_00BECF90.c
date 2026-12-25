// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BECF90.c */
/* netdnas: puts a key in a key record. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Puts a key into a key record (the record that holds one secret or public key for the scrambling routines), in the
   form the descriptor given names (8 key bytes, or an RSA key's numbers, say). A key record takes a key only once. Out:
   0; or an error number for no record, or a record that already holds a key; or the descriptor's own error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BECF90.c func_00BECF90
s32 B_KeySetInfo(BsafeKeyObj *key, const B_KeyInfoType *infoType, void *info) {
    if (!key) {
        return BE_KEY_OBJ;
    }
    if (key->cache.itemCount) {
        return BE_KEY_ALREADY_SET;
    }
    return infoType->AddInfo(key, info);
}
