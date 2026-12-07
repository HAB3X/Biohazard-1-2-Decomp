#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    s32 v;
    u8 pad[0x1C];
} Row20W;
typedef struct {
    s16 v;
    u8 pad[0x1E];
} Row20H;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF50[];
extern u8 D_4900F0[];
extern u8 D_4900F1[];
extern u8 D_4900F2[];
extern Row20W D_48EC70[];
extern Row20W D_48EC74[];
extern Row20H D_48EC78[];
extern Row20W D_48EC84[];
void restore_actor_saved_transform_and_clear_root_delta_command_work(Thing *t);
s32 func_0066E9B0(u8 *args);

s32 func_0066E9B0(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
    if (who == 4) {
        who = D_0048BF7D[0];
    }
    t = (Thing *)&D_00476DD0[who];
    FIELD(t, s8, 0xAD4) = 1;
    FIELD(t, u8, 0xAD5) = mode;
    switch (a) {
    case 0xF0:
        FIELD(t, f32, 0xABC) = D_48EC70[b].v;
        FIELD(t, f32, 0xAC0) = D_48EC84[b].v;
        FIELD(t, f32, 0xAC4) = D_48EC74[b].v;
        FIELD(t, s32, 0xAC8) = D_48EC78[b].v;
    case 0xF1:
        restore_actor_saved_transform_and_clear_root_delta_command_work(t);
        break;
    default:
        D_4900F0[who * 3] = 0;
        D_4900F1[who * 3] = a;
        D_4900F2[who * 3] = b;
        break;
    }
    if (t->kind == D_0048BF7D[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}
