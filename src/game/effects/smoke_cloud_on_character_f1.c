// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > effects > smoke_cloud_on_character_f1.c */
/* The electric sparks File 1 puts round a character or an enemy that a stun weapon shocks. */

#include "common.h"
#include "effect_switches.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "enums/actor_type.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "smoke_cloud_on_character_f1_decls.h"

/* The next number of a row of random ones, worked out from the one before.
   File 1 only. */
static inline u32 Sparks_NextRandom(u32 seed) {
    u32 r;

    if (seed == 0) {
        r = 0xB0;
    } else {
        r = seed * 176 % 0xFF53u;
    }
    return r;
}


/* Lets electric sparks fly round a character or an enemy that was shocked: one big flash (effect 0x8F) with a light,
   and up to twelve small ones (effect 0x90) at random places within 70 units of it, each starting a random 0 to 15
   frames late. On a character they sit at bone 10; on an enemy the table D_006D7E10 gives the bone, the number and the
   size by the enemy's type, and a type that is not in it gets none. File 2's twin is Effect_SpawnShockSparks.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnSmokeCloudOnChar(DrawObjFull *o) {
    ShockSizePairs sizes = D_006D7E60;
    Vec3 p;
    Vec3 at;
    Obj250L *e;
    FlBone **bones;
    f32 size;
    f32 toCamera;
    u32 seed;
    s32 count;
    s32 bone;
    s32 i;

    /* @bug: with no actor, or an actor that is neither a player nor an enemy, bone is used without having been set. */
    if (o != NULL) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            size = 1.0f;
            bone = 10;
            count = 8;
        } else if (o->type == ACTOR_TYPE_ENEMY) {
            i = 0;
            bone = -1;
            do {
                if (o->kind == D_006D7E10[i].kind) {
                    bone = D_006D7E10[i].bone;
                    count = D_006D7E10[i].count;
                    size = sizes.size[i][0];
                    break;
                }
                i++;
            } while (D_006D7E10[i].kind != -1);
        }
    }
    if (bone == -1) {
        return;
    }
    toCamera = 50.0f * size;
    bones = ((Slot1468 *)o->model)->bones;
    at = *(Vec3 *)bones[bone]->world[3];
    e = Effect_Spawn(NULL, &at.x, 0, 0x8F, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
    Light_SpawnBlueAt(&at.x);
    if (e == NULL) {
        return;
    }
    e->placeFlags = EFFECT_PLACE_TO_CAMERA | EFFECT_PLACE_SCALED;
    e->toCamera = toCamera;
    e->size.x = e->size.y = e->size.z = size;
    seed = random_number(1);
    for (i = 0; i < count; i++) {
        p.x = at.x + ((f32)(seed % 140) - 70.0f) * size;
        seed = Sparks_NextRandom(seed);
        p.y = at.y + ((f32)(seed % 140) - 70.0f) * size;
        seed = Sparks_NextRandom(seed);
        p.z = at.z + ((f32)(seed % 140) - 70.0f) * size;
        e = Effect_Spawn(NULL, &p.x, 0, 0x90, -1, EFFECT_FLAGS_STANDARD, Effect_WaitThenStart);
        if (e == NULL) {
            return;
        }
        seed = Sparks_NextRandom(seed);
        e->timer0 = seed & 0xF;
        e->placeFlags = EFFECT_PLACE_TO_CAMERA | EFFECT_PLACE_SCALED | EFFECT_PLACE_TURNED;
        e->rot[2] = seed;
        e->toCamera = toCamera;
        e->size.x = e->size.y = e->size.z = size;
    }
}
