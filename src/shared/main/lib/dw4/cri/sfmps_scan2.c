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

int sfmps_RingGetRead(SfdPly *hn, unsigned char **addr, int *len, int limit, int *total);

int sfmps_RingAddRead(SfdPly *hn, int len);

int sfmps_DemuxChunk(SfdPly *hn, unsigned char *addr, int len, int *used, int *skip, int total);

void sfmps_SkipNext(SfdPly *hn, unsigned char *buf, int size, int *skip);

int sfmps_IsZero(unsigned char *p, int n);

int sfmps_IsEndOfRingBuf(SfdPly *hn, unsigned char *pos);


// src: DW4 src/cri/sfmps.c sfmps_GetSupSj
SfdBufInf *sfmps_GetSupSj(SfdPly *hn) {
    return &hn->buf[hn->trn[1].bufIn].u.ring.sup;
}
int MPS_GetSysHdOfKind__as_MPS_GetSysHd(MpsHn *mps, MpsSysHd *out, int kind) __asm__("MPS_GetSysHd");

int sfmps_PutPes(SfdPly *hn, unsigned char *data, int len, int *used, int *result);

int sfmps_PutAndNotify(SfdSj *sj, int (*cb)(void *obj, int arg), void *obj, int arg, unsigned char *data, int len);

int sfmps_CopyAudio(SfdPly *hn, int stm, unsigned char *data, int len, long pts);

int sfmps_CopyVideo(SfdPly *hn, int stm, unsigned char *data, int len, long pts);

int sfmps_AutoVchPlay(SfdPly *hn, int dflt);

int sfmps_CopyPrvate(SfdPly *hn, int id, unsigned char *data, int len);

int sfmps_PutUoch(SfdPly *hn, int id, unsigned char *data, int len);

int sfmps_CopySj(SfdSj *sj, unsigned char *data, int len);

int sfmps_ExecCopySj(SfdSj *sj, unsigned char *data, int len);

int sfmps_CopyPadding(void);

int sfmps_PutEs(SfdPly *hn, int ch, unsigned char *data, int len, long pts);

void sfmps_SetOutEnd(SfdPly *hn, int value);

int sfmps_GetTermDst(SfdPly *hn);

void sfmps_Concat(SfdPly *hn);

int sfmps_ChkEnd(SfdPly *hn, unsigned char *addr, int len, int total);

int sfmps_IsEffectiveEndcode(SfdPly *hn, int kind);

void sfmps_ChkInEnd(SfdPly *hn, int *done);

void sfmps_ProcPrep(SfdPly *hn);

void sfmps_ChkPrepFlg(SfdPly *hn);

int sfmps_GetPrepDst(SfdPly *hn);

void sfmps_SetPrepDst(SfdPly *hn, int value);

void sfmps_AdjustAvPlay(SfdPly *hn);

void sfmps_GetStmNum(SfdPly *hn, int *audio, int *video);


// src: DW4 src/cri/sfmps.c sfmps_SetMvInf
void sfmps_SetMvInf(SfdPly *hn) {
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

void sfmps_SetPicRec(SfdPly *hn);

void sfmps_UpdateOther(SfdPly *hn);

void sfmps_SetMpsRaw(SfdPly *hn, MpsHn *mps, unsigned char *data, int len);

void sfmps_AddTotals(SfdPly *hn, int bytes, int packs);

void SFMPS_Create(SfdPly *hn);

void sfmps_ResetPrm(SfdMpsPrm *prm);

void sfmps_ErrFn(void *hn, int code);

void SFMPS_Destroy(SfdPly *hn);

int sfmps_DestroySub(MpsHn *mps);


// src: DW4 src/cri/sfmps.c SFMPS_Standby
int SFMPS_Standby(void) {
    return 0;
}


// src: DW4 src/cri/sfmps.c SFMPS_Start
int SFMPS_Start(void) {
    return 0;
}


// src: DW4 src/cri/sfmps.c SFMPS_Stop
int SFMPS_Stop(void) {
    return 0;
}


// src: DW4 src/cri/sfmps.c SFMPS_Pause
int SFMPS_Pause(void) {
    return 0;
}


// src: DW4 src/cri/sfmps.c SFMPS_GetWrite
void SFMPS_GetWrite(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}


// src: DW4 src/cri/sfmps.c SFMPS_AddWrite
void SFMPS_AddWrite(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}


// src: DW4 src/cri/sfmps.c SFMPS_GetRead
void SFMPS_GetRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}


// src: DW4 src/cri/sfmps.c SFMPS_AddRead
void SFMPS_AddRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000D0B);
}

int SFMPS_Seek(SfdPly *hn);


// src: DW4 src/cri/sfmps.c sfmps_SetCustomPketLen
void sfmps_SetCustomPketLen(SfdPly *hn) {
}

int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);


/* The picture record in the work record, until the stream has delivered its first picture. */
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

int SFMPS_GetConcatCnt(void *sfd);
int sfmps_IsPrepEnd(SfdPly *hn, int ch);
