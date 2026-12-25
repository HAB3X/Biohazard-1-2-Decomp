/* BOTH GAMES | game > player > push and scripted > push_and_scripted.c */
/* Pushing heavy objects, working doors, a character's own special action and the checks that run beside them.

   Most functions here are steps of action 1 (the character's normal moving about; act[1] is the step) and run once a
   frame while the character is in that step. File 1's step table is D_006DED10 in game_extra_tables_f1.c; File 2's is
   jtbl_006DED10 in action_tables_f2.c (docs/VALUES.md lists all 226 steps of both games). Beside each step, File 1
   also runs a control check from D_006DDB30 in game_ptr_tables_f1.c (one per step): it may start a new action from
   what the player presses. The functions near the top are such checks, or checks of action 2 (using an item), whose
   step function Char_RunItemActionStep picks. Near the end are the eight characters' own special actions (action 2,
   steps 0x14 to 0x1B in File 1, one per character).

   Frames: the game runs at 60 frames a second; with gOptions.halfRate it runs at 30 and halves its frame counts.
   Angles: 0x10000 is a full turn (0x8000 half, 0x4000 a quarter).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "game.h"
#include "savedtarget.h"
#include "relation.h"
#include "room.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "caterpillar_init_f1.h"
#include "game_setup.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_rooms_objects_decls.h"
#include "movement_2_decls.h"
#include "player_push_and_scripted_f2_decls.h"
#include "game_effects_decls.h"
#include "game_player_decls.h"
#include "push_and_scripted_decls.h"
#include "enums/condition.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

/* Two status bits the release routines set: File 1 bits 29 and 17, which File 2 moved to bits 11 and 26. */
#define STATUS_BIT29 VER(0x20000000, 0x800)
#define STATUS_BIT17 VER(0x20000, 0x4000000)

