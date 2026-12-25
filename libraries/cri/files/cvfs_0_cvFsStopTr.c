// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsStopTr.c */
/* CRI file system (CVFS): stopping a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsStopTr_1_handle_error[];
extern char cvFsStopTr_2_vtbl_error[];

/* Stops the read in progress on an open file.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsStopTr
void cvFsStopTr(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsStopTr_1_handle_error);
        return;
    }
    if (hdl->vtbl->stop_tr != 0) {
        hdl->vtbl->stop_tr(hdl->fd);
        return;
    }
    cvFsError(cvFsStopTr_2_vtbl_error);
}
