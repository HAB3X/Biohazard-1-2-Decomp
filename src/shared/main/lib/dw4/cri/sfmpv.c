// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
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


// src: DW4 src/cri/sfmpv.c SFD_SetMpvPara
void SFD_SetMpvPara(SfdMpvCond *cond) {
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = (char *)(((unsigned int)sfmpv_para.rfb_adr + 0x3F) & ~0x3F);
    sfmpv_para.ta_adr = (char *)(((unsigned int)sfmpv_para.ta_adr + 0x3F) & ~0x3F);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 0x40);
}


// src: DW4 src/cri/sfmpv.c SFD_SetMpvParaTbl
void SFD_SetMpvParaTbl(SfdMpvCond *cond, int *work, int *bufs) {
    int i;
    int count;
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = 0;
    sfmpv_para.ta_adr = 0;
    for (i = 0; i < 2; i++)
        sfmpv_rfb_adr_tbl.w[i] = (work[i] + 63) & ~63;
    count = cond->count;
    for (i = 0; i < 16; i++) {
        if (i < count)
            sfmpv_ta_adr_tbl.w[i] = (bufs[i] + 63) & ~63;
        else
            sfmpv_ta_adr_tbl.w[i] = 0;
    }
}


// src: DW4 src/cri/sfmpv.c SFD_MakeRfbInfo
void SFD_MakeRfbInfo(SfdMpvCond *cond, SfdPlanes *planes) {
    int columns = (cond->rfb_width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    char *base;
    rows = (cond->rfb_height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    base = cond->ta_adr;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}


// src: DW4 src/cri/sfmpv.c SFD_CalcYccPlane
void SFD_CalcYccPlane(char *base, int width, int height, SfdPlanes *planes) {
    int columns = (width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    rows = (height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}

void SFD_SetMpvCond(void *sfd, int mode, int value);

int SFMPV_SaveCond(void *sfd, int *values, unsigned int size);

void SFMPV_RestoreCond(void *sfd, int *values, int count);


// src: DW4 src/cri/sfmpv.c SFD_GetNumFrm
int SFD_GetNumFrm(void *sfd, int *out) {
    SfdPly *player = sfd;
    *out = 0;
    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000182);
    }
    *out = SFMPVF_GetNumFrm(player);
    return 0;
}

int SFD_SetVideoUsrSj(SfdPly *player, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj);

void SFD_SetPicUsrBuf(void *sfd, char *base, int count, int size);

int sfmpv_SetPicUsrBuf(SfdPly *player, char *base, int count, int size);


// src: DW4 src/cri/sfmpv.c SFMPV_Init
int SFMPV_Init(void) {
    int result;
    SFMPVP_Init();
    if (sfmpv_ChkFatal() != 0) {
        /* The EE short-loop workaround pads this empty loop with nops. */
        for (;;) {
        }
    }
    result = MPV_Init(8, sfmpv_work);
    if (result != 0) {
        return sfd_ReportError(0, (result == (int)0xFF03FF05) ? 0xFF000F13 : 0xFF000F01);
    }
    memset(&sfmpv_para, 0, 36);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 64);
    sfmpv_discard_wsiz = 0;
    return 0;
}


// src: DW4 src/cri/sfmpv.c sfmpv_ChkFatal
int sfmpv_ChkFatal(void) {
    return 0;
}


// src: DW4 src/cri/sfmpv.c SFMPV_Finish
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}


// src: DW4 src/cri/sfmpv.c SFMPV_ExecServer
void SFMPV_ExecServer(SfdPly *player) {
    sfmpv_ExecServerSub(player);
}

