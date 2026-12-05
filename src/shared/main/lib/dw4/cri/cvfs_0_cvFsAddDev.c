// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_cvfs.h"
#include "dw4/stdio.h"
#include "dw4/string.h"

extern char cvFsAddDev_1_illegal_device_name[];

extern char cvFsAddDev_2_illegal_I_F_func_name[];

extern char cvFsAddDev_3_failed_added_a_device[];

void cvFsCallUsrErrFn(void *obj, const char *msg, int code);

void cvFsError(const char *msg);

// src: DW4 src/cri/cvfs.c cvFsAddDev
void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm)  {
    extern char *volatile cvfs_build;
    CvFsVtbl *vtbl;

    /* The discarded read keeps the build string in the link. */
    (void)cvfs_build;
    if (devname == 0) {
        cvFsError(cvFsAddDev_1_illegal_device_name);
        return;
    }
    if (get_if == 0) {
        cvFsError(cvFsAddDev_2_illegal_I_F_func_name);
        return;
    }
    vtbl = addDevice(devname, get_if);
    if (vtbl == 0) {
        cvFsError(cvFsAddDev_3_failed_added_a_device);
        return;
    }
    if (vtbl->entry_err_func != 0) {
        vtbl->entry_err_func(cvFsCallUsrErrFn, 0);
    }
}

CvFsVtbl *addDevice(char *devname, CvFsVtbl *(*get_if)(void));