/* The members of a routed actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xCE2, 0xCEA)];
    u8 unkCE2;
} RouteView;
s32 exit_phases_4_5_by_virus_gauge(DrawObjFull *o);
s32 step_held_release_to_five_or_action_2f(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Door_ReleaseForPlayer(DrawObjFull *o);
void Player_StartYawModelTask(DrawObjFull *o, u8 a, s32 b);
void Sound_StartFromBank(DrawObjFull *o, s32 id, s32 a);


/* Does nothing and answers 0 ("no new action"): File 1's control check for step 0xB0 of action 1
   (game_ptr_tables_f1.c).

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F7770(void) {
    return 0;
}

/* Does nothing and answers 0 ("no new action"): File 1's control check for step 0xB1 of action 1.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F7780(void) {
    return 0;
}

/* File 1's control check for step 0xB6 of action 1. In piece 3 it picks one of two outcomes at random, even odds: the
   character's critical-hit chance (critChance, a percentage) rises by 15 points, up to 100, and on-screen text 0x16
   shows; or the chance drops to 0 and text 0x17 shows.

   When the game runs it: once a frame while a character is in step 0xB6 (the step plays two animations,
   play_visual36_descriptors125_126).
   In: o, the character. Out: 1 when a zone or idle action started for a player instead (the step ends), else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 roll_gauge_boost_or_reset(DrawObjFull *o) {
    u8 boost;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 3:
        boost = !(random_number(1) & 1);
        if (boost) {
            o->critChance += 15.0f;
            if (o->critChance > 100.0f) {
                o->critChance = 100.0f;
            }
        } else {
            o->critChance = 0.0f;
        }
        if (boost) {
            TimedText_ShowMode2For60(0x16);
        } else {
            TimedText_ShowMode2For60(0x17);
        }
        break;
    }
    return 0;
}

/* File 1's control check for step 0xB7 of action 1: for a player, tries a zone action or the push start
   (Char_CheckZonesAndIdle). Answers 1 when one started.
   Name: worked out from what it does (the address keeps the five copies apart).

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F7CA0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0x60 of action 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F7CE0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0xB8 of action 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F7D20(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Does nothing and answers 0 ("no new action"): File 1's control check for step 0x61 of action 1.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F7D60(void) {
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* The control check for step 0x11 of action 1 (hold_visual1e_secondary_descriptor's step), in both games' check
   tables. It lets the player leave the held pose.

   What the player sees: the character holds a pose; easing off the stick ends the hold, and pressing any direction
   afterwards walks them off at once.
   When the game runs it: once a frame while a character is in step 0x11.
   In: o, the character. Out: 1 when it started action 1 again or a zone action started, else 0.
   Pieces (act[2]):
     2  holding: control 0x80 (not named yet), or the stick's up/down reading (ly) above -0x40, moves on to piece 3
     3  closing: once the second animation passes frame 10 (unk204), the step ends (piece 0xFF)
     4  any direction (forward, back, left, right) starts normal moving about at once
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 route_actor_by_stick(DrawObjFull *o) {
    RouteView *v = (RouteView *)o;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if ((o->ctrl.cur & 0x80) || o->ctrl.ly > -0x40) {
            o->act[2] = 3;
        }
        break;
    case 3:
        if (!(*(f32 *)&o->unk204[0] < 10.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 4:
        if (o->ctrl.cur & 0xF) {
            v->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0x3C of action 1.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F7E80(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Kevin's own special action (action 2, step 0x14): its control check only tries a zone action or the push start for a
   player (Char_CheckZonesAndIdle). Char_RunItemActionStep runs it. Answers 1 when one started.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F7EC0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Mark's own special action (action 2, step 0x15): the control check that lets the player turn while Mark holds it.

   What the player sees: while the player keeps the run and aim controls held, left and right turn Mark on the spot,
   0x16C a frame (about 2 degrees; twice that at 30 frames a second); letting go of either ends the hold.
   When the game runs it: once a frame in that step (Char_RunItemActionStep), in pieces 0xA and 0xB.
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 steer_actor_yaw(DrawObjFull *o) {
    s16 step = 0x16C;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 0xA:
    case 0xB:
        step *= (gOptions.halfRate != 0 ? 2 : 1);
        if (o->ctrl.cur & 8) {
            o->rot[1] -= step;
        }
        if (o->ctrl.cur & 4) {
            o->rot[1] += step;
        }
        if (!(o->ctrl.cur & CTRL_RUN) || !(o->ctrl.cur & CTRL_AIM_ANY)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Jim's own special action (action 2, step 0x16 in File 1): the control check that ends it.

   What the player sees: Jim keeps it up while the run control is held; it ends when the player lets go or when his
   virus gauge reaches his limit (gVirusMax). While he is under the limit, in piece 5 he walks off as soon as the
   animation allows it (motionPassed bits 0x80 and 0x40).
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when it started action 1 again or a zone action started, else 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 exit_phases_4_5_by_virus_gauge(DrawObjFull *o) {
    u8 f;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if ((u32)o->virus >= gVirusMax[o->character]) {
            o->act[2] = 0xFF;
        } else if (!(o->ctrl.cur & CTRL_RUN)) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        if ((u32)o->virus < gVirusMax[o->character]) {
            f = o->motionPassed;
            if ((f & 0x80) && (f & 0x40)) {
                o->motionPassed = f | 0x20;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_RunAction(o);
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* George's own special action (action 2, step 0x17): the control check that ends it when the player lets go of the run
   or aim control. In piece 2 it moves on to the closing piece 5 and tells the other players' machines; in piece 3 it
   starts step 0xF of action 2.
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 step_held_release_to_five_or_action_2f(DrawObjFull *o) {
    u32 f;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[2] = 5;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & CTRL_RUN) || !(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
    return 0;
}

/* David's own special action (action 2, step 0x18): its control check only tries a zone action or the push start.
   Answers 1 when one started.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F81F0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Alyssa's own special action (action 2, step 0x19): its control check only tries a zone action or the push start.
   Answers 1 when one started.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F8230(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Yoko's own special action (action 2, step 0x1A in File 1): the control check that ends it. In piece 4, letting go of
   the run control ends the step (piece 0xFF).
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: a one-case switch for the original's branch
   over the return).

   Games: Both games.
   Versions: Japanese. */
