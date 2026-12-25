// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_alp.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfx_alp.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_3B65C CFT_MakeArgb8888Alp3Tbl
#include "cri/types_3.h"
#include "cri/sfx_2.h"

void fn_12_3B65C(void *table);

/* Builds the colour table for movies with three levels of see-through.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie with three levels of see-through needs its table
   (sfxcnv_MakeAlp3Tbl), before its pictures are copied.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfx_alp.c fn_12_34E4 (the same bytes as this function, under the donor's name)
void SFXA_MakeAlp3Tbl(SFXAObject *object, void *unused, void *table) {
    fn_12_3B65C(table);
}
