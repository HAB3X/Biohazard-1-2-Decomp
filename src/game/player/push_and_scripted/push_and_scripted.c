/* BOTH GAMES | game > player > push and scripted > push_and_scripted.c */
/* Pushing heavy objects, working doors, a character's own special action and the checks that run beside them.

   Most functions here are steps of action 1 (the character's normal moving about; act[1] is the step) and run once a
   frame while the character is in that step. File 1's step table is D_006DED10 in game_extra_tables_f1.c; File 2's is
   jtbl_006DED10 in action_tables_f2.c (docs/VALUES.md lists all 226 steps of both games). Beside each step, File 1
   also runs a control check from D_006DDB30 in game_ptr_tables_f1.c (one per step): a small test, run each frame
   before the step, that may start a new action from what the player presses. The functions near the top are such
   checks, or checks of action 2 (using an item), whose step function Char_RunItemActionStep picks. Near the end are
   the eight characters' own special actions (action 2, steps 0x14 to 0x1B in File 1, one per character).
   A zone action is going through a door or using another marked place the character has asked for
   (Char_DoZoneAction); Char_CheckZonesAndIdle tries that, and the lean against a pushable object, for a player.
   Step numbers are written in hex (base 16) as in the step tables: 0xB0 is step 176.
   Animation lists: each D_006DC... table here is a short list of 8-byte animation entries (a mark and an animation
   number) that one step plays; each function says which animations its list holds.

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
#ifdef VERSION_F2
#include "push_and_scripted_f2_names.h"
#endif

/* Two status bits the release routines set: File 1 bits 29 and 17, which File 2 moved to bits 11 and 26. */
#define STATUS_BIT29 VER(0x20000000, 0x800)
#define STATUS_BIT17 VER(0x20000, 0x4000000)

