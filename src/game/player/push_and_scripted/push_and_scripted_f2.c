/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_f2.c */
/* File 2's own copies of steps and control checks from push_and_scripted.c: doors, the special way of moving of steps
   0x74 to 0x7E, a few short animations, and the checks that run beside the steps.

   Steps are action 1's (the character's normal moving about; act[1] is the step) from File 2's step table
   jtbl_006DED10 (action_tables_f2.c). Control checks come from File 2's table D_0071ED30 (game_ptr_tables_f2.c), one
   per step of action 1: each may start a new action from what the player presses. This file reads the character
   through ActorD, whose members are still mostly raw offsets; where File 1's DrawObjFull names the same thing, the
   comments say so (unkF90 is the held controls, unkD14 the "starting a special animation" flag, unk4E4 to unk4EC the
   animation's own movement, unk544 the action flags, unkC8C the item in hand).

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

/* Does nothing and answers 0 ("no new action"): File 2's control check for step 0xB0 of action 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604230(void) {
    return 0;
}

/* Does nothing and answers 0 ("no new action"): File 2's control check for step 0xB1 of action 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604240(void) {
    return 0;
}

/* File 2's control check for step 0xB6 of action 1 (File 1's roll_gauge_boost_or_reset). In piece 3 it picks one of
   two outcomes at random, even odds: the value at 0xBD4 (a percentage, File 1's critChance) rises by 10 points, up to
   100, and on-screen text 0x16 shows; or it drops to 0 and text 0x17 shows.
   When the game runs it: once a frame while a character is in step 0xB6.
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
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the conditional form
       puts the flag in the original's register; `== 0` does not. */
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

/* Does nothing and answers 0 ("no new action"): File 2's control check for step 0x61 of action 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00604B80(void) {
    return 0;
}

/* File 2's copy of the control check for step 0x11 of action 1 (see push_and_scripted.c): it lets the player leave the
   held pose.
   When the game runs it: once a frame while a character is in step 0x11.
   In: a, the character. Out: 1 when it started action 1 again or a zone action started, else 0.
   Pieces (act[2]):
     2  holding: control 0x80, or the stick's up/down reading (0xFB6) above -0x40, moves on to piece 3
     3  closing: once the value at 0x204 (the second animation's frame) reaches 10, the step ends (piece 0xFF)
     4  any direction held starts normal moving about at once
   Name: worked out from what it does.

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
        if (a->unkF90 & 0xF) {
            a->unkCEA |= 0x20;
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

/* File 2's control check for step 0xBA of action 1: the player must wear a count down before the virus gauge fills.

   What the player sees: when the character's virus gauge (0xBC4) reaches the character's limit (gVirusMax), they drop
   what they hold and die (action 4, step 9; others see motion kind 0xA0, dying). Until then, each round of the
   struggle starts the count at 0xCE5 at 40 (0x28); Player_ReduceMashCount wears it down (its name guesses button
   presses). When the count runs out, the step moves on to piece 0xA and the other players' machines are told.
   When the game runs it: once a frame while a character is in step 0xBA.
   In: a, the character. Out: 1 when it died, won the round, or a zone action started; else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 check_virus_gauge_full(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->unkBC4.word >= gVirusMax[a->set]) {
        a->unkBB8.word |= 0x140;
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

/* File 2's copy of Mark's own special action check (see push_and_scripted.c): in pieces 0xA and 0xB, left and right
   turn him 0x16C a frame (about 2 degrees; twice that at 30 frames a second); letting go of the run (0x10) or aim
   (0x440) control ends the hold.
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
        if (a->unkF90 & 8) {
            a->rot[1] -= step;
        }
        if (a->unkF90 & 4) {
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

/* Step 0x6D of action 1 (File 2's initialize_resource_flag): with the item in hand hidden, the character holds the
   animation D_0071DC78 at a door. Others see motion kind 0x2B.
   When the game runs it: once a frame while the character is in step 0x6D (after step 0x6C).
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00605820(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unk54F = 0;
    a->unkBB8.word |= 0x800;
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

/* Step 0x6F of action 1: the character plays the animation D_006DC128 at a door while the door's model swings with it
   (door model task 3), then stands.
   When the game runs it: once a frame while the character is in step 0x6F (both games' tables).
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void play_descriptor_2d6_with_task(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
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
   after a climb; what it looks like in the game is not proven yet), the character turns on the spot at its turn speed,
   one way in step 0x75 and the other in 0x76, holding the animation D_006DC188.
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
        Char_ClearStart(a);
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0; /* the animation must not move it this frame (4E4 to 4EC) */
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        if (a->motion != 0x2DE) {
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

/* File 2's copy of steps 0x77 to 0x79 of action 1: in the same way of moving, the character holds the moving animation
   D_006DC188, going straight on (0x77) or turning one way (0x78) or the other (0x79) at its turn speed. An outside
   change of animation sends it back to step 0x74. Others see motion kind 0x2E.
   Name: worked out from what it does.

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
        Char_ClearStart(a);
        if (a->motion != 0x2DE) {
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC188);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* As steer_states77_78_79, for steps 0x7A to 0x7C and the animation D_006DC190 (0x7B turns one way, 0x7C the other).
   Others see motion kind 0x2F.
   Name: worked out from what it does.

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
        Char_ClearStart(a);
        if (a->motion != 0x2DF) {
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC190);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0x7D of action 1: the character plays the animation D_006DC198 once and goes back to the held pose of step
   0x74.
   Name: worked out from what it does.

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

/* Step 0x7E of action 1: the character plays the animation D_006DC1A0 once and stands: the way out of steps 0x74 to
   0x7E.
   Name: worked out from what it does.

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

/* Step 0xDE of action 1: the character plays the animation D_006DC1C8, turns half round, starts the held animation
   D_006DC170 and goes back to step 0x74.
   Name: worked out from what it does.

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

/* Step 0xB7 of action 1: the character plays one animation at the game's animation speed and stands. Others see motion
   kind 0x37.
   When the game runs it: once a frame while the character is in step 0xB7.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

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

/* File 2's copy of step 0x3C of action 1: the character plays one animation once at normal speed, then stands. Others
   see motion kind 0x42.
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
        a->unkBC0 = 1.0f;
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

/* Finds the player who leads a push of the same object as this character: status bit 0x20000000 (File 2's "leads the
   push" bit) and the same value at byte 0xCC0.
   In: a, the character. Out: that player, or NULL when there is none.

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

/* Hands the character's enemy-pool entry (the slot at byte 0xB35 in gEnemySets) to func_007101B0, when the entry is in
   use and shown.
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
    func_007101B0(e, id, slot * 0x60, slot);
}
