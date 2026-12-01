// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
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

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);

void SFBUF_DestroySj(void *sfd);


// src: DW4 src/cri/sfdbuf.c sfbuf_DestroySjSub
void sfbuf_DestroySjSub(SfdPly *h, int index) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufInf *inf = &ent->u.ring.sup;
    SfdSj *sj;
    if (ent->mode == 5) {
        sj = inf->sj;
        if (sj != 0) {
            sj->vtbl->destroy(sj);
            inf->sj = 0;
        }
    }
}

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);


// src: DW4 src/cri/sfdbuf.c SFBUF_FixAringBuf
void SFBUF_FixAringBuf(SfdPly *h, int index, int bits, int count, int value) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body = &ent->u.aring;
    SfdBufInf *inf = &body->sup;
    int size;
    char *data;
    int bytes;
    size = (int)inf->sj;
    data = inf->data;
    if (count >= 2) {
        size /= count;
    }
    bytes = (bits + 7) / 8;
    inf->size = bits;
    inf->xsize = count;
    inf->buf = (char *)value;
    inf->p0 = data;
    body->ch1.pos = data + size;
    body->ch1.len = size / bytes;
}

void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

void sfbuf_InitUoSj(void *body);

int SFBUF_SetSupplySj(void *sfd, SfdBufInf *inf);

int sfbuf_ChkSupSj(SfdBufInf *inf);


// src: DW4 src/cri/sfdbuf.c sfbuf_SetSupplySjSub
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    if (ent->mode != 4) {
        return sfd_ReportError(h, 0xFF000409);
    }
    sfbuf_SetSupSj(body, inf, ent, inf->sj != 0);
    return 0;
}

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

void sfbuf_InitConti(SfdBufDlm *cur);


// src: DW4 src/cri/sfdbuf.c SFBUF_SetUoch
void SFBUF_SetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    char *slots = (char *)ent->u.uoch;
    slots += slot * 16; /* matching construct: manual — advancing the pointer keeps retail's base-first address sum */
    memcpy(slots, uoch, 16);
}


// src: DW4 src/cri/sfdbuf.c SFBUF_GetUoch
void SFBUF_GetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    char *slots = (char *)ent->u.uoch;
    slots += slot * 16; /* matching construct: manual — advancing the pointer keeps retail's base-first address sum */
    memcpy(uoch, slots, 16);
}


// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingSj
void SFBUF_GetRingSj(SfdPly *h, int index, SfdSj **out) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    *out = ent->u.ring.sup.sj;
}

int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);

int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat);

int SFBUF_RingGetRead(void *sfd, int index, SfdBufStat *stat);

int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail);

int SFBUF_RingAddRead(void *sfd, int index, int len);

int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);

void sfbuf_ResetConti(SfdBufRing *body);

int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);

int sfbuf_MoveChunk(SfdSj *sj, int id, int len);


// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetDlm
void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end) {
    SfdPly *h = sfd;
    int lock;
    SfdBufDlm *cur = &h->buf[index].u.ring.dlm;
    sfd_Lock(&lock);
    *pos = cur->pos;
    *end = cur->end;
    sfd_Unlock(&lock);
}


// src: DW4 src/cri/sfdbuf.c SFBUF_RingSetDlm
void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end) {
    SfdPly *h = sfd;
    int lock;
    SfdBufDlm *cur = &h->buf[index].u.ring.dlm;
    sfd_Lock(&lock);
    cur->pos = pos;
    cur->end = end;
    sfd_Unlock(&lock);
}

int SFBUF_GetRingBufSiz(void *sfd, int index);

int SFBUF_GetRTot(void *sfd, int index);


