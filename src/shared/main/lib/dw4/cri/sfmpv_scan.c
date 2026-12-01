// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfmpv_Inf2Vfrm sfmpv_GetVfrmDataFromFrmInf
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

typedef enum SfdDelim {
    SFD_DLM_SLICE = 0x02,
    SFD_DLM_PIC = 0x04,
    SFD_DLM_GOP = 0x08,
    SFD_DLM_SEQ = 0x40,
    SFD_DLM_END = 0x80
} SfdDelim;

extern char sfmpv_work[];
extern SfdMpvCond sfmpv_para;
extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;
extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;
extern char *sfmpv_picusr_pbuf;
extern int sfmpv_picusr_bufnum;
extern int sfmpv_picusr_errcnt;
extern int sfmpv_ptype_tbl[];
extern int sfmpv_picusr_buf1siz;
extern int sfmpv_discard_wsiz;
extern int sfmpv_fps_round[];
extern int sfmpv_conv_29_97[];
extern int sfmpv_conv_59_94[];

extern int memcmp(const void *a, const void *b, unsigned int size);

int MEM_Copy(void *dst, void *src, int n);
int MPV_EntryErrFunc(void *handle, void (*callback)(SfdPly *, int), SfdPly *player);
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size);
void sfmpv_InitPicUsr(SfdBufPool *pool);
void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);

int sfmpv_SetPicUsrBuf(SfdPly *player, char *base, int count, int size);
int sfmpv_ChkFatal(void);
int sfmpv_ExecServerSub(SfdPly *player);
void sfmpv_SetCondY16(SfdPly *player);
void sfmpv_DecUsrHdr(SfdPly *player);
int sfmpv_GetTermDst(SfdPly *player);
void sfmpv_ChkPrepFlg(SfdPly *player);
int sfmpv_IsPrepEnd(SfdPly *player);
int sfmpv_IsPrepFrmEnough(SfdPly *player);
int sfmpv_IsVbvEnough(SfdPly *player);
void sfmpv_FixedStartTtu(SfdPly *player);
void sfmpv_ChkTermFlg(SfdPly *player);
void sfmpv_SetTermDst(SfdPly *player, int value);
int sfmpv_DecodeSomePic(SfdPly *player);
int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);
int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);
int sfmpv_ConcatSub(SfdPly *player);
int sfmpv_CalcVideoTotTime(SfdPly *player);
int sfmpv_CalcAudioTotTime(SfdPly *player);
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream);
void sfmpv_AddRtotSj(SfdPly *player, int amount);
int sfmpv_GetTermSrc(SfdPly *player);
int sfmpv_ChkMpvErr(SfdPly *player, int status, int n, int code);
void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, char *pos, long long *time, long long *pts, int newGop);
long long sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop, long long *pts);
long long sfmpv_Nfrm2Pts(int count, int rate);
void sfmpv_SetTcTtu(SfdPly *player, SfdSlot *slot);
void sfmpv_ReadTcode(M2vPicAtr *pic, SfdTimeCode *out);
int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);
void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);
void sfmpv_Pts2Tc(long long pts, int prate, int drop, int tmpref, SfdTimeCode *tc);
void sfmpv_NextTc(SfdTimeCode *src, SfdTimeCode *dst);
void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);
void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);
int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom);
int sfmpv_IsDefect(SfdPly *player, int kind);
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);
void sfmpv_SetSkipTtu(SfdPly *player);
int sfmpv_IsSeekSkip(SfdPly *player);
int sfmpv_IsEmptySkip(SfdPly *player, unsigned int type, SfdSjChunk *chunk);
int sfmpv_IsLate(SfdPly *player, unsigned int type);
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);
void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind);
void sfmpv_SetFrmTime(SfdPly *player, SfdSlot *slot);
void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src);
void sfmpv_RingAddRead(SfdPly *player, int n);
int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);
int sfmpv_CheckMpvPara(void);
void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);
void sfmpv_InitPicAtr(M2vPicAtr *info);
void sfmpv_ErrFn(SfdPly *player, int code);
int sfmpv_DestroySub(void *handle);
int sfmpv_AddReadSub(SfdPly *player, char *body);
SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);
int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);
SfdRecVideo *sfmpv_GetHd(SfdPly *player);
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);
int SFMPVF_IsTermDec(SfdPly *player);
int SFMPVF_GetNumFrm(SfdPly *player);
void SFMPVF_EndDrawFrm(SfdSlot *slot);
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);
SfdSlot *SFMPVF_AllocFrm(SfdPly *player);
void SFMPVF_EndRefFrm(SfdSlot *slot);
int sfmpvf_GetNumReadyFrm(SfdPly *player);
SfdSlot *sfmpvf_ReferNextFrmReady(SfdPly *player);
void sfmpvf_SearchStbyFrm(SfdPly *player, SfdSlot **best, SfdSlot **second);
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);
void sfmpv_UpdateFlowCnt(SfdPly *player);
int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr);
int sfmpv_CheckViBufSiz(SfdPly *player);
void SFMPVF_TermDec(SfdPly *player);
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out);
void sfmpv_FixedForSeek(SfdPly *player);
int sfmpv_Concat(SfdPly *player, SfdSj *stream);
int sfmpv_IsTerm(SfdPly *player, int level, int kind);
int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk);
int sfmpv_SkipFrm(SfdPly *player, SfdSj *sj);
int sfmpv_DecodePicAtr(SfdPly *player, SfdSjChunk *chunk, SfdSj *sj, int code, int *result);
int sfmpv_DecodeFrm(SfdPly *player, SfdSj *sj);
int sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask);
void sfmpv_CalcRepeatField(SfdPly *player, M2vPicAtr *pic, int newGop);
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);
void sfmpv_SetHeadTtu(SfdPly *player, M2vPicAtr *pic);
void sfmpv_SetDecTtu(SfdPly *player, M2vPicAtr *pic);
int sfmpv_SetFrmPara(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **out);
void sfmpv_GetRefErrCnt(SfdPly *player, SfdMpv *mpv, int *errcnt, int *rcvcnt);
void sfmpv_SetStartTtu(SfdPly *player);
void sfmpv_SetFrmTtu(SfdPly *player, SfdSlot *slot);
void sfmpv_SetFrmPicUsr(SfdPly *player, SfdSlot *slot, void *source);
void SFMPVF_FreeFrm(SfdSlot *slot);
void SFMPVF_StbyFrm(SfdSlot *slot);
void SFMPVF_RefStbyFrm(SfdSlot *slot);

