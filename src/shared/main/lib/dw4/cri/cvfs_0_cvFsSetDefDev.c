// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsSetDefDev_1_illegal_device_name[];

extern char cvFsSetDefDev_2_unknown_device_name[];

void cvFsError(const char *msg);

void toUpperStr(char *str);

// src: DW4 src/cri/cvfs.c cvFsSetDefDev
void cvFsSetDefDev(char *devname)  {
    int len;

    if (devname == 0) {
        cvFsError(cvFsSetDefDev_1_illegal_device_name);
        return;
    }
    len = strlen(devname);
    if (len == 0) {
        cvfs_defdev[0] = 0;
        return;
    }
    toUpperStr(devname);
    if (isExistDev(devname, len) == 1) {
        memcpy(cvfs_defdev, devname, len + 1);
        return;
    }
    cvFsError(cvFsSetDefDev_2_unknown_device_name);
}

int isExistDev(const char *devname, int len);
