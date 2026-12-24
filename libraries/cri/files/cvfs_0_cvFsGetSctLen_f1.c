// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsGetSctLen_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_cvfs.h"

extern char cvFsGetSctLen_1_handle_error[];

extern char cvFsGetSctLen_2_vtbl_error[];

/* Asks an open file's device for its block size (2,048 bytes on a disc). Reads are counted in these blocks. Out: the
   size, or 0 on an error (reported).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetSctLen
int cvFsGetSctLen(CvFsHandle *hdl)  {
    int len = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetSctLen_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->get_sct_len != 0) {
        len = hdl->vtbl->get_sct_len(hdl->fd);
    } else {
        cvFsError(cvFsGetSctLen_2_vtbl_error);
    }
    return len;
}
