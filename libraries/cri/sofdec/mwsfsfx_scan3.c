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

/* Gives how a movie is made see-through by brightness: the low and high brightness limits (0 to 255), and which way
   round it works: MWSFD_LUMIKEY_WHITE (dark is solid, bright is clear) or MWSFD_LUMIKEY_BLACK (the reverse). Any other
   stored way is given as MWSFD_LUMIKEY_BLACK. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetLumiPrm
void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *lo, int *hi, MwsfdLumiKey *key) {
    int loNow;
    int hiNow;
    int storedKey;
    MwsfdLumiKey keyNow;

    SFX_GetALumiPrm(MWSFSFX_GetSfxHn(ply), &loNow, &hiNow, &storedKey);
    /* match: the do while (0) makes the compiler read hiNow after it compares the key, as the game does. Without it
       those two instructions change places; nothing else differs (docs/KNOWN_GAPS.md gives the cause). */
    do {
        keyNow = storedKey;
        if (keyNow != MWSFD_LUMIKEY_WHITE) {
            keyNow = MWSFD_LUMIKEY_BLACK;
        }
        *lo = loNow;
        *key = keyNow;
        *hi = hiNow;
    } while (0);
}
