// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"
/* Outbreak's symbols for DW4's two system-header getters: its MPS_GetSysHd is DW4's MPS_GetSysHdOfKind, and its
   MPS_GetLastSysHd is DW4's MPS_GetSysHd */
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out) __asm__("MPS_GetLastSysHd");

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

int SFMPS_Finish(void);

int SFMPS_ExecServer(SfdPly *hn);

int sfmps_ExecServerSub(SfdPly *hn);

void sfmps_SetSysHdFn(SfdPly *hn);

int sfmps_Demux(SfdPly *hn);


// src: DW4 src/cri/sfmps.c sfmps_RingGetRead
int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total) {
    SfdBufStat stat;
    int ret;

    ret = SFBUF_RingGetRead(hn, hn->trn[1].bufIn, &stat);
    if (ret == 0) {
        *len = stat.ck0.len;
        *addr = (unsigned char *)stat.ck0.data;
        *total = stat.ck0.len + stat.ck1.len;
    }
    return ret;
}

int sfmps_RingAddRead(SfdPly *hn, int len);

int sfmps_DemuxChunk(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total);

void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);

int sfmps_IsZero(unsigned char *p, int n);

int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);

SfdBufInf *sfmps_GetSupSj(SfdPly *hn);

int sfmps_PutPes(SfdPly *hn, unsigned char *data, int len, int *used, int *result);

int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, long pts);

int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, long pts);

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);

int sfmps_CopyPrvate(SfdPly *hn, int id, unsigned char *data, int len);


// src: DW4 src/cri/sfmps.c sfmps_PutUoch
int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len) {
    SfdUoch uoch;
    int ret;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;

    if (hn->trn[1].bufOut[SFMPS_OUT_USER] == SFMPS_NO_CH) {
        return 1;
    }
    SFBUF_GetUoch(hn, hn->trn[1].bufOut[SFMPS_OUT_USER], id, &uoch);
    begin = uoch.begin;
    end = uoch.end;
    arg = uoch.arg;
    if (uoch.sj == 0) {
        return 1;
    }
    ret = sfmps_CopySj(uoch.sj, data, len);
    if (ret == 1) {
        if (begin != 0) {
            begin(hn, id);
        }
        if (end != 0) {
            end(arg, id);
        }
    }
    return ret;
}

int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);

int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len);

int sfmps_CopyPadding(void);

int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);

void sfmps_SetOutEnd(SfdPly *hn, int value);


// src: DW4 src/cri/sfmps.c sfmps_GetTermDst
int sfmps_GetTermDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetTermFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetTermFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetTermFlg(hn, mps->bufOut[2]);
    return a & b & c;
}

void sfmps_Concat(SfdPly *hn);

int sfmps_ChkEnd(SfdPly *hn, unsigned char *addr, int len, int total);

int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind);

void sfmps_ChkInEnd(SfdPly *hn, int *done);

void sfmps_ProcPrep(SfdPly *hn);


// src: DW4 src/cri/sfmps.c sfmps_ChkPrepFlg
void sfmps_ChkPrepFlg(SfdPly *hn) {
    int in;

    if (sfmps_GetPrepDst(hn) != 1) {
        in = hn->trn[1].bufIn;
        if (SFBUF_GetPrepFlg(hn, in) == 1 && sfmps_IsPrepEnd(hn, in) != 0) {
            sfmps_SetPrepDst(hn, 1);
        }
    }
}


// src: DW4 src/cri/sfmps.c sfmps_GetPrepDst
int sfmps_GetPrepDst(SfdPly *hn) {
    SfdTrnSlot *mps = &hn->trn[1];
    int a;
    int b;
    int c;

    a = SFBUF_GetPrepFlg(hn, mps->bufOut[1]);
    b = SFBUF_GetPrepFlg(hn, mps->bufOut[0]);
    c = SFBUF_GetPrepFlg(hn, mps->bufOut[2]);
    return a | b | c;
}