void SFD_SetMpvPara(SfdMpvCond *cond);

void SFD_SetMpvParaTbl(SfdMpvCond *cond, int *work, int *bufs);

void SFD_MakeRfbInfo(SfdMpvCond *cond, SfdPlanes *planes);

void SFD_CalcYccPlane(char *base, int width, int height, SfdPlanes *planes);


// src: DW4 src/cri/sfmpv.c SFD_SetMpvCond
void SFD_SetMpvCond(void *sfd, int mode, int value) {
    SfdPly *player = sfd;
    void *h = 0;
    if (player != 0) {
        SfdMpv *mpv;
        if (SFLIB_CheckHn(player) != 0) {
            sfd_ReportError(0, 0xff000181);
            return;
        }
        mpv = player->trn[2].hn.mpv;
        h = mpv->handle;
    }
    if (MPV_SetCond(h, mode, mode != 5 ? value : 0) != 0) {
        sfd_ReportError(player, 0xff000f12);
        return;
    }
}

int SFMPV_SaveCond(void *sfd, int *values, unsigned int size);

void SFMPV_RestoreCond(void *sfd, int *values, int count);

int SFD_GetNumFrm(void *sfd, int *out);


// src: DW4 src/cri/sfmpv.c SFD_SetVideoUsrSj
int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    SfdMpv *mpv;
    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000184);
    }
    mpv = player->trn[2].hn.mpv;
    MPV_SetUsrSj(mpv->handle, index, sj, fn, obj);
    return 0;
}

void SFD_SetPicUsrBuf(void *sfd, char *base, int count, int size);

int sfmpv_SetPicUsrBuf(SfdPly *player, char *base, int count, int size);

int SFMPV_Init(void);

int sfmpv_ChkFatal(void);

int SFMPV_Finish(void);

void SFMPV_ExecServer(SfdPly *player);

int sfmpv_ExecServerSub(SfdPly *player);

void sfmpv_SetCondY16(SfdPly *player);

void sfmpv_DecUsrHdr(SfdPly *player);

