// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_con.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_con.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_22FBC Sofdec_try_dequeue_value_and_latest_shared_rate_candidate
#define fn_12_24950 SFLIB_UnlockCs
#define fn_12_24970 SFLIB_LockCs
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"

/* Takes the oldest entry from the movie clock's list of sound counts (how many sound values have played so far: the
   sound output adds one entry per piece, and the clock reads them to keep the pictures in step with the sound). The
   list holds 32 entries in a loop. It holds the decoder's lock (SFLIB_LockCs: a marker only one job can hold at a time)
   while it reads. Out: 1, with the count and the sound's rate (values a second; the record keeps it in the field named
   window_enabled); 0, with the count set to -1, when the list is empty. CRI's name for it is SFCON_ReadTotSmplQue. No
   code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_con.c fn_12_22FBC
int fn_12_22FBC(SfdHandle *handle, int *samples, int *sample_rate) {
    SfdTimerState *timer = &handle->timer_state;
    int token;
    int result;

    fn_12_24970(&token);
    if (timer->window_fields[1] - timer->window_fields[2] <= 0) {
        result = 0;
        *samples = -1;
    } else {
        result = 1;
        *sample_rate = timer->window_enabled;
        *samples = timer->window_samples[timer->window_fields[2] % 32];
        timer->window_fields[2]++;
    }
    fn_12_24950(&token);
    return result;
}
