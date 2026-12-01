// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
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
void sfd_InitModules(void);
void sfd_FinishModules(void);
void sfd_InitOther(void);
void sfd_FinishOther(void);

char *SFD_GetVersionStr(void);

int SFD_IsHnSize(void *work, int size);

extern char *volatile sfd_build_str;
extern int sfd_hn_size;

long SFD_Init(SfdInitPrm *prm);

long sfd_InitLib(SfdInitPrm *prm);

void sfd_ClearSvrCnt(SfdLibInf *lib);

int SFD_Finish(void);

void sfd_InitErr(SfdErrInf *err);

void sfd_ClearErr(SfdErrInf *err);

int sfd_ReportError(void *sfd, int code);

void sfd_RecordError(SfdErrInf *err, int code);


// src: DW4 src/cri/sfdlib.c SFD_SetErrFn
int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj) {
    SfdPly *hn = sfd;

    if (hn == 0) {
        sfd_SetErrFn(&sfd_lib.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000101);
        }
        sfd_SetErrFn(&hn->err, func, obj);
    }
    return 0;
}

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);

int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out);

int SFLIB_CheckHn(void *sfd);

void sfd_InitSj(int size);

void sfd_FinishSj(void);

void sfd_InitModules(void);

void sfd_FinishModules(void);

void sfd_InitOther(void);

void sfd_FinishOther(void);

void sfd_Lock(void *guard);

void sfd_Unlock(void *guard);
