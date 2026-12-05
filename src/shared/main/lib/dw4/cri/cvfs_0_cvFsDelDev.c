// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsDelDev_1_illegal_device_name[];

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsDelDev
void cvFsDelDev(const char *devname)  {
    unsigned int len;
    unsigned int i;

    if (devname == 0) {
        cvFsError(cvFsDelDev_1_illegal_device_name);
        return;
    }
    len = strlen(devname);
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            cvfs_devices[i].name[0] = 0;
            return;
        }
    }
}
