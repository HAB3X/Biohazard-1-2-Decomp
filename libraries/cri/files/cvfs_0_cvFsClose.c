// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsClose.c */
/* CRI file system (CVFS): closing a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsClose_1_handle_error[];
extern char cvFsClose_2_vtbl_error[];

/* Closes a file through its device and gives its record back. A missing record, or a device with no close function, is
   reported as an error. The sound library's file reader (ADXSTMF_ExecHndl) calls it when it closes a sound file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsClose
void cvFsClose(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsClose_1_handle_error);
        return;
    }
    if (hdl->vtbl->close != 0) {
        hdl->vtbl->close(hdl->fd);
        releaseCvFsHn(hdl);
        return;
    }
    cvFsError(cvFsClose_2_vtbl_error);
}