s32 end_step_four_when_input_bit_10_clear(DrawObjFull *o) {
    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (!(o->ctrl.cur & CTRL_RUN)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Cindy's own special action (action 2, step 0x1B): its control check only tries a zone action or the push start.
   Answers 1 when one started.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 check_player_zones_and_idle_005F82E0(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Step 0x6B of action 1: the character walks to a door's spot and works the door, then holds the next pose (step
   0x70).

   What the player sees: the character steps up to the door and works it; the door swings with the animation (its model
   turns, Player_StartYawModelTask) at the frame the door type's row of D_006E78F4 gives.
   When the game runs it: once a frame while the character is in step 0x6B (both games' step tables).
   In: o, the character; standPos and standHeading, the door's spot. Out: nothing.
   Pieces (act[2]): 0 start the walk to the spot (runs on into the default piece); default: walk until there, then 1; 1
   start the animation D_006DC110 (blended from 10 frames back after motions 0x201B and 0x201C, else over 2 frames); 2
   swing the door at its frame; when the animation ends, step 0x70.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: the two blend values come from a two-label
   switch; the original tests 0x201C, then 0x201B, and shares the -10.0 call).

   How the games differ: File 2 also tells the other players' machines when an outside change of animation cuts the
   step short.

   Games: Both games.
   Versions: Japanese. */
void align_actor_then_play_descriptor2d3(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
#ifdef VERSION_F2
        Char_SendUpdate(o, 1);   /* File 2 also sends its new state */
#endif
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1); /* the first step towards the spot */
        /* runs on into the default case */
    default:
        if (Char_StepToDoorSpot(o, 1)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC110);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 2.0f, D_006DC110);
            break;
        }
        break;
    case 2:
        if (Motion_PassesFrame(o, 0, D_006E78F4[o->doorAction][(u8)o->motionGroup],
                1.0f)) {
            Player_StartYawModelTask(o, o->doorModel, 1); /* the door's model swings with the character */
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[0] = 1;
            o->act[1] = 0x70;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            o->standPos[0] = o->pos[0];
            o->standPos[2] = o->pos[2];
            o->standHeading = o->rot[1];
        }
        break;
    }
}

/* Step 0x6C of action 1 (File 1): the character works a door with the item in hand hidden, then turns half round and
   goes on to step 0x6D.

   What the player sees: the item in the hand disappears, the character plays the animation D_006DC118 with the door
   moving along (door model task 4), then faces back the way it came.
   When the game runs it: once a frame while the character is in step 0x6C.
   In: o, the character. Out: nothing. Our own player also notes event 0x10 in the play log.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_resource_flagged_descriptor2d5(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= 0x20000000;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        ItemSlot_SetModelShown(o->handItem, 0); /* hide the item in hand */
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            Log_EventRecordWithValues(0x10, 0, 0); /* note event 0x10 in the play log */
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC118);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Player_StartYawModelTask(o, o->doorModel, 4); /* the door's model swings with the character */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[0] = 1;
            o->act[1] = 0x6D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            o->rot[1] += -0x8000; /* turn half round */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC138);
        }
        break;
    }
}

/* Step 0x6E of action 1: the character shows the item in hand again, plays the door's closing animation, turns half
   round and stands.

   What the player sees: the animation D_006DC120 with the door moving along (door model task 5), then the turn
   (animation D_006DC140), then the character stands.
   When the game runs it: once a frame while the character is in step 0x6E (both games).
   In: o, the character. Out: nothing.
   Pieces (act[2]): 0 start (runs on into 1); 1 the door animation; 2 play it out; 3 the half turn; 4 play it out; 0xFF
   tell the door job it is done (kind 3, step 7), let our player's direction go, and stand.
   Name: worked out from what it does.

   How the games differ: File 2 sets other status bits (STATUS_BIT29, STATUS_BIT17) and also clears our player's kept
   stick angle at the end.

   Games: Both games.
   Versions: Japanese. */
void play_resource_release_descriptors2d7_26e(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= STATUS_BIT29;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->status |= STATUS_BIT17;
        ItemSlot_SetModelShown(o->handItem, 1); /* show the item in hand again */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC120);
        Player_StartYawModelTask(o, o->doorModel, 5); /* the door's model swings with the character */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC140);
        o->rot[1] += -0x8000; /* turn half round */
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        VER(Job_SendKind3ToStep7, Job_SendOwnKind3ToStep7)(o);
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            o->keepDirection = 0; /* let go of the direction kept since the camera cut */
#ifdef VERSION_F2
            o->cutStick = 0;   /* File 2 also forgets the stick angle */
#endif
        }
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

/* Step 0x70 of action 1: the character stands at the door's spot, facing the door's way, and holds the pose D_006DC130
   until something else changes its animation.
   When the game runs it: once a frame while the character is in step 0x70 (after step 0x6B).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also tells the other players' machines when an outside change of animation cuts the
   step short.

   Games: Both games.
   Versions: Japanese. */
