/* BOTH GAMES | game > player > hurt > hurt.c */
/* Characters getting hurt: falling over, getting back up, being shoved, being caught by a breaking door, and dying.

   How to read this file. A "character" is a person in the game: a player's character or a computer-run one (a partner
   or another survivor). Each character has an "action", a number that says what it is doing, kept in act[0]:
        1  moving about normally (standing, walking, using things)
        3  hurt: reacting to a hit
        4  dead, or out of play
        5  hurt by a strong hit
   Inside an action, act[1] is the "step" (which reaction, for example) and act[2] says how far through that step it is.
   The game calls a step's function once a frame (a frame is one picture on the screen; the game draws 30 or 60 a
   second), and each call does one small piece of the work. Most functions here are such steps, so they open by looking
   at act[2] to see which piece comes next.

   Words used below: a "motion" is an animation, known by its number. "Health" is how much damage a character can still
   take. A "flag" is a yes/no note kept as one bit of a number; "|=" switches a flag on and "&= ~" switches it off.

   How the games differ: where File 2 differs, the function says how.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "doormot.h"
#include "effect.h"
#include "zone.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "giant_moth.h"
#include "hurt_terminal_step.h"
#include "game_player_hurt_decls.h"
#include "shared_decls.h"
#include "game_player_hurt_types.h"
#include "game_partner_ai_decls.h"
#include "game_effects_decls.h"
#include "game_player_hurt_f1_decls.h"
#include "game_player_decls.h"
#include "hurt_decls.h"
#include "enums/condition.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* A second, older set of names for some of a character's fields. Functions here are being moved to the character's own
   names (see Char_StepDoorHit); the ones not moved yet still read fields through this. */
#define V(o) ((CharView *)(o))
/* Which of the two shared sets of animations the character uses, as a plain number (0 or 1). */
#define CHAR_KIND(o) ((u8)(o)->motionGroup)


/* A character whose health was forced to zero starts being dead.

   What the player sees: the character drops what it holds and begins to die.
   When the game runs it: once a frame while the character is in this step; only the first call does anything.
   In: o, the character.
   Out: nothing; the character itself is changed.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_StartDead(DrawObjFull *o) {
    o->noHitTimer = NO_HIT_FOREVER; /* it cannot be hit any more */
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0, the only one: mark it dead and hand over to the "dead" action. */
        o->status |= 0x40000800; /* status flags: 0x800 "cannot be hurt" and 0x40000000 (not known yet) */
        o->hp = 0; /* no health left */
        o->status |= 0x20; /* status flag 0x20: dead */
        Char_DropHeldItems(o, 0); /* whatever it holds falls to the floor */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        /* From the next frame it is in action 4 (dead), at that action's first step and first piece. */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stood when this began */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines; 1 is the kind of update sent */
        break;
    }
}

/* Puts a character back on its feet, well again.

   What the player sees: the character stands in its normal pose, its health restored and bleeding and poison gone.
   When the game runs it: once, when a step puts the character back to normal.
   In: o, the character.
   Out: nothing; the character itself is changed.

   Games: File 1 only.
   Versions: Japanese. */
void Char_RestoreBaseMotion(DrawObjFull *o) {
    o->noHitTimer = NO_HIT_FOREVER;
    Char_Recover(o, 3); /* 3: restore its health and clear bleeding and poison */
    o->motionKind = 0; /* what others see it doing: 0 is "nothing special" */
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), at step 0, standing. act[2] is 1, not 0, because the standing animation
       is started here and need not be started again. */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* animation 0x2050 is standing still; it blends in over 10 frames */
    Actor_SetTrackRestartMarks(o); /* note where the animation's loops restart */
}

/* A character that fell over gets back up.

   What the player sees: the character lies on the ground, pushes itself up and stands. A character in the "danger"
   health state stops the getting-up animation early. For a second after standing it cannot be hit.
   When the game runs it: once a frame while the character is in the hurt action's get-up step.
   In: o, the character.
   Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0     get ready (runs straight on into piece 1)
        1     start the get-up animation
        2     play it
        0xFF  finished: stand, back to the normal action

   How the games differ: File 2 keeps the "getting up" status flag in a different bit, and can start the animation
   without a blend.

   Games: Both games.
   Versions: Japanese. */
