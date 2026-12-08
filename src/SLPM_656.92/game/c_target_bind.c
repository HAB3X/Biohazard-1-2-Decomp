// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): how an enemy picks a target and primes its score-hold timers. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"

typedef struct {
    u8 pad0[3];
    u8 kind;            /* 0x003 */
    u8 pad4[0x24 - 4];
    void *target;       /* 0x024 */
    u8 pad28[0x11C - 0x28];
    void *cached;       /* 0x11C */
    u8 pad120[0x1E2 - 0x120];
    u16 room;           /* 0x1E2 */
    u8 pad1E4[0xBB0 - 0x1E4];
    u8 slot;            /* 0xBB0 */
    u8 padBB1[3];
    u8 isNpc;           /* 0xBB4 */
    u8 padBB5[0xC00 - 0xBB5];
    s16 hold[2][10];    /* 0xC00 */
    u8 padC28[0xC42 - 0xC28];
    u8 targetClass;     /* 0xC42 */
    u8 targetKind;      /* 0xC43 */
    u8 padC44[0xC4E - 0xC44];
    s16 holdA;          /* 0xC4E */
    s16 holdB;          /* 0xC50 */
    u8 padC52[0xCB0 - 0xC52];
    s32 flags;          /* 0xCB0 */
} Binder;

typedef struct {
    s8 active;          /* 0x000 */
    u8 pad1;
    u8 type;            /* 0x002 */
    u8 kind;            /* 0x003 */
    u8 pad4[2];
    u8 index;           /* 0x006 */
    u8 pad7[0x1E2 - 7];
    u16 room;           /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    s32 status;         /* 0xBB8 */
    u8 padBBC[0xCF0 - 0xBBC];
    u32 unkCF0;         /* 0xCF0 */
} Candidate;

extern u8 D_0071A075[];
extern u8 D_00737A90[];
extern DrawObjFull D_00476DD0[];
extern Npc D_003E8230[];
extern u8 D_0023BF7C;

u8 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(void);
s16 func_001ADEF0(s32 n);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void func_006050D0(DrawObjFull *o, s32 slot);

/* An enemy that is allowed to (not already holding a target, not a partner, the dice under `chance` out of 32) takes its cached
   candidate as its target when that candidate is in the same room, in play and not out of the game, and starts the score-hold
   timers against it. Returns 1 when it did. */
s32 bind_cached_target(Binder *o, s32 chance) {
    Candidate *c;
    u8 slot;

    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate() == 0) {
        return 0;
    }
    if (o->flags & 0x20) {
        return 0;
    }
    if (o->isNpc == 1) {
        return 0;
    }
    if (((u16)func_001ADEF0(1) & 0x1F) >= (u8)chance) {
        return 0;
    }
    c = (Candidate *)o->cached;
    if (c->room != o->room) {
        return 0;
    }
    if (c->type != 0 && c->type != 1) {
        return 0;
    }
    if (c->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame((DrawObjFull *)c, 0) != 0) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate((DrawObjFull *)c) != 0) {
        return 0;
    }
    if (c->status & 8) {
        return 0;
    }
    if (!(c->unkCF0 & 0xFF000000)) {
        return 0;
    }
    o->target = c;
    o->flags |= 0x20;
    slot = o->slot;
    D_0071A075[slot * 0x60] |= 0x20;
    func_006050D0((DrawObjFull *)o, slot);
    o->targetKind = c->kind;
    if (c->type == 0) {
        o->target = &D_00476DD0[c->index];
        o->targetClass = 0;
    } else {
        o->target = &D_003E8230[c->index];
        o->targetClass = 1;
    }
    o->hold[o->targetClass][o->targetKind] = 0x1FFF;
    o->holdA = (s16)D_00737A90[o->kind] * (s16)(60 / D_0023BF7C);
    o->holdB = 300 / D_0023BF7C;
    return 1;
}
