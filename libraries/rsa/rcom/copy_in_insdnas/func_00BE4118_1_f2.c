// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE4118_1_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: one step of RSA's crypto library, the unscrambling twin of
   func_00BE4118_f2.c's (the same code): feeding data to the public-key (RSA) version picked when it started. The
   DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to scramble, unscramble
   and check its data; the player sees only the check's progress. The matching C came from Pro Evolution Soccer 6's
   decomp (the // src: tag). Words such as public key and error code are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* Unscrambles more data with the RSA version picked when it started, and turns its inner error number into the
   library's numbering (ConvertAlgaeError, func_006B5A50). Out: 0, or an error. Runs during the DNAS check, when it
   unscrambles or checks a signature with an RSA key. Probably RSA's AHChooseEncryptDecryptUpdate: netdnas's copy has
   that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 func_006B39F0(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, const void *in, u32 inLen,
                  void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, out, outLen, maxOutLen, in, inLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}
