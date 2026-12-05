// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdset.c. */
#define fn_12_2D888 SFD_GetCond
#define fn_12_3A3CC func_0015FBA0
#include "fzero/sofdec/mwply.h"

extern int fn_12_2D888(SfdHandle *sfd, int condition, int value);

/* MWSFD_SetCond */
// src: FZERO src/rel/movie_module/mwsfdset.c fn_12_3A3CC
void fn_12_3A3CC(MwsPlayer *player, int condition, int value) {
    fn_12_2D888(player != 0 ? player->sfd : 0, condition, value);
}
