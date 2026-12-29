// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_con.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_con.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"

/* Takes the oldest entry from the movie clock's list of sound counts (how many sound values have played so far: the
   sound output adds one entry per piece, and the clock reads them to keep the pictures in step with the sound). The
   list holds 32 entries in a loop. It holds the decoder's lock (SFLIB_LockCs: a marker only one job can hold at a time)
   while it reads. Out: 1, with the count and the sound's rate (values a second); 0, with the count set to -1, when the
   list is empty. sfmpv_CalcAudioTotTime calls it while a movie plays.
   Name: CRI's, from Digimon World 4's decomp. */
// src: FZERO src/rel/movie_module/sfd_con.c fn_12_22FBC
int SFCON_ReadTotSmplQue(SfdHandle *handle, int *samples, int *sample_rate) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int result;

    SFLIB_LockCs(&token);
    if (timer->window_written - timer->window_read <= 0) {
        result = 0;
        *samples = -1;
    } else {
        result = 1;
        *sample_rate = timer->sample_rate;
        *samples = timer->window_samples[timer->window_read % 32];
        timer->window_read++;
    }
    SFLIB_UnlockCs(&token);
    return result;
}
