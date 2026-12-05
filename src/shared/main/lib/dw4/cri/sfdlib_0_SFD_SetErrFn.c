// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/svm.h"

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);

int sfd_ReportError(void *sfd, int code);

// src: DW4 src/cri/sfdlib.c SFD_SetErrFn
int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj)  {
    SfdPly *hn = sfd;

    if (hn == 0) {
        sfd_SetErrFn(&sfd_lib.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000101);
        }
        sfd_SetErrFn(&hn->err, func, obj);
    }
    return 0;
}

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);

int SFLIB_CheckHn(void *sfd);
