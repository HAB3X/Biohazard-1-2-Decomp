// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"

#define MWSFD_MALLOC_MAX 32
#define MWSFD_ADDINF_BUF_SIZE 0x20000

typedef struct MwsfdFrmBufs {
    void *frm;  /* the frame pool: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

extern int mwsfd_option;
extern int mpv_frm_buf_num;
extern int mpv_frm_buf_size;
extern void *mpv_frm_buf_table[];
extern MwsfdPlyVtbl mwply_vtbl;

extern char E206011_MwsfdCrePrm_illigal_buffmt[];
extern char E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL[];
extern char E02120501_Internal_Error_mwsfcre_AttachPicUsrBuf[];
extern char E02120502_mwsfcre_AttachPicUsrBuf_usrdatbuf_is_short[];
extern char mwPlyAttachPicUsrBuf_short_msg[];
extern char E20010703B_MWSFCRE_SetSupplySj[];
extern char E20010703E_MWSFCRE_DestroySfd[];
extern char E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed[];
extern char E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed[];
extern char E3012100_M1V_Decode_is_not_support_yet[];
extern char E3012101_Buffer_format_is_invalid[];
extern char E2053003_not_enough_work_sfx_wk[];
extern char E2053004_not_enough_work_ainfsj_buf[];
extern char E2053005_forgot_free[];
extern char E204161_mwPlyGetHdrInf_NULL_pointer[];
extern char E204162_mwPlyGetHdrInf_bufsize_error[];
extern char E2053001_MWSFD_Malloc_cnt_over[];
extern char E2053002_not_enough_work[];
extern char E4041301_not_enough_work[];
extern char E20010703C_mwPlyCreateSofdec_create_error[];
extern char E20010703D_mwPlyCreateSofdec_set_errcb[];
extern char E1122612_mwPlyCreateSofdec_cprm_is_NULL[];
extern char E4061801_mwPlyCreateSofdec_Number_of_MWPLY_handles[];
extern char E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free[];
extern char E2012_mwPlyCreate_cant_create_SFD[];
extern char E2013_mwPlyCreate_cant_create_SJ[];
extern char E2020_mwPlyCreate_cant_create_SJ[];
extern char E201185_cant_create_SfxHn[];
extern char E201212_mwPlyCreate_cant_set_AddInfSJ[];

typedef enum SfdSupplyKind {
    SFD_SUPPLY_INPUT_RING = 0,    /* the player's input ring */
    SFD_SUPPLY_MEM = 1,           /* a memory buffer */
    SFD_SUPPLY_USR = 2            /* a caller's SJ */
} SfdSupplyKind;

typedef struct SfdSupplyPrm {
    SfdSupplyKind kind;
    SfdSj *sj;
    unsigned int buf;
    int size;
    int xsize;
    int rsv;                      /* 0 here; a positive value makes SFD refuse a ring supply */
} SfdSupplyPrm;

extern unsigned int mwsfd_sisjadr;
extern int sjb;
extern int sib;
extern int vib;
extern int aib;
extern int rfb;
extern int tab;
extern int adxwk;
extern int adxibuf;

extern SfdCrePrm mwsfd_sfdmps_crepara;
extern SfdCrePrm mwsfd_sfdmpv_crepara;
extern SfdCrePrm mwsfd_vonlysfd_crepara;
extern SfdMpvCond mwsfd_mpvpara;
extern SfdAdxCfg mwsfd_adxtpara;

void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm);
int mwsfcre_IsOutFmtDirect(unsigned int format);
void mwPlySetSysPicUsrBuf(MwsfdPly *ply, char *buf, int bufsize, int offset);
int mwsfcre_CheckCprm(MwsfdCreInf *cprm);
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm);
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm);
int mwsfcre_MallocCompoWork(MwsfdPly *ply);
int mwsfcre_ConvBufFmtFromMwsfd(int format);

int mwPlyCalcWorkSfd(MwsfdCreInf *cprm);
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);
void *mwsfcre_UsrMalloc(int size);
int mwsfcre_IncMallocCnt(MwsfdPly *ply);
int mwsfcre_DecMallocCnt(MwsfdPly *ply);
int mwsfcre_GetMallocCnt(MwsfdPly *ply);
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);
void mwsfcre_UsrFree(void *ptr);
void mwsfcre_AllFree(MwsfdPly *ply);
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);


