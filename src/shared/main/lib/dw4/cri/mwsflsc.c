// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

extern char D_00221D88[];

extern char D_00221DB8[];

extern char D_00221DE8[];

// src: DW4 src/cri/mwsflsc.c mwPlyEntryFname
void mwPlyEntryFname(MwsfdPly *ply, const char *fname)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221D88 /* "E1122633: mwPlyEntryFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00221DB8 /* "E10915B: mwPlyEntryFname: fname is NULL." */);
        return;
    }
    if (LSC_EntryFname(ply->lsc, fname) < 0) {
        ply->stat = 4;
        MWSFSVM_Error(D_00221DE8 /* "E204021: mwPlyEntryFname: Can't entry file'%s'" */, fname);
        return;
    }
    ply->nEntry++;
}

extern char D_00221E18[];

// src: DW4 src/cri/mwsflsc.c mwPlyStartSeamless
void mwPlyStartSeamless(MwsfdPly *ply)  {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221E18 /* "E1122634: mwPlyStartSeamless: handle is invalid." */);
        return;
    }
    mwPlyLinkStm(ply, 1);
    mwSfdStartSj(ply, ply->defSj);
    MWSFPLY_SetFlowLimit(ply);
    LSC_Start(ply->lsc);
    sj = ply->sj;
    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00221F48[];

extern char D_00221F78[];

// src: DW4 src/cri/mwsflsc.c mwPlyEntryAfs
void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid)  {
    void *dir;
    int ofst, nsct;
    LscObj *lsc;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221F48 /* "E1122636: mwPlyEntryAfs: handle is invalid." */);
        return;
    }
    lsc = ply->lsc;
    if (ADXF_GetFnameRangeEx(patid, fid, ply->fname, &dir, &ofst, &nsct) == 0)
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, nsct);
    else
        MWSFSVM_Error(D_00221F78 /* "E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d" */, patid, fid);
}

void mwPlyLinkStm(void *hn, int sw);
