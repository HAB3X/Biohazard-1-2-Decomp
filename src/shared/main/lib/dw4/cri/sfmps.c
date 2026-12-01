// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

extern enum {
    SFD_STAT_PLAYING = 2
};

extern enum {
    SFMPS_OUT_VIDEO = 0,
    SFMPS_OUT_AUDIO = 1,
    SFMPS_OUT_USER = 2,
    SFMPS_NO_CH = 8
};

typedef struct SfmpsWrInf {
    long pts;
    int len;
} SfmpsWrInf;

extern MpsWork sfmps_mps_work;
extern int sfmps_short_writes;
extern int (*sfmps_audio_fn)(void *obj, SfmpsWrInf *inf);

int sfmps_ChkFatal(void);
int sfmps_ExecServerSub(SfdPly *hn);
void sfmps_SetSysHdFn(SfdPly *hn);
int sfmps_Demux(SfdPly *hn);
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total);
int sfmps_RingAddRead(SfdPly *hn, int len);
int sfmps_DemuxChunk(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total);
int sfmps_IsZero(unsigned char *p, int n);
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);
SfdBufInf *sfmps_GetSupSj(SfdPly *hn);
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);
int sfmps_AutoVchPlay(SfdPly *hn, int dflt);
int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);
int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len);
void sfmps_SetOutEnd(SfdPly *hn, int value);
int sfmps_GetTermDst(SfdPly *hn);
void sfmps_ProcPrep(SfdPly *hn);
void sfmps_ChkPrepFlg(SfdPly *hn);
int sfmps_GetPrepDst(SfdPly *hn);
void sfmps_SetPrepDst(SfdPly *hn, int value);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
void sfmps_AdjustAvPlay(SfdPly *hn);
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);
void sfmps_SetMvInf(SfdPly *hn);
void sfmps_SetPicRec(SfdPly *hn);
void sfmps_UpdateOther(SfdPly *hn);
void sfmps_AddTotals(SfdPly *hn, int bytes, int packs);
void sfmps_ResetPrm(SfdMpsPrm *prm);
void sfmps_ErrFn(void *hn, int code);
int sfmps_DestroySub(MpsHn *mps);
void sfmps_SetCustomPketLen(SfdPly *hn);
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);
SfdRecSys *sfmps_GetHd(SfdPly *hn);
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind);
void sfmps_ChkInEnd(SfdPly *hn, int *done);
int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);
int sfmps_ChkEnd(SfdPly *hn, unsigned char *addr, int len, int total);
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);
int sfmps_PutPes(SfdPly *hn, unsigned char *data, int len, int *used, int *result);
void sfmps_Concat(SfdPly *hn);
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

typedef int (*SfmpsCopyFn)(SfdPly *hn, int stm, unsigned char *data, int len, long pts);
extern const SfmpsCopyFn sfmps_CopyPketFn[4];

int SFD_SetStmObject(SfdPly *hn, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj);

int SFD_GetVideoCh(void *sfd);

int SFD_GetAudioCh(void *sfd);

int SFMPS_Init(void);

int sfmps_ChkFatal(void);


// src: DW4 src/cri/sfmps.c SFMPS_Finish
int SFMPS_Finish(void) {
    MPS_Finish();
    return 0;
}


// src: DW4 src/cri/sfmps.c SFMPS_ExecServer
int SFMPS_ExecServer(SfdPly *hn) {
    return sfmps_ExecServerSub(hn);
}

int sfmps_ExecServerSub(SfdPly *hn);

void sfmps_SetSysHdFn(SfdPly *hn);

int sfmps_Demux(SfdPly *hn);

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total);

int sfmps_RingAddRead(SfdPly *hn, int len);

int sfmps_DemuxChunk(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total);


/* How many bytes to skip before the next start code: the zero padding, or up to the first start code. */
// src: DW4 src/cri/sfmps.c sfmps_SkipNext
void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip) {
    int n;
    int count;

    *skip = 0;
    n = hn->cre.unit;
    if (size >= n + 3 && sfmps_IsZero(buf, n) != 0) {
        *skip = n;
        return;
    }
    count = 0;
    while (size >= 4) {
        if (MPS_GetStartCodeKind(buf++) & (MPS_SC_END | MPS_SC_PES | MPS_SC_PACK)) {
            *skip = count;
            return;
        }
        size--;
        count++;
    }
    if (size >= 1 && size <= 3 && sfmps_IsEndOfRingBuf(hn, buf + size) != 0) {
        count += size;
    }
    *skip = count;
}


// src: DW4 src/cri/sfmps.c sfmps_IsZero
int sfmps_IsZero(unsigned char *p, int n) {
    int i;

    for (i = 0; i < n; i++) {
        if (*p++ != 0) {
            return 0;
        }
    }
    return 1;
}


