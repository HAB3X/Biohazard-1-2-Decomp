// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfply.c */
/* CRI Sofdec player: starting and feeding its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);
extern char D_00220C70[];

/* Makes a player's decoder ready: it decodes ahead but shows nothing yet. Out: 0, or -311 (the decoder could not be
   got ready) after an error report. mw_sfd_start_ex calls it each time a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlySfdStandby
int mwPlySfdStandby(MwsfdPly *ply) {
    int err = SFD_Standby(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-311);
        MWSFSVM_Error(D_00220C70 /* "E20010703F mwPlySfdStandby: " */);
        err = -311;
    }
    return err;
}

extern char D_00220C90[];

/* Starts a player's decoder. Out: 0, or -307 (the movie could not be started) after an error report.
   mwsfsvr_StartSfd and mwsfsvr_SyncStartSst call it during the movie library's regular job, once a movie is ready to
   begin.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlySfdStart
int mwPlySfdStart(MwsfdPly *ply) {
    int err = SFD_Start(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-307);
        MWSFSVM_Error(D_00220C90 /* "E20010703G mwPlySfdStart: " */);
        err = -307;
    }
    return err;
}

/* Says where new movie data can be written into a player's input ring (its queue of bytes over memory used round and
   round): the first free piece's address and length in bytes, and the length of the ring's spare tail (the 2,048
   extra bytes mwsfcre_CreateSfd keeps after the ring's end). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlySfdGetWritePtr
void mwPlySfdGetWritePtr(MwsfdPly *ply, char **data, int *len, int *tailLen) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    *data = stat.ck0.data;
    *len = stat.ck0.len;
    *tailLen = stat.tailLen;
}

/* Tells a player's input ring how much data was written into it: `len1` bytes into the first free piece and `len2`
   into the second (the ring's free room can be in two pieces, up to its end and back at its start). A negative
   `len1` does nothing. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlySfdAddWritePtr
void mwPlySfdAddWritePtr(MwsfdPly *ply, int len1, int len2) {
    void *sfd = ply->sfd;

    if (len1 >= 0) {
        SFD_AddWritePtr(sfd, len1, len2);
    }
}

extern char D_00220CB0[];

/* Says whether a movie player is paused. Out: 1 when it is. An unknown answer from the decoder is reported and
   counts as not paused. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlyIsPause
int mwPlyIsPause(MwsfdPly *ply) {
    int stat = SFD_GetPaStat(ply->sfd);
    int result;

    if (stat == 0) {
        result = 0;
    } else if (stat == 1) {
        result = 1;
    } else {
        MWSFSVM_Error(D_00220CB0 /* "E10821A : Invalid value of SFD_GetPaStat : %d" */, stat);
        result = 0;
    }
    return result;
}

/* Tells a movie player that no more data will come after what it has. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlyTermSupply
void mwPlyTermSupply(MwsfdPly *ply) {
    SFD_TermSupply(ply->sfd);
}

extern char D_00220D40[];
extern char D_00220D70[];

/* Plays a movie file, by name, from its start. An invalid player or a missing name is reported. It sits in the
   player's table of functions (mwsfd_if), but no code in either game calls it: the game plays its movies from the AFS
   archives instead.
   Name: from the game's own text ("mwPlyStartFname: handle is invalid").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwPlyStartFname
void mwPlyStartFname(MwsfdPly *ply, char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220D40 /* "E1122601: mwPlyStartFname: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00220D70 /* "E10915C: mwPlyStartFname: fname is NULL." */);
        return;
    }
    mwSfdStartFnameSub(ply, fname, 0, -1);
}