void snap_saved_target_and_loop_descriptor2d4(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
#ifdef VERSION_F2
        Char_SendUpdate(o, 1);   /* File 2 also sends its new state */
#endif
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->pos[0] = o->standPos[0];
        o->pos[2] = o->standPos[2];
        o->rot[1] = o->standHeading;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC130);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xE0 of action 1: the character waits half a second (30 frames at 60 a second), shows the item in hand again,
   plays the animation D_006DC148 and stands.

   What the player sees: a short pause, then the closing animation; sound 0x7A plays at frame 16 of it.
   When the game runs it: once a frame while the character is in step 0xE0 (both games).
   In: o, the character. Out: nothing. Our own player notes event 0x11 in the play log.
   Name: worked out from what it does.

   How the games differ: File 2 sets other status bits and also clears our player's kept stick angle at the end.

   Games: Both games.
   Versions: Japanese. */
void delay_resource_release(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= STATUS_BIT29;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->status |= STATUS_BIT17;
        o->timer0 = gOptions.halfRate ? 0xFU : 0x1EU; /* half a second: 30 frames (15 at 30 a second) */
        ItemSlot_SetModelShown(o->handItem, 1); /* show the item in hand again */
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            Log_EventRecordWithValues(0x11, 0, 0); /* note event 0x11 in the play log */
        }
        /* runs on into piece 1 */
    case 1:
        if (o->timer0 != 0) { /* still waiting */
            o->timer0--; /* one frame less to wait */
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        } else {
            o->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC148);
            request_class0_actor_sound(o, 1);
        }
        break;
    case 2:
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->moveFlags &= ~1; /* walls stop it again */
        }
        if (Motion_PassesFrame(o, 1, 16.0f, o->motionSpeed)) {
            o->contactFlags &= ~1;
            Sound_StartFromBank(o, 0x7A, 0);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->moveFlags &= ~1; /* walls stop it again */
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            o->keepDirection = 0; /* let go of the direction kept since the camera cut */
#ifdef VERSION_F2
            o->cutStick = 0;   /* File 2 also forgets the stick angle */
#endif
        }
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

/* Steps 0x71 to 0x73 of action 1 (File 1): the character walks to a door's spot, starts the door moving and plays the
   step's animation, then stands.

   What the player sees: the character steps up to the door and works it; in step 0x71 the door slides (its model moves
   along its own z line, Player_StartZModelTask), in step 0x72 it swings (Player_StartYawModelTask).
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: k is left unset for the other values of
   act[1]; the original reads an unset register there too, so step 0x73 starts no door).

   Games: File 1 only.
   Versions: Japanese. */
void align_states71_72(DrawObjFull *o) {
    u16 k;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x2C; /* what others see it doing: number 0x2C (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x71:
            k = 0;
            Player_StartZModelTask(o, o->doorModel, 0); /* the door's model slides with the character */
            break;
        case 0x72:
            k = 1;
            Player_StartYawModelTask(o, o->doorModel, 0); /* the door's model swings with the character */
            break;
        }
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC150 + k * 8);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC150 + k * 8);
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Steps 0x77 to 0x79 of action 1 (File 1): the character holds the moving animation D_006DC188, going straight on
   (0x77) or turning one way (0x78) or the other (0x79) at its turn speed.
   When the game runs it: once a frame while the character is in one of these steps; an outside change of animation
   sends it to step 0x74.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void steer_states77_78_79(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x77:
        break;
    case 0x78:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x79:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x2E; /* what others see it doing: number 0x2E (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        if (o->motion != 0x2DE) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* As steer_states77_78_79, for steps 0x7A to 0x7C of action 1 and the animation D_006DC190 (the turns go the other way
   round: 0x7B adds, 0x7C takes away).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void steer_states7a_7b_7c(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    switch (o->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    case 0x7C:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x2F; /* what others see it doing: number 0x2F (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        if (o->motion != 0x2DF) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC190);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0x7F of action 1 (File 1): the character walks to a spot, plays the animation D_006DC1D0 with no shadow and
   goes on to step 0x81, which holds the pose.
   When the game runs it: once a frame while the character is in step 0x7F.
   In: o, the character. Out: nothing. Status bit 0x800000 stays set while it runs.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void align_then_play_descriptor399(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -10.0f, D_006DC1D0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Step 0x80 of action 1: the character plays two animations, D_006DC1F0 then D_006DC200, with no shadow, then stands.
   It is how the pose of steps 0x7F to 0x83 ends.
   When the game runs it: once a frame while the character is in step 0x80 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: the status bit it sets is 0x800000 in File 1 and 0x2000 in File 2.

   Games: Both games.
   Versions: Japanese. */
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->noHitTimer = 0xFF;
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1F0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 5;
        }
        break;
    case 5:
        o->moveFlags &= ~2; /* it no longer keeps its floor */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC200);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 6:
        o->moveFlags &= ~2; /* it no longer keeps its floor */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->moveFlags &= ~2; /* it no longer keeps its floor */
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

