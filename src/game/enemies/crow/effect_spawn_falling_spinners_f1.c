// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > enemies > crow > effect_spawn_falling_spinners_f1.c */
/* The feathers File 1's crow loses when it is hit and as it flies. */

#include "crow_actions.h"
#include "crow_feather.h"
#include "effect.h"
#include "ver.h"
#include "effect_spawn_falling_spinners_f1_decls.h"


/* Scatters the crow's feathers around it. When it is hit (FEATHERS_HIT) two to four fly out along its heading and slow
   down; in flight and when it pecks (the other kinds) one or two, or none, only fall. Each starts at a random place
   about 51 units to either side of its middle.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_SpawnFeathers(Thing *t, s32 kind) {
    Vec3 at = {0};
    CrowWork *crow = (CrowWork *)t;
    s32 n;
    CrowFeather *e;
    f32 sinYaw;
    f32 cosYaw;
    f32 speed;

    sinYaw = Angle_Sin16(crow->glideYaw);
    cosYaw = Angle_Cos16(crow->glideYaw);
    switch (kind) {
    case FEATHERS_HIT:
        n = random_number(1) % 3 + 2;
        break;
    case FEATHERS_NONE_OR_ONE:
        n = random_number(1) & 1;
        break;
    case FEATHERS_ONE_OR_TWO:
        n = (random_number(1) & 1) + 1;
        break;
    default:
        return;
    }
    while (n != 0) {
        at.x = (random_number(1) & 0x3FF) / 10.0f - 51.4f;
        at.y = (random_number(1) & 0x3FF) / 10.0f - 51.2f;
        at.z = (random_number(1) & 0x3FF) / 10.0f - 51.2f;
        e = (CrowFeather *)Effect_Spawn((Mat44 *)t->mtx, &at.x, 0xFFFF, EFFECT_CROW_FEATHER, 0, EFFECT_FLAGS_STANDARD,
            Effect_UpdateFallingSpinner);
        if (e != NULL) {
            e->kind = kind;
            e->left = n;
            if (kind == FEATHERS_HIT) {
                speed = 1.0f + (random_number(1) & 3);
                e->speed.x = speed * sinYaw;
                e->speed.y = speed / 2.0f;
                e->speed.z = speed * cosYaw;
                e->drag.x = -e->speed.x / 15.0f;
                e->drag.y = -e->speed.y / 10.0f;
                e->drag.z = -e->speed.z / 15.0f;
                e->flyTime = 15;
            } else {
                e->speed.x = e->speed.y = e->speed.z = 0.0f;
                e->drag.x = e->drag.y = e->drag.z = 0.0f;
                e->flyTime = 1;
            }
        }
        n--;
    }
}
