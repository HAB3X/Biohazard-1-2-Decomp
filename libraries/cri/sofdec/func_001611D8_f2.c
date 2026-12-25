// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_001611D8_f2.c */
/* CRI Sofdec effects: the composition mode.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228570[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetCompoMode(SFX sfx);

/* Gives how a movie's pictures are combined with what is behind them (plain, see-through by brightness, and so on).
   0 with an error report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset (the same bytes as this function, under the donor's name)
Sint32 mwPlyFxGetCompoMode(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228570 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetCompoMode(sfx);
}
