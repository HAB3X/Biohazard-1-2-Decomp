// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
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

int mwl_convBufFmtFromSFD(unsigned int ptype);

int mwl_convPtypeFromSFD(unsigned int ptype);


// src: DW4 src/cri/mwsffrm.c mwsffrm_DecideFrmType
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm) {
    int ret = 0;

    switch ((unsigned int)frm->picture_structure) {
    case 1:
    case 2:
        ret = 2;
        break;
    case 3:
        if (frm->progressive_frame == 0)
            ret = 2;
        break;
    case 0:
    default:
        MWSFSVM_Error(E301271_mwsffrm_DecideFrmType_Invalid_Pstruct);
        break;
    }
    if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(ply) == 1)
        ret = 2;
    return ret;
}

void mwply_SetPicInf(MwsfdPly *ply, SfdFrameInfo *frm);

void mwply_UpdatePicUsrData(MwsfdPly *ply, SfdFrameInfo *frm);


// src: DW4 src/cri/mwsffrm.c MWSFD_GetPicUsrDat
void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize) {
    char *data = ply->ud;
    int size = ply->udsize;

    *udsize = size;
    *ud = data;
}


// src: DW4 src/cri/mwsffrm.c MWSFD_IsEnablePicUsr
int MWSFD_IsEnablePicUsr(MwsfdPly *ply) {
    return ply->ud != 0;
}

void mwPlyCalcYccPlane(int a, int b, int c, MwsfdPlanes *out);

typedef struct SfdFrmInfWords {
    void *width, *height, *x_mb, *y_mb, *picType, *time, *unit, *bufFmt, *buf, *errcnt, *rcvcnt, *concat_cnt;
} SfdFrmInfWords;

void mwl_convFrmInfToSFD(MwsfdFrm *src, SfdFrmInfWords *dst);

int mwl_convBufFmtToSFD(unsigned int ptype);

int mwl_convPtypeToSFD(unsigned int ptype);

void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst);


// src: DW4 src/cri/mwsffrm.c mwPlyRelCurFrm
void mwPlyRelCurFrm(MwsfdPly *ply) {
    int limit;
    int count;
    void *frm;
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122615_mwPlyRelCurFrm_inv_hn);
        return;
    }
    limit = ply->limit;
    count = ply->count;
    frm = ply->curFrm;
    sfd = mwPlyGetSfdHn(ply);
    if (count < limit) {
        SFD_RelFrm(sfd, frm);
        ply->limit = ply->count = ply->count + 1;
    }
}

int mwPlyIsNextFrmReady(MwsfdPly *ply);

void mwPlyGetNextPicUsr(MwsfdPly *ply, char **addr, int *size);


/* the counter advanced by one while below its limit, the counter at the limit, 0 past it */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetLastFrmCnt
int MWSFD_GetLastFrmCnt(MwsfdPly *ply) {
    int limit = ply->limit;
    int count = ply->count;
    int next;

    if (count < limit)
        next = count + 1;
    else if (limit == count)
        next = count;
    else
        next = 0;
    return next;
}


// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}

void mwPlyGetCurPicHdrInfo(MwsfdPly *ply);

int mwsffrm_AnalyTotalFrm(SfhHn *hdr);

void mwply_GetPicInf(char *buf, unsigned int size, MwsfdHdrInf *hdr);

int mwPlyGetCurPicCompoMode(MwsfdPly *ply);

int mwply_GetPicCompoMode(SfhHn *hdr);

int mwply_GetMuxKind1(SfhHn *hdr);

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
