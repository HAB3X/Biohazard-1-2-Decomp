// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

CvFsVtbl *getDevice(const char *devname);

// src: DW4 src/cri/cvfs.c isNeedDevName
int isNeedDevName(const char *devname)  {
    CvFsVtbl *vtbl;

    vtbl = getDevice(devname);
    if (vtbl == 0) {
        return 0;
    }
    if (vtbl->opt_fn1 != 0) {
        return vtbl->opt_fn1(0, CVFS_OPT_IS_FULL_PATH, 0, 0);
    }
    return 0;
}
