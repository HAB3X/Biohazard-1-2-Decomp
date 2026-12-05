// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"
#include "dw4/support/softfloat.h"

void sfxzmv_InitHn(SfxZHn *zhn);

/* matching construct: variant search — statement order; the unit compiler (Sony EE GCC 2.96 -O2 -G0) schedules the last independent store of the body into the return delay slot and keeps the rest in source order, so the stores are written in retail's emitted order */
// src: DW4 src/cri/sfxz.c sfxzmv_InitHn
void sfxzmv_InitHn(SfxZHn *zhn)  {
    zhn->cbfn = 0; /* Outbreak's clears only the callback */
    zhn->cbarg = 0;
}
