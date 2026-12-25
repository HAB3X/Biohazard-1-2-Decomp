// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BECF90.c */
/* netdnas: gives an empty key object its info through the info type.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Stores a key in a key record that has none yet. Out: 0, or an error when it already has one.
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
