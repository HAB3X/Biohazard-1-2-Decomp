/* BOTH GAMES | game > effects > effect_on_floor_81_and_heights.c */
/* Effects: the one on a floor of kind 0x81, and the heights kept for four enemies. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "character.h"
#include "item.h"
#include "effect_parts.h"
#include "gamedecl.h"

extern f32 D_0070E4C0[4];

Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given)
   becomes its velocity, with flag 4.
   File 1 only. */
void Effect_SpawnSurfaceEffectOnFloor(u8 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &p.x);
        /* @bug: the spawn returns NULL when the effect pool is full; the write below has no test. */
        if (scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Keeps the height of a thing of kind 0 to 3 in the table of recorded heights.
   Both games. */
void Effect_RecordHeight(Thing *t) {
    if (t->kind < 4) {
        D_0070E4C0[t->kind] = t->pos[1];
    }
}

#pragma push
#pragma optimization_level 3
/* Spawns scaled water-entry or wading surface effects at an actor's water height; match: built at -O3.
   Both games. */
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which) {
    Vec3 p;
    f32 s;
    Obj250L *e;

    if (o == NULL || o->active == 0 || o->visible == 0) {
        return;
    }
    switch (which) {
    case 1:
        p.x = o->unk38[0];
        p.y = s = o->waterY;
        p.z = o->unk38[2];
        Effect_GetSpawnPoint(&p.x, o, 0xFF, 0.0f, 0.0f);
        request_bank2_sound_remapped(&p.x, 0x23);
        s = (D_0070E4C0[o->kind] - s) / 100.0f;
        if (s < 1.0f) {
            s = 1.0f;
        } else if (s > 2.0f) {
            s = 2.0f;
        }
        e = Effect_SpawnSurfaceEffect(o, which, &p.x);
        if (e != NULL) {
            e->unk23E |= 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = s;
        }
        e = Effect_SpawnSurfaceEffect(o, 4, &p.x);
        if (e != NULL) {
            e->unk23E |= 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = s;
        }
        break;
    case 0x12:
        if (o->inWater == 1) {
            p.x = o->unk38[0];
            p.y = o->waterY;
            p.z = o->unk38[2];
            Effect_GetSpawnPoint(&p.x, o, 0xFF, 0.0f, 110.0f);
            Effect_SpawnSurfaceEffect(o, 3, &p.x);
            Effect_SpawnSurfaceEffect(o, 1, &p.x);
        }
        break;
    }
}
#pragma pop

/* Places an effect at a character's position, or at one of its model's joints, plus the offset turned by the
   character's heading and raised by 3.
   Both games. */
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z) {
    Vec3 off = {0};
    u8 n;

    if (x != 0.0f || z != 0.0f) {
        off.x = x;
        off.y = 0.0f;
        off.z = z;
        Vec3_RotateAroundY(&off.x, actor->unk92);
    }
    n = node & 0xFF;
    if (n != 0xFF) {
        Slot1468 *mdl = (Slot1468 *)actor->model;
        Mat44 **jp = &((Mat44 **)mdl->blockTable)[n];
        out[0] = off.x + (*jp)->m[3][0];
        out[2] = off.z + (*jp)->m[3][2];
    } else {
        out[0] = actor->unk38[0] + off.x;
        out[2] = actor->unk38[2] + off.z;
    }
    out[1] += 3.0f;
}
