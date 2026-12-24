// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_allocCvFsHn.c */
/* CRI file system (CVFS): taking a file handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

/* Finds a free record for an open file in CRI's file layer. (The file layer gives the sound and movie code one way to
   open files wherever they are: on the disc, inside an archive, on the developer's computer.) Out: the record, or 0
   when all are in use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c allocCvFsHn
CvFsHandle *allocCvFsHn(void) {
    int i;

    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].fd == 0) {
            break;
        }
    }
    if (i == CVFS_MAX_HANDLES) {
        return 0;
    }
    return &cvfs_handles[i];
}
