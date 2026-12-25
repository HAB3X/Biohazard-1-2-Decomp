// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_DecPicSj.c */
/* CRI MPV movie decoder: decoding a picture from a stream joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv.h"

/* Would decode one picture from a pipe; not supported in this build (on the PS2 the console's picture chip does the
   decoding instead). MPV_DecodeFrm and the movie decoder's SFMPVP_DecodeFrmSj call it; the player sees nothing come of
   it. Out: always -1.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_DecPicSj
int MPV_DecPicSj(MpvHn *mpv, SfdSj *sj, struct SfdFrmPara *para) {
    return -1;
}
