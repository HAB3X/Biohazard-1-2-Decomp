// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE41A8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: one step of RSA's crypto library, finishing the public-key (RSA) scrambler
   picked when it started. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the
   library to scramble, unscramble and check its data; the player sees only the check's progress. File 2's copy of
   netdnas's code; the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag).
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* Finishes scrambling with the RSA version picked when the scrambler started (the version chosen from the allowed
   list, as in AlgaChoiceChoose), and turns its inner error number into the library's numbering (ConvertAlgaeError,
   func_006B5A50). Out: 0, or an error. Runs during the DNAS check, at the end of an RSA message. Probably RSA's
   AHChooseEncryptEncryptFinal: netdnas's copy has that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE41A8.c func_00BE41A8
s32 func_006B3A38(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Final(self->choice.context.data, out, outLen, maxOutLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}
