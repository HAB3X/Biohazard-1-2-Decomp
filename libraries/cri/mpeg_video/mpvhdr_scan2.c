// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan2.c */
/* CRI MPV movie decoder: the buffer for a picture's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   Words used here: user data is the movie maker's own data, stored between the headers.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Sets the memory that gets a copy of each picture's user data. Runs when the game makes its movie player (from
   mpvlib_InitHn, which clears it) and as the movie decoder reads a picture's details (sfmpv_DecodePicAtr).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhdr.c MPV_SetPicUsrBuf
void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size) {
    M2vPicUsr *usr = &mpv->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}
