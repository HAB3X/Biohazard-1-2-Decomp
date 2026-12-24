// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_sfd_ReportError.c */
/* CRI Sofdec library: reporting an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sflib_SetErrSub(SfdErrInf *err, int code);

/* Records an error on the handle, whose state becomes negative, or without a handle on the library. Returns the
   code.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFLIB_SetErr
int SFLIB_SetErr(void *sfd, int code) {
    SfdPly *hn = sfd;
    int ret = 0;

    if (code != 0) {
        if (hn == 0) {
            sflib_SetErrSub(&sfd_lib.err, code);
        } else {
            sflib_SetErrSub(&hn->err, code);
            if (hn->stat > 0) {
                hn->stat = -hn->stat;
            }
        }
        ret = code;
    }
    return ret;
}
