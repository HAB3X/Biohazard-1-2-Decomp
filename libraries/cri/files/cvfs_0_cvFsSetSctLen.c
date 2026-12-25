// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsSetSctLen.c */
/* CRI file system (CVFS): setting the sector length.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsSetSctLen_3_handle_error[];
extern char cvFsSetSctLen_4_vtbl_error[];

/* Sets the block size an open file's reads are counted in. In: `hdl`, the file; `len`, the block size in bytes (2,048
   for the disc). No code in either game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsSetSctLen
void cvFsSetSctLen(CvFsHandle *hdl, int len) {
    if (hdl == 0) {
        cvFsError(cvFsSetSctLen_3_handle_error);
        return;
    }
    if (hdl->vtbl->set_sct_len != 0) {
        hdl->vtbl->set_sct_len(hdl->fd, len);
        return;
    }
    cvFsError(cvFsSetSctLen_4_vtbl_error);
}
