// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_scan.c */
/* CRI Sofdec library: starting it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

extern char cri_sfd_version[];
extern char *volatile sfd_build_str;
extern int sflib_sizeof_sfdhn;

long sflib_InitLibWork(SfdInitPrm *prm);
void sfd_InitSj(void);
void sflib_InitSub(void);
void sflib_InitCs(void);

/* Starts the movie decoder library: notes its version text and the size of a decoder record (11,136 bytes) in two
   shared values, then starts the pipes, the shared record, the playing and header parts, and the lock. Out: 0, or the
   shared record's error. mwPlySfdInit calls it when the movie library starts.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/sfdlib.c SFD_Init
long SFD_Init(SfdInitPrm *prm) {
    long ret;

    sfd_build_str = cri_sfd_version;
    sflib_sizeof_sfdhn = SFD_HN_SIZE;
    sfd_InitSj();
    ret = sflib_InitLibWork(prm);
    if (ret != 0) {
        return ret;
    }
    sflib_InitSub();
    sflib_InitCs();
    return 0;
}
