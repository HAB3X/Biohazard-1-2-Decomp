// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsSetDefDev.c */
/* CRI file system (CVFS): setting the default device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

extern char cvFsSetDefDev_1_illegal_device_name[];
extern char cvFsSetDefDev_2_unknown_device_name[];

/* Chooses the usual device: the one used for paths that name none. In: `devname`, an added device's name (turned to
   capitals in place); an empty name leaves no usual device. An unknown name is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsSetDefDev
void cvFsSetDefDev(char *devname) {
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

