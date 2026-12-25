// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > cri > sofdec > obj_00177750.gcc_g8_f1.c */
/* CRI Sofdec player: the highest alpha value.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00177750.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define flGetMatrixWithoutScale SFX_GetMaxAlpha

extern char D_00221D28[];
extern char D_00221D58[];

int MWSFD_IsEnableHndl(int ply);
int MWSFSFX_GetSfxHn(int ply);
void MWSFSVM_Error(char *msg);
void SFX_SetMaxAlpha(int sfx, int alpha);
int flGetMatrixWithoutScale(int sfx);

/* Sets the most see-through value a movie's pictures are given (`alpha`, 0 to 255, where 255 is fully solid; the
   picture converter, SFX, uses it on every pixel). A movie player that is not working gets an error report and nothing
   is set. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_00177750 (the same bytes as this function, under the donor's name)
void MWSFD_SetMaxAlpha(int ply, int alpha) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221D28);
        return;
    }
    SFX_SetMaxAlpha(MWSFSFX_GetSfxHn(ply), alpha);
}

/* Gives the most see-through value a movie's pictures are given (0 to 255, where 255 is fully solid); 0, with an error
   report, for a movie player that is not working. The call inside is spelled flGetMatrixWithoutScale, a name copied
   from an unrelated drawing function; the line at the top of this file turns that spelling into SFX_GetMaxAlpha, the
   picture converter's own function, so the call reads the value from the converter. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_001777B8 (the same bytes as this function, under the donor's name)
int MWSFD_GetMaxAlpha(int ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221D58);
        return 0;
    }
    return flGetMatrixWithoutScale(MWSFSFX_GetSfxHn(ply));
}
