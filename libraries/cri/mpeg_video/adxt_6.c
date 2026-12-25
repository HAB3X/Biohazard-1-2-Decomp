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

/* Reads a movie's headers (the descriptions at the front of the movie, of each group of pictures and of each picture)
   up to the next picture, from a pipe (CRI's queue that passes data from one part to the next) of movie data. It only
   passes the call on to the MPEG-2 decoder (M2V), when it is installed; otherwise it does nothing. Only code not yet
   turned into C calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_DecodePicAtr(M2vObj *hn, struct SfdSj *sj) {
    if (m2vapi_DecodePicAtr != 0) {
        m2vapi_DecodePicAtr(hn, sj);
    }
}
