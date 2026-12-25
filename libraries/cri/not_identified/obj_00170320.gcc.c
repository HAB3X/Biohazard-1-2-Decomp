// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00170320.gcc.c */
/* CRI's MPEG video decoder (MPV): the picture size, and an empty step of the start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00170320.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives two counts the picture decoder keeps, 24 and 28 bytes into its sequence record. CRI's name says they are DCT
   counts (DCT is the sum that packs each 8 by 8 dot block of a picture); our C calls them width and height, which is
   not proven. Runs while a movie plays, after each picture is decoded (sfmpv_DecodeFrm, which keeps them in two spare
   places of its decode record). In: `mpv`, the picture decoder; `width`, `height`, where to put them.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_001704B8 (the same bytes as this function, under the donor's name)
void MPV_GetDctCnt(MpvHn *mpv, int *width, int *height) {
    MpvSeqInf *seq = &mpv->seq;

    *width = seq->width;
    *height = seq->height;
}

/* Going by its name, sets aside a working area for the picture decoder. This version of the library needs none, so it
   is empty. MPV_Create calls it when the game makes its movie player, and mpvlib_InitWork at start-up.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_00170540 (the same bytes as this function, under the donor's name)
void mpvlib_AllocLc() {
}
