/* FILE 2 ONLY | game > player > player_f2.c */
/* File 2's small player pieces: door sounds, the checks that let a character break off an action, the stick's heading,
   the aim target check, many of action 1's control checks (most of them empty, answering 0 so nothing starts), the
   motion starters File 2's characters use, and the NPC state steps.

   A control check runs once a frame beside one step of action 1 (File 2's table D_0071ED30) and starts another action
   when a button fits; an empty one lets the step run on. Controls (the game's walking and action controls, which the
   buttons or stick give): forward 1, back 2, left 4, right 8, run 0x10, confirm (the action button) 0x20, aim 0x400,
   use item 0x800 (ctrl_bits.h); 0x100 and 0x200 are not named yet.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "enemy.h"
#include "motion.h"
#include "actor_motion_step.h"
#include "crow_actions.h"
#include "alpha_hunter_actions.h"
#include "door_slot_tasks.h"
#include "movement_2_decls.h"
#include "game_player_f2_decls.h"
#include "game_player_f1_decls.h"
#include "player_f2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

void Actor_ChangeMotionSlow(DrawObjFull *o, s32 motion, f32 start);
void Enemy32_ChooseNextAction(DrawObjFull *o);
s32 Char_StepReadyWeapon(DrawObjFull *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

void Enemy_StartMotionF2(DrawObjFull *o, s16 motion, f32 start, f32 blend);

/* Picks the sound a door makes: the sound number `kind` (which of the door's sounds: opening, closing, locked and so
   on, by the caller) within the sound bank the scenario uses for that kind of door. Each door model slot has a door
   type (the table D_00472F10, by `sel`, the slot), and each scenario lists a bank per door type
   (gScenarioSoundBanks). Out: the code of the sound to play. Runs when a player touches or opens a door
   (Door_PlayDoorSound, Zone_OnDoorTouched, Zone_StepDoor).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Door_ChooseSoundCode(u8 sel, u8 kind) {
    return kind | gScenarioSoundBanks[gOptions.scenario][D_00472F10[sel]];
}

/* Does nothing and answers 0: the empty entry of File 2's action 2 steps (Char_CheckAimStep runs it for steps that need
   no check).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00554C10(void) {
    return 0;
}

/* One of File 2's checks for action 2 (readying and using weapons and items; Char_CheckAimStep runs one by the step):
   answers 1 when the character breaks off what it is doing. A player does when the zone and standing checks start
   something else (Char_CheckZonesAndIdle: a door, a room zone, or leaning on a pushable object). Any character does
   once its animation has passed its break-off point (motionPassed bit 0x80) and one of the controls in the mask 0xB3F
   is held (the four directions, run, confirm, use item, and controls 0x100 and 0x200), when the ready-weapon step lets
   it (Char_StepReadyWeapon). Else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_CheckIdleOrReadyWeapon(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Another of File 2's action 2 checks (Char_CheckAimStep runs it by the step): answers 1 when the character breaks off
   what it is doing. A player does when the zone and standing checks or the reload check (Char_CheckReload) start
   something else. Any character does once its animation has passed its break-off point (motionPassed bit 0x80) and one
   of the controls in the mask 0xF3F is held (as 0xB3F, plus aim): it marks that it broke off (motionPassed bit 0x20),
   stands again at once (action 1, step 0, the standing animation 0x2050), tells the others, and runs the new action
   straight away this frame (Char_RunAction). Else 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00555E80(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckReload(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->motionPassed |= 0x20;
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
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* One of File 2's action 2 checks (Char_CheckAimStep runs it by the step): for a player, runs the zone and standing
   checks (Char_CheckZonesAndIdle: a door, a room zone, or leaning on a pushable object) and answers 1 when they start
   something else; computer characters and others get 0. Player_CheckIdleOrReadyWeapon is the same with the button test
   added.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_CheckIdle(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The same as Player_CheckIdle (a second copy in the original, for other steps of action 2): for a player, runs the
   zone and standing checks and answers 1 when they start something else.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00556370(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* The same as Player_CheckIdleOrReadyWeapon (a second copy in the original, for other steps of action 2): answers 1
   when a player's zone and standing checks start something else, or when, once its animation has passed its break-off
   point (motionPassed bit 0x80), one of the controls in the mask 0xB3F is held and the ready-weapon step lets it
   (Char_StepReadyWeapon).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00556590(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (Char_StepReadyWeapon(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* The way the held direction controls point a character (its heading: the way it faces, 0x10000 a full turn). While
   the stick is in use (status bit 0x800000, set by Player_SetStickButtons) or no direction is held, it is the
   stick's own heading (stickHeading). Otherwise it is the way the character faces now plus the turn the table
   D_00717620 gives for that mix of forward, left (control 4), back and right (control 8). Runs while a character
   readies or aims a weapon (from a File 2 step not turned into C yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s16 Player_GetStickHeading(DrawObjFull *o) {
    TurnTable turn = D_00717620;
    s32 held = 0;

    if (o->status & 0x800000) {
        return o->stickHeading;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        held |= 1;
    }
    if (o->ctrl.cur & 4) {
        held |= 2;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        held |= 4;
    }
    if (o->ctrl.cur & 8) {
        held |= 8;
    }
    if (held == 0) {
        return o->stickHeading;
    }
    return o->rot[1] + turn.v[held];
}

/* Answers 1 when the character's aim target is gone: the number it keeps for it (its first colour byte, at 0xCE4, which
   this code reads as the target's number) finds no one, the one found is no longer active, or it is a monster the aim
   skips (enemyFlags bit 1, set for example while a monster goes out through a door). Else 0. Runs while a character
   readies or aims a weapon (Char_StepReadyWeapon, and a File 2 step not turned into C yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Actor_IsTargetGoneOrDisabled(Thing *t) {
    Thing *p = Actor_FindByNumber(t->color[0]);

    if (p == NULL) {
        return 1;
    }
    if (p->active == 0) {
        return 1;
    }
    if (p->type != ACTOR_TYPE_ENEMY) {
        return 0;
    }
    return (p->enemyFlags & 1) != 0;
}

/* File 2's control check of action 1, step 0xD0 (moving sideways from the sideways stance one way;
   Char_StepSideRoll): when right (control 8) is let go, the character goes back to the sideways stance (action 1,
   step 0xCD) and it answers 1; else 0. Runs every frame beside step 0xD0 (D_0071ED30, entry 0xD0).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005582B0(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1, step 0xD1 (moving sideways the other way): when left (control 4) is let go,
   the character goes back to the sideways stance (action 1, step 0xCD) and it answers 1; else 0. Runs every frame
   beside step 0xD1 (D_0071ED30, entry 0xD1).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00558300(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Sets up a File 2 monster when it is placed (the first entry of its action list D_00717900; which monster is not
   known yet). It sets its model's turn from its three angles (its matrix, the table of numbers that turns and places
   a model). With no health it stays hidden in action 4 (its "dead" action). Otherwise it starts in action 1 with 1
   health point (why 1 is not known yet), shown, with its four timers at 0, and takes its hit shape (the shape blows
   are tested against; the one kept at 0x249708).

   Games: File 2 only.
   Versions: Japanese. */
