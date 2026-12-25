// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan4.c */
/* CRI Sofdec clock: the vertical blank, the application's clocks and where the video starts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void sftim_HnVbIn(SfdPly *hn);

extern int D_00211750;
extern int D_00211754;

/* Counts a screen refresh (the TV redraws 60 times a second) and moves the clock of each of the up to 8 open movies on.
   Name: CRI's, from Monster Hunter's symbol list. Runs on every screen refresh (through mwSfdVsync and SFD_VbIn).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_VbIn
void SFTIM_VbIn(void) {
    SfdTimLib *lib = &sfd_lib.tim;
    int i;
    lib->vcount++;
    for (i = 0; i < 8; i++) {
        SfdPly *hn = sfd_lib.hn[i];
        if (hn != 0) {
            sftim_HnVbIn(hn);
        }
    }
}

/* Makes a reading function the game hands in the movie's clock (clock kind 4). Out: 0. If the movie's record (the
   memory that holds one playing movie) is missing or closed, it reports an error instead.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_SetUsrTimeFn
int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000123);
    }
    SFTIM_SetTimeFn(hn, fn, 4);
    SFSET_SetCond(hn, 15, 4);
    return 0;
}

/* Says where the pictures start, as a count of sound values at the given sound rate (`rate`, values a second): the time
   of the first picture to be shown, or failing that of the last picture skipped before it. `useOfs` says which. It also
   keeps the time and the count in two memory words of its own (D_00211750 and D_00211754), which nothing in the C code
   reads. Out: the count, or -1 when neither is known.
   Name: CRI's, from Monster Hunter's symbol list. The movie's sound part calls it when it lines the sound up with the
   pictures at the start of a movie (sfadx_scan.c).
   Games: Both games.
   Versions: Japanese. */
int SFTIM_GetVideoStartSample(SfdTim *tim, int rate,
                                                                                   int *useOfs) {
    SfdTimeRec *ofs = &tim->vofst;
    SfdTimeRec *start = &tim->latest;
    int time;
    int unit;
    int r;
    int valid = ofs->valid;

    *useOfs = valid;
    if (valid != 0) {
        time = ofs->time;
        unit = ofs->unit;
    } else if (start->time >= 0) {
        time = start->time;
        unit = start->unit;
    } else {
        return -1;
    }
    r = UTY_MulDiv(time, rate, unit);
    D_00211750 = time;
    D_00211754 = r;
    return r;
}

/* Makes a clock of the game's own the movie's clock; with none given, goes back to following the screen refresh.
   Out: 0. If the movie's record (the memory that holds one playing movie) is missing or closed, it reports an error
   instead.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
int SFD_SetExtClockFn(void *sfd, SfdExtClockFn get) {
    SfdPly *hn = sfd;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000129);
    }
    tim = &hn->tim;
    if (get != 0) {
        tim->clock_get = get;
        SFSET_SetCond(hn, 15, 5);
        SFSET_SetCond(hn, 71, 0);
    } else {
        SFSET_SetCond(hn, 71, 1);
        SFSET_SetCond(hn, 15, 1);
        tim->clock_get = 0;
    }
    return 0;
}

/* Turns a plain time code into a time in thousandths of a picture, at a rate given in pictures per 1,000 seconds.
   Name: CRI's, from Monster Hunter's symbol list. The three plain time code readers (sftim_Tc2Time23N, 29N, 59N) use it
   for each time code while a movie plays.
   Games: Both games.
   Versions: Japanese. */
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    int hours = tc->hour * rate;
    int minutes = tc->minute * rate;
    int frames = tc->frame + tc->add;

    *ticks = tc->second * rate + frames * 1000 + (hours * 3600 + minutes * 60);
    *out_rate = rate;
}
