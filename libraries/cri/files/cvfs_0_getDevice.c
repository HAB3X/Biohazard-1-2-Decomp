// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_getDevice.c */
/* CRI file system (CVFS): finding a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Finds an added device by the start of its name. Out: its table of file functions, or 0 when there is none. The file
   layer's functions call it to find the device for a path.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c getDevice
CvFsVtbl *getDevice(const char *devname) {
    unsigned int len;
    unsigned int i;

    len = strlen(devname);
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            return cvfs_devices[i].vtbl;
        }
    }
    return 0;
}