void func_0055B2F0(Thing *t) {
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->visible = 0; /* not drawn */
    } else {
        t->hp = 1;
        t->act[0] = 1;
        t->visible = 1; /* drawn */
        /* its four timers to 0. The original counts this loop in a game-wide number that the demo music also uses
           (gDemoMusicState); here it is only a counter. */
        for (gDemoMusicState = 0; gDemoMusicState < 4; gDemoMusicState++) {
            *(s16 *)((u8 *)t + 0xC + gDemoMusicState * 2) = 0;
        }
        t->hitShape = *(void **)0x249708;
    }
}

/* File 2's control check of action 1, step 0xBF (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: the in-time
   ending of the timed button press (an animation at a room spot).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA30(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC0 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: the too-soon
   ending of the timed button press.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA40(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC1 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: the ending of
   the timed button press when the player did not press.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA50(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC2 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: lining up at
   a spot a room script saved and playing an animation there.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BA60(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC4 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a scripted
   animation played after a short wait.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BB50(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC6 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: breaking free
   from a catch.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BCA0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC7 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: falling into
   a catch.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BCB0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xC9 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: falling into
   a catch (the other one).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BED0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xCA (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: sinking and
   dying.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BEE0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x84 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: an animation
   at a room spot (func_0055DD90).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0055BEF0(void) {
    return 0;
}

/* Starts animation number `motion` of the character's own animation set (its second set) on one animation layer (a
   layer moves one group of the body's parts), at animation frame `start`, blending in over `blend` animation frames,
   and notes the animation's number in that layer's record. Runs when a character slides to a door spot
   (Char_SlideToDoorSpot). File 1's copy is Player_StartOwnMotion.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartTrackMotionSet1(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    Actor_StartMotionTrack(o, o->motions[1], motion, layer, start, blend);
    /* note the animation's number in the layer's record (each record is 32 bytes). match: (kept this way to rebuild
       the original exactly) the place is worked out by hand. */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* The same as Actor_StartTrackMotionSet1 with the character's third animation set: starts one animation on one layer
   and notes its number in that layer's record. Runs in two File 2 monster or NPC steps not turned into C yet
   (func_00709C60, Enemy_AdvanceTracksAndLoop).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartTrackMotionSet2(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend) {
    Actor_StartMotionTrack(o, o->motions[2], motion, layer, start, blend);
    /* note the animation's number in the layer's record. match: (kept this way to rebuild the original exactly) the
       place is worked out by hand. */
    FIELD((u8 *)(layer << 5) + (s32)o, s16, 0x1F2) = motion;
}