void Char_StepGetUp(DrawObjFull *o) {
    f32 d; /* how many frames the get-up animation lasts */

    o->moveFlags |= 0x10; /* flag 0x10 for this frame (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER;
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    /* The status flag for "getting up". File 1 keeps it in bit 0x2000000, File 2 in bit 0x8000. */
    o->status |= VER(0x2000000, 0x8000);
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready. */
        o->motionKind = 0x1F; /* what others see it doing: 0x1F is "getting up" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it is as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++;
        /* No "break": the game goes straight on into piece 1 in the same frame. */
    case 1:
        /* Piece 1: start getting up. */
        o->act[2]++; /* piece 2 next frame */
        /* Set two animation options (bits 2 and 0x80 of the first animation layer's flags; not known yet). */
        or_primary_motion_track_flags_82(o);
        /* Start the animation: 0x103F when this is step 0x11 of the hurt action, otherwise 0x1041. It starts at
           frame 0 and blends in over 10 frames; File 2 uses no blend when act[3] is set. */
        Char_StartMotion(o, o->act[1] == 0x11 ? 0x103F : 0x1041, 0.0f, VER(10.0f, o->act[3] != 0 ? 0.0f : 10.0f));
        /* The character lies flat (tilt 1) and straightens up evenly over the length of the animation (tilt 0 is
           upright). At 30 frames a second ("half rate") each frame covers twice as much, so the animation takes half as
           many frames. */
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        if (gOptionsHalfRate[0] != 0) {
            d = V(o)->motionLength / 2.0f;
        } else {
            d = V(o)->motionLength;
        }
        o->tiltStep = -1.0f * (1.0f / d);
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
        o->prevCondition = o->condition; /* and remember it, so a change shows up later */
        break;
    case 2:
        /* Piece 2: play the animation. When it ends, go to the finishing piece. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        /* A character in danger gets up faster: it stops the animation at frame 170 (190 for characters that use the
           second set of animations) and goes to the finishing piece. Both branches below do the same; the original has
           them twice. */
        switch (o->condition) {
        case CONDITION_DANGER:
            if (o->act[1] == 0x11) {
                if (!(o->motionTracks[0].frame < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            } else {
                if (!(o->motionTracks[0].frame < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            }
            break;
        }
        break;
    case 0xFF:
    default:
        /* Finished (also for any other number): stand up for good. */
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* no longer tilting */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* A character falls from a height, lands and is knocked flat.

   What the player sees: the character drops through the air, lands with a puff of dust and ends up knocked down.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character.
   Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0        get ready (runs straight on into piece 1)
        1        start the falling animation and the downward speed
        2        play the animation until it ends or reaches frame 32
        3        fall, until 40 units above the floor
        4        start the landing animation and the dust
        5        play the landing animation
        6, 0xFF  knock the character down (another function takes over)

   The speeds: down at 8 units a frame, and 3 faster each frame, when the game runs at 30 frames a second; half of each
   at 60 frames a second, so it looks the same.

   How the games differ: File 2 clears the animation's restart marks where File 1 sets them, and knocks the character
   down with its own function.

   Games: Both games.
   Versions: Japanese. */
void Char_StepFallAndKnockDown(DrawObjFull *o) {
    f32 jump; /* the starting speed: downwards (down is negative) */
    f32 gravity; /* how much the speed changes each frame */
    f32 h; /* the height of the floor under the character */
    u8 kind; /* the kind of floor there (asked for, not used) */

    jump = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
    gravity = 3.0f / (f32)(gOptions.halfRate ? 1 : 2);
    /* For this frame: walls do not stop it, it stays on its floor, nothing can hit it (0x17 is flags 1, 2, 4 and 0x10;
       0x10 is not known yet). */
    o->moveFlags |= (MOVE_NO_WALLS | MOVE_KEEP_FLOOR | MOVE_NO_HITS | 0x10);
    o->unk31[1] = 0xFF;
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready. */
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it is as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++;
        /* The animation must not move the character this frame. */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        /* No "break" above: the game goes straight on into piece 1 in the same frame. Piece 1: start the fall. */
        o->act[2]++; /* piece 2 next frame */
        or_primary_motion_track_flags_82(o);
        /* start the animation listed at D_0023A888, blended in over 10 frames */
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023A888);
        VER(Actor_SetTrackRestartMarks(o), Actor_ClearTrackRestartMarks(&o->actor));
        o->vel[1] = jump; /* start moving down */
        break;
    case 2:
        /* Piece 2: play the animation. Go on when it ends, and also when it reaches frame 32. (Both can happen in
           the same frame; then piece 3 is skipped.) */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < 32.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        /* Piece 3: fall. Each frame the speed changes by "gravity" and the character moves by the speed. */
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        h = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - kOneTenth; /* the floor's height here, less a tenth of a unit */
        o->vel[1] -= gravity;
        o->pos[1] += o->vel[1];
        /* Stop 40 units above the floor (if the next move would pass that point) and go on to the landing. */
        if (o->pos[1] + o->vel[1] < 40.0f + h) {
            o->act[2]++;
            o->pos[1] = 40.0f + h;
        }
        break;
    case 4:
        /* Piece 4: land. Start the landing animation 0x1042 at its frame 2 with no blend (straight into the new
           pose), and show the dust at its feet. */
        o->act[2]++;
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        Effect_Spawn41AtActor(o);
        o->moveFlags &= ~2; /* flag 2 off: it need not stay on its floor */
        break;
    case 5:
        /* Piece 5: play the landing animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        o->moveFlags &= ~2;
        break;
    case 6:
    case 0xFF:
/* Finished: the character is knocked down from here. */
#ifdef VERSION_F2
        /* File 2's own knock-down function (not named yet) */
        Char_KnockDownF2(o, 0); /* File 2 knocks it down with its own routine */
#else
        Char_KnockDown(o);
#endif
        o->moveFlags &= ~2;
        break;
    }
}

/* A door breaks open in the character's face.

   What the player sees: the character is pulled to the spot in front of a door and plays the "caught by the door"
   animation. Ten frames in, the door breaks: pieces fly, a light flashes and the controller shakes. The character
   loses nine tenths of its full health and is thrown back. The door never kills a character that had more than 1
   health point: it is left with 1.
   When the game runs it: once a frame while the character is in this step. Each call does one piece of the work.
   In: o, the character (a player's or a computer-run one).
   Out: nothing; the character itself is changed. At the end its action is "hurt" (action 3).

   The pieces, by the number in o->act[2]:
     0        get ready: note the door spot and start moving to it
     0xF0-F3  on the way to the spot (Char_StepToDoorSpot sets these numbers itself)
     1        stand on the spot and start the animation
     2        play it; at frame 0 the door starts to move, at frame 10 it breaks and the hit lands

   No part of it differs between versions.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepDoorHit(DrawObjFull *o) {
    s16 healthBefore; /* the character's health just before the hit, to tell whether the door may leave it at 1 */

    /* For this frame: walls do not stop it, nothing else can hit it, and it moves as far as its animation does. The
       flags last one frame, so every call sets them again. */
    o->moveFlags |= MOVE_NO_WALLS | MOVE_NO_HITS | MOVE_UNSCALED;
    o->noHitTimer = NO_HIT_FOREVER;

    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }

    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready. */
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
        o->motionKind = 0x38;
        o->startingMotion = 1;        /* 1 while a special animation is being started */
        Char_SaveStart(o);     /* remember where the character stands as the action begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */

        /* Note where to stand and which way to face. The door gave the spot (standPos) and the heading
           (standHeading); the height is the character's own. [0] is left-right, [1] up-down, [2] front-back. */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;

        /* Take the first step towards the spot. The 1 asks it to slide there (0 would walk). The call sets act[2] to
           one of its own numbers, 0xF0 and up, so the next frames go to "default" below. */
        Char_StepToDoorSpot(o, 1);
        break;

    default:
        /* On the way (act[2] is 0xF0 to 0xF3): keep moving. The call answers 1 once the character is in place. */
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;       /* there: piece 1 next frame */
            o->motionKind = 0xA; /* what others see it doing: 0xA is "busy at a door"; File 2's enemies
                                    do not pick such a character as their target */
        }
        break;

    case 1:
        /* Piece 1: stand exactly on the spot, face the right way and start the animation. */
        o->act[2]++; /* piece 2 next frame */
        o->motionKind = 0xA; /* what others see it doing: 0xA, "busy at a door" */
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart; /* all three position numbers copied at once */
        o->rot[1] = o->moveHeading;              /* rot[1] is the direction it faces */
        o->motionSpeed = 1.0f;

        /* Set two animation options (bits 2 and 0x80 of the first animation layer's flags; not known yet). Then
           start animation 0x202D, "caught by the door", at its first frame. The -10 is the blend time: how many
           frames the change from the old pose takes. */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x202D, 0.0f, -10.0f);

        /* rootMove is how far the animation moves the character this frame. Zero keeps it on the spot. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;

    case 2:
        /* Piece 2: play the animation. As it passes frame 0, the door's model starts its own movement. */
        if (Motion_PassesFrame(o, 0, 0.0f, o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }

        /* As the animation passes frame 10, the door breaks and the hit lands. */
        if (Motion_PassesFrame(o, 0, 10.0f, o->motionSpeed)) {
            /* The door's pieces, dust and sound, and a light at the door. partMtx[...].m[3] is where the door's
               model is in the room. */
            Effect_SpawnDoorBreak(o->doorModel);
            construct_positioned_dual_pool_transient((Thing *)o, D_00470090.partMtx[(u8)o->doorModel].m[3]);

            /* Fill in the character's hit record, the one an enemy's attack fills in. Nobody did it: no partner,
               and 0xFF ("none") for who hit it and for the hitter's owner. */
            o->partner = NULL;
            o->hitterType = 0xFF;
            o->hitterIndex = 0xFF;
            o->hitterOwnerType = 0xFF;
            o->hitterOwnerIndex = 0xFF;

            /* The damage: nine tenths of the character's full health. */
            o->damage = (s32)(kNineTenths * (f32)o->maxHp);
            o->hurtStep = 0;             /* the hurt action will start at its step 0 */
            o->hitStrength = 2;          /* the strongest of the three hit strengths (0 to 2) */
            o->hitMotion = 0xB;          /* which hit reaction, 0xB (what the others are is not listed yet) */

            /* The direction of the hit: straight out behind the character. "One step forward" (0, 0, 1) is turned
               by the character's heading plus half a turn. Angles run 0 to 65535 for a full turn, so 0x8000 is
               half a turn. Dividing by 65536 and multiplying by D_00239D30 (two pi) gives radians. */
            o->hitDir[0] = 0.0f;
            o->hitDir[1] = 0.0f;
            o->hitDir[2] = 1.0f;
            flvecRotY(o->hitDir, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + 0x8000) / 65536.0f);

            healthBefore = o->hp;
            Player_StartVibration(o, 3); /* shake the controller; 3 is the pattern for taking a hit */

            /* Take the damage off. The call answers 1 when no health is left; then the door leaves 1 health
               point, unless the character had 1 or none. Each machine changes only its own characters' health.
               Written this way so it rebuilds the original exactly; the game plays the same. match: the damage is
               read as a 16-bit number, as the original does. */
            if (Char_ChangeHealthIfOurs(o, *(u16 *)&o->damage, 0)) {
                o->hp = 0;
                if (healthBefore > 1) {
                    o->hp = 1;
                }
            }

            /* From the next frame: the "hurt" action (3), at the step chosen above, first piece. */
            o->act[0] = 3;
            o->act[1] = o->hurtStep;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }

        /* Move the animation on by one frame. */
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    }
}

