// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan7.c */
/* CRI Sofdec video: the length of a stream that has ended.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The symbol lists still call SFCON_ReadTotSmplQue by a long made-up name; this line lets the code use CRI's name
   (from Digimon World 4's decomp). */
#define SFCON_ReadTotSmplQue Sofdec_try_dequeue_value_and_latest_shared_rate_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* Works out a file's length from its pictures: from the track's start to one picture after the last picture's time
   code, in the picture clock's units; 0 when no picture has been seen.
   Runs while a movie plays, at the join between two files played end to end (sfmpv_ConcatSub).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_CalcVideoTotTime
int sfmpv_CalcVideoTotTime(SfdPly *player) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeCode tc;
    int position;
    int size;
    if (player->tim.best.valid == 0) {
        return 0;
    }
    tc = player->tim.best.tc;
    tc.add++;
    SFTIM_Tc2Time(&tc, &position, &size);
    return position - state->time;
}

/* Works out a file's length from its sound: the time all the sound values so far take, less what was already counted
   for earlier files, in the picture clock's units. The count of sound values and their rate come from the sound
   decoder's list (SFCON_ReadTotSmplQue). When the movie's sound stage is not CRI's ADX sound (sfadx_handler, the table
   of steps of CRI's ADX sound format), no values are added, at 44,100 a second. Out: the length; -1 when the sound's
   count is not in yet.
   Runs while a movie plays, at the join between two files played end to end (sfmpv_ConcatSub).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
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
