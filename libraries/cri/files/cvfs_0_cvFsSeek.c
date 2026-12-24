// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsSeek.c */
/* CRI file system (CVFS): setting the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsSeek_1_handle_error[];
extern char cvFsSeek_2_vtbl_error[];

/* Moves an open file's read position. In: `hdl`; `offset`; `origin`, what the offset counts from. Out: the new
   position, or 0 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsSeek
int cvFsSeek(CvFsHandle *hdl, int offset, int origin) {
    int pos;

    if (hdl == 0) {
        cvFsError(cvFsSeek_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->seek != 0) {
        pos = hdl->vtbl->seek(hdl->fd, offset, origin);
    } else {
        pos = 0;
        cvFsError(cvFsSeek_2_vtbl_error);
    }
    return pos;
}
