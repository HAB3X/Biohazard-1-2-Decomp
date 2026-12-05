// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);

void sfbuf_ResetConti(SfdBufRing *body);

int sfbuf_MoveChunk(SfdSj *sj, int id, int len);

void SFLIB_LockCs(int *cs);

void SFLIB_UnlockCs(int *cs);

// src: DW4 src/cri/sfdbuf.c sfbuf_RingAddSub
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id)  {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    SfdSj *sj = body->sup.sj;
    int ret = 0;
    int moved;
    int rest;
    int cs;
    if (len == 0)
        return 0;
    if (ent->used == 0 || sj == 0)
        return 0;
    /* Outbreak's moves the chunks inside the library's lock */
    SFLIB_LockCs(&cs);
    moved = sfbuf_MoveChunk(sj, id, len);
    if (moved < len) {
        rest = len - moved;
        if (sfbuf_MoveChunk(sj, id, rest) < rest)
            ret = sfd_ReportError(h, 0xFF00040B);
    }
    if (id == 1) {
        if (index == id)
            sfbuf_ResetConti(body);
        if (body->rtot >= 0)
            body->rtot += len;
    } else {
        if (body->wtot >= 0)
            body->wtot += len;
    }
    h->pending = 1;
    SFLIB_UnlockCs(&cs);
    return ret;
}

void sfbuf_ResetConti(SfdBufRing *body);

int sfbuf_MoveChunk(SfdSj *sj, int id, int len);
