/* BOTH GAMES | game > enemies > licker > licker_look_around.c */
/* Licker (type 0): action 1, the idle step in which it looks around (Licker_LookAroundStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "alpha_hunter_actions.h"

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#endif

/* The member of an actor that object.h does not name yet: the alignment mode at 0xBA3. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 posture;
} ModeView;


void Licker_SetMotion(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void Licker_PickIdleStep(DrawObjFull *o, s32 a);
s32 Enemy_PickTarget(DrawObjFull *t, s32 range);
void Licker_LeaveRestingPoseStep(DrawObjFull *t);
/* Code note: declared here with no parameter list so this file may pass it a DrawObjFull while reactions.c defines it
   with a Person; the original code is rebuilt the same. */
void Licker_StepRandomHeadTrack();

void Licker_ClearLookHistory(Actor *o);
void Licker_ReactToTarget(DrawObjFull *o);
void Licker_StepRandomHeadTrack(Person *o, s32 mode);

/* Action 1 (moving about), step 2: the licker stands still and turns its head to look around. It runs every frame of
   the step; you see it idle and glance about. It plays its idle motion (2; 3 on the ceiling) a number of times
   (timer1, set when the step starts). Its first look comes after half a second to a second, then a new look every
   one to two seconds. When someone interests it enough (250 interest) it goes for them; when the plays are used up it
   picks another idle step. Pieces 10 and 11 first stand it up from its resting crouch (Licker_LeaveRestingPoseStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_LookAroundStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch (((ModeView *)o)->posture) {
        case 0:
            Licker_SetMotion(o, 2, 0.0f);
            break;
        case 1:
            Licker_SetMotion(o, 2, 0.0f);
            break;
        case 2:
            Licker_SetMotion(o, 3, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Licker_ClearLookHistory(&o->actor);
        o->timer0 = (random_number(1) % 30 + 0x1E) / gFrameStep; /* first look: 30 to 59 60ths of a second */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            if (--o->timer1 <= 0) {
                Licker_PickIdleStep(o, 2);
                Licker_ClearLookHistory(&o->actor);
                break;
            }
            /* On the last play: turn the head back to the middle (head command 2) and start no more looks (timer0 at
               its largest, 0x7FFF). */
            if (o->timer1 == 1) {
                Licker_StepRandomHeadTrack(&o->person, 2);
                o->timer0 = 0x7FFF;
            }
        } else if (Enemy_PickTarget(o, 0xFA) != 0) { /* someone holds at least 250 interest */
            Licker_ReactToTarget(o);
            Licker_StepRandomHeadTrack(&o->person, 2);
            break;
        }
        /* Time for a new look (head command 1), then wait one to two seconds (60 to 119 60ths); else the head goes
           on with what it was doing (command 0). */
        if (--o->timer0 < 0) {
            o->timer0 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            Licker_StepRandomHeadTrack(&o->person, 1);
        } else {
            Licker_StepRandomHeadTrack(&o->person, 0);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
