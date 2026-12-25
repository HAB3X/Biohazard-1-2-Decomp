// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_SetSpeed.c */
/* CRI Sofdec handles: the playback speed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets a movie's playing speed in thousandths (1,000 is normal speed, 500 half), for its clock and its sound. Out: 0;
   error 0xFF000144 (part 0x00, the movie decoder) for a decoder record that is not real or not in use, recorded and
   given back. mwPlySetSpeed and mwPlySetFloatSpeed pass the game's speed on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_SetSpeed
int SFD_SetSpeed(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000144);
    }
    SFTIM_SetSpeed(h, value);
    SFAOAP_SetSpeed(h, value);
    return 0;
}
