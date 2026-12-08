#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"

typedef struct {
    f32 head[8]; /* 0x00 */
    Vec3 pos; /* 0x20 */
    f32 tail[2]; /* 0x2C */
} LightDef;

typedef struct {
    u8 pad0[0x24];
    void *aux; /* 0x24 */
    s32 primary; /* 0x28 */
} LightTask;

typedef struct {
    u8 pad0[4];
    u8 unk4; /* 0x04 */
    u8 pad5[0x17];
    s16 unk1C; /* 0x1C */
    u8 pad1E[0x27];
    u8 unk45; /* 0x45 */
    u8 pad46[0x18];
    u8 unk5E; /* 0x5E */
    u8 pad5F;
} PlayerRow;

typedef struct {
    u16 id; /* 0x00 */
    u8 pad2[2];
    u32 flag; /* 0x04 */
} ItemFlagOp;

typedef struct {
    s8 kind; /* 0x00 */
    u8 pad1[3];
    s16 key; /* 0x04 */
    u8 pad6[2];
    s8 who; /* 0x08 */
} NpcOpArgs;

extern u8 D_0048BF7D[];
extern u32 D_24AFCC;
extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
extern LightDef D_0072D980;
extern LightDef D_0072DA40;
extern PlayerRow D_0071A030[];
#define D_0049135E (*(u8 *)0x49135E)
#define D_00491192 (*(u8 *)0x491192)
extern NpcRecord D_003614F0[];
void *create_callback_task(void *owner, void *fn);
s32 return_disabled_resident_feature_query_zero_candidate(s32 id);
s32 allocate_lighting_primary_record_with_optional_payload_and_two_tags_candidate(LightDef *def, u8 group, u8 kind);
void *allocate_lighting_auxiliary_record_and_optionally_copy_52_byte_payload_candidate(LightDef *def, u8 group);
void func_005A8F20(void);
void func_005A90B0(void);
/* match: no prototype, one caller passes one argument and another two. */
s32 func_0068BDF0();
s32 Char_FindItemSlot(ActorF2 *a, u16 id, u8 who);

static inline s32 IdS32(s32 v) {
    return v;
}

/* Script op: sets or clears the event flag at +4 by whether the local player's character holds the item at +0; always returns 0. */
s32 func_00673ED0(ItemFlagOp *op) {
    u8 who;
    u16 id;
    u32 flag;
    ActorF2 *player;
    u32 *word;
    u32 idx;
    u32 bit;
    u32 mask;

    who = D_0048BF7D[0];
    id = op->id;
    flag = op->flag;
    player = (ActorF2 *)(D_00476DD0 + who * 0x1100);
    if (player == NULL || player->active == 0 || player->unkBB4 != 0) {
        return 0;
    }
    if (Char_FindItemSlot(player, id, who) & 0xFF) {
        idx = flag >> 5;
        bit = flag & 0x1F;
        mask = 1 << bit;
        word = (u32 *)&D_0048AC10 + idx;
        *word |= mask;
    } else {
        idx = flag >> 5;
        bit = flag & 0x1F;
        mask = ~(1 << bit);
        word = (u32 *)&D_0048AC10 + idx;
        *word &= mask;
    }
    return 0;
}

