// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE4490.c */
/* netdnas: runs data through a chaining rule. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Runs the next stretch of data through the chaining rule chosen when the job started (the way each block is mixed with
   the one before, so equal blocks do not come out equal), which calls the block scrambler (DES, say) for each block.
   Its error number is turned into the library's own numbering. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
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
