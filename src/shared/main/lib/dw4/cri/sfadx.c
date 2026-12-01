// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/math.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sfdply.h"

extern int sfadxt_stat;

extern char sfadx_silent_block[];
extern SfdAdxCfg sfadxt_para;
extern int sfadxt_adxterr;
extern AdxtObj *sfadxt_save_hn;

void SFADXT_SetOutPan(SfdPly *h, int ch, int pan);
int SFADXT_GetOutPan(SfdPly *h, int ch);
void SFADXT_SetOutVol(SfdPly *h, int vol);
int SFADXT_GetOutVol(SfdPly *h);
void SFADXT_SetSpeed(SfdPly *h, int volume);
void sfadxt_HeadDecCallBack(SfdPly *h);
int sfadxt_ExecServerSub(SfdPly *h);
void sfadxt_PrepSupply(SfdPly *h);
int sfadxt_SupplyData(SfdPly *h, int *out);
void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck);
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck);
void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);
void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used);
int sfadxt_AdjDiscard(char *records, int length, int *found);
int sfadxt_InsertSilence(SfdPly *h, int nch, int size);
void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used);
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size);
void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used);
int sfadxt_GetNchSfreq(SfdPly *h, int *out12, int *out16);
void sfadxt_ChkPrepFlg(SfdPly *h);
int sfadxt_IsPrepEnd(SfdPly *h);
void sfadxt_ChkTermFlg(SfdPly *h, int flag);
int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);
int sfadxt_RingAddRead(SfdPly *h, int n);
void sfadxt_UpdateFlowCnt(SfdPly *h);
int sfadxt_GetTermSrc(SfdPly *h);
int sfadxt_GetTermDst(SfdPly *h);
void sfadxt_SetTermDst(SfdPly *h, int value);
void sfadxt_SetAdxtHd(SfdPly *h);
int sfadxt_IsEndDecinfo(AdxtObj *adxt);
void sfadxt_SetSvrFreq(SfdPly *h);
int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx);
int SFADXT_Create(SfdPly *h);
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);
AdxtObj *sfadxt_RestoreAdxtHn(void);
void sfadxt_SetTimeFn(SfdPly *h);
int sfadxt_GetTime(void *sfd, int *time, int *unit);
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1);
int sfadxt_DestroySub(AdxtObj *adxt);
int sfadxt_SaveAdxtHn(AdxtObj *adxt);
int SFADXT_Stop(SfdPly *h);
void sfadxt_WaitStart(SfdPly *h, int value);
void sfadxt_DoPause(SfdPly *h, int value);
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);


extern char D_00222278[];
// src: DW4 src/cri/sfadx.c SFADXT_IsHeader
int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize) {
    *headerSize = 288;
    if (length < 288) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    if (header[1] != 0) {
        return 0;
    }
    return strncmp(header + 282, D_00222278 /* "(c)CRI" */, 6) == 0;
}


// src: DW4 src/cri/sfadx.c SFADXT_IsEndcode
int SFADXT_IsEndcode(unsigned char *header, int length, int *headerSize) {
    *headerSize = 18;
    if (length < 18) {
        return 0;
    }
    if (header[0] != 0x80) {
        return 0;
    }
    return header[1] == 1;
}

void SFADXT_SetOutPan(SfdPly *h, int ch, int pan);

int SFADXT_GetOutPan(SfdPly *h, int ch);

void SFADXT_SetOutVol(SfdPly *h, int vol);

int SFADXT_GetOutVol(SfdPly *h);

void SFADXT_SetSpeed(SfdPly *h, int volume);


// src: DW4 src/cri/sfadx.c SFD_SetAdxtPara
void SFD_SetAdxtPara(SfdAdxCfg *cfg) {
    sfadxt_para.bsize = cfg->bsize;
    sfadxt_para.buf = (char *)(((int)cfg->buf + 31) & ~31);
    sfadxt_para.xsize = cfg->xsize;
    sfadxt_para.maxnch = cfg->maxnch;
    sfadxt_para.work = (char *)(((int)cfg->work + 31) & ~31);
    sfadxt_para.rsv = cfg->rsv;
    sfadxt_para.worksize = cfg->worksize;
}


