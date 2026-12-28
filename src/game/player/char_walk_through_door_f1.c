/* FILE 1 ONLY | game > player > char_walk_through_door_f1.c */
/* A character walking through a door and out of the room (File 1). */

#include "common.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "char_walk_through_door_f1_decls.h"
#include "enums/actor_type.h"

/* Action one, step 0x38 (going through a door on foot): walks to the door spot (opening the door for action 0x67),
   then after 30 frames (15 at half rate) walks on through it, forward (step 4) or backward (step 6) by which way it
   faces, for the door's walk-on distance. At a door it then fades out and changes rooms; elsewhere it stands.
   File 2 starts the walk with a blend of -16 or -8, by the byte at 0xBB2, and uses its own
   status bit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkThroughDoorAndLeave(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        if (o->atDoor && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= 0x10000;
        switch (o->act[1]) {
        case 0x67:
            Actor_StartDoorModelProgram(o, o->doorModel);
            break;
        }
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->timer0 = 0;
            o->motionKind = 0xA;
        }
        break;
    case 2:
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        o->act[3]++;
        o->timer0 = gOptions.halfRate ? 15 : 30;
        break;
    case 3:
        if (o->timer0 == 0) {
            if ((u16)((u16)o->rot[1] - (u16)o->standHeading + 0x4000) < 0x8000) {
                o->act[3] = 4;
            } else {
                o->act[3] = 6;
            }
            o->act[2] = 0;
            or_primary_motion_track_flags_82(o);
        } else {
            o->timer0--;
            Actor_AdvanceMotionTracks(o, 1.0f);
        }
        break;
    case 4:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 5:
        Char_StepWalk(o);
        o->motionKind = 0xA;
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~0x10000;
                STAND_AGAIN(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 6:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 7:
        actor_action_one_states_09_0a_0b(o);
        o->motionKind = 0xA;
        o->moveSum[2] += o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~0x10000;
                STAND_AGAIN(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 8:
        if (o->type == ACTOR_TYPE_NPC) {
            STAND_AGAIN(o, 10.0f);
        } else if (o->fadeTime == 0) {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}
