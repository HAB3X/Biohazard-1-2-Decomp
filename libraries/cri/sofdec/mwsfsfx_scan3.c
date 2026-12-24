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

/* Sets how a movie's pictures are combined with see-through. The depth mode and the automatic mode need the
   tagged-information pipe, which exists only if the player was made for them; asking for them otherwise is reported.
   An invalid player is reported as an error.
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
   Measured 2026-12-23 with the compiler's own trace (-dS -fsched-verbose=6): the first scheduling pass already gives
   the game's order. In the second pass the load of b and the comparison tie at priority 6, and the load wins because 5
   later instructions wait on it against 3 (after register allocation every store through a pointer waits on every
   stack load). Nothing in the C changes those counts: 90 statement orders and forms of the key test, a block, an inline
   helper, a statement expression, a switch, int/unsigned/enum/float types for the locals and the pointers, 16 flag
   sets and the three ee-gcc 2.9 builds all leave 2 words or more. It probably needs CRI's exact compiler build.
   nm-1b (2026-12-24): the three values as an int[3] or a struct, the key copied inside the test
   (`if ((fl = c) != 1)`): 2; the key stored straight from a conditional: 6.
   KNOWN GAP, PROVEN 2026-12-24 (fb-gaps): this C is right, and the game's order comes from uninitialised memory
   inside the compiler. ee-gcc 2.96 builds the stack loads again after register allocation and leaves their
   alias-set field unset (the second scheduling pass's dump, -dR, prints it: 0 in a small file, a random number once
   the compiler has freed and reused memory in a long file). With 0 every store through a pointer waits for every
   stack load, so the load of b outranks the comparison (5 waiting instructions against 3); with a random number
   the stores do not wait, and the game's order comes out. CRI's file was long (about 90 functions), ours are short
   pieces of it. Measured: this exact function repeated 300 times in one file gives the game's 28 words in 70 of
   the copies (File 2: 31 of 200), the first after 56 copies (api-run/rewrite/scratch/fb-gaps/dice.py). Nothing in
   the C can choose the value; a do while (0) only disturbs the tie and stays a trick. Taken off the permuter farm.
   Putting CRI's mwsfsfx.c back together does not bring it back: with mwsfsfx_scan.c and mwsfsfx_scan2.c in front
   and this function after mwPlyFxSetLumiPrm the field is still 0 (our headers are far smaller than CRI's, so
   the compiler has not reused memory by then). Lead ruling 2026-12-24: proven known gap.
   gap-check (2026-12-24): measured again, 68 of 300 copies exact in both games; 19 flag sets (debug formats,
   warnings, profiling) change nothing. docs/KNOWN_GAPS.md. */
/* Gives how a movie is made see-through by brightness: the two brightness limits, and whether it is the "dark is
   solid" way (1) or not (0).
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
