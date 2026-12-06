// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MWSFD_GetAdxtHn func_0015FCA0
#define MWSFD_GetMvInf query_movie_decoder_stream_info_unchecked_adapter
#define MWSFD_GetPlyInf query_movie_decoder_stats_unchecked_adapter
#define mwPlyGetAdxtHn func_0015F820
#define mwPlySetAudioCh func_0015F998
#define mwPlySetSpeed func_00160660
#define mwPlySetVideoCh func_0015FA70
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

void *MWSFD_GetAdxtHn(MwsfdPly *ply);

void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

void *mwPlyGetSfdHn(MwsfdPly *ply);

extern char D_00227B88[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00227B88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

extern char D_00227C50[];

extern char D_00227C80[];

// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227C50 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227C80 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* matching construct: manual — the explicit return makes this call a tail jump */
    }
}

extern char D_00227CA8[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumAudioCh
int mwPlyGetNumAudioCh(MwsfdPly *ply)  {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CA8 /* "E2080801 mwPlyGetNumAudioCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.audioBound;
}

extern char D_00227CD8[];

extern char D_00227D08[];

// src: DW4 src/cri/mwplyprm.c mwPlySetVideoCh
void mwPlySetVideoCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CD8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetVideoCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227D08 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* matching construct: manual — the explicit return makes this call a tail jump */
    }
}

extern char D_00227D38[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumVideoCh
int mwPlyGetNumVideoCh(MwsfdPly *ply)  {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227D38 /* "E2080802 mwPlyGetNumVideoCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.videoBound;
}

void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

void *MWSFD_GetAdxtHn(MwsfdPly *ply);

extern char D_00227EA8[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumTotalDec
int mwPlyGetNumTotalDec(MwsfdPly *ply)  {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227EA8 /* "E1122620: mwPlyGetNumTotalDec: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numTotalDec;
}

extern char D_00227FF8[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumSkipEmptyB
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply)  {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227FF8 /* "E1122623: mwPlyGetNumSkipEmptyB: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numSkipEmptyB;
}

extern char D_002280C8[];

// src: DW4 src/cri/mwplyprm.c mwPlySetSpeed
void mwPlySetSpeed(MwsfdPly *ply, int speed)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002280C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}
