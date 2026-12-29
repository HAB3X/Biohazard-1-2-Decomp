// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00170320.gcc.c */
/* CRI's MPEG video decoder (MPV): two DCT counts, and an empty step of the start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00170320.gcc.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives two counts the picture decoder keeps, 24 and 28 bytes into its sequence record; going by CRI's name they are
   DCT counts (DCT is the sum that packs each 8 by 8 dot block of a picture). Runs while a movie plays, after each
   picture is decoded (sfmpv_DecodeFrm, which keeps them in two spare places of its decode record). In: `mpv`, the
   picture decoder; `cnt0`, `cnt1`, where to put them.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_001704B8 (the same bytes as this function, under the donor's name)
void MPV_GetDctCnt(MpvHn *mpv, int *cnt0, int *cnt1) {
    MpvSeqInf *seq = &mpv->seq;

    *cnt0 = seq->dctCnt0;
    *cnt1 = seq->dctCnt1;
}

/* Going by its name, sets aside a working area for the picture decoder. This version of the library needs none, so it
   is empty. MPV_Create calls it when the game makes its movie player, and mpvlib_InitWork at start-up.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_00170540 (the same bytes as this function, under the donor's name)
void mpvlib_AllocLc() {
}
