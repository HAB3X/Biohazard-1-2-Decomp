// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define sfd_InitModules sflib_InitSub
#define sfd_InitOther sflib_InitCs
#define sfd_hn_size sflib_sizeof_sfdhn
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

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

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


// src: DW4 src/cri/sfdlib.c SFD_Init
long SFD_Init(SfdInitPrm *prm) {
    long ret;

    sfd_build_str = cri_sfd_version;
    sfd_hn_size = SFD_HN_SIZE;
    /* matching construct: manual — the loop notes keep the argument load and the prm copy after the size store, so the size shares a0 */
    do { } while (0);
    sfd_InitSj(sfd_hn_size);
    ret = sfd_InitLib(prm);
    if (ret != 0) {
        return ret;
    }
    sfd_InitModules();
    sfd_InitOther();
    return 0;
}

long sfd_InitLib(SfdInitPrm *prm);

void sfd_ClearSvrCnt(SfdLibInf *lib);

int SFD_Finish(void);

void sfd_InitErr(SfdErrInf *err);

void sfd_ClearErr(SfdErrInf *err);

int sfd_ReportError(void *sfd, int code);

void sfd_RecordError(SfdErrInf *err, int code);

int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj);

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
