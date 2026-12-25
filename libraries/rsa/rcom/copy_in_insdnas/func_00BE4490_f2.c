// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BE4490_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: one step of RSA's crypto library, feeding data to the chaining rule (CBC or
   the "no chaining" rule) picked when the scrambler started, which in turn runs the block scrambler it is given. The
   DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to scramble, unscramble
   and check its data; the player sees only the check's progress. File 2's copy of netdnas's code; the matching C
   came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as chaining rule and block scrambler are
   explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006B5A50(s32 status); /* ConvertAlgaeError, held by netdnas's copy */

/* Runs data through the chaining rule picked when the scrambler started, with the block scrambler's function table
   and working memory, and turns its inner error number into the library's numbering (ConvertAlgaeError,
   func_006B5A50). Out: 0, or an error. Runs during the DNAS check, whenever a block scrambler with a chaining rule
   is fed data. Probably RSA's AHChooseFeedbackUpdate: netdnas's copy has that name, and the same C builds these
   bytes.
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