/* Steps 0x82 and 0x83 of action 1 (File 1): the character edges sideways, with no shadow, until something stops it.

   What the player sees: the character shuffles to one side (step 0x82 tests three quarters of a turn round from its
   heading, step 0x83 a quarter turn).
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing. Each frame it tests what lies to that side: answer 0 lets it move; 1 or 3 holds
   it still; 2 holds it still when its animation set has entry 0x304, otherwise it goes on to step 0x80 (and tells the
   other players' machines).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_side_motion_and_classify_collision(DrawObjFull *o) {
    s32 angle;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1D0 + (o->act[1] == 0x82 ? 2 : 3) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        angle = o->act[1] == 0x82 ? 0xC000 : 0x4000;
        switch (classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, angle)) {
        case 0:
            break;
        case 1:
        case 3:
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            break;
        case 2:
            if (Char_LookUpMotionVariantEntry(o, 0x304)) {
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0;
                o->rootMove[1] = 0;
                o->rootMove[2] = 0;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x80;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
            break;
        }
        break;
    }
}

/* Step 0x89 of action 1 (File 1): the character finishes its work at a door and holds a waiting pose.

   The waiting animations come in two sets of five in D_006DC220: set 0 for door type 0x18, set 5 for the other types;
   this step holds the set's animation 1, and steps 0x8A to 0x8C use animations 2 to 4.
   When the game runs it: once a frame while the character is in step 0x89.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void finish_interaction_then_loop_ab9_pair(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
    Door_EndInteractionAdapter(o); /* end its work at the door */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 1) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0x8A of action 1: the character lets go of the door it used (Door_ReleaseForPlayer), plays animation 2 of its
   waiting set (finish_interaction_then_loop_ab9_pair) and stands.
   When the game runs it: once a frame while the character is in step 0x8A (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void clear_interaction_flags_play_ab9_pair(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Door_ReleaseForPlayer(o); /* let go of the door */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 2) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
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

/* Step 0x8B of action 1: the character holds animation 3 of its waiting set (finish_interaction_then_loop_ab9_pair)
   until something else changes its animation.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void loop_ab9_pair_descriptor_plus_three(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 3) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0x8C of action 1: the character plays animation 4 of its waiting set (finish_interaction_then_loop_ab9_pair)
   once, then stands.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: nothing can hit it, it moves as far as its animation does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1C;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 4) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

/* Step 0x8D of action 1: the character plays the animation D_0023AC48 once, then stands. Others see motion kind 0x1D.

   Games: Both games.
   Versions: Japanese. */
void func_005FABC0(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1D; /* what others see it doing: number 0x1D (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_0023AC48);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

/* Steps 0x90 and 0x91 of action 1 (File 1): the character finishes its work at a door and holds a pose for a minute
   (3600 frames at 60 a second), then goes on: step 0x90 to 0x94, step 0x91 to 0x95 (play_visual33_exit_descriptors).
   When the game runs it: once a frame while the character is in one of these steps; each frame it also queues the
   door's reaction (Actor_QueueDoorReaction).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: Char_StartMotionRef is declared with the
   animation last, so the number arguments are worked out before the table index).

   Games: File 1 only.
   Versions: Japanese. */
void complete_interaction_and_wait_timed(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
    Actor_QueueDoorReaction(o); /* queue the door's reaction */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->timer0 = gOptions.halfRate ? 0x708U : 0xE10U; /* a minute: 3600 frames (1800 at 30 a second) */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (o->timer0 != 0) { /* still waiting */
            o->timer0--; /* one frame less to wait */
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            if (o->timer0 == 0) {
                o->act[0] = 1;
                o->act[1] = o->act[1] == 0x90 ? 0x94 : 0x95;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            }
        }
        break;
    }
}

/* Steps 0xA2, 0xB5 and 0xDD of action 1: the character plays the animation D_006DC2D8 once and stands. Others see
   motion kind 0x16, the kind Char_ShoulderPartner uses.

   While it plays, the character keeps a status bit set (0x80000 in File 1, 0x8000000 in File 2); a computer partner
   linked to it (Char_GetLinked) has the same bit cleared. In step 0xDD, at a door of type 0x1A, 0x1F, 0x20, 0x29, 0x2F
   or 0x30, it also sets up the room switch of that door's zone (Switch_SetUpFromZone). Pieces 0x46 and 0xFF play the
   same animation as a way out and clear the bit at once.
   When the game runs it: once a frame in one of these steps; Char_CheckZonesAndIdle starts step 0xDD for a pending
   door.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepReleasePair(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    /* for this frame: nothing can hit it, it moves as far as its animation does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
    o->moveFlags |= 0x4000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        o->status |= VER(0x80000, 0x8000000);
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        if (link != NULL && link->type == ACTOR_TYPE_NPC) {
            link->status &= ~VER(0x80000, 0x8000000);
        }
        if (o->act[1] == 0xDD) {
            switch (o->doorAction) {
            case 0x1A:
            case 0x1F:
            case 0x20:
            case 0x29:
            case 0x2F:
            case 0x30:
                Switch_SetUpFromZone((s32)o, o->doorId);
                break;
            }
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->status |= VER(0x80000, 0x8000000);
        break;
    case 2:
        o->status |= VER(0x80000, 0x8000000);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
            o->status &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 3:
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
    case 0xFF:
    case 0x46:
        o->act[2] = 0x47;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D8);
        o->status &= ~VER(0x80000, 0x8000000);
        if (link != NULL && link->type == ACTOR_TYPE_NPC) {
            link->status &= ~VER(0x80000, 0x8000000);
        }
        break;
    case 0x47:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 0x48:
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

/* Step 0xAE of action 1: the character leans against a heavy object it can push (a room grid object in gRoomObjects,
   slot unkCB0), squared to the room's four main directions, and holds the leaning pose D_006DC360.

   What the player sees: the character braces against the object, ready to push.
   When the game runs it: once a frame in step 0xAE. Char_CheckZonesAndIdle starts the step (and sends message 3 about
   the object) once unkBBD reaches 40 (20 at 30 frames a second) while the character walks or runs; what unkBBD counts
   is not proven yet (frames spent against the object, as a guess).
   In: o, the character. Out: nothing. When the object is gone or no longer pushable, the character stands at once.
   Others see motion kind 8 (pushing).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_HoldAtGrid(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->rot[1] = (o->rot[1] + 0x2000) & 0xC000; /* square it to the nearest of the room's four main directions */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC360);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xAF of action 1 (File 1): at the object it pushes, the character plays the animation D_006DC368 and then keeps
   it playing.
   When the game runs it: once a frame in step 0xAF.
   In: o, the character (unkCB0, the object's slot). Out: nothing. When the object is gone, the character stops leading
   the push (PUSH_LEADER, status bit 0x4000000) and stands at once.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotionAtGrid(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC368);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xB0 of action 1 (File 1): the character shoves the object it pushes.

   What the player sees: the object's own push sound plays at the object (bank 2 sound 0x1C, its parameter from
   Grid_GetParameter5), the character plays the shove D_006DC370, then stands.
   When the game runs it: once a frame in step 0xB0.
   In: o, the character (unkCB0, the object's slot). Out: nothing. It sends message 4 about the object (the push
   itself). When the object is gone, the character stops leading the push and stands at once.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PushGridWithSound(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        param = Grid_GetParameter5(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        clear_answer_and_send_item_message(o, 4, o->unkCB0); /* message 4 about the object: the push */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC370);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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

/* Step 0xB1 of action 1 (File 1): as Char_PushGridWithSound with no sound and the animation D_006DC378: it sends
   message 4 about the object, plays the animation and stands.
   When the game runs it: once a frame in step 0xB1.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_SendGridRequest4AndPlay(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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
        o->motionKind = 8; /* what others see it doing: 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        clear_answer_and_send_item_message(o, 4, o->unkCB0); /* message 4 about the object: the push */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC378);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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

