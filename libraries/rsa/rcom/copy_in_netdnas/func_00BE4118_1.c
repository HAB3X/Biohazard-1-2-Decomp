// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE4118_1.c */
/* netdnas: unscrambles more data with RSA. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unscrambles the next stretch of data with RSA, through the way of doing the sums chosen when the job started. Its
   code is the same as AHChooseEncryptEncryptUpdate's: the chosen way already knows its direction. The public-key
   scrambler (RSA) has more than one way of doing the sums, and the record chose one when the job started; its error
   number is turned into the library's own numbering. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE4118.c func_00BE4118
s32 AHChooseEncryptDecryptUpdate(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, const void *in,
                                 u32 inLen, void *randomAlg, void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, out, outLen, maxOutLen, in, inLen, surrender);

    if (status) {
        return ConvertAlgaeError(status);
    }
    return status;
}
