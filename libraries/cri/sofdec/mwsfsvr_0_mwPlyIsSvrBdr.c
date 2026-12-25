// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyIsSvrBdr.c */
/* CRI Sofdec server: whether it is not running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int MWSFSVR_GetMwsfdSvrFlg(void);

/* Says whether the movie library's round (its regular work over all players) is not running right now: 1 when it is
   not. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwPlyIsSvrBdr
int mwPlyIsSvrBdr(void) {
    return MWSFSVR_GetMwsfdSvrFlg() != 1;
}
