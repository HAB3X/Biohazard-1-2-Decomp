/* FILE 2 ONLY | game > rooms > player_zone_actions_f2.c */
/* The steps of File 2 in which a character looks for zone actions (a door, a step, a ladder), reached through tables.

   - handle_zone_action_phase is the step of an action that fires a zone action when one is due;
   - check_player_zones_and_idle runs the zone and idle checks for a player's character.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"
#include "enums/actor_type.h"

/* The word at 0x4912B8 (symbol gGamePlayFrames). It is read at its address: using the symbol changes the original's
   code. */
#define gPartnerZoneLock (*(s32 *)0x4912B8)

/* One step of a character's action that looks for zone actions. When a zone action fires it sends state message 3 and
   returns 1. Otherwise, when unkBB4 is set (a guess: the character is a partner), it touches the zones and moves to
   phase 1 unless bit 0 of the word at 0x4912B8 is set. Otherwise bit 0x10 of unkF88 (a guess: a button) restarts
   action 1 with motion 0x2050 (what that motion is is not known), and bit 0x20 touches the zones and moves to phase 1.
   Both fields are unknown (unknowns.tsv).

   Games: File 2 only.
   Versions: Japanese. */
s32 handle_zone_action_phase(ActorD *a) {
    if (Char_DoZoneAction((DrawObjFull *)a, 0) != 0) {
        Char_SendUpdate((DrawObjFull *)a, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    if (a->unkBB4 != 0) {
        if (gPartnerZoneLock & 1) {
            return 0;
        }
        a->unkC92 = a->unkC8F;
        Char_TouchZones((DrawObjFull *)a, 1, 6);
        a->act[2] = 1;
        return 1;
    }
    if (a->unkF88 & 0x10) {
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart((DrawObjFull *)a); /* remember where it stands as this begins */
        Char_StartMotion((DrawObjFull *)a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        return 1;
    }
    if (a->unkF88 & 0x20) {
        a->unkC92 = a->unkC8F;
        Char_TouchZones((DrawObjFull *)a, 1, 6);
        a->act[2] = 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.

   Games: File 2 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}
