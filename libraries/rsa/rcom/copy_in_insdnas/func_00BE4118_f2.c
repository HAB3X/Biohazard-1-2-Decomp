// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE4118_f2.c */
/* insdnas: feeds data to the public-key cipher chosen at Init and translates its status. File 2's insdnas copy of
   netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* Scrambles or unscrambles more data with the chosen implementation, turning its error code into the library's
   numbering. This is the copy inside the game's DNAS program (the disc and network check), which carries its own
   copy of the library.
   likely: AHChooseEncryptEncryptUpdate (high; the same C as netdnas's AHChooseEncryptEncryptUpdate builds these
   bytes; that copy has the name)
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 func_006B39A8(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, const void *in, u32 inLen,
                  void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, out, outLen, maxOutLen, in, inLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}
