/* FILE 2 ONLY | game > rooms > player_zone_actions_f2.c */
/* Two of File 2's control checks (the tests the game runs each frame beside a step of action 1, from File 2's table
   D_0071ED30) that look for zone actions: going through a door or using another marked place the character has asked
   for (Char_DoZoneAction).

   - handle_zone_action_phase is the check of steps 0x90 and 0x91 (holding at a door for a minute);
   - check_player_zones_and_idle runs the zone and lean checks for a player's character.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"
#include "enums/actor_type.h"

/* The word at 0x4912B8 (symbol gGamePlayFrames: the count of frames of play). It is read at its address: using the
   symbol changes the original's code. Its mark 1 is set on every other frame. */
#define gPartnerZoneLock (*(s32 *)0x4912B8)

/* The control check of steps 0x90 and 0x91 of action 1 in File 2 (the character holds at a door for a minute,
   Char_EndInteractionAndHoldF2). When a zone action fires (Char_DoZoneAction) it tells the other players' machines
   (update kind 3: the door it goes through) and answers 1. Otherwise:
   - a computer-controlled partner (unkBB4, byte 0xBB4: File 2's "is a partner" mark) touches the zones on every
     other frame (when mark 1 of the frame count is clear) and moves to piece 1;
   - a player who presses the run button (mark 0x10 of unkF88, the buttons pressed this frame) gives up and stands
     (the standing animation 0x2050);
   - a player who presses the action button (mark 0x20, CTRL_CONFIRM) touches the zones and moves to piece 1.
   Touching the zones (Char_TouchZones, kinds 1 and 6) first makes the item in hand the item used (unkC92, the item
   used on someone this frame, takes unkC8F, the item it uses).
   What the player sees: while the character waits at the door, the action button goes on through it and the run
   button walks away.
   When the game runs it: once a frame beside steps 0x90 and 0x91 (File 2's control-check table D_0071ED30).
   Out: 1 when it changed the step or a zone action started, else 0.
   Name: worked out from what it does.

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
        a->unk544 &= ~1; /* its action flags (bytes 0x544): flag 1 off, no longer tilting to the ground */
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

/* File 2's control check (the test run each frame beside a step) for steps 0x21, 0x22, 0x25, 0x2F, 0x31, 0x38 and
   others of action 1: for a player (type 0) it tries a zone action (a door or marked place it asked for) or a lean
   against a pushable object (Char_CheckZonesAndIdle); either breaks off the step. Out: 1 when one started.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}
