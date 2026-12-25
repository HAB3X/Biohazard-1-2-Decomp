/* FILE 2 ONLY | game > not sorted yet > actor_linked_effects_f2.c */
/* File 2's effects started on or tied to an actor: a scaled effect, one on the floor below a point, one below an
   actor, and two tied to two actors.
   Effect numbers are rows of the game's effect table, each a picture or particle set; most have no name yet, and
   which picture each is has not been checked in the game. Callers named func_ plus an address are File 2 routines
   not yet turned into C.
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
/* Code note: kept this way to rebuild the original exactly: the original passes `life` as a full-size whole number;
   declaring it as a small one would add a conversion step the original does not have. */
Obj250L *Effect_SpawnWithDelay(s32 id, Mat44 *m, f32 *ofs, s32 life);

/* Starts an effect (Effect_SpawnWithDelay, life frames late, frames at 30 a second) and, unless scale is 1 (full
   size), gives it that size. Two File 2 routines not yet turned into C call it (Enemy_StepLungeOut and func_0056B5B0),
   so what the player sees is not worked out yet.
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

/* Starts effect 7 just above the floor (3 game units) below a point; it stays 90 frames (3 seconds at 30 a second),
   then fades. Only one File 2 routine calls it, one not yet turned into C (at 0x0069F6D0 in File 2's game program),
   so what the player sees is not worked out yet.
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

/* Starts effect 0x5F 424 game units below an actor and clears flag 0x10000 of the effect's first part (a drawing
   setting of that part; what it does is not named yet). func_00553FE0 (a shot that drops) calls it on its first
   frame. Why the effect starts so far below is not known; the code shows only the number.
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

/* Starts effect 0x24 or 0x25 (two of the three sparkle pictures Effect_SpawnGlint also uses), picked at random, at
   the other actor's position, and ties it to both actors so it follows their pose. Task_MoveItemAlongKeyCurves calls
   it, so the player sees a sparkle on an item moving along its path.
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

/* Starts effect 0x8B at one actor's position, turned to the other actor's heading, and ties it to both. A File 2
   routine not yet turned into C calls it (Shot_LinkEffectUntilHit), so what the player sees is not worked out yet.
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
