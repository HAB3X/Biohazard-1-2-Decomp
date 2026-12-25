/* BOTH GAMES | game > not sorted yet > zone_proxy_and_fixed_pose.c */
/* Two zone lookups: the first live zone of kind 0x83 whose outline a point lies outside, and the fixed place an
   enemy takes at the last zone of kind 1 with an id.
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
#include "shot_pose.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "enemy_ai.h"
#include "low_detail_zombie.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "neptune_shark.h"
#include "game_not_sorted_yet_decls.h"
#include "zone_proxy_and_fixed_pose_decls.h"
#include "enums/actor_type.h"


/* The fixed interaction pose a kind 1 zone holds: where an actor stands (x, y, z) and the angle it faces. */
typedef struct {
    u8 pad0[0x4C];
    f32 pos[3];         /* 0x4C */
    s32 angle;          /* 0x58 */
} PoseZone;

void Zone_RunKindCallback(Zone *z);

/* Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who
   set it off and runs its function; the search stops there either way. Char_TouchZones calls it every frame for a
   character.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void dispatch_first_proxy_outside_polygon(const f32 *point, void *who, u8 subKind) {
    s32 xz[2];
    Zone *z;

    xz[0] = point[0];
    xz[1] = point[2];
    z = gZoneList;
    while (z != NULL) {
        if (z->kind != 0x83) {
            z = z->next;
            continue;
        }
        if (*(u8 *)&z->unk44 != subKind) {
            z = z->next;
            continue;
        }
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (Polygon_ContainsPointInt(z, xz, 4) == 0) {
            z->who = who;
            Zone_RunKindCallback(z);
        }
        break;
    }
}

/* Looks up the last zone of kind 1 with the given id; answers 1 when there is one, else 0. For an enemy of kind 1,
   0x16, 0x29 or 0x2B it also gives the zone's place in pos and its facing turned half a circle in angle (0x10000 a
   full turn). Char_FindPosePlace asks it.
   Name: worked out from what it does.
   How the games differ: File 2 also takes enemy kind 0x2D.
   Games: Both games.
   Versions: Japanese. */
s32 find_fixed_interaction_pose(s32 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    Zone *z;
    Zone *found;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    found = NULL;
    while (z != NULL) {
        if (z->kind != 1) {
            z = z->next;
            continue;
        }
        if (z->u.id != (u8)id) {
            z = z->next;
            continue;
        }
        found = z;
        z = z->next;
    }
    if (found == NULL) {
        return 0;
    }
    switch (o->type) {
    case ACTOR_TYPE_ENEMY:
        switch (o->kind) {
        case 1:
        case 0x16:
        case 0x29:
        case 0x2B:
#ifdef VERSION_F2
        case 0x2D:
#endif
            pos[0] = ((PoseZone *)found)->pos[0];
            pos[1] = ((PoseZone *)found)->pos[1];
            pos[2] = ((PoseZone *)found)->pos[2];
            *angle = (((PoseZone *)found)->angle - 0x8000) & 0xFFFF;
            break;
        }
        break;
    }
    return 1;
}

