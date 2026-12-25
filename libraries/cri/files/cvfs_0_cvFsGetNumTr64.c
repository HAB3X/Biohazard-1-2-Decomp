// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetNumTr64.c */
/* CRI file system (CVFS): bytes transferred, in 64 bits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetNumTr64_1_handle_error[];

/* Asks how many bytes of the read in progress have arrived, for reads over 2 gigabytes: the device gives the count in
   two parts (the upper part counts in steps of 4 gigabytes). Out: the count in bytes, 0 on an error. No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetNumTr64
long long cvFsGetNumTr64(CvFsHandle *hdl) {
    long long ntr = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetNumTr64_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        ntr = ((long long)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_HIGH, 0, 0) << 32)
            + (unsigned int)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_LOW, 0, 0);
    }
    return ntr;
}
