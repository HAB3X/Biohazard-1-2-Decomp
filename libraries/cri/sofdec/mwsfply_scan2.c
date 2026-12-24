// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan2.c */
/* CRI Sofdec player: playing from memory or from a stream joint, the file request, and stopping the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, int n);
void mw_sfd_start_ex(MwsfdPly *ply);

/* Sets a player's counts of pictures handed out and given back to 0, ready for a new movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwsfd_InitForStart
void mwsfd_InitForStart(MwsfdPly *ply) {
    ply->limit = 0;
    ply->count = 0;
}

extern char D_00220DA0[];

/* Plays a movie that is held whole in memory. In: `ply`; `buf`, `size`, the movie. A fixed-memory pipe is made over
   it and the decoder is pointed at that. An invalid player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwSfdStartMem
void mwSfdStartMem(MwsfdPly *ply, char *buf, int size) {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DA0 /* "E1122610 mwSfdStartMem: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->memSj->vtbl->destroy(ply->memSj);
    sj = SJMEM_Create(buf, size);
    ply->memSj = sj;
    ply->sj = sj;
    ply->memBuf = buf;
    ply->memSize = size;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00220DD0[];

/* Plays a movie whose data the game feeds in through a pipe of its own. An invalid player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mwSfdStartSj
void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DD0 /* "E1122609 mwSfdStartSj: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->sj = sj;
    ply->srcType = 2;
    ply->srcBuf = 0;
    ply->srcSize = 0;
    ply->srcXSize = 0;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00220EE0[];

/* Copies a file name into a player's record. A name too long for the room is reported and cut short.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c MWSFPLY_RecordFname
void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname) {
    if (ply->fnameMax < strlen(fname)) {
        MWSFSVM_Error(D_00220EE0 /* "E211121: filename is longer." */);
        strncpy(ply->fname, fname, ply->fnameMax);
        return;
    }
    strcpy(ply->fname, fname);
}

/* Notes a file name in a player with a request to start reading the whole file; the read begins at the player's next
   round.
   Games: Both games.
   Versions: Japanese. */
void MWSFPLY_ReqStartFname(MwsfdPly *ply, const char *fname) {
    MWSFPLY_RecordFname(ply, fname);
    ply->stmReq = 1;
    ply->stmDir = 0;
    ply->stmOfst = 0;
    ply->stmNsct = 0xFFFFF;
}

extern char D_00220E00[]; /* "E2003 mwSfdStop:can't stop SFD" */
int SFD_Stop(void *sfd);

/* Stops a player's decoding: lets the decoding job come to rest, stops the decoder, stops the feeding of the sound
   track, and asks for any disc read to stop. A stop the decoder refuses is reported.
   Games: Both games.
   Versions: Japanese. */
void mwSfdStopDec(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (sfd != 0) {
        mwlSfdSleepDecSvr(ply);
        ply->stat = 0;
        if (SFD_Stop(sfd) != 0) {
            MWSFLIB_SetErrCode(-308);
            MWSFSVM_Error(D_00220E00);
        }
        MWSST_Stop(&ply->sst);
        ply->rsv = 0;
        if (ply->stm != 0) {
            MWSTM_ReqStop(ply->stm);
        }
    }
}
