// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf.c */
/* CRI Sofdec buffers (SFBUF): setting the buffers up, ring buffer positions and stream joints.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/string_2.h"
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_DestroySjSub(SfdPly *h, int index);
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);
void sfbuf_InitUoSj(SfdUoch *uoch);
int sfbuf_ChkSupSj(SfdBufInf *inf);
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);
void sfbuf_InitConti(SfdBufDlm *cur);
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);

/* Cuts a new movie decoder's data memory into its 8 areas (see SFBUF_InitHn), one after another, by their sizes in
   bytes. SFBUF_InitHn calls it when a movie player is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_MakeBufPtr
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base) {
    int i;
    for (i = 0; i < 8; i++) {
        areas[i] = base;
        base += sizes[i];
    }
}

/* Frees the pipes (CRI's holders for data passing from one part to the next) of the decoder's three ring areas: the
   file as read, the picture track and the sound track. SFD_Destroy calls it when a movie player is freed, and
   sfply_ResetHn when one is reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_DestroySj
void SFBUF_DestroySj(void *sfd) {
    SfdPly *h = sfd;
    sfbuf_DestroySjSub(h, 0);
    sfbuf_DestroySjSub(h, 1);
    sfbuf_DestroySjSub(h, 2);
}

/* Clears one of the decoder's two sound areas (area kind 2). Its memory and size are noted now; the size is kept for
   the moment in the place that later holds the pipe, since a sound area has no pipe. Its layout (bits a value,
   channels) is filled in later by SFBUF_FixAringBuf, when the sound's details are known. An area of size 0 is marked
   not in use. SFBUF_InitHn calls it for areas 4 and 6.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Clears the area record of the 3 extra outputs (area kind 3: data other than pictures and sound, passed to the game).
   SFBUF_InitHn calls it for area 7.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSjBuf
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    SfdBufEnt *ent = &ents[index];
    SfdUoch *uoch = ent->u.uoch;

    sfbuf_InitBufData(ent, 3, 1);
    sfbuf_InitUoSj(uoch);
}

/* Sets an area's kind (`state`: 1 picture, 2 sound, 3 extra outputs, 4 a ring waiting for the game to supply its
   memory, 5 a ring with memory of its own) and whether it is in use, with no stage plugged into either end (9, one past
   the last of the decoder's 9 stages, 0 to 8) and nothing marked ready or ended. The area set-up functions call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitBufData
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag) {
    ent->mode = state;
    ent->used = flag;
    ent->prepFlg = 0;
    ent->termFlg = 0;
    ent->inTr = 9;
    ent->outTr = 9;
}

/* Clears the 3 extra outputs: no pipe, no stretch, no value. sfbuf_InitUoSjBuf calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSj
void sfbuf_InitUoSj(SfdUoch *uoch) {
    int i;

    for (i = 0; i < 3; i++) {
        uoch[i].sj = 0;
        uoch[i].begin = 0;
        uoch[i].end = 0;
        uoch[i].arg = 0;
    }
}

/* Plugs in the pipe the game supplies as the movie's input (for a movie fed from memory rather than the disc). It goes
   to the area in front of whichever stage comes first in this decoder: the splitter (stage 1), the picture decoder (2)
   or the sound (3). Out: 0; error 0xFF000408 (part 0x00, the movie decoder) for a supply that is not complete.
   SFD_SetSupplySj passes the game's pipe on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetSupplySj
int SFBUF_SetSupplySj(void *sfd, SfdBufInf *inf) {
    SfdPly *h = sfd;
    int index;
    if (sfbuf_ChkSupSj(inf) != 0) {
        return SFLIB_SetErr(h, 0xFF000408);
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

/* Checks a supplied input: it must have a pipe and, when it has no plain memory area, a ring with a memory place, a
   size above 0 and no first-channel place set. Out: 0 when fine, -1 when not. SFBUF_SetSupplySj calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Puts a supplied input into a ring area's record and clears the area's byte counts, its remembered start mark and its
   list of time stamps. It holds the decoder's lock (SFLIB_LockCs: a marker only one job can hold at a time) meanwhile,
   so the decoding job never sees the record half-changed. sfbuf_InitRingSj and sfbuf_SetSupplySjSub call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Forgets the start mark (the 4-byte mark that begins each pack or packet in the movie data) last found in an area.
   sfbuf_SetSupSj calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitConti
void sfbuf_InitConti(SfdBufDlm *cur) {
    cur->pos = 0;
    cur->end = 0;
}

/* Tells a ring area that `len` bytes were written into it. `tail` is not used. Out: 0, or an error from
   sfbuf_RingAddSub. sfsup_AddWrite and sfmps_CopyDstBuft call it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddWrite
int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 0);
}

/* Tells a ring area that `len` bytes were read out of it. Out: 0, or an error from sfbuf_RingAddSub. The sound,
   splitter and picture stages call it while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddRead
int SFBUF_RingAddRead(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 1);
}

/* Forgets the start mark found in a ring area once the reading has moved past it (the mark no longer lies in either
   piece of waiting data). sfbuf_RingAddSub calls it after each read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Looks at the one or two pieces that make up one side of a pipe (`id` 1 the waiting data, 0 the free room; a ring's
   side can wrap round the end, so it comes in two pieces), and puts them back untouched. Out: how many bytes that side
   holds. sfbuf_RingGetSub and sfbuf_ResetConti call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Moves up to `len` bytes from one side of a pipe to the other (waiting data to free room, or the reverse). Out: how
   many were moved; only one piece is moved at a time. sfbuf_RingAddSub calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_MoveChunk
int sfbuf_MoveChunk(SfdSj *sj, int id, int len) {
    SfdSjChunk ck;
    int other = id == 0;
    sj->vtbl->getChunk(sj, id, len, &ck);
    sj->vtbl->putChunk(sj, other, &ck);
    return ck.len;
}

/* A picture area's "where can I write?" step. Pictures are not written through this call (the picture decoder fills its
   picture stores itself and reports them with SFBUF_VfrmAddWrite), so there is nothing to give. Out: always 0. No code
   in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmGetWrite
int SFBUF_VfrmGetWrite(void) {
    return 0;
}

/* Notes that a picture was written, so the decoder's next round knows there is work to do. Out: always 0. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmAddWrite
int SFBUF_VfrmAddWrite(SfdPly *h, int index, int len) {
    h->pending = 1;
    return 0;
}
