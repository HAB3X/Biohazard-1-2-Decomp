/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_f2.c */
/* File 2's own copies of steps and control checks from push_and_scripted.c: doors, the special way of moving of steps
   0x74 to 0x7E, a few short animations, and the checks that run beside the steps.

   Steps are action 1's (the character's normal moving about; act[1] is the step) from File 2's step table
   jtbl_006DED10 (action_tables_f2.c). Control checks come from File 2's table D_0071ED30 (game_ptr_tables_f2.c), one
   per step of action 1: each may start a new action from what the player presses. This file reads the character
   through ActorD, whose members are still mostly raw offsets; where File 1's DrawObjFull names the same thing, the
   comments say so (unkF90 is the held controls, unkFB6 the stick's up/down reading, unkD14 the "starting a special
   animation" flag, unk4E4 to unk4EC the animation's own movement, unk544 the action flags, unkC8C the item in hand,
   unkBB8 the status marks, unkBBC the flags, unk54F "casts a shadow", unkBC4 the virus gauge, unkBD4 the critical-hit
   chance, unkCE5 the presses still needed to break free, unkCEA the animation's passed marks, unkCC0 the pushed
   object).
   A zone action is going through a door or using another marked place the character has asked for
   (Char_DoZoneAction); Char_CheckZonesAndIdle tries that, and the lean against a pushable object, for a player.
   Step numbers are in hex (base 16): 0xB0 is step 176.

   Frames: 60 a second; with gOptions.halfRate the game runs at 30 and halves its frame counts. Angles: 0x10000 is a
   full turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "savedtarget.h"
#include "gamecond.h"
#include "game_items_inventory_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "player_push_and_scripted_f2_decls.h"
#include "push_and_scripted_f2_decls.h"
#include "enums/actor_type.h"

s32 Char_CheckZonesAndIdle(ActorD *a);
void Char_DropHeldItems(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotionRef(ActorD *a, f32 start, f32 blend, void *ref);
s32 Char_TakeMotionChange(ActorD *a);
void Actor_SetTrackRestartMarks(ActorD *a);
void or_primary_motion_track_flags_82(ActorD *a);
s8 Player_ReduceMashCount(ActorD *a);
void Char_SendUpdate(ActorD *a, s32 x);
s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);

void Char_ClearStart(ActorD *a);
s16 Char_GetTurnSpeed(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void Player_StartYawModelTask(ActorD *a, u8 model, u8 b);

/* File 2's control check (the test run each frame beside a step) for step 0xB0 of action 1, the shove of a heavy
   object (Char_PushBoxWithSoundF2). It does nothing and answers 0 ("no new action"): the player cannot break off a
   shove.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604230(void) {
    return 0;
}

/* File 2's control check (the test run each frame beside a step) for step 0xB1 of action 1, the last shove of a heavy
   object (Char_SendPushRequestAndStandF2). It does nothing and answers 0 ("no new action"): the player cannot break
   it off.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604240(void) {
    return 0;
}

/* File 2's control check for step 0xB6 of action 1 (File 1's roll_gauge_boost_or_reset). In piece 3 it picks one of
   two outcomes at random, even odds: the character's critical-hit chance (unkBD4, the 4 bytes at 0xBD4: a percentage,
   File 1's critChance) rises by 10 points, up to 100, and on-screen message 0x16 shows for 60 frames; or it drops to
   0 and message 0x17 shows. (The words of the two messages are in the game's message list, not read yet.)
   What the player sees: the coin toss: a short message after the step's two animations, and the next hits are more
   likely to be critical, or no longer.
   When the game runs it: once a frame while a character is in step 0xB6, the coin toss (Actor_EnterStepB6 starts it
   when the character takes the coin, item 0x193).
   In: a, the character. Out: 1 when it rolled, or when a zone or push action started for a player; else 0.
   Name: worked out from what it does.

   How the games differ: File 2 adds 10 points (File 1: 15) and answers 1 after the roll (File 1: 0).

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_RollCritChance(ActorD *a) {
    u8 reset;

    if (a->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->act[2] != 3) {
        return 0;
    }
    /* match: (kept this way to rebuild the original exactly) the "?:" form gives the same answer as "== 0" but builds
       the original's code; the plain test does not. */
    reset = (random_number(1) & 1) ? 0 : 1;
    if (reset != 0) {
        a->unkBD4 = a->unkBD4 + 10.0f;
        if (!(a->unkBD4 <= 100.0f)) {
            a->unkBD4 = 100.0f;
        }
    } else {
        a->unkBD4 = 0.0f;
    }
    if (reset != 0) {
        TimedText_ShowMode2For60(0x16);
    } else {
        TimedText_ShowMode2For60(0x17);
    }
    return 1;
}

