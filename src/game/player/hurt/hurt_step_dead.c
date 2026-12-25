/* BOTH GAMES | game > player > hurt > hurt_step_dead.c */
/* Characters hurt and dying: step 4 of the "dead" action, and five steps of the "hurt" action in which a character
   reacts to being hit by another person.

   See hurt.c for how actions, steps and pieces work. In the hurt steps here, "whoever hit it" is looked up from the
   character's hit record: hitterType and hitterIndex name who did it, hitterOwnerType and hitterOwnerIndex name a
   second person tied to the hit.

   How the games differ: where File 2 differs, the function says how.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "caterpillar.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_effects_decls.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_step_dead_decls.h"
#include "enums/actor_type.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Dead action, step 4: the character is dead and its animation simply plays on.

   What the player sees: the character stays in whatever animation it was in as it dies; it no longer moves from the
   spot. The local player's character plays the first sound of its own sound set, and the game notes that this player
   is out.
   When the game runs it: once a frame while the character is in action 4, step 4.
   In: o, the character. Out: nothing; the character itself is changed.

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the "down" status flags are 0x120 in File 1 and 0x140 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Char_StepDead(DrawObjFull *o) {
    /* Every frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and flag 0x10 (not known yet); and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: mark it dead ("dying" for others to see, the "down" status flags, no health); its animation must not
           move it. */
        o->act[2]++;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= VER(0x120, 0x140);
        o->startingMotion = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* A player's character: tell the other machines it has left its room. */
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        /* The character played on this machine: note that our character is out, and play the first sound of its own
           sound set. */
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        Actor_ClearTrackRestartMarks(&o->actor); /* the animation's loops will not restart */
    case 1:
        /* Piece 0 runs straight on into piece 1 in the same frame. Piece 1 runs every frame from now on: play the
           animation, and throw away the movement it asks for. */
        Actor_AdvanceMotionTracks(o, 1.0f);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* A step of the hurt action in which the character cries out, plays one fixed animation and goes on to step 0x81 of
   the normal action. Which animation that is (what the player sees it do) is not known yet; its name is an older
   guess.

   When the game runs it: once a frame while the character is in step 0x14 of the hurt action (action 3).
   In: o, the character. Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]: 0 the cry, 1 get ready, 2 start the animation (0, 1 and 2 run straight on
   into each other), 3 play it, 4 go on to action 1, step 0x81.

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 keeps the status flag set here in another bit, and tells the other players' machines at
   the end.

   Games: Both games.
   Versions: Japanese. */
void Char_StepCryAndPlayMotion(DrawObjFull *o) {
    /* Every frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and flag 0x10; and it can never be hit. It also sets one status flag (File 1 keeps it in bit 0x800000,
       File 2 in bit 0x2000) and one of its own flags (0x40). What these three flags do is not known yet. */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_random_actor_sound_variant(o); /* one of two sounds, at random */
    case 1:
        /* No "break": straight on into piece 1. What others see it doing is 0x27 (not named yet); its animation must
           not move it. */
        o->act[2]++;
        o->motionKind = 0x27;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 2:
        /* No "break": straight on into piece 2. Start the animation named in a small table of animation numbers,
           blended in over 10 frames (a third of a second). */
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5818);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        /* Piece 3: play it to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        /* Piece 4: action 1 (normal), step 0x81. */
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        Char_SendUpdate(o, 1); /* File 2 only: tell the other players' machines */
#endif
        break;
    }
}

/* Hurt step: hit by another person, the character turns its back to them and flinches.

   What the player sees: the character spins away from whoever hit it and staggers, with a sound and a hit effect. Then
   it goes on to step 0x4A of the normal action. If the one who hit it is no longer there, it just stands.
   When the game runs it: once a frame while the character is in step 0x43 of the hurt action (action 3).
   In: o, the character. Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0     find who did it, turn away, start the flinch
        1     play it
        0xFF  finished: one second of safety, then action 1, step 0x4A
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_StepHitTurnAway(DrawObjFull *o) {
    DrawObjFull *p; /* whoever hit it */

    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: show others it is being knocked about, and find whoever hit it. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1;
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
            /* Face directly away from them (the direction to them plus half a turn), and start the flinch for this
               character's animation set (a table of flinch animations, one for each set). A sound, one of two at
               random, and a hit effect on a random part of the body. */
            o->rot[1] = (s16)Geom_HeadingTo(o->pos, p->pos) + 0x8000;
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E30 + (u8)o->motionGroup * 8);
            request_random_actor_sound_variant(o);
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the flinch to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* Finished: one second in which it cannot be hit (30 or 60 frames), then action 1, step 0x4A. */
        o->noHitTimer = gOptions.halfRate ? 30U : 60U;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        or_primary_motion_track_flags_82(o);
        break;
    }
}

