// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE41A8.c */
/* netdnas: finishes the public-key cipher chosen at Init and translates its status.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Finishes scrambling with the chosen implementation. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE41A8.c func_00BE41A8
s32 AHChooseEncryptEncryptFinal(AHChooseEncrypt *self, void *out, u32 *outLen, u32 maxOutLen, void *randomAlg,
                                void *surrender) {
    s32 status = ((const A_PublicKeyAlga *)self->choice.methods)
                     ->Final(self->choice.context.data, out, outLen, maxOutLen, surrender);

    if (status) {
        return ConvertAlgaeError(status);
    }
    return status;
}
