/* BOTH GAMES | game > player > player_11.c */
/* Players: raising and lowering File 1's virus gauge, the "use item" pose start, standing and walking (action 1, steps
   0 and 9 to 0xB), lining up at a lift, two weapon steps of action 2, clearing the claim slots and script timers, and
   a sort by distance. Frames are 30 a second.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "relation.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "char_action_steps.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_movement_decls.h"
#include "game_player_decls.h"
#endif
#include "player_11_decls.h"
#include "game_player_types.h"
#ifdef VERSION_F2
#include "player_11_f2_names.h"
#endif

s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
f32 Player_GetVirusPercent(void);
s32 actor_gauge_threshold(DrawObjFull *o, f32 pct);
extern f32 D_00239DC8;
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
extern u8 D_006DC4A8[];

void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
s16 Char_GetTurnSpeed(DrawObjFull *o);
#endif

extern u8 gClaimHolders[0x10];
extern u8 gClaimTimes[0x10];
extern u8 gClaimCounts[0x10];
extern u8 D_0048AE50[0x10];

void ScriptTimers_Clear(void);
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids);

/* Raises or lowers the virus gauge of this machine's player by amount (virus points). A hit calls it with the virus the
   hit gives (player.c). Mode 0 adds: not while one of the three medicines still holds the virus back (virusHold1 to 3),
   nor when the character is infected for good (flag 0x1000), nor with status bit 0x400000 (what that bit is for is
   not known yet). It records the 50%, 70% and 90% events on the way (Virus_SendThresholdMessages) and, once the gauge
   is at the "full" percentage kept in the game's data (the number player.c's gauge-full test also uses), calls
   actor_gauge_threshold (its answer is not used).
   What the player sees: the virus gauge on the status screen rises or falls.
   The gauge stops at the character's full value (gVirusMax); the first time it gets there on the machine that plays it,
   it sets flag 0x10000000 and records event 0x24. Mode 1 takes amount off, down to 0.
   In: o; amount; mode. Out: 1 when mode 0 filled the gauge, else 0. Another machine's player and NPCs are left alone
   (0).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 adjust_virus_gauge_with_gates(DrawObjFull *o, u16 amount,
        s8 mode) {
    u32 gauge;
    u32 limit;

    /* Only this machine's player; never an NPC. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGamePlayerNo[0]) {
            return 0;
        }
        break;
    case ACTOR_TYPE_NPC:
        return 0;
    }
    switch (mode) {
    case 0:
        /* Adding: not while a medicine holds the virus back, nor once infected for good (flag 0x1000), nor with
           status bit 0x400000. */
        if (o->virusHold1 != 0 || o->virusHold2 != 0 || o->virusHold3 != 0) {
            return 0;
        }
        if (o->flags & 0x1000) {
            return 0;
        }
        if (o->status & 0x400000) {
            return 0;
        }
        /* Record the 50/70/90% events passed, add, and check the set point. */
        gauge = o->virus;
        Virus_SendThresholdMessages(o, gauge, gauge + amount);
        o->virus += amount;
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            actor_gauge_threshold(o, 100.0f);
        }
        /* Full: stop there; the first time, flag 0x10000000 and event 0x24. */
        limit = gVirusMax[o->character];
        if ((u32)o->virus >= limit) {
            o->virus = limit;
            if (is_locally_controlled_actor(o) == 1) {
                if (!(o->flags & 0x10000000)) {
                    o->flags |= 0x10000000;
                    Log_EventRecordWithValues(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        /* Taking off: not below 0. */
        gauge = o->virus - amount;
        if ((s32)gauge <= 0) {
            o->virus = 0;
        } else {
            o->virus = gauge;
        }
        return 0;
    default:
        return 0;
    }
}
#ifdef NON_MATCHING

/* Starts the "use item" pose (action 1, step 0x24, motion kind 0x15) with the room item in slot: the character puts the
   item away first if it holds it, and the server gets the notice (kind 2, clear_answer_and_send_item_message). A
   partner uses it when it hands an item to player 0 (helping_the_player.c).
   Out: 1 when the slot is empty or the character cannot use an item now (Char_ItemActionBlocked), else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: a draft (NON_MATCHING): 4 machine words still differ from the original, only in which of the processor's
   working slots (registers) hold two numbers being compared; the game runs the original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
s32 admit_item_action_24_and_put_away_hand(DrawObjFull *o, s32 slot) {
    /* Nothing there, or the character cannot use an item now. */
    if (gRoomItems[(u8)slot].active == 0) {
        return 1;
    }
    if (Char_ItemActionBlocked(o, 6)) {
        return 1;
    }
    /* Put the item away if it is the one in hand, then start the pose and tell the server. */
    o->useItem = slot;
    if ((u8)slot == o->handItem) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    o->motionKind = 0x15; /* what others see it doing: number 0x15 (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    clear_answer_and_send_item_message(o, 2, slot);
    return 0;
}
#endif

/* A character stands and idles: the standing animation (0x2050) plays out, then the idle one (0x2051) loops. Action 1
   uses it for step 0 (normal standing) and steps 0x3D, 0x41, 0x84 to 0x87 and 0xB3; action 2 (the weapon and item
   steps) for steps 0x12 and 0x13 (File 1's lists of action 1's and action 2's steps).
   When it runs: once a frame while the character stands.
   Pieces (act[2]): 0 stops it and starts the standing animation at once; 1 (where the other steps leave it after
   starting that animation themselves) runs straight on into 0xA, which plays it to its end, then starts the idle
   animation (unless motion 0x2001 plays) and goes on to 0xB, which plays that. An animation change ordered from outside
   starts again at piece 0; a change of condition (fine, caution, danger) hands over to step 0x62 at once
   (Char_CheckConditionChange).
   Name: worked out from what it does.
   How the games differ: File 2 also plays the new condition's animation at once (Char_PlayConditionMotion). File 2's
   tables use their own copies for some of these steps (docs/VALUES.md).

   Games: Both games.
   Versions: Japanese. */
void Char_StepStand(DrawObjFull *o) {
    o->flags |= 0x100;
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    /* The condition changed: step 0x62 takes over. */
    if (Char_CheckConditionChange(o)) {
#ifdef VERSION_F2
        Char_PlayConditionMotion((ActorF2 *)o);
#endif
        return;
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->startingMotion = 0;
        Char_ClearStart(o);
        o->vel[0] = 0;
        o->vel[1] = 0;
        o->vel[2] = 0;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    case 1:
        /* The standing animation was started by the step before: keep it. */
        o->act[2] = 0xA;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->startingMotion = 0;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* fall through */
    case 0xA:
        /* At the end of the standing animation, the idle one (0x2051, blended in over 8 animation frames). */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
            if (o->motion != 0x2001) {
                Char_StartMotion(o, 0x2051, 0.0f, 8.0f);
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
                return;
            }
        }
        break;
    case 0xB:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }

}

/* Action 1, steps 9, 0xA and 0xB: the character backs away (step 9) or backs away and turns at its turn speed (0xA
   one way, 0xB the other), with the backing-away animation (0x2004, motion kind 2) at the character's own walking
   speed (walkScale). Char_StartWalkMotion is asked for way 1, backing away; on a slope behind it (a floor of kind 1)
   the slope's animation takes over (Char_StepWalkTrack).
   What the player sees: holding back, the character steps backwards, turning if left or right is held too.
   When it runs: once a frame while the character backs away.
   Pieces: 0 starts the walking animation, unless it already plays; 1 marks the start and runs straight on into 2, which
   moves the walk and its animation on. An animation change ordered from outside, or piece 0xFF, goes back to standing
   (step 0).
   Name: worked out from what it does (first given by a fan's label list: "states 09 0a 0b" are its three step
   numbers).
   How the games differ: File 1 also keeps animation 0x2009 when it already plays; File 2 sets the walking speed every
   frame.

   Games: Both games.
   Versions: Japanese. */
void actor_action_one_states_09_0a_0b(DrawObjFull *o) {
    f32 probe[3];
    u8 floorAhead;

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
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
        return;
    }
    switch (o->act[1]) {
    case 9:
    case 0xA:
    case 0xB:
        o->flags |= 0x100;
        break;
    }
    /* Turn by the step: 9 straight back, 0xA and 0xB opposite ways. */
    switch (o->act[1]) {
    case 9:
        break;
    case 0xA:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    case 0xB:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    }
    /* Look for a slope (floor kind 1); then pick the animation for backing away (way 1). */
    floorAhead = Char_IsFloorKind1Ahead(o, probe);
    Char_StartWalkMotion(o, 1);
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->motion) {
        case 0x2004:
            break;
        default:
            Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            break;
        }
        o->motionKind = 2;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 2;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        switch (o->act[1]) {
        case 9:
        case 0xA:
        case 0xB:
            Char_ClearStart(o);
        }
