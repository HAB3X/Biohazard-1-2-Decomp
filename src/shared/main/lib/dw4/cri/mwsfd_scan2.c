// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mwsfd_sfd_iprm mwsfd_initsfdpara
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sj.h"
#define SFD_VERSION_WORK 11136 /* sizeof(SfdPly) in Outbreak */

extern SfdInitPrm mwsfd_sfd_iprm;

extern char mwsfd_sfd_version[];

extern char E011081_mwPlySfdInit_Not_compatible_SFD_Version[];

int mwPlySfdInit(int arg);

int MWSFLIB_SetErrCode(int code);

/* checks the SFD library version, initialises it and installs the error callback */
// src: DW4 src/cri/mwsfd.c mwPlySfdInit
int mwPlySfdInit(int arg)  {
    SfdInitPrm prm = mwsfd_sfd_iprm;
    int result;

    prm.vrate = arg;
    if (SFD_IsHnSize(mwsfd_sfd_version, SFD_VERSION_WORK) != 1) {
        MWSFSVM_Error(E011081_mwPlySfdInit_Not_compatible_SFD_Version);
        return -1;
    }
    if (SFD_Init(&prm) != 0) {
        return MWSFLIB_SetErrCode(-301);
    }
    result = SFD_SetErrFn(0, MWSFLIB_SfdErrFunc, 0);
    if (result != 0) {
        result = MWSFLIB_SetErrCode(-303);
    }
    return result;
}

void MWSFLIB_SfdErrFunc(void *obj, int code);