/* A character is knocked over sideways by someone and drops to the ground.

   What the player sees: the character turns the way the other person faces (or the opposite way, if that person is
   behind it), staggers, then drops down.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Who knocked it is read from its hit record (hitterType, hitterIndex).
   Out: nothing; the character itself is changed. At the end it is in action 1 (normal), step 0x4A.

   The pieces, by the number in o->act[2]:
        0     find who did it, turn, start the stagger animation, make the sound and the hit effect
        1     play the stagger animation
        2     start the drop animation
        3     play it; at the animation's marked frame the character starts to sink
        0xFF  finished: one second of safety, then step 0x4A of the normal action

   The two games' code is the same.

   Games: Both games.
   Versions: Japanese. */
void Char_StepSideDrop(DrawObjFull *o) {
    DrawObjFull *t; /* the one who knocked it over */
    f32 d; /* how many frames the sinking is spread over */

    /* For this frame: all five movement flags (walls do not stop it, it keeps its floor, nothing can hit it, it
       moves as far as its animation does, flag 0x10) on (walls do not stop it, it keeps its floor, nothing can hit
       it, its animation moves it unscaled, and 0x10, not known yet). */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find who did it and start the stagger. */
        o->act[2]++; /* piece 1 next frame */
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o);
        /* Look up who knocked it: hitterType says player, computer-run person or enemy; hitterIndex says which one. */
        t = Char_Get(o->hitterType, o->hitterIndex);
        /* Nobody there any more (they left or died): give up and stand normally, action 1, with the standing animation.
           */
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        /* Set two animation options (bits 2 and 0x80 of the first layer's flags; not known yet). Then pick the
           animation from the table D_006D6E60, which has three animations for each of the two animation sets: [0] and
           [1] the two staggers, [2] the drop. If the other one faces the same way as the character (within a quarter
           turn), use the first and face the same way as them; if not, use the second and face the opposite way (0x8000
           is half a turn). */
        or_primary_motion_track_flags_82(o);
        if (Char_IsInFrontOf(o, t, 0)) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + CHAR_KIND(o) * 0x18);
            o->rot[1] = t->rot[1];
        } else {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 1) * 8);
            o->rot[1] = t->rot[1] + 0x8000;
        }
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
        /* the hit effect on a random part of the body */
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    case 1:
        /* Piece 1: play the stagger to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: start the drop animation (the third in the table). The -30 is the blend time. */
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -30.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 2) * 8);
        break;
    case 3:
        /* Piece 3: play the drop. While the animation's marked frame is on (event bit 0x10), the animation itself stops
           moving the character and it is pushed down instead: 52 units spread over 15 frames (30 at 60 frames a
           second). */
        if (V(o)->motionEvents & 0x10) {
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            d = gOptionsHalfRate[0] ? 15.0f : 30.0f;
            o->pushLocal[1] = -52.0f / d;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* Finished: one second in which it cannot be hit (30 or 60 frames), then action 1 (normal), step 0x4A. */
        o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* A character is shoved by someone, staggers and falls over.

   What the player sees: the character turns to face whoever shoved it (or turns its back to them, if they are behind
   it), staggers to one side, then is knocked flat.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Who shoved it is read from its hit record.
   Out: nothing; the character itself is changed. At the end the knock-down function takes over.

   The pieces, by the number in o->act[2]:
        0  find who did it, turn, pick left or right, start the stagger animation, sound and hit effect
        1  play the stagger
        2  turn the body a quarter turn to match how it fell, and knock it down

   How the games differ: File 2 also sets movement flag 0x10 and knocks the character down with its own function
   (Char_KnockDownF2; the 1 is passed on to it). File 2 has three more copies of this step: Char_StepShovedRandomSide
   below and two in shove_copies_f2.c.

   Games: Both games.
   Versions: Japanese. */
void Char_StepShoved(DrawObjFull *o) {
    s16 side; /* which side it staggers to: 0 or 1 */
    s16 yaw; /* the direction from the character to whoever shoved it */
    u8 *t; /* whoever shoved it */
    s16 idx; /* which animation in the table */

    /* For this frame: it moves as far as its animation does (flag 8); File 2 adds flag 0x10 (not known yet). */
    o->moveFlags |= VER(8, 0x18);
    o->noHitTimer = NO_HIT_FOREVER;
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find who did it and start the stagger. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1;
        Char_SaveStart(o);
        t = Char_Get(o->hitterType, o->hitterIndex);
        /* Nobody there any more: give up and stand normally, action 1, with the standing animation. */
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        /* Pick the side. Start from the hit record: side 1 unless its "from behind" bit (0x80) is set. Then work out
           the direction to whoever shoved it. If they are in front (within a quarter turn, 16384 of 65536), the
           character turns to face them and the side is swapped; if they are behind, it turns its back to them. The
           table D_006D6E90 has two animations (one per side) for each of the two animation sets. */
        side = !(V(o)->facingFlags & 0x80);
        yaw = Geom_HeadingTo(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E90 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side; /* remember the side for piece 2 */
        break;
    case 1:
        /* Piece 1: play the stagger to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: the stagger ended a quarter turn round. Turn the character's heading by a quarter turn (0x4000) and
           turn its body's root bone back by the same amount (D_00239DD8 is minus a quarter turn in radians, D_00239CDC
           plus a quarter turn), so the picture does not jump. Then it is knocked down. */
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local, D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local, D_00239CDC);
        }
#ifdef VERSION_F2
        Char_KnockDownF2(o, 1);
#else
        Char_KnockDown(o);
#endif
        break;
    }
}

