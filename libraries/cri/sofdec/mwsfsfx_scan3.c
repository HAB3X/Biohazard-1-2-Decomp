// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan3.c */
/* CRI Sofdec effects: setting the composition mode, reading the luminance key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

const char D_002218A0[] = "E201214: mwPlyFxSetCompoMode: handle is invalid.";
const char D_002218D8[] = "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.";
const char D_00221920[] = "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.";

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

/* Sets the composition mode of the movie's frames. Reports an error when the player handle is not valid, or when the
   mode needs the movie's additional information and the player was made without it. */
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
   Measured 2026-12-23 with the compiler's own trace (-dS -fsched-verbose=6): the first scheduling pass already gives
   the game's order. In the second pass the load of b and the comparison tie at priority 6, and the load wins because 5
   later instructions wait on it against 3 (after register allocation every store through a pointer waits on every
   stack load). Nothing in the C changes those counts: 90 statement orders and forms of the key test, a block, an inline
   helper, a statement expression, a switch, int/unsigned/enum/float types for the locals and the pointers, 16 flag
   sets and the three ee-gcc 2.9 builds all leave 2 words or more. It probably needs CRI's exact compiler build.
   nm-1b (2026-12-24): the three values as an int[3] or a struct, the key copied inside the test
   (`if ((fl = c) != 1)`): 2; the key stored straight from a conditional: 6. Queued on the permuter farm. */
/* The luminance key of a movie's alpha: its two limits, and the key as 1 only when it is 1. */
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
