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
/* Bit n of a table of 32-bit words (not zero when set). */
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

/* trim_model_part_arena_tail: tidies the memory that holds the pieces of 3D models. The game has 100 numbered
   places for model pieces. This finds the last place still in use and empties every place after it, taking what they
   held off the total in use, so that the free space at the end is whole again.
   Games: Both games.
   Versions: Japanese. */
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

/* Whether enemy type `type` shares its models (its bit in D_006D6150), as 0 or 1.
   match: D_006D6150 is an array of plain (signed) int, so the mask is not converted and the compiler works the
   table's address out before the mask, as the original does (as u32 the mask comes first: 20 words differ). The
   parameter is a plain int and the result s8, like File 2's Enemy_IsTypeAllowed.
   File 1 only. */
inline s8 EnemyType_SharesModels(s32 type) {
    return BIT(D_006D6150, type) != 0;
}

/* The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups:
   the lists before are kept in prev*, and D_0023BD84/5 say the group's table changed. The two groups are written out
   one after the other (File 2 has one function per group, f2_func_001B2B50).
   match: read from the original's registers with the compiler's colouring rules (the value coloured first takes the
   lowest register, and a value that overlaps everything is coloured first):
   - the room and the enemy count are locals set once, in the first enemy loop's first part, and used by both groups
     (the original keeps them in $a0 and $v1 through the whole function). The room is read under its second name
     gOptionsRoom, as the original reads the word again after `id`;
   - each group's type is a plain int local, and each group has its own type and area pointer (type0 / area0,
     type1 / area1), while cur, nk, nm, e and i are used again for the second group: the original has type, area and
     cur in the same registers in both halves, which a second use of one local does not give for type and area;
   - the loop's first part sets e, then i, then the area pointer; nk, nm, e, type, area, cur are declared in that
     order (the original's $s0, $t9, $t8, $t7, $t6, $t5);
   - the set's flag is tested as File 2 does (word & mask), the shared-models bit as mask & word.
   File 1 only. */
void RoomEnemies_CollectKinds(void) {
    u16 room;
    s32 count;
    s32 nk;
    s32 nm;
    EnemySet *e;
    s32 type0;
    u16 *area0;
    u16 cur;
    s32 type1;
    u16 *area1;
    u16 id;
    s32 i;
    s32 j;
    s32 found;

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
    type0 = gWorldState.type[0];
    nk = 0;
    nm = 0;
    for (e = gEnemySets, i = 0, area0 = &gWorldState.area[2][id], room = gOptionsRoom[0],
         count = gGame.enemySetCount;
         i < count; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != type0) {
            continue;
        }
        if (gWorldState.area[2][e->room] != *area0) {
            continue;
        }
        if (e->always == 0 && e->room != room) {
            continue;
        }
        if (!(gWorldState.setFlags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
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
            gRoomEnemyKinds.models[0][nm++] = gWorldState.model[0][*area0];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[0][j] == gWorldState.model[0][*area0]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[0][nm++] = gWorldState.model[0][*area0];
            }
        }
    }
    gWorldState.prevArea[0] = cur;
    cur = gWorldState.area[3][room];
    if (cur != gWorldState.prevArea[1]) {
        D_0023BD85 = 1;
    }
    for (i = 31; i >= 0; i--) {
        gRoomEnemyKinds.prevKinds[1][i] = gRoomEnemyKinds.kinds[1][i];
        gRoomEnemyKinds.prevModels[1][i] = gRoomEnemyKinds.models[1][i];
        gRoomEnemyKinds.kinds[1][i] = -1;
        gRoomEnemyKinds.models[1][i] = -1;
    }
    type1 = gWorldState.type[1];
    nk = 0;
    nm = 0;
    for (e = gEnemySets, i = 0, area1 = &gWorldState.area[3][id]; i < count; i++, e++) {
        if (EnemyType_SharesModels(e->type) == 0 || e->type != type1) {
            continue;
        }
        if (gWorldState.area[3][e->room] != *area1) {
            continue;
        }
        if (e->always == 0 && e->room != room) {
            continue;
        }
        if (!(gWorldState.setFlags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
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
            gRoomEnemyKinds.models[1][nm++] = gWorldState.model[1][*area1];
        } else {
            found = 0;
            for (j = 0; j < nm; j++) {
                if (gRoomEnemyKinds.models[1][j] == gWorldState.model[1][*area1]) {
                    found = 1;
                }
            }
            if (found == 0) {
                gRoomEnemyKinds.models[1][nm++] = gWorldState.model[1][*area1];
            }
        }
    }
    gWorldState.prevArea[1] = cur;
}

/* EnemySet_IsInPlayersArea: says whether a set of enemies belongs to the part of the level the player is in.

   Why. A level's rooms are grouped into areas, and only the enemies of the area around the player are kept alive.
   The level can have two kinds of enemy loaded at once ("group A" and "group B": say, zombies and crows), and each
   kind has its own way of grouping the rooms into areas.
   When the game runs it: as a room is entered, for each set of enemies that may appear anywhere (placement.c).
   In: e, one set of enemies from the level's list: its kind (type) and the room it is placed in.
   Out: 1 when the set is of group A's or group B's kind and its room is in the same area, by that group's grouping,
   as the room the player is in. 0 otherwise: the set is left out.

   Games: File 1 only.
   Versions: Japanese. */
s32 EnemySet_IsInPlayersArea(EnemySet *e) {
    /* Group A: its kind is type[0], and its room-to-area table is area[2] (tables 0 and 1 are for other uses). */
    if (e->type == gWorldState.type[0] && gWorldState.area[2][gOptions.room] == gWorldState.area[2][e->room]) {
        return 1;
    }
    /* Group B: kind type[1], table area[3]. */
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
