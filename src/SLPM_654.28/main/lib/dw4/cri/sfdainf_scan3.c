// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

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


// src: DW4 src/cri/sfdainf.c SFUO_Finish
int SFUO_Finish(void) {
    return 0;
}

int SFUO_ExecServer(SfdPly *hn);

void sfuo_ChkTermFlg(SfdPly *hn);

int sfuo_IsTerm(SfdPly *hn);

void sfuo_ChkPrepFlg(SfdPly *hn);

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


// src: DW4 src/cri/sfdainf.c SFUO_Pause
int SFUO_Pause(void) {
    return 0;
}

void SFUO_GetWrite(SfdPly *hn);

void SFUO_AddWrite(SfdPly *hn);

void SFUO_GetRead(SfdPly *hn);

void SFUO_AddRead(SfdPly *hn);


// src: DW4 src/cri/sfdainf.c SFUO_Seek
int SFUO_Seek(void) {
    return 0;
}
