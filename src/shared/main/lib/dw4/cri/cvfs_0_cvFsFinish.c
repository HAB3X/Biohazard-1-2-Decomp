// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

// src: DW4 src/cri/cvfs.c cvFsFinish
void cvFsFinish(void)  {
    int i;

    if (--cvfs_init_cnt != 0) {
        return;
    }
    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].vtbl != 0) {
            cvfs_handles[i].vtbl->close(cvfs_handles[i].fd);
        }
        cvfs_handles[i].vtbl = 0;
        cvfs_handles[i].fd = 0;
    }
    for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
        cvfs_devices[i].name[0] = 0;
    }
    memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
    cvfs_defdev[0] = 0;
}
