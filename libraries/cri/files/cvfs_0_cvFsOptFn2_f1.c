// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsOptFn2_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_cvfs.h"

extern char cvFsOptFn2_1_handle_error[];

extern char cvFsOptFn2_2_vtbl_error[];

/* Calls a device's second "anything else" function for an open file. In: `hdl`; `code`; `arg`. Out: the device's
   answer, or 0 on an error (reported).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsOptFn2
int cvFsOptFn2(CvFsHandle *hdl, int code, int arg)  {
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsOptFn2_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn2 != 0) {
        result = hdl->vtbl->opt_fn2(hdl->fd, code, arg);
    } else {
        cvFsError(cvFsOptFn2_2_vtbl_error);
    }
    return result;
}
