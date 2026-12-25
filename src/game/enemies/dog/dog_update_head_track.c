/* BOTH GAMES | game > enemies > dog > dog_update_head_track.c */
/* The dog: turning its head and neck to look at something.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "vu0.h"


/* Aims the dog's head and neck for this frame.

   What the player sees: the dog looks straight ahead, at its target, or to one side, turning its head smoothly.
   When the game runs it: once a frame from the dog's steps.
   In: e, the dog; a, where to look: 0 straight ahead, 1 at the target, 2 and 3 about 34 degrees to one side or the
   other. Out: nothing. A target more than an eighth of a turn off straight ahead is not looked at: the head goes
   straight. When the kind of look changes, the time for the head to get there is set from how far it has to turn (the
   bigger of the up-down and sideways angles; half as many frames when the game runs at 30 frames a second).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_UpdateHeadTrack(Thing *e, s32 a) {
    DogHeadTrackView *t = (DogHeadTrackView *)e;
    s16 ang[4] = { 0 };
    Vec3 targetPos;
    Thing *target = t->e.target;
    s16 diff;

    if (t->e.targetAngle < -0x2000 || t->e.targetAngle > 0x2000) {
        a = 0;
    }
    switch ((s8)a) {
    case 0:
        if (t->trackActive != 0) {
            t->trackActive = 0;
            ang[0] = ang[1] = ang[2] = 0;
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                diff = flAbs(ang[0] - t->curX);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x180 + 1;
                } else {
                    t->trackTimer = diff / 0xC0 + 1;
                }
            } else {
                diff = flAbs(ang[1] - t->curY);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x200 + 1;
                } else {
                    t->trackTimer = diff / 0x100 + 1;
                }
            }
        }
        if (t->trackActive == 0) {
            ang[0] = ang[1] = ang[2] = 0;
            Dog_StepHeadTrack((Thing *)t, ang);
        }
        break;
    case 1:
        /* The angles to the target: up or down, and sideways from the way the dog faces. A dog that is tilted looks
           level. */
        if (t->e.rot[0] == 0) {
            Geom_PitchAndHeadingTo(ang, t->e.pos, target->pos);
        } else {
            targetPos = *(Vec3 *)target->pos;
            targetPos.y = t->e.pos[1];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &targetPos.x);
        }
        ang[0] = -ang[0];
        ang[1] = ang[1] - t->e.rot[1];
        ang[2] = 0;
        if (t->prevTargetSlot != t->targetSlot) {
            Dog_StraightenUpperBody((Thing *)t); /* a new target: straighten up first */
        }
        if (t->trackActive != 1) {
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                diff = flAbs(ang[0] - t->curX);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x180 + 1;
                } else {
                    t->trackTimer = diff / 0xC0 + 1;
                }
            } else {
                diff = flAbs(ang[1] - t->curY);
                if (gOptions.halfRate != 0) {
                    t->trackTimer = diff / 0x200 + 1;
                } else {
                    t->trackTimer = diff / 0x100 + 1;
                }
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    case 2:
        ang[0] = 0;
        ang[1] = 0x1800;
        ang[2] = 0;
        if (t->trackActive != 1) {
            diff = flAbs(ang[1] - t->curY);
            if (gOptions.halfRate != 0) {
                t->trackTimer = diff / 0x180 + 1;
            } else {
                t->trackTimer = diff / 0xC0 + 1;
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    case 3:
        ang[0] = 0;
        ang[1] = -0x1800;
        ang[2] = 0;
        if (t->trackActive != 1) {
            diff = flAbs(ang[1] - t->curY);
            if (gOptions.halfRate != 0) {
                t->trackTimer = diff / 0x180 + 1;
            } else {
                t->trackTimer = diff / 0xC0 + 1;
            }
        }
        t->trackActive = 1;
        Dog_StepHeadTrack((Thing *)t, ang);
        break;
    }
}
