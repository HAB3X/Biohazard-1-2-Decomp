/* BOTH GAMES | game > enemies > dog > dog_update_head_track.c */
/* Aims the dog's upper body straight ahead (0), toward its target (1), or 34 degrees left/right (2/3), sets the
   interpolation frame count when switching, and steps the neck and head bones. */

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


/* Aims the dog's upper body straight ahead (0), toward its target (1), or 34 degrees left/right (2/3), sets the
   interpolation frame count when switching, and steps the neck and head bones.
   Both games. */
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
            Dog_StraightenUpperBody((Thing *)t);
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