// src: DW4 src/cri/sfadx.c SFADXT_Init
int SFADXT_Init(void) {
    ADXT_Init();
    SFA_Init();
    UTY_MemsetDword(&sfadxt_para, 0, 7);
    return 0;
}


// src: DW4 src/cri/sfadx.c SFADXT_Finish
int SFADXT_Finish(void) {
    SFA_Finish();
    ADXT_Finish();
    return 0;
}

void sfadxt_HeadDecCallBack(SfdPly *h);


// src: DW4 src/cri/sfadx.c SFADXT_ExecServer
void SFADXT_ExecServer(SfdPly *h) {
    sfadxt_ExecServerSub(h);
}

int sfadxt_ExecServerSub(SfdPly *h);

void sfadxt_PrepSupply(SfdPly *h);

int sfadxt_SupplyData(SfdPly *h, int *out);


// src: DW4 src/cri/sfadx.c sfadxt_GetFreeChunk
void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck) {
    sj->vtbl->getChunk(sj, 0, n, ck);
}


// src: DW4 src/cri/sfadx.c sfadxt_PutDataChunk
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck) {
    SfdSjChunk rest;
    if (len == 0) {
        sj->vtbl->ungetChunk(sj, 0, ck);
        return;
    }
    SJ_SplitChunk(ck, len, ck, &rest);
    sj->vtbl->putChunk(sj, 1, ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
}

void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);

void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used);


// src: DW4 src/cri/sfadx.c sfadxt_AdjDiscard
int sfadxt_AdjDiscard(char *records, int length, int *found) {
    int ftrlen;
    int pos;
    *found = 0;
    for (pos = 0; pos < length; pos += 18) {
        if (ADXT_IsEndcode(records, 18, &ftrlen) != 0) {
            *found = 1;
            break;
        }
        records += 18;
    }
    return pos;
}

int sfadxt_InsertSilence(SfdPly *h, int nch, int size);

void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used);


// src: DW4 src/cri/sfadx.c sfadxt_SearchAlign
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size) {
    int ftrlen;
    char *end = buf + size;
    char *base;
    char *p;
    char *bestBase = 0;
    int found = 0;
    /* matching construct: declaration permutation — best declared after found */
    char *best = 0;
    for (base = buf; base < buf + 36; base += 2) {
        found = 0;
        for (p = base; p < end; p += 18) {
            if (*p < 0) {
                found = 1;
                if (ADXT_IsEndcode(p, 18, &ftrlen) != 0 && best < p) {
                    best = p;
                    bestBase = base;
                }
                break;
            }
        }
        if (!found)
            break;
    }
    if (found) {
        if (bestBase == 0) {
            sfd_ReportError(h, 0xFF000C0A);
            return buf;
        }
        base = bestBase;
    }
    return base;
}

void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used);


// src: DW4 src/cri/sfadx.c sfadxt_GetNchSfreq
int sfadxt_GetNchSfreq(SfdPly *h, int *out12, int *out16) {
    SfdRecAudio *info = sfadxt_GetHd(h);
    if (info == 0) {
        return -1;
    }
    *out12 = info->nch;
    *out16 = info->sfreq;
    return 0;
}

void sfadxt_ChkPrepFlg(SfdPly *h);

int sfadxt_IsPrepEnd(SfdPly *h);

void sfadxt_ChkTermFlg(SfdPly *h, int flag);

int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);

int sfadxt_RingAddRead(SfdPly *h, int n);

void sfadxt_UpdateFlowCnt(SfdPly *h);

int sfadxt_GetTermSrc(SfdPly *h);

int sfadxt_GetTermDst(SfdPly *h);

void sfadxt_SetTermDst(SfdPly *h, int value);

void sfadxt_SetAdxtHd(SfdPly *h);