/* Script op: for each placed character record of the given kind and variant that holds an item whose id key matches the one at +4, makes that item the one it holds; always returns 0. */
s32 func_0066D420(NpcOpArgs *op) {
    s32 i;
    s32 j;
    s16 key;
    s8 kind;
    s8 who;
    NpcRecord *r;
    u8 item;

    kind = op->kind;
    key = op->key;
    who = op->who;
    if (kind < 0 || key < 0) {
        return 0;
    }
    r = D_003614F0;
    for (i = 0; i < 0x40; i++, r++) {
        if (r->used != 0 && r->unk4 == kind && r->unk3 == who) {
            for (j = 0; j < 4; j++) {
                item = r->unk4C[j];
                if (item != 0 && key == D_003967D0[item].unk6) {
                    r->unk50 = item;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Returns 1 when the actor has a target no more than a hundred units above it and without any of the flags 0x8DC8, its entry in the table at 0xC00 is at least 4000, and its state byte at 8 is neither 0 nor 2; otherwise 0. */
s8 func_00687720(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target == NULL) {
        return 0;
    }
    /* match: the table is read through an integer sum, with an identity inline on the actor, to get the original's operand order */
    if (*(s16 *)(a->unkC43 * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
        return 0;
    }
    if (a->act[0] == 0) {
        return 0;
    }
    if (a->act[0] == 2) {
        return 0;
    }
    if ((s32)(100.0f + a->pos[1]) < (s32)target->pos[1]) {
        return 0;
    }
    return !((target->unkBB8 & 0x8DC8) != 0);
}

/* Returns 1 when the actors standing in the room object (counted by its bit mask, an actor with state 1 counting double) add up to at least its first limit and no more than its second, otherwise 0. */
s32 func_0068BC10(s32 id) {
    u32 i;
    s32 count;
    s32 weight;
    RoomObjRec *r;

    count = 0;
    r = &D_00395720[(u8)id & 0x1F];
    weight = 0;
    if (r->used == 0) {
        return 0;
    }
    for (i = 0; i < D_24AFCC; i++) {
        if (r->unk27 & (1 << i)) {
            count++;
            weight += ((ActorF2 *)(D_00476DD0 + i * 0x1100))->unkBB0 == 1 ? 2 : 1;
        }
    }
    if (weight >= r->unk25 && count <= r->unk26) {
        return 1;
    }
    return 0;
}

/* Returns 1 when the room object is in use, not flagged 2 or 0x40, holds nothing in its byte at 0x1C and has no value at 0x28, and its limit at 0x24 is not below what func_0068BDF0 reports, otherwise 0. */
s32 func_0068AAE0(s32 id) {
    RoomObjRec *r;

    r = &D_00395720[(u8)id & 0x1F];
    if (r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if ((s8)func_0068BDF0(r) > r->unk24) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if (r->unk1C != 0) {
        return 0;
    }
    return r->unk28 == 0;
}

/* Returns half of the room object's signed value at 0x1E when the object is in use, not flagged 2 or 0x40 and its limit at 0x24 is not below what func_0068BDF0 reports for the actor's byte at 3, otherwise 0. */
s8 func_0068AE00(s32 id, ActorF2 *a) {
    s8 half;
    RoomObjRec *r;

    half = 0;
    r = &D_00395720[(u8)id & 0x1F];
    if (r == NULL || r->used == 0) {
        return 0;
    }
    if (r->flags & 2) {
        return 0;
    }
    if (r->flags & 0x40) {
        return 0;
    }
    if ((s8)func_0068BDF0(r, a->kind) <= r->unk24) {
        half = r->value / 2;
    }
    return half;
}

/* Starts a light task at the given position: copies the light definition, and when the resident feature query allows it, creates the task and gives it a primary and an auxiliary light record for the actor's group. */
void func_0068DCC0(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072D980;
    if (return_disabled_resident_feature_query_zero_candidate(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A8F20)) != NULL) {
            task->primary = allocate_lighting_primary_record_with_optional_payload_and_two_tags_candidate(&def, a->unk175, 0);
            task->aux = allocate_lighting_auxiliary_record_and_optionally_copy_52_byte_payload_candidate(&def, a->unk175);
        }
    }
}

/* Starts a light task at the given position: copies the light definition, and when the resident feature query allows it, creates the task, gives it a primary light record for the actor's group and remembers the actor. */
void func_0068DF60(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DA40;
    if (return_disabled_resident_feature_query_zero_candidate(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A90B0)) != NULL) {
            task->primary = allocate_lighting_primary_record_with_optional_payload_and_two_tags_candidate(&def, a->unk175, 0);
            task->aux = a;
        }
    }
}

/* Sets, in the byte at 0x491192, the bit of each player row whose id is flagged in the table at 0x10B4 and that is either out of health or has flag 1 in its byte at 0x45. */
void func_006975E0(void) {
    u16 i;
    u32 id;
    s32 count = D_0049135E;
    u32 word;
    PlayerRow *row;

    for (i = 0; i < count; i++) {
        row = &D_0071A030[i];
        id = row->unk4;
        word = *(u32 *)((u8 *)&D_0048AC10 + (id >> 5) * 4 + 0x10B4);
        if (word & (1 << (id & 0x1F))) {
            if (row->unk1C <= 0 || (row->unk45 & 1)) {
                D_00491192 |= (1 << row->unk5E) & 0xFF;
            }
        }
    }
}
