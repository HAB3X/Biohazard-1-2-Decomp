/* FILE 2 ONLY | game > not sorted yet > actor_linked_effects_f2.c */
/* File 2's effects started on or tied to an actor: a scaled effect, one on the floor below a point, one below an
   actor, and two tied to two actors.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/scenario.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "crow.h"
#include "game_effects_pool_decls.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "trigger_zones_decls.h"

Obj250L *Effect_Spawn();
extern f32 D_00239CCC;
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original calls the
   starter with a full integer for `life`; a halfword prototype adds a sign extension. */
Obj250L *Effect_SpawnWithDelay(s32 id, Mat44 *m, f32 *ofs, s32 life);

/* Starts an effect (Effect_SpawnWithDelay, life frames late) and, unless scale is 1, gives it that size. The code at
   0x00548B10 and 0x0056B5B0 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnScaled(s32 id, void *m, f32 *ofs, s32 life, f32 scale) {
    Obj250L *e = Effect_SpawnWithDelay(id, m, ofs, life);

    if (e != NULL && scale != 1.0f) {
        e->velocity[2] = scale;
        e->velocity[1] = scale;
        e->velocity[0] = scale;
        e->unk23E = 4;
    }
}

/* Starts effect 7 3 game units above the floor below a point; it stays 90 frames (3 seconds at 30 a second), then
   fades. The code at 0x0069F6D0 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnAtFloorBelow(f32 *pos) {
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    at[0] = pos[0];
    at[1] = Coll_GetFloorHeight(pos, &kind, 0xFF) + 3.0f;
    at[2] = pos[2];
    fx = Effect_Spawn(NULL, at, -1, 7, -1, 0x1A193, Effect_UpdateThenFadeOut);
    if (fx != NULL) {
        fx->timer3 = 0x5A;
        fx->unkF0 = D_00239CCC;
    }
}

/* Starts effect 0x5F 424 game units below an actor and clears flag 0x10000 of its first part. func_00553FE0 (a shot
   that drops) calls it on its first frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_StartBelowActor(DrawObjFull *o) {
    f32 at[3];
    Obj250L *fx;
    u32 *part;

    at[0] = o->pos[0];
    at[1] = o->pos[1] - 424.0f;
    at[2] = o->pos[2];
    fx = Effect_Spawn(NULL, at, D_0071F59F[0], 0x5F, -1, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL && fx->parts[0] != NULL) {
        part = fx->parts[0];
        part[1] &= ~0x10000;
    }
}

/* Starts effect 0x24 or 0x25, picked at random, at the other actor's point (bytes 0x200), and ties it to both actors
   so it follows their pose. Task_MoveItemAlongKeyCurves calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_LinkRandomPairToActor(void *self, DrawObjFull *other) {
    Obj250L *fx;

    if (other != NULL && self != NULL) {
        fx = Effect_Spawn(NULL, (f32 *)other->unk200, 0,
            0x24 + (random_number(1) & 1), 0, 0x1A193, update_pose_following_effect);
        if (fx != NULL) {
            FIELD(fx, void *, 0x28) = self;
            fx->target = other;
        }
    }
}

/* Starts effect 0x8B at one actor's position, turned to the other actor's heading, and ties it to both. The code at
   0x00553F40 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_LinkTurnedToActor(DrawObjFull *self, DrawObjFull *other) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR((u16)other->rot[1]));
    fx = Effect_SpawnStandard(&m, self->pos, D_0071F5CB[0], 0x8B, 0,
        0x1A193);
    if (fx != NULL) {
        fx->target = self;
        FIELD(fx, void *, 0x28) = other;
    }
}
