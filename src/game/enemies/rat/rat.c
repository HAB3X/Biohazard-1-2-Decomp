/* BOTH GAMES | game > enemies > rat > rat.c */
/* The rat (enemy type 4): it appears, then scurries about the room at random, now standing still, now running.

   Rat_Update (rat_update.c) runs the rat each frame. Its actions: 0 appear (Rat_SetUp), 1 move about
   (Rat_RunMoveAction, player_3.c), which has two steps: 0 stand still (Rat_IdleStep) and 1 run about (Rat_Wander).
   The rat alternates between the two for random times.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enemy_update.h"
#include "giant_spider_decls.h"
#include "game_player_decls.h"
#include "rat_decls.h"

/* Four numbers copied as one. */
typedef struct {
    f32 v[4];
} Quad;
extern Quad *D_0023B028; /* the rat's collision sphere: its offset (x, y, z) and its radius */

/* Action 0: the rat appears. It is shown, gets its collision sphere and starts its first idle animation (0x64); then
   it goes on to action 1 (moving about), step 0 (standing still).

   When the game runs it: once, on the rat's first frame.
   In: t, the rat. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: each game starts the animation with its own function.

   Games: Both games.
   Versions: Japanese. */
void Rat_SetUp(Thing *t) {
    Quad *p;

    t->act[0]++; /* on to action 1 next frame */
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->moveScale = 1.0f; /* it moves as far as its animations say */
    FIELD(t, s8, VER(0xC80, 0xC9C)) = 0; /* Enemy.unkC80 (written by its place, 0xC80; File 2 0xC9C): not known yet */
    /* Its collision sphere, the ball that hits and walls are tested against: copied to Enemy.postureQuat (written by
       its place, 0xC70; File 2 0xC8C), then to this frame's sphere (0x1AC) and last frame's (0x1BC). */
    p = D_0023B028;
    FIELD(t, Quad, VER(0xC70, 0xC8C)) = *p;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, VER(0xC70, 0xC8C));
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
    t->collMask = 0x20FFFF; /* what it collides with (not known in detail yet) */
    t->collMask2 = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx); /* turn its model the way it faces */
    t->act[1] = 0; /* step 0: stand still */
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    start_motion_on_all_tracks_set_two(t, 0x64, 0.0f, 0.0f);
#else
    Enemy_StartMotion(t, 0x64, 0.0f, 0.0f);
#endif
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
}

/* Action 1, step 0: the rat stands still for two to five seconds, playing its two idle animations (0x64 and 0x65)
   at random, each for one to two seconds; then it runs about (step 1).

   When the game runs it: once a frame while the rat stands still.
   In: t, the rat. Out: nothing.
   The pieces, by the number in act[2]:
        0  roll how long it stands still (timer0: 120 to 299 60ths of a second, halved by gFrameStep), then runs
           straight on into piece 1
        1  roll how long this animation plays (timer1: 60 to 119 60ths) and pick one of the two
        2  count both down: when timer0 runs out, go to step 1; when timer1 runs out, pick another animation (piece 1)
   The rolls are divided by gFrameStep (2 in normal play, where the game runs at 30 frames a second), so they are in
   60ths of a second.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rat_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->timer0 = (random_number(1) % 180 + 0x78) / gFrameStep;
        /* runs straight on into piece 1 */
    case 1:
        t->act[2] = 2;
        t->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
        Actor_KeepMotion(t, (random_number(1) & 1) + 0x64); /* idle animation 0x64 or 0x65 */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 2:
        if (--t->timer0 < 0) {
            t->act[1] = 1; /* time to run about */
            t->act[2] = 0;
        }
        if (--t->timer1 < 0) {
            t->act[2] = 1; /* time for another idle animation */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 1: the rat runs about for two to five seconds, now and then changing how fast it turns, and turning
   hard while it touches a wall; then it stands still again (step 0).

   When the game runs it: once a frame while the rat runs about.
   In: t, the rat. Out: nothing.
   The pieces, by the number in act[2]:
        0  roll how long it runs (timer0: 120 to 299 60ths of a second) and how long until its next turn (timer1: 30 to
           59 60ths), start
           its running animation (0x66) and stop turning; at a wall, turn at once
        1  each frame: when timer0 runs out, go back to step 0. When timer1 runs out, pick a new turn: at a wall a
           hard turn (0x800, about 11 degrees a frame, left or right) for half a second, else a gentle random turn
           (up to about 6 degrees a frame) for one to two seconds. timer2 is 1 while a hard turn lasts, so a wall
           does not start another one.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Rat_Wander(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer0 = (random_number(1) % 180 + 120) / gFrameStep;
        t->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
        t->timer2 = 0;
        Actor_KeepMotion(t, 0x66);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->spin[1] = 0; /* not turning */
        if (t->wallFlags) {
            t->timer1 = 0; /* at a wall: pick a turn at once */
        }
        break;
    case 1:
        if (--t->timer0 < 0) {
            t->act[1] = 0; /* time to stand still */
            t->act[2] = 0;
        }
        if (!t->timer2 && t->wallFlags) {
            t->timer1 = 0;
        }
        if (--t->timer1 < 0) {
            if (t->wallFlags) {
                t->spin[1] = random_number(1) ? 0x800 : -0x800;
                t->timer1 = 30 / gFrameStep;
                t->timer2 = 1;
            } else {
                t->spin[1] = ((random_number(1) & 0x1FF) - 0xFF) * 4;
                t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
                t->timer2 = 0;
            }
        }
        t->rot[1] += t->spin[1]; /* turn */
        /* move the animation on by one frame, at the rat's speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}
