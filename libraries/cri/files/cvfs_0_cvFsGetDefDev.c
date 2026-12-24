// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetDefDev.c */
/* CRI file system (CVFS): the default device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Gives the name of the usual device, used for paths that name none. Empty when none is set.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetDefDev
char *cvFsGetDefDev(void) {
    return cvfs_defdev;
}
