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

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

// src: DW4 src/cri/sfdbuf.c SFBUF_InitHn
int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm)  {
    SfdPly *h = sfd;
    int *sizes = prm->bufSize;
    char *areas[8];
    int ret;
    int r0;
    int r1;
    sfbuf_MakeBufPtr(areas, sizes, prm->bufWork);
    /* Outbreak's makes the three joints, then reports any that failed */
    r0 = sfbuf_InitRingSj(ents, areas, sizes, 0, sizes[0] % prm->unit);
    r1 = sfbuf_InitRingSj(ents, areas, sizes, 1, 2048);
    ret = sfbuf_InitRingSj(ents, areas, sizes, 2, 0);
    if (r0 != 0 || r1 != 0 || ret != 0)
        return sfd_ReportError(h, 0xFF00040A);
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 3);
    sfbuf_InitAringBuf(ents, areas, sizes, 4);
    sfbuf_InitVfrmBuf(h, ents, areas, sizes, 5);
    sfbuf_InitAringBuf(ents, areas, sizes, 6);
    sfbuf_InitUoSjBuf(ents, areas, sizes, 7);
    return 0;
}

void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base);

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index);
