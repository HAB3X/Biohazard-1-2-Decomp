// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > sceScfGetGMTfromRTC.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with
   the author's permission): src/main/func_00326720.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern void AdjustTime(int, int);

/* Turns the console clock's reading, which is always Japan time, into Greenwich time by taking off 540 minutes. In:
   the reading, changed in place.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/main/func_00326720.c sceScfGetGMTfromRTC
void sceScfGetGMTfromRTC(int a0) {
    AdjustTime(a0, -540);
}
