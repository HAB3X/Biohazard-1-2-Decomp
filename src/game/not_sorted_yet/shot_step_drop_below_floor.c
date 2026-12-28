/* BOTH GAMES | game > not sorted yet > shot_step_drop_below_floor.c */
/* A thing an enemy throws or drops (shot kind 18) that falls until it is below the floor.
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

void Shot_HideAndFree(void *w);
void Effect_SpawnThrownLiquid();

/* A thing an enemy throws or drops (shot kind 18; the code that makes it is still in assembly). Runs every frame as the
   shot's step (Shot_Update). On its first frame it looks at what its owner is doing: in action 2 step 0 it is thrown (2
   game units a frame up and 15 the way the owner faces, D_006D5628); in action 2 step 2 it is just let go (no speed);
   in anything else it ends at once. A thrown or dropped one then falls 1 game unit a frame faster each frame (at 30 a
   second; 0.5 at 60), and once it is below the floor it plays its owner's own sound 9 (sound list 12: the enemy's own
   sounds) and ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Shot_StepDropBelowFloor(LaunchPoseWork *e) {
    Enemy *o = e->owner;
    u8 floorKind;

    switch (e->step) {
    case 0:
        e->step++;
        if (o->act[0] == 2 && o->act[1] == 0) {
            Vec3 local = D_006D5628;
            flvecApplyMat33(e->vel, &local, &o->mtx);
        } else if (o->act[0] == 2 && o->act[1] == 2) {
            e->vel[2] = 0.0f;
            e->vel[1] = 0.0f;
            e->vel[0] = 0.0f;
        } else {
            e->step = 0xFF;
            e->flags115 |= 1;
            e->timer3 = 1;
            return;
        }
        e->acc[1] = gOptionsHalfRate[0] != 0 ? -1.0f : -0.5f;
        /* Two extra parts the shot carries (numbers 0 and 1, added by Effect_SpawnThrownLiquid, in File 1 still in
           assembly). */
        Effect_SpawnThrownLiquid((s32)o, e, 0, 0, 0);
        Effect_SpawnThrownLiquid((s32)o, e, 1, 0, 0);
    case 1:
        Vec3_Add(e->pos, e->pos, e->vel);
        e->vel[1] += e->acc[1];
        e->floorY = Coll_GetFloorHeight(e->pos, &floorKind, 0xFF);
        if (e->pos[1] < e->floorY) {
            request_spatial_actor_sound_bank12(o, 9, 0);
            e->step++;
            e->flags115 |= 1;
            Shot_HideAndFree(e);
        }
        break;
    }
}
