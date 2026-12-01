// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFH_AnlyNumElemAud SFH_AnlyMaxFrmNum
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/sfmpv.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

#define SFD_STM_VIDEO 224
#define SFD_CB_PICUSR 0x4B    /* the picture user data callback */
#define SFD_CB_PICUSR_OBJ 0x4C

extern char E1122614_mwPlyGetCurFrm_inv_hn[];
extern char E201301_mwply_SetFrmInf_GetFps_failed[];
extern char E1122629_mwPlySetFrmSync_inv_hn[];
extern char E2010801_mwPlyGetFrmSync_inv_hn[];
extern char mwl_convPtypeFromSFD_Invalid_Ptype[];
extern char E301271_mwsffrm_DecideFrmType_Invalid_Pstruct[];
extern char mwl_convPtypeToSFD_Invalid_Ptype[];
extern char E1122615_mwPlyRelCurFrm_inv_hn[];
extern char E1122618_mwPlyIsNextFrmReady_inv_hn[];
extern char E3122201_mwPlyGetNextPicUsr_inv_hn[];
extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];
extern char E409171_mwPlyGetNumRemainFrm_inv_hn[];

void mwply_UpdateUsrLen(MwsfdPly *ply, MwsfdFrm *frm);
void mwply_SetFrmInf(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);
void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);
int mwply_MulDivMs(int time, int fps, int tunit);

int MWSFD_GetFrmSync(MwsfdPly *ply);
int MWSFD_IsEnablePicUsr(MwsfdPly *ply);
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst);
int mwl_convBufFmtToSFD(unsigned int ptype);
int mwl_convPtypeToSFD(unsigned int ptype);
int mwply_GetCurPicHdrInfo(MwsfdPly *ply);
int mwsffrm_AnalyTotalFrm(SfhHn *hdr);
int mwply_GetMuxKind1(SfhHn *hdr) __asm__("mwsffrm_AnalyTotalFrm");
int mwply_GetMuxKind1(SfhHn *hdr);
int mwply_GetMuxKind2(SfhHn *hdr);
int mwply_GetPicCompoMode(SfhHn *hdr);
int mwply_IsPicItemType3(SfhHn *hdr);
void mwply_LogPic(MwsfdPly *ply, char *buf, unsigned int size);
int mwply_GetLogItemTypeThree(MwsfdPly *ply, int slot);
int mwply_GetLogHdrInfo(MwsfdPly *ply, int slot);
int mwply_GetLogCompoMode(MwsfdPly *ply, int slot);
int mwply_GetCurPicCompoMode(MwsfdPly *ply);
void mwply_SetPicInf(MwsfdPly *ply, SfdFrameInfo *frm);
void mwply_UpdatePicUsrData(MwsfdPly *ply, SfdFrameInfo *frm);
void mwply_ApplyItemType3(MwsfdPly *ply);
int mwply_IsCurPicItemTypeThree(MwsfdPly *ply);
int mwPlyIsNextFrmReady(MwsfdPly *ply);
int mwl_convBufFmtFromSFD(unsigned int ptype);
int mwl_convPtypeFromSFD(unsigned int ptype);
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);

void mwPlySetFrmSync(MwsfdPly *ply, int frmSync);

int mwPlyGetFrmSync(MwsfdPly *ply);

int MWSFD_GetFrmSync(MwsfdPly *ply);

void mwPlyGetCurFrm(MwsfdPly *ply, MwsfdFrm *out);

void mwply_UpdateUsrLen(MwsfdPly *ply, MwsfdFrm *frm);

void mwply_ApplyItemType3(MwsfdPly *ply);

void mwply_SetFrmInf(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);

void mwply_GetFrmUsrData(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out);

int mwply_MulDivMs(int time, int fps, int tunit);


// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtFromSFD
int mwl_convBufFmtFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        result = 3;
        break;
    }
    return result;
}


// src: DW4 src/cri/mwsffrm.c mwl_convPtypeFromSFD
int mwl_convPtypeFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeFromSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}

int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);

void mwply_SetPicInf(MwsfdPly *ply, SfdFrameInfo *frm);

void mwply_UpdatePicUsrData(MwsfdPly *ply, SfdFrameInfo *frm);

void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize);

int MWSFD_IsEnablePicUsr(MwsfdPly *ply);


// src: DW4 src/cri/mwsffrm.c mwPlyCalcYccPlane
void mwPlyCalcYccPlane(int a, int b, int c, MwsfdPlanes *out) {
    SfdPlanes planes;

    SFD_CalcYccPlane(a, b, c, &planes);
    mwl_convYccPlaneFromSFD(&planes, out);
}

