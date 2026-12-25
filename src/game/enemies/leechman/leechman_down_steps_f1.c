/* FILE 1 ONLY | game > enemies > leechman > leechman_down_steps_f1.c */
/* The Leech Man (enemy type 27), File 1: what it does while it is down, and while it hides.

   How to read it: act[0] is the enemy's action (4 is "down", 5 is "hidden", 1 is "standing about"), act[1] the step of
   that action, and act[2] how far through the step it is. The game calls the step's function once a frame. In every
   step here the Leech Man cannot be hit (moveFlags 4, set again each frame).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "enemy_ai.h"
#include "enemy_update.h"
s32 get_first_room_owner(s32 room);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_PlayMotion(Thing *t, s32 motion, f32 start);
s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Down, step 5: after lying turned one way, the Leech Man plays its turned-over animation (0x21) to its end and goes
   back to the first "down" step.

   What the player sees: the Leech Man lying on the ground finishes its quarter-turn roll (step 4 started it).
   When the game runs it: once a frame while it is in action 4, step 5.
   In: o, the Leech Man. Out: nothing; it is changed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_PlayTurnedMotionStep(Thing *o) {
    o->moveFlags |= 4; /* it cannot be hit this frame */
    switch (o->act[2]) {
    case 0:
        /* First call: start animation 0x21 from its first frame. */
        o->act[2]++;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        break;
    case 1:
        /* After that: move the animation on by one frame. A result above 0 says it has ended: back to action 4, step 0.
           */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Leechman_StartAction(o, 4, 0);
        }
        break;
    }
}

/* Down, step 7: the same as Leechman_PlayTurnedMotionStep above, for the other direction (animation 0x22).

   What the player sees: the Leech Man lying on the ground finishes its roll the other way (step 6 started it).
   In: o, the Leech Man. Out: nothing; it is changed.

   When the game runs it: once a frame while the Leech Man is in action 4, step 7, after
   Leechman_HoldTurnedOtherWayStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_PlayTurnedOtherWayMotionStep(Thing *o) {
    o->moveFlags |= 4; /* it cannot be hit this frame */
    switch (o->act[2]) {
    case 0:
        /* First call: start animation 0x22. */
        o->act[2]++;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        break;
    case 1:
        /* After that: play it; when it ends, back to action 4, step 0. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Leechman_StartAction(o, 4, 0);
        }
        break;
    }
}

/* Down, step 1: the Leech Man gets back up.

   What the player sees: a Leech Man that was knocked down, or seemed dead, stands up again. If it had no health left it
   is back at full health.
   When the game runs it: once a frame while it is in action 4, step 1.
   In: o, the Leech Man. Out: nothing; it is changed. At the end it is standing about (action 1, step 0).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GetUpStep(Thing *o) {
    o->moveFlags |= 4; /* it cannot be hit this frame */
    switch (o->act[2]) {
    case 0:
        /* First call: start the get-up animation (0x1E). */
        o->act[2]++;
        Leechman_PlayMotion(o, 0x1E, 0.0f);
        gEnemySetTimer[o->set] = 0xFF; /* its set's timer stops (0xFF is "off"): it is no longer counting while down */
        /* No health left: full health again. */
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0; /* the count of hits towards the next knock-down starts again */
        gEnemySets[o->set].dead = 0; /* its group is no longer marked dead */
        break;
    case 1:
        /* After that: play the animation. When it ends, start action 1, step 0 (standing idle) at piece 10, which
           first plays the short motion that leads into standing. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Leechman_StartAction(o, 1, 0);
            o->act[2] = 10;
        }
        break;
    }
}

/* Down, step 3: the Leech Man gets back up after lying still. The same as Leechman_GetUpStep above, with the other
   get-up animation (0x1D).

   What the player sees: a Leech Man that lay still stands up again, at full health if it had none.
   In: o, the Leech Man. Out: nothing; it is changed.

   When the game runs it: once a frame while the Leech Man is in action 4, step 3, after Leechman_LieStillStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GetUpAfterLieStillStep(Thing *o) {
    o->moveFlags |= 4; /* it cannot be hit this frame */
    switch (o->act[2]) {
    case 0:
        /* First call: start the get-up animation, stop its set's timer (0xFF is "off"), refill its health if it had
           none, clear the knock-down count and the set's "dead" mark. */
        o->act[2]++;
        Leechman_PlayMotion(o, 0x1D, 0.0f);
        gEnemySetTimer[o->set] = 0xFF;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        o->knockDown = 0;
        gEnemySets[o->set].dead = 0;
        break;
    case 1:
        /* After that: play the animation; when it ends, action 1, step 0, at piece 10. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Leechman_StartAction(o, 1, 0);
            o->act[2] = 10;
        }
        break;
    }
}

/* Down, step 4: the Leech Man turns a quarter turn where it lies and holds still for a while.

   What the player sees: the Leech Man on the ground swings round a quarter turn and stays frozen in that pose, then
   goes on to finish the move (step 5).
   When the game runs it: once a frame while it is in action 4, step 4.
   In: o, the Leech Man. Out: nothing; it is changed.

   How long it lies: its enemy set's reaction time (Enemy_StartReactionTimer).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_HoldTurnedStep(Thing *o) {
    s16 t; /* the wait, one less */

    /* For this frame: players' aim skips it (1), computer partners ignore it (0x200), and it cannot be hit. */
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        /* First call: turn a quarter turn (0x4000 of the 0x10000 in a full turn), start animation 0x21, forget who it
           was after, and start its wait. */
        o->act[2]++;
        o->rot[1] += 0x4000;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        Enemy_ForgetTargets(o);
        Enemy_StartReactionTimer(o);
        break;
    case 1:
        /* After that: count the wait down; when it is over, go to step 5. The animation is moved on by 0 frames, so it
           stays on its first frame. */
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Leechman_StartAction(o, 4, 5);
        }
        Actor_AdvanceMotionTracks(o, 0.0f);
        break;
    case 5:
        /* Piece 5: Leechman_Init starts here when a room loads with the Leech Man lying down. Start the animation
           again and wait as before. */
        o->act[2] = 1;
        Leechman_PlayMotion(o, 0x21, 0.0f);
        break;
    }
}