/* matching construct: permuter, reduced by hand: the type read in each test */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkStmBuf
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1,
                              int *mpv2) {
    int nfrm = cprm->nfrm;
    int maxBps;

    if (nfrm <= 0)
        nfrm = 1;
    maxBps = cprm->maxBps;
    if (cprm->type == 2) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = 0;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else if (cprm->type == 3) {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 0;
        *mpv1 = 0;
        *mpv2 = 0;
    } else {
        *inBuf = maxBps / 16384 * nfrm * 2048;
        *f1 = 0;
        *xBuf = maxBps / 16384 * 1024 + 2048;
        *mpv0 = 24012;
        *mpv1 = 24332;
        *mpv2 = 33216;
    }
}


/* the picture size, and the chroma plane's: half the width rounded up to 32, half the height */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcFrmRes
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight) {
    int w = cprm->maxWidth;
    int h = cprm->maxHeight;

    *halfWidth = (w / 2 + 31) / 32 * 32;
    *halfHeight = h / 2;
    *width = w;
    *height = h;
}

void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);


/* the internal buffer format of a creation parameter's one */
// src: DW4 src/cri/mwsfcre.c mwsfcre_ConvBufFmtFromMwsfd
int mwsfcre_ConvBufFmtFromMwsfd(int format) {
    int result;

    if (format == 1) {
        result = 1;
    } else if (format == 0) {
        result = 2;
    } else if (format == 2) {
        result = 2;
    } else if (format == 3) {
        result = 3;
    } else {
        MWSFSVM_Error(E206011_MwsfdCrePrm_illigal_buffmt);
        result = 3;
    }
    return result;
}

#define SET_SIZE(p, v) do { *(p) = (v); } while (0)


/* two fixed buffer sizes (0x4000 and 0x700 bytes) and their sum */
// src: DW4 src/cri/mwsfcre.c mpv_GetFixedWorkSizes
int mpv_GetFixedWorkSizes(MwsfdCreInf *cprm, int *size_a, int *size_b) {
    SET_SIZE(size_a, 0x4000);
    SET_SIZE(size_b, 0x700);
    return *size_a + *size_b;
}


/* the slack mwPlyCalcWorkSfd adds for alignment */
// src: DW4 src/cri/mwsfcre.c mwsfcre_GetAlignMargin
int mwsfcre_GetAlignMargin(void) {
    return 256;
}


/* the sizes the player's work area is made of: input, MPV work, fixed work and the frame pool */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkSfd
int mwPlyCalcWorkSfd(MwsfdCreInf *cprm) {
    int inBuf, f1, xBuf, mpv0, mpv1, mpv2;
    int frmSize, picBufSize;
    int fixedA, fixedB;
    int fixed, margin;
    int input, frames, size;

    mwsfcre_CalcWorkStmBuf(cprm, &inBuf, &f1, &xBuf, &mpv0, &mpv1, &mpv2);
    mwsfcre_CalcWorkFrmBuf(cprm, &frmSize, &picBufSize);
    fixed = mpv_GetFixedWorkSizes(cprm, &fixedA, &fixedB);
    margin = mwsfcre_GetAlignMargin();
    /* matching construct: statement-order search — the input and frame sums are formed before the main one */
    input = inBuf + mpv1;
    frames = frmSize + 0x40;
    frames += picBufSize + mpv2;
    size = f1 + xBuf + mpv0;
    size += 0x40;
    size += fixed;
    size += input;
    size += frames;
    size += margin;
    return size + 0x800;
}


/* the sfx work and, with additional information on, its SJ buffer */
// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCompo
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm) {
    int size = MWSFSFX_CalcHnWorkSiz(cprm->maxWidth, cprm->maxHeight);

    if (MWSFTAG_IsUseAinfSj(cprm) == 1) {
        size += MWSFD_ADDINF_BUF_SIZE;
    }
    return size;
}


// src: DW4 src/cri/mwsfcre.c mwPlyCalcWorkCprmSfd
int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm) {
    int size;

    if (cprm == 0) {
        MWSFSVM_Error(E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL);
        return 0;
    }
    size = mwPlyCalcWorkSfd(cprm);
    return size + mwPlyCalcWorkCompo(cprm);
}

