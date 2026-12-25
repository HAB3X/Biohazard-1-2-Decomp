/* FILE 1 ONLY | game > enemies > alpha hunter > alpha_hunter_step_door_f1.c */
/* The alpha hunter, File 1: coming into a room through a door.

   Games: File 1 only.
   Versions: Japanese. */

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


/* Action 7, step 0: the alpha hunter stands at its door and comes in when the door allows.

   What the player sees: the hunter comes through an open door at once; waits at a door that is opening; or, at a shut
   door, plays animation 0x12 until it opens.
   When the game runs it: once a frame while the hunter is in action 7, step 0.
   In: t, the hunter. The room's record says which door. Out: nothing; once inside it starts idling or roaming.

   The pieces, by the number in act[2]:
        0  stand at the door and look at what it asks for (a number the room's door zone gives). 7: come in (piece
           1). 26 or 41 (0x1A, 0x29), a door with a switch, by the switch's state (Switch_GetStatus): 1 or 6 come in,
           5 wait (piece 2), 4 the door's own opening (piece 3), any other the shut door (piece 4). 1 to 6, 39 or 40
           (0x27, 0x28): the shut door (piece 4). 0 or nothing asked: stand and look again next frame. What each number
           stands for in the game is not known yet beyond what it leads to here
        1  come in: animation 1 (walking) for 30 frames (1 second); then idle or roam
        2  wait until the switch's state changes
        3  the door's own opening runs for 30 frames (1 second); then come in
        4  at the shut door (animation 0x12, taking part in hits and collision): ask again each frame; when it opens,
           on to piece 5
        5  let the animation end; then stand 30 frames (1 second, piece 6) and come in

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_StepDoor(Thing *t) {
    AlphaHunterDoorView *v = (AlphaHunterDoorView *)t;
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
