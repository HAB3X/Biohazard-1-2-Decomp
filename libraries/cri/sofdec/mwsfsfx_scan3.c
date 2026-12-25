// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan3.c */
/* CRI Sofdec effects: setting the composition mode, reading the luminance key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

const char D_002218A0[] = "E201214: mwPlyFxSetCompoMode: handle is invalid.";
const char D_002218D8[] = "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.";
const char D_00221920[] = "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.";

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

/* Sets how a movie's pictures are combined with what is behind them (the modes are listed at mwsfsfx.c's
   mwPlyFxGetCompoMode). The depth mode (0x101, COMPO_Z) and the automatic mode (0, COMPO_AUTO) need the extra-data
   pipe, which exists only if the player was made for them; asking for them otherwise is reported. An invalid player
   is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetCompoMode
void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002218A0 /* "E201214: mwPlyFxSetCompoMode: handle is invalid." */);
        return;
    }
    if (ply->addInfSj == 0) {
        if (mode == 0x101) {
            MWSFSVM_Error(D_002218D8 /* "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation." */);
            return;
        }
        if (mode == 0) {
            MWSFSVM_Error(D_00221920 /* "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation." */);
            return;
        }
    }
    MWSFSFX_SetCompoMode(ply, mode);
}

#ifdef NON_MATCHING /* mwPlyFxGetLumiPrm: 2 words off: the game loads b after the comparison of the key, this loads it before. The compiler's second scheduling pass puts the load of b first whenever all three loads are free to go at once (the load has more later instructions waiting on it than the comparison has); the game's order needs the load of c to hold the other two back, which in this compiler only a loop mark before it does. A do while (0) round the last five statements gives the game's code, but nothing shows what loop the original had there.
   Code note, in plain words: this C is not used to build the game; the game's own machine code is used instead. It
   does the same work, but two of its steps come out in the other order, because of leftover memory inside the
   compiler that no C can control. The proof is in docs/KNOWN_GAPS.md. */
/* Gives how a movie is made see-through by brightness: the two brightness limits (0 to 255), and whether it is the
   "dark is solid" way (1) or not (0). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetLumiPrm
void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag) {
    int a;
    int b;
    int c;
    MwsfdLumiKey fl;

    SFX_GetALumiPrm(MWSFSFX_GetSfxHn(ply), &a, &b, &c);
    fl = c;
    if (fl != 1) {
        fl = 0;
    }
    *first = a;
    *flag = fl;
    *second = b;
}
#endif