void MPV_SetFrameBuffers(int num, int size, void **bufs);

void MWSFCRE_SetSupplySj(MwsfdPly *ply);

int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs);

int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm);

void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm);

int mwsfcre_IsOutFmtDirect(unsigned int format);

void mwPlySetSysPicUsrBuf(MwsfdPly *ply, char *buf, int bufsize, int offset);

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

void mwPlyAttachPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit);


// src: DW4 src/cri/mwsfcre.c MWSFCRE_DestroySfd
void MWSFCRE_DestroySfd(void *sfd) {
    if (SFD_Destroy(sfd) != 0) {
        MWSFLIB_SetErrCode(-0x132);
        MWSFSVM_Error(E20010703E_MWSFCRE_DestroySfd);
    }
}

void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency);


/* stops the player's SFD handle, reinstalls the error callback and the picture user buffer */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_ResetSfdHn
int MWSFCRE_ResetSfdHn(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (SFD_Stop(sfd) != 0) {
        MWSFSVM_Error(E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed);
        return -1;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(-303);
        MWSFSVM_Error(E0203262_MWSFCRE_ResetSfdHn_SFD_SetErrFn_failed);
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    return 0;
}

SfdSj *mwsfcre_CreateSj(MwsfdPly *ply);

MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm);


/* -1 when no work area is given and the malloc/free functions are not both set */
// src: DW4 src/cri/mwsfcre.c mwsfcre_IsOkUsrMalloc
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    int result = 0;

    if (cprm->work == 0) {
        result = (work->mallocFn != 0) ? 0 : -1;
        if (work->freeFn == 0) {
            result = -1;
        }
    }
    return result;
}

void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm);


// src: DW4 src/cri/mwsfcre.c mwsfcre_CheckCprm
int mwsfcre_CheckCprm(MwsfdCreInf *cprm) {
    int ok = 1;

    if (cprm->type == 2) {
        MWSFSVM_Error(E3012100_M1V_Decode_is_not_support_yet);
        ok = 0;
    }
    if ((unsigned int)cprm->bufFmt >= 3U) {
        MWSFSVM_Error(E3012101_Buffer_format_is_invalid);
        ok = 0;
    }
    return ok;
}

int mwsfcre_MallocCompoWork(MwsfdPly *ply);

void mwSfdDestroy(MwsfdPly *ply);

void mwsfd_SetOption(int value);

void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out);


/* the MWSFD file type: an SFD system stream 1, one without audio 3, an MPEG video stream 2, else 0 */
// src: DW4 src/cri/mwsfcre.c mwsfcre_DecideFtypeByHdrInf
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf) {
    int kind = 0;

    if (inf->system == 0) {
        if (inf->video != 0) {
            if (inf->audio == 0) {
                kind = 2;
            }
        }
    } else {
        kind = (inf->audio == 0) ? 3 : 1;
    }
    return kind;
}

int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);


// src: DW4 src/cri/mwsfcre.c mwPlySetMallocFn
void mwPlySetMallocFn(void *(*mallocFn)(void *obj, int size), void (*freeFn)(void *obj, void *ptr),
                         void *obj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->mallocFn = mallocFn;
    work->freeFn = freeFn;
    work->mallocObj = obj;
}

void *MWSFD_Malloc(MwsfdPly *ply, int size);

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);


// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrMalloc
void *mwsfcre_UsrMalloc(int size) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    return work->mallocFn(work->mallocObj, size);
}

void MWSFD_Free(MwsfdPly *ply, void *ptr);


/* the pool is released as a whole */
// src: DW4 src/cri/mwsfcre.c mwsfcre_OrgFree
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr) {
}


// src: DW4 src/cri/mwsfcre.c mwsfcre_UsrFree
void mwsfcre_UsrFree(void *ptr) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->freeFn(work->mallocObj, ptr);
}

void mwsfcre_AllFree(MwsfdPly *ply);

int mwsfcre_IncMallocCnt(MwsfdPly *ply);

int mwsfcre_DecMallocCnt(MwsfdPly *ply);

int mwsfcre_GetMallocCnt(MwsfdPly *ply);
