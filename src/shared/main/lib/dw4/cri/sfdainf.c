// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

void sfuo_ChkPrepFlg(SfdPly *hn);


// src: DW4 src/cri/sfdainf.c sfuo_IsPrepEnd
int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}


// src: DW4 src/cri/sfdainf.c sfuo_OutputServer
int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

int SFUO_Create(SfdPly *hn);


/* matching construct: permuter — SFBUF_SetUoch declared void (its result is unused) leaves v0 free for the loop test, as in retail */
// src: DW4 src/cri/sfdainf.c sfuo_InitInf
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from) {
    int i;

    list->nout = 0;
    for (i = 0; i < SFAINF_NOUT; i++) {
        sfuo_InitUoch(&list->out[i]);
        SFBUF_SetUoch(hn, from, i, &list->out[i]);
    }
}


// src: DW4 src/cri/sfdainf.c sfuo_InitUoch
void sfuo_InitUoch(SfainfOut *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}


// src: DW4 src/cri/sfdainf.c sfuo_SetUoch
void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size) {
    out->kind = kind;
    out->sj = sj;
    out->buf = buf;
    out->size = size;
}


// src: DW4 src/cri/sfdainf.c SFUO_Destroy
int SFUO_Destroy(void) {
    return 0;
}


// src: DW4 src/cri/sfdainf.c SFUO_Standby
int SFUO_Standby(void) {
    return 0;
}


// src: DW4 src/cri/sfdainf.c SFUO_Start
int SFUO_Start(void) {
    return 0;
}


// src: DW4 src/cri/sfdainf.c SFUO_Stop
int SFUO_Stop(void) {
    return 0;
}

int SFUO_Pause(void);

void SFUO_GetWrite(SfdPly *hn);

void SFUO_AddWrite(SfdPly *hn);

void SFUO_GetRead(SfdPly *hn);

void SFUO_AddRead(SfdPly *hn);

int SFUO_Seek(void);
