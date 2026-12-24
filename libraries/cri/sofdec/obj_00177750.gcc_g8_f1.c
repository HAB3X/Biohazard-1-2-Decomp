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

/* Sets the largest see-through value a movie's pictures are given. An invalid player is reported as an error.
   @bug: for a handle that is not valid, the error report names MWSFD_GetMaxAlpha.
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

/* Gives the largest see-through value a movie's pictures are given; 0 with an error report for an invalid player.
   One call inside carries the name of an unrelated drawing function; by its use here it reads the value from the
   picture converter.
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