/* Down, step 6: the same as Leechman_HoldTurnedStep above, turning the other way (animation 0x22), and going on to step
   7.

   In: o, the Leech Man. Out: nothing; it is changed.

   When the game runs it: once a frame while the Leech Man is in action 4, step 6. How long it lies: its enemy set's
   reaction time (Enemy_StartReactionTimer).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_HoldTurnedOtherWayStep(Thing *o) {
    s16 t; /* the wait, one less */

    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        /* First call: turn a quarter turn the other way, start animation 0x22, forget its target, start the wait. */
        o->act[2]++;
        o->rot[1] -= 0x4000;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        Enemy_ForgetTargets(o);
        Enemy_StartReactionTimer(o);
        break;
    case 1:
        /* After that: count the wait down, holding the first frame; then step 7. */
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            Leechman_StartAction(o, 4, 7);
        }
        Actor_AdvanceMotionTracks(o, 0.0f);
        break;
    case 5:
        /* Piece 5: as in Leechman_HoldTurnedStep (a room loads with it lying down). Start the animation again. */
        o->act[2] = 1;
        Leechman_PlayMotion(o, 0x22, 0.0f);
        break;
    }
}

/* Hidden, step 2: the Leech Man waits out of sight until it is let out.

   What the player sees: nothing, until the game lets this Leech Man out; then it appears (step 3).
   When the game runs it: once a frame while it is in action 5, step 2.
   In: o, the Leech Man. Out: nothing; it is changed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_WaitToEmergeStep(Thing *o) {
    /* For this frame: walls do not stop it (1), it cannot be hit (4), and it is not scaled to its size (8). It stays
       where it is: its animation does not move it (skipRootMotion). */
    o->moveFlags |= 0xD;
    o->skipRootMotion = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0; /* first call: not drawn */
        break;
    case 1:
        /* After that: only the machine of the first player in this room decides (online, one machine runs each room).
           When its set is marked "released" (a waiting enemy may start; what releases the Leech Man is not known
           yet): note that it is in hidden step 3 (the note, unkC2B, is the step plus 1, so 4) in the Leech Man and
           in its set, tell the other players' machines (message 0x32 carries the note), and go to step 3 to come
           out. */
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 4;
                gEnemySets[o->set].hiddenStep = 4;
                Enemy_SendChangedMessage(o, 0x32);
                Leechman_StartAction(o, 5, 3);
            }
        }
        break;
    }
}
