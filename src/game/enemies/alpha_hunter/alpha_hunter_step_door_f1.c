/* FILE 1 ONLY | game > enemies > alpha hunter > alpha_hunter_step_door_f1.c */
/* Action 7, step 0: places the alpha hunter at its room door, plays the door-opening or waiting motion for that door
   kind, and enters idle or roam once inside. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "alpha_hunter.h"
#include "alpha_hunter_door_f1.h"
#include "alpha_hunter_step_door_f1_decls.h"


/* Action 7, step 0: places the alpha hunter at its room door, plays the door-opening or waiting motion for that door
   kind, and enters idle or roam once inside.
   File 1 only. */
void AlphaHunter_StepDoor(Thing *t) {
    AlphaHunterDoorView *v = (AlphaHunterDoorView *)t;
    s32 id;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        v->active1 = 1;
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        Char_StartDoorOrPose(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        if (v->doorActive != 0) {
            switch (v->doorKind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->timer1 = 30;
                AlphaHunter_ChangeMotionNoBlend(t, 1);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                break;
            case 0x1A:
            case 0x29:
                switch (Switch_GetStatus((u8)id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->timer1 = 30;
                    AlphaHunter_ChangeMotionNoBlend(t, 1);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    break;
                case 5:
                    t->act[2] = 2;
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    break;
                case 4:
                    t->act[2] = 3;
                    t->timer1 = 30;
                    Actor_StartDoorModelProgram(t, v->doorModel);
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    break;
                default:
                    t->act[2] = 4;
                    AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t);
                    v->contactFlag &= ~1;
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                Actor_SetTrackRestartMarks((DrawObjFull *)t);
                v->contactFlag &= ~1;
                break;
            }
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    case 2:
        switch (Switch_GetStatus(D_0071A054[t->set * 0x60])) {
        case 1:
        case 6:
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            break;
        case 4:
            t->act[2] = 3;
            t->timer1 = 30;
            Actor_StartDoorModelProgram(t, v->doorModel);
            AlphaHunter_ChangeMotion(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            break;
        case 5:
            break;
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        Char_StartDoorOrPose(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        status = Switch_GetStatus((u8)id);
        if (status == 1 || status == 6) {
            t->act[2]++;
            v->contactFlag |= 1;
        } else if (v->doorActive != 0) {
            switch (v->doorKind) {
            case 7:
                t->act[2]++;
                v->contactFlag |= 1;
                break;
            }
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 6:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    }
}