// src: DW4 src/cri/sfdbuf.c SFBUF_GetWTot
int SFBUF_GetWTot(void *sfd, int index) {
    SfdPly *h = sfd;
    int lock;
    SfdBufRing *body = &h->buf[index].u.ring;
    int count;
    int pending;
    sfd_Lock(&lock);
    count = body->wtot;
    pending = body->rtot;
    if (count == 0 && pending != 0) {
        count = pending + body->sup.sj->vtbl->getNumData(body->sup.sj, 1);
    }
    if (count < 0) {
        count = 0x7FFFFFFF;
    }
    sfd_Unlock(&lock);
    return count;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetSj
int SFBUF_RingGetSj(void *sfd, int index, SfdSj **out) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent;
    *out = 0;
    ent = &ents[index];
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    *out = ent->u.ring.sup.sj;
    return 0;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_AddRtotSj
void SFBUF_AddRtotSj(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    SfdBufRing *body = &h->buf[index].u.ring;
    if (body->rtot >= 0) {
        body->rtot += len;
    }
}


// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddWrite
int SFBUF_AringAddWrite(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0)
        return 0;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->wpos + n;
    body->wpos = pos;
    if (pos >= body->ch1.len)
        body->wpos = pos - body->ch1.len;
    body->wtot += n;
    if (body->rtot + body->ch1.len < body->wtot)
        ret = sfd_ReportError(h, 0xFF000406);
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_AringGetWrite
int SFBUF_AringGetWrite(SfdPly *h, int index, SfdBufAringInf *ar) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    char *buf;
    char *ch0;
    char *ch1;
    int size;
    int xsize;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    buf = body->sup.buf;
    size = body->sup.size;
    xsize = body->sup.xsize;
    ch0 = body->sup.p0;
    ch1 = body->ch1.pos;
    len = body->ch1.len;
    wpos = body->wpos;
    rpos = body->rpos;
    wtot = body->wtot;
    rtot = body->rtot;
    sfd_Unlock(&lock);
    ar->buf = buf;
    ar->size = size;
    ar->xsize = xsize;
    ar->wtot = wtot;
    ar->rtot = rtot;
    if (wtot >= rtot + len) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (wpos < rpos) {
        ar->len[0] = rpos - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = rpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_AringGetRead
int SFBUF_AringGetRead(SfdPly *h, int index, SfdBufAringInf *ar) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    char *buf;
    char *ch0;
    char *ch1;
    int size;
    int xsize;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    buf = body->sup.buf;
    size = body->sup.size;
    xsize = body->sup.xsize;
    ch0 = body->sup.p0;
    ch1 = body->ch1.pos;
    len = body->ch1.len;
    wpos = body->wpos;
    rpos = body->rpos;
    wtot = body->wtot;
    rtot = body->rtot;
    sfd_Unlock(&lock);
    ar->buf = buf;
    ar->size = size;
    ar->xsize = xsize;
    ar->wtot = wtot;
    ar->rtot = rtot;
    if (rtot >= wtot) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (rpos < wpos) {
        ar->len[0] = wpos - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = wpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddRead
int SFBUF_AringAddRead(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0)
        return 0;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->rpos + n;
    body->rpos = pos;
    if (pos >= body->ch1.len)
        body->rpos = pos - body->ch1.len;
    body->rtot += n;
    if (body->wtot < body->rtot)
        ret = sfd_ReportError(h, 0xFF000407);
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}

int SFBUF_VfrmGetWrite(void);

int SFBUF_VfrmAddWrite(SfdPly *h, int index, int len);


// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmGetRead
int SFBUF_VfrmGetRead(void *sfd, int index, SfdFrameInfo **frm) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    if (ent->used == 0) {
        return SFTRN_CallTrtTrif(h, ent->inTr, 11, (int)frm, 0);
    }
    return 0;
}


// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmAddRead
int SFBUF_VfrmAddRead(void *sfd, int index, SfdFrameInfo *frm) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    int result = 0;
    if (ent->used == 0) {
        result = SFTRN_CallTrtTrif(h, ent->inTr, 12, (int)frm, 0);
    }
    h->pending = 1;
    return result;
}

int SFBUF_SetPrepFlg(void *sfd, int index, int value);


// src: DW4 src/cri/sfdbuf.c SFBUF_GetPrepFlg
int SFBUF_GetPrepFlg(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->prepFlg;
}

void SFBUF_SetTermFlg(void *sfd, int index, int value);

int SFBUF_GetTermFlg(void *sfd, int index);

int SFBUF_RingGetDataSiz(void *sfd, int index);

int SFBUF_RingGetFreeSiz(SfdPly *h, int index);

void sfbuf_GetSjPos(SfdSj *sj, int *first, int *second);

void sfbuf_InitSjUuid(void);

int sfbuf_IsSjRbf(SfdSj *sj);

int sfbuf_IsSjMem(SfdSj *sj);

long sfbuf_MergeTotal(long total, unsigned int low);
