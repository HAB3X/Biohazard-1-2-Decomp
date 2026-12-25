// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00170320.gcc.c */
/* CRI's MPEG video decoder (MPV): the picture size, and an empty step of the start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00170320.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives a movie's picture width and height, from the movie's main header. In: `mpv`, the picture decoder; `width`,
   `height`, where to put them.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_001704B8 (the same bytes as this function, under the donor's name)
void MPV_GetDctCnt(MpvHn *mpv, int *width, int *height) {
    MpvSeqInf *seq = &mpv->seq;

    *width = seq->width;
    *height = seq->height;
}

/* Going by its name, the MPEG picture decoder's start-up step that sets aside a working area. This version of the
   library needs none, so it is empty.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_00170540 (the same bytes as this function, under the donor's name)
void mpvlib_AllocLc() {
}
