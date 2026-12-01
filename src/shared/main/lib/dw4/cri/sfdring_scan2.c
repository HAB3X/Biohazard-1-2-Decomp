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


/* matching construct: variant search — statement order; the unit compiler (Sony EE GCC 2.96 -O2 -G0) schedules the last independent store of the body into the return delay slot and keeps the rest in source order, so the stores are written in retail's emitted order */
// src: DW4 src/cri/sfdring.c SFPTS_InitPtsQue
void SFPTS_InitPtsQue(void *ringp) {
    SfdRing *ring = ringp;
    ring->items = 0;
    ring->size = 0;
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

int SFD_SetVideoPts(void *sfd, void *data, int size);

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);


/* Outbreak's leaves the full flag alone: its queue writer takes the ring and the item only */
// src: DW4 src/cri/sfdring.c SFPTS_WritePtsQue
int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full) {
    SfdPly *h = sfd;
    SfdRing *ring;
    if (item->pos < 0) {
        return 0;
    }
    ring = &h->buf[index].u.ring.ptsque;
    if (ring->items == 0) {
        return 0;
    }
    if (((int (*)(SfdRing *, SfdItem *))sfpts_WritePtsQueSub)(ring, item) == -1) {
        return sfd_ReportError(h, 0xFF000421);
    }
    return 0;
}

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);

int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out);

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);

int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

int SFPTS_IsPtsQueFull(void *sfd, int index);
