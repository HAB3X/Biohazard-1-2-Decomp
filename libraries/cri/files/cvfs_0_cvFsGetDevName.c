// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetDevName.c */
/* CRI file system (CVFS): the name of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetDevName_1_vtbl_error[];

/* Gives the name of the device an open file is on, by finding the device whose table the file uses. A missing record is
   reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetDevName
char *cvFsGetDevName(CvFsHandle *hdl) {
    int i;

    if (hdl == 0) {
        cvFsError(cvFsGetDevName_1_vtbl_error);
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl == hdl->vtbl) {
            break;
        }
    }
    /* A mistake in CRI's code: a miss is not checked: it gives the name past the end of the table. */
    return cvfs_devices[i].name;
}
