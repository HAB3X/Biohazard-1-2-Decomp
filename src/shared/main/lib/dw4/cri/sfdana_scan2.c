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

int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);

void sfcre_SetDflCreInf(SfdAnaInf *inf);

int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);

int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

/* matching construct: manual — declared int with no return statement (implicit-int style), which keeps the final call a jal */
// src: DW4 src/cri/sfdana.c sfcre_AnalyCreInf
int sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf)  {
    sfcre_SetDflCreInf(inf);
    if (sfcre_AnalyMps(buf, size, inf) == 0 /* Outbreak's checks no reserved stream */
        && sfcre_AnalyMpv(buf, size, inf) == 0 && sfcre_AnalyAdx(buf, size, inf) == 0) {
        sfana_ChkMpa(buf, size, inf);
    }
}

void sfcre_SetDflCreInf(SfdAnaInf *inf);

int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);

int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);

int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);
