// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfmps_PutEs sfmps_CopyDstBuft
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

extern enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);

int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);

int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

/* Attaches an object to stream id 0xBC..0xFF in the handle's stream table, with the callback run
 * on its data. */
// src: DW4 src/cri/sfmps.c SFD_SetStmObject
int SFD_SetElementOutSj(SfdPly *hn, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj)  {
    SfdMpsPrm *prm;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000171);
    }
    if ((unsigned int)(id - 0xBC) < 68) {
        prm = hn->trn[1].hn.mps;
        prm->object[id - 0xBC] = object;
        prm->stmCbObj = cbObj;
        prm->stmCb = cb;
    }
    return 0;
}

int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

/* A video packet: remembers which video stream is played (switching only at a sequence or group header),
 * then writes what the picture layer keeps of it. */
// src: DW4 src/cri/sfmps.c sfmps_CopyVideo
int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, long pts)  {
    SfdTrnSlot *mps;
    SfdMpsPrm *prm;
    int sel;
    int ret;
    signed char *head = (signed char *)data;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 1;
    }
    mps = &hn->trn[1];
    prm = mps->hn.mps;
    if (prm->videoCh == -1) {
        prm->videoCh = sfmps_AutoVchPlay(hn, stm);
    }
    if (prm->firstVid == -1) {
        prm->firstVid = stm;
    }
    sel = SFSET_GetCond(hn, 29);
    if (sel != -1) {
        if (SFSET_GetCond(hn, 55) != 0 ? stm < prm->lastVid : stm == prm->firstVid) {
            if (prm->videoCh != sel && len >= 4 && head[0] == 0 && head[1] == 0
                && (unsigned char)head[2] == 1 && ((unsigned char)head[3] == 0xB3 || (unsigned char)head[3] == 0xB8)) {
                prm->videoCh = sel;
            }
        }
    }
    prm->lastVid = stm;
    if (prm->videoCh != stm) {
        return 1;
    }
    len = SFMPVP_Put(hn, data, len);
    if (len <= 0) {
        return 0;
    }
    ret = sfmps_PutEs(hn, mps->bufOut[SFMPS_OUT_VIDEO], data, len, pts);
    if (ret != 1) {
        SFMPVP_Unput(hn, len);
    } else {
        SFMPVP_SearchPsc(hn, data, len);
    }
    return ret;
}

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);

int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);

/* Hands one audio packet of the system stream to the audio buffer, with its time stamp counted from the first,
   when it belongs to the chosen audio stream (condition 30, or the first one seen). */
// src: DW4 src/cri/sfmps.c sfmps_CopyAudio
int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, int pts) {
    SfdTrnSlot *mps;
    SfdMpsPrm *prm;
    int sel;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 1;
    }
    mps = &hn->trn[1];
    prm = mps->hn.mps;
    if (prm->audioCh == -1) {
        prm->audioCh = stm;
    }
    if (prm->firstAud == -1) {
        prm->firstAud = stm;
    }
    sel = SFSET_GetCond(hn, 30);
    if (sel != -1) {
        if (SFSET_GetCond(hn, 55) != 0 ? stm < prm->lastAud : stm == prm->firstAud) {
            prm->audioCh = sel;
        }
    }
    prm->lastAud = stm;
    if (prm->audioCh != stm) {
        return 1;
    }
    if (pts >= 0) {
        prm->startPts = pts < prm->startPts ? pts : prm->startPts;
        prm->firstPts = pts < prm->firstPts ? pts : prm->firstPts;
        pts -= prm->startPts;
    }
    return sfmps_CopyDstBuft(hn, mps->bufOut[SFMPS_OUT_AUDIO], data, len, pts);
}
