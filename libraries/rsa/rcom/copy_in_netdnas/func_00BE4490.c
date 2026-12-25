// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE4490.c */
/* netdnas: feeds data to the feedback mode chosen at Init, which drives the block cipher it is given.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Runs data through the chaining rule, which calls the block scrambler for each block. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE4490.c func_00BE4490
s32 AHChooseFeedbackUpdate(AHChooseFeedback *self, void *blockMethods, void *blockState, void *out, u32 *outLen,
                           const void *in, u32 inLen, void *surrender) {
    s32 status = ((const A_FeedbackAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, blockMethods, blockState, out, outLen, in, inLen, surrender);

    if (status) {
        return ConvertAlgaeError(status);
    }
    return status;
}
