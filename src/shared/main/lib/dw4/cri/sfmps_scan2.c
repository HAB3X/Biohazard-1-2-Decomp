// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_SetCustomPketLen(SfdPly *hn);

SfdRecSys *sfmps_GetHd(SfdPly *hn);

// src: DW4 src/cri/sfmps.c sfmps_GetSupSj
SfdBufInf *sfmps_GetSupSj(SfdPly *hn)  {
    return &hn->buf[hn->trn[1].bufIn].u.ring.sup;
}

int MPS_GetSysHdOfKind__as_MPS_GetSysHd(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");

// src: DW4 src/cri/sfmps.c sfmps_SetMvInf
void sfmps_SetMvInf(SfdPly *hn)  {
    SfdMvInf *video = &hn->mvInf;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;
    MpsPackHd pack;
    MpsSysHd sys;

    MPS_GetPackHd(mps, &pack);
    if (pack.muxRate > 0) {
        video->muxRate = pack.muxRate;
    }
    MPS_GetSysHdOfKind__as_MPS_GetSysHd(mps, &sys, 1);
    if (sys.fixedFlag != -1) {
        video->fixedFlag = sys.fixedFlag;
    }
    if (video->audioBound == -1) {
        video->audioBound = prm->audioBound;
    }
    if (video->videoBound == -1) {
        video->videoBound = prm->videoBound;
    }
}

// src: DW4 src/cri/sfmps.c SFMPS_Standby
int SFMPS_Standby(void)  {
    return 0;
}

// src: DW4 src/cri/sfmps.c SFMPS_Start
int SFMPS_Start(void)  {
    return 0;
}

// src: DW4 src/cri/sfmps.c SFMPS_Stop
int SFMPS_Stop(void)  {
    return 0;
}

// src: DW4 src/cri/sfmps.c SFMPS_Pause
int SFMPS_Pause(void)  {
    return 0;
}

// src: DW4 src/cri/sfmps.c SFMPS_GetWrite
void SFMPS_GetWrite(SfdPly *hn)  {
    sfd_ReportError(hn, 0xFF000D0B);
}

// src: DW4 src/cri/sfmps.c SFMPS_AddWrite
void SFMPS_AddWrite(SfdPly *hn)  {
    sfd_ReportError(hn, 0xFF000D0B);
}

// src: DW4 src/cri/sfmps.c SFMPS_GetRead
void SFMPS_GetRead(SfdPly *hn)  {
    sfd_ReportError(hn, 0xFF000D0B);
}

// src: DW4 src/cri/sfmps.c SFMPS_AddRead
void SFMPS_AddRead(SfdPly *hn)  {
    sfd_ReportError(hn, 0xFF000D0B);
}

// src: DW4 src/cri/sfmps.c sfmps_SetCustomPketLen
void sfmps_SetCustomPketLen(SfdPly *hn)  {
}

/* The picture record in the work record, until the stream has delivered its first picture. */
// src: DW4 src/cri/sfmps.c sfmps_GetHd
SfdRecSys *sfmps_GetHd(SfdPly *hn)  {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->sys;
}

int SFMPS_GetConcatCnt(void *sfd);

/* Completes the seek record's system analysis once the first time stamp is known (DW4's version is empty). */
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
