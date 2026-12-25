// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_1_sflib_FinishCs.c */
/* CRI Sofdec library: ending its critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would shut the movie library's lock down (the lock keeps two jobs from changing the same data at once); there is
   nothing to do. Only code not yet turned into C calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetTranspose (an empty function compiles to the same bytes; DW4 has no sflib_FinishCs)
void sflib_FinishCs(void) {
}
