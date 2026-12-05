// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsGetDevName_1_vtbl_error[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsGetDevName
char *cvFsGetDevName(CvFsHandle *hdl)  {
    int i;

    if (hdl == 0) {
        cvFsError(cvFsGetDevName_1_vtbl_error);
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl == hdl->vtbl) {
            break;
        }
    }
    /* Retail does not check for a miss: it returns the name past the table. */
    return cvfs_devices[i].name;
}
