// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsTell.c */
/* CRI file system (CVFS): the read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_cvfs.h"

extern char cvFsTell_1_handle_error[];
extern char cvFsTell_2_vtbl_error[];

/* Gives an open file's read position, or 0 on an error (reported).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsTell
int cvFsTell(CvFsHandle *hdl) {
    int pos;

    if (hdl == 0) {
        cvFsError(cvFsTell_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->tell != 0) {
        pos = hdl->vtbl->tell(hdl->fd);
    } else {
        pos = 0;
        cvFsError(cvFsTell_2_vtbl_error);
    }
    return pos;
}