int sfmpv_ExecServerSub(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_SetCondY16
void sfmpv_SetCondY16(SfdPly *player) {
    int value;
    int mode;
    if (SFSET_GetCond(player, 28) == 0) {
        return;
    }
    value = SFHDS_GetColType(player);
    if (value == 0) {
        mode = 1;
    } else if (value > 0) {
        mode = 0;
    } else if (value == -1) {
        return;
    } else {
        mode = 0;
    }
    SFD_SetMpvCond(player, 5, mode);
}

void sfmpv_DecUsrHdr(SfdPly *player);

int sfmpv_GetTermDst(SfdPly *player);

void sfmpv_ChkPrepFlg(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepEnd
int sfmpv_IsPrepEnd(SfdPly *player) {
    if ((SFMPVF_IsTermDec(player) != 0) || ((sfmpv_IsPrepFrmEnough(player) != 0) && (sfmpv_IsVbvEnough(player) != 0))) {
        return 1;
    }
    return 0;
}

int sfmpv_IsPrepFrmEnough(SfdPly *player);

int sfmpv_IsVbvEnough(SfdPly *player);

void sfmpv_FixedStartTtu(SfdPly *player);

void sfmpv_ChkTermFlg(SfdPly *player);

void sfmpv_SetTermDst(SfdPly *player, int value);

int sfmpv_DecodeSomePic(SfdPly *player);

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);

int sfmpv_NeedSafeDlmRefresh(SfdBufStat *ring, SfdDelim code, char *dlm);


// src: DW4 src/cri/sfmpv.c sfmpv_CalcDistance
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr) {
    int offset;
    if (addr >= ring->ck0.data && addr < ring->ck0.data + ring->ck0.len) {
        offset = addr - ring->ck0.data;
    } else if (addr >= ring->ck1.data && addr < ring->ck1.data + ring->ck1.len) {
        offset = addr - ring->ck1.data + ring->ck0.len;
    } else {
        offset = 0;
    }
    return offset;
}

int sfmpv_CheckViBufSiz(SfdPly *player);


/* Searches the readable data of the ring (two chunks) for a start code in `mask`, including one that
 * straddles the wrap; returns its address and its kind in *code, or 0. */
