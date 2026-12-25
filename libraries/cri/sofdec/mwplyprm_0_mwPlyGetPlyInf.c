// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetPlyInf.c */
/* CRI Sofdec player: its counts of frames not shown.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

typedef struct MwsfdPlyInf {
    int drop_frm_cnt;
    int skip_dec_cnt;
    int skip_disp_cnt;
    int skip_emptyb_cnt;
    int no_supply_cnt;
} MwsfdPlyInf;

int mwPlyGetNumSkipDec(MwsfdPly *ply);
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);
int mwPlyGetNumDropFrm(MwsfdPly *ply);
extern char D_00221498[];

/* Gives a movie player's counts of pictures dropped, left undecoded, not shown, skipped as empty, and of times the
   data did not arrive in time. An invalid player is reported as an error. update_movie asks it every frame (30 a
   second) while a movie plays; it uses none of the counts.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetPlyInf
void mwPlyGetPlyInf(MwsfdPly *ply, MwsfdPlyInf *out) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221498 /* "E202191: mwPlyGetPlyInf: handle is invalid." */);
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    out->drop_frm_cnt = mwPlyGetNumDropFrm(ply);
    out->skip_dec_cnt = mwPlyGetNumSkipDec(ply);
    out->skip_disp_cnt = mwPlyGetNumSkipDisp(ply);
    out->skip_emptyb_cnt = mwPlyGetNumSkipEmptyB(ply);
    out->no_supply_cnt = inf.noSupply;
}
