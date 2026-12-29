// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_tim.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_tim.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_handle.h"

/* Sets the movie clock's starting time, as a count (`value`) and how many of that count make a second (`scale`).
   sfadxt_AdjustSync calls it when it lines a movie's sound up with its pictures.
   Name: CRI's, from Digimon World 4's decomp. */
// src: FZERO src/rel/movie_module/sfd_tim.c fn_12_2E9E4
void SFTIM_SetStartTime(SfdTimerState *state, int value, int scale) {
    state->start_time_value = value;
    state->start_time_scale = scale;
}
