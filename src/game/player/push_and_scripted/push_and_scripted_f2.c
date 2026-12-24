/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_f2.c */
/* Pushing objects, holding and releasing others, scripted walking. */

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

/* A pool entry of 0xDB0 bytes whose first two bytes say it is in use and shown. */

/* Returns 0.
   File 2 only. */
s32 func_00604230(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00604240(void) {
    return 0;
}

/* In step 3 a coin flip either raises the player's value at 0xBD4 by 10 (to at most 100) and shows text 0x16, or clears
   it and shows text 0x17. Returns 1 when it did, or when the zone and idle check ends the action.
   File 2 only. */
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

/* Returns 0.
   File 2 only. */
s32 func_00604B80(void) {
    return 0;
}

/* Action-phase handler: phase 2 moves to phase 3 on flag 0x80 or when the stick value at 0xFB6 is above -0x40, phase 3
   ends once the value at 0x204 reaches 10, and phase 4 restarts the action as action 1 when any direction flag is held
   (returning 1). Returns 1 as well when the zone check ends the action.
   File 2 only. */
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

/* Action-phase handler: a player whose virus count has reached the character's limit drops what they hold and goes to
   action 4 step 9 (returning 1). Otherwise phase 0 sets byte 0xCE5 to 0x28, and phases below 10 end once the 0xCE5
   count is used up.
   File 2 only. */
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
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        return 1;
    }
    if (a->act[2] == 0) {
        a->unkCE5 = 0x28;
    } else if (a->act[2] < 0xA) {
        if (Player_ReduceMashCount(a) <= 0) {
            a->unkCE5 = 0x28;
            a->act[2] = 0xA;
            Char_SendUpdate(a, 1); /* (online) send its new step to the other players' machines */
            return 1;
        }
    }
    return 0;
}

/* Action-phase handler for steps 0xA and 0xB: turns the actor left or right by 364 units a frame (twice that with the
   option byte set) while the left or right flag is held, and leaves the phase when the button is released. Returns 1
   when the zone check ends the action.
   File 2 only. */
s32 steer_actor_yaw(ActorD *a) {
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

/* Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion set entry at
   D_0071DC78 (phase 0 sets the state up and falls into phase 1) and plays it from then on.
   File 2 only. */
void func_00605820(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unk54F = 0;
    a->unkBB8.word |= 0x800;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        set_resource_instance_high_flag(a->unkC8C, 0);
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

/* Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the
   animation and then returns to the base action with motion 0x2050.
   File 2 only. */
void play_descriptor_2d6_with_task(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC128);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Player_StartYawModelTask(a, a->doorModel, 3);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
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

/* Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes
   to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void Char_SteerWhileTurningInPlace(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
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
        a->unkD14 = 1;
        Char_ClearStart(a);
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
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

/* Plays motion 0x2DE: step 0x77 without turning, steps 0x78 and 0x79 turning the actor one way or the other by its turn
   speed; goes to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void steer_states77_78_79(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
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
    case 1:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x2E; /* what others see it doing: number 0x2E (not named yet) */
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->motion != 0x2DE) {
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC188);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays motion 0x2DF: step 0x7A without turning, steps 0x7B and 0x7C turning the actor one way or the other by its turn
   speed; goes to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void steer_states7a_7b_7c(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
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
    case 1:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x2F; /* what others see it doing: number 0x2F (not named yet) */
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->motion != 0x2DF) {
            Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC190);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 step 0x74.
   File 2 only. */
void play_descriptor_2dd_then_step_74(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC198);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[0] = 1;
            a->act[1] = 0x74;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
        }
        break;
    }
}

/* Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with
   motion 0x2050.
   File 2 only. */
void play_descriptor_2e1_then_return(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC1A0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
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

/* Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 step
   0x74.
   File 2 only. */
void play_descriptor2e3_turn_half_circle(ActorD *a) {
    a->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 20.0f, D_006DC1C8);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->rot[1] += 0x8000;
        Char_StartMotionRef(a, 0.0f, 0.0f, D_006DC170);
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        break;
    }
}

/* Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then
   returns to the base action with motion 0x2050.
   File 2 only. */
void play_visual37_descriptorf6(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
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
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
        a->act[2]++; /* on to the next piece */
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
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
        a->unk544 &= ~1;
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

/* Plays visual 0x42 at unit rate: starts its motion reference, waits for the animation and then returns to the base
   action with motion 0x2050.
   File 2 only. */
void play_visual_42_then_return(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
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
        a->unkD14 = 1;
        Char_SaveStart(a); /* remember where it stands as this begins */
    case 1:
        a->act[2]++; /* on to the next piece */
        a->unkBC0 = 1.0f;
        Char_StartMotionRef(a, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->motionKind = 0; /* what others see it doing: nothing special */
        a->unk544 &= ~1;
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

/* The player with status flag 0x20000000 whose byte at 0xCC0 equals the given actor's; NULL when there is none.
   File 2 only. */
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

/* Passes the pool entry of the actor's character to func_007101B0 when the entry is in use and shown.
   File 2 only. */
void func_0060F7C0(ActorD *a) {
    u8 slot = a->unkB35;
    u8 id = gEnemySets[slot].obj;
    PoolEntry *e = &gEnemyPool[id];

    if (e == NULL || e->active == 0 || e->visible == 0) {
        return;
    }
    func_007101B0(e, id, slot * 0x60, slot);
}
