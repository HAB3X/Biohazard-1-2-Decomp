// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetStat.c */
/* CRI file system (CVFS): the state of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetStat_1_handle_error[];
extern char cvFsGetStat_2_vtbl_error[];

/* Asks an open file's device for the file's state: idle, reading, done or failed. Out: the state; "failed" on an error
   (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetStat
int cvFsGetStat(CvFsHandle *hdl) {
    int stat = CVFS_STAT_ERROR;

    if (hdl == 0) {
        cvFsError(cvFsGetStat_1_handle_error);
        return CVFS_STAT_ERROR;
    }
    if (hdl->vtbl->get_stat != 0) {
        stat = hdl->vtbl->get_stat(hdl->fd);
    } else {
        cvFsError(cvFsGetStat_2_vtbl_error);
    }
    return stat;
}
