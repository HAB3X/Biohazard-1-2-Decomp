// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsGetNumTr_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_cvfs.h"

extern char cvFsGetNumTr_1_handle_error[];

extern char cvFsGetNumTr_2_vtbl_error[];

/* Asks how many bytes of the read in progress on a file have arrived. Out: the count, or 0 on an error (reported).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetNumTr
int cvFsGetNumTr(CvFsHandle *hdl)  {
    int ntr = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetNumTr_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->get_num_tr != 0) {
        ntr = hdl->vtbl->get_num_tr(hdl->fd);
    } else {
        cvFsError(cvFsGetNumTr_2_vtbl_error);
    }
    return ntr;
}
