// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana_scan3.c */
/* CRI Sofdec stream analysis: the call for a caller's data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

extern char sfmpv_handler[];

void sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);
void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);

/* Looks at the start of a movie file and describes it: what it holds and whether it can be played. It holds the
   decoder's lock (SFLIB_LockCs: a marker only one job can hold at a time) while it works, so the decoding job cannot
   use the shared header store meanwhile. A picture of 1,621 (0x655) squares of 16 by 16 pixels or more (more than a 720
   by 576 picture's 1,620) is too large and is treated as having no pictures. In: `buf`, `size`, the file's first bytes;
   `inf`, the description to fill. mwPlyGetHdrInf calls it when the game asks about a movie file before playing it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c SFD_AnalyCreInf
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    int cs[4];

    SFLIB_LockCs(cs);
    sfcre_AnalyCreInf(buf, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->packSize == -1) {
        inf->found = 1;
    }
    if (inf->video == sfmpv_handler && ((inf->width + 15) / 16) * ((inf->height + 15) / 16) >= 0x655) {
        inf->video = 0;
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->isAv = 1;
    }
    SFLIB_UnlockCs(cs);
}