/* Step 0xB4 of action 1 (File 1): the character ends its push of a heavy object. Squared to the room's four main
   directions, it holds the pose D_006DC388 until something else changes its animation.
   When the game runs it: once a frame in step 0xB4.
   In: o, the character (unkCB0, the object's slot). Out: nothing. When it led the push (status bit 0x4000000), it
   first settles the object on the room's grid (Grid_DecayPush, Grid_UpdatePositionRecord) and tells the other players'
   machines (update kind 9). When the object is gone, it stands at once.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_EndGridPush(DrawObjFull *o) {
    u8 slot;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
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
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~0x4000000; /* it no longer leads the push (PUSH_LEADER) */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->status & 0x4000000) {
            Grid_DecayPush(o->unkCB0);
            Grid_UpdatePositionRecord(o->unkCB0);
            Char_SendUpdate(o, 9); /* (online) tell the other players' machines (update kind 9) */
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->rot[1] = (o->rot[1] + 0x2000) & 0xC000; /* square it to the nearest of the room's four main directions */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC388);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Step 0x64 of action 1: the character walks to a door's spot, plays the animation D_006DC390, turns half round with
   the animation D_006DC3A0 and goes on to step 0x34.
   When the game runs it: once a frame in step 0x64 (both games). Others see motion kind 0x1A, going through a door.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: the half turn is `+= -0x8000`; the plain `-=
   0x8000` splits into two adds).

   Games: Both games.
   Versions: Japanese. */
