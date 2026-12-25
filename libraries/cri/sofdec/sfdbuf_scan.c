// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan.c */
/* CRI Sofdec buffers (SFBUF): supplies, user outputs, delimiters, totals, audio rings and frames.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfdBufAringInf {
    char *buf;          /* 0 */
    int size;           /* 4: up to 8 the samples are bytes, else halfwords */
    int xsize;          /* 8 */
    int len[2];         /* 12: the two areas' lengths in samples */
    char *ptr[2][2];    /* 20: [area][channel] */
    int wtot;           /* 36 */
    int rtot;           /* 40 */
} SfdBufAringInf;

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

/* Frees one ring area's pipe, if the area made its own (kind 5); a pipe the game supplied (kind 4) is the game's to
   free. SFBUF_DestroySj calls it for each of the three rings.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Gives a sound area its layout once the sound's details are known: `bits` for each sound value and `count` channels.
   With two channels or more the memory is cut in half, one half for each of the first two channels. The details go into
   fields the sound area uses for them though they are named for a ring's details (size, xsize, buf, p0). No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Puts a supplied input into a ring area that has no memory of its own (kind 4). Supplying one to an area that has its
   own is a mistake: it records error 0xFF000409 (part 0x00, the movie decoder) and gives it back. SFBUF_SetSupplySj
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_SetSupplySjSub
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    if (ent->mode != 4) {
        return SFLIB_SetErr(h, 0xFF000409);
    }
    sfbuf_SetSupSj(body, inf, ent, inf->sj != 0);
    return 0;
}

/* Stores one extra output's details (its pipe and the stretch it covers) in area `index`'s list of 3. sfuo_InitInf,
   SFD_SetSystemUsrSj and SFD_SetUsrSj call it.
   Code note: the place in the list is reached by adding `slot` to the list's start, not with [slot], only so the
   rebuild matches the original byte for byte; the game behaves the same.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetUoch
void SFBUF_SetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *slots = ent->u.uoch;

    slots += slot;
    memcpy(slots, uoch, sizeof(SfdUoch));
}

/* Reads one extra output's details from area `index`'s list of 3. sfmps_PutUoch calls it when the splitter hands extra
   data on.
   Code note: written as in SFBUF_SetUoch, for the same reason.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetUoch
void SFBUF_GetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *slots = ent->u.uoch;

    slots += slot;
    memcpy(uoch, slots, sizeof(SfdUoch));
}

/* Gives a ring area's pipe. No code in either game calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingSj
void SFBUF_GetRingSj(SfdPly *h, int index, SfdSj **out) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    *out = ent->u.ring.sup.sj;
}

/* Gives the start mark the reading stage last found in a ring area, and how far the data was searched for it. It holds
   the decoder's lock (a marker only one job can hold at a time) while it reads, so the two values always belong
   together. sfmpv_GetActiveSize calls it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Keeps the start mark the reading stage found in a ring area, and how far the data was searched for it, holding the
   decoder's lock while it writes. sfmpv_GetActiveSize calls it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Gives how many bytes have been written to a ring area in all. When only the reads were counted, the answer is the
   bytes read plus what is still waiting. A count that has run past the largest whole number (gone negative) gives the
   largest, 0x7FFFFFFF. sfply_FixAvPlay, sfmps_IsPrepEnd and sfmpv_IsVbvEnough ask it while a movie gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Gives a ring area's pipe. Out: 0; error 0xFF000401 (part 0x00, the movie decoder: the area is not in use), recorded
   and given back, with the pipe set to 0. sfmpv_DecodeOneUnit calls it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetSj
int SFBUF_RingGetSj(void *sfd, int index, SfdSj **out) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent;
    *out = 0;
    ent = &ents[index];
    if (ent->used == 0) {
        return SFLIB_SetErr(h, 0xFF000401);
    }
    *out = ent->u.ring.sup.sj;
    return 0;
}

/* Adds `len` to a ring area's count of bytes read, for data a stage took straight from the pipe. A count that has run
   past the largest whole number (gone negative) is left alone. sfmpv_AddRtotSj calls it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AddRtotSj
void SFBUF_AddRtotSj(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    SfdBufRing *body = &h->buf[index].u.ring;
    if (body->rtot >= 0) {
        body->rtot += len;
    }
}

/* Tells a sound area that `n` sound values were written into it: moves the write place on, going round at the end, and
   marks the decoder as having work to do. Writing past what has not been read yet is a mistake: error 0xFF000406 (part
   0x00, the movie decoder). Out: 0; that error; or error 0xFF000401 for an area that is not in use. No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddWrite
int SFBUF_AringAddWrite(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0) {
        return 0;
    }
    if (ent->used == 0) {
        return SFLIB_SetErr(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->wpos + n;
    body->wpos = pos;
    if (pos >= body->ch1.len) {
        body->wpos = pos - body->ch1.len;
    }
    body->wtot += n;
    if (body->rtot + body->ch1.len < body->wtot) {
        ret = SFLIB_SetErr(h, 0xFF000406);
    }
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}

/* Says where new sound values can be written in a sound area: up to two pieces (the area is a ring), with a place for
   each of the two channels in each piece. A full area gives two empty pieces. Out: 0; error 0xFF000401 (part 0x00, the
   movie decoder) for an area that is not in use. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
        return SFLIB_SetErr(h, 0xFF000401);
    }
    body = &ent->u.aring;
    /* Step 1. Take a copy of the area's details with the lock held. */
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
    /* Step 2. Work out the pieces: none when full; one when the free room does not go round the end; two when it
       does. Values wider than 8 bits take two bytes each. */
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

