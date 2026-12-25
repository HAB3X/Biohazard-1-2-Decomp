// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsInit.c */
/* CRI file system (CVFS): starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Starts CRI's file layer. The first caller clears the open-file records, the device list and the usual device; later
   callers are only counted. No code in either game calls it by name.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsInit
void cvFsInit(void) {
    extern char *volatile cvfs_build;
    int i;

    (void)cvfs_build; /* keeps the build text in the program */
    if (cvfs_init_cnt == 0) {
        for (i = 0; i < CVFS_MAX_HANDLES; i++) {
            cvfs_handles[i].vtbl = 0;
            cvfs_handles[i].fd = 0;
        }
        for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
            cvfs_devices[i].name[0] = 0;
        }
        memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
        cvfs_defdev[0] = 0;
    }
    cvfs_init_cnt++;
}
