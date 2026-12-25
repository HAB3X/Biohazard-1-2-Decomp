// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_tim.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_tim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_2E9E4 Sofdec_store_audio_synchronization_position_pair_candidate
#include "cri/sfd_handle.h"

/* Sets the movie clock's starting time, as a count (`value`) and how many of that count make a second (`scale`). CRI's
   name for it is SFTIM_SetStartTime. No code in either game names it.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_tim.c fn_12_2E9E4
void fn_12_2E9E4(SfdTimerState *state, int value, int scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}
