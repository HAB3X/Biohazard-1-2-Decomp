// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFHDS_Init ADXPS2_SleepMainThrd
#define sfbuf_Init SFBUF_Init
#define sfd_FinishOther sflib_FinishCs
#define sfmpvps2_Init ADXPS2_ResumeIdleThrd
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/svm.h"

#define SFD_HN_SIZE 14072

extern char cri_sfd_version[];
extern int SFPLY_cond_dfl[100];
extern SfdPly *sfd_cur_hn;

long sfd_InitLib(SfdInitPrm *prm);
void sfd_ClearSvrCnt(SfdLibInf *lib);
void sfd_InitErr(SfdErrInf *err);
void sfd_RecordError(SfdErrInf *err, int code);
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);
void sfd_InitSj(int size);
void sfd_FinishSj(void);
void sfd_InitModules(void) __asm__("ADXM_WaitVsync");
void sfd_InitModules(void);
void sfd_FinishModules(void);
void sfd_InitOther(void);
void sfd_FinishOther(void);


// src: DW4 src/cri/sfdlib.c SFD_GetVersionStr
char *SFD_GetVersionStr(void) {
    return cri_sfd_version;
}

int SFD_IsHnSize(void *work, int size);

extern char *volatile sfd_build_str;
extern int sfd_hn_size;

long SFD_Init(SfdInitPrm *prm);


/* matching construct: manual — a long result returned from the int-valued SFTRN_Init keeps the final call a jal, not a sibling call */
// src: DW4 src/cri/sfdlib.c sfd_InitLib
long sfd_InitLib(SfdInitPrm *prm) {
    SfdLibInf *lib = &sfd_lib;
    int i;

    UTY_MemsetDword(lib, 0, sizeof(SfdLibInf) / 4);
    MEM_Copy((char *)lib->cond, (char *)SFPLY_cond_dfl, sizeof(lib->cond));
    lib->prm = *prm;
    lib->sysStat = 0;
    sfd_InitErr(&lib->err);
    SFTIM_Init(&lib->tim, prm->vrate);
    sfbuf_Init(&lib->buf);
    sfd_ClearSvrCnt(lib);
    for (i = 7; i >= 0; i--) {
        lib->hn[i] = 0;
    }
    return SFTRN_Init(&sfd_lib.trn, prm->modules);
}


// src: DW4 src/cri/sfdlib.c sfd_ClearSvrCnt
void sfd_ClearSvrCnt(SfdLibInf *lib) {
    SfdSvrCnt *svr = &lib->svr;

    svr->cnt = 0;
    svr->busy = 0;
}


/* Destroys the handles still open and shuts the library down; returns the first module error,
 * else the last destroy's result. */
// src: DW4 src/cri/sfdlib.c SFD_Finish
int SFD_Finish(void) {
    int i;
    SfdPly **hn = sfd_lib.hn;
    int ret = 0;
    int err;

    for (i = 7; i >= 0; i--) {
        if (*hn != 0) {
            ret = SFD_Destroy(*hn);
        }
        hn++;
    }
    SFTIM_Finish(&sfd_lib.tim);
    SFBUF_Finish(&sfd_lib.buf);
    err = SFTRN_Finish(&sfd_lib.trn);
    sfd_FinishOther();
    sfd_FinishModules();
    sfd_FinishSj();
    if (err != 0) {
        return err;
    }
    return ret;
}


// src: DW4 src/cri/sfdlib.c sfd_InitErr
void sfd_InitErr(SfdErrInf *err) {
    sfd_ClearErr(err);
}


/* matching construct: variant search — statement order; the unit compiler (Sony EE GCC 2.96 -O2 -G0) schedules the last independent store of the body into the return delay slot and keeps the rest in source order, so the stores are written in retail's emitted order */
// src: DW4 src/cri/sfdlib.c sfd_ClearErr
void sfd_ClearErr(SfdErrInf *err) {
    err->func = 0;
    err->obj = 0;
    err->code = 0;
    err->errcnt = 0;
    err->rcvcnt = 0;
}

int sfd_ReportError(void *sfd, int code);


// src: DW4 src/cri/sfdlib.c sfd_RecordError
void sfd_RecordError(SfdErrInf *err, int code) {
    if (err->code == 0) {
        err->code = code;
    }
    if (code != 0 && err->func != 0) {
        err->func(err->obj, code);
    }
}

int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj);


/* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
// src: DW4 src/cri/sfdlib.c sfd_SetErrFn
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out);


/* Remembers the handle as the current one; 0 when it is live, else -1. */
// src: DW4 src/cri/sfdlib.c SFLIB_CheckHn
int SFLIB_CheckHn(void *sfd) {
    SfdPly *hn = sfd;
    sfd_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat != 0 ? 0 : -1;
}


// src: DW4 src/cri/sfdlib.c sfd_InitSj
void sfd_InitSj(int size) {
    SJRBF_Init();
}


// src: DW4 src/cri/sfdlib.c sfd_FinishSj
void sfd_FinishSj(void) {
    SJRBF_Finish();
}


// src: DW4 src/cri/sfdlib.c sfd_InitModules
void sfd_InitModules(void) {
    sfmpvps2_Init();
    SFHDS_Init();
}


// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}

void sfd_InitOther(void);

void sfd_FinishOther(void);

void sfd_Lock(void *guard);

void sfd_Unlock(void *guard);
