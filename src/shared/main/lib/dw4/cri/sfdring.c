// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/sfdring.c SFD_SetVideoPts
int SFD_SetVideoPts(void *sfd, void *data, int size) {
    SfdPly *h = sfd;
    if (data == 0 || size <= 0) {
        return 0;
    }
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000165);
    }
    sfpts_SetupPtsQue(&h->buf[1].u.ring.ptsque, data, size);
    return 0;
}

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);

int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full);

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item, int *full);

int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out);

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);

int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

int SFPTS_IsPtsQueFull(void *sfd, int index);
