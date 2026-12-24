/* FILE 1 ONLY | game > player > commands > route_control_request_f1.c */
/* GAME.BIN: small actor and effect routines (effect set-up, target picking, timers, state starts). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "game_player_movement_decls.h"
#include "route_control_request_f1_decls.h"
#include "ctrl_bits.h"

/* Runs a zone action and tells the other players, starts standing on control bit 0x10, or on bit 0x20 takes the
   remembered item and sets off the zones at the player.
   File 1 only. */
s32 route_control_request(DrawObjFull *o) {
    if (Char_DoZoneAction(o, 0)) {
        Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    if (o->ctrl.pressed & CTRL_RUN) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        o->usedSlot = o->useItem;
        Char_TouchZones(o, 1, 6);
        o->act[2] = 1;
    }
    return 0;
}
