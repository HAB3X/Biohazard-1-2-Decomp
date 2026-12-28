/* FILE 1 ONLY | game > effects > effect_spawn_weapon_hit_f1.c */
/* The effects File 1 shows where a weapon hits. */

#include "common.h"
#include "effect_switches.h"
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
#include "effect_spawn_weapon_hit_f1_decls.h"


/* Shows what a hit looks like where it lands, by the weapon that made it. pos is the spot (moved a little for a bullet)
   and m the way the hit faces; owner is not used. Each weapon kind has an effect in the table D_006D7B30:
   - burst and flame: the effect alone;
   - acid: the effect and the one of a blunt hit;
   - rocket: the effect at twice its size;
   - gas: the effect, and the fog that lights up (it is started, or woken when it is there already);
   - axe: the effect with its parts turned at random;
   - bullets: three effects in a row, the first turned at random.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnWeaponHit(Character *owner, f32 *m, Vec3 *pos, s32 weapon) {
    Vec3 v = D_006D7BB8;
    Obj250L *e;
    s32 id;

    if (weapon >= WEAPON_HIT_ROWS) {
        return;
    }
    id = D_006D7B30[weapon];
    switch (id) {
    case WEAPON_HIT_NONE:
        return;
    case WEAPON_HIT_BURST:
    case WEAPON_HIT_FLAME:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x9A993);
        return;
    case WEAPON_HIT_ACID:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x1A993);
        Effect_SpawnStandard(NULL, &pos->x, 0, WEAPON_HIT_BLUNT, 0, 0x1A993);
        break;
    case WEAPON_HIT_ROCKET:
        e = Effect_Spawn(NULL, &pos->x, 0, id, 0, 0x1A993, Effect_UpdateSimple);
        if (e != NULL) {
            e->size.x = e->size.y = e->size.z = 2.0f;
            e->placeFlags = EFFECT_PLACE_SCALED;
        }
        break;
    default:
        flvecApplyMat33_2(&v, m);
        Vec3_Add(&pos->x, &pos->x, &v.x);
        e = Effect_Spawn((Mat44 *)m, &pos->x, -1, id, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
        if (e != NULL) {
            e->rot[2] = random_number(1);
            e->placeFlags = EFFECT_PLACE_TURNED;
        }
        Effect_SpawnStandard((Mat44 *)m, &pos->x, -1, id + 1, 0, EFFECT_FLAGS_STANDARD);
        Effect_SpawnStandard((Mat44 *)m, &pos->x, 0, id + 2, 0, EFFECT_FLAGS_STANDARD);
        break;
    case WEAPON_HIT_GAS:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x1A993);
        if ((e = Effect_FindFirstOfKind(FOG_FLASH_KIND)) != NULL) {
            e->act[0] = 0xA;
        } else if ((e = Effect_Alloc(NULL, 0, 1)) != NULL) {
            e->active = 1;
            e->visible = 0;
            e->kind = FOG_FLASH_KIND;
            e->update = Effect_UpdateFogFlash;
        }
        break;
    case WEAPON_HIT_AXE:
        Effect_Spawn((Mat44 *)m, &pos->x, -1, id, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateWithRandomPartRoll);
        break;
    }
}