/* File 2's control check (the test run each frame beside a step) for step 0x61 of action 1, the walk to a spot, wait
   and walk on (Char_AlignWaitThenMoveF2). It does nothing and answers 0 ("no new action"): a scripted walk cannot be
   broken off.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604B80(void) {
    return 0;
}

/* File 2's copy of the control check for step 0x11 of action 1 (see push_and_scripted.c): it lets the player leave the
   held pose.
   What the player sees: the character holds a pose; easing off the stick ends the hold, and pressing any direction
   afterwards walks them off at once.
   When the game runs it: once a frame while a character is in step 0x11.
   In: a, the character. Out: 1 when it started action 1 again or a zone action started, else 0.
   Pieces (act[2]):
     2  holding: button 0x80 of the held controls (unkF90; which button is not named yet), or the stick pushed less
        than a quarter of the way down (unkFB6, its up/down reading, above -0x40 out of -0x80), moves on to piece 3
     3  closing: once the closing animation's frame (unk200[1], the 4 bytes at 0x204) reaches 10, the step ends (piece
        0xFF)
     4  any direction held ends the held pose and starts normal moving about at once
   Name: worked out from what it does (it routes the character by the stick; ending the held pose is what it does).

   Games: File 2 only.
   Versions: Japanese. */
s32 route_actor_by_stick(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 2:
        if ((a->unkF90 & 0x80) || a->unkFB6 > -0x40) {
            a->act[2] = 3;
        }
        break;
    case 3:
        if (!(a->unk200[1] < 10.0f)) {
            a->act[2] = 0xFF;
        }
        break;
    case 4:
        if (a->unkF90 & 0xF) { /* any direction pressed */
            a->unkCEA |= 0x20; /* the animation's passed marks (byte 0xCEA): 0x20, it was cut short */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_RunAction(a);
            return 1;
        }
        break;
    }
    return 0;
}

/* File 2's control check for step 0xBA of action 1: the player must press buttons fast enough to break free before the
   virus gauge fills.

   What the player sees: when the character's virus gauge (unkBC4, at byte 0xBC4) reaches the character's limit
   (gVirusMax, each character's highest virus value), they drop what they hold and die (action 4, step 9; others see
   motion kind 0xA0, dying). Until then, each round of the struggle (the pieces below 0xA of this step, while the
   character fights to break free) starts the count of presses still needed (unkCE5, File 1's struggle) at 40;
   Player_ReduceMashCount takes one off for each press. When the count runs out, the character breaks free: the step
   moves on to piece 0xA and the other players' machines are told.
   When the game runs it: once a frame while a character is in step 0xBA.
   In: a, the character. Out: 1 when it died, won the round, or a zone action started; else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 check_virus_gauge_full(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->unkBC4.word >= gVirusMax[a->set]) { /* the virus gauge is full */
        a->unkBB8.word |= 0x140; /* status marks 0x100 (down) and 0x40 (not known yet) */
        Char_DropHeldItems(a, 0); /* drop what it holds */
        a->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        a->act[0] = 4;
        a->act[1] = 9;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0;
        return 1;
    }
    if (a->act[2] == 0) {
        a->unkCE5 = 0x28; /* a new count of 40 */
    } else if (a->act[2] < 0xA) {
        if (Player_ReduceMashCount(a) <= 0) {
            a->unkCE5 = 0x28; /* a new count of 40 */
            a->act[2] = 0xA;
            Char_SendUpdate(a, 1); /* (online) send its new step to the other players' machines */
            return 1;
        }
    }
    return 0;
}

