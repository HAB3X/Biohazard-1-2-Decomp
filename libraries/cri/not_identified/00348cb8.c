// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00348cb8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00348cb8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */



/* Runs the movie player's forced server round (mwsfsvr_ExecForceSvrBdr: one pass of the movie player's work, done
   at once rather than waiting its turn) when the "force a round" switch, number 24 of the movie's record, is 1. Runs
   when the game pauses a movie or stops its decoding (mwlSfdSleepDecSvr). In: `a0`, the movie's record. Out: the
   answer mwsfsvr_ExecForceSvrBdr gives, or 1 when the switch is off.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00348cb8.c MWSFSVR_CheckForceSvrBdr
int MWSFSVR_CheckForceSvrBdr(int *a0) {
    if (a0[0x18] == 1) {
        return mwsfsvr_ExecForceSvrBdr();
    }
    return 1;
}