/* Whether pos is the end of the input channel's buffer, once the channel has stopped filling. */
// src: DW4 src/cri/sfmps.c sfmps_IsEndOfRingBuf
int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos) {
    SfdBufInf *in = sfmps_GetSupSj(hn);

    if (in->data == 0 && (in->xsize != 0 || in->p0 != 0)) {
        return 0;
    }
    return pos == (unsigned char *)in->buf + in->size;
}

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);

int sfmps_PutPes(SfdPly *hn, unsigned char *data, int len, int *used, int *result);


/* Puts data into a ring and, when it went in, runs the callback. */
// src: DW4 src/cri/sfmps.c sfmps_PutAndNotify
int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len) {
    int ret = sfmps_CopySj(sj, data, len);

    if (ret == 1 && cb != 0) {
        cb(obj, arg);
    }
    return ret;
}

int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, long pts);

int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, long pts);


/* Whether a packet split across a pack may be passed on as it is. */
// src: DW4 src/cri/sfmps.c sfmps_AutoVchPlay
int sfmps_AutoVchPlay(SfdPly *hn, int dflt) {
    int mode = SFSET_GetCond(hn, SFD_COND_DEMUX_SPLIT);
    int audio;
    int video;

    if (mode == 1) {
        return dflt;
    }
    if (mode < 2) {
        return dflt;
    }
    if (mode == 2) {
        sfmps_GetStmNum(hn, &audio, &video);
        return video >= 2 ? mode : dflt;
    }
    return dflt;
}


/* The packet handler for private stream 2: a CRI header is taken in, the rest is user data. */
// src: DW4 src/cri/sfmps.c sfmps_CopyPrvate
int sfmps_CopyPrvate(SfdPly *hn, int id, unsigned char *data, int len) {
    int found;

    if (SFHDS_SetHdr(hn, id, data, len, &found) != 0) {
        sfmps_SetCustomPketLen(hn);
        if (found != 0) {
            sfmps_PutUoch(hn, 0, data - 18, len + 18);
        }
        return 1;
    }
    return sfmps_PutUoch(hn, id, data, len);
}

int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);


/* Writes data into a ring in up to two pieces when it has room for all of it. */
// src: DW4 src/cri/sfmps.c sfmps_CopySj
int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len) {
    int n;

    if (sj->vtbl->getNumData(sj, 0) < len) {
        return 0;
    }
    n = sfmps_ExecCopySj(sj, data, len);
    if (n == 0) {
        return 0;
    }
    len -= n;
    data += n;
    if (len > 0 && sfmps_ExecCopySj(sj, data, len) != len) {
        sfmps_short_writes++;
    }
    return 1;
}


// src: DW4 src/cri/sfmps.c sfmps_ExecCopySj
int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len) {
    SfdSjChunk ck;

    sj->vtbl->getChunk(sj, 0, len, &ck);
    MEM_Copy(ck.data, (char *)data, ck.len);
    sj->vtbl->putChunk(sj, 1, &ck);
    return ck.len;
}


// src: DW4 src/cri/sfmps.c sfmps_CopyPadding
int sfmps_CopyPadding(void) {
    return 1;
}

int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);

void sfmps_SetOutEnd(SfdPly *hn, int value);

int sfmps_GetTermDst(SfdPly *hn);

void sfmps_Concat(SfdPly *hn);

int sfmps_ChkEnd(SfdPly *hn, unsigned char *addr, int len, int total);


/* An end code ends the stream unless the next stream is linked or the supply is still open. */
// src: DW4 src/cri/sfmps.c sfmps_IsEffectiveEndcode
int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind) {
    if (kind != MPS_SC_END) {
        return 0;
    }
    if (SFCON_IsEndcodeSkip(hn) || SFCON_IsSystemEndcodeSkip(hn)) {
        return 0;
    }
    return 1;
}

void sfmps_ChkInEnd(SfdPly *hn, int *done);

void sfmps_ProcPrep(SfdPly *hn);

void sfmps_ChkPrepFlg(SfdPly *hn);

int sfmps_GetPrepDst(SfdPly *hn);

void sfmps_SetPrepDst(SfdPly *hn, int value);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_SetPicRec(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);

void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);

void sfmps_AddTotals(SfdPly *hn, int bytes, int packs);

void SFMPS_Create(SfdPly *hn);

void sfmps_ResetPrm(SfdMpsPrm *prm);

void sfmps_ErrFn(void *hn, int code);

void SFMPS_Destroy(SfdPly *hn);

int sfmps_DestroySub(MpsHn *mps);

int SFMPS_Standby(void);

int SFMPS_Start(void);

int SFMPS_Stop(void);

int SFMPS_Pause(void);

void SFMPS_GetWrite(SfdPly *hn);

void SFMPS_AddWrite(SfdPly *hn);

void SFMPS_GetRead(SfdPly *hn);

void SFMPS_AddRead(SfdPly *hn);

int SFMPS_Seek(SfdPly *hn);

void sfmps_SetCustomPketLen(SfdPly *hn);

int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);

SfdRecSys *sfmps_GetHd(SfdPly *hn);

int SFMPS_GetConcatCnt(void *sfd);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
