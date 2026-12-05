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

void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index);

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

// src: DW4 src/cri/sfdbuf.c sfbuf_InitVfrmBuf
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index)  {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufInf *inf = &ents[index].u.vfrm;
    int i;
    sfbuf_InitBufData(&ents[index], 1, *size != 0);
    inf->data = *area;
    inf->sj = (SfdSj *)*size;
    inf->buf = 0;
    inf->size = 0;
    inf->xsize = (int)h->vfrm;
    for (i = 15; i >= 0; i--) {
        h->vfrm[i].used = 0;
    }
}

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingBufSiz
int SFBUF_GetRingBufSiz(void *sfd, int index)  {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.sup.size;
}

// src: DW4 src/cri/sfdbuf.c SFBUF_GetRTot
int SFBUF_GetRTot(void *sfd, int index)  {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.rtot;
}

// src: DW4 src/cri/sfdbuf.c SFBUF_SetPrepFlg
int SFBUF_SetPrepFlg(void *sfd, int index, int value)  {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->prepFlg = value;
}

// src: DW4 src/cri/sfdbuf.c SFBUF_SetTermFlg
void SFBUF_SetTermFlg(void *sfd, int index, int value)  {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->termFlg = value;
}

// src: DW4 src/cri/sfdbuf.c SFBUF_GetTermFlg
int SFBUF_GetTermFlg(void *sfd, int index)  {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->termFlg;
}