#ifdef VERSION_F2
/* The same shove as Char_StepShoved above, with two differences: the side it staggers to is picked at random, and the
   animations come from another table (D_007190E0). See Char_StepShoved for what each piece does.

   What the player sees: the character turns to or from whoever shoved it, staggers left or right and is knocked flat.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character.
   Out: nothing; the character itself is changed.

   Games: File 2 only.
   Versions: Japanese. */
void Char_StepShovedRandomSide(DrawObjFull *o) {
    s16 side; /* which side it staggers to: 0 or 1 */
    s16 yaw; /* the direction to whoever shoved it */
    u8 *t; /* whoever shoved it */
    s16 idx; /* which animation in the table */

    /* For this frame: movement flags 8 (animation moves it unscaled) and 0x10 (not known yet). */
    o->moveFlags |= VER(8, 0x18);
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find who did it and start the stagger. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(o->hitterType, o->hitterIndex);
        /* Nobody there any more: stand normally, action 1. */
        if (t == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        side = random_number(1) & 1; /* the side, at random */
        /* In front (within a quarter turn): face them and swap the side. Behind: turn its back to them. */
        yaw = Geom_HeadingTo(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007190E0 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side; /* remember the side for piece 2 */
        break;
    case 1:
        /* Piece 1: play the stagger to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: turn the heading a quarter turn and the body's root bone back by the same, then knock it down. */
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}
#endif

/* A character is knocked down by whoever hit it.

   What the player sees: the character turns to face the one who hit it (or turns its back, if they are behind), reels,
   and is knocked flat.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Who hit it is read from its hit record.
   Out: nothing; the character itself is changed. At the end the knock-down function takes over.

   How it differs from Char_StepShoved: there is no left or right side; the animation depends only on whether the hitter
   is in front or behind, and the quarter turns at the end go the other way.

   The pieces, by the number in o->act[2]:
        0  find who did it, turn, start the reeling animation, sound and hit effect
        1  play it
        2  one second of safety, turn the body a quarter turn, knock it down

   How the games differ: File 2 also sets movement flag 0x10, keeps some of the character's fields a little further on
   (so the code names them through VER, "File 1's place, File 2's place"), and knocks the character down with its own
   function.

   Games: Both games.
   Versions: Japanese. */
void Actor_StepKnockdownByHitter(DrawObjFull *o) {
    u8 *p; /* whoever hit it */
    s16 d; /* the direction from the character to them */
    s16 idx; /* which animation in the table */

    o->moveFlags |= VER(8, 0x18);
    o->noHitTimer = NO_HIT_FOREVER;
    /* If the character was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find who did it and start reeling. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        FIELD(o, u8, VER(0xD10, 0xD14)) = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        /* Nobody there any more: stand normally, action 1, with the standing animation. */
        if (p == NULL) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else {
            /* The direction to the hitter (p + 0x38 is the hitter's position). In front (within a quarter turn): face
               them, first animation of the pair. Behind: turn its back to them, second animation. The table D_006D6ED0
               has one pair for each of the two animation sets. */
            d = Geom_HeadingTo(o->pos, (f32 *)(p + 0x38));
            if (flAbs((f32)(s16)(d - o->rot[1])) < 16384.0f) {
                idx = FIELD(o, u8, VER(0xB99, 0xBB1)) * 2;
                o->rot[1] = d;
                o->act[3] = 0;
            } else {
                idx = FIELD(o, u8, VER(0xB99, 0xBB1)) * 2 + 1;
                o->rot[1] = d + 0x8000;
                o->act[3] = 1;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6ED0 + idx * 8);
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        /* Piece 1: play the reeling animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: one second in which it cannot be hit. Turn the heading a quarter turn and the body's root bone back
           by the same (D_00239CDC is a quarter turn in radians, D_00239DD8 minus that), so the picture does not jump.
           Then it is knocked down: File 1 with Char_KnockDown, File 2 with its own function. */
        o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
        if (o->act[3] == 0) {
            o->rot[1] -= 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239CDC);
        } else {
            o->rot[1] += 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239DD8);
        }
        VER(Char_KnockDown(o), Char_KnockDownF2(o, 1));
        break;
    }
}

