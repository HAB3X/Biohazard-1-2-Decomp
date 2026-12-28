// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > effect_big_body_splashes.c */
/* The splashes a player's character makes in water. Effect_NewHiddenPerPlayer makes one hidden effect for each player;
   it watches eleven bones of that player and starts the splashes that are seen. Effect_SpawnCharacterSplashes does the
   same for others, with a table of bones for each kind. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "character.h"
#include "item.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "options.h"
#include "effect_pool.h"
#include "tentacle_tip.h"
#include "vu0.h"
#include "effect_big_body_splashes_decls.h"
#include "enums/floor_kind.h"

#define SPLASH_BONES 11

/* What a bone does in the water this frame. */
#define BONE_STAYS_IN 1     /* it is in the water, and its wait for effect 0x36 is over */
#define BONE_SPLASHES 2     /* it crosses the edge of the water's band, or moves along in it */
#define BONE_IN_WATER 4

/* Makes the splashes of one player's character, while they are in the room on screen and over water. A bone that is in
   the water makes effect 0x36, turned at random, every time a wait of 10 frames ends, even when it keeps still. A bone
   that goes in or comes out, or moves 8 game units or more in a frame in the water, makes effect 0x33, at most every
   15 frames.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateBigBodySplashes(Obj250L *e) {
    DrawObjFull *player;
    SplashBone *bone;
    SplashState *st = (SplashState *)e->partIds;
    FlBone *node;
    Obj250L *splash;
    s32 i;
    s32 does;
    s16 yaw;
    f32 waterY;
    f32 splashY;
    f32 low;
    f32 high;
    u8 floorKind;
    f32 pos[3];         /* above the player, then the bone's place */
    f32 at[3];

    if (e->act[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < SPLASH_BONES; i++) {
            st->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    player = (DrawObjFull *)e->target;
    if (player->room != gOptions.room || (u8)player->drawn == 0) {
        return;
    }
    *(Vec3 *)pos = *(Vec3 *)player->pos;
    pos[1] += 200.0f;
    waterY = Coll_GetFloorHeight(pos, &floorKind, FLOOR_KIND_WATER);
    if (floorKind != FLOOR_KIND_WATER) {
        return;
    }
    splashY = 3.0f + waterY;
    bone = D_006D8478;
    for (i = 0; i < SPLASH_BONES; i++, bone++) {
        does = 0;
        node = ((TentacleModelView *)player->model)->bones[bone->bone];
        *(Vec3 *)pos = *(Vec3 *)node->world[3];
        low = waterY + bone->lo;
        high = waterY + bone->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(pos[1] < low) && pos[1] <= high) {
            does = BONE_IN_WATER;
            if (st->waitA[i] < 0) {
                does |= BONE_STAYS_IN;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            f32 *prev = st->prev[i];
            if ((prev[1] <= high && !(pos[1] <= high)) || (!(prev[1] < high) && pos[1] < high)) {
                does |= BONE_SPLASHES;
            } else if (does & BONE_IN_WATER) {
                f32 dx = pos[0] - prev[0];
                f32 dz = pos[2] - prev[2];
                if (!(Math_SafeSqrt(dx * dx + dz * dz) < 8.0f)) {
                    does |= BONE_SPLASHES;
                }
            }
        }
        *(Vec3 *)st->prev[i] = *(Vec3 *)pos;
        if (!(does & (BONE_STAYS_IN | BONE_SPLASHES))) {
            continue;
        }
        at[0] = pos[0];
        at[1] = splashY;
        at[2] = pos[2];
        yaw = random_number(1);
        /* unk23E says how the effect's parts are drawn (Eff_SampleChildTrack): 2 turned by its own angles (unk92 is the
           one round the upright axis), 4 sized by the three numbers in velocity. */
        if (does & BONE_STAYS_IN) {
            splash = Effect_Spawn(NULL, at, D_006DE4B6[0], 0x36, 0, 0x1A193, Effect_UpdateSimple);
            if (splash != NULL) {
                *(Vec3 *)splash->velocity = *(Vec3 *)bone->size;
                splash->unk92 = yaw;
                splash->unk23E = 2 | 4;
                Effect_SetDefaultTint(splash);
                st->waitA[i] = 10;
            }
        }
        if (does & BONE_SPLASHES) {
            splash = Effect_Spawn(NULL, at, D_006DE4B3[0], 0x33, 0, 0x1A193, Effect_UpdateSimple);
            if (splash != NULL) {
                *(Vec3 *)splash->velocity = *(Vec3 *)bone->size;
                splash->unk23E = 4;
                Effect_SetDefaultTint(splash);
                st->waitB[i] = 15;
            }
        }
    }
}