/* File 2's copy of Mark's own special action check (see push_and_scripted.c): in pieces 10 and 11 (0xA, 0xB) of his
   hold, left and right turn him 364 of the 65536 steps of a full turn each 60th of a second (about 2 degrees; twice
   that each frame at 30 a second); letting go of the run control (button 0x10 of the held controls, unkF90) or the
   aim controls (0x440) ends the hold.
   What the player sees: while Mark holds his special pose, the player turns him left and right.
   When the game runs it: once a frame in his special action (File 2's action-2 step runner).
   In: a, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Mark_CheckSpecialAction(ActorD *a) {
    s16 step = 0x16C;
    s32 flags;

    if (a->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 0xA:
    case 0xB:
        step *= (s16)(gOptions.halfRate ? 2 : 1);
        if (a->unkF90 & 8) { /* right held: turn right */
            a->rot[1] -= step;
        }
        if (a->unkF90 & 4) { /* left held: turn left */
            a->rot[1] += step;
        }
        flags = a->unkF90;
        if (!(flags & 0x10) || !(flags & 0x440)) {
            a->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Step 109 (0x6D) of action 1 (File 2's initialize_resource_flag): with the item in hand hidden, the character holds
   its pose at a door (D_0071DC78, this step's animation list) with no shadow. Others see motion kind 0x2B (at a door).
   What the player sees: the character stands at the door with empty hands until the door scene moves it on.
   When the game runs it: once a frame while the character is in step 0x6D (after step 0x6C).
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00605820(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40; /* its flags (byte 0xBBC): mark 0x40 while at the door (what it changes is not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unk54F = 0; /* casts a shadow (byte 0x54F): no shadow */
    a->unkBB8.word |= 0x800; /* its status (byte 0xBB8): mark 0x800, it cannot be hurt */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: start this step again */
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0;
        ItemSlot_SetModelShown(a->unkC8C, 0); /* hide the item in hand */
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 0.0f, D_0071DC78);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        return;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 111 (0x6F) of action 1: the character plays its door animation (D_006DC128, this step's list: animation 0x2D6)
   while the door's model swings with it (Player_StartYawModelTask, movement 3 of the door), then stands. Both games
   use this step; this is File 2's own copy.
   What the player sees: the character works the door as it swings, then stands.
   When the game runs it: once a frame while the character is in step 0x6F.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (the numbers are the animation 0x2D6).

   Games: File 2 only.
   Versions: Japanese. */
void play_descriptor_2d6_with_task(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40; /* its flags (byte 0xBBC): mark 0x40 while at the door (what it changes is not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: start this step again */
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC128);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Player_StartYawModelTask(a, a->doorModel, 3); /* the door's model swings with the character */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Steps 0x75 and 0x76 of action 1: in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into
   after a climb; what it looks like is not worked out yet), the character turns on the spot at its turn speed, one
   way in step 0x75 and the other in 0x76, holding that move's animation (D_006DC188, its list).
   What the player sees: the character turns on the spot while keeping that pose.
   When the game runs it: once a frame in one of these steps (both games' tables). An outside change of animation sends
   it back to step 0x74.
   In: a, the character. Out: nothing. Others see motion kind 0x2D.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SteerWhileTurningInPlace(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: give up */
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        return;
    }
    switch (a->act[1]) {
    case 0x75:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x76:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_ClearStart(a); /* forget the place it started from: this move travels */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        if (a->motion != 0x2DE) { /* not already in this move's animation 0x2DE: start it */
            switch (a->act[1]) {
            case 0x75:
                Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC188);
                break;
            case 0x76:
                Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC188);
                break;
            }
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* File 2's copy of steps 119 to 121 (0x77 to 0x79) of action 1: in the special way of moving of steps 0x74 to 0x7E
   (the one step 0x63 leads into after a climb), the character walks forwards (D_006DC188, that move's animation
   list), going straight on (0x77) or turning one way (0x78) or the other (0x79) at its turn speed. Others see motion
   kind 0x2E.
   What the player sees: the character walks on in that pose, steered left or right.
   When the game runs it: once a frame in one of these steps; an outside change of animation sends it back to step
   0x74.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are its three steps).

   Games: File 2 only.
   Versions: Japanese. */
void steer_states77_78_79(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: give up */
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        return;
    }
    switch (a->act[1]) {
    case 0x77:
        break;
    case 0x78:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x79:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x2E; /* what others see it doing: number 0x2E (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_ClearStart(a); /* forget the place it started from: this move travels */
        if (a->motion != 0x2DE) { /* not already in this move's animation 0x2DE: start it */
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC188);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* File 2's copy of steps 122 to 124 (0x7A to 0x7C) of action 1: as steer_states77_78_79, backing away in that special
   way of moving (D_006DC190, its animation list: animation 0x2DF): straight back (0x7A), or turning one way (0x7B) or
   the other (0x7C). Others see motion kind 0x2F.
   What the player sees: the character backs away in that pose, steered left or right.
   When the game runs it: once a frame in one of these steps; an outside change of animation sends it back to step
   0x74.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are its three steps).

   Games: File 2 only.
   Versions: Japanese. */
void steer_states7a_7b_7c(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: give up */
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        return;
    }
    switch (a->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    case 0x7C:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x2F; /* what others see it doing: number 0x2F (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_ClearStart(a); /* forget the place it started from: this move travels */
        if (a->motion != 0x2DF) { /* not already in this move's animation 0x2DF: start it */
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC190);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 125 (0x7D) of action 1: in the special way of moving of steps 0x74 to 0x7E, the character plays one movement
   (D_006DC198, this step's list: animation 0x2DD; what it shows is not worked out yet) once and goes back to the held
   pose of step 0x74.
   What the player sees: one movement in that pose, then the character holds still again.
   When the game runs it: once a frame while the character is in step 0x7D.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (the numbers are the animation 0x2DD and the step it goes back to).

   Games: File 2 only.
   Versions: Japanese. */
void play_descriptor_2dd_then_step_74(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: start this step again */
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC198);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            a->act[0] = 1;
            a->act[1] = 0x74;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
        }
        break;
    }
}

/* Step 126 (0x7E) of action 1: the way out of the special way of moving of steps 0x74 to 0x7E: the character plays
   one movement (D_006DC1A0, this step's list: animation 0x2E1) once and stands.
   What the player sees: the character comes out of that pose and stands normally.
   When the game runs it: once a frame while the character is in step 0x7E.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (the numbers are the animation 0x2E1).

   Games: File 2 only.
   Versions: Japanese. */
void play_descriptor_2e1_then_return(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: start this step again */
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC1A0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Step 222 (0xDE) of action 1: in the special way of moving of steps 0x74 to 0x7E, the character turns about: it
   plays the turn (D_006DC1C8, this step's list: animation 0x2E3), turns half round, starts the held pose again
   (D_006DC170, step 0x74's list) and goes back to step 0x74.
   What the player sees: the character turns round in that pose and holds still again.
   When the game runs it: once a frame while the character is in step 0xDE.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animation 0x2E3).

   Games: File 2 only.
   Versions: Japanese. */
void play_descriptor2e3_turn_half_circle(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: start this step again */
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC1C8);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->rot[1] += 0x8000; /* turn half round */
        Char_StartMotionRef(a, 0.0f, 0.0f, D_006DC170);
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        break;
    }
}

/* Step 183 (0xB7) of action 1: the character plays one animation (D_006DC3C0, this step's list: animation 0xF6; what
   it shows is not worked out yet) at a fixed speed (D_249228, a number kept in the game's data; its value is not
   read yet) and stands. Others see motion kind 0x37 (not named yet).
   What the player sees: one animation, then the character stands normally.
   When the game runs it: once a frame while the character is in step 0xB7; its control check (func_00604AC0) lets a
   player's zone action or lean break it off.
   In: a, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the motion kind 0x37 and the
   animation 0xF6).

   Games: File 2 only.
   Versions: Japanese. */
void play_visual37_descriptorf6(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: give up */
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x37; /* what others see it doing: number 0x37 (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_006DC3C0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, D_249228) == 1) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
    case 0xFF:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* File 2's copy of step 60 (0x3C) of action 1: the character plays one animation (D_0023AC58: animation 0xE3; what it
   shows is not worked out yet) once at normal speed, then stands. Others see motion kind 0x42 (not named yet).
   What the player sees: one animation, then the character stands normally.
   When the game runs it: once a frame while the character is in step 0x3C; its control check (func_00604CA0) lets a
   player's zone action or lean break it off.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void play_visual_42_then_return(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) { /* told from outside to change its animation: give up */
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x42; /* what others see it doing: number 0x42 (not named yet) */
        a->unkD14 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        /* runs on into piece 1 */
    case 1:
        a->act[2]++; /* on to the next piece */
        a->unkBC0 = 1.0f; /* its animation speed (unkBC0, File 1's motionSpeed): normal speed */
        Char_StartMotionRef(a, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Finds the player who leads a push of the same heavy object as this character: the one with mark 0x20000000 in its
   status (File 2's "leads the push" mark) and the same pushed object (unkCC0, the byte at 0xCC0: the object's place
   in the room's object list).
   When the game runs it: File 2's control check for step 0xAF (its code at 0x00604250 is not in C yet) asks it while
   a character gets ready to push, to join a push another player leads.
   In: a, the character. Out: that player, or none (NULL) when nobody leads.

   Games: File 2 only.
   Versions: Japanese. */
ActorD *func_0060F750(ActorD *a) {
    u32 i;
    ActorD *e;

    for (i = 0; i < gCharacterCount; i++) {
        e = &gPlayers[i];
        if ((e->unkBB8.word & 0x20000000) && a->unkCC0 == e->unkCC0) {
            return e;
        }
    }
    return NULL;
}

/* Plays a sound for the enemy that holds the character: the character's held-by slot (unkB35, the byte at 0xB35: its
   row in gEnemySets, the list of the room's enemies) names the enemy, and when that enemy is in use and shown, the
   code at 0x007101B0 (not in C yet) picks a sound for it at random and plays it at the enemy (sound bank 12).
   When the game runs it: once a frame in File 2's step 0xBA of action 1 (its code at 0x0060EF00 is not in C yet),
   the struggle against an enemy's hold.
   What the player sees: the holding enemy's growls during the struggle.
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0060F7C0(ActorD *a) {
    u8 slot = a->unkB35;
    u8 id = gEnemySets[slot].obj;
    PoolEntry *e = &gEnemyPool[id];

    if (e == NULL || e->active == 0 || e->visible == 0) {
        return;
    }
    Enemy44_HurtWithBody(e, id, slot * 0x60, slot);
}
