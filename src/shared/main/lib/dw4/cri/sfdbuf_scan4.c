// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfbuf_GetStat func_00166D40
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00166D40 sfbuf_RingGetSub
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);

int sfbuf_GetStat(SfdPly *h, int index, SfdBufStat *stat, int id);

// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetWrite
int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat)  {
    SfdPly *h = sfd;
    return sfbuf_GetStat(h, index, stat, 0);
}
