// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_Vint.c */
/* CRI Sofdec server: the vertical interrupt function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void mwSfdVsync(void);

/* The movie library's function for the screen-refresh signal: runs mwSfdVsync. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_Vint
int MWSFSVR_Vint(void) {
    mwSfdVsync();
    return 0;
}
