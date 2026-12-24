/* BOTH GAMES | engine > starting up > gamework.c */
/* The game's work memory: part buffers handed out per owner, the scenario's player motions and the room's enemy
   kinds. */
#include "common.h"
#include "options.h"
#include "model.h"
#include "enemy.h"
#include "game.h"
#include "actor_steps_f2.h"
#include "engine_models_and_animation_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"



void cScriptBase_sm_printf(const char *fmt, ...);     /* debug print, empty */
u8 *record_pool_reserve(s32 count, s32 owner);
#ifdef VERSION_F2   /* File 2's names */
#define D_0048B9B8 D_48B9B8
#define D_0048B9BA D_48B9BA
#define D_0048B5B0 D_490810
#endif
extern u16 D_0048B9B8[];    /* the player motion set loaded */
extern s16 D_0048B9BA[];
extern u16 D_0048B5B0[];    /* per scenario: its player motion set */
#define BIT(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])
void RoomEnemies_CollectKinds(void);

/* Takes the game's work memory (again), with room for count entries.
   Both games. */
void initialize_model_part_record_arena(s32 count) {
    GameWork *w;
    u8 *p;
    s32 size;
    s32 n;

    w = &gModelPartPool;
    if (gOptions.unk10[3] != 0) {
        pop_front_arena_checkpoint(w->mark);
    }
    memset(w, 0, sizeof(GameWork));
    push_front_arena_checkpoint(w->mark);
    n = count * 0x98;
    size = n + 0x2B680;
    p = (u8 *)alloc_front_arena_bytes(size);
    memset(p, 0, size);
    w->unk10 = p;
    w->unk14 = (u32)(p + n);
    w->count = count;
    w->used = 0;
    w->nbufs = 0;
    init_model_caches(w);
    gOptions.unk10[3] = 1;
}

/* A free part buffer of count entries handed out before (to owner).
   Both games. */
u8 *PartPool_ReuseBuffer(count, owner)
s16 count;
u8 owner;
{
    GameWork *w = &gModelPartPool;
    s32 i;

    if (gModelPartPool.nbufs == 0) {
        return NULL;
    }
    for (i = 0; i < w->nbufs; i++) {
        if (w->owner[i] == 0 && w->counts[i] == count) {
            w->owner[i] = owner + 1;
            return w->bufs[i];
        }
    }
    return NULL;
}

/* A part buffer of count entries for owner.
   Both games. */
// src: PAL-SERVER 0x001AB460 GUESS (confidence: medium)
u8 *record_pool_reserve(s32 count, s32 owner) {
    GameWork *w;
    u8 *p;
    s32 n;

    if (gOptions.unk10[3] == 0) {
        cScriptBase_sm_printf(D_00231C80);
    }
    if ((p = PartPool_ReuseBuffer(count, owner)) != NULL) {
        return p;
    }
    w = &gModelPartPool;
    if (gModelPartPool.nbufs == 100) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    if (w->count - w->used < count) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    n = w->used;
    p = w->unk10;
    p += n * 0x98;
    n = w->nbufs;
    w->bufs[n] = p;
    w->counts[n] = count;
    w->owner[n] = (u8)owner + 1;
    w->used += (s16)count;
    w->nbufs++;
    return p;
}

/* Resets the two shared motion bank cursors to zero.
   File 1 only. */
void clear_two_shared_motion_bank_cursors(void) {
    D_0048B9B8[0] = 0;
    D_0048B9BA[0] = 0;
}

/* (empty)
   Both games. */
void func_001B1D30(Slot1468 *m) {
}

/* The scenario's player motions, when they differ from the ones loaded.
   Both games. */
void reload_motion_banks_on_room_change(void) {
    u16 *p;
    u16 cur = D_0048B9B8[0];
    u16 n = D_0048B5B0[gOptions.room];
    if (n != cur) {
        if (cur) {
            release_motion_families_one_and_two();
        }
        p = &D_0048B5B0[gOptions.room];
        D_0048B9B8[0] = *p;
        load_character_motion_banks(*p);
    }
}

/* Gives back every part buffer after the last one still owned.
   Both games. */
void trim_model_part_arena_tail(void) {
    GameWork *w = &gModelPartPool;
    s32 i;
    s32 n;

    for (i = 99; i >= 0; i--) {
        if (w->owner[i] != 0) {
            break;
        }
    }
    if (i >= 0) {
        for (i++; i < 100; i++) {
            n = w->counts[i];
            if (n != 0) {
                w->bufs[i] = NULL;
                w->counts[i] = 0;
                w->used -= (s16)n;
                w->nbufs--;
            }
        }
    }
}

#ifdef NON_MATCHING
/* Whether enemy type `type` shares its models (its bit in D_006D6150), as 0 or 1.
   File 1 only. */
inline s32 EnemyType_SharesModels(u32 type) {
    return BIT(D_006D6150, type) != 0;
}

