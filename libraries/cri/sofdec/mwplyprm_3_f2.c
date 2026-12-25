// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_3_f2.c */
/* CRI Sofdec player: settings kept as Sofdec conditions, named by number.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/mwply.h"
#include "cri/sfd.h"

/* Sets the movie decoder's numbered setting 44, which by CRI's name adjusts when a decoded picture is handed to the
   game. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c MWSFD_AdjustGetFrmTiming
void MWSFD_AdjustGetFrmTiming(MwsfdPly *ply, int value) {
    SFD_SetCond(ply->sfd, 44, value);
}

/* Switches "never skip a picture" on (1) or off (decoder setting 39). No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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

/* Stores a function for the decoder to call as it decodes each picture (decoder setting 36). It reads the player's
   decoder before it checks that there is a player at all (`ply` not 0), as the game's own code does. No code in File 2
   calls it.
   match: only this order (read first, then check) rebuilds the game's exact machine code.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecExecCb
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 36, value);
    }
}

/* Stores a function for the decoder to call when it skips a picture (decoder setting 37). Like the function above, it
   reads the player's decoder before it checks that there is a player at all. No code in File 2 calls it.
   match: only this order (read first, then check) rebuilds the game's exact machine code.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecSkipCb
void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 37, value);
    }
}
