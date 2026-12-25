// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00161448_f2.c */
/* CRI Sofdec effects: the scale of the Z values it writes.
   From a matched decomp.me scratch (decomp.me/scratch/WNSmi).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;
typedef struct SFX_OBJ *SFX;

extern char D_00228658[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
SFX MWSFSFX_GetSfxHn(MWPLY mwply);
Sint32 SFX_GetOutZscale(SFX sfx);

/* Gives the scale applied to a depth movie's depth values (a depth movie stores how far away each point is). 0 with
   an error report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME WNSmi.c mwPlyFxGetOutZoffset (the same bytes as this function, under the donor's name)
Sint32 mwPlyFxGetOutZscale(MWPLY mwply) {
    SFX sfx;

    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00228658 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetOutZscale(sfx);
}
