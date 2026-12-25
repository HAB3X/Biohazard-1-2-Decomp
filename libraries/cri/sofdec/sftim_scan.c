// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan.c */
/* CRI Sofdec clock: reading the time and deciding when a frame is due. The casts to volatile stand for members that
   the vertical blank interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

/* Says whether the movie's count of screen refreshes (the TV redraws the picture 60 times a second) should go up: yes
   once the count has been started and the movie has been asked to play.
   Name: from Digimon World 4's decomp. Runs on every screen refresh while a movie is open (sftim_CntupHnVbIn).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_IsVbinStIncre
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim) {
    if (*(volatile int *)&tim->count == -1) {
        return 0;
    }
    return hn->reqStat == 4;
}

/* Says whether the movie's time has stood still for more seconds than a setting allows (0 switches the check off).
   Name: CRI's, from Monster Hunter's symbol list. SFTIM_IsStagnant asks it while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_IsAudioStagnant
int sftim_IsAudioStagnant(SfdPly *hn) {
    int pos;
    int rate;
    int threshold;
    if (SFSET_GetCond(hn, 6) == 0) {
        return 0;
    }
    threshold = SFSET_GetCond(hn, 51);
    if (threshold == 0) {
        return threshold;
    }
    sftim_GetVtimeTmr(hn, &hn->tim, &pos, &rate);
    return threshold < pos / rate;
}

/* Reads the clock the movie is set to follow (none, the screen refresh, the sound, and so on): each kind has its own
   reading function, picked by the movie's setting 15. It holds the library's lock (which stops two parts of the program
   changing the movie at once) while it reads. With no reading function, the movie has no time.
   Name: CRI's, from Monster Hunter's symbol list. Every reading of a movie's time comes here while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_GetNowTime
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit) {
    char guard[16];
    SfdTimeFn *table;
    SfdTimeFn fn;
    int ret;
    sfd_Lock(guard);
    table = hn->tim.timefn;
    table += SFSET_GetCond(hn, 15);
    fn = *table;
    if (fn == 0) {
        fn = sftim_GetTimeNone;
    }
    ret = fn(hn, time, unit);
    sfd_Unlock(guard);
    return ret;
}

/* The clock source that follows the screen refresh: the count of refreshes since the movie started. Out: 0.
   Name: CRI's, from Monster Hunter's symbol list. The library picks it from its list of clock readers (clock kind 1,
   put there by SFTIM_InitHn); no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_GetTimeVsync
int sftim_GetTimeVsync(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    int r = SFTIM_ChkRegularTime(hn, time, unit);
    SfdTim *tim = &hn->tim;
    if (r == 0) {
        return r;
    }
    *time = tim->stream_pos;
    *unit = sfd_lib.tim.vrate;
    return 0;
}

/* Registers a function of the game's that decides whether a picture is skipped. Out: 0. If the movie's record (the
   memory that holds one playing movie) is missing or closed, it reports an error instead.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. Nothing in the game calls it.
   Games: Both games; File 2 also has its own copy in sftim_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_SetUsrIsSkipFn
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000124);
    }
    hn->tim.isSkipFn = fn;
    return 0;
}

/* Gives the picture rate at the present playing speed, in pictures per 1,000 seconds; -1 while it is not known. Out:
   0. If the movie's record (the memory that holds one playing movie) is missing or closed, it reports an error instead.
   Name: from Digimon World 4's decomp. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_GetPlayFps
int SFD_GetPlayFps(SfdPly *hn, int *out) {
    SfdTim *tim;
    int type;
    *out = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000118);
    }
    type = hn->mvInf.frameRate;
    tim = &hn->tim;
    if (type == 0) {
        return 0;
    }
    *out = UTY_MulDiv(SFTIM_prate[type], tim->speed, 1000);
    return 0;
}

/* Says whether the time to hand out a picture with a given showing time has come; always yes when the movie's setting
   14 is on (the game then takes pictures before their time and times them itself).
   Name: CRI's, from Monster Hunter's symbol list. The decoder and the picture output ask it while a movie plays, so
   each picture shows at its time.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTimeTunit
int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit) {
    SfdPly *hn = sfd;
    int *cond = hn->cond;
    int verdict;
    if (cond[14] != 0) {
        return 1;
    }
    SFTIM_IsExecTime(hn, time, unit, &verdict, cond[44]);
    return verdict;
}

/* For a game that takes pictures before their time and times them itself (the movie's setting 14 on): says, through
   `verdict`, whether the time to draw a picture with a given showing time has come. Out: 0. If the movie's record (the
   memory that holds one playing movie) is missing or closed, it reports an error instead.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_IsDrawTime
int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict) {
    int refused;
    int *cond;
    *verdict = 0;
    refused = SFLIB_CheckHn(hn);
    cond = hn->cond;
    if (refused != 0) {
        return SFLIB_SetErr(0, 0xFF000126);
    }
    if (cond[14] == 0) {
        *verdict = 1;
        return 0;
    }
    if (hn->reqStat != 4) {
        *verdict = 0;
        return 0;
    }
    SFTIM_IsExecTime(hn, time, unit, verdict, cond[45]);
    return 0;
}

/* Decides whether a showing time has come, looking a set number of screen refreshes ahead. With no clock it always
   has. Before the clock has started, the count of refreshes since the first picture decides. When the movie follows
   the sound, a margin is used so pictures do not flicker between early and late.
   Name: CRI's, from Monster Hunter's symbol list. SFD_IsDrawTime and SFTIM_IsGetFrmTimeTunit use it for each picture
   while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_IsExecTime
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay) {
    SfdTimLib *lib = &sfd_lib.tim;
    int t, u;
    float vt;
    float at;
    SFTIM_GetTime(hn, &t, &u);
    if (u == 1) {
        if (t == -2) {
            *decision = 1;
            return;
        }
        sftim_IsTakeOffExecTime(hn, time, unit, decision);
        return;
    }
    t += u * delay / lib->vrate;
    vt = (float)time * 10000.0f / (float)unit;
    at = (float)t * 10000.0f / (float)u;
    if (hn->cond[SFD_COND_SYNCMODE] != 1) {
        sftim_IsGrExecTime(hn, decision, vt, at);
        return;
    }
    if (vt <= at) {
        *decision = 1;
    } else {
        *decision = 0;
    }
}
