// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync.c */
/* CRI Sofdec joined files (SFCON): playing several files as one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Switches end-to-end play on (setting 49): when one file's data ends, the movie carries straight on with the next
   file's. Out: 0. An invalid decoder record is reported as CRI's error 0xFF000161.
   Called by the movie library as it starts a movie or joins one file to the next (mwsfsvr_StartSfd, mwPlyLinkStm).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Says whether end-to-end play is on (setting 49), so that an end mark in the data is stepped over, not obeyed. Out: 1
   when on, else 0.
   Runs while a movie plays, each time the splitter or the picture decoder meets an end mark.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdsync.c SFCON_IsEndcodeSkip
int SFCON_IsEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    return SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0;
}

/* Says whether the end mark of a full movie file is stepped over: end-to-end play is on (setting 49), or setting 56
   says the supply decides the end. Out: 1 or 0.
   Runs while a movie plays, each time the splitter meets an end mark.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* Says whether the end mark of a picture track is stepped over: end-to-end play is on (setting 49), or setting 57 says
   the decoding decides the end. Out: 1 or 0.
   Runs while a movie plays, each time the picture decoder meets an end mark.
   Name: CRI's, from Monster Hunter's symbol list.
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
