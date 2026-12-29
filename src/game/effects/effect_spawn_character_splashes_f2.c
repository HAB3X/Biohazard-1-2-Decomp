// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_character_splashes_f2.c */
/* The splashes of a character that wades in File 2. */

#include "common.h"
#include "effect.h"
#include "effect_spawn_character_splashes_f2.h"
#include "effect_switches.h"
#include "enums/floor_kind.h"

/* What a bone does in the water this frame. */
enum {
    BONE_RING_DUE = 1,      /* it is in its band and its wait for a ring is over */
    BONE_SPLASHES = 2,      /* it went through the top of its band, or moved 8 or more units within it */
    BONE_IN_BAND = 4
};

/* Makes the rings and splashes of a character in water. The effect watches a set of the character's bones; each has a
   band of heights about the surface. A bone in its band makes a ring (effect 0x36) every 11 frames. A bone that goes
   through the top of its band, or moves along in it, makes a splash (effect 0x33), at most one in 16 frames.
   File 2 only. */
void Effect_SpawnCharacterSplashes(Obj250L *e) {
    u8 floorKind;
    Vec3 at;
    Vec3 splash;
    s32 n;
    DrawObjFull *who = e->target;
    SplashBone *bone;
    SplashState *state = (SplashState *)e->partIds;
    Mat44 *m;
    Obj250L *made;
    s32 i;
    s32 does;
    s16 turn;
    f32 water;
    f32 top;
    f32 low;
    f32 high;

    if (who->active == 0 || who->visible == 0) {
        Effect_Free(e);
        return;
    }
    n = gSplashBoneSets[e->unk4].n;
    if (e->act[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < n; i++) {
            state->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    at = *(Vec3 *)who->pos;
    at.y += 200.0f;
    water = Coll_GetFloorHeight(&at.x, &floorKind, FLOOR_KIND_WATER);
    if (floorKind != FLOOR_KIND_WATER) {
        return;
    }
    bone = &gSplashBones[gSplashBoneSets[e->unk4].first];
    top = 3.0f + water;
    for (i = 0; i < n; bone++, i++) {
        m = ((WadingModel *)who->model)->bones[bone->bone];
        does = 0;
        at = *(Vec3 *)m->m[3];
        low = water + bone->lo;
        high = water + bone->hi;
        if (state->waitA[i] >= 0) {
            state->waitA[i]--;
        }
        if (!(at.y < low) && at.y <= high) {
            does = BONE_IN_BAND;
            if (state->waitA[i] < 0) {
                does |= BONE_RING_DUE;
            }
        }
        if (state->waitB[i] >= 0) {
            state->waitB[i]--;
        }
        if (state->waitB[i] < 0) {
            if ((state->prev[i][1] <= high && !(at.y <= high)) || (!(state->prev[i][1] < high) && at.y < high)) {
                does |= BONE_SPLASHES;
            } else if (does & BONE_IN_BAND) {
                f32 dx = at.x - state->prev[i][0];
                f32 dz = at.z - state->prev[i][2];

                if (!(Math_SafeSqrt(dx * dx + dz * dz) < 8.0f)) {
                    does |= BONE_SPLASHES;
                }
            }
        }
        *(Vec3 *)state->prev[i] = at;
        if (does & (BONE_RING_DUE | BONE_SPLASHES)) {
            splash.x = at.x;
            splash.y = top;
            splash.z = at.z;
            if (e->unk4 == 1) {
                flvecApplyMat33(&at, &D_0071A790[i], m);
                splash.x += at.x;
                splash.z += at.z;
            }
            turn = random_number(1);
            if (does & BONE_RING_DUE) {
                made = Effect_Spawn(NULL, &splash.x, gEffectMasks[0x36], 0x36, 0,
                                    EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
                if (made != NULL) {
                    made->size = *(Vec3 *)bone->size;
                    made->rot[1] = turn;
                    made->placeFlags = EFFECT_PLACE_TURNED | EFFECT_PLACE_SCALED;
                    Effect_SetDefaultTint(made);
                    state->waitA[i] = 10;
                }
            }
            if (does & BONE_SPLASHES) {
                made = Effect_Spawn(NULL, &splash.x, gEffectMasks[0x33], 0x33, 0,
                                    EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
                if (made != NULL) {
                    made->size = *(Vec3 *)bone->size;
                    made->placeFlags = EFFECT_PLACE_SCALED;
                    Effect_SetDefaultTint(made);
                    state->waitB[i] = 15;
                }
            }
        }
    }
}

/* For each kind of character: its first splash bone, and how many it has. */
SplashBoneSet gSplashBoneSets[6] = { { 0, 6 }, { 6, 8 }, { 14, 11 }, { 25, 11 }, { 36, 8 }, { 0, 0 } };
