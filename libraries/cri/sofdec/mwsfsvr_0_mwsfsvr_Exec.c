// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_Exec.c */
/* CRI Sofdec server: running it once.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int MWSFSVR_DecodeServer(void *obj);

/* Runs the movie library's round over all players once (MWSFSVR_DecodeServer). No code in either game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_Exec
void mwsfsvr_Exec(void) {
    MWSFSVR_DecodeServer(0);
}
