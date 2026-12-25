// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECF90_f2.c */
/* insdnas: gives an empty key object its info through the info type. File 2's insdnas copy of netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* likely: B_KeySetInfo (high; the same C as netdnas's B_KeySetInfo builds these bytes; that copy has the name) */
/* Stores a key in a key record that has none yet. Out: 0, or an error when it already has one.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BECF90.c func_00BECF90
s32 func_006BCA50(BsafeKeyObj *key, const B_KeyInfoType *infoType, void *info) {
    if (!key) {
        return BE_KEY_OBJ;
    }
    if (key->cache.itemCount) {
        return BE_KEY_ALREADY_SET;
    }
    return infoType->AddInfo(key, info);
}
