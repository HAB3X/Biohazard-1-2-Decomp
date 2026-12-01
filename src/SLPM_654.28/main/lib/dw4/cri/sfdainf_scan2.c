// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SFBUF_GetPrepFlg SFBUF_GetTermFlg
#define SFTRN_GetPrepFlg SFTRN_GetTermFlg
#define SFTRN_SetPrepFlg func_001779A0
#define sfuo_ChkPrepFlg func_001787B8
#define sfuo_IsPrepEnd sfuo_IsTerm

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

#define SFAINF_SLOT 8
#define SFAINF_NOUT 3

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from);
void sfuo_InitUoch(SfainfOut *out);
int sfuo_IsTerm(SfdPly *hn);
int sfuo_IsPrepEnd(SfdPly *hn);
int sfuo_OutputServer(SfdPly *hn);
void sfuo_ChkTermFlg(SfdPly *hn);
void sfuo_ChkPrepFlg(SfdPly *hn);

int SFD_SetSystemUsrSj(SfdPly *hn, int index, int kind, void *buf, int size);

int SFD_SetUsrSj(void *sfd, int index, int kind, void *sj);

int SFUO_Init(void);

int SFUO_Finish(void);

int SFUO_ExecServer(SfdPly *hn);

void sfuo_ChkTermFlg(SfdPly *hn);

int sfuo_IsTerm(SfdPly *hn);


// src: DW4 src/cri/sfdainf.c sfuo_ChkPrepFlg
void sfuo_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFAINF_SLOT, 1);
    }
}

int sfuo_IsPrepEnd(SfdPly *hn);

int sfuo_OutputServer(SfdPly *hn);

int SFUO_Create(SfdPly *hn);

void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from);

void sfuo_InitUoch(SfainfOut *out);

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);

int SFUO_Destroy(void);

int SFUO_Standby(void);

int SFUO_Start(void);

int SFUO_Stop(void);

int SFUO_Pause(void);

void SFUO_GetWrite(SfdPly *hn);

void SFUO_AddWrite(SfdPly *hn);

void SFUO_GetRead(SfdPly *hn);

void SFUO_AddRead(SfdPly *hn);

int SFUO_Seek(void);
