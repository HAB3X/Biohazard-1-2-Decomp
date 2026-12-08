#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00760632[];
typedef struct {
    f32 v[3];
} V3;
extern void (*D_0073F160[])(Thing *);
void enqueue_work_pointer_with_tags2_7(Thing *t);

/* Tells whether the record's byte is one of eleven values. */
s32 func_007140B0(u16 idx) {
    s32 r = 0;

    switch (D_00760632[idx * 0x60]) {
    case 4:
    case 0x11:
    case 0x22:
    case 0x25:
    case 0x2E:
    case 0x35:
    case 0x36:
    case 0x39:
    case 0x3A:
    case 0x3C:
    case 0x3D:
        r = 1;
        break;
    }
    return r;
}

/* Runs the handler for the actor's action, flags it when it is dead or has no model, and queues it for drawing. */
void func_006B4CA0(Thing *t) {
    t->unk54A = 0x13;
    t->unkBA5 = 1;
    D_0073F160[t->act[0]](t);
    if (FIELD(t, u32, 0x1A8) == 0) {
        (*(u16 *)((s32)t + 0x546)) |= 4;
    } else if (t->hp <= 0) {
        (*(u16 *)((s32)t + 0x546)) |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
    *(V3 *)t->pos = *(V3 *)((u8 *)t + 0x44);
}
