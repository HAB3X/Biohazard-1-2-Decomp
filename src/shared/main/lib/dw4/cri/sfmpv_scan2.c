// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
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

void SFD_SetMpvCond(void *sfd, int mode, int value);

int SFMPV_SaveCond(void *sfd, int *values, unsigned int size);

void SFMPV_RestoreCond(void *sfd, int *values, int count);

int SFD_GetNumFrm(void *sfd, int *out);

int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj);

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

void sfmpv_ChkPrepFlg(SfdPly *player);

int sfmpv_IsPrepEnd(SfdPly *player);

int sfmpv_IsPrepFrmEnough(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_IsVbvEnough
int sfmpv_IsVbvEnough(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *handle = mpv->handle;
    SfdHdrInf *hdr = &player->hdr;
    int value;
    int idx;
    if (sfmpv_GetTermSrc(player) == 1)
        return 1;
    if (hdr->valid != 0 && hdr->video.flag0 == 0)
        return 1;
    MPV_GetBitRate(handle, &value);
    if (value == 0x3FFFF)
        return 1;
    if (SFBUF_GetWTot(player, 1) >= mpv->limit)
        return 1;
    idx = SFTRN_IsSetup(player, 1) == 0;
    if (SFBUF_GetWTot(player, idx) < SFBUF_GetRingBufSiz(player, idx))
        return 0;
    return 1;
}


// src: DW4 src/cri/sfmpv.c sfmpv_FixedStartTtu
void sfmpv_FixedStartTtu(SfdPly *player) {
    SfdTimeRec *stamp = &player->tim.vofst;
    if (stamp->time != 0x7FFFFFFF) {
        stamp->valid = 1;
    }
}

void sfmpv_ChkTermFlg(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_SetTermDst
void sfmpv_SetTermDst(SfdPly *player, int value) {
    SFBUF_SetTermFlg(player, player->trn[2].bufOut[0], value);
}

int sfmpv_DecodeSomePic(SfdPly *player);

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);

int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);

int sfmpv_CalcDistance(SfdBufStat *ring, char *addr);

int sfmpv_CheckViBufSiz(SfdPly *player);

char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);

char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code);

int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);

void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out);


// src: DW4 src/cri/sfmpv.c sfmpv_FixedForSeek
void sfmpv_FixedForSeek(SfdPly *player) {
    SfdTimeRec *stamp = &player->tim.tot;
    SfdTrnSlot *streams = &player->trn[2];
    int index = streams->bufIn;
    if (streams->readTot < 0) streams->readTot = SFBUF_GetRTot(player, index) + 4;
    if (stamp->time < 0) *stamp = player->tim.best;
}

int sfmpv_Concat(SfdPly *player, SfdSj *stream);

int sfmpv_ConcatSub(SfdPly *player);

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


// src: DW4 src/cri/sfmpv.c sfmpv_FirstPicAtr
int sfmpv_FirstPicAtr(SfdPly *player, void *sj, M2vPicAtr *pic, SfdSjChunk *chunk) {
    SfdMvInf *geom = &player->mvInf;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int pts;
    int x, y, z;
    int n;
    if (geom->bitRate != 0)
        return 0;
    if (MPV_GetBitRate(sj, &pts) != 0)
        return sfd_ReportError(player, 0xFF000F16);
    MPV_GetVbvBufSiz(sj, &x, &y, &z);
    if (SFSET_GetCond(player, 60) == 0)
        mpv->limit = 0;
    else {
        n = SFBUF_GetRingBufSiz(player, 1);
        if (z == -1)
            z = x;
        mpv->limit = z < n ? z : n;
    }
    sfmpv_SetMpvHd(player, pts, chunk);
    sfmpv_SetMvInf(geom, pts, pic, x);
    return sfmpv_ChkBufSiz(player, geom);
}

void sfmpv_SetMpvHd(SfdPly *player, int pts, SfdSjChunk *chunk);

void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x);


