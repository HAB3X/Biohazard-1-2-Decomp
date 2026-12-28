// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_step_walk_through_exit_f2.c */
/* How File 2's characters walk through a way out. */

#include "common.h"
#include "char_step_walk_through_exit_f2.h"

/* Walks on through a way out, forward or backward by how it stands, for the length set before. At the end it stands
   again, or fades and goes on with its partner when it leaves the room.
   File 2 only. */
void Char_StepWalkThroughExit(DrawObjFull *o) {
    s16 want;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (o->doorAction == 0x31) {
        o->flags |= 0x4000000;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x44;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= 0x2000000;
        o->timer0 = 0;
    case 1:
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->act[3] = (u16)(s16)(o->rot[1] - o->standHeading + 0x4000) <= 0x8000 ? 2 : 4;
        break;
    case 2:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor != 0 && !((f32)o->timer0++ < D_006E78FC[o->doorAction].open)) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 3:
        want = o->standHeading;
        Angle_Ease(&o->rot[1], &o->rot[1], &want, 1.0f, 8.0f);
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        o->moveSum[2] -= o->rootMove[2];
        *(Vec3 *)o->pushWorld = *(Vec3 *)o->rootMove;
        flvecRotY(o->pushWorld, kGpTwoPi * (f32)(s32)(u16)o->standHeading / 65536.0f);
        stop_root(o);
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~0x2000000;
                stand_again(o, 10.0f);
            } else {
                o->act[3] = 6;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 4:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor != 0 && !((f32)o->timer0++ < D_006E78FC[o->doorAction].open)) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 5:
        want = o->standHeading + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &want, 1.0f, 8.0f);
        o->motionKind = 2;
        actor_action_one_states_09_0a_0b(o);
        o->motionKind = 0x44;
        o->moveSum[2] += o->rootMove[2];
        *(Vec3 *)o->pushWorld = *(Vec3 *)o->rootMove;
        o->pushWorld[2] *= -1.0f;
        flvecRotY(o->pushWorld, kGpTwoPi * (f32)(s32)(u16)o->standHeading / 65536.0f);
        stop_root(o);
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~0x2000000;
                stand_again(o, 10.0f);
            } else {
                o->act[3] = 6;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 6:
        stop_root(o);
        if (o->type == ACTOR_TYPE_NPC) {
            stand_again(o, 10.0f);
        } else if (o->fadeTime == 0) {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}
