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

/* The sound-output stage's "start up" (step 0 of its table): nothing to do. Out: 0.
   Runs once at start-up, when the game starts the movie library (SFTRN_Init).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Init
int SFAOAP_Init(void) {
    return 0;
}

/* The sound-output stage's "shut down" (step 1 of its table): nothing to do. Out: 0.
   Runs when the game shuts the movie library down (SFTRN_Finish).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Finish
int SFAOAP_Finish(void) {
    return 0;
}

/* Gives the sound-output stage (stage 7) its turn of work, when setting 6 ("has sound") is on.
   Runs over and over while a movie plays, through stage 7's table of steps.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_ExecServer
void SFAOAP_ExecServer(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        sfaoap_OutputServer(h);
    }
}

/* Brings the sound-output stage's "ready" and "finished" marks up to date. Out: 0.
   Runs over and over while a movie plays (SFAOAP_ExecServer).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_OutputServer
int sfaoap_OutputServer(SfdPly *h) {
    sfaoap_ChkPrepFlg(h);
    sfaoap_ChkTermFlg(h);
    return 0;
}

/* Would clear the sound-output stage's record; empty in this version.
   Runs when the game sets up a movie player with sound (SFAOAP_Create).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void sfaoap_InitInf(SfdAoap *iface) {
}

/* The sound-output stage's "standby": when setting 6 ("has sound") is on, it passes it on to stage 3, the sound
   decoder, as step 5 ("Standby"). Out: 0, or the stage's answer.
   Nothing calls this step of the sound output in either game.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* The sound-output stage's "start": when setting 6 ("has sound") is on, it passes it on to stage 3, the sound decoder,
   as step 6 ("Start"). Out: 0, or the stage's answer.
   Runs as a movie starts to play (sfply_TrStart); the player hears the movie's sound begin.
   Name: CRI's, from Monster Hunter's symbol list.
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

/* The sound-output stage's "stop": when setting 6 ("has sound") is on, it passes it on to stage 3, the sound decoder,
   as step 7 ("Stop"). Out: 0, or the stage's answer.
   Runs when a playing movie ends or is stopped (sfply_TrStop).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* The sound-output stage's "pause" (1 to pause, 0 to carry on): when setting 6 ("has sound") is on, it passes it on to
   stage 3, the sound decoder, as step 8 ("Pause"). Out: 0, or the stage's answer.
   Runs when a movie is paused or carries on, including the pause while the disc catches up (sfpl2_TrPause).
   Name: CRI's, from Monster Hunter's symbol list.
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

/* The sound-output stage does not take this call (step 9); it reports CRI's error 0xFF000A01.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetWrite
void SFAOAP_GetWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call (step 10); it reports CRI's error 0xFF000A01.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddWrite
void SFAOAP_AddWrite(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call (step 11); it reports CRI's error 0xFF000A01.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetRead
void SFAOAP_GetRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage does not take this call (step 12); it reports CRI's error 0xFF000A01.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddRead
void SFAOAP_AddRead(SfdPly *h) {
    SFLIB_SetErr(h, 0xFF000A01);
}

/* The sound-output stage's "jump" (step 13): nothing to do. Out: 0.
   Runs from SFD_Seek, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Seek
int SFAOAP_Seek(void) {
    return 0;
}
