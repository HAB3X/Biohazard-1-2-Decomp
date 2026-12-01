// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);
int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);
void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

void SFPTS_InitPtsQue(void *ringp);

int SFD_SetVideoPts(void *sfd, void *data, int size);

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);

int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full);

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);


// src: DW4 src/cri/sfdring.c SFPTS_ReadPtsQue
int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out) {
    /* matching construct: table base taken into a local before indexing */
    SfdBufEnt *entries = h->buf;
    SfdBufEnt *entry;
    SfdRing *ring;
    SfdBufInf *info;
    unsigned int span;
    unsigned int base;
    out->pos = -1;
    entry = &entries[index];
    ring = &entry->u.ring.ptsque;
    info = &entry->u.ring.sup;
    span = info->size;
    base = (unsigned int)info->buf;
    if (ring->items == 0) {
        return 0;
    }
    sfpts_ReadPtsQueSub(ring, pos < base + span ? pos : pos - span, out, base, span);
    return 0;
}


// src: DW4 src/cri/sfdring.c sfpts_ReadPtsQueSub
void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span) {
    int skip;
    int rd;
    if (ring->count == 0) {
        return;
    }
    skip = sfpts_SearchPtsQue(ring, pos, base, span);
    if (skip == -1) {
        return;
    }
    rd = ring->rd + skip;
    if (rd >= ring->size) {
        rd -= ring->size;
    }
    ring->rd = rd;
    ring->count -= skip;
    *out = ring->items[rd];
}


// src: DW4 src/cri/sfdring.c sfpts_SearchPtsQue
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span) {
    int size = ring->size;
    unsigned int end = base + span;
    int rd = ring->rd;
    int n;
    SfdItem *item;
    unsigned int start;
    unsigned int stop;
    for (n = 0; n < ring->count; n++) {
        item = &ring->items[rd];
        start = item->addr;
        stop = start + item->size;
        if (stop <= end) {
            if (pos >= start && pos < stop) {
                return n;
            }
        } else if ((pos >= start && pos < end) || (pos >= base && pos < stop - span)) {
            return n;
        }
        rd = (rd + 1 < size) ? rd + 1 : rd + 1 - size;
    }
    return -1;
}

int SFPTS_IsPtsQueFull(void *sfd, int index);
