// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_isNeedDevName.c */
/* CRI file system (CVFS): whether a device wants its name in the path.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Asks a device whether it wants file names handed to it with the device name still in front. Out: 1 when it does; 0
   when not, or when the device is unknown. addDevName and cvFsGetNumFiles call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c isNeedDevName
int isNeedDevName(const char *devname) {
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
