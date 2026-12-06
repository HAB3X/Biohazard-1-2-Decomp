// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/stdio.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"

int strlen(const char *s);

char *strcpy(char *dst, const char *src);

char *strncpy(char *dst, const char *src, int n);

void mw_sfd_start_ex(MwsfdPly *ply);

void mwsfd_InitForStart(MwsfdPly *ply);

void mw_sfd_start_ex(MwsfdPly *ply);

// src: DW4 src/cri/mwsfply.c mwsfd_InitForStart
void mwsfd_InitForStart(MwsfdPly *ply)  {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler keeps independent
     * stores in source order, so the statements follow the retail store order */
    ply->limit = 0;
    ply->count = 0;
}

extern char D_00220DA0[];

// src: DW4 src/cri/mwsfply.c mwSfdStartMem
void mwSfdStartMem(MwsfdPly *ply, char *buf, int size)  {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DA0 /* "E1122610 mwSfdStartMem: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->memSj->vtbl->destroy(ply->memSj);
    sj = SJMEM_Create(buf, size);
    ply->memSj = sj;
    ply->sj = sj;
    ply->memBuf = buf;
    ply->memSize = size;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

extern char D_00220DD0[];

// src: DW4 src/cri/mwsfply.c mwSfdStartSj
void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DD0 /* "E1122609 mwSfdStartSj: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->sj = sj;
    ply->srcType = 2;
    ply->srcBuf = 0;
    ply->srcSize = 0;
    ply->srcXSize = 0;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

void mwSfdStopDec(MwsfdPly *ply);

extern char D_00220EE0[];

// src: DW4 src/cri/mwsfply.c MWSFPLY_RecordFname
void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname)  {
    if (ply->fnameMax < strlen(fname)) {
        MWSFSVM_Error(D_00220EE0 /* "E211121: filename is longer." */);
        strncpy(ply->fname, fname, ply->fnameMax);
        return;
    }
    strcpy(ply->fname, fname);
}

void MWSFPLY_ReqStartFname(char *ply, const char *fname) {
    MWSFPLY_RecordFname(ply, fname);
    *(int *)(ply + 0x118) = 1;
    *(int *)(ply + 0x11C) = 0;
    *(int *)(ply + 0x120) = 0;
    *(int *)(ply + 0x124) = 0xFFFFF;
}

extern char E2003_mwSfdStop_cant_stop_SFD[] __asm__("D_00220E00");
void mwlSfdSleepDecSvr(MwsfdPly *ply);
int SFD_Stop(void *sfd);
int MWSFLIB_SetErrCode(int code);
void MWSFSVM_Error(const char *format, ...);
void mwsst_Stop(MwsfdSst *sst);

/* Stops the player's Sofdec handle, its sound stream feeder and any file read. */
void mwSfdStopDec(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (sfd != 0) {
        mwlSfdSleepDecSvr(ply);
        ply->stat = 0;
        if (SFD_Stop(sfd) != 0) {
            MWSFLIB_SetErrCode(-308);
            MWSFSVM_Error(E2003_mwSfdStop_cant_stop_SFD);
        }
        mwsst_Stop(&ply->sst);
        ply->rsv = 0;
        if (ply->stm != 0) {
            MWSTM_ReqStop(ply->stm);
        }
    }
}
