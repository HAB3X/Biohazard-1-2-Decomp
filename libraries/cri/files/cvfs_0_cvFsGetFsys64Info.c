// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFsys64Info.c */
/* CRI file system (CVFS): 64-bit support of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetFsys64Info_1_handle_error[];

/* Asks an open file's device whether it handles files over 2 gigabytes. Out: the device's answer, 0 when it cannot say
   or there is no record. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFsys64Info
int cvFsGetFsys64Info(CvFsHandle *hdl) {
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetFsys64Info_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FSYS64_INFO, 0, 0);
    }
    return result;
}
