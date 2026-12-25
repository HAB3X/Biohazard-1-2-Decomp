// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan3.c */
/* CRI Sofdec buffers (SFBUF): moving a ring buffer's positions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_ResetConti(SfdBufRing *body);
int sfbuf_MoveChunk(SfdSj *sj, int id, int len);
void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);

/* Tells a ring area that `len` bytes were written (`id` 0) or read (`id` 1): it moves that many bytes from one side of
   its pipe to the other (free room to waiting data, or back), in up to two pieces since the ring wraps round its end,
   and adds `len` to the area's running total. After a read from area 1 (the picture track) the remembered start mark is
   forgotten once the reading has passed it. The work is done holding the decoder's lock (SFLIB_LockCs: a marker only
   one job can hold at a time), and the decoder is marked as having work to do. Fewer bytes there than claimed is a
   mistake: error 0xFF00040B (part 0x00, the movie decoder). Out: 0, or that error; an area not in use, or a move of 0
   bytes, does nothing. SFBUF_RingAddWrite and SFBUF_RingAddRead call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c sfbuf_RingAddSub
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    SfdSj *sj = body->sup.sj;
    int ret = 0;
    int moved;
    int rest;
    int cs;
    if (len == 0) {
        return 0;
    }
    if (ent->used == 0 || sj == 0) {
        return 0;
    }
    SFLIB_LockCs(&cs);
    moved = sfbuf_MoveChunk(sj, id, len);
    if (moved < len) {
        rest = len - moved;
        if (sfbuf_MoveChunk(sj, id, rest) < rest) {
            ret = SFLIB_SetErr(h, 0xFF00040B);
        }
    }
    if (id == 1) {
        if (index == id) {
            sfbuf_ResetConti(body);
        }
        if (body->rtot >= 0) {
            body->rtot += len;
        }
    } else {
        if (body->wtot >= 0) {
            body->wtot += len;
        }
    }
    h->pending = 1;
    SFLIB_UnlockCs(&cs);
    return ret;
}