/* The pictures must fit the frame size the decoder was set up for, and its frame buffers must hold a
 * picture: a macroblock takes 1024 bytes as ARGB8888 output (format 2), 384 as YCC 4:2:0. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkBufSiz
int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdMpvCond *cond = &mpv->cond;
    int fmt = player->cre.bufFmt;
    int count = cond->count;
    unsigned int frmsize;
    int buf;
    int i;
    int mbw, mbh;
    int bufmbw, bufmbh;

    if (cond->max_width * cond->max_height < geom->width * geom->height)
        return sfd_ReportError(player, 0xFF000F17);
    mbw = geom->width / 16;
    mbh = geom->height / 16;
    frmsize = (fmt == 2 ? mbw * mbh * 1024 : mbw * mbh * 384) + 64;
    bufmbw = cond->frm_width / 16;
    bufmbh = cond->frm_height / 16;
    if ((fmt == 2 ? bufmbw * bufmbh * 1024 : bufmbw * bufmbh * 384) + 64 < frmsize)
        return sfd_ReportError(player, 0xFF000F18);
    buf = cond->ta_adr;
    if (buf != 0) {
        for (i = 0; i < count; i++) {
            mpv->bufs.w[i] = buf + i * frmsize;
        }
    } else {
        for (i = 0; i < count; i++) {
        }
    }
    mpv->slotCount = count;
    sfmpv_InitFrmObj(mpv->slots, mpv->bufs.w, count);
    return 0;
}


// src: DW4 src/cri/sfmpv.c sfmpv_IsConcatTimeFix
int sfmpv_IsConcatTimeFix(SfdPly *player) {
    return player->tim.tally.total >= 0;
}

int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk);

int sfmpv_IsDefect(SfdPly *player, int kind);

void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind);


// src: DW4 src/cri/sfmpv.c sfmpv_IsSeekSkip
int sfmpv_IsSeekSkip(SfdPly *player) {
    SfdRecSub *link = &player->see.sub;
    SfdTimeRec *cur = &player->tim.cur;
    SfdTimeRec *f280 = &player->tim.vofst;
    if (link->time < 0) {
        return 0;
    }
    if (f280->valid != 0) {
        return 0;
    }
    return UTY_CmpTime(link->time, link->unit, cur->time, cur->unit) == 0;
}

int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);

int sfmpv_IsEmptySkip(SfdPly *player, unsigned int type, SfdSjChunk *chunk);

int sfmpv_IsLate(SfdPly *player, unsigned int type);


// src: DW4 src/cri/sfmpv.c sfmpv_GetDtime
void sfmpv_GetDtime(SfdPly *player, int unused, int *first, int *second) {
    int *pending = player->cond;
    *second = pending[43];
    *first = pending[42];
}

int sfmpv_SkipFrm(SfdPly *player, SfdSj *sj);


// src: DW4 src/cri/sfmpv.c sfmpv_SetSkipTtu
void sfmpv_SetSkipTtu(SfdPly *player) {
    SfdTimeRec *current = &player->tim.cur;
    SfdTimeRec *latest = &player->tim.latest;
    if (current->time < player->tim.vofst.time) {
        *latest = *current;
    }
}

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

int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out);

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);

int SFMPV_AddRead(SfdPly *player, char *body);

int sfmpv_AddReadSub(SfdPly *player, char *body);

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);

int SFMPV_Seek(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_ReprocessShc
int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok) {
    SfdRecVideo *picture;
    SfdSjChunk chunk;
    SfdUserData *user;
    int out[4];
    *ok = 0;
    picture = sfmpv_GetHd(player);
    if (picture == 0)
        return 0;
    if (picture->valid == 0)
        return 0;
    player->tim.state = picture->stamp;
    user = &picture->user;
    chunk.data = user->data;
    chunk.len = user->size;
    if (MPV_DecodePicAtr(mpv->handle, &chunk, out) != 0)
        return sfd_ReportError(player, 0xFF000F1B);
    *ok = 1;
    return 0;
}

SfdRecVideo *sfmpv_GetHd(SfdPly *player);

void SFD_LockFrm(SfdPly *player, char *body);

void SFD_UnlockFrm(SfdPly *player, char *body);


// src: DW4 src/cri/sfmpv.c SFMPVF_SearchFrmObj
SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body) {
    SfdVfrm *record = player->vfrm;
    SfdMpv *mpv = player->trn[2].hn.mpv;
    SfdSlot *slot = mpv->slots;
    int i;
    for (i = 0; i < 16; i++) {
        if ((char *)&record->inf == body) {
            return slot;
        }
        record++;
        slot++;
    }
    return 0;
}


// src: DW4 src/cri/sfmpv.c SFMPVF_SearchVfrmData
SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int i = 0;
    int count = mpv->slotCount;
    SfdSlot *slot = mpv->slots;
    SfdVfrm *record;
    if (count > 0) {
        record = player->vfrm;
        do {
            /* matching construct: hand — the candidate is taken before the
               advance, so the compare sits in the copy's delay slot */
            SfdVfrm *found = record;
            record++;
            if (slot == target) {
                return found;
            }
            i++;
            slot++;
        } while (i < count);
    }
    return 0;
}


