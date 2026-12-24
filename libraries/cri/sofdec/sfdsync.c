// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync.c */
/* CRI Sofdec joined files (SFCON): playing several files as one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Switches end-to-end play on: when one file's data ends, the movie carries straight on with the next file's. Out:
   0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFD_SetConcatPlay
int SFD_SetConcatPlay(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000161);
    }
    SFSET_SetCond(hn, SFD_COND_LNKSTM, 1);
    return 0;
}

/* Says whether end-to-end play is on, so that an end mark in the data is stepped over, not obeyed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_IsEndcodeSkip
int SFCON_IsEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    return SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0;
}

/* Says whether the end mark of a full movie file is stepped over: end-to-end play is on, or a setting says the
   supply decides the end.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_IsSystemEndcodeSkip
int SFCON_IsSystemEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_SUPPLY_END) != 0) {
        return 1;
    }
    return 0;
}

/* Says whether the end mark of a picture track is stepped over: end-to-end play is on, or a setting says the
   decoding decides the end.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_IsVideoEndcodeSkip
int SFCON_IsVideoEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_DECODE_END) != 0) {
        return 1;
    }
    return 0;
}