/* Hurt step: hit by another person, the character reels and dies.

   What the player sees: the character turns to face whoever hit it (or turns its back, if they are behind it), reels,
   drops what it holds and is dead.
   When it runs: once a frame while the character is in step 0x45 of the hurt action (action 3).
   In: o, the character. Out: nothing; at the end it is in the dead action.

   The pieces, by the number in o->act[2]:
        0  find who did it, turn, start the reeling animation
        1  play it
        2  die: no health, drop everything, dead action
   Name: worked out from what it does.
   Code note: both branches pick the animation first and then turn the character; the half turn stays a plain
   "+ 0x8000" (half of 0x10000, one full turn), as the original has it.

   How the games differ: File 2 sets all five movement flags (walls do not stop it, it keeps its floor, nothing can hit
   it, it moves as far as its animation does, flag 0x10) (File 1 only flag 8), uses other bits for the "down" status
   flags, sets one more status flag (0x400000), and dies in step 8 of the dead action where File 1 uses step 4.

   Games: Both games.
   Versions: Japanese. */
void Actor_StepHitThenDie(DrawObjFull *o) {
    DrawObjFull *p; /* whoever hit it */
    s16 yaw; /* the direction to them */
    s16 idx; /* which animation in the table */

    o->moveFlags |= VER(8, 0x1F);
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: show others it is being knocked about, and find whoever hit it. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        /* Nobody there any more: stand normally. */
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
            /* In front (within a quarter turn, 16384 of 65536): face them, first animation of the pair. Behind: turn
               its back to them, second animation. A table of reeling animations holds one pair for each of the two
               animation sets. */
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E40 + idx * 8);
            request_random_actor_sound_variant(o);
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play the reeling animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: dead. The "down" status flags, no health, everything dropped, "dying" for others to see, and the
           dead action at step 4 (File 2: step 8). Tell the other players' machines; the animation must not move it. */
        o->status |= VER(0x120, 0x140);
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = VER(4, 8);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->status |= 0x400000;
#endif
        Char_SendUpdate(o, 1);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}

/* Hurt step: the character reacts to the second person named in its hit record (the hitter's "owner"), then stands up
   again.

   What the player sees: the character turns to face that person (or turns its back, if they are behind), reels, and is
   back on its feet.
   When it runs: once a frame while the character is in step 0x44 of the hurt action (action 3).
   In: o, the character. Out: nothing; at the end it stands, in the normal action.

   How it differs from Actor_StepHitThenDie above: it looks up the second person (hitterOwnerType and
   hitterOwnerIndex), uses another table of animations (three for each animation set; the second and third are used),
   and the character does not die.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_StepHitByOwner(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find the person; with nobody there, stand normally. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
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
            /* In front: face them, second animation of the three. Behind: turn its back, third animation. */
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 3 + 1;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 3 + 2;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E00 + idx * 8);
            request_random_actor_sound_variant(o);
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play it to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: back to action 1 (normal), standing, with the standing animation. */
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Hurt step: the same as Actor_StepHitThenDie above, with the animations of another table. File 1's only, so it sets
   only the movement flag "its animation moves it its own distance" (8) and dies in step 4 of the dead action.

   When it runs: once a frame while the character is in hurt step 0x48 (Char_RunActionThree).
   In: o, the character. Out: nothing; at the end it is in the dead action.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_StepHitThenDieB(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: find who did it; with nobody there, stand normally. */
        o->act[2]++;
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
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
            /* In front: face them, first animation. Behind: turn its back, second animation. */
            yaw = Geom_HeadingTo(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->rot[1] = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->rot[1] = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6EB0 + idx * 8);
            request_random_actor_sound_variant(o);
            Effect_HitOnRandomBodyPart(o);
        }
        break;
    case 1:
        /* Piece 1: play it to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        /* Piece 2: dead: status, no health, everything dropped, dead action at step 4, the others told. */
        o->status |= 0x120;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_SendUpdate(o, 1);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
}
