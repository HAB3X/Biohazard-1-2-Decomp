/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_saved_pose_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own: making the nearest route point its saved point, and whether it
   can glide to the pose another player's machine sent.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game_enemies_caterpillar_decls.h"
#include "enemy_ai.h"
s8 flGetHierarchySI(const f32 *pos, s8 group);

/* Makes the route point nearest the caterpillar (in route group 2) its saved point, so it heads back to its route:
   the point becomes its next route point and is also kept as its saved point (its number and its place), and the
   heading it keeps for climbing becomes half a turn (-0x8000).

   In: a, the caterpillar; node, which must be above 0 (one caller passes the caterpillar's climb countdown, the other
   127, 0x7F). Out: 1 when it found a point; 0 when node is not above 0, another machine runs it, or no point is near.
   The long crawl (Caterpillar_CrawlFarAlongRoute) and the hit reaction (Caterpillar_ReactToHit) call it.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s32 node) {
    s32 id;

    if ((s8)node <= 0) {
        return 0;
    }
    if (!(Caterpillar_IsRoomOwner(a) & 0xFF)) {
        return 0;
    }
    id = (s8)flGetHierarchySI(a->pos, 2);
    if (id == -1) {
        return 0;
    }
    a->nextNode = id;
    a->unkD86 = id;
    Nav_GetNodePos(((ActorAltF2 *)a)->unkD30, a->nextNode);
    a->unkD78 = -0x8000;
    return 1;
}

/* The caterpillar's check before it glides to the pose another player's machine sent (online). The pose counts when
   its action is 1 (moving about) or 5 (wait) and its place is under 500 away.

   In: t, the caterpillar. Out: 1 when it can glide there, else 0. It also keeps the line to the place, how far it
   must turn, and whether the place is more than 200 game units away (a "far" mark, 1 when it is). Distances are game
   units. The game's enemy message handler (online) asks it when a pose arrives.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_MeasureSavedPoseDistance(SavedTargetThing *t) {
    f32 len;

    if (test_byte_is_one_or_five(t) != 0) {
        Vec3_Sub(t->toTarget, t->savedPos, t->pos);
        len = flvecCalcLength(t->toTarget);
        t->turnError = t->savedYaw - t->yaw;
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            t->farBand = 0;
        } else {
            t->farBand = 1;
        }
        return 1;
    }
    return 0;
}
