// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_6.c */
/* CRI M2V movie decoder hooks: reading the picture headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a header is the short description in front of each part of a movie (the whole movie, a group of pictures, one
   picture).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sj.h"

typedef struct M2vObj M2vObj;

extern void (*m2vapi_DecodePicAtr)(M2vObj *hn, struct SfdSj *sj);

/* Reads a movie's headers up to the next picture from a pipe of movie data. It only passes the call on to the MPEG-2
   decoder (M2V), when the game has set it up; otherwise it does nothing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_DecodePicAtr(M2vObj *hn, struct SfdSj *sj) {
    if (m2vapi_DecodePicAtr != 0) {
        m2vapi_DecodePicAtr(hn, sj);
    }
}
