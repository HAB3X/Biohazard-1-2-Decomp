// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > commands > route_related_actor_release_f1.c */
/* File 1's control check for a character held up on a partner's shoulder: it lets go when the partner stops or when
   you press a button. This file is built with an older copy of the compiler (mwcps2-3.0.3-020716, the first line),
   which the original used for it.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "player_movement.h"
#include "enums/actor_type.h"

/* The control check of steps 0xA3 to 0xAD, while a character in danger is held up on a partner's shoulder (it entered
   through step 0xAC: Char_HandleJointRequest).
   What the player sees: you walk as a pair until the partner lets go, or you press a button to let go yourself.
   When the game runs it: once a frame in those steps.
   In: o, the character held up. Out: 1 when it let go or acted, else 0.
   Steps:
     1. No partner (Char_GetLinked): let go (step 0xAD at sub-step 0xFF).
     2. Zones and idle, for a player.
     3. Already letting go (step 0xAD): nothing more.
     4. The partner is no longer in its normal action (action 1), or has reached one of its letting-down steps
        (0xA2, 0xB5 or 0xDD): let go (step 0xAD).
     5. In the held-up steps 0xA3 to 0xAB, any direction or action button pressed (the buttons in 0xE3F: the stick's
        four directions and the action buttons): online, send the partner a "let go" request (request kind 4) and
        let go; offline, put the partner into its letting-down step 0xA2 at once.
   Name: worked out from what it does.
   Code note: match: the partner's action is tested with a one-case switch and the shared `return 1` comes after the
   if/else, as the original has them.

   Games: File 1 only.
   Versions: Japanese. */
s32 Actor_CheckReleaseFromLink(DrawObjFull *o) {
    DrawObjFull *link = Char_GetLinked(o);

    /* step 1: no partner: let go */
    if (link == NULL) {
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    /* step 2: zones and idle */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    /* step 3: already letting go */
    if (o->act[1] == 0xAD) {
        return 0;
    }
    /* step 4: the partner has stopped holding it up */
    switch (link->act[0]) {
    case 1:
        switch (link->act[1]) {
        case 0xA2:
        case 0xB5:
        case 0xDD:
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    /* step 5: a button pressed lets go */
    switch (o->act[1]) {
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        if (o->ctrl.pressed & 0xE3F) {
            if (is_session_submode_1_or_2() == 1) {
                o->unkC64 = 2;
                o->unkC65 = 4;
                o->unkC66 = Char_GetNetId(link);
                Char_SendUpdate(o, 8); /* (online) tell the other players' machines (update kind 8) */
                o->unkC64 = 0;
                o->act[0] = 1;
                o->act[1] = 0xAD;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                link->act[0] = 1;
                link->act[1] = 0xA2;
                link->act[3] = 0;
                link->act[2] = 0;
            }
            return 1;
        }
    }
    return 0;
}
