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
void enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(Thing *t);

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

void func_006B4CA0(Thing *t) {
    FIELD(t, u16, 0x546) = 0x13;
    FIELD(t, u8, 0xBBD) = 1;
    D_0073F160[t->act[0]](t);
    if (FIELD(t, u32, 0x1A8) == 0) {
        (*(u16 *)((s32)t + 0x546)) |= 4;
    } else if (FIELD(t, s16, 0x540) <= 0) {
        (*(u16 *)((s32)t + 0x546)) |= 4;
    }
    enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(t);
    *(V3 *)t->pos = *(V3 *)((u8 *)t + 0x44);
}
