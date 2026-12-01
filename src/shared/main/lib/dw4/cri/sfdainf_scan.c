// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


// src: DW4 src/cri/sfdainf.c SFD_SetSystemUsrSj
int SFD_SetSystemUsrSj(SfdPly *hn, int index, int kind, void *buf, int size) {
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfainfOut *out;
    SfainfList *list;
    long status;

    /* matching construct: permuter — holding the guard's result in a 64-bit local changes scheduling of the error block to retail's order */
    status = SFLIB_CheckHn(hn);
    if (status != 0) {
        return sfd_ReportError(0, 0xFF000192);
    }
    /* The list pointer is read before the channel test, as retail does. */
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFAINF_SLOT) {
        return sfd_ReportError(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, kind, 0, buf, size);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}


// src: DW4 src/cri/sfdainf.c SFD_SetUsrSj
int SFD_SetUsrSj(void *sfd, int index, int kind, void *sj) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfainfOut *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000191);
    }
    /* The list pointer is read before the channel test, as retail does. */
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFAINF_SLOT) {
        return sfd_ReportError(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, kind, sj, 0, 0);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

int SFUO_Init(void);

int SFUO_Finish(void);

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

int SFUO_Pause(void);

void SFUO_GetWrite(SfdPly *hn);

void SFUO_AddWrite(SfdPly *hn);

void SFUO_GetRead(SfdPly *hn);

void SFUO_AddRead(SfdPly *hn);

int SFUO_Seek(void);
