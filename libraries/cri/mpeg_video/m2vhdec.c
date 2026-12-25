// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec.c */
/* CRI M2V movie decoder: values worked out from the stream's headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

/* Works out how many screen-shift values (how far to move the shown picture, used for pan-and-scan) a picture's display
   extension carries: 1, 2 or 3. A movie is either progressive (each picture stored whole) or interlaced (each picture
   stored as two halves, the odd and the even lines, called fields); a field can also be marked to be shown twice. The
   count follows from those. parseEsc calls it when it reads a picture's extension.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Would work out the detail tables (the quantiser matrices: how finely each part of a block of the picture was stored);
   empty in this build. parseShc and parseEsc call it after a header that can carry those tables.
   Name: from Monster Hunter's symbol table (CRI's own name), at the same place after calcPictureCodingExt. Digimon
   World 4's decomp calls this empty function calcDarSar; the function that does work out the shapes is calcDarSar in
   m2vhdec_scan.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcDarSar (DW4's name for this empty function; Monster Hunter's table names it calcQuantMatrix)
void calcQuantMatrix(Mpeg2Ext *h) {
}
