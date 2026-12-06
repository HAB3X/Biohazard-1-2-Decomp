// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFCON_ReadTotSmplQue Sofdec_try_dequeue_value_and_latest_shared_rate_candidate
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

int sfmpv_CalcVideoTotTime(SfdPly *player);

// src: DW4 src/cri/sfmpv.c sfmpv_CalcVideoTotTime
int sfmpv_CalcVideoTotTime(SfdPly *player)  {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeCode tc;
    int position;
    int size;
    /* matching construct: manual — best.done/best.tc read through the player, state.a through the state pointer */
    if (player->tim.best.valid == 0) {
        return 0;
    }
    tc = player->tim.best.tc; /* Outbreak's: the time code one frame on */
    tc.add++;
    SFTIM_Tc2Time(&tc, &position, &size);
    return position - state->time;
}

// src: DW4 src/cri/sfmpv.c sfmpv_CalcAudioTotTime
int sfmpv_CalcAudioTotTime(SfdPly *player) {
    SfdTim *timer = &player->tim;
    int samples;
    int rate;
    int unit;
    int t;

    if (player->cre.trnConfig->fns[3] != sfadx_handler) {
        samples = 0;
        rate = 44100;
    } else if (SFCON_ReadTotSmplQue(player, &samples, &rate) == 0) {
        return -1;
    }
    unit = player->tim.state.unit;
    timer->queue.samples += samples;
    t = UTY_MulDiv(timer->queue.samples, unit, rate) - timer->tally.total;
    if (t < 0) {
        t = 0;
    }
    return t;
}
