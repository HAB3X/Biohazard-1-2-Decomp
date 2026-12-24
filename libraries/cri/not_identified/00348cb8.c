// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00348cb8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00348cb8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */



/* Runs the movie player's forced server round (mwsfsvr_ExecForceSvrBdr: one pass of the movie player's work, done
   at once rather than waiting its turn) when the switch at entry 0x18 of the movie's record is 1. The movie player
   runs it while a movie plays. In: `a0`, the movie's record. Out: that round's answer, or 1 when the switch is off.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00348cb8.c MWSFSVR_CheckForceSvrBdr
int MWSFSVR_CheckForceSvrBdr(int *a0) {
    if (a0[0x18] == 1) {
        return mwsfsvr_ExecForceSvrBdr();
    }
    return 1;
}
