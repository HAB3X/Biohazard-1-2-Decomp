// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_getDefDev.c */
/* CRI file system (CVFS): copying the default device's name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Copies the usual device's name out; the copy is empty when none is set.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c getDefDev
void getDefDev(char *devname) {
    unsigned int len = strlen(cvfs_defdev);

    if (cvfs_defdev[0] == 0) {
        devname[0] = 0;
        return;
    }
    memcpy(devname, cvfs_defdev, len + 1);
}