/* Keeps animation `id` playing on a character: when it is in action 1 and its first animation layer already plays
   `id`, the animation just moves on one frame; otherwise `id` starts on all layers from the third animation set,
   blended in over 20 animation frames, or for animation 0x15F with a blend of -26 (a negative blend, which the
   animation code takes as its own special case; what it does on screen is not shown here). Runs in four File 2 steps
   not turned into C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayMotionOnAllTracks(DrawObjFull *o, s32 id) {
    f32 blend = 20.0f;

    if (o->act[0] != 1 || o->motionTracks[0].motion != id) {
        if (id == 0x15F) {
            blend = -26.0f;
        }
        start_motion_on_all_tracks_set_two(o, id, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts animation `id` on a monster unless it is already playing, which then just moves on one frame. It blends in
   over 20 animation frames in action 1 (its normal moves), unless animation 5 or 6 was playing; over 10 for animation
   0xB in action 2; else with no blend. What animations 5, 6 and 0xB are depends on the monster. Runs in the steps of a
   water monster and others (Enemy_StepSubmerge, func_0058BA50, func_0058BB30, func_0058BCD0, func_0058C310 and others).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (o->motion != id) {
        if (o->act[0] == 1) {
            if (o->motion != 5 && o->motion != 6) {
                blend = 20.0f;
            }
        } else if (o->act[0] == 2) {
            if (id == 0xB) {
                blend = 10.0f;
            }
        }
        Enemy_StartMotionF2(o, id, start, blend);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* A step of a File 2 monster not identified yet (entry 5 of its step list D_0071C400): it plays its animation 2 once,
   then chooses its next move (Enemy32_ChooseNextAction). Runs every frame while the step lasts.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D5510(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(o, 0x2, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* File 2's control check of action 1, step 0x6B (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: lining up at
   a spot and playing an animation.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601D60(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x6C (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: an animation
   with the door model moving along, holding the item in hand.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601D70(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x6E (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: an animation
   with the door model moving along, putting the item away, then a half turn.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E60(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x6F (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a scripted
   animation with a helper task beside it.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E70(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x70 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: holding a
   pose at a door spot.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E80(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xE0 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a short wait
   (30 frames), then an animation that puts the item in hand away.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601E90(void) {
    return 0;
}

/* File 2's control check of action 1, steps 0x71, 0x72, 0x73 (File 2's list of control checks, D_0071ED30, one per
   step; it runs every frame beside the step): it is empty and always answers 0, so no button breaks off these steps:
   going to a door and starting the door model's own animation.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00601EA0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x7D (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a scripted
   animation that leads to step 0x74.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602590(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x7E (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a scripted
   animation that ends standing.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006025A0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0xDE (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: a scripted
   animation followed by a half turn.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006025B0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x80 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: two
   animations without a shadow, then standing.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602600(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x82 (edging sideways along a wall one way, Char_EdgeSideways): when right
   (control 8) is let go, the character stops and holds the edging stance (action 1, step 0x81) and it answers 1; else
   0. Runs every frame beside step 0x82 (D_0071ED30, entry 0x82).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602810(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1, step 0x83 (edging sideways the other way): when left (control 4) is let go, the
   character stops and holds the edging stance (action 1, step 0x81) and it answers 1; else 0. Runs every frame beside
   step 0x83 (D_0071ED30, entry 0x83).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602860(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1, step 0x88 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: walking to a
   door spot and getting into place there.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006028B0(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x89 (the character waits at a door after its work there,
   Char_EndInteractionAndWaitF2): when forward (control 1) is no longer held, it leaves the door zone (action 1, step
   0x8A) and it answers 1; else 0. Runs every frame beside step 0x89 (D_0071ED30, entry 0x89).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006028C0(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1, step 0x8A (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: leaving a
   door zone (the second animation of the door's waiting set).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602910(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x8B (holding the third animation of the door's waiting set): when forward
   (control 1) is no longer held, it leaves the door zone (action 1, step 0x8A) and it answers 1; else 0. Runs every
   frame beside step 0x8B (D_0071ED30, entry 0x8B).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602920(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* File 2's control check of action 1, step 0x8C (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: the fourth
   animation of the door's waiting set, then standing.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602970(void) {
    return 0;
}

/* File 2's control check of action 1, step 0x8D (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: one animation
   (kept in D_0023AC48), then standing.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602980(void) {
    return 0;
}

/* File 2's control check of action 1, steps 0x8E, 0x8F (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off these steps: walking to
   a door spot and lining up there.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602990(void) {
    return 0;
}

/* File 2's control check of action 1, steps 0x92, 0x93, 0x94, 0x95 (File 2's list of control checks, D_0071ED30, one
   per step; it runs every frame beside the step): it is empty and always answers 0, so no button breaks off these
   steps: the animation that ends an interaction.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00602AC0(void) {
    return 0;
}

/* File 2's control check of action 1 steps 0xC, 0xD, 0xE, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x1E, 0x1F, 0x20, 0x23, 0x26,
   0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2D, 0x2E, 0x30, 0x32, 0x33, 0x35, 0x37, 0x3B, 0x3D, 0x41, 0x42, 0x43, 0x44, 0x45,
   0x46, 0x48, 0x49, 0x56, 0x57, 0x58, 0x59, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
   0x6A, 0x85, 0x86, 0x87, 0x96, 0x97, 0xA2, 0xB3, 0xB9, 0xBB, 0xBC, 0xBD, 0xCB, 0xCC, 0xCE, 0xCF, 0xD2, 0xD3, 0xD4,
   0xD5, 0xD6, 0xDB, 0xDC (table D_0071ED30): empty, it always answers 0, so no button breaks off any of these steps.
   They are mostly scripted moves and door, lift and catch steps that must play to their end; the step table in
   docs/VALUES.md ("The 226 steps of action 1") says what each step is.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00620110(void) {
    return 0;
}

/* Looks for a player for a monster to go after, within 250 game units (Enemy_PickTarget), unless its enemy set (the
   group the room placed it in) is running a script step of its own (scriptStep not 0); answers 0 when there is none
   or the set is busy. Runs in the scissortail's walking steps (Scissortail_WalkRoute, func_0062A330, func_0062A430,
   func_0062A6D0, func_0062D980).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_LookForTarget(Thing *t) {
    if (gEnemySets[t->set].scriptStep != 0) {
        return 0;
    }
    return Enemy_PickTarget(t, 0xFA);
}

/* Starts sliding a character to the place `pos` over `frames` frames (at least 1): it sets the end place and how long
   the slide lasts, and clears the move and turn per frame (pushStep, pushTurn), which the push code works out next.
   Runs when another player's machine sends where its character is (Char_ReceiveUpdate), so the copy here slides there
   smoothly instead of jumping.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartPushTo(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* Does nothing: the handler File 2's action table D_006DEC90 gives actions 0, 4 and 6 to 0xC, and the empty entries of
   other step tables (jtbl_006DECD0 and the like).

   Games: File 2 only.
   Versions: Japanese. */