int sfmpv_GetTermDst(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_ChkPrepFlg
void sfmpv_ChkPrepFlg(SfdPly *player) {
    SfdTrnSlot *streams = &player->trn[2];
    int target = streams->bufOut[0];
    int source = streams->bufIn;
    if (SFBUF_GetPrepFlg(player, target) != 1 && SFBUF_GetPrepFlg(player, source) == 1 && sfmpv_IsPrepEnd(player) != 0) {
        SFBUF_SetPrepFlg(player, target, 1);
        sfmpv_FixedStartTtu(player);
    }
}

int sfmpv_IsPrepEnd(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepFrmEnough
int sfmpv_IsPrepFrmEnough(SfdPly *player) {
    int limit = player->cond[23];
    int size = player->cre.nfrm;
    if (limit == -1) {
        limit = size;
    }
    if (size < limit) {
        limit = size;
    }
    if (SFMPVF_GetNumFrm(player) < limit) {
        return 0;
    }
    return 1;
}

int sfmpv_IsVbvEnough(SfdPly *player);

void sfmpv_FixedStartTtu(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_ChkTermFlg
void sfmpv_ChkTermFlg(SfdPly *player) {
    SfdPlyInf *decode = &player->plyInf;
    int status = SFMPVF_GetNumFrm(player);
    if (status == -1 || (SFMPVF_IsTermDec(player) != 0 && status == 1 && decode->frmOut != 0)) {
        sfmpv_SetTermDst(player, 1);
        if (decode->numTotalDec == 0) {
            SFSET_SetCond(player, 5, 0);
        }
    }
}

void sfmpv_SetTermDst(SfdPly *player, int value);

int sfmpv_DecodeSomePic(SfdPly *player);

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);

int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);

int sfmpv_CalcDistance(SfdBufStat *ring, char *addr);


// src: DW4 src/cri/sfmpv.c sfmpv_CheckViBufSiz
int sfmpv_CheckViBufSiz(SfdPly *player) {
    int index = player->trn[2].bufIn;
    int total = SFBUF_GetRingBufSiz(player, index);
    if (total - SFBUF_RingGetDataSiz(player, index) < player->cre.unit) {
        return sfd_ReportError(player, 0xFF000F1C);
    }
    return 0;
}

char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);

char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);

int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);


// src: DW4 src/cri/sfmpv.c sfmpv_PeekChnk
void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out) {
    SfdBufStat info;
    if (SFBUF_RingGetRead(player, player->trn[2].bufIn, &info) != 0) {
        out->data = 0;
        out->len = 0;
    } else {
        out->data = info.ck0.data;
        out->len = info.ck0.len;
    }
}

void sfmpv_FixedForSeek(SfdPly *player);

int sfmpv_Concat(SfdPly *player, SfdSj *stream);


// src: DW4 src/cri/sfmpv.c sfmpv_ConcatSub
int sfmpv_ConcatSub(SfdPly *player) {
    SfdTim *timer = &player->tim;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int count;
    if (SFSET_GetCond(player, 6) == 0) {
        count = sfmpv_CalcVideoTotTime(player);
    } else {
        count = sfmpv_CalcAudioTotTime(player);
        if (count < 0) {
            return -1;
        }
    }
    if (count > 0) {
        SFCON_UpdateConcatTime(player, count);
        mpv->nconcat++;
        if (SFMPVP_IsSceMpegUsed(player) != 0) {
            timer->concat_frmcnt = SFMPVP_GetFrameCount(player) + 1;
        }
    }
    SFTIM_InitTtu(&timer->state, 0x7FFFFFFF);
    SFTIM_InitTtu(&timer->best, -1);
    mpv->dlmmask = 192;
    return 0;
}

int sfmpv_CalcVideoTotTime(SfdPly *player);

int sfmpv_CalcAudioTotTime(SfdPly *player);

void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream);

void sfmpv_AddRtotSj(SfdPly *player, int amount);

int sfmpv_IsTerm(SfdPly *player, int level, int kind);

int sfmpv_GetTermSrc(SfdPly *player);

int sfmpv_ChkMpvErr(SfdPly *player, int status, int n, int code);

int sfmpv_DecodePicAtr(SfdPly *player, SfdSjChunk *chunk, SfdSj *sj, int code, int *result);

void sfmpv_ReadPtsQue(SfdPly *player, M2vPicAtr *pic, char *pos, long long *time, long long *pts, int newGop);

void sfmpv_InitComplementPts(SfdPtsComp *comp);

