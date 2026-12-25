/* FILE 1 ONLY | game > enemies > alpha hunter > alpha_hunter_step_linked_door_f1.c */
/* The alpha hunter, File 1: coming into a room through a door that is linked to a trigger zone.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "alpha_hunter_door_f1.h"
#include "alpha_hunter_step_linked_door_f1_decls.h"


/* Action 7, step 3: the alpha hunter comes in by a linked door.

   What the player sees: the same as AlphaHunter_StepDoor: the hunter comes through at once, waits, or stands at a shut
   door until it opens.
   When the game runs it: once a frame while the hunter is in action 7, step 3.
   In: t, the hunter. Out: nothing; once inside it starts idling or roaming.
   How it differs from AlphaHunter_StepDoor: the door's number first goes to read_zone_link_endpoint, which says what
   the number stands for in the room: a door, or another kind of entry with a place of its own. A door is used as a
   door. Another entry puts the hunter at its place and tests the room's trigger zones (parts of the room that start
   something when a character steps in) 55 game units ahead of it. While it stands at a shut door it tells the other
   players' machines (online, message 0x22) every third time its animation ends.

   The pieces are numbered as in AlphaHunter_StepDoor.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_StepLinkedDoor(Thing *t) {
    AlphaHunterDoorView *v = (AlphaHunterDoorView *)t;
    u8 bank;
    u8 outId;
    u8 unused;
    Vec3 pt;
    Vec3 rot;
    s32 id;
    s32 status;

    /* Every frame: nothing stops or hits it, and partners ignore it. */
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        v->active1 = 1;
        id = D_0071A054[t->set * 0x60];
        if (read_zone_link_endpoint(id, &bank, &outId, &unused) == 0) {
            return;
        }
        if (bank != 0) {
            Char_StartDoorOrPose(1, id, (DrawObjFull *)t);
            t->rot[1] = v->doorYaw;
            *(AlphaHunterVec3 *)t->pos = v->doorPos;
        } else {
            if (Char_FindPosePlace(
                    id, (DrawObjFull *)t, v->doorPos.v, &v->doorYaw, 0) == 0) {
                return;
            }
            t->rot[1] = v->doorYaw;
            *(AlphaHunterVec3 *)t->pos = v->doorPos;
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 55.0f;
            Actor_RotateVector(t, &pt.x, &rot.x);
            pt.x = t->pos[0] + rot.x;
            pt.y = t->pos[1] + rot.y;
            pt.z = t->pos[2] + rot.z;
            v->doorActive = 0;
            v->doorKind = 0;
            Zone_Trigger(50.0f, &pt.x, (DrawObjFull *)t, 4);
        }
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
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                break;
            case 0x1A:
            case 0x29:
                switch (Switch_GetStatus((u8)id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->timer1 = 30;
                    AlphaHunter_ChangeMotionNoBlend(t, 1);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                    break;
                case 5:
                    t->act[2] = 2;
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                    break;
                case 4:
                    t->act[2] = 3;
                    t->timer1 = 30;
                    Actor_StartDoorModelProgram(t, v->doorModel);
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                    break;
                default:
                    t->act[2] = 4;
                    AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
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
                t->timer2 = 3;
                AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                v->contactFlag &= ~1;
                break;
            }
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        case 4:
            t->act[2] = 3;
            t->timer1 = 30;
            Actor_StartDoorModelProgram(t, v->doorModel);
            AlphaHunter_ChangeMotion(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            break;
        case 5:
            break;
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer2 <= 0) {
                t->timer2 = 3;
                Enemy_SendChangedMessage(t, 0x22);
            }
        }
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        Char_StartDoorOrPose(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        status = Switch_GetStatus((u8)id);
        if (status == 1 || status == 6) {
            t->act[2]++; /* on to the next piece */
            v->contactFlag |= 1;
        } else if (v->doorActive != 0) {
            switch (v->doorKind) {
            case 7:
                t->act[2]++; /* on to the next piece */
                v->contactFlag |= 1;
                break;
            }
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    }
}