void Char_GoToDoorAndTurnAround(DrawObjFull *o) {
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
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 2); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 2)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC390);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        o->rot[1] += -0x8000; /* turn half round */
        /* runs on into piece 4 */
    case 4:
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC3A0);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Step 0xB6 of action 1: the character plays two animations one after the other (D_006DC3B0, then D_006DC3B8) and
   stands. Others see motion kind 0x36. In File 1 its control check is roll_gauge_boost_or_reset.
   When the game runs it: once a frame in step 0xB6 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void play_visual36_descriptors125_126(DrawObjFull *o) {
    o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x36; /* what others see it doing: number 0x36 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B8);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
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

/* Step 0x11 of action 1: the character holds the pose D_006DC410 layered over the standing animation, until its
   control check (route_actor_by_stick) ends the hold; then it plays D_006DC418 and stands.

   The standing animation underneath is always the unhurt one (condition set to fine for the call, then put back).
   When the game runs it: once a frame in step 0x11 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void hold_visual1e_secondary_descriptor(DrawObjFull *o) {
    u8 saved = o->condition;

    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x1E; /* what others see it doing: number 0x1E (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->condition = CONDITION_FINE;
        Char_StartMotion(o, 0x2051, 0.0f, -12.0f);
        o->condition = saved;
        Char_StartMotionRef(o, 0.0f, -12.0f, D_006DC410);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
    case 3:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 0xFF:
        o->act[2] = 4;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->condition = CONDITION_FINE;
        Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
        o->condition = saved;
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC418);
        break;
    case 4:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x2051, 0.0f, -18.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Kevin's own special action (action 2, step 0x14 in File 1): a blow, with a second move when it hits.

   What the player sees: Kevin strikes (animation D_006DC428); when the blow touched something, the follow-up
   D_006DC430 plays; then he stands.
   When the game runs it: once a frame in that step. File 2's table f2_D_00720000 lists it twice (entries 0x0A and
   0x14).
   In: o, the character. Out: nothing. Our own player's blows are counted in D_00389660[0].
   Name: worked out from what it does.

   How the games differ: File 2 also sets the animation layers' restart marks again when the follow-up ends.

   Games: Both games.
   Versions: Japanese. */
void Char_PlayBlowAndFollowUp(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            D_00389660[0]++;
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC428);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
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
        if (o->touched != 0) { /* the blow touched something */
            o->touched = 0;
            o->contactFlags |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC430);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
#ifdef VERSION_F2
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
#endif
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

/* Mark's own special action (action 2, step 0x15 in File 1): Mark takes up a pose and holds it.

   What the player sees: the animation D_006DC440, then Mark holds D_006DC448 with his aim level; when the control
   check (steer_actor_yaw) ends the hold, the closing animation D_006DC450 plays and he stands.
   When the game runs it: once a frame in that step. File 2's table lists it at entries 0x0B and 0x15.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_PlayMotionAndHoldGunLevel(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC440);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xA;
        }
        break;
    case 0xA:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC448);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0xB:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 0xFF:
        o->act[2] = 5;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC450);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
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

/* David's own special action (action 2, step 0x18 in File 1): David plays the animation D_006DC4B0 and stands. At its
   frame 16 he uses up something he carries (consume_actor_content_one_nine_eight_..., not in C yet; its old name
   guesses item 0x198, ITEM_WRENCH).
   When the game runs it: once a frame in that step. File 2's table lists it at entries 0x0E and 0x18.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_PlayMotionAndUseUpItem(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B0);
        break;
    case 2:
        if (Motion_PassesFrame(o, 0, 16.0f, 1.0f)) {
            consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(o, 0);
            o->act[2] = 0xA;
        }
        /* runs on into piece 0xA */
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 0xB:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Alyssa's own special action (action 2, step 0x19 in File 1): with her aim level she plays the animation D_006DC4D0
   and stands. Nothing can hit her for its first moment: 10 frames in File 1, 24 in File 2 (at 60 a second; half at
   30).
   When the game runs it: once a frame in that step. File 2's table lists it at entries 0x0F and 0x19.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: the time she cannot be hit (10 frames in File 1, 24 in File 2).

   Games: Both games.
   Versions: Japanese. */
void Char_LevelGunAndPlayShort(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        o->noHitTimer = gOptions.halfRate ? VER(5U, 12U) : VER(0xAU, 24U);
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4D0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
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

/* Cindy's own special action (action 2, step 0x1B in File 1): with her aim level she plays the animation D_0023AC50
   and stands. Nothing can hit her for one second (60 frames at 60 a second).
   When the game runs it: once a frame in that step. File 2's table lists it at entries 0x11 and 0x1B.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_LevelGunAndPlay(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0; /* aim level */
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30U : 60U;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC50);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Step 0x3C of action 1 (File 1): the character plays the animation D_0023AC58 once at normal speed, then stands.
   Others see motion kind 0x42.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_visual_42_then_return(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x42; /* what others see it doing: number 0x42 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

/* Counts the other players who push the same heavy object as this character (motion kind 8, pushing, with the same
   object slot unkCB0). route_grid_slot_request_by_answer uses it.
   In: o, the character. Out: how many others push it too.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u8 count_other_actors_in_motion_8(DrawObjFull *o) {
    u8 n = 0;
    u8 i;
    DrawObjFull *p;

    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            p = &gPlayers[i];
            if (p->motionKind == 8 && o->unkCB0 == p->unkCB0) {
                n++;
            }
        }
    }
    return n;
}

/* Steps 0x92 to 0x95 of action 1: the animation that ends a character's work at a door, then it stands.

   The animation comes from D_006DC270: entry 2 for steps 0x92 and 0x94, entry 7 for 0x93 and 0x95, and two further on
   when the character's condition is danger. Steps 0x92 and 0x93 also play the door's sound and, for our own player at
   a door of any type but 0x2C, note event 0x12 in the play log; steps 0x94 and 0x95 follow the minute's wait of
   complete_interaction_and_wait_timed, with no sound.
   When the game runs it: once a frame in one of these steps (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   How the games differ: the door sound is kind 0 in File 1 and kind 3 in File 2.

   Games: Both games.
   Versions: Japanese. */
void play_visual33_exit_descriptors(DrawObjFull *o) {
    u16 v;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        o->motionKind = 0x33; /* what others see it doing: number 0x33 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        switch (o->act[1]) {
        case 0x92:
            v = 2;
            Door_PlayDoorSound(o, VER(0, 3)); /* the door's sound */
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) { /* only for our own player */
                Log_EventRecordWithValues(0x12, 0, 0); /* note event 0x12 in the play log */
            }
            break;
        case 0x93:
            v = 7;
            Door_PlayDoorSound(o, VER(0, 3)); /* the door's sound */
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) { /* only for our own player */
                Log_EventRecordWithValues(0x12, 0, 0); /* note event 0x12 in the play log */
            }
            break;
        case 0x94:
            v = 2;
            break;
        case 0x95:
            v = 7;
            break;
        }
        v += o->condition == CONDITION_DANGER ? 2 : 0;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + v * 8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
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
