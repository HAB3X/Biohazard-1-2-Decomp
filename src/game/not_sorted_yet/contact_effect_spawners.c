/* BOTH GAMES | game > not sorted yet > contact_effect_spawners.c */
/* Spawning the effects of a contact: a hit from a table, with its sound. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "clearbytes.h"
#include "contact_effect_spawners_decls.h"


/* Makes the hit effect D_006D7BD0 gives a contact kind (below 0x44, in File 2 0x48) at pos, following arg1 as a
   matrix: none for -1;
   0x2F moved up to 32 across and at a random size near 1; 0x30 with a first effect 0x37; then sets its tint and
   plays sound 0x13 of the owner's bank where it is.
   Both games. */
void Effect_SpawnTableHitWithSound(void *owner, s32 arg1, void *pos, s32 kind) {
    f32 v[3];
    Mat44 *m = (Mat44 *)arg1;
    f32 *p = pos;
    Obj250L *e;
    s32 mask;
    s32 id;
    f32 s;

    ClearBytes(v, sizeof(v));
    if (kind >= VER(0x44, 0x48)) {
        return;
    }
    id = D_006D7BD0[kind][0];
    mask = gEffectMasks[id];
    switch (id) {
    case -1:
        return;
    case 0x2F:
        p[0] += (f32)(random_number(1) & 0x3F) - 32.0f;
        p[2] += (f32)(random_number(1) & 0x3F) - 32.0f;
        e = Effect_Spawn(m, p, (u16)mask, (s8)id, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            s = 1.0f + (f32)((random_number(1) & 0x1F) - 16) / 100.0f;
            e->velocity[2] = s;
            e->velocity[1] = s;
            e->velocity[0] = s;
            e->unk23E = 4;
        }
        break;
    case 0x30:
        if ((e = Effect_SpawnStandard(m, p, (u16)D_006DE4B7[0], (s8)0x37, 0, 0x1A193)) != NULL) {
            Effect_SetDefaultTint(e);
        }
    case 0x2E:
    default:
        e = Effect_SpawnStandard(m, p, (u16)mask, (s8)id, 0, 0x1A193);
        break;
    }
    if (e != NULL) {
        Effect_SetDefaultTint(e);
    }
    if (m != NULL) {
        v[0] = m->m[3][0];
        v[1] = m->m[3][1];
        v[2] = m->m[3][2];
    }
    if (p != NULL) {
        v[0] += p[0];
        v[1] += p[1];
        v[2] += p[2];
    }
    request_bank8_sound_at_pos(((Obj250L *)owner)->kind, v, 0x13);
}
