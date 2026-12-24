// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan2.c */
/* CRI Sofdec stream splitter: the entries of its module table that do nothing, the movie's stream information and the
   seek record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Gives the record of the splitter's input area.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_GetSupSj
SfdBufInf *sfmps_GetSupSj(SfdPly *hn) {
    return &hn->buf[hn->trn[1].bufIn].u.ring.sup;
}

/* Outbreak's MPS_GetSysHd is DW4's MPS_GetSysHdOfKind. */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");

/* Copies the file's stated data rate, its "fixed rate" mark and its track counts into what the decoder reports about
   the movie.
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

/* The splitter's "standby": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Standby
int SFMPS_Standby(void) {
    return 0;
}

/* The splitter's "start": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Start
int SFMPS_Start(void) {
    return 0;
}

/* The splitter's "stop": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Stop
int SFMPS_Stop(void) {
    return 0;
}

/* The splitter's "pause": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Pause
int SFMPS_Pause(void) {
    return 0;
}

/* The splitter's input cannot be written through it; it reports an error.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_GetWrite
void SFMPS_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter's input cannot be written through it; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_AddWrite
void SFMPS_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter has no output of its own to read from; it reports an error.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_GetRead
void SFMPS_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* The splitter has no output of its own to read from; it reports an error.
   Games: Both games; File 2 also has its own copy in sfd_mps_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_AddRead
void SFMPS_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, 0xFF000D0B);
}

/* Would set a packet length of the movie's own; empty in this version.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_SetCustomPketLen
void sfmps_SetCustomPketLen(SfdPly *hn) {
}

/* Gives the part of the jump record that holds the file's own rates; 0 when there is no jump record, or once play
   has moved on to a file joined on after the first.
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

/* Fills in the file's part of the jump record once the first time stamp has been seen: the data rate, the track
   counts, the first time stamps and the first tracks' numbers. It also sets the clock's offset from that first time
   stamp.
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
