/* BOTH GAMES | game > effects > effect_scattered_fragment_and_owner_joint.c */
/* Effects: a scattered fragment's flight, and an effect that sits on a joint of the character it follows.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "tentacle_tip.h"
#include "effect_parts.h"
#include "game_effects_decls.h"

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#endif

/* The scattering pose work's fields beyond the object: spin, acceleration and scale. */
typedef struct {
    u8 pad0[0x98];
    s16 spin[3];        /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x214 - 0xD8];
    f32 scale;          /* 0x214 */
} ScatterStepView;
extern u8 Effect_DrawQueuedPart[];
void build_matrix_from_rotation_and_position(DrawObjFull *o);
s32 Grid_FirstTriangleHit(const f32 *from, const f32 *to, f32 *hit, f32 *normal,
                                                                s32 a, s32 b, s32 *kind);

/* Moves a scattered fragment (a flying chip or spark) one frame: it spins, moves by its speed and speeds up. When
   its life (frames, 30 a second) runs out it shrinks a little each frame, and it ends when it has shrunk away or its
   path hits the room. It is step 1 of its effect's step table (jtbl_006D5BD8, after Effect_InitSpinningParticle).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateScatteredFragment(DrawObjFull *o) {
    ScatterStepView *v = (ScatterStepView *)o;
    f32 hit[3];
    f32 normal[3];
    s32 kind;

    o->unk90 += v->spin[0];
    o->unk92 += v->spin[1];
    o->unk94 += v->spin[2];
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    o->pos[0] += o->vel[0];
    o->pos[1] += o->vel[1];
    o->pos[2] += o->vel[2];
    o->vel[0] += v->accel[0];
    o->vel[1] += v->accel[1];
    o->vel[2] += v->accel[2];
    if (--o->timer0 < 0) {
        v->scale -= o->moveScale;
        if (v->scale < 0.0f) {
            v->scale = 0.0f;
            o->act[0] = 2;
            o->visible = 0; /* not drawn */
        }
    }
    build_matrix_from_rotation_and_position(o);
    if (
        Grid_FirstTriangleHit(o->prevPos, o->pos, hit, normal, 0, 0,
                                                                    &kind) != 0) {
        o->act[0] = 2;
        o->visible = 0; /* not drawn */
    }
}

#ifdef VERSION_F2
/* Runs the owner-joint effect's current step from its step table (jtbl_0071A330: Effect_PlaceOnOwnerJoint,
   Effect_UpdateParts, then the end step). Effect_StartOwnerEffect sets it as the effect's update.
   Games: File 2 only.
   Versions: Japanese. */
void func_005BD7D0(Obj250L *e) {
    jtbl_0071A330[e->act[0]](e);
}
#endif

/* The first step of an effect that sits on a joint of the character it follows: it puts the effect on joint unk4 of
   the character's model, offset by the table's offset turned the way the character faces (for kind 1, 10 game units
   behind and turned half a turn), at the character's height plus a lift, then runs the parts' update. It is step 0
   of the owner-joint effect's step table (jtbl_006D81B8, Effect_RunOwnerEffectStep).
   Name: worked out from what it does.
   How the games differ: File 1 shows it when the room allows (Effect_ShowIfRoomAllows) and lifts it by the height
   that gives; File 2 shows it at once, 10 game units up.
   Games: Both games.
   Versions: Japanese. */
void Effect_PlaceOnOwnerJoint(Obj250L *e) {
#ifdef VERSION_F2
    Vec3 offset = D_0071A340;
#else
    Vec3 offset = D_006D81C8;
#endif
#ifndef VERSION_F2
    f32 height;
#endif
    DrawObjFull *parent;
    u8 *joints;

#ifdef VERSION_F2
    e->visible = 1; /* drawn */
    e->act[0] = 1;
#else
    height = Effect_ShowIfRoomAllows(e);
#endif
    if (e->unk5 == 1) {
        e->unk23E = 2;
        e->unk92 = -0x8000;
        offset.z = -10.0f;
    }
    parent = e->target;
    joints = (u8 *)parent->model + 0x820;
    flmatInit(e->mtxCopy.m[0]);
    Mtx_RotAngles(0, parent->unk92, 0, &e->mtxCopy);
    Vec3_RotateAroundY(&offset.x, parent->unk92);
    e->mtxCopy.m[3][0] = offset.x + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][0];
#ifdef VERSION_F2
    e->mtxCopy.m[3][1] = 10.0f + parent->pos[1];
#else
    e->mtxCopy.m[3][1] = parent->pos[1] + height;
#endif
    e->mtxCopy.m[3][2] = offset.z + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][2];
    e->mtx = &e->mtxCopy;
    e->draw = Effect_DrawQueuedPart;
    Effect_UpdateParts(e);
}