/* Says where the waiting sound values lie in a sound area: up to two pieces (the area is a ring), with a place for each
   of the two channels in each piece. An empty area gives two empty pieces. Out: 0; error 0xFF000401 (part 0x00, the
   movie decoder) for an area that is not in use. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
        return SFLIB_SetErr(h, 0xFF000401);
    }
    body = &ent->u.aring;
    /* Step 1. Take a copy of the area's details with the lock held. */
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
    /* Step 2. Work out the pieces: none when empty; one when the data does not go round the end; two when it does.
       Values wider than 8 bits take two bytes each. */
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

/* Tells a sound area that `n` sound values were read out of it: moves the read place on, going round at the end, and
   marks the decoder as having work to do. Reading past what has been written is a mistake: error 0xFF000407 (part 0x00,
   the movie decoder). Out: 0; that error; or error 0xFF000401 for an area that is not in use. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddRead
int SFBUF_AringAddRead(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0) {
        return 0;
    }
    if (ent->used == 0) {
        return SFLIB_SetErr(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->rpos + n;
    body->rpos = pos;
    if (pos >= body->ch1.len) {
        body->rpos = pos - body->ch1.len;
    }
    body->rtot += n;
    if (body->wtot < body->rtot) {
        ret = SFLIB_SetErr(h, 0xFF000407);
    }
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}

/* Gets the next decoded picture from a picture area. An area not in use (no memory of its own) asks the stage that
   makes the pictures for one, through step 11 of that stage's table of steps ("give a picture"); an area in use gives
   nothing here. Out: what that stage answers, else 0. SFVOM_GetRead calls it when the game asks for the next picture to
   show.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Gives a decoded picture back once it has been shown. An area not in use (no memory of its own) hands it to the stage
   that made it, through step 12 of that stage's table of steps ("picture done"). Either way it marks the decoder as
   having work to do. Out: what that stage answers, else 0. fn_12_2FB5C (SFVOM_AddRead, which spells it fn_12_21D70)
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Says whether an area is marked ready (enough in it for the movie to start): 1 when it is. The stages' ready checks
   (sfadxt_ChkPrepFlg, sfuo_ChkPrepFlg, sfvom_ChkPrepFlg and others) ask it while a movie gets ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetPrepFlg
int SFBUF_GetPrepFlg(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->prepFlg;
}
