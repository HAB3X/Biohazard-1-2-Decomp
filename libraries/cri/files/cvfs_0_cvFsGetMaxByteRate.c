// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetMaxByteRate.c */
/* CRI file system (CVFS): the reading speed of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetMaxByteRate_1_handle_error[];
extern char cvFsGetMaxByteRate_2_vtbl_error[];

/* Asks an open file's device for the fastest it can deliver data, in bytes a second. Out: the rate, or 0 on an error
   (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetMaxByteRate
int cvFsGetMaxByteRate(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsGetMaxByteRate_1_handle_error);
    } else if (hdl->vtbl->get_max_byte_rate != 0) {
        return hdl->vtbl->get_max_byte_rate(hdl->fd);
    } else {
        cvFsError(cvFsGetMaxByteRate_2_vtbl_error);
    }
    return 0;
}
