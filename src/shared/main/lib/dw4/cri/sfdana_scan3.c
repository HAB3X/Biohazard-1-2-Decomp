// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"
#include "dw4/cri/sfd.h"

extern char sfmpv_handler[];

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);

void SFLIB_LockCs(int *cs);

void SFLIB_UnlockCs(int *cs);

/* Outbreak's takes the library's lock and drops a video too big for its decoder (1621 macroblocks and more) */
// src: DW4 src/cri/sfdana.c SFD_AnalyCreInf
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf)  {
    int cs[4];

    SFLIB_LockCs(cs);
    sfcre_AnalyCreInf(buf, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->packSize == -1) {
        inf->found = 1;
    }
    if (inf->video == sfmpv_handler && ((inf->width + 15) / 16) * ((inf->height + 15) / 16) >= 0x655) {
        inf->video = 0;
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->isAv = 1;
    }
    SFLIB_UnlockCs(cs);
}

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);