long long sfmpv_ComplementPts(SfdTim *timer, SfdPtsComp *comp, M2vPicAtr *pic, SfdItem *entry, int newGop, long long *pts);

long long sfmpv_Nfrm2Pts(int count, int rate);

void sfmpv_CalcRepeatField(SfdPly *player, M2vPicAtr *pic, int newGop);

void sfmpv_SetTcTtu(SfdPly *player, SfdSlot *slot);

void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

void sfmpv_Pts2Tc(long long pts, int prate, int drop, int tmpref, SfdTimeCode *tc);

void sfmpv_NextTc(SfdTimeCode *src, SfdTimeCode *dst);

void sfmpv_SetHeadTtu(SfdPly *player, M2vPicAtr *pic);

void sfmpv_SetDecTtu(SfdPly *player, M2vPicAtr *pic);

void sfmpv_ReadTcode(M2vPicAtr *pic, SfdTimeCode *out);

int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk);

void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);

void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);

int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom);

int sfmpv_IsConcatTimeFix(SfdPly *player);

int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk);


// src: DW4 src/cri/sfmpv.c sfmpv_IsDefect
int sfmpv_IsDefect(SfdPly *player, int kind) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    unsigned int mode = mpv->picstat;
    int result = 0;
    switch (mode) {
    case 4: /* matching construct: manual — explicit empty case shapes the compare tree */
        break;
    case 2:
        if ((unsigned int)(kind - 2) < 2) {
            result = 1;
        }
        break;
    case 3:
        result = kind == mode;
        break;
    }
    return result;
}

void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind);

int sfmpv_IsSeekSkip(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_IsPtypeSkip
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind) {
    int *pending = player->cond;
    int value;
    switch (kind) {
    case 1:
        value = pending[2];
        break;
    case 2:
        value = pending[3];
        break;
    case 3:
        value = pending[4];
        break;
    default:
        return 1;
    }
    return value == 0;
}

int sfmpv_IsEmptySkip(SfdPly *player, unsigned int type, SfdSjChunk *chunk);


