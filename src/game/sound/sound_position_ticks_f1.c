/* FILE 1 ONLY | game > sound > sound_position_ticks_f1.c */
/* GAME.BIN: small actor and effect routines (effect set-up, target picking, timers, state starts). */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "game_sound_decls.h"

/* Plays sound 0x73 while the flag is clear, then sound 0x74 once bit 1 of the event flags is set.
   File 1 only. */
void tick_position_sounds(DrawObjFull *o) {
    Vec3 pos = D_006DA790;

    switch (o->act[0]) {
    case 0:
        if (!(gWorldState.flagBanks[6][0] & 2)) {
            request_bank2_sound_remapped((f32 *)&pos, 0x73);
            o->act[0]++;
        }
    case 1:
        if (gWorldState.flagBanks[6][0] & 2) {
            request_bank2_sound_remapped((f32 *)&pos, 0x74);
            Task_Free(o);
        }
    }
}
