#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad94[0xBE6 - 0x94];
    s16 savedYaw;
    u8 padBE8[0xF90 - 0xBE8];
    u32 ctrl;
} YawView;

s32 turn_actor_yaw_from_f80_and_snap(YawView *o);

/* Turns the actor left or right by 0x800 for the pressed buttons and snaps it to its saved facing when it is
   close. */
s32 turn_actor_yaw_from_f80_and_snap(YawView *o) {
    if (o->ctrl & 8) {
        o->yaw -= 0x800;
    }
    if (o->ctrl & 4) {
        o->yaw += 0x800;
    }
    if (flAbs((f32)(o->savedYaw - o->yaw)) < 2048.0f) {
        o->yaw = o->savedYaw;
    }
    return 0;
}
