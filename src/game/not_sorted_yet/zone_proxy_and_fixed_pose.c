/* BOTH GAMES | game > not sorted yet > zone_proxy_and_fixed_pose.c */
/* Two zone lookups: the zone on top of a room object (where a player climbs onto it) that a point is outside of, and
   the set place an enemy takes at a doorway zone.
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

/* Looks for the switched-on zone on top of room object number subKind (a zone of kind 0x83, where a player climbs onto
   the object). When the point given (a character's feet) is outside that zone's outline, it hands the zone the
   character (who) and runs the zone's step (Zone_RunKindCallback). Either way it looks no further. Char_TouchZones and
   Net_ReportHit call it.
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

/* Looks for the last doorway zone (kind 1) with number id; answers 1 when there is one, else 0. For a zombie (enemy
   kind 1), an alpha hunter (0x16), type 0x29 or Thanatos (0x2B) it also gives the zone's place in pos and its facing
   turned half a circle in angle (0x10000 is a full turn). Char_FindPosePlace asks it.
   Name: worked out from what it does.

   How the games differ: File 2 also takes enemy kind 0x2D (caprado's File 2 notes call it the axeman).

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