// src: DW4 src/cri/sfadx.c sfadxt_IsEndDecinfo
int sfadxt_IsEndDecinfo(AdxtObj *adxt) {
    if ((unsigned int)ADXT_GetStat(adxt) < 2) {
        return 0;
    }
    return 1;
}

void sfadxt_SetSvrFreq(SfdPly *h);

int SFADXT_Create(SfdPly *h);

int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx);


// src: DW4 src/cri/sfadx.c sfadxt_CreateEx
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg) {
    AdxtObj *adxt;
    AdxtObj *ret;
    if (SFPLY_GetResetFlg() != 1) {
        adxt = ADXT_Create(cfg->maxnch, cfg->work, cfg->worksize);
    } else {
        adxt = sfadxt_RestoreAdxtHn();
    }
    ret = 0;
    if (adxt != 0) {
        ADXT_SetAutoRcvr(adxt, 0);
        ret = adxt;
    }
    return ret;
}


// src: DW4 src/cri/sfadx.c sfadxt_RestoreAdxtHn
AdxtObj *sfadxt_RestoreAdxtHn(void) {
    return sfadxt_save_hn;
}


// src: DW4 src/cri/sfadx.c sfadxt_SetTimeFn
void sfadxt_SetTimeFn(SfdPly *h) {
    SFTIM_SetTimeFn(h, sfadxt_GetTime, 2);
    SFSET_SetCond(h, 15, 2);
}

int sfadxt_GetTime(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sfadx.c sfadxt_GetTimeTst
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1) {
    SfdRatio size;
    SfdRatio extra;
    SfdRatio result;
    int width;
    int height;
    sfadxt_stat = ADXT_GetStat(adxt);
    ADXT_GetTime(adxt, &width, &height);
    size.num = width;
    size.den = height;
    extra.num = UTY_GetTmr();
    extra.den = UTY_GetTmrUnit();
    SFTST_Calc(blk, &size, &extra, &result);
    *out0 = result.num;
    *out1 = result.den;
}

int SFADXT_Destroy(SfdPly *h);


// src: DW4 src/cri/sfadx.c sfadxt_DestroySub
int sfadxt_DestroySub(AdxtObj *adxt) {
    ADXT_Destroy(adxt);
    return 0;
}


// src: DW4 src/cri/sfadx.c sfadxt_SaveAdxtHn
int sfadxt_SaveAdxtHn(AdxtObj *adxt) {
    sfadxt_save_hn = adxt;
    return 0;
}


// src: DW4 src/cri/sfadx.c SFADXT_Standby
int SFADXT_Standby(void) {
    return 0;
}


// src: DW4 src/cri/sfadx.c SFADXT_Start
int SFADXT_Start(SfdPly *h) {
    sfadxt_WaitStart(h, 0);
    return 0;
}

int SFADXT_Stop(SfdPly *h);

int SFADXT_Pause(SfdPly *h, unsigned int mode);

void sfadxt_WaitStart(SfdPly *h, int value);

void sfadxt_DoPause(SfdPly *h, int value);


// src: DW4 src/cri/sfadx.c sfadxt_WtPause
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value) {
    ADXT_Pause(adxt, value);
    SFTST_Pause(blk, value);
}


// src: DW4 src/cri/sfadx.c sfadxt_GetTimeOneFrmAudio
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target) {
    int x;
    int y;
    SFTIM_GetTimeOneFrmVideo(blk, &x, &y);
    *result = UTY_MulDiv(target, x, y);
}


// src: DW4 src/cri/sfadx.c SFADXT_GetWrite
void SFADXT_GetWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}


// src: DW4 src/cri/sfadx.c SFADXT_AddWrite
void SFADXT_AddWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}


// src: DW4 src/cri/sfadx.c SFADXT_GetRead
void SFADXT_GetRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}


// src: DW4 src/cri/sfadx.c SFADXT_AddRead
void SFADXT_AddRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000C03);
}

int SFADXT_Seek(SfdPly *h);

SfdRecAudio *sfadxt_GetHd(SfdPly *h);