typedef struct SfdFrmInfWords {
    void *width, *height, *x_mb, *y_mb, *picType, *time, *unit, *bufFmt, *buf, *errcnt, *rcvcnt, *concat_cnt;
} SfdFrmInfWords;


/* the reverse of mwply_SetFrmInf: an MWSFD frame as SFD's frame information */
// src: DW4 src/cri/mwsffrm.c mwl_convFrmInfToSFD
void mwl_convFrmInfToSFD(MwsfdFrm *src, SfdFrmInfWords *dst) {
    int bufadr, buffmt, width, height, x_mb, y_mb, ptype;

    bufadr = (int)src->bufadr;
    buffmt = mwl_convBufFmtToSFD(src->buffmt);
    width = src->width;
    height = src->height;
    x_mb = src->x_mb;
    y_mb = src->y_mb;
    ptype = mwl_convPtypeToSFD(src->ptype);
    dst->buf = (void *)bufadr;
    dst->bufFmt = (void *)buffmt;
    dst->width = (void *)width;
    dst->height = (void *)height;
    dst->x_mb = (void *)x_mb;
    dst->y_mb = (void *)y_mb;
    dst->picType = (void *)ptype;
    dst->time = (void *)src->time;
    dst->unit = (void *)src->tunit;
    dst->errcnt = (void *)src->errcnt;
    dst->rcvcnt = (void *)src->rcvcnt;
    dst->concat_cnt = (void *)src->concat_cnt;
}


// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtToSFD
int mwl_convBufFmtToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        result = 3;
        break;
    }
    return result;
}


// src: DW4 src/cri/mwsffrm.c mwl_convPtypeToSFD
int mwl_convPtypeToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeToSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}


/* the SFD plane layout in the order the SFX conversion takes: the three plane addresses (base
 * first) and the matching strides (luma, then chroma twice) */
// src: DW4 src/cri/mwsffrm.c mwl_convYccPlaneFromSFD
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst) {
    dst->addr0 = src->base;
    dst->addr1 = src->luma;
    dst->stride1 = src->chromaStride;
    dst->stride0 = src->lumaStride;
    dst->addr2 = src->chroma;
    dst->stride2 = src->chromaStride;
}

void mwPlyRelCurFrm(MwsfdPly *ply);


// src: DW4 src/cri/mwsffrm.c mwPlyIsNextFrmReady
int mwPlyIsNextFrmReady(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122618_mwPlyIsNextFrmReady_inv_hn);
        return 0;
    }
    return SFD_IsNextFrmReady(mwPlyGetSfdHn(ply));
}

void mwPlyGetNextPicUsr(MwsfdPly *ply, char **addr, int *size);

int MWSFD_GetLastFrmCnt(MwsfdPly *ply);

int mwPlyGetNumSkipDisp(MwsfdPly *ply);

void mwPlyGetCurPicHdrInfo(MwsfdPly *ply);

int mwsffrm_AnalyTotalFrm(SfhHn *hdr);

void mwply_GetPicInf(char *buf, unsigned int size, MwsfdHdrInf *hdr);

int mwPlyGetCurPicCompoMode(MwsfdPly *ply);

int mwply_GetPicCompoMode(SfhHn *hdr);


// src: DW4 src/cri/mwsffrm.c mwply_GetMuxKind1
int mwply_GetMuxKind1(SfhHn *hdr) {
    int value;

    if (SFH_AnlyNumElemAud(hdr, &value) != 0) {
        return value;
    }
    return -1;
}

int mwply_GetMuxKind2(SfhHn *hdr);

void mwply_ResetPicLog(MwsfdPly *ply);

void mwply_SetPicUsrCb(MwsfdPly *ply);

void mwply_LogPic(MwsfdPly *ply, char *buf, unsigned int size);

int mwply_IsPicItemType3(SfhHn *hdr);

int mwply_IsCurPicItemTypeThree(MwsfdPly *ply);

int mwply_GetLogItemTypeThree(MwsfdPly *ply, int slot);

int mwply_GetCurPicHdrInfo(MwsfdPly *ply);

int mwply_GetLogHdrInfo(MwsfdPly *ply, int slot);

int mwply_GetCurPicCompoMode(MwsfdPly *ply);

int mwply_GetLogCompoMode(MwsfdPly *ply, int slot);

int mwply_GetLogPos(MwsfdPly *ply);

int mwPlyGetNumRemainFrm(MwsfdPly *ply);
