// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply.c */
/* CRI Sofdec handles: what ends a movie, what pauses it for want of data, and the picture counts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

typedef void (*SfdCntFn)(SfdPly *h, int arg, int *counter);

typedef void (*SfdTmrFn)(SfdPly *h, int arg, SfdPlyInf *tmr);

int sfply_IsAnyoneTerm(SfdPly *h);
int sfply_EnoughViData(SfdPly *h);
int sfply_EnoughAiData(SfdPly *h);

/* Switches off pictures or sound that has brought no data at all by the time the movie is ready to start, so a file
   without one of them still plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_FixAvPlay
void sfply_FixAvPlay(SfdPly *h) {
    int *c = h->cond;
    if (c[SFD_COND_VIDEO] == 1 && SFBUF_GetWTot(h, 1) == 0 && SFBUF_GetRTot(h, 1) == 0) {
        c[SFD_COND_VIDEO] = 0;
    }
    if (c[SFD_COND_AUDIO] == 1 && SFBUF_GetWTot(h, 2) == 0 && SFBUF_GetRTot(h, 2) == 0) {
        c[SFD_COND_AUDIO] = 0;
    }
    SFSEE_FixAvPlay(h, c[SFD_COND_VIDEO], c[SFD_COND_AUDIO]);
}

/* Makes sure the movie's clock is taken from a part that exists: a movie set to follow the sound but without sound
   follows the screen refresh, and the reverse.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_AdjustSyncMode
void sfply_AdjustSyncMode(SfdPly *h) {
    int *c = h->cond;
    if (c[SFD_COND_AUDIO] == 0 && c[SFD_COND_SYNCMODE] == 2) {
        SFSET_SetCond(h, SFD_COND_SYNCMODE, 1);
    }
    if (c[SFD_COND_VIDEO] == 0 && c[SFD_COND_SYNCMODE] == 1) {
        SFSET_SetCond(h, SFD_COND_SYNCMODE, 2);
    }
}

/* Decides whether a playing movie must pause by itself because the disc has not kept up: the data areas are empty
   and the clock has come within a set margin of the last picture decoded. Out: 1 when it must.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsBpaOn
int sfply_IsBpaOn(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    int v[2];
    SfdTim *d;
    int unit;
    int limit;

    if (SFSET_GetCond(h, 67) == 0) {
        return 0;
    }
    if (SFSET_GetCond(h, SFD_COND_SYNCMODE) == 0) {
        return 0;
    }
    if (h->pause != 0) {
        return 0;
    }
    if (h->stat != 4) {
        return 0;
    }
    if (sfply_IsAnyoneTerm(h) != 0) {
        return 0;
    }
    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 1 && t->vidShort == 0) {
        return 0;
    }
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 1 && SFBUF_RingGetDataSiz(h, 2) > 0) {
        return 0;
    }
    if (SFTRN_IsSetup(h, 1) != 0 && SFBUF_RingGetDataSiz(h, 0) > 0) {
        return 0;
    }
    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 1 && sfply_EnoughViData(h) != 0) {
        return 0;
    }
    SFTIM_GetTime(h, &v[0], &v[1]);
    d = &h->tim;
    unit = d->dec_unit;
    limit = d->dec_time;
    limit -= UTY_MulDiv(SFSET_GetCond(h, 68), unit, 1000000);
    if (v[0] <= 0 || limit <= 0) {
        return 0;
    }
    return SFD_CmpTime(v[0], v[1], limit, unit) == 0;
}

/* Decides whether a pause for lack of data can end: enough picture or sound data has arrived, the supply has ended,
   or the clock is back outside a set margin. Out: 1 when it can.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsBpaOff
int sfply_IsBpaOff(SfdPly *h) {
    int v[2];
    SfdTim *d;
    int unit;
    int time;

    if (sfply_IsAnyoneTerm(h) != 0) {
        return 1;
    }
    if (SFSET_GetCond(h, SFD_COND_VIDEO) == 1 && sfply_EnoughViData(h) != 0) {
        return 1;
    }
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 1 && sfply_EnoughAiData(h) != 0) {
        return 1;
    }
    SFTIM_GetTime(h, &v[0], &v[1]);
    d = &h->tim;
    unit = d->dec_unit;
    time = d->dec_time;
    return SFD_CmpTime(v[0], v[1], time - UTY_MulDiv(SFSET_GetCond(h, 69), unit, 1000000), unit) != 0;
}

/* Says whether the picture decoder's input area is well stocked: 80% full, or holding the number of bytes one of the
   settings asks for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_EnoughViData
int sfply_EnoughViData(SfdPly *h) {
    SfdBufInf *e = &h->buf[h->trn[2].bufIn].u.ring.sup;
    SfdSj *sj = e->sj;
    int v = sj->vtbl->getNumData(sj, 1);
    if (v < e->size * 80 / 100 && v < SFSET_GetCond(h, 70)) {
        return 0;
    }
    return 1;
}

/* Says whether the sound's input area is 80% full.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_EnoughAiData
int sfply_EnoughAiData(SfdPly *h) {
    SfdBufInf *e = &h->buf[h->trn[3].bufIn].u.ring.sup;
    SfdSj *sj = e->sj;
    if (sj->vtbl->getNumData(sj, 1) < e->size * 80 / 100) {
        return 0;
    }
    return 1;
}

/* Says whether the movie's clock has passed the end time the game set, if it set one.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsEtime
int sfply_IsEtime(SfdPly *h) {
    int *c = h->cond;
    int first;
    int second;
    int request;
    int value;
    request = c[SFD_COND_ETIME];
    value = c[SFD_COND_ETUNIT];
    if (request == -4) {
        return 0;
    }
    SFTIM_GetTime(h, &first, &second);
    if (first < 0) {
        return 0;
    }
    return UTY_CmpTime(first, second, request, value) == 0;
}

/* Says whether the movie's outputs have finished, by the chosen rule: both sound and pictures, the sound alone, the
   pictures alone, or either. A movie with neither is finished at once.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsEtrg
int sfply_IsEtrg(SfdPly *h) {
    int *c = h->cond;
    int check6;
    int check7;
    unsigned int mode;
    int result;
    if (c[SFD_COND_AUDIO] == 0 && c[SFD_COND_VIDEO] == 0) {
        return 1;
    }
    check6 = SFTRN_GetTermFlg(h, 6);
    check7 = SFTRN_GetTermFlg(h, 7);
    mode = SFSET_GetCond(h, 25);
    result = 0;
    switch (mode) {
    case 0:
        result = check7 & check6;
        break;
    case 1:
        result = check7;
        break;
    case 2:
        result = check6;
        break;
    case 3:
        result = check7 | check6;
        break;
    }
    return result;
}

/* Says whether a playing movie's sound has stopped moving when it should not have (not paused, not waiting for
   data).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsStagnant
int sfply_IsStagnant(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    if (h->stat != 4 || h->pause == 1 || t->bpaActive == 1) {
        return 0;
    }
    return SFTIM_IsStagnant(h) != 0;
}

/* Says whether a playing movie has reached the time limit one of the settings gives, in thousandths of a second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsPlayTimeAutoStop
int sfply_IsPlayTimeAutoStop(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    int v[2];
    if (h->stat != 4 || h->pause == 1 || t->bpaActive == 1) {
        return 0;
    }
    if (SFTIM_GetTimeSub(h, &v[0], &v[1]) != 0) {
        return 0;
    }
    if (v[0] < 0) {
        return 0;
    }
    return SFD_CmpTime(SFSET_GetCond(h, 54), 1000, v[0], v[1]) != 0;
}

/* Adds to the count of pictures decoded and calls the game's registered function for that, if any.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPLY_AddDecPic
void SFPLY_AddDecPic(SfdPly *h, int delta, int arg) {
    int *counter = &h->plyInf.numTotalDec;
    SfdCntFn fn;
    *counter += delta;
    fn = (SfdCntFn)SFSET_GetCond(h, 36);
    if (fn != 0) {
        fn(h, arg, counter);
    }
}

/* Adds to the count of pictures skipped and calls the game's registered function for that, if any.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPLY_AddSkipPic
void SFPLY_AddSkipPic(void *sfd, int delta, int arg) {
    SfdPly *h = sfd;
    SfdPlyInf *t = &h->plyInf;
    SfdTmrFn fn;
    t->numSkip += delta;
    fn = (SfdTmrFn)SFSET_GetCond(h, 37);
    if (fn != 0) {
        fn(h, arg, t);
    }
}

/* Says whether the movie's input has been told that no more data is coming.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPLY_IsTermSupply
int SFPLY_IsTermSupply(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[0].bufOut[0]) != 0;
}

/* Gives a picture from SFD_GetFrm back to the decoder, so its memory can be used again. Out: 0, or an error. An
   invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_RelFrm
int SFD_RelFrm(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000137);
    }
    h->plyInf.frmOut = 0;
    return SFTRN_CallTrtTrif(h, 6, 12, value, 0);
}