/* Whether the picture would be shown late: the timer's skip hook decides when one is set, otherwise
 * its display time against the current time, within the allowed number of skips. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsLate
int sfmpv_IsLate(SfdPly *player, unsigned int type) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdTim *timer = &player->tim;
    SfdTimeRec *cur = &timer->cur;
    SfdTimeRec *ofs = &timer->vofst;
    int time;
    int unit;
    int now;
    int nowUnit;
    int dnum;
    int dden;

    if (ofs->valid == 0) {
        time = 0;
    } else {
        time = cur->time - ofs->time + timer->tally.total;
    }
    unit = cur->unit;
    if (timer->isSkipFn != 0) {
        return timer->isSkipFn(player, type, time, unit);
    }
    if (type == 1) {
        SFTIM_UpdateItime(timer, time);
    }
    if (type == 1 || type == 2) {
        time = SFTIM_GetNextItime(timer, time);
    }
    if (SFTIM_GetSpeed(player) <= 1000 && mpv->nskip >= player->cond[38]) {
        return 0;
    }
    SFTIM_GetTime(player, &now, &nowUnit);
    if (now < 0) {
        return 0;
    }
    sfmpv_GetDtime(player, type, &dnum, &dden);
    time = time - unit * dnum / dden;
    if (UTY_CmpTime(now, nowUnit, time, unit) != 0) {
        return 0;
    }
    mpv->nskip++;
    return 1;
}

void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second);

int sfmpv_SkipFrm(SfdPly *player, SfdSj *sj);

void sfmpv_SetSkipTtu(SfdPly *player);

int sfmpv_DecodeFrm(SfdPly *player, SfdSj *sj);

int sfmpv_SetFrmPara(SfdPly *player, M2vPicAtr *pic, SfdFrmPara *para, SfdSlot **out);

void sfmpv_GetRefErrCnt(SfdPly *player, SfdMpv *mpv, int *errcnt, int *rcvcnt);

void sfmpv_SetStartTtu(SfdPly *player);

void sfmpv_SetFrmTtu(SfdPly *player, SfdSlot *slot);

void sfmpv_SetFrmTime(SfdPly *player, SfdSlot *slot);

void sfmpv_SetFrmPicUsr(SfdPly *player, SfdSlot *slot, void *source);

void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size);

void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src);

int sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask);

#define EMPTY_MACRO() do { } while (0)
void sfmpv_RingAddRead(SfdPly *player, int n);

void sfmpv_UpdateFlowCnt(SfdPly *player);

int SFMPV_Create(SfdPly *player);

int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);

int sfmpv_CheckMpvPara(void);

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

void sfmpv_InitPicAtr(M2vPicAtr *info);

void sfmpv_InitPicUsr(SfdBufPool *pool);

void sfmpv_ErrFn(SfdPly *player, int code);

int SFMPV_Destroy(SfdPly *player);

int sfmpv_DestroySub(void *handle);

int SFMPV_Standby(void);

int SFMPV_Start(void);

int SFMPV_Stop(void);

int SFMPV_Pause(void);

void SFMPV_GetWrite(SfdPly *player);

void SFMPV_AddWrite(SfdPly *player);


// src: DW4 src/cri/sfmpv.c SFMPV_GetRead
int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out) {
    int buf[4];
    SfdTim *timer = &player->tim;
    SfdSlot *slot;
    if (SFMPVF_GetNumFrm(player) == -1) {
        *out = 0;
        return 0;
    }
    slot = SFMPVF_HoldFrm(player, buf);
    if (slot == 0) {
        *out = 0;
        return 0;
    }
    sfmpv_SetFrmInf(player, slot, out);
    timer->base = (*out)->time;
    timer->base_frames = (*out)->unit;
    return 0;
}

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);

int SFMPV_AddRead(SfdPly *player, char *body);


// src: DW4 src/cri/sfmpv.c sfmpv_AddReadSub
int sfmpv_AddReadSub(SfdPly *player, char *body) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdVfrm *record = sfmpv_Inf2Vfrm(player, body);
    SfdSlot *found;
    SfdSlot *current;
    if (record->used != 1) {
        return sfd_ReportError(player, 0xFF000F0E);
    }
    found = SFMPVF_SearchFrmObj(player, body);
    current = mpv->current;
    if (current != found) {
        return sfd_ReportError(player, 0xFF000F0F);
    }
    record->used = 0;
    SFMPVF_EndDrawFrm(current);
    return 0;
}

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);

int SFMPV_Seek(SfdPly *player);

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

SfdRecVideo *sfmpv_GetHd(SfdPly *player);


// src: DW4 src/cri/sfmpv.c SFD_LockFrm
void SFD_LockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000188);
        return;
    }
    slot = SFMPVF_SearchFrmObj(player, body);
    if (slot == 0) {
        sfd_ReportError(player, 0xFF000F30);
    } else {
        slot->refs++;
    }
    player->plyInf.lockCnt++;
}


// src: DW4 src/cri/sfmpv.c SFD_UnlockFrm
void SFD_UnlockFrm(SfdPly *player, char *body) {
    SfdSlot *slot;
    int count;
    if (SFLIB_CheckHn(player) != 0) {
        sfd_ReportError(0, 0xFF000189);
    } else {
        slot = SFMPVF_SearchFrmObj(player, body);
        if (slot == 0) {
            sfd_ReportError(player, 0xFF000F31);
        } else {
            count = slot->refs - 1;
            slot->refs = count < 0 ? 0 : count;
        }
        player->plyInf.lockCnt--;
    }
}

SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

void SFMPVF_TermDec(SfdPly *player);

int SFMPVF_IsTermDec(SfdPly *player);

SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);

int SFMPVF_GetNumFrm(SfdPly *player);

SfdSlot *SFMPVF_AllocFrm(SfdPly *player);

void SFMPVF_FreeFrm(SfdSlot *slot);

void SFMPVF_StbyFrm(SfdSlot *slot);

void SFMPVF_RefStbyFrm(SfdSlot *slot);

void SFMPVF_EndDrawFrm(SfdSlot *slot);

void SFMPVF_EndRefFrm(SfdSlot *slot);

SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

void SFD_GetNextPicUsr(void *sfd, char **data, int *size);

int SFD_GetNumRemainFrm(void *sfd);

int sfmpvf_GetNumReadyFrm(SfdPly *player);

int SFD_IsNextFrmReady(void *sfd);

SfdSlot *sfmpvf_ReferNextFrmReady(SfdPly *player);

void sfmpvf_SearchStbyFrm(SfdPly *player, SfdSlot **best, SfdSlot **second);

int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);