/* A character with no health left falls down and stays lying.

   What the player sees: the character collapses (how depends on how badly hurt it was) and lies on the ground. If it is
   the player's own character there is a sound, and the game notes that this player is out.
   When the game runs it: once a frame while the character is in the dead action. Nothing happens while the character is
   hidden.
   In: o, the character.
   Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0  mark it dead (runs straight on into piece 1)
        1  start the falling animation
        2  play it
        3  start the lying animation
        4  keep the lying animation going, for good

   How the games differ: the "down" status flags are bits 0x120 in File 1 and 0x140 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Char_StepDeathFall(DrawObjFull *o) {
    f32 d; /* how many frames the fall lasts */

    /* For this frame: nothing can hit it (flag 4), and flag 0x10 (not known yet). */
    o->moveFlags |= 0x14;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            /* Piece 0: mark it dead. */
            o->act[2]++;
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->status |= VER(0x120, 0x140); /* the status flags for "down" */
            o->startingMotion = 1;
            o->hp = 0; /* no health */
            Char_SaveStart(o);
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* A player's character: tell the other players' machines that it has left its room. */
            if (o->type == ACTOR_TYPE_PLAYER) {
                announce_own_player_left_room(o->kind);
            }
        case 1:
            /* No "break" above: the game goes straight on into piece 1. Piece 1: pick the falling animation. If the
               character was already lying (animation 0x1043 or 0x1044, the two lying poses), use 0x1026 and remember
               which pose (act[3]). Otherwise choose by health state: fine or caution 0x1024, danger 0x1025, the fourth
               state 0x1026. */
            o->act[2]++;
            or_primary_motion_track_flags_82(o);
            switch (o->motion) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (o->condition) {
                case CONDITION_FINE:
                case CONDITION_CAUTION:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case CONDITION_DANGER:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
            /* Tilt it from upright (0) to flat on the ground (1) evenly over the animation's length (half as many
               frames at 30 frames a second). */
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            if (gOptionsHalfRate[0] != 0) {
                d = V(o)->motionLength / 2.0f;
            } else {
                d = V(o)->motionLength;
            }
            o->tiltStep = 1.0f / d;
            break;
        case 2:
            /* Piece 2: play the fall to its end. */
            if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
                o->act[2]++;
            }
            break;
        case 3:
            /* Piece 3: lower the head to the ground, start the lying animation that matches (0x1043 or 0x1044). If this
               is the character played on this machine: note that our character is out (the game then fades and ends the
               scenario) and play its sound 0. */
            o->act[2]++;
            set_head_node_height_by_mode(o, 0);
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, o->act[3] ? 0x1044 : 0x1043, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            if (is_locally_controlled_actor(o) == 1) {
                gGame.ownCharOut = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 4:
            /* Piece 4: keep the lying animation going. */
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        }
    }
}

