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


// src: DW4 src/cri/sfdring.c sfpts_SetupPtsQue
void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size) {
    /* Outbreak's: aligned to 4, a word less, 12-byte items */
    char *base = (char *)((((unsigned int)buffer + 3) >> 2) << 2);
    int usable = size - 4;
    memset(base, 0, usable);
    ring->items = (SfdItem *)base;
    ring->size = usable / 12;
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full);

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);

int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out);

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);

int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

int SFPTS_IsPtsQueFull(void *sfd, int index);