// src: DW4 src/cri/sfmpv.c sfmpv_SearchDelim
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    p = MPV_SearchDelim(ring->ck0.data, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    if (ring->ck1.len == 0) {
        return 0;
    }
    n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
    n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
    memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
    memcpy(tmp + n1, ring->ck1.data, n2);
    for (i = 0; i < n1 + n2 - 3; i++) {
        c = MPV_CheckDelim(&tmp[i]);
        if (c & mask) {
            *code = c;
            return ring->ck0.data + ring->ck0.len - n1 + i;
        }
    }
    p = MPV_SearchDelim(ring->ck1.data, ring->ck1.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}


/* The same search backwards from the end of the readable data. */
// src: DW4 src/cri/sfmpv.c sfmpv_BsearchDelim
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    if (ring->ck1.len != 0) {
        p = MPV_BsearchDelim(ring->ck1.data + ring->ck1.len, ring->ck1.len, mask);
        if (p != 0) {
            *code = MPV_CheckDelim(p);
            return p;
        }
        n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
        n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
        memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
        memcpy(tmp + n1, ring->ck1.data, n2);
        for (i = 0; i < n1 + n2 - 3; i++) {
            c = MPV_CheckDelim(&tmp[i]);
            if (c & mask) {
                *code = c;
                return ring->ck0.data + ring->ck0.len - n1 + i;
            }
        }
    }
    p = MPV_BsearchDelim(ring->ck0.data + ring->ck0.len, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);

void sfmpv_PeekChnk(SfdPly *player, SfdSjChunk *out);

void sfmpv_FixedForSeek(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_Concat
int sfmpv_Concat(SfdPly *player, SfdSj *stream) {
    if (sfmpv_ConcatSub(player) == -1) {
        return -1;
    }
    sfmpv_DiscardSec(player, stream);
    return 0;
}

int sfmpv_ConcatSub(SfdPly *player);

int sfmpv_CalcVideoTotTime(SfdPly *player);

int sfmpv_CalcAudioTotTime(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_DiscardSec
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream) {
    SfdSjChunk ck;
    for (;;) {
        stream->vtbl->getChunk(stream, 1, 4, &ck);
        if (ck.len != 4 || MPV_CheckDelim((const unsigned char *)ck.data) != 128) {
            break;
        }
        stream->vtbl->putChunk(stream, 0, &ck);
        sfmpv_AddRtotSj(player, 4);
    }
    stream->vtbl->ungetChunk(stream, 1, &ck);
}

void sfmpv_AddRtotSj(SfdPly *player, int amount);


// src: DW4 src/cri/sfmpv.c sfmpv_IsTerm
int sfmpv_IsTerm(SfdPly *player, int level, int kind) {
    if (kind == 128) {
        return 1;
    }
    if (level < 5 && sfmpv_GetTermSrc(player) == 1) {
        return 1;
    }
    return 0;
}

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


// src: DW4 src/cri/sfmpv.c sfmpv_SetMvInf
void sfmpv_SetMvInf(SfdMvInf *geom, int pts, M2vPicAtr *pic, int x) {
    /* matching construct: statement-order sweep — pic->frame_rate_code is read before the copies */
    int fifth = pic->frame_rate_code;
    geom->width = pic->horizontal_size;
    geom->height = pic->vertical_size;
    geom->mbWidth = pic->mb_width;
    geom->mbHeight = pic->mb_height;
    geom->frameRate = fifth;
    geom->bitRate = pts;
    geom->vbvSize = x;
}

int sfmpv_ChkBufSiz(SfdPly *player, SfdMvInf *geom);

int sfmpv_IsConcatTimeFix(SfdPly *player);

int sfmpv_IsSkip(SfdPly *player, SfdSjChunk *chunk);

int sfmpv_IsDefect(SfdPly *player, int kind);

void sfmpv_UpdateDefect(SfdPly *player, M2vPicAtr *pic, int kind);

int sfmpv_IsSeekSkip(SfdPly *player);

int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);

int sfmpv_IsEmptySkip(SfdPly *player, unsigned int type, SfdSjChunk *chunk);

int sfmpv_IsLate(SfdPly *player, unsigned int type);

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


// src: DW4 src/cri/sfmpv.c sfmpv_PeekPicUsr
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size) {
    SfdSjChunk chunk;
    char *seq;
    char *pic;
    char *ext;
    int rest;

    *kind = 0;
    *data = 0;
    *size = 0;
    source->vtbl->getChunk(source, 1, 0x7FFFFFFF, &chunk);
    seq = MPV_SearchDelim(chunk.data, chunk.len, 204);
    if (seq == 0) {
        sfmpv_picusr_errcnt++;
    } else {
        if ((MPV_CheckDelim(seq) & 4) != 0) {
            if (chunk.len < seq - chunk.data + 6) {
                sfmpv_picusr_errcnt++;
            } else {
                *kind = sfmpv_ptype_tbl[(seq[5] >> 3) & 7];
                if (*kind == 3) {
                    rest = chunk.data - seq + chunk.len;
                    pic = MPV_SearchDelim(seq, rest, 34);
                    if (pic != 0 && (MPV_CheckDelim(pic) & 0x20) != 0) {
                        ext = MPV_SearchDelim(seq, rest, 2);
                        if (ext == 0) {
                            sfmpv_picusr_errcnt++;
                        } else {
                            *data = pic;
                            *size = ext - pic;
                        }
                    }
                }
            }
        }
    }
    source->vtbl->ungetChunk(source, 1, &chunk);
}


// src: DW4 src/cri/sfmpv.c sfmpv_CopyPicUsr
void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src) {
    memcpy(dst->data, src->data, src->len);
    dst->len = src->len;
}

int sfmpv_GoDdelim(SfdPly *player, SfdSj *sj, int mask);

#define EMPTY_MACRO() do { } while (0)
void sfmpv_RingAddRead(SfdPly *player, int n);

void sfmpv_UpdateFlowCnt(SfdPly *player);

int SFMPV_Create(SfdPly *player);

int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);


// src: DW4 src/cri/sfmpv.c sfmpv_CheckMpvPara
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned)(sfmpv_para.count - 1) >= 16) {
fail:
        return -1;
    }
    if (sfmpv_para.rfb_adr == 0 || sfmpv_para.ta_adr == 0) {
        for (i = 0; i < 2; i++) {
            if (sfmpv_rfb_adr_tbl.w[i] == 0) goto fail;
        }
        for (i = 0; i < sfmpv_para.count; i++) {
            if (sfmpv_ta_adr_tbl.w[i] == 0) goto fail;
        }
    }
    return 0;
}

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

void sfmpv_InitPicAtr(M2vPicAtr *info);


