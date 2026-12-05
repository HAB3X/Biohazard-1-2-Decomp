// cc: ee-gcc2.96 -O2 -G0
/* insdnas: the decrypting twin of AHChooseEncryptEncryptUpdate, with the same code. File 2's insdnas copy of
   netdnas's code. */

#include "netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* likely: AHChooseEncryptDecryptUpdate (high; the same C as netdnas's AHChooseEncryptDecryptUpdate builds these
   bytes; name held: apply_names refuses a name the game's C already defines) */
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