#ifdef VERSION_F2   /* File 2 only keeps motion 0x2004, and sets the speed every step (below) */
        if (floorAhead != 1) {
            if (o->motion != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
#else
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (floorAhead != 1) {
            if (o->motion != 0x2009 && o->motion != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        o->motionSpeed *= o->walkScale;
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
#endif
        /* fall through */
    case 2:
        /* Back away on, the animation at the walking speed. */
#ifdef VERSION_F2
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionSpeed *= o->walkScale;
#endif
        Char_StepWalkTrack(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    default:
    case 0xFF:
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
        break;
    }
}

/* Action 1, steps 0x33 and 0x5D (File 1's list of action 1's steps): the character lines up at a lift floor's spot,
   plays one animation and then waits on the lift floor in step 0x34 (char_step_lift_zones.c; File 2's step 0x34 is
   Player_LiftWait). Nothing can hit it and walls do not stop it. It walks to the spot with the door-spot helper
   (Char_StepToDoorSpot), which is where the "Door" in its name comes from.
   What the player sees: the character steps onto the lift and gets into place.
   When it runs: once a frame while the character is in one of these steps.
   Pieces (act[2]): 0 notes the spot and heading; step 0x33 goes on at once, step 0x5D first walks to the spot
   (Char_StepToDoorSpot), then goes on. 1 starts the animation: in step 0x33 animation 0x205B, while the character eases
   onto the spot and its heading over 10 frames (a third of a second at 30 a second); in step 0x5D it turns half round
   (0x8000; 0x10000 is a full turn) and plays animation 0x205C. 2 plays it to its end; 3 starts step 0x34.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: the case for step 0x64 is never reached: File 1's table puts Char_GoToDoorAndTurnAround at step 0x64.
   How the games differ: File 2's copy is Char_StepDoorAlignF2.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepDoorAlign(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        /* Step 0x33 starts the animation at once; step 0x5D walks to the spot first. */
        switch (o->act[1]) {
        case 0x33:
            o->act[2] = 1;
            break;
        default:
            Char_StepToDoorSpot(o, 0);
        }
        break;
    default:
        /* Walking to the spot: on arrival, piece 1. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* 0x33: animation 0x205B and the ease onto the spot (10 frames, a third of a second). 0x5D: half a turn and
           animation 0x205C. */
        switch (o->act[1]) {
        case 0x33:
            Char_StartMotion(o, 0x205B, 0.0f, 6.0f);
            *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
            *(s16 *)o->unkC4E = o->rot[1];
            v->alignFrames = gOptions.halfRate ? 0xA : 0x14;
            break;
        case 0x5D:
            o->rot[1] += -0x8000;
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            break;
        case 0x64:
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            o->rot[1] += -0x8000;
            break;
        }
        break;
    case 2:
        /* Play the animation to its end (0x33 eases onto the spot while it plays). */
        switch (o->act[1]) {
        case 0x33:
            if (v->alignFrames != 0) {
                frames = gOptions.halfRate ? 0xA : 0x14;
                n = frames;
                v->alignFrames--;
                interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - v->alignFrames, n);
                Angle_Ease(&o->rot[1], (s16 *)o->unkC4E, &o->moveHeading, n - v->alignFrames, n);
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0;
                o->rootMove[1] = 0;
                o->rootMove[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                    o->rot[1] = o->moveHeading;
                }
            }
            if (Actor_AdvanceMotionTracks(o, 1.0f)) {
                o->act[2]++; /* on to the next piece */
            }
            break;
        default:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
                o->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 3:
        /* Wait at the lift: step 0x34. */
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Action 2 (the weapon and item steps), steps 0xF and 0x10 (File 1's list of action 2's steps): the character plays
   one animation (named in a small table of animation numbers; motion kind 0x80) and goes back to standing. When
   something touches it while that plays, it plays animation 0x3089 instead and then stands.
   What the player sees: one weapon or item move (which one is not known yet), cut short by anything that bumps it.
   When it runs: once a frame while the character is in one of these steps.
   Pieces: 0 sets it up (two of the character's values set to 1, what they hold is not known yet; aim level) and
   runs straight on into 1,
   which starts the animation; 2 plays it (to its end: standing; touched: clears the touch, turns its contact flag 1 on
   and goes to 3); 3 starts animation 0x3089; 4 plays it, then standing. An animation change ordered from outside goes
   straight back to standing.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: the "touched" note is read by its name and cleared through its place in memory; written this way so it
   rebuilds the original exactly; the game plays the same.

   Games: File 1 only.
   Versions: Japanese. */
void Player_Action2Steps0FAnd10(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        FIELD(o, u8, 0xD32) = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
        }
        /* Something touched it: the other animation. */
        if (o->touched != 0) {
            (*(u8 *)((s32)o + 0x116)) = 0;
            o->contactFlags |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x3089, 0.0f, 10.0f); /* blended in over 10 animation frames */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
        }
        break;
    }
}

/* Clears every claim slot (a lock that lets one player at a time use something): nobody holds one (0xFF), no time left,
   no counts, and every byte of a fourth list (D_0048AE50, the claims' stamps by world_state.h) set to -1; then clears
   the script timers. The game calls it when a game starts (game_start.c). Each list cleared is 16 bytes long, enough
   for 16 claims of one byte each; world_state.h gives the time, stamp and count two bytes for each claim, so if that
   is right only claims 0 to 7 of those lists are cleared (not checked in the game).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's copy does not clear the script timers (player_32_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void initialize_claim_owner_arrays(void) {
    memset(gClaimHolders, 0xFF, sizeof(gClaimHolders));
    memset(gClaimTimes, 0, sizeof(gClaimTimes));
    memset(gClaimCounts, 0, sizeof(gClaimCounts));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
    ScriptTimers_Clear();
}

/* Clears the room script's four timers (gScriptTimers). Runs when a game starts, from initialize_claim_owner_arrays
   above. The player sees nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ScriptTimers_Clear(void) {
    memset(gScriptTimers, 0, sizeof(gScriptTimers));
}

/* Sorts n distances from nearest to farthest, and moves the character numbers in ids along with them. The nearness
   lists (nearness_lists.c) use it once a frame to order who is closest to whom.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids) {
    s32 i;
    s32 j;
    f32 t;
    u8 k;

    /* Each place in turn takes the nearest of those after it; the id moves with its distance. */
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (dist[i] > dist[j]) {
                t = dist[i];
                dist[i] = dist[j];
                dist[j] = t;
                k = ids[i];
                ids[i] = ids[j];
                ids[j] = k;
            }
        }
    }
}
