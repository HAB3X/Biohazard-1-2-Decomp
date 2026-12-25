// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_scan.c */
/* CRI Sofdec library: starting it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_InitModules sflib_InitSub
#define sfd_InitOther sflib_InitCs
#define sfd_hn_size sflib_sizeof_sfdhn
#include "cri/sfd_ob.h" /* Outbreak's layout */

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

extern char cri_sfd_version[];
extern char *volatile sfd_build_str;
extern int sfd_hn_size;

long sflib_InitLibWork(SfdInitPrm *prm);
void sfd_InitSj(void);
void sfd_InitModules(void);
void sfd_InitOther(void);

/* Starts the movie decoder library: notes its version text and the size of a decoder record (11,136 bytes) in two
   shared values, then starts the pipes, the shared record, the playing and header parts, and the lock. Out: 0, or the
   shared record's error. mwPlySfdInit calls it when the movie library starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_Init
long SFD_Init(SfdInitPrm *prm) {
    long ret;

    sfd_build_str = cri_sfd_version;
    sfd_hn_size = SFD_HN_SIZE;
    sfd_InitSj();
    ret = sflib_InitLibWork(prm);
    if (ret != 0) {
        return ret;
    }
    sfd_InitModules();
    sfd_InitOther();
    return 0;
}
