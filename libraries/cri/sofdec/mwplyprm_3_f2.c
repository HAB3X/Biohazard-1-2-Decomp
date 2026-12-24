// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_3_f2.c */
/* CRI Sofdec player: settings kept as Sofdec conditions, named by number.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/mwply.h"
#include "cri/sfd.h"

/* Sets how a movie player times the handing over of its pictures (decoder setting 44).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_AdjustGetFrmTiming
void MWSFD_AdjustGetFrmTiming(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, 44, value);
}

/* Switches "never skip a picture" on or off (decoder setting 39).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetNeverSkip
void mwPlySetNeverSkip(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetCond(sfd, 39, 1);
        return;
    }
    SFD_SetCond(sfd, 39, 0);
}

/* Registers a function the decoder calls as it decodes each picture (decoder setting 36).
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. ply->sfd is read before the test for 0, as in the game; reading it inside the if gives other code.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecExecCb
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 36, value);
    }
}

/* Registers a function the decoder calls when it skips a picture (decoder setting 37).
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. as mwPlyEntryDecExecCb.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecSkipCb
void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 37, value);
    }
}
