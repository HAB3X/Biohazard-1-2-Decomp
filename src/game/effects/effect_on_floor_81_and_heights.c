/* BOTH GAMES | game > effects > effect_on_floor_81_and_heights.c */
/* Effects on floors and in water: an effect on a floor of collision kind 0x81, the water splash a falling character
   makes, and the height noted when a player starts to fall.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "character.h"
#include "item.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "game_effects_decls.h"



/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Starts a surface effect (an effect drawn on a floor or water, picked by its number, kind) on the floor under pos,
   but only when that floor is of collision kind 0x81 (which floors those are is not known yet). scale, when given,
   becomes the effect's size: it is written into the effect's three speed numbers, and the effect's switch 4 is set,
   which tells the effect to read them as a size instead. An enemy's animation event (Enemy_SpawnFloorEffectAtFrame)
   calls it.
   @bug: the spawn gives NULL when the effect pool is full, and the size write does not test for it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* Notes the height a player (number 0 to 3) is at, in a table of four heights, one for each player (D_0070E4C0), as
   they start to fall; the water splash later
   sizes itself from it. The fall steps call it (Actor_StepFall, Player_DropIntoWater).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_RecordHeight(Actor *t) {
    if (t->kind < 4) {
        D_0070E4C0[t->kind] = t->pos[1];
    }
}

#pragma push
#pragma optimization_level 3
/* Makes the splash you see and hear when a character falls into water or moves in it. which 1: a splash sound and
   two splashes (surface effects 1 and 4) at the water's height, sized 1 to 2 times by how far they fell (each 100 game
   units of fall adds one size); which 0x12: two ripples (surface effects 3 and 1) 110 game units ahead while the
   character stands in water. Each splash gets switch 4, which makes it read its three speed numbers as its size. The
   fall steps and the animation events (MotEvent_Effect) call it.
   Code note: built with the compiler's optimisation turned down to level 3, as the original was, so it rebuilds
   exactly (match: the #pragma lines around it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which) {
    Vec3 p;
    f32 s;
    Obj250L *e;

    if (o == NULL || o->active == 0 || o->visible == 0) {
        return;
    }
    switch (which) {
    /* falling in: the splash grows with the drop from the noted height */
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
    /* standing in water: two ripples ahead */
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

/* Works out where an effect starts on a character: at the character, or at one joint (a moving point of the model's
   skeleton, number node; 0xFF: none, use the character's own place), plus an offset x, z turned the way the character
   faces. The caller sets out's height first; this adds 3 game units to it.
   Eff_SpawnWaterSplash uses it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z) {
    Vec3 off = {0};
    u8 n;

    if (x != 0.0f || z != 0.0f) {
        off.x = x;
        off.y = 0.0f;
        off.z = z;
        Vec3_RotateAroundY(&off.x, actor->rot[1]);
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
