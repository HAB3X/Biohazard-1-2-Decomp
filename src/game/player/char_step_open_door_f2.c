// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_step_open_door_f2.c */
/* How File 2's characters open a door from its spot. */

#include "common.h"
#include "char_step_open_door_f2.h"

/* Stands at the door's spot, plays the motion of the door, and starts the door's own movement at its frame. Then it
   stands again.
   File 2 only. */
void Char_StepOpenDoorFromSpot(DrawObjFull *o) {
    f32 m[4][4];
    Vec3 v;
    Vec3 d;
    ObjModel *mdl;
    f32 **bones;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Player_SetHealthClass(o);
        o->motionKind = 0xA;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006E78F0[o->doorAction].open, 0.0f, 0.0f);
        mdl = o->model;
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        o->rot[1] = o->standHeading;
        bones = (f32 **)&mdl->unk820;
        flCalcTransVelocity(0.0f, o->motionTracks[0].endFrame, o->moveSum, (void *)mdl->unk824);
        flmatInit(m);
        Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)m);
        flvecApplyMat33(&v, o->moveSum, m);
        o->pos[0] += v.x;
        o->pos[1] += ((f32 *)&v)[1];
        o->pos[2] += ((f32 *)&v)[2];
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        o->moveSum[0] *= -1.0f;
        o->moveSum[1] *= -1.0f;
        o->moveSum[2] *= -1.0f;
        d.x = o->moveSum[0] * (1.0f / o->scale[1]);
        d.y = o->moveSum[1] * (1.0f / o->scale[1]);
        d.z = o->moveSum[2] * (1.0f / o->scale[1]);
        bones[2][0x11C / 4] += ((f32 *)&d)[0];
        bones[2][0x120 / 4] += ((f32 *)&d)[1];
        bones[2][0x124 / 4] += ((f32 *)&d)[2];
        bones[2][0x70 / 4] += ((f32 *)&d)[0];
        bones[2][0x74 / 4] += ((f32 *)&d)[1];
        bones[2][0x78 / 4] += ((f32 *)&d)[2];
        stop_root(o);
        break;
    case 1:
        if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].at[(u8)o->motionGroup], o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        mdl = o->model;
        o->moveSum[0] = o->moveSum[0] + o->rootMove[0];
        o->moveSum[1] = (f32)o->moveSum[1] + o->rootMove[1];
        o->moveSum[2] = (f32)o->moveSum[2] + o->rootMove[2];
        d.x = o->moveSum[0] * (1.0f / o->scale[1]);
        d.y = o->moveSum[1] * (1.0f / o->scale[1]);
        d.z = o->moveSum[2] * (1.0f / o->scale[1]);
        ((f32 *)mdl->unk828)[0x11c / 4] += ((f32 *)&d)[0];
        ((f32 *)mdl->unk828)[0x120 / 4] += ((f32 *)&d)[1];
        ((f32 *)mdl->unk828)[0x124 / 4] += ((f32 *)&d)[2];
        ((f32 *)mdl->unk828)[0x70 / 4] += ((f32 *)&d)[0];
        ((f32 *)mdl->unk828)[0x74 / 4] += ((f32 *)&d)[1];
        ((f32 *)mdl->unk828)[0x78 / 4] += ((f32 *)&d)[2];
        stop_root(o);
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}
