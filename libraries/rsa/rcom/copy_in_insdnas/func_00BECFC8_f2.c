// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BECFC8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's B_KeyGetInfo (bsafe_keyinfo.c has the
   library's). The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to
   scramble, unscramble and check its data; the player sees only the check's progress. File 2's copy of netdnas's
   code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as key record and
   descriptor are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006BC940(BsafeInfoCache *cache, const void *key,
                         void *value); /* B_InfoCacheAddInfo, held by netdnas's copy */

/* Gives a key record's key in one form. A form already stored is given straight back; otherwise the key descriptor's
   own function (MakeInfo) works it out from the stored key, and the answer is stored for next time. Out: 0,
   BE_KEY_OBJ, BE_KEY_NOT_SET when the record has no key, or an error. Runs during the DNAS check, when a scrambler
   starts with a key (AlgaChoiceChoose asks for the key in the form the picked version wants). Probably RSA's
   B_KeyGetInfo: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BECFC8.c func_00BECFC8
s32 func_006BCA88(BsafeKeyObj *key, void **info, const B_KeyInfoType *infoType) {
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
    return func_006BC940(&key->cache, infoType, *info);
}
