// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsReqRd.c */
/* CRI file system (CVFS): asking for data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsReqRd_1_handle_error[];
extern char cvFsReqRd_2_vtbl_error[];

/* Starts a read on an open file and returns at once; the data arrives later. In: `hdl`, the file; `nsct`, how many
   blocks; `buf`, where to put them. Out: how many blocks the device took on, or 0 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsReqRd
int cvFsReqRd(CvFsHandle *hdl, int nsct, void *buf) {
    int nreq;

    if (hdl == 0) {
        cvFsError(cvFsReqRd_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->req_rd != 0) {
        nreq = hdl->vtbl->req_rd(hdl->fd, nsct, buf);
    } else {
        nreq = 0;
        cvFsError(cvFsReqRd_2_vtbl_error);
    }
    return nreq;
}
