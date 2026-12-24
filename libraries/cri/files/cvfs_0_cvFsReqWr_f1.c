// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsReqWr_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_cvfs.h"

extern char cvFsReqWr_1_handle_error[];

extern char cvFsReqWr_2_vtbl_error[];

/* Starts a write on an open file. In: `hdl`; `nsct`, how many blocks; `buf`, the data. Out: how many blocks the device
   took on, or 0 on an error (reported).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsReqWr
int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf)  {
    int nreq = 0;

    if (hdl == 0) {
        cvFsError(cvFsReqWr_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->req_wr != 0) {
        nreq = hdl->vtbl->req_wr(hdl->fd, nsct, buf);
    } else {
        cvFsError(cvFsReqWr_2_vtbl_error);
    }
    return nreq;
}
