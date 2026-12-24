// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE4490_f2.c */
/* insdnas: feeds data to the feedback mode chosen at Init, which drives the block cipher it is given. File 2's
   insdnas copy of netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* Runs data through the chosen chaining rule, turning its error code into the library's numbering. This is the copy
   inside the game's DNAS program (the disc and network check), which carries its own copy of the library.
   likely: AHChooseFeedbackUpdate (high; the same C as netdnas's AHChooseFeedbackUpdate builds these bytes; that
   copy has the name)
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BE4490.c func_00BE4490
s32 func_006B3D20(AHChooseFeedback *self, void *blockMethods, void *blockState, void *out, u32 *outLen, const void *in,
                  u32 inLen, void *surrender) {
    s32 status = ((const A_FeedbackAlga *)self->choice.methods)
                     ->Update(self->choice.context.data, blockMethods, blockState, out, outLen, in, inLen, surrender);

    if (status) {
        return func_006B5A50(status);
    }
    return status;
}
