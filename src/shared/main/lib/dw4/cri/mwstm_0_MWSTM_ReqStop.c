// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define ADXSTM_ReleaseFileNw dvCiSetOutputDebugLevel
#define ADXSTM_StopNw htCiSetOutputDebugLevel
#define MWSTM_ReqStop func_0012C1E0

#include "dw4/cri/adxstm.h"
#include "dw4/cri/cri_mwsfd.h"

int MWSTM_Init(void);

int MWSTM_InitStatic(void);

int MWSTM_Finish(void);

int MWSTM_FinishStatic(void);

int MWSTM_SetRdSct(AdxStmObj *stm, int nsct);

int MWSTM_SetTrSct(AdxStmObj *stm);

extern enum {
    MWSTM_SEEK_SET = 0,
    MWSTM_SEEK_CUR = 1,
    MWSTM_SEEK_END = 2
};

int MWSTM_SeekSct(AdxStmObj *stm, int ofst, int whence);

int MWSTM_Start(AdxStmObj *stm);

int MWSTM_IsFsStatErr(AdxStmObj *stm);

void MWSTM_ExecServer(void);

void MWSTM_SetFlowLimit(AdxStmObj *stm, int min, int max);

void MWSTM_GetFlowLimit(AdxStmObj *stm, int *min, int *max);

void MWSTM_GetFsizeByte(AdxStmObj *stm, int *len);

int MWSTM_GetStatRead(AdxStmObj *stm);

AdxStmObj *MWSTM_Create(SfdSj *sj);

void MWSTM_Destroy(AdxStmObj *stm);

void MWSTM_SetFname(AdxStmObj *stm, char *fname);

void MWSTM_SetFileRange(AdxStmObj *stm, char *fname, void *dir, int ofst, int nsct);

int MWSTM_ReqStart(AdxStmObj *stm);


// src: DW4 src/cri/mwstm.c MWSTM_ReqStop
void MWSTM_ReqStop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    ADXSTM_ReleaseFileNw(stm);
}

void MWSTM_Stop(AdxStmObj *stm);

int MWSTM_GetStat(AdxStmObj *stm);
