// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsGetStat_1_handle_error[];

extern char cvFsGetStat_2_vtbl_error[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsGetStat
int cvFsGetStat(CvFsHandle *hdl)  {
    int stat = CVFS_STAT_ERROR;

    if (hdl == 0) {
        cvFsError(cvFsGetStat_1_handle_error);
        return CVFS_STAT_ERROR;
    }
    if (hdl->vtbl->get_stat != 0) {
        stat = hdl->vtbl->get_stat(hdl->fd);
    } else {
        cvFsError(cvFsGetStat_2_vtbl_error);
    }
    return stat;
}
