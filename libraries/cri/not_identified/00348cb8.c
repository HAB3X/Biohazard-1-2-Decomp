// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 00348cb8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00348cb8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

int mwsfsvr_ExecForceSvrBdr(int *ply);

/* Waits until the decoding job is out of a movie player (mwsfsvr_ExecForceSvrBdr, up to 10 screen refreshes), when the
   player's record asks for that wait (its number 24 is 1). Runs when the game pauses a movie or stops its decoding
   (mwlSfdSleepDecSvr). In: `ply`, the player's record. Out: 1 when no wait was asked for; after a wait the answer is
   not set.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/00348cb8.c MWSFSVR_CheckForceSvrBdr
int MWSFSVR_CheckForceSvrBdr(int *ply) {
    if (ply[24] == 1) {
        return mwsfsvr_ExecForceSvrBdr(ply);
    }
    return 1;
}
