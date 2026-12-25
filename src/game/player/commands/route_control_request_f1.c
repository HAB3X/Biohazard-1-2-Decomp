/* FILE 1 ONLY | game > player > commands > route_control_request_f1.c */
/* File 1's control check of steps 0x90 and 0x91: a zone action, run to stand, or confirm to use the item at a zone.

   Games: File 1 only.
   Versions: Japanese. */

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

/* The control check of steps 0x90 and 0x91 of the normal action, where a character holds still after using
   something at a zone (Char_EndInteractionAndHold plays those steps). Runs once a frame in them, from File 1's
   control-check table. In order: a zone action (Char_DoZoneAction) tells the other players and ends the checks; the
   run button (CTRL_RUN) puts the character back to standing with the standing animation (0x2050) blended in over 10
   frames, a third of a second; the confirm button (CTRL_CONFIRM) uses the item in hand there (it notes it as the
   item used on someone, usedSlot), touches the zones of kind 6 and moves on to sub-step 1. Answers 1 when the zone
   action ran or it stood, else 0. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
