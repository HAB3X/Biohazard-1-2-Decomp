/* FILE 1 ONLY | game > not sorted yet > integrate_type7_local_displacement_apply_two_f1.c */
/* One function of File 1: Effect_UpdateLocalFlight. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "game.h"
#include "item.h"
#include "model.h"
#include "motionm.h"
#include "integrate_type7_local_displacement_apply_two_f1_decls.h"
#include "enums/actor_type.h"


/* match: (his file gives no note for these settings) */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Steps a kind-7 flying effect started by Effect_StartLocalFlight: integrates its local offset and velocity, tests
   wall and floor segment hits to bounce or settle, plays throttled impact sounds on its owner, and frees it once its
   timer expires.
   match: level 4 size optimization shares the translation vector's y and z addresses across both segment tests, and
   the f32 casts preserve the offset additions' load order.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateLocalFlight(void *arg) {
    FlightFx7 *p = (FlightFx7 *)arg;
    u8 triKind;
    s32 wallKind;
    Vec3 trans;
    f32 wallNormal[3];
    f32 to1[3];
    f32 from1[3];
    f32 triNormal[3];
    Vec3 to2;
    f32 from2[3];
    s32 hit;
    DrawObjFull *target;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->unk1F8 = *(s32 *)(p->unk1F4 + 0x18);
        p->timer0 = 0x2D;
        p->timer1 = 0;
        p->unk33 = 0;
        p->pos[0] = D_006D5AB0[p->unk4][0];
        p->pos[1] = D_006D5AB0[p->unk4][1];
        p->pos[2] = D_006D5AB0[p->unk4][2];
        p->prevPos[0] = p->prevPos[1] = p->prevPos[2] = 0.0f;
        p->off.x = p->off.y = p->off.z = 0.0f;
        p->scale[0] = p->scale[1] = p->scale[2] = 1.0f;
        p->rot[0] = p->rot[1] = p->rot[2] = 0;
        p->rgba[0] = p->rgba[1] = p->rgba[2] = 1.0f;
        p->rgba[3] = 1.0f;
        p->vel[0] = 2.0f;
        p->acc[0] = 0.0f;
        p->vel[1] = 3.0f;
        p->acc[1] = -0.5f;
        p->vel[2] = 0.0f;
        p->acc[2] = 0.0f;
        if (p->id == 0x14) {
            p->vel[0] *= 3.0f;
        }
        if (p->id == 0x16) {
            p->vel[0] *= 2.0f;
        }
        /* fall through */
    case 1:
        if (--p->timer0 < 0) {
            p->state++;
            break;
        }
        if (p->timer1 != 0) {
            p->timer1--;
            if (p->timer1 < 0) {
                p->timer1 = 0;
            }
        }
        p->off.x = (f32)(p->off.x + p->vel[0]);
        p->vel[0] += p->acc[0];
        p->off.y = (f32)(p->off.y + p->vel[1]);
        p->vel[1] += p->acc[1];
        *(Vec3 *)p->prevPos = *(Vec3 *)p->pos;
        flvecApplyMat33(p->pos, &p->off.x, (f32 *)&p->mtxCopy);
        p->rot[0] += 0x2000;
        hit = 0;
        flmatGetTrans(&trans.x, (f32 *)&p->mtxCopy);
        to1[0] = p->pos[0] + trans.x;
        to1[1] = p->pos[1] + trans.y;
        to1[2] = p->pos[2] + trans.z;
        from1[0] = p->prevPos[0] + trans.x;
        from1[1] = p->prevPos[1] + trans.y;
        from1[2] = p->prevPos[2] + trans.z;
        if (Grid_ShortenSegment(from1, to1, &trans.x, wallNormal, 0x2FFFF, 0, &wallKind) != 0) {
            hit = 1;
            p->pos[0] = trans.x - p->pos[0];
            p->pos[1] = trans.y - p->pos[1];
            p->pos[2] = trans.z - p->pos[2];
            p->vel[0] = -p->vel[0];
        }
        flmatGetTrans(&trans.x, (f32 *)&p->mtxCopy);
        to2.x = p->pos[0] + trans.x;
        to2.y = p->pos[1] + trans.y;
        to2.z = p->pos[2] + trans.z;
        from2[0] = p->prevPos[0] + trans.x;
        from2[1] = p->prevPos[1] + trans.y;
        from2[2] = p->prevPos[2] + trans.z;
        if (Grid_FirstTriangleHit(from2, &to2.x, &trans.x, triNormal, 0, 0, &triKind) != 0) {
            if (triKind != 0x81) {
                p->pos[0] += to2.x - trans.x;
                p->pos[1] += to2.y - trans.y;
                p->pos[2] += to2.z - trans.z;
                p->vel[0] = Angle_Sin16((s16)random_number(1));
                p->acc[0] = 0.0f;
                p->vel[1] = 3.0f;
                p->acc[1] = -0.5f;
                hit = 1;
            } else {
                p->unk33 = 1;
            }
        }
        if (hit != 0 && p->timer1 == 0) {
            p->timer1 = 4;
            target = p->target;
            if (p->unk33 == 0) {
                if (target->type == ACTOR_TYPE_PLAYER) {
                    attenuate_spatial_sound_and_request(target->kind + 8, 4, target->kind, &trans.x, 1, 0, 0);
                } else {
                    request_class1_actor_sound_bank13(target, 7);
                }
            }
        }
        break;
    case 2:
        Effect_Free((Obj250L *)p);
        break;
    }
}
#pragma pop
