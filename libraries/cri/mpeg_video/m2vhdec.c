// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec.c */
/* CRI M2V movie decoder: values worked out from the stream's headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

/* Works out how many screen-shift values a picture's display extension carries: 1, 2 or 3, by whether the movie is
   interlaced and whether a field is shown twice.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcNumberOfFrameCentreOffsets
void calcNumberOfFrameCentreOffsets(Mpeg2Ext *h) {
    if (h->progressive_sequence == 1 || h->picture_structure == 1 || h->picture_structure == 2) {
        h->number_of_frame_centre_offsets = 1;
    } else if (h->repeat_first_field == 1) {
        h->number_of_frame_centre_offsets = 3;
    } else {
        h->number_of_frame_centre_offsets = 2;
    }
}

/* Would work out the picture's shape values; empty in this build.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcDarSar
void calcDarSar(Mpeg2Ext *h) {
}
