// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_0_SFD_SetErrFn.c */
/* CRI Sofdec library: the function errors are reported to.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);

/* Stores the function that a decoder's errors, or the library's own (`sfd` 0), are reported to, and `obj`, a value
   handed to it with each error. Out: 0; error 0xFF000101 (part 0x00, the movie decoder) for a decoder record that is
   not real or not in use, recorded and given back. mwPlySfdInit, mwsfcre_CreateSfd and MWSFCRE_ResetSfdHn call it when
   the movie library starts and when a decoder is made or reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_SetErrFn
int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj) {
    SfdPly *hn = sfd;

    if (hn == 0) {
        sfd_SetErrFn(&sfd_lib.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, 0xFF000101);
        }
        sfd_SetErrFn(&hn->err, func, obj);
    }
    return 0;
}
