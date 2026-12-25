// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsup.c */
/* CRI Sofdec supply element: the movie's input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsup.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The input stage's (stage 0) turn of work: its output area is always counted as ready. Out: 0.
   Runs over and over while a movie plays, through stage 0's table of steps.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsup.c sfsup_ExecServer
int sfsup_ExecServer(SfdPly *hn) {
    SFBUF_SetPrepFlg(hn, hn->trn[0].bufOut[0], 1);
    return 0;
}

/* The input stage's "this much was written": it passes the count of bytes just written to the movie's input area.
   Runs each time the disc has read more of the movie into memory (SFD_AddWritePtr, through stage 0's table of steps).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsup.c sfsup_AddWrite
void sfsup_AddWrite(SfdPly *hn, int len, int tail) {
    SFBUF_RingAddWrite(hn, hn->trn[0].bufOut[0], len, tail);
}
