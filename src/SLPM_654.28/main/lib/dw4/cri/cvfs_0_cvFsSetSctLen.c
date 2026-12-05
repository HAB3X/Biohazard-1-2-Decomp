// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsSetSctLen_3_handle_error[];

extern char cvFsSetSctLen_4_vtbl_error[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsSetSctLen
void cvFsSetSctLen(CvFsHandle *hdl, int len)  {
    if (hdl == 0) {
        cvFsError(cvFsSetSctLen_3_handle_error);
        return;
    }
    if (hdl->vtbl->set_sct_len != 0) {
        hdl->vtbl->set_sct_len(hdl->fd, len);
        return;
    }
    cvFsError(cvFsSetSctLen_4_vtbl_error);
}
