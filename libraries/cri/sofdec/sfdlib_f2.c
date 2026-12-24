// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdlib_f2.c */
/* CRI Sofdec library: ending it, and the size of a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sfd_FinishOther sflib_FinishCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

void sfd_FinishSj(void);
void sfd_FinishModules(void);
void sfd_FinishOther(void);

/* Says whether a size is the size of a decoder record in this version of the library; the movie player uses it to
   check it was built for this version.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_IsHnSize
int SFD_IsHnSize(void *work, int size) {
    return size == SFD_HN_SIZE;
}

/* Shuts the movie decoder library down: frees every decoder still in use, then the clock, the data areas, the stages
   and the rest. Out: 0, or an error from the stages or from the last decoder freed.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_Finish
int SFD_Finish(void) {
    int i;
    SfdPly **hn = sfd_lib.hn;
    int ret = 0;
    int err;

    for (i = 7; i >= 0; i--) {
        if (*hn != 0) {
            ret = SFD_Destroy(*hn);
        }
        hn++;
    }
    SFTIM_Finish(&sfd_lib.tim);
    SFBUF_Finish(&sfd_lib.buf);
    err = SFTRN_Finish(&sfd_lib.trn);
    sfd_FinishOther();
    sfd_FinishModules();
    sfd_FinishSj();
    if (err != 0) {
        return err;
    }
    return ret;
}
