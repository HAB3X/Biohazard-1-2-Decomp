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

int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra);

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

// src: DW4 src/cri/sfdbuf.c sfbuf_InitRingSj
int sfbuf_InitRingSj(SfdBufEnt *ents, char **areas, int *sizes, int index, int extra)  {
    SfdBufInf inf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    int size;
    int state;
    int flag;
    int status;
    /* matching construct: manual — advancing the two table pointers (not indexing) gives retail's address arithmetic */
    sizes += index;
    areas += index;
    size = *sizes;
    if (size == 0) {
        flag = 0;
        state = 4;
    } else {
        flag = 1;
        state = 5;
        status = sfbuf_CreateSj(&inf, *areas, size, extra);
        if (status == 0) {
            return -1; /* Outbreak's: no joint was made */
        }
        sfbuf_SetSupSj(body, &inf, ent, 1);
    }
    sfbuf_InitBufData(ent, state, flag);
    return 0;
}

int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra);

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);