// src: DW4 src/cri/sfmpv.c sfmpv_InitPicUsr
void sfmpv_InitPicUsr(SfdBufPool *pool) {
    int i;
    pool->base = 0;
    pool->count = 0;
    pool->size = 0;
    pool->slot[0].data = 0;
    pool->slot[0].len = 0;
    pool->slot[1].data = 0;
    pool->slot[1].len = 0;
    for (i = 0; i < 16; i++) {
        pool->slot[i + 2].data = 0;
        pool->slot[i + 2].len = 0;
    }
}

void sfmpv_ErrFn(SfdPly *player, int code);

int SFMPV_Destroy(SfdPly *player);


// src: DW4 src/cri/sfmpv.c sfmpv_DestroySub
int sfmpv_DestroySub(void *handle) {
    return MPV_Destroy(handle);
}


// src: DW4 src/cri/sfmpv.c SFMPV_Standby
int SFMPV_Standby(void) {
    return 0;
}

int SFMPV_Start(void);

int SFMPV_Stop(void);

int SFMPV_Pause(void);


// src: DW4 src/cri/sfmpv.c SFMPV_GetWrite
void SFMPV_GetWrite(SfdPly *player) {
    sfd_ReportError(player, 0xFF000F0D);
}


// src: DW4 src/cri/sfmpv.c SFMPV_AddWrite
void SFMPV_AddWrite(SfdPly *player) {
    sfd_ReportError(player, 0xFF000F0D);
}

int SFMPV_GetRead(SfdPly *player, SfdFrameInfo **out);

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

void sfmpv_SetFrmInf(SfdPly *player, SfdSlot *slot, SfdFrameInfo **out);


// src: DW4 src/cri/sfmpv.c SFMPV_AddRead
int SFMPV_AddRead(SfdPly *player, char *body) {
    char guard[16];
    int result;
    sfd_Lock(guard);
    result = sfmpv_AddReadSub(player, body);
    sfd_Unlock(guard);
    return result;
}

int sfmpv_AddReadSub(SfdPly *player, char *body);

SfdVfrm *sfmpv_Inf2Vfrm(SfdPly *player, char *body);

int SFMPV_Seek(SfdPly *player);

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

SfdRecVideo *sfmpv_GetHd(SfdPly *player);

void SFD_LockFrm(SfdPly *player, char *body);

void SFD_UnlockFrm(SfdPly *player, char *body);

SfdSlot *SFMPVF_SearchFrmObj(SfdPly *player, char *body);

SfdVfrm *SFMPVF_SearchVfrmData(SfdPly *player, SfdSlot *target);

void SFMPVF_TermDec(SfdPly *player);

int SFMPVF_IsTermDec(SfdPly *player);

SfdMpv *SFMPVF_SetGopStat(SfdPly *player, int value);

int SFMPVF_GetNumFrm(SfdPly *player);

SfdSlot *SFMPVF_AllocFrm(SfdPly *player);


// src: DW4 src/cri/sfmpv.c SFMPVF_FreeFrm
void SFMPVF_FreeFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 0;
    }
}


// src: DW4 src/cri/sfmpv.c SFMPVF_StbyFrm
void SFMPVF_StbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 2;
    }
}


// src: DW4 src/cri/sfmpv.c SFMPVF_RefStbyFrm
void SFMPVF_RefStbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 4;
    }
}


// src: DW4 src/cri/sfmpv.c SFMPVF_EndDrawFrm
void SFMPVF_EndDrawFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 3;
        } else {
            slot->state = 0;
        }
    }
}


// src: DW4 src/cri/sfmpv.c SFMPVF_EndRefFrm
void SFMPVF_EndRefFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 2;
        } else {
            slot->state = 0;
        }
    }
}

SfdSlot *SFMPVF_HoldFrm(SfdPly *player, int *out);

void SFD_GetNextPicUsr(void *sfd, char **data, int *size);

int SFD_GetNumRemainFrm(void *sfd);

int sfmpvf_GetNumReadyFrm(SfdPly *player);

int SFD_IsNextFrmReady(void *sfd);

SfdSlot *sfmpvf_ReferNextFrmReady(SfdPly *player);

void sfmpvf_SearchStbyFrm(SfdPly *player, SfdSlot **best, SfdSlot **second);

int sfmpvf_IsChkFirst(SfdSlot *a, SfdSlot *b);
