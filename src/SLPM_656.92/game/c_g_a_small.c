#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
extern void (*D_0073CC00[])(DrawObjFull *o);
void func_00604750(DrawObjFull *o, f32 c, s32 a, f32 d, s32 b);

void func_006A6050(DrawObjFull *o);

/* Tracks the actor's target and runs the handler for its current substate. */
void func_006A6050(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xBE4), FIELD(o, s32, 0xCA8), FIELD(o, f32, 0xBE8), 0x18);
    D_0073CC00[o->act[1]](o);
}
