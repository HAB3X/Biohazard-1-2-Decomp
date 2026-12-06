// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/support/softfloat.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sftim_HnVbIn(SfdPly *hn);

// src: DW4 src/cri/sftim.c SFTIM_VbIn
void SFTIM_VbIn(void)  {
    SfdTimLib *lib = &sfd_lib.tim;
    int i;
    lib->vcount++;
    for (i = 0; i < 8; i++) {
        SfdPly *hn = sfd_lib.hn[i];
        if (hn != 0) { /* Outbreak's counts every handle's vblank */
            sftim_HnVbIn(hn);
        }
    }
}

void sftim_HnVbIn(SfdPly *hn);

// src: DW4 src/cri/sftim.c SFD_SetUsrTimeFn
int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn)  {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000123);
    }
    SFTIM_SetTimeFn(hn, fn, 4);
    SFSET_SetCond(hn, 0xF, 4); /* Outbreak's sets the condition for a null function too */
    return 0;
}

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);

extern int D_00211750, D_00211754;

/* The time at `rate` from the video start offset, or else the video start time; -1 when neither is set. */
int Sofdec_choose_available_video_position_pair_and_convert_to_audio_rate_candidate(SfdTim *tim, int rate, int *useOfs) {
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

/* Installs the application's clock (conditions 15 and 71), or goes back to the default with none. */
int SFD_SetExtClockFn(void *sfd, SfdExtClockFn get) {
    SfdPly *hn = sfd;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000129);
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

/* A time code in 1/1000 frames at `rate` frames per 1000 seconds. */
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    int hours = tc->hour * rate;
    int minutes = tc->minute * rate;
    int frames = tc->frame + tc->add;

    *ticks = tc->second * rate + frames * 1000 + (hours * 3600 + minutes * 60);
    *out_rate = rate;
}
