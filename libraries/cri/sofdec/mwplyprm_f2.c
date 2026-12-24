// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_f2.c */
/* CRI Sofdec player: channels, counts and speed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define MWSFD_GetMvInf query_movie_decoder_stream_info_unchecked_adapter
#define MWSFD_GetPlyInf query_movie_decoder_stats_unchecked_adapter
#define mwPlyGetAdxtHn func_0015F820
#define mwPlySetAudioCh func_0015F998
#define mwPlySetSpeed func_00160660
#define mwPlySetVideoCh func_0015FA70
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00227B88[];
extern char D_00227C50[];
extern char D_00227C80[];
extern char D_00227CA8[];
extern char D_00227CD8[];
extern char D_00227D08[];
extern char D_00227D38[];
extern char D_00227EA8[];
extern char D_00227FF8[];
extern char D_002280C8[];

void *MWSFD_GetAdxtHn(MwsfdPly *ply);
void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);
void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

/* Gives the sound player that plays a movie's sound track. 0 with an error report for an invalid player.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00227B88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

/* Chooses which of a movie's sound tracks plays (a movie can carry several, such as languages). An invalid player is
   reported as an error, as is a track number the movie does not have.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227C50 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227C80 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* match: the return makes the call a tail jump */
    }
}

/* Gives how many sound tracks a movie has. -1 with an error report for an invalid player.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumAudioCh
int mwPlyGetNumAudioCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CA8 /* "E2080801 mwPlyGetNumAudioCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.audioBound;
}

/* Chooses which of a movie's picture tracks plays. An invalid player is reported as an error, as is a track number
   the movie does not have.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetVideoCh
void mwPlySetVideoCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CD8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetVideoCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227D08 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* match: the return makes the call a tail jump */
    }
}

/* Gives how many picture tracks a movie has. -1 with an error report for an invalid player.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumVideoCh
int mwPlyGetNumVideoCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227D38 /* "E2080802 mwPlyGetNumVideoCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.videoBound;
}

/* Gives how many pictures a movie player has decoded. 0 with an error report for an invalid player.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumTotalDec
int mwPlyGetNumTotalDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227EA8 /* "E1122620: mwPlyGetNumTotalDec: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numTotalDec;
}

/* Gives how many empty in-between pictures were skipped. 0 with an error report for an invalid player.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumSkipEmptyB
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227FF8 /* "E1122623: mwPlyGetNumSkipEmptyB: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numSkipEmptyB;
}

/* Sets how fast a movie plays. An invalid player is reported as an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetSpeed
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002280C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}
