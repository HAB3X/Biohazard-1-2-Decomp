// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan2.c */
/* CRI Sofdec stream splitter: the entries of its module table that do nothing, the movie's stream information and the
   seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Gives the record of the splitter's input area ("SupSj": CRI's short name for the supply pipe, the data holder that
   feeds the splitter).
   Runs while a movie gets ready and plays (sfmps_IsEndOfRingBuf, sfmps_IsPrepEnd).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetSupSj
SfdBufInf *sfmps_GetSupSj(SfdPly *hn) {
    return &hn->buf[hn->trn[1].bufIn].u.ring.sup;
}

/* Outbreak's MPS_GetSysHd is DW4's MPS_GetSysHdOfKind. */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");

/* Copies the file's stated data rate (from its pack header, when above 0), its "fixed rate" mark (from system header
   kind 1, when read) and its track counts into what the decoder reports about the movie. Each track count is copied
   only while it is still -1 ("not known yet").
   Runs while a movie gets ready (sfmps_ProcPrep).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SetMvInf
void sfmps_SetMvInf(SfdPly *hn) {
    SfdMvInf *inf = &hn->mvInf;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;
    MpsPackHd pack;
    MpsSysHd sys;

    MPS_GetPackHd(mps, &pack);
    if (pack.muxRate > 0) {
        inf->muxRate = pack.muxRate;
    }
    MPS_GetSysHdOfKind(mps, &sys, 1);
    if (sys.fixedFlag != -1) {
        inf->fixedFlag = sys.fixedFlag;
    }
    if (inf->audioBound == -1) {
        inf->audioBound = prm->audioBound;
    }
    if (inf->videoBound == -1) {
        inf->videoBound = prm->videoBound;
    }
}

/* The splitter's "standby" (step 5 of its table): nothing to do. Out: 0.
   Nothing calls this step of the splitter: the library sends Standby, Start, Stop and Pause only to stage 7, the sound
   output.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Standby
int SFMPS_Standby(void) {
    return 0;
}

/* The splitter's "start" (step 6 of its table): nothing to do. Out: 0.
   Nothing calls this step of the splitter: the library sends Standby, Start, Stop and Pause only to stage 7, the sound
   output.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Start
int SFMPS_Start(void) {
    return 0;
}

/* The splitter's "stop" (step 7 of its table): nothing to do. Out: 0.
   Nothing calls this step of the splitter: the library sends Standby, Start, Stop and Pause only to stage 7, the sound
   output.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Stop
int SFMPS_Stop(void) {
    return 0;
}

/* The splitter's "pause" (step 8 of its table): nothing to do. Out: 0.
   Nothing calls this step of the splitter: the library sends Standby, Start, Stop and Pause only to stage 7, the sound
   output.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Pause
int SFMPS_Pause(void) {
    return 0;
}

/* The splitter's input cannot be written through it (step 9); it reports CRI's error 0xFF000D0B.
   Nothing calls it in either game: the input is written through stage 0.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_GetWrite
void SFMPS_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter's input cannot be written through it (step 10); it reports CRI's error 0xFF000D0B.
   Nothing calls it in either game: the input is written through stage 0.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_AddWrite
void SFMPS_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter has no output of its own to read from (step 11); it reports CRI's error 0xFF000D0B.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_GetRead
void SFMPS_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter has no output of its own to read from (step 12); it reports CRI's error 0xFF000D0B.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_AddRead
void SFMPS_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* Would set a packet length of the movie's own; empty in this version.
   Runs as the movie's header is read, and after a jump (sfmps_CopyPrvate, SFMPS_Seek).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SetCustomPketLen
void sfmps_SetCustomPketLen(SfdPly *hn) {
}

/* Gives the part of the jump record that holds the file's own rates; 0 when there is no jump record, or once play has
   moved on to a file joined on after the first. (The jump record holds the notes CRI's library needs to start a movie
   part-way; neither game gives one, so this always answers 0.)
   Runs while a movie plays (sfmps_UpdateOther and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfmps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetHd
SfdRecSys *sfmps_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->sys;
}

/* Fills in the file's part of the jump record once the first time stamp has been seen. It first sets the clock's offset
   from that first time stamp. Then, until the header reading marks that part finished (sys->valid, set by
   sfsee_ExecHeadAnaly), it notes: the data rate, the pack header's rate times 50 (the MPEG format counts it in steps of
   50 bytes a second); as the rate's unit, the system header's fixed flag, which is 1 until one is read; the track
   counts; the first time stamps; and the first tracks' numbers. A first time stamp of 0x7FFFFFFF (the largest number)
   is "none seen yet", and nothing is done.
   Runs while a movie gets ready (sfmps_ProcPrep); with no jump record, which neither game gives, it does nothing.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games; File 2 also has its own copy in sfmps_f2.c.
   Versions: Japanese. */
void sfmps_UpdateOther(SfdPly *hn) {
    SfdRecSys *sys = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    SfdMvInf *inf;

    if (sys == 0) {
        return;
    }
    prm = hn->trn[1].hn.mps;
    inf = &hn->mvInf;
    tim = &hn->tim;
    if (prm->firstPts == 0x7FFFFFFF) {
        return;
    }
    tim->ofsTime = prm->firstPts - sys->ptsMin;
    if (sys->valid != 0) {
        return;
    }
    sys->time = inf->muxRate * 50;
    sys->unit = inf->fixedFlag;
    sys->nvid = prm->videoBound;
    sys->naud = prm->audioBound;
    sys->scrBase = tim->baseTime;
    sys->ptsMin = prm->startPts;
    sys->stmidVid = prm->firstVid;
    sys->stmidAud = prm->firstAud;
}