void func_00640860(void) {
}

/* Does nothing: File 2's action 1, step 0x1C (entry 0x1C of the step table jtbl_006DED10), an empty step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006448A0(void) {
}

/* Does nothing: File 2's action 7, the empty one (entry 7 of the action table jtbl_006DECD0).

   Games: File 2 only.
   Versions: Japanese. */
void func_00652CA0(void) {
}

/* Moves on the characters' face animations (Char_StepFaceMotions) once a frame while a
   message plays (GamePhase_PlayMessage), so faces keep moving during story scenes. File 1's copy is Face_UpdateMotion.

   Games: File 2 only.
   Versions: Japanese. */
void func_00652D20(void) {
    Char_StepFaceMotions();
}

/* File 2's control check of action 1, step 0x12 (File 2's list of control checks, D_0071ED30, one per step; it
   runs every frame beside the step): it is empty and always answers 0, so no button breaks off this step: walking to a
   spot and playing three animations there.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006A3F90(void) {
    return 0;
}

/* Answers 1 when this machine runs the monster (Enemy_IsRunByThisMachine: online, the machine of the first player in
   the monster's room; offline always), else 0. Seven File 2 monster steps ask it before acting or sending news
   (none of them turned into C yet).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00701F00(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* State 5 of a File 2 NPC: walks it back to its saved place and pose (Npc_StepRestoreSavedPose). Runs from the NPC's
   state list (func_00703560).

   Games: File 2 only.
   Versions: Japanese. */
void func_007036F0(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of a File 2 NPC: walks it to the end of its route and into the next room (func_00600A70, not turned into C
   yet; File 1's state 6 runs Npc_WalkRouteToNextRoom). Runs from the NPC's state list (func_00703560).

   Games: File 2 only.
   Versions: Japanese. */
void func_00703700(Npc *n) {
    func_00600A70(n);
}

/* State 3 of a File 2 NPC, the hurt state: runs Npc_WaitForLifeToSettle. Online the machine that runs the NPC first
   tells the others; then the NPC waits. When it lives again it goes back to state 2 (shown); when it dies it goes to
   state 4 (dead) and the others are told. Runs from the NPC's state list (func_00703560).

   Games: File 2 only.
   Versions: Japanese. */
void func_00703710(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Answers 1 when this machine runs the character (Enemy_IsRunByThisMachine: online, the machine of the first player
   in its room; offline always), else 0. Npc_TickLoopTimer, Npc_UpdateBrainB and func_00708890 ask it before acting.
   The same test as func_00701F00.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Player_OwnsActorRoom(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
