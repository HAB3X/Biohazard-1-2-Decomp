// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFileSizeByHndl.c */
/* CRI file system (CVFS): the size of an open file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsGetFileSizeByHndl_1_illegal_file_handle[];

/* Asks how big an open file is. Out: the size; -1 without a record (reported); 0x7FFFFFFF, the largest number, when the
   device cannot say. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSizeByHndl
int cvFsGetFileSizeByHndl(CvFsHandle *hdl) {
    int size;

    if (hdl == 0) {
        cvFsError(cvFsGetFileSizeByHndl_1_illegal_file_handle);
        return -1;
    }
    size = 0x7FFFFFFF;
    if (hdl->vtbl->opt_fn1 != 0) {
        size = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FILE_SIZE_BY_HNDL, 0, 0);
    }
    return size;
}