// src: DW4 src/cri/sfmpv.c SFMPVF_TermDec
void SFMPVF_TermDec(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->termflg = 1;
}


// src: DW4 src/cri/sfmpv.c SFMPVF_IsTermDec
int SFMPVF_IsTermDec(SfdPly *player) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    return mpv->termflg;
}


// src: DW4 src/cri/sfmpv.c SFMPVF_SetGopStat
SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value) {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    mpv->gopstat = value;
    return mpv;
}


// src: DW4 src/cri/sfmpv.c SFMPVF_GetNumFrm
int SFMPVF_GetNumFrm(SfdPly *player) {
    char guard[16];
    SfdMpv *mpv;
    SfdSlot *slot;
    int count;
    int i;
    int n;
    sfd_Lock(guard);
    mpv = player->trn[2].hn.mpv;
    count = 0;
    slot = mpv->slots;
    n = mpv->slotCount;
    for (i = 0; i < n; i++) {
        if (slot->state == 2 || slot->state == 4) {
            count++;
        }
        slot++;
    }
    if (mpv->termflg == 1 && count == 0) {
        count = -1;
    }
    sfd_Unlock(guard);
    return count;
}

SfdSlot *SFMPVF_AllocFrm(SfdPly *player);

void SFMPVF_FreeFrm(SfdSlot *slot);

void SFMPVF_StbyFrm(SfdSlot *slot);

void SFMPVF_RefStbyFrm(SfdSlot *slot);

void SFMPVF_EndDrawFrm(SfdSlot *slot);

void SFMPVF_EndRefFrm(SfdSlot *slot);


// src: DW4 src/cri/sfmpv.c SFMPVF_HoldFrm
SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out) {
    int c;
    SfdSlot *best = 0;
    int n = 0;
    SfdMpv *mpv;
    SfdSlot *slot;
    int i, cnt;
    sfd_Lock(&c);
    mpv = player->trn[2].hn.mpv;
    cnt = mpv->slotCount;
    slot = mpv->slots;
    *out = 0;
    for (i = 0; i < cnt; i++, slot++) {
        if (slot->state == 2 || slot->state == 4) {
            if (sfmpvf_IsChkFirst(best, slot) != 0) best = slot;
            n++;
        }
    }
    if (n == 1 && mpv->termflg != 0) *out = n;
    sfd_Unlock(&c);
    return best;
}

void SFD_GetNextPicUsr(void *sfd, char **data, int *size);

int SFD_GetNumRemainFrm(void *sfd);

int sfmpvf_GetNumReadyFrm(SfdPly *player);

int SFD_IsNextFrmReady(void *sfd);

SfdSlot *sfmpvf_ReferNextFrmReady(SfdPly *player);

void sfmpvf_SearchStbyFrm(SfdPly *player, SfdSlot **best, SfdSlot **second);


// src: DW4 src/cri/sfmpv.c sfmpvf_IsChkFirst
int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b) {
    int result;
    result = 1;
    if (a != 0) {
        result = a->ftime > b->ftime;
    }
    return result;
}
