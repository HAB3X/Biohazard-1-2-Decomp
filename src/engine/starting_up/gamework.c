/* BOTH GAMES | engine > starting up > gamework.c */
/* The game's work memory for 3D models: part buffers (blocks of 0x98-byte model part records) handed out to owners, up
   to 100 of them; the scenario's player motions; and the kinds of enemy the room's enemy sets have, so their models can
   be loaded. Sizes are in bytes or in part records.
   Games: Both games.
   Versions: Japanese. */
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

/* Takes the game's model work memory (again): a heap checkpoint, then room for count part records (0x98 bytes each) and
   0x2B680 bytes more, cleared, and sets up the model caches. The game task's start-up and the Collection run it
   (GameTask_Init). Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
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

/* Answers a free part buffer of exactly count records handed out before, now given to owner, or NULL when there is
   none. record_pool_reserve tries it first. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Answers a part buffer of count records for owner: one handed out before and free again when there is one, else the
   next count records of the work memory. The debug prints (empty in the game) note memory not set up, all 100 buffers
   used, or not enough records left; the buffer is handed out anyway. The model loaders run it for each model. Name:
   worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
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

/* Clears the record of which player motion set is loaded, so the next room loads the scenario's set. Name: worked out
   from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void clear_two_shared_motion_bank_cursors(void) {
    D_0048B9B8[0] = 0;
    D_0048B9BA[0] = 0;
}

/* Does nothing with the model it is given.
   Games: Both games.
   Versions: Japanese. */
void func_001B1D30(Slot1468 *m) {
}

/* Loads the scenario's player motion set (D_0048B5B0, by room) when it differs from the one loaded, after letting go of
   the old one. The last step of a room's loading runs it (Room_FinishLoading). Name: worked out from what it does
   (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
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

/* Tidies the model work memory: finds the last of the 100 buffer places still owned and empties every place after it,
   taking their records off the count in use, so the free space at the end is whole again. Name: worked out from what it
   does (first given by a fan's label list).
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

/* Answers 1 when enemy type type shares its models with others (its bit in D_006D6150), else 0. Name: worked out from
   what it does.

   match: D_006D6150 is an array of plain (signed) int, so the mask is not converted and the compiler works the table's
   address out before the mask, as the original does (as u32 the mask comes first: 20 words differ). The parameter is a
   plain int and the result s8, like File 2's Enemy_IsTypeAllowed.

   Games: File 1 only.
   Versions: Japanese. */
inline s8 EnemyType_SharesModels(s32 type) {
    return BIT(D_006D6150, type) != 0;
}

/* Lists the enemy kinds (variants) and models the room's enemy sets have now, for the two enemy groups (two kinds of
   enemy can be loaded at once), keeping the lists before in prev*; D_0023BD84 and D_0023BD85 say the group's area
   changed. The last step of a room's loading runs it (Room_FinishLoading), so the right enemy models are loaded. The
   two groups are written out one after the other (File 2 has one function per group, f2_func_001B2B50). Name: worked
   out from what it does.

   match: read from the original's registers with the compiler's colouring rules (the value coloured first takes the
   lowest register, and a value that overlaps everything is coloured first): - the room and the enemy count are locals
   set once, in the first enemy loop's first part, and used by both groups (the original keeps them in $a0 and $v1
   through the whole function). The room is read under its second name gOptionsRoom, as the original reads the word
   again after `id`; - each group's type is a plain int local, and each group has its own type and area pointer (type0 /
   area0, type1 / area1), while cur, nk, nm, e and i are used again for the second group: the original has type, area
   and cur in the same registers in both halves, which a second use of one local does not give for type and area; - the
   loop's first part sets e, then i, then the area pointer; nk, nm, e, type, area, cur are declared in that order (the
   original's $s0, $t9, $t8, $t7, $t6, $t5); - the set's flag is tested as File 2 does (word & mask), the shared-models
   bit as mask & word.

   Games: File 1 only.
   Versions: Japanese. */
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

    /* Group A (type[0], areas from table 2): note whether the area changed and keep the old lists. */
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
    /* Each set of group A's kind whose room is in the player's area, that is here (or always placed) and switched on:
       add its variant and its area's model, each once. */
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
    /* Group B (type[1], table 3): the same. */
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
   Name: worked out from what it does (first given by a fan's label list).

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

/* Gives the model work memory back (to its heap checkpoint), when it is taken. release_cached_models runs it. Name:
   worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_model_part_arena(void) {
    if (gOptions.unk10[3] != 0) {
        pop_front_arena_checkpoint(gModelPartPool.mark);
        memset(&gModelPartPool, 0, sizeof(GameWork));
        gOptions.unk10[3] = 0;
    }
}
