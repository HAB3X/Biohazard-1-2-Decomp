/* BOTH GAMES | game > not sorted yet > shot_step_drop_below_floor.c */
/* A shot step that throws a thing from its owner and lets it fall until it is below the floor.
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
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);

/* Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor. A
   shot step: Shot_Update runs it every frame. It falls by 1 game unit a frame more each frame (0.5 in 60ths), and
   plays the owner's bank-12 sound 9 when it lands.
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
        func_00548520((s32)o, e, 0, 0, 0);
        func_00548520((s32)o, e, 1, 0, 0);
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
