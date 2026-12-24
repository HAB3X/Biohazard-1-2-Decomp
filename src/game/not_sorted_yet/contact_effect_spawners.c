/* BOTH GAMES | game > not sorted yet > contact_effect_spawners.c */
/* Hit effects: showing the effect for one kind of contact, with its sound.

   Games: Both games.
   Versions: Japanese. */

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


/* Shows the effect for one kind of contact (a hit, a splash) and plays its sound.

   In: owner, whose sound bank to use; arg1, a matrix (place and turn) the effect follows, or none; pos, the place,
   added to the matrix's; kind, the kind of contact. Out: nothing. The table D_006D7BD0 gives the effect for each kind;
   -1 is none.
        effect 0x2F: moved up to 32 units sideways at random, at a random size from 0.84 to 1.15
        effect 0x30: effect 0x37 is started first, at the same place
        any other: started as it is
   Then the effect gets the usual tint, and sound 0x13 plays at the place.

   How the games differ: File 1 knows kinds below 0x44, File 2 below 0x48.

   Games: Both games.
   Versions: Japanese. */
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
    /* Where the sound plays: the matrix's place plus pos. */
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
