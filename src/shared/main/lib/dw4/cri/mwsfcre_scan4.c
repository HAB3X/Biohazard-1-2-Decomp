// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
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

void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1,
                              int *mpv2);

void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);

void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);

int mwsfcre_ConvBufFmtFromMwsfd(int format);

#define SET_SIZE(p, v) do { *(p) = (v); } while (0)

int mpv_GetFixedWorkSizes(MwsfdCreInf *cprm, int *size_a, int *size_b);

int mwsfcre_GetAlignMargin(void);

int mwPlyCalcWorkSfd(MwsfdCreInf *cprm);

int mwPlyCalcWorkCompo(MwsfdCreInf *cprm);

int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm);

void MPV_SetFrameBuffers(int num, int size, void **bufs);

void MWSFCRE_SetSupplySj(MwsfdPly *ply);


/* matching construct: two orders tried: the buffer pointers read into locals first */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocRfb
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs) {
    int ret = 0;
    int size[2];
    int n;
    void *frm;
    void *dec;

    size[1] = 0x840D0;
    n = cprm->maxWidth * cprm->maxHeight;
    size[0] = n * 9 / 2 + 10304;
    bufs->frm = MWSFD_Malloc(ply, size[0]); /* Outbreak's has no preset frame buffers */
    bufs->dec = MWSFD_Malloc(ply, size[1]);
    if (bufs->frm == 0 || bufs->dec == 0)
        ret = -1;
    return ret;
}


/* The pool of frame buffers for the decoder, the number of frames and the size of each held by the
 * creation parameters; the caller's table is used when one was registered. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_MallocTab
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm) {
    int ret = 0;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    int mbWidth;
    int mbHeight;
    int fmt;
    int nfrm;
    int size;
    int i;

    nfrm = cprm->nfrmPoolWk;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    mbWidth = width / 16;
    mbHeight = height / 16;
    size = (fmt == 2 ? mbWidth * mbHeight * 1024 : mbWidth * mbHeight * 384) + 64;
    for (i = 0; i < nfrm; i++) { /* Outbreak's has no preset frame buffers */
        frm[i] = MWSFD_Malloc(ply, size);
        if (frm[i] == 0) {
            ret = -1;
        }
    }
    return ret;
}

void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm);

int mwsfcre_IsOutFmtDirect(unsigned int format);

void mwPlySetSysPicUsrBuf(MwsfdPly *ply, char *buf, int bufsize, int offset);

void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);

void mwPlyAttachPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit);

void MWSFCRE_DestroySfd(void *sfd);

void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency);

int MWSFCRE_ResetSfdHn(MwsfdPly *ply);

SfdSj *mwsfcre_CreateSj(MwsfdPly *ply);

MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm);

int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm);

void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm);

int mwsfcre_CheckCprm(MwsfdCreInf *cprm);

int mwsfcre_MallocCompoWork(MwsfdPly *ply);

void mwSfdDestroy(MwsfdPly *ply);

void mwsfd_SetOption(int value);

void MWSFFRM_AnalyTotalFrmNum(char *buf, int size, MwsfdHdrInf *hdr);


// src: DW4 src/cri/mwsfcre.c mwPlyGetHdrInf
void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out) {
    MwsfdHdrInf hdr;
    SfdAnaInf inf;

    if (buf == 0 || out == 0) {
        MWSFSVM_Error(E204161_mwPlyGetHdrInf_NULL_pointer);
        return;
    }
    if (size <= 0) {
        MWSFSVM_Error(E204162_mwPlyGetHdrInf_bufsize_error);
        return;
    }
    memset(&hdr, 0, sizeof(hdr));
    SFD_AnalyCreInf(buf, size, &inf);
    if (inf.found == 0 || inf.isAv == 0) {
        *out = hdr;
        out->valid = 0;
        return;
    }
    hdr.type = mwsfcre_DecideFtypeByHdrInf(&inf);
    hdr.width = inf.width;
    hdr.height = inf.height;
    hdr.rate = inf.frameRate;
    hdr.audioFreq = inf.sfreq;
    hdr.audioNch = inf.nch;
    MWSFFRM_AnalyTotalFrmNum(buf, size, &hdr); /* Outbreak's counts the frames only */
    hdr.valid = mwsfdcre_IsPlayableByHdrInf(&hdr);
    *out = hdr;
}

int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);

int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

void mwPlySetMallocFn(void *(*mallocFn)(void *obj, int size), void (*freeFn)(void *obj, void *ptr),
                         void *obj);

void *MWSFD_Malloc(MwsfdPly *ply, int size);

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);

void *mwsfcre_UsrMalloc(int size);

void MWSFD_Free(MwsfdPly *ply, void *ptr);

void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);

void mwsfcre_UsrFree(void *ptr);

void mwsfcre_AllFree(MwsfdPly *ply);

int mwsfcre_IncMallocCnt(MwsfdPly *ply);

int mwsfcre_DecMallocCnt(MwsfdPly *ply);

int mwsfcre_GetMallocCnt(MwsfdPly *ply);
