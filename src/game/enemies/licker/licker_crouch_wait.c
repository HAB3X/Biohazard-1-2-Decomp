/* BOTH GAMES | game > enemies > licker > licker_crouch_wait.c */
/* Licker (type 0): action 1, the step in which it crouches and waits (Licker_CrouchWaitStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "alpha_hunter_actions.h"

/* File 2 names this callee by its own address. */
#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#endif

/* The alignment mode of an enemy that clings to surfaces, which object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 posture;
} CrouchAlignView;

void Licker_ChooseNextAction(DrawObjFull *o);
void Licker_SetMotion(DrawObjFull *o, s32 motion,
                                                                                     f32 start);

/* Action 1, step 13 (File 2: step 10): the licker crouches (motion 4, or 5 on the ceiling) until its wait (1 to 2
   seconds) ends, then picks its next action. After its big flinch (motion 0x21) the crouch starts at animation frame 22
   (the third input of Licker_SetMotion is the frame to start on), so it goes straight into the crouched pose.
   Piece 2 starts the crouch again from frame 22; piece 10 goes back to piece 0.
   Runs every frame it is in that step; you see it crouch, waiting.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_CrouchWaitStep(DrawObjFull *o) {
    CrouchAlignView *v = (CrouchAlignView *)o;
    f32 blend = 0.0f; /* in fact the animation frame to start on */
    s32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        if (o->motion == 0x21) {
            blend = 22.0f;
        }
        switch (v->posture) {
        case 0:
        case 1:
            Licker_SetMotion(o, 4, blend);
            break;
        case 2:
            Licker_SetMotion(o, 5, blend);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        frames = o->timer1 - 1;
        o->timer1 = frames;
        if ((s16)frames < 0) {
            Licker_ChooseNextAction(o);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        o->act[2] = 1;
        switch (v->posture) {
        case 0:
        case 1:
            Licker_SetMotion(o, 4, 22.0f);
            break;
        case 2:
            Licker_SetMotion(o, 5, 22.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}
