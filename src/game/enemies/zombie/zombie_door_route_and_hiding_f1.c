/* FILE 1 ONLY | game > enemies > zombie > zombie_door_route_and_hiding_f1.c */
/* A zombie walking its route to the next door, replaying a roster action, and hiding before it returns. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "zombie_door_route_and_hiding_f1_decls.h"

/* Comes out of a door: shows itself, sends its door (mode 1, the set's door) and stands at the door's place and
   heading; then by the door's action it climbs out (0x57, then 0x58 and 0x59 and walks for the set's D_006E5650
   wait), goes through it (0x1A and 0x29: runs the door's program for 30 frames, then walks 60), walks for the set's
   wait (7), or plays motion 5 until its wait runs out, then ends the action.
   File 1 only. */
void Zombie_ComeOutOfDoor(Thing *t) {
    DoorEntryView *z = (DoorEntryView *)t;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->moveFlags = 0x1F;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        t->visible = 1;
        t->doorPending = 0;
        t->doorAction = 0;
        Char_StartDoorOrPose(1, D_0071A054[t->set].v, (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            break;
        }
        switch (t->doorAction) {
        case 0:
            return;
        case 7:
            t->act[2] = 2;
            z->cameThrough = 1;
            t->timer1 = D_006E5650[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            break;
        case 0x1A:
        case 0x29:
            t->act[2] = 3;
            z->cameThrough = 1;
            t->timer1 = 0x1E;
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 5;
            Zombie_SetMotionBlend(t, 0x57, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            break;
        }
        /* fall through: any other action plays motion 5 */
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                Enemy_SaveOldActionAndEnd(t);
                return;
            }
            Zombie_SetMotionFromFrame(t, 5, 0, 0.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = 0x3C;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x58, 0);
        }
        break;
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x59, 0);
        }
        break;
    case 7:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 2;
            t->timer1 = D_006E5650[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    }
}

/* Waits 300 frames, then hides, sends its door (mode 2, the set's door less 0x10) and moves to its standing place and
   heading; shows itself there and walks (flat, uphill or downhill by the slope under it) for the set's D_006E5650
   wait, then ends the action.
   File 1 only. */
void Zombie_HideThenReturnToStandSpot(Thing *t) {
    HiddenInclineView *z = (HiddenInclineView *)t;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (++t->timer1 >= 300) {
            t->act[2]++;
            t->visible = 0;
            Char_StartDoorOrPose(2, (u8)(D_0071A054[t->set].v - 0x10), (DrawObjFull *)t);
            t->rot[1] = t->standHeading;
            *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        t->noHitTimer = 0xFF;
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        t->timer1 = D_006E5650[D_0071A06E[t->set].v];
        break;
    case 2:
        t->moveFlags = 0xC;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->noHitTimer = 0;
            Enemy_SaveOldActionAndEnd(t);
            break;
        }
        switch (z->slopeStep) {
        case 0:
            if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            } else if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
            }
            break;
        }
        break;
    }
}