// src: DW4 src/cri/sfmps.c sfmps_SetPrepDst
void sfmps_SetPrepDst(SfdPly *hn, int value) {
    SfdTrnSlot *mps = &hn->trn[1];

    SFBUF_SetPrepFlg(hn, mps->bufOut[1], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[0], value);
    SFBUF_SetPrepFlg(hn, mps->bufOut[2], value);
}

void sfmps_AdjustAvPlay(SfdPly *hn);


/* The largest audio and video bounds over the three kinds of system header seen so far. */
// src: DW4 src/cri/sfmps.c sfmps_GetStmNum
void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video) {
    MpsSysHd hd;
    int i = 0;
    int maxAudio = 0;
    int maxVideo = 0;
    SfdMpsPrm *prm = hn->trn[1].hn.mps;
    MpsHn *mps = prm->mps;

    do {
        MPS_GetSysHdOfKind(mps, &hd, i++);
        if (hd.audioBound >= maxAudio) {
            maxAudio = hd.audioBound;
        }
        if (hd.videoBound >= maxVideo) {
            maxVideo = hd.videoBound;
        }
    } while (i < 3);
    prm->videoBound = maxVideo;
    prm->audioBound = maxAudio;
    *audio = maxAudio;
    *video = prm->videoBound;
}

void sfmps_SetMvInf(SfdPly *hn);

void sfmps_SetPicRec(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);


/* Keeps a picture's user text (the first or the second of the system header's two) in the record. */
// src: DW4 src/cri/sfmps.c sfmps_SetMpsRaw
void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len) {
    SfdRecSys *rec;
    SfdSysHd *txt;
    char *dst;
    MpsSysHd sys;
    int n;

    rec = sfmps_GetHd(hn);
    if (rec == 0 || rec->valid != 0) {
        return;
    }
    MPS_GetSysHd(mps, &sys);
    n = len > 176 ? 176 : len;
    txt = &rec->syshd;
    if (sys.videoBound > 0) {
        txt->len[0] = n;
        dst = txt->data[0];
    } else if (sys.audioBound > 0) {
        txt->len[1] = n;
        dst = txt->data[1];
    } else {
        return;
    }
    MEM_Copy(dst, (char *)data, n);
}

void sfmps_AddTotals(SfdPly *hn, int bytes, int packs);

void SFMPS_Create(SfdPly *hn);

void sfmps_ResetPrm(SfdMpsPrm *prm);

void sfmps_ErrFn(void *hn, int code);


// src: DW4 src/cri/sfmps.c SFMPS_Destroy
void SFMPS_Destroy(SfdPly *hn) {
    if (sfmps_DestroySub(hn->trn[1].hn.mps->mps) != 0) {
        sfd_ReportError(hn, 0xFF000D0A);
    }
}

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


/* Decodes the two user texts of a picture record with the handle's demultiplexer. */
// src: DW4 src/cri/sfmps.c sfmps_ReprocessHdr
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec) {
    int consumed;
    int flags;
    SfdSysHd *txt = &rec->syshd;
    MpsHn *mps = prm->mps;
    int r0 = MPS_DecodeChunk(mps, (unsigned char *)txt->data[0], txt->len[0], &consumed, &flags);
    int r1 = MPS_DecodeChunk(mps, (unsigned char *)txt->data[1], txt->len[1], &consumed, &flags);

    if (r0 != 0 || r1 != 0) {
        return sfd_ReportError(hn, 0xFF000D0D);
    }
    return r1;
}

SfdRecSys *sfmps_GetHd(SfdPly *hn);

int SFMPS_GetConcatCnt(void *sfd);

// src: DW4 src/cri/sfmps.c sfmps_IsPrepEnd
int sfmps_IsPrepEnd(SfdPly *hn, int ch) {
    int *cond = hn->cond;
    SfdBufInf *in = sfmps_GetSupSj(hn);
    int size = hn->cre.bufSize[0];
    int need = cond[22];
    int prep;
    if (size <= 0) size = in->size;
    if (size <= 0) size = need;
    prep = (size < need) ? size : need;
    if (SFBUF_GetWTot(hn, 0) >= prep) return 1;
    return 0;
}
