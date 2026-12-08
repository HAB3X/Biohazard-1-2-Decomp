/* GAME.BIN (File 2 only): small functions of File 2's own code. */
#include "common.h"
#include "thing.h"
#include "object.h"
typedef struct {
    u8 pad0[0xC];
    s32 yaw;            /* 0x0C */
    s32 x;              /* 0x10 */
    s32 y;              /* 0x14 */
    s32 z;              /* 0x18 */
    u8 unk1C[4];
    u8 unk20;           /* 0x20 */
} PosRec;
extern Thing *D_24B1F4;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

void func_005B29C0(Thing *t, s32 a);

void func_006ECD30(Thing *t, PosRec *r);

void func_006EC7E0(Thing *t, PosRec *r);

extern Thing *D_24B264;

/* Tells whether the line from the actor to the player is blocked on grid 0. */
s32 func_0069F0D0(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, D_24B1F4->pos, 0x20FFFF, 0, &hit) != 0;
}

/* When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the
   timer. */
void func_005B8F80(Thing *t) {
    if (*(s16 *)((s32)t + 0xC) != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        FIELD(t, s16, 0xC) = 0;
    }
}

/* Fills a record with the actor's position and facing and passes it on. */
void func_006EC4A0(Thing *t, PosRec *r) {
    r->x = (s32)t->pos[0];
    r->y = (s32)t->pos[1];
    r->z = (s32)t->pos[2];
    r->yaw = t->rot[1];
    func_006ECD30(t, r);
}

/* Fills a record with the actor's position, facing and a value and passes it on. */
void func_006EC020(Thing *t, PosRec *r) {
    r->x = (s32)t->pos[0];
    r->y = (s32)t->pos[1];
    r->z = (s32)t->pos[2];
    r->yaw = t->rot[1];
    r->unk20 = t->unkBA3;
    func_006EC7E0(t, r);
}

/* Tells whether the line from the actor to the player is blocked on grid 0. */
s32 func_006D5050(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, D_24B264->pos, 0x20FFFF, 0, &hit) != 0;
}

/* When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the
   timer. */
void func_006F64C0(Thing *t) {
    if (*(s16 *)((s32)t + 0xC) != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        FIELD(t, s16, 0xC) = 0;
    }
}

/* Fills a record with the actor's position and facing and passes it on. */
void func_006ED170(Thing *t, PosRec *r) {
    r->x = (s32)t->pos[0];
    r->y = (s32)t->pos[1];
    r->z = (s32)t->pos[2];
    r->yaw = t->rot[1];
    func_006ED330(t, r);
}

/* Fills a record with the actor's position, facing and a value and passes it on. */
void func_006EC250(Thing *t, PosRec *r) {
    r->x = (s32)t->pos[0];
    r->y = (s32)t->pos[1];
    r->z = (s32)t->pos[2];
    r->yaw = t->rot[1];
    r->unk20 = t->unkBA3;
    func_006ECA70(t, r);
}
