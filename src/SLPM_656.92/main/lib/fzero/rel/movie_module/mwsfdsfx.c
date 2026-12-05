// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsfx.c. */
#define fn_12_35138 func_00161A40
#define fn_12_7A0 func_0017D0A0
#include "fzero/sofdec/mwply.h"

extern void fn_12_7A0(SFXHandle *sfx);

// src: FZERO src/rel/movie_module/mwsfdsfx.c fn_12_35138
void fn_12_35138(MwsPlayer *player) {
    fn_12_7A0(player->sfx);
}
