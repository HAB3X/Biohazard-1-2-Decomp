// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_f2.c */
/* CRI MPV movie decoder: checking a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define mpv_cur_hn mpvlib_mpvobj
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern MpvHn *mpv_cur_hn;

/* Checks that a record is a picture decoder in use, and notes it as the one being worked on. Out: 0 when valid, -1
   when not. Runs at the start of most picture-decoder jobs while a movie plays, before they touch the record.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPVLIB_CheckHn
int MPVLIB_CheckHn(MpvHn *hn) {
    mpv_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}
