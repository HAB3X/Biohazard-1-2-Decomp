// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECF90_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_KeySetInfo (bsafe_keyinfo.c has the
   library's). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to
   scramble, unscramble and check its data; the player sees only the check's progress. File 2's copy of netdnas's
   code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as key record and
   descriptor are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Stores a key in a key record that has none yet, through the key descriptor's own store function. Out: 0,
   BE_KEY_OBJ when there is no record, BE_KEY_ALREADY_SET when it already holds a key, or the store function's error.
   No caller was found in the C or the asm (the library reaches it through B_SetKeyInfo). Probably RSA's
   B_KeySetInfo: netdnas's copy has that name, and the same C builds these bytes.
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