/* A player's character dies as if struck from behind.

   What the player sees: the character is thrown forwards and dies, though nothing visible hit it.
   When the game runs it: once a frame while the character is in this step of the dead action.
   In: o, the character.
   Out: nothing; the character itself is changed.

   How it works: the first call fills in a made-up hit record (nobody hit it, strongest hit, direction straight out
   behind it) and from then on Char_StepStruck plays the same animations as for a real hit.

   Games: File 1 only.
   Versions: Japanese. */
void Player_DieAsIfHitFromBehind(DrawObjFull *o) {
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            /* Piece 0: mark it dead and make up the hit. */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->status |= 0x120; /* the status flags for "down" */
            o->startingMotion = 1;
            Char_SaveStart(o);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* A player's character: tell the other machines it has left its room. The one played on this machine: note
               that our character is out, and play its sound 0. */
            if (o->type == ACTOR_TYPE_PLAYER) {
                announce_own_player_left_room(o->kind);
            }
            if (is_locally_controlled_actor(o) == 1) {
                gGame.ownCharOut = 1;
                request_class0_actor_sound(o, 0);
            }
            /* The made-up hit: nobody did it (0xFF is "none"), strongest strength (2), reaction 0xB, and a direction
               that is "one step forward" turned by the character's heading plus half a turn. Angles run 0 to 65535 for
               a full turn; D_00239D30 is two pi, which makes radians of them. */
            o->hitterType = 0xFF;
            o->hitterIndex = 0xFF;
            o->hitterOwnerType = 0xFF;
            o->hitterOwnerIndex = 0xFF;
            o->hitStrength = 2;
            o->hitMotion = 0xB;
            o->hitDir[0] = 0.0f;
            o->hitDir[1] = 0.0f;
            o->hitDir[2] = 1.0f;
            flvecRotY(o->hitDir, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + 0x8000) / 65536.0f);
            break;
        case 0xFF:
            /* After the struck animations have set act[2] to 0xFF: just keep the last animation going. */
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        }
        /* Until then Char_StepStruck does the work (it also moves act[2] on). */
        if (o->act[2] != 0xFF) {
            Char_StepStruck(o);
        }
        /* Whatever Char_StepStruck set, it stays "dying" and "down". */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x120;
    }
}
