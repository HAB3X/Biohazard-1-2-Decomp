// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_sfd_ReportError.c */
/* CRI Sofdec library: reporting an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sflib_SetErrSub(SfdErrInf *err, int code);

/* Records an error. On a decoder, its state is also made negative (state 4, playing, becomes -4), so the decoder counts
   as failed while the state it failed in can still be read. With no decoder the error goes on the library's own record.
   Out: the same code, so callers can give it straight back; 0 when `code` is 0. Every part of the decoder calls it when
   something goes wrong.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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
