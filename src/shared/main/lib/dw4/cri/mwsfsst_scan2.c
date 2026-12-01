// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/cri_mwsfd.h"

typedef struct MwsfdInputCbTbl {
    void (*init)(void);                                        /* 0 */
    void (*finish)(void);                                      /* 4 */
    int (*calcWork)(int *size0, int *size1, int *size2);       /* 8 */
    int (*create)(char *work, int size);                       /* 12 */
    void (*destroy)(int hn);                                   /* 16 */
    void (*start)(int hn, SfdSj *sj);                          /* 20 */
    void (*stop)(int hn);                                      /* 24 */
    int (*getStat)(int hn);                                    /* 28 */
    void (*func32)(int hn, int a, int b);                      /* 32 */
    void (*pause)(int hn, int sw);                             /* 36 */
    void (*func40)(int hn, int arg);                           /* 40 */
    int (*func44)(int hn);                                     /* 44 */
} MwsfdInputCbTbl;

typedef struct MwsfdInputCb {
    MwsfdInputCbTbl *tbl;
    int nInit;
} MwsfdInputCb;

extern MwsfdInputCb mwsfd_input_cb_tbl;
extern char E303111_MWSST_Create_worksize_is_short[];
extern char E303112_MWSST_Create_cant_create_SJ[];
extern char E303112_MWSST_Create_cant_create_corehn[];

void SFD_SetStmObject(void *sfd, int stmId, SfdSj *sj, int a3, int t0);

MwsfdInputCb *mwsst_GetCb(void);
MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int mwsst_IsActive(MwsfdSst *sst);
void mwsst_ChangeStm(MwsfdPly *ply, int stmNo);
int mwsst_GetWorkSizes(int *size0, int *size1, int *size2);
int mwsst_GetWorkSizesLarge(int *size0, int *size1, int *size2);

int MWSST_CalcWork(void);

int MWSST_CalcWorkAlt(void);

int MWSST_CalcWorkLarge(void);


// src: DW4 src/cri/mwsfsst.c mwsst_GetWorkSizes
int mwsst_GetWorkSizes(int *size0, int *size1, int *size2) {
    *size0 = 0x249E4;
    *size1 = 0x6D60;      /* Outbreak's older library: 28000 (DW4's 40000) */
    *size2 = 0x800;
    return *size0 + *size1 + *size2;
}

int mwsst_GetWorkSizesLarge(int *size0, int *size1, int *size2);

void MWSST_SetStmNo(MwsfdPly *ply, int stmNo);

void mwsst_ChangeStm(MwsfdPly *ply, int stmNo);

SfdSj *mwply_GetInputSj(MwsfdPly *ply);

int mwply_GetInputExtHn(MwsfdPly *ply);

void mwsst_Init(void);

void mwsst_Finish(void);

int mwsst_CalcWork(int *size0, int *size1, int *size2);

int mwsst_CreateExt(char *work, int size);

void mwsst_DestroyExt(int hn);

void mwsst_Start(MwsfdSst *sst);

void mwsst_Stop(MwsfdSst *sst);

int mwsst_GetStat(MwsfdSst *sst);

void mwsst_Call32(MwsfdSst *sst, int a, int b);

void mwsst_Pause(MwsfdSst *sst, int sw);

void mwsst_Call40(MwsfdSst *sst, int arg);

int mwsst_Call44(MwsfdSst *sst);

int MWSST_Create(MwsfdPly *ply, char *work, int size, int stmNo);

void MWSST_Restart(MwsfdPly *ply);

void MWSST_Destroy(MwsfdSst *sst);

MwsfdInputCb *mwsst_GetCb(void);

MwsfdInputCbTbl *mwsst_GetCbTbl(void);

void mwsfd_SetInputCbTbl(MwsfdInputCbTbl *tbl);

int mwsst_IsActive(MwsfdSst *sst);
