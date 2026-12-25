// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwsfsfx_1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define SFX_MakeTblZ16 SFX_MakeTblZ32
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd.h"

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

extern char D_00221BE8[];

extern char D_00221C18[];

/* Builds the table that turns a depth movie's values into 4-byte depth values for the screen's depth memory, from one
   decoded picture. (A depth movie stores how far away each point is, so drawn objects can pass in front of or behind
   it.) The define line at the top of the file turns the donor's SFX_MakeTblZ16 call into SFX_MakeTblZ32, so this
   builds the 4-byte table. An invalid player, or a picture record with no picture in it, is reported as an error. No
   code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16 (the same bytes as this function, under the donor's name)
void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm)  {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221BE8 /* "E202285: MWSFD_MakeTblZ32: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221C18 /* "E202286: MWSFD_MakeTblZ32: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}
