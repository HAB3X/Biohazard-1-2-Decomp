// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsIsExistDevice.c */
/* CRI file system (CVFS): asking for a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Says whether a device with this name has been added to the file layer. Out: 1 when it has.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsIsExistDevice
int cvFsIsExistDevice(const char *devname) {
    return getDevice(devname) != 0;
}
