// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsGetFsys64Info_1_handle_error[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsGetFsys64Info
int cvFsGetFsys64Info(CvFsHandle *hdl)  {
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetFsys64Info_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FSYS64_INFO, 0, 0);
    }
    return result;
}
