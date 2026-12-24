// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc.c */
/* CRI Sofdec player: playing a list of files without a gap (seamless playing).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"
#include "cri/cri_adxf.h"

extern char D_00221D88[];
extern char D_00221DB8[];
extern char D_00221DE8[];

/* Adds a movie file to the end of a player's queue, for playing files end to end. An invalid player or a missing
   name is reported; if the queue refuses, the player is marked failed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyEntryFname
void mwPlyEntryFname(MwsfdPly *ply, const char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221D88 /* "E1122633: mwPlyEntryFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00221DB8 /* "E10915B: mwPlyEntryFname: fname is NULL." */);
        return;
    }
    if (LSC_EntryFname(ply->lsc, fname) < 0) {
        ply->stat = MWSFD_STAT_ERROR;
        MWSFSVM_Error(D_00221DE8 /* "E204021: mwPlyEntryFname: Can't entry file'%s'" */, fname);
        return;
    }
    ply->nEntry++;
}

extern char D_00221E18[];

/* Starts playing the files in a player's queue one after another with no gap. An invalid player is reported as an
   error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyStartSeamless
void mwPlyStartSeamless(MwsfdPly *ply) {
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

/* Adds one file of an AFS archive to the end of a player's queue. In: the player; the archive; the file's number. An
   invalid player or a failed look-up is reported.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyEntryAfs
void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid) {
    void *dir;
    int ofst, nsct;
    LscObj *lsc;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221F48 /* "E1122636: mwPlyEntryAfs: handle is invalid." */);
        return;
    }
    lsc = ply->lsc;
    if (ADXF_GetFnameRangeEx(patid, fid, ply->fname, &dir, &ofst, &nsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(patid), dir, ofst, nsct);
    } else {
        MWSFSVM_Error(D_00221F78 /* "E008311 mwPlyEntryAfs: can't entry pid=%d fid=%d" */, patid, fid);
    }
}

