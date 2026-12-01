// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

typedef struct SfdBufAringInf {
    char *buf;          /* 0 */
    int size;           /* 4: up to 8 the samples are bytes, else halfwords */
    int xsize;          /* 8 */
    int len[2];         /* 12: the two areas' lengths in samples */
    char *ptr[2][2];    /* 20: [area][channel] */
    int wtot;           /* 36 */
    int rtot;           /* 40 */
} SfdBufAringInf;

extern int sfbuf_sjrbf_uuid;
extern int sfbuf_sjmem_uuid;

void sfbuf_InitSjUuid(void);
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);
int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);
void sfbuf_DestroySjSub(SfdPly *h, int index);
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);
void sfbuf_InitUoSj(void *body);
int sfbuf_ChkSupSj(SfdBufInf *inf);
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);
void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);
void sfbuf_InitConti(SfdBufDlm *cur);
int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);
void sfbuf_ResetConti(SfdBufRing *body);
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);
int sfbuf_MoveChunk(SfdSj *sj, int id, int len);
int sfbuf_IsSjRbf(SfdSj *sj);
int sfbuf_IsSjMem(SfdSj *sj);

void sfbuf_Init(void *work);

void SFBUF_Finish(void *work);

int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm);


// src: DW4 src/cri/sfdbuf.c sfbuf_MakeBufPtr
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base) {
    int i;
    for (i = 0; i < 8; i++) {
        areas[i] = base;
        base += sizes[i];
    }
}

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);


// src: DW4 src/cri/sfdbuf.c SFBUF_DestroySj
void SFBUF_DestroySj(void *sfd) {
    SfdPly *h = sfd;
    sfbuf_DestroySjSub(h, 0);
    sfbuf_DestroySjSub(h, 1);
    sfbuf_DestroySjSub(h, 2);
}

void sfbuf_DestroySjSub(SfdPly *h, int index);

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);


// src: DW4 src/cri/sfdbuf.c sfbuf_InitAringBuf
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body = &ent->u.aring;
    sfbuf_InitBufData(ent, 2, *size != 0);
    body->sup.data = *area;
    body->sup.sj = (SfdSj *)*size;
    body->sup.buf = 0;
    body->sup.size = 0;
    body->sup.xsize = 0;
    body->sup.p0 = 0;
    body->ch1.pos = 0;
    body->ch1.len = 0;
    body->wpos = 0;
    body->rpos = 0;
    body->wtot = 0;
    body->rtot = 0;
}

void SFBUF_FixAringBuf(SfdPly *h, int index, int bits, int count, int value);


// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSjBuf
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    SfdBufEnt *ent = &ents[index];
    void *body = ent->u.uoch;
    sfbuf_InitBufData(ent, 3, 1);
    sfbuf_InitUoSj(body);
}


// src: DW4 src/cri/sfdbuf.c sfbuf_InitBufData
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag) {
    ent->mode = state;
    ent->used = flag;
    ent->prepFlg = 0;
    ent->termFlg = 0;
    ent->inTr = 9;
    ent->outTr = 9;
}


// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSj
void sfbuf_InitUoSj(void *body) {
    int *p = body;
    int i = 2;
    do {
        i -= 1;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (i >= 0);
}


// src: DW4 src/cri/sfdbuf.c SFBUF_SetSupplySj
int SFBUF_SetSupplySj(void *sfd, SfdBufInf *inf) {
    SfdPly *h = sfd;
    int index;
    if (sfbuf_ChkSupSj(inf) != 0) {
        return sfd_ReportError(h, 0xFF000408);
    }
    if (SFTRN_IsSetup(h, 1) != 0) {
        index = 0;
    } else if (SFTRN_IsSetup(h, 2) != 0) {
        index = 1;
    } else if (SFTRN_IsSetup(h, 3) != 0) {
        index = 2;
    } else {
        index = 0;
    }
    return sfbuf_SetSupplySjSub(h, inf, index);
}


// src: DW4 src/cri/sfdbuf.c sfbuf_ChkSupSj
int sfbuf_ChkSupSj(SfdBufInf *inf) {
    if (inf->sj == 0) {
        return -1;
    }
    if (inf->data == 0) {
        if (inf->buf == 0) {
            return -1;
        }
        if (inf->size <= 0) {
            return -1;
        }
        if ((int)inf->p0 > 0) {
            return -1;
        }
    }
    return 0;
}

int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);


