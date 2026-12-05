// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"

// src: DW4 src/cri/m2vhdec.c calcNumberOfFrameCentreOffsets
void calcNumberOfFrameCentreOffsets(Mpeg2Ext *h)  {
    if (h->progressive_sequence == 1 || h->picture_structure == 1 || h->picture_structure == 2) {
        h->number_of_frame_centre_offsets = 1;
    } else if (h->repeat_first_field == 1) {
        h->number_of_frame_centre_offsets = 3;
    } else {
        h->number_of_frame_centre_offsets = 2;
    }
}

// src: DW4 src/cri/m2vhdec.c calcDarSar
void calcDarSar(Mpeg2Ext *h)  {
}
