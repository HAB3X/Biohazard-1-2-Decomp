// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsGetFileSizeByHndl_1_illegal_file_handle[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsGetFileSizeByHndl
int cvFsGetFileSizeByHndl(CvFsHandle *hdl)  {
    int size;

    if (hdl == 0) {
        cvFsError(cvFsGetFileSizeByHndl_1_illegal_file_handle);
        return -1;
    }
    size = 0x7FFFFFFF;
    if (hdl->vtbl->opt_fn1 != 0) {
        size = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FILE_SIZE_BY_HNDL, 0, 0);
    }
    return size;
}