// src: DW4 src/cri/sfdbuf.c sfbuf_SetSupSj
void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag) {
    int lock;
    sfd_Lock(&lock);
    ent->used = flag;
    memcpy(&body->sup, src, sizeof(SfdBufInf));
    sfbuf_InitConti(&body->dlm);
    body->wtot = 0;
    body->rtot = 0;
    SFPTS_InitPtsQue(&body->ptsque);
    sfd_Unlock(&lock);
}


// src: DW4 src/cri/sfdbuf.c sfbuf_InitConti
void sfbuf_InitConti(SfdBufDlm *cur) {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    cur->pos = 0;
    cur->end = 0;
}

void SFBUF_SetUoch(void *sfd, int index, int slot, void *uoch);

void SFBUF_GetUoch(void *sfd, int index, int slot, void *uoch);

void SFBUF_GetRingSj(SfdPly *h, int index, SfdSj **out);

int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);

int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat);

int SFBUF_RingGetRead(void *sfd, int index, SfdBufStat *stat);


// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddWrite
int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 0);
}


// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddRead
int SFBUF_RingAddRead(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 1);
}

int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);


// src: DW4 src/cri/sfdbuf.c sfbuf_ResetConti
void sfbuf_ResetConti(SfdBufRing *body) {
    SfdBufDlm *cur = &body->dlm;
    SfdSjChunk first;
    SfdSjChunk second;
    char *pos;
    sfbuf_PeekChunk(body->sup.sj, 1, &first, &second);
    pos = cur->pos;
    if (pos < first.data || pos >= first.data + first.len) {
        if (pos < second.data || pos >= second.data + second.len) {
            cur->pos = 0;
            cur->end = 0;
        }
    }
}


// src: DW4 src/cri/sfdbuf.c sfbuf_PeekChunk
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second) {
    int available = sj->vtbl->getNumData(sj, id);
    sj->vtbl->getChunk(sj, id, 0x7FFFFFFF, first);
    if (first->len < available) {
        sj->vtbl->getChunk(sj, id, 0x7FFFFFFF, second);
        sj->vtbl->ungetChunk(sj, id, second);
    } else {
        second->data = 0;
        second->len = 0;
    }
    sj->vtbl->ungetChunk(sj, id, first);
    return available;
}


// src: DW4 src/cri/sfdbuf.c sfbuf_MoveChunk
int sfbuf_MoveChunk(SfdSj *sj, int id, int len) {
    SfdSjChunk ck;
    int other = id == 0;
    sj->vtbl->getChunk(sj, id, len, &ck);
    sj->vtbl->putChunk(sj, other, &ck);
    return ck.len;
}

void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end);

void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end);

int SFBUF_GetRingBufSiz(void *sfd, int index);

int SFBUF_GetRTot(void *sfd, int index);

int SFBUF_GetWTot(void *sfd, int index);

int SFBUF_RingGetSj(void *sfd, int index, SfdSj **out);

void SFBUF_AddRtotSj(void *sfd, int index, int len);

int SFBUF_AringAddWrite(SfdPly *h, int index, int n);

int SFBUF_AringGetWrite(SfdPly *h, int index, SfdBufAringInf *ar);

int SFBUF_AringGetRead(SfdPly *h, int index, SfdBufAringInf *ar);

int SFBUF_AringAddRead(SfdPly *h, int index, int n);


// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmGetWrite
int SFBUF_VfrmGetWrite(void) {
    return 0;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmAddWrite
int SFBUF_VfrmAddWrite(SfdPly *h, int index, int len) {
    /* matching construct: hand search — the store in a do-while(0) statement keeps it ahead of the return value's set */
    do {
        h->pending = 1;
    } while (0);
    return 0;
}

int SFBUF_VfrmGetRead(void *sfd, int index, SfdFrameInfo **frm);

int SFBUF_VfrmAddRead(void *sfd, int index, SfdFrameInfo *frm);

int SFBUF_SetPrepFlg(void *sfd, int index, int value);

int SFBUF_GetPrepFlg(void *sfd, int index);

void SFBUF_SetTermFlg(void *sfd, int index, int value);

int SFBUF_GetTermFlg(void *sfd, int index);

int SFBUF_RingGetDataSiz(void *sfd, int index);

int SFBUF_RingGetFreeSiz(SfdPly *h, int index);

void sfbuf_GetSjPos(SfdSj *sj, int *first, int *second);

void sfbuf_InitSjUuid(void);

int sfbuf_IsSjRbf(SfdSj *sj);

int sfbuf_IsSjMem(SfdSj *sj);

long sfbuf_MergeTotal(long total, unsigned int low);