/* The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups:
   the lists before are kept in prev*, and D_0023BD84/5 say the group's table changed.
   Draft, 308 of 308 words, 238 aligned differences, 4 instruction kinds off (was 13): the original has the two groups
   written out one after the other, and the type test as an inline helper returning 0 or 1 (the original's sltu).
   fb-main3 (2026-12-24), from the original's three reads of the room number:
   - the first is kept as `id` for the whole function: the second group's area pointer is the first group's
     `gWorldState + id * 2` plus 0xCA0, so id is NOT set again for the second group;
   - the enemy loops compare with a second view of the same word (gOptionsRoom[0], the name other matched files use):
     the original reads it again before the first loop and keeps that value, where one view gives no second read;
   - the second group's `cur` is indexed by that second view (the original masks the kept value: `andi`).
   Left: registers only (the original has nk in $s0 and the hoisted room and count in $a0 and $v1; here cur takes $s0
   and they take $t6 and $t5), and where three address halves are put. A declaration climb gave 245 -> 238.
   One-loop form over both groups: 197 words.
   File 1 only. */
void RoomEnemies_CollectKinds(void) {
    s32 nk;
    s32 nm;
    u16 id;
    EnemySet *e;
    u16 cur;
    s32 i;
    s32 j;
    s32 found;
    u16 *area;

    id = gOptions.room;
    cur = gWorldState.area[2][id];
    if (cur != gWorldState.prevArea[0]) {
        D_0023BD84 = 1;
    }
    for (i = 31; i >= 0; i--) {
        gRoomEnemyKinds.prevKinds[0][i] = gRoomEnemyKinds.kinds[0][i];
        gRoomEnemyKinds.prevModels[0][i] = gRoomEnemyKinds.models[0][i];
        gRoomEnemyKinds.kinds[0][i] = -1;
        gRoomEnemyKinds.models[0][i] = -1;
    }
    area = &gWorldState.area[2][id];
    nk = 0;
    nm = 0;
    for (i = 0, e = gEnemySets; i < gGame.enemySetCount; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != gWorldState.type[0]) {
            continue;
        }
        if (gWorldState.area[2][e->room] != *area) {
            continue;
        }
        if (e->always == 0 && e->room != gOptionsRoom[0]) {
            continue;
        }
        if (!BIT(gWorldState.setFlags, e->flag)) {
            continue;
        }
        if (nk == 0) {
            gRoomEnemyKinds.kinds[0][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (gRoomEnemyKinds.kinds[0][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.kinds[0][nk++] = e->variant;
            }
        }
        if (nm == 0) {
            gRoomEnemyKinds.models[0][nm++] = gWorldState.model[0][*area];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[0][j] == gWorldState.model[0][*area]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[0][nm++] = gWorldState.model[0][*area];
            }
        }
    }
    gWorldState.prevArea[0] = cur;
    cur = gWorldState.area[3][gOptionsRoom[0]];
    if (cur != gWorldState.prevArea[1]) {
        D_0023BD85 = 1;
    }
    for (i = 31; i >= 0; i--) {
        gRoomEnemyKinds.prevKinds[1][i] = gRoomEnemyKinds.kinds[1][i];
        gRoomEnemyKinds.prevModels[1][i] = gRoomEnemyKinds.models[1][i];
        gRoomEnemyKinds.kinds[1][i] = -1;
        gRoomEnemyKinds.models[1][i] = -1;
    }
    area = &gWorldState.area[3][id];
    nk = 0;
    nm = 0;
    for (i = 0, e = gEnemySets; i < gGame.enemySetCount; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != gWorldState.type[1]) {
            continue;
        }
        if (gWorldState.area[3][e->room] != *area) {
            continue;
        }
        if (e->always == 0 && e->room != gOptionsRoom[0]) {
            continue;
        }
        if (!BIT(gWorldState.setFlags, e->flag)) {
            continue;
        }
        if (nk == 0) {
            gRoomEnemyKinds.kinds[1][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (gRoomEnemyKinds.kinds[1][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.kinds[1][nk++] = e->variant;
            }
        }
        if (nm == 0) {
            gRoomEnemyKinds.models[1][nm++] = gWorldState.model[1][*area];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[1][j] == gWorldState.model[1][*area]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[1][nm++] = gWorldState.model[1][*area];
            }
        }
    }
    gWorldState.prevArea[1] = cur;
}
#endif

/* Whether an enemy set of a group's type is in the same area (by the group's table) as us.
   File 1 only. */
s32 test_scene_record_in_active_group(EnemySet *e) {
    if (e->type == gWorldState.type[0] && gWorldState.area[2][gOptions.room] == gWorldState.area[2][e->room]) {
        return 1;
    }
    if (e->type == gWorldState.type[1] && gWorldState.area[3][gOptions.room] == gWorldState.area[3][e->room]) {
        return 1;
    }
    return 0;
}

/* Gives the game's work memory back, when it is taken.
   Both games. */
void clear_model_part_arena(void) {
    if (gOptions.unk10[3] != 0) {
        pop_front_arena_checkpoint(gModelPartPool.mark);
        memset(&gModelPartPool, 0, sizeof(GameWork));
        gOptions.unk10[3] = 0;
    }
}
