// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr.c */
/* CRI Sofdec audio output (SFAOAP): the entries of its module table.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfaoap_OutputServer(SfdPly *h);
void sfaoap_ChkPrepFlg(SfdPly *h);
void sfaoap_ChkTermFlg(SfdPly *h);

/* The sound-output stage's "start up": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Init
int SFAOAP_Init(void) {
    return 0;
}

/* The sound-output stage's "shut down": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Finish
int SFAOAP_Finish(void) {
    return 0;
}

/* Does one round of work for the sound-output stage, when the movie has sound to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_ExecServer
void SFAOAP_ExecServer(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        sfaoap_OutputServer(h);
    }
}

/* Brings the sound-output stage's "ready" and "finished" marks up to date. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_OutputServer
int sfaoap_OutputServer(SfdPly *h) {
    sfaoap_ChkPrepFlg(h);
    sfaoap_ChkTermFlg(h);
    return 0;
}

/* Would clear the sound-output stage's record; empty in this version.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void sfaoap_InitInf(SfdAoap *iface) {
}

/* The sound-output stage's "standby": passes it on to the sound stage, when the movie has sound to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Standby
int SFAOAP_Standby(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 5, 0, 0);
    }
    return ret;
}

/* The sound-output stage's "start": passes it on to the sound stage, when the movie has sound to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Start
int SFAOAP_Start(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 6, 0, 0);
    }
    return ret;
}

/* The sound-output stage's "stop": passes it on to the sound stage, when the movie has sound to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Stop
int SFAOAP_Stop(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 7, 0, 0);
    }
    return ret;
}

/* The sound-output stage's "pause" (1 to pause, 0 to carry on): passes it on to the sound stage, when the movie has
   sound to play.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Pause
int SFAOAP_Pause(SfdPly *h, int value) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 8, value, 0);
    }
    return ret;
}

/* The sound-output stage does not take this call; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetWrite
void SFAOAP_GetWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddWrite
void SFAOAP_AddWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetRead
void SFAOAP_GetRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddRead
void SFAOAP_AddRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage's "jump": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Seek
int SFAOAP_Seek(void) {
    return 0;
}
