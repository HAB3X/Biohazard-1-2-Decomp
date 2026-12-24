// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan3.c */
/* CRI Sofdec stream splitter: handing on video and audio packets.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);
int sfmps_CopyDstBuft(SfdPly *hn, int ch, unsigned char *data, int len, int pts);

/* Sends the packets of one track of a movie file (numbers 0xBC to 0xFF) to a pipe of the caller's, bypassing the
   usual stages, and has a function called for each packet delivered. The movie player uses it for the add-on
   sound-track player. Out: 0, or an error for an invalid decoder record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFD_SetStmObject (the same bytes as this function, under the donor's name)
int SFD_SetElementOutSj(SfdPly *hn, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj) {
    SfdMpsPrm *prm;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000171);
    }
    if ((unsigned int)(id - 0xBC) < 68) {
        prm = hn->trn[1].hn.mps;
        prm->object[id - 0xBC] = object;
        prm->stmCbObj = cbObj;
        prm->stmCb = cb;
    }
    return 0;
}

/* Takes in one packet of picture data. It is passed to the picture decoder's input area only if it belongs to the
   picture track being played: the one the game chose, or the first one met. A change of track takes effect only at a
   point where a picture sequence begins. Out: 1 when dealt with (also when ignored), 0 when there was no room yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_CopyVideo
int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, int pts) {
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
    ret = sfmps_CopyDstBuft(hn, mps->bufOut[SFMPS_OUT_VIDEO], data, len, pts);
    if (ret != 1) {
        SFMPVP_Unput(hn, len);
    } else {
        SFMPVP_SearchPsc(hn, data, len);
    }
    return ret;
}

/* Takes in one packet of sound data. It is passed to the sound's input area only if it belongs to the sound track
   being played: the one the game chose, or the first one met. Its time stamp is counted from the first one seen.
   Out: 1 when dealt with (also when ignored), 0 when there was no room yet.
   Games: Both games.
   Versions: Japanese. */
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
