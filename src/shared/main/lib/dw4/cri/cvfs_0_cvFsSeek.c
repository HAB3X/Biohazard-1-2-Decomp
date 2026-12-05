// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsSeek_1_handle_error[];

extern char cvFsSeek_2_vtbl_error[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsSeek
int cvFsSeek(CvFsHandle *hdl, int offset, int origin)  {
    int pos;

    if (hdl == 0) {
        cvFsError(cvFsSeek_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->seek != 0) {
        pos = hdl->vtbl->seek(hdl->fd, offset, origin);
    } else {
        pos = 0;
        cvFsError(cvFsSeek_2_vtbl_error);
    }
    return pos;
}
