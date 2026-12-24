// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BECFC8.c */
/* netdnas: returns a key's info of a type, making it and caching it when it is not there yet.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Gives a key record's key in one form: from what is stored, or converted on request and then kept. Out: 0, or an
   error when no key is set.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BECFC8.c func_00BECFC8
s32 B_KeyGetInfo(BsafeKeyObj *key, void **info, const B_KeyInfoType *infoType) {
    s32 status;

    if (!key) {
        return BE_KEY_OBJ;
    }
    if (!key->cache.itemCount) {
        return BE_KEY_NOT_SET;
    }
    status = B_InfoCacheFindInfo(&key->cache, info, infoType);
    if (!status) {
        return 0;
    }
    status = infoType->MakeInfo(info, key);
    if (status) {
        return status;
    }
    return B_InfoCacheAddInfo(&key->cache, infoType, *info);
}