/* The members of a routed actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xCE2, 0xCEA)];
    u8 unkCE2;
} RouteView;
s32 Jim_CheckSpecialAction(DrawObjFull *o);
s32 step_held_release_to_five_or_action_2f(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Door_ReleaseForPlayer(DrawObjFull *o);
void Player_StartYawModelTask(DrawObjFull *o, u8 a, s32 b);
void Sound_StartFromBank(DrawObjFull *o, s32 id, s32 a);


/* File 1's control check (the test run each frame beside a step) for step 0xB0 of action 1, the shove of a heavy
   object (Char_PushBoxWithSound). It does nothing and answers 0 ("no new action"): the player cannot break off a shove.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F7770(void) {
    return 0;
}

/* File 1's control check (the test run each frame beside a step) for step 0xB1 of action 1, the last shove of a heavy
   object (Char_SendPushRequestAndStand). It does nothing and answers 0 ("no new action"): the player cannot break it
   off.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F7780(void) {
    return 0;
}

/* File 1's control check (the test run each frame beside a step) for step 182 (0xB6) of action 1. In piece 3 it picks
   one of two outcomes at random, even odds: the character's critical-hit chance (critChance, a percentage) rises by
   15 points, up to 100, and on-screen message 0x16 shows for 60 frames; or the chance drops to 0 and message 0x17
   shows. (The words of the two messages are in the game's message list, not read yet.)

   What the player sees: the coin toss: a short message after the step's two animations, and the next hits are more
   likely to be critical, or no longer.
   When the game runs it: once a frame while a character is in step 0xB6, the coin toss (the step plays two animations,
   play_visual36_descriptors125_126; Actor_EnterStepB6 starts it in File 2 when the character takes the coin, item
   0x193).
   In: o, the character. Out: 1 when a zone action (a door or marked place it asked for) or a lean against a pushable
   object started for a player instead (the step ends), else 0.
   Name: worked out from what it does (the "gauge" in it is the critical-hit chance).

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

/* File 1's control check (the test run each frame beside a step) for step 0xB7 of action 1, an animation the
   character plays (play_visual37_descriptorf6). For a player it tries a zone action (a door or marked place it asked
   for) or a lean against a pushable object (Char_CheckZonesAndIdle); either one breaks off the animation. Answers 1
   when one started. Runs each frame of that step.
   Name: worked out from what it does (first given by a fan's label list; the address keeps the five copies apart).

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

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0x60 of action 1 (falling down, lying and
   getting up): runs each frame of that step, and a player's zone action or lean against a pushable object breaks it
   off. Answers 1 when one started.
   Name: worked out from what it does (first given by a fan's label list).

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

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0xB8 of action 1 (an animation with a
   sound, play_visual3f_motion2034_and_emit_sound): runs each frame of that step, and a player's zone action or lean
   against a pushable object breaks it off. Answers 1 when one started.
   Name: worked out from what it does (first given by a fan's label list).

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

/* File 1's control check (the test run each frame beside a step) for step 0x61 of action 1, the walk to a spot, wait
   and walk on (align_scripted_target_wait_then_move). It does nothing and answers 0 ("no new action"): a scripted walk
   cannot be broken off.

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
     2  holding: button 0x80 of the controls (which button is not named yet), or the stick pushed less than a quarter
        of the way down (its up/down reading ly above -0x40, out of -0x80 at full), moves on to piece 3
     3  closing: once the closing animation passes its frame 10 (unk204, the animation's frame), the step ends (piece
        0xFF)
     4  any direction (forward, back, left, right) ends the held pose and starts normal moving about at once
   Name: worked out from what it does (it routes the character by the stick; ending the held pose is what it does).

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
        if ((o->ctrl.cur & 0x80) || o->ctrl.ly > -0x40) { /* button 0x80, or the stick eased off */
            o->act[2] = 3;
        }
        break;
    case 3:
        if (!(*(f32 *)&o->unk204[0] < 10.0f)) { /* unk204: the closing animation's frame; past frame 10, done */
            o->act[2] = 0xFF;
        }
        break;
    case 4:
        if (o->ctrl.cur & 0xF) { /* any direction pressed */
            v->unkCE2 |= 0x20; /* motionPassed (byte 0xCE2): mark 0x20, the animation was cut short */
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

/* As check_player_zones_and_idle_005F7CA0, as the control check for step 0x3C of action 1 (an animation, then
   standing: play_visual_42_then_return): runs each frame of that step, and a player's zone action or lean against a
   pushable object breaks it off. Answers 1 when one started.
   Name: worked out from what it does (first given by a fan's label list).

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

/* The control check of Kevin's own special action (action 2, step 0x14), run each frame of it by
   Char_RunItemActionStep. For a player it only tries a zone action (a door or marked place he asked for) or a lean
   against a pushable object (Char_CheckZonesAndIdle); either breaks off the special action. Answers 1 when one
   started.
   What the player sees: Kevin's special move stops when the player goes through a door, uses a marked place or leans on
   a box.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Kevin_CheckSpecialAction(DrawObjFull *o) {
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
   364 (0x16C) of the 65536 steps of a full turn each 60th of a second (about 2 degrees; twice that each frame at 30
   frames a second); letting go of either ends the hold.
   When the game runs it: once a frame in that step (Char_RunItemActionStep), in pieces 0xA and 0xB.
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Mark_CheckSpecialAction(DrawObjFull *o) {
    s16 step = 0x16C;

    /* a player may start a zone action or a push instead */
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 0xA:
    case 0xB:
        step *= (gOptions.halfRate != 0 ? 2 : 1);
        if (o->ctrl.cur & CTRL_RIGHT) {
            o->rot[1] -= step;
        }
        if (o->ctrl.cur & CTRL_LEFT) {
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
   virus gauge reaches his limit (gVirusMax, each character's highest virus value). While he is under the limit, in
   piece 5 he walks off as soon as the animation allows it (motionPassed, the animation's marks: 0x80 and 0x40 are
   both set once it has passed the frame where it may be cut short).
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when it started action 1 again or a zone action started, else 0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 Jim_CheckSpecialAction(DrawObjFull *o) {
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
                o->motionPassed = f | 0x20; /* mark 0x20: the animation was cut short */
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
   starts step 0xF of action 2 (putting the item away; what that step shows is not worked out yet).
   What the player sees: George's special move stops as soon as the player lets go of run or aim.
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does (first given by a fan's label list; the numbers are its pieces: release goes to
   piece 5 or to action 2, step 0xF).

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

/* The control check of David's own special action (action 2, step 0x18), run each frame of it by
   Char_RunItemActionStep. For a player it only tries a zone action (a door or marked place he asked for) or a lean
   against a pushable object; either breaks off the special action. Answers 1 when one started.
   What the player sees: David's special move stops when the player goes through a door, uses a marked place or leans on
   a box.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 David_CheckSpecialAction(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* The control check of Alyssa's own special action (action 2, step 0x19), run each frame of it by
   Char_RunItemActionStep. For a player it only tries a zone action (a door or marked place she asked for) or a lean
   against a pushable object; either breaks off the special action. Answers 1 when one started.
   What the player sees: Alyssa's special move stops when the player goes through a door, uses a marked place or leans
   on a box.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Alyssa_CheckSpecialAction(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Yoko's own special action (action 2, step 0x1A in File 1): the control check that ends it. In piece 4, letting go of
   the run control ends the step (piece 0xFF).
   What the player sees: Yoko's special move stops as soon as the player lets go of run.
   When the game runs it: once a frame in that step (Char_RunItemActionStep).
   In: o, the character. Out: 1 when a zone or push action started instead, else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) a choice with one case, as the original's code
   has.

   Games: Both games.
   Versions: Japanese. */
s32 Yoko_CheckSpecialAction(DrawObjFull *o) {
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

/* The control check of Cindy's own special action (action 2, step 0x1B), run each frame of it by
   Char_RunItemActionStep. For a player it only tries a zone action (a door or marked place she asked for) or a lean
   against a pushable object; either breaks off the special action. Answers 1 when one started.
   What the player sees: Cindy's special move stops when the player goes through a door, uses a marked place or leans on
   a box.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Cindy_CheckSpecialAction(DrawObjFull *o) {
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
   turns, Player_StartYawModelTask) at the frame given by D_006E78F4 (a table of frames: one row per door type, one
   column per shared animation set).
   When the game runs it: once a frame while the character is in step 0x6B (both games' step tables).
   In: o, the character; standPos and standHeading, the door's spot. Out: nothing.
   Pieces (act[2]): 0 start the walk to the spot (runs on into the default piece); default: walk until there, then 1; 1
   start the door animation (D_006DC110, this step's list: animation 0x2D3), blended from 10 frames back when it
   arrives in one of the two walk-up animations 0x201B and 0x201C, else over 2 frames; 2 swing the door at its frame;
   when the animation ends, it remembers where it now stands and faces, and goes on to step 0x70.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animation 0x2D3).
   Code note: match: (kept this way to rebuild the original exactly) the two walk-up animations share one case, as in
   the original.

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
            /* the new spot and heading: step 0x70 holds the character exactly here */
            o->standPos[0] = o->pos[0];
            o->standPos[2] = o->pos[2];
            o->standHeading = o->rot[1];
        }
        break;
    }
}

/* Step 0x6C of action 1 (File 1): the character works a door with the item in hand hidden, then turns half round and
   goes on to step 0x6D.

   What the player sees: the item in the hand disappears, the character plays the door animation (D_006DC118, this
   step's list) with the door's model swinging along (Player_StartYawModelTask, movement 4 of the door), then faces
   back the way it came and starts the next animation (D_006DC138, step 0x6D's).
   When the game runs it: once a frame while the character is in step 0x6C.
   In: o, the character. Out: nothing. Our own player also notes event 0x10 in the play log (the record of play the
   game keeps).
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animation 0x2D5).

   Games: File 1 only.
   Versions: Japanese. */
void play_resource_flagged_descriptor2d5(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= 0x20000000; /* a mark in its status while it works the door (what reads it is not known yet) */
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

   What the player sees: the door animation (D_006DC120, this step's list: animation 0x2D7) with the door's model
   swinging along (movement 5 of the door), then the turn (D_006DC140: animation 0x26E), then the character stands.
   When the game runs it: once a frame while the character is in step 0x6E (both games).
   In: o, the character. Out: nothing.
   Pieces (act[2]): 0 start (runs on into 1); 1 the door animation; 2 play it out; 3 the half turn; 4 play it out; 0xFF
   move our player's job of kind 3 (a task the game runs for that player; which one is not named yet) on to its step
   7, let our player's direction go, and stand.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animations 0x2D7 and
   0x26E).

   How the games differ: the two marks it sets in the character's status sit at other places in File 2 (STATUS_BIT29
   and STATUS_BIT17 at the top of the file); File 2 also clears our player's kept stick angle at the end.

   Games: Both games.
   Versions: Japanese. */
void play_resource_release_descriptors2d7_26e(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* mark 0x40 in its flags while the step runs (what it changes is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= STATUS_BIT29; /* a mark in its status while it works the door (what reads it is not known yet) */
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
        o->status |= STATUS_BIT17; /* a second status mark (what reads it is not known yet) */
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
        VER(Job_SendKind3ToStep7, Job_SendOwnKind3ToStep7)(o); /* our player's job of kind 3 on to its step 7 */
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
   What the player sees: the character stays at the door, holding on (D_006DC130, this step's list: animation 0x2D4).
   When the game runs it: once a frame while the character is in step 0x70 (after step 0x6B).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animation 0x2D4).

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

/* Step 224 (0xE0) of action 1: after working a door, the character waits half a second (30 frames at 60 a second),
   shows the item in hand again, plays the closing animation (D_006DC148, this step's list: animation 0x348) and
   stands.

   What the player sees: a short pause, then the closing animation; sound 0x7A plays at frame 16 of it.
   When the game runs it: once a frame while the character is in step 0xE0 (both games).
   In: o, the character. Out: nothing. Our own player notes event 0x11 in the play log (the record of play the game
   keeps).
   Name: worked out from what it does (first given by a fan's label list; it holds back the item's return: a delay, then
   the release).

   How the games differ: the two status marks sit at other places in File 2, and File 2 also clears our player's kept
   stick angle at the end.

   Games: Both games.
   Versions: Japanese. */
void delay_resource_release(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* mark 0x40 in its flags while the step runs (what it changes is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->status |= STATUS_BIT29; /* a mark in its status while it works the door (what reads it is not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B, at a door (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->status |= STATUS_BIT17; /* a second status mark (what reads it is not known yet) */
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
            request_class0_actor_sound(o, 1); /* the character's own sound 1 (from its sound bank) */
        }
        break;
    case 2:
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->moveFlags &= ~1; /* walls stop it again */
        }
        if (Motion_PassesFrame(o, 1, 16.0f, o->motionSpeed)) { /* at frame 16 of the animation */
            o->contactFlags &= ~1; /* contact mark 1 off (what it changes is not known yet) */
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

/* Steps 113 to 115 (0x71 to 0x73) of action 1, the door-working steps (File 1): the character walks to a door's
   spot, starts the door moving and plays the step's animation, then stands.

   What the player sees: the character steps up to the door and works it; in step 0x71 the door slides (its model moves
   along its own z line, Player_StartZModelTask), in step 0x72 it swings (Player_StartYawModelTask).
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing.
   Pieces (act[2]): 0 start the walk (default: walk until there, then 1); 1 start the door and its animation; 2 play
   it out; 3 stand.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) k is never set for step 0x73, and the original
   reads a leftover value there too; step 0x73 starts no door.

   Games: File 1 only.
   Versions: Japanese. */
void Char_GoToDoorAndStartModel(DrawObjFull *o) {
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
        o->motionKind = 0x2C; /* what others see it doing: number 0x2C, working a door (not named yet) */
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
        /* the door animation, from D_006DC150 (this step's list: animation 0x365 for the slide, 0x368 for the
           swing). Arriving in one of the two walk-up animations 0x201B and 0x201C, it blends in from 10 frames back
           (it carries on the walk's movement); otherwise over 20 frames. */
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
/* Steps 119 to 121 (0x77 to 0x79) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E (the one
   step 0x63 leads into after a climb), the character walks forwards (D_006DC188, this step's animation list:
   animation 0x2DE), going straight on (0x77) or turning one way (0x78) or the other (0x79) at its turn speed.
   Char_ChoosePushStep (push_walk_steps.c) uses 0x77 as this move's walk.
   What the player sees: the character walks on in that pose, steered left or right.
   When the game runs it: once a frame while the character is in one of these steps; an outside change of animation
   sends it to step 0x74 (the same move held still, Char_PlayAction2DMotion).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are its three steps).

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
        Char_ClearStart(o); /* forget the place it started from: this move travels */
        if (o->motion != 0x2DE) { /* not already in this move's animation 0x2DE: start it */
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
/* Steps 122 to 124 (0x7A to 0x7C) of action 1 (File 1): as steer_states77_78_79, backing away in that special way of
   moving (D_006DC190, this step's list: animation 0x2DF), going straight back (0x7A) or turning (0x7B adds to its
   heading, 0x7C takes away). Char_ChoosePushStep (push_walk_steps.c) uses 0x7A as this move's backing away.
   What the player sees: the character backs away in that pose, steered left or right.
   When the game runs it: once a frame while the character is in one of these steps; an outside change of animation
   sends it to step 0x74.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are its three steps).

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
        Char_ClearStart(o); /* forget the place it started from: this move travels */
        if (o->motion != 0x2DF) { /* not already in this move's animation 0x2DF: start it */
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC190);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        /* runs on into piece 2 */
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 127 (0x7F) of action 1 (File 1): the character walks to a spot, sits down against a wall there (D_006DC1D0,
   the sitting list's first animation 0x399) with no shadow, and goes on to step 0x81, which holds the pose.
   What the player sees: the character walks to its place and settles into the sitting pose.
   When the game runs it: once a frame while the character is in step 0x7F.
   In: o, the character. Out: nothing. While it runs it keeps mark 0x800000 set in its status (what reads that mark is
   not known yet).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_GoToSpotThenPlayMotion(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= 0x800000; /* a mark in its status while it sits (what reads it is not known yet) */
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
        /* blend from 10 frames back: it carries on the walk's movement into the sit */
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

/* Step 128 (0x80) of action 1: the character gets up from sitting against a wall: it plays two animations,
   D_006DC1F0 (animation 0x39C) then D_006DC200 (animation 0x39E), with no shadow, then stands. It is how the sitting
   steps 0x7F to 0x83 end.
   What the player sees: the character gets up from the wall and stands.
   When the game runs it: once a frame while the character is in step 0x80 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animations 0x39C and
   0x39E; "mask 2" is the floor-keeping mark it clears for the second animation).

   How the games differ: the status mark it sets is 0x800000 in File 1 and 0x2000 in File 2.

   Games: Both games.
   Versions: Japanese. */
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000); /* the sitting mark in its status (File 2 keeps it at another place) */
    o->noHitTimer = 0xFF; /* nothing can hit it */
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

/* Steps 130 and 131 (0x82, 0x83) of action 1 (File 1): sitting against a wall, the character edges sideways, with no
   shadow, until something stops it (animations 0x39A and 0x39B, entries 2 and 3 of D_006DC1D0, the sitting list).

   What the player sees: the character shuffles to one side along the wall (step 0x82 looks three quarters of a turn
   round from its heading, step 0x83 a quarter turn).
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing. Each frame a side test looks a short way to that side (the floor and walls
   there): answer 0, nothing in the way, lets it move; 1 or 3, blocked, holds it still; 2, the end of the wall, holds
   it still when its animation set has entry 0x304 (a move to go on with), otherwise it goes on to step 0x80, getting
   up (and tells the other players' machines).
   Name: worked out from what it does (first given by a fan's label list).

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
        /* the side test (the long name is a raw label: it looks a short way to that side, turned by angle) */
        switch (classify_rotated_side_offset_forward_probe_surface_bits_candidate(o, angle)) {
        case 0: /* nothing in the way: keep moving */
            break;
        case 1: /* blocked: no move this frame */
        case 3:
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            break;
        case 2: /* the end of the wall: stop if the animation set has entry 0x304, else get up (step 0x80) */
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

/* Step 137 (0x89) of action 1 (File 1): the character finishes its work at a door and holds a waiting pose.

   The waiting animations come in two sets of five in D_006DC220 (the door-work animations): set 0 for door type 0x18
   (which door that is in the game is not known yet), set 5 for the other types; this step holds the set's animation
   1, and steps 0x8A to 0x8C use animations 2 to 4.
   What the player sees: the character stands at the door in its waiting pose until something moves it on.
   When the game runs it: once a frame while the character is in step 0x89. Each frame it also calls
   Door_EndInteraction: when the door has a record, that marks the door as no longer in use and queues reaction 0x12
   for the character (what the reaction does is in reaction_steps.c).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_EndInteractionAndWait(DrawObjFull *o) {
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
    /* every frame it waits: free the door and queue reaction 0x12 (only for a door with a record) */
    Door_EndInteractionAdapter(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32, at a door (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 1) * 8); /* the set's waiting animation */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 138 (0x8A) of action 1: the character lets go of the door it used (Door_ReleaseForPlayer), plays animation 2
   of its waiting set (D_006DC220, the door-work animations; see Char_EndInteractionAndWait) and stands.
   What the player sees: the character lets go of the door and steps back to stand normally.
   When the game runs it: once a frame while the character is in step 0x8A (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the "ab9 pair" is the two waiting sets picked
   by doorAction, byte 0xAB9).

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
        o->motionKind = 0x32; /* what others see it doing: number 0x32, at a door (not named yet) */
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

/* Step 139 (0x8B) of action 1: the character holds animation 3 of its waiting set (D_006DC220, the door-work
   animations; see Char_EndInteractionAndWait) until something else changes its animation.
   What the player sees: the character keeps a pose at the door.
   When the game runs it: once a frame while the character is in step 0x8B (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the "ab9 pair" is the two waiting sets picked
   by doorAction, byte 0xAB9; plus three is the set's animation 3).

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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 3) * 8); /* the set's animation 3 */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 140 (0x8C) of action 1: the character plays animation 4 of its waiting set (D_006DC220, the door-work
   animations; see Char_EndInteractionAndWait) once, then stands.
   What the player sees: one last movement at the door, then the character stands normally.
   When the game runs it: once a frame while the character is in step 0x8C (both games).
   In: o, the character. Out: nothing. Walls stop it during this step (it leaves out the walls mark, 1, of the movement
   marks the other door steps set; why is not known yet).
   Name: worked out from what it does (first given by a fan's label list; the "ab9 pair" is the two waiting sets picked
   by doorAction, byte 0xAB9; plus four is the set's animation 4).

   Games: Both games.
   Versions: Japanese. */
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: nothing can hit it, it moves as far as its animation does, flag 0x10 (not known yet); walls do
       stop it */
    o->moveFlags |= 0x1C;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32, at a door (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 4) * 8); /* the set's animation 4 */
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

/* Step 141 (0x8D) of action 1: the character plays one animation (D_0023AC48: animation 0x164; what it shows is not
   worked out yet) once, then stands. Others see motion kind 0x1D (not named yet).
   When the game runs it: once a frame while the character is in step 0x8D (both games' step tables).
   In: o, the character. Out: nothing.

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

/* Steps 144 and 145 (0x90, 0x91) of action 1 (File 1): the character finishes its work at a door and holds a pose
   (entry 1 or 6 of D_006DC270, the door-hold animations) for at least a minute, then goes on: step 0x90 to 0x94, step
   0x91 to 0x95 (play_visual33_exit_descriptors).
   What the player sees: the character stays at the door, playing its holding animation, for a minute.
   When the game runs it: once a frame while the character is in one of these steps. Each frame it also queues the
   door's reaction (Actor_QueueDoorReaction): reaction 0x12 when the door has a record, else reaction 0x27 when the
   door is closed (door actions 0x2A to 0x2C queue nothing).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) Char_StartMotionRef takes the animation last, so
   the game works out the two numbers before the animation's place in the list.

   Games: File 1 only.
   Versions: Japanese. */
void Char_EndInteractionAndHold(DrawObjFull *o) {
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
    /* every frame: queue the door's reaction (reaction 0x12 or 0x27, as above) */
    Actor_QueueDoorReaction(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33, holding at a door (not named yet) */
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

/* Steps 162, 181 and 221 (0xA2, 0xB5 and 0xDD) of action 1: the character plays one animation (D_006DC2D8, this
   step's list) once and stands. Others see motion kind 0x16, the kind Char_ShoulderPartner uses.

   While it plays, the character keeps a mark set in its status (0x80000 in File 1, 0x8000000 in File 2; what reads it
   is not known yet); a computer partner linked to it (Char_GetLinked) has the same mark cleared. In step 0xDD, at a
   door or marked place of type 0x1A, 0x1F, 0x20, 0x29, 0x2F or 0x30 (types worked by a switch), it also sets up the
   room switch of that place (Switch_SetUpFromZone). Pieces 0x46 and 0xFF play the same animation as a way out and
   clear the mark at once.
   What the player sees: the character makes one movement (at a switch in step 0xDD), then stands.
   When the game runs it: once a frame in one of these steps; Char_CheckZonesAndIdle starts step 0xDD for a pending
   door.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the pair is the character and its linked
   partner, whose mark it clears).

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
    o->moveFlags |= 0x4000; /* movement mark 0x4000 for this frame (what it changes is not known yet) */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        o->status |= VER(0x80000, 0x8000000); /* its status mark while the animation plays */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        if (link != NULL && link->type == ACTOR_TYPE_NPC) { /* a computer partner linked to it: clear its mark */
            link->status &= ~VER(0x80000, 0x8000000);
        }
        if (o->act[1] == 0xDD) { /* step 0xDD at a place worked by a switch: set the switch up */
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
   slot unkCB0, the byte at 0xCB0 that holds the object's place in the room's object list), squared to the room's four
   main directions, and holds the leaning pose (D_006DC360, this step's list: animation 0x64).

   What the player sees: the character braces against the object, ready to push.
   When the game runs it: once a frame in step 0xAE. Char_CheckZonesAndIdle starts the step (and sends message 3 about
   the object) once unkBBD (byte 0xBBD, a count only Char_TouchZones raises, while the character touches something
   pushable) reaches 20 while the character walks or runs (40 at 60 frames a second): two thirds of a second.
   In: o, the character. Out: nothing. When the object is gone or no longer pushable, the character stands at once.
   Others see motion kind 8 (pushing).
   Name: worked out from what it does (first given by a fan's label list).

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
    /* (not in use, not placed: flag 1, or no thing in the world: unk28, its thing) */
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

/* Step 175 (0xAF) of action 1 (File 1): at the object it pushes, the character plays its push animation (D_006DC368,
   this step's list) once, then keeps it running (piece 3 moves it on each frame, so the pose stays alive) until
   another step takes over.
   What the player sees: the character leans into the box, ready to push.
   When the game runs it: once a frame in step 0xAF.
   In: o, the character (unkCB0, the object's slot). Out: nothing. When the object is gone, the character stops leading
   the push (PUSH_LEADER, the mark 0x4000000 in its status that says it leads) and stands at once.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayAtPushBox(DrawObjFull *o) {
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
    /* (not in use, not placed: flag 1, or no thing in the world: unk28, its thing) */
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
    case 3: /* the animation is over: keep it running until another step takes over */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xB0 of action 1 (File 1): the character shoves the object it pushes.

   What the player sees: the push sound plays at the object (sound 0x1C of sound bank 2, with the push-sound value of
   the object's kind, Grid_GetPushSound), the character plays the shove (D_006DC370, this step's list: animation
   0x21E), then stands.
   When the game runs it: once a frame in step 0xB0.
   In: o, the character (unkCB0, the byte at 0xCB0: the object's place in the room's object list). Out: nothing. It
   sends message 4 about the object ("this player pushes it") to the other players' machines. When the object is
   gone, the character stops leading the push and stands at once.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_PushBoxWithSound(DrawObjFull *o) {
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
    /* (not in use, not placed: flag 1, or no thing in the world: unk28, its thing) */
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
        /* the push sound: sound 0x1C of sound bank 2, at the object, with the push-sound value of the object's kind */
        param = Grid_GetPushSound(o->unkCB0);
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

/* Step 177 (0xB1) of action 1 (File 1): the last shove. As Char_PushBoxWithSound with no sound: it sends message 4
   ("this player pushes it") about the object to the other players' machines, plays this step's animation
   (D_006DC378, this step's list) and stands.
   What the player sees: the character gives the box a last push and lets go.
   When the game runs it: once a frame in step 0xB1.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_SendPushRequestAndStand(DrawObjFull *o) {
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

/* Step 180 (0xB4) of action 1 (File 1): the character ends its push of a heavy object. Squared to the room's four main
   directions, it holds the pose (D_006DC388, this step's list) until something else changes its animation.
   What the player sees: the character stops pushing and stands square to the box.
   When the game runs it: once a frame in step 0xB4.
   In: o, the character (unkCB0, the object's slot). Out: nothing. When it led the push (mark 0x4000000 in its
   status), it first takes one push stroke off the object's count (Grid_DecayPush), saves where the object now stands
   (Grid_UpdatePositionRecord) and tells the other players' machines about the object it pushes (update kind 9). When
   the object is gone, it stands at once.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_EndPush(DrawObjFull *o) {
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
    /* (not in use, not placed: flag 1, or no thing in the world: unk28, its thing) */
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
        Char_ClearStart(o); /* forget the place it started from: the push moved it */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->status & 0x4000000) { /* it led the push: settle the object */
            Grid_DecayPush(o->unkCB0);
            Grid_UpdatePositionRecord(o->unkCB0);
            Char_SendUpdate(o, 9); /* (online) update kind 9: the room object it pushes */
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

/* Step 100 (0x64) of action 1: the character walks to a lift door's spot, steps in (D_006DC390, this step's list:
   animation 0x2E0), turns half round (D_006DC3A0: animation 0x24E) and goes on to step 0x34, waiting in the lift.
   What the player sees: the character walks into the lift and turns to face the doors.
   When the game runs it: once a frame in step 0x64 (both games). Others see motion kind 0x1A, going through a door.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: match: (kept this way to rebuild the original exactly) the half turn is written as adding minus half a
   turn, as the original does.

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

/* Step 182 (0xB6) of action 1, the coin toss: the character plays two animations one after the other (D_006DC3B0:
   animations 0x125, then 0x126) and stands. Others see motion kind 0x36. Its control check (the test run each frame
   beside the step: roll_gauge_boost_or_reset in File 1, Player_RollCritChance in File 2) raises or clears the
   critical-hit chance at the end. In File 2, Actor_EnterStepB6 starts the step when the character takes the coin
   (item 0x193, ITEM_COIN).
   What the player sees: the character tosses a coin, then stands.
   When the game runs it: once a frame in step 0xB6 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the motion kind 0x36 and the
   animations 0x125 and 0x126).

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

/* Step 17 (0x11) of action 1: the character holds a pose (D_006DC410, this step's list: animation 0x101) layered over
   the standing animation, until its control check (route_actor_by_stick) ends the hold; then it plays the closing
   pose (D_006DC418: animation 0x102) and stands. Others see motion kind 0x1E (not named yet).

   What the player sees: the character holds a pose on the spot; easing off the stick lets it go.
   The standing animation underneath is always the unhurt one (condition set to fine for the call, then put back).
   When the game runs it: once a frame in step 0x11 (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; the secondary layer is the held pose on top of
   standing; 0x1E is its motion kind).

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
        /* the standing animation 0x2051 underneath (the unhurt one), blended in from 12 frames back */
        o->condition = CONDITION_FINE;
        Char_StartMotion(o, 0x2051, 0.0f, -12.0f);
        o->condition = saved;
        Char_StartMotionRef(o, 0.0f, -12.0f, D_006DC410); /* the held pose on top */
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
        if (o->motionTracks[1].event & 0x40) { /* the closing pose has passed its end mark (event 0x40) */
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

   What the player sees: Kevin strikes (D_006DC428, the strike's animation list); when the blow touched something, the
   follow-up (D_006DC430) plays; then he stands.
   When the game runs it: once a frame in that step. File 2's list of action 2's steps (f2_D_00720000) lists it twice
   (entries 0x0A and 0x14).
   In: o, the character. Out: nothing. Our own player's blows are counted in D_00389660[0] (the same count goes up for
   each bare-handed attack, in aiming_and_firing.c; where the game shows it is not found yet).
   Name: worked out from what it does (first given by a fan's label list).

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
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
            o->contactFlags |= 1; /* contact mark 1: the blow landed (what reads it is not known yet) */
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

   What the player sees: the opening animation (D_006DC440: animation 0x12C), then Mark holds his pose with his aim
   level (D_006DC448: animation 0x12D) and the player may turn him; when the control check (Mark_CheckSpecialAction)
   ends the hold, the closing animation (D_006DC450) plays and he stands.
   When the game runs it: once a frame in that step. File 2's list of action 2's steps holds it at entries 0x0B and
   0x15 (11 and 21).
   Pieces (act[2]): 0 and 1 the opening; 0xA and 0xB the hold; 0xFF the closing.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Char_PlayMotionAndHoldGunLevel(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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

/* David's own special action (action 2, step 0x18 in File 1): David plays his special animation (D_006DC4B0, its
   list) and stands. At its frame 16 he uses up something he carries: the helper that does it is still only in the
   original's machine code (its long label guesses item 0x198, his wrench).
   What the player sees: David's special move; part of what he carries is used up.
   When the game runs it: once a frame in that step. File 2's list of action 2's steps holds it at entries 0x0E and
   0x18 (14 and 24).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
        if (Motion_PassesFrame(o, 0, 16.0f, 1.0f)) { /* frame 16: use up what he carries (the helper's long label) */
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

/* Alyssa's own special action (action 2, step 0x19 in File 1): with her aim level she plays her special animation
   (D_006DC4D0, its list) and stands. Nothing can hit her for its first moment: a sixth of a second in File 1 (10
   frames at 60 a second, 5 at 30), two fifths in File 2 (24 at 60, 12 at 30).
   What the player sees: Alyssa's special move; at its start nothing can hit her.
   When the game runs it: once a frame in that step. File 2's list of action 2's steps holds it at entries 0x0F and
   0x19 (15 and 25).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: the time she cannot be hit (10 frames in File 1, 24 in File 2).

   Games: Both games.
   Versions: Japanese. */
void Char_LevelGunAndPlayShort(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: movement mark 0x10 (what it changes is not known yet) */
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
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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

/* Cindy's own special action (action 2, step 0x1B in File 1): with her aim level she plays her special animation
   (D_0023AC50: animation 0x12C) and stands. Nothing can hit her for one second (60 frames at 60 a second, 30 at 30).
   What the player sees: Cindy's special move; for its first second nothing can hit her.
   When the game runs it: once a frame in that step. File 2's list of action 2's steps holds it at entries 0x11 and
   0x1B (17 and 27).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
/* Step 60 (0x3C) of action 1 (File 1): the character plays one animation (D_0023AC58: animation 0xE3; what it shows
   is not worked out yet) once at normal speed, then stands. Others see motion kind 0x42 (not named yet).
   When the game runs it: once a frame while the character is in step 0x3C; its control check
   (check_player_zones_and_idle_005F7E80) lets a player's zone action or lean break it off.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (0x42 is its motion kind).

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

/* Counts the other players who push the same heavy object as this character: those whose motion kind (what others
   see them doing) is 8, pushing, and whose object (unkCB0, the byte at 0xCB0: the object's place in the room's
   object list) is the same.
   When the game runs it: when a push request is answered (route_grid_slot_request_by_answer, a draft step), to see
   whether enough players push together.
   In: o, the character. Out: how many others push it too.
   Name: worked out from what it does (first given by a fan's label list; motion 8 is pushing).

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

   The animation comes from D_006DC270 (the door-hold and leaving animations): entry 2 for steps 0x92 and 0x94, entry
   7 for 0x93 and 0x95, and two further on when the character's condition is Danger. Steps 0x92 and 0x93 also play the
   door's sound (Door_PlayDoorSound: a sound picked by the door model and what the door does) and, for our own player
   at a door of any type but 0x2C (which door that is in the game is not known yet), note event 0x12 in the play log
   (the record of play the game keeps); steps 0x94 and 0x95 follow the minute's wait of Char_EndInteractionAndHold,
   with no sound.
   What the player sees: the character finishes at the door (the door sounds), then stands.
   When the game runs it: once a frame in one of these steps (both games).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; 0x33 is its motion kind).

   How the games differ: the kind of door sound asked for is 0 in File 1 and 3 in File 2.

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
        o->motionKind = 0x33; /* what others see it doing: number 0x33, finishing at a door (not named yet) */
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
