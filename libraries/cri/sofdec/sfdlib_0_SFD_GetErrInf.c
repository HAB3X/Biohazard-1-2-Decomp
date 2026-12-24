// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_SFD_GetErrInf.c */
/* CRI Sofdec library: reading an error record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives a decoder's error record, or the library's own when no decoder is given. Out: 0. An invalid decoder record
   is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_GetErrInf
int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out) {
    if (hn == 0) {
        *out = sfd_lib.err;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, 0xFF000102);
        }
        *out = hn->err;
    }
    return 0;
}
