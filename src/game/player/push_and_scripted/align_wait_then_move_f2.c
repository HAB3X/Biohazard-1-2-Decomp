/* FILE 2 ONLY | game > player > push and scripted > align_wait_then_move_f2.c */
/* Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands. */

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
#include "align_wait_then_move_f2_decls.h"

/* Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands.
   File 2 blends motion 0x2051 in from 16 frames back for character type 2 and 8 for the others.
   File 2 only. */
void Char_AlignWaitThenMoveF2(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->motionKind = 0x40;
        }
        break;
    case 2:
        o->motionKind = 0x40;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->timer0 = o->unkAEA;
        if (o->timer0 == 0) {
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotion(o, 0x2051, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    case 4:
        Char_StepWalk(o);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    }
}
