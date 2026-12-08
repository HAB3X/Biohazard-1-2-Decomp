#include "common.h"
#include "object.h"
#include "effect.h"

extern void (*D_0074EC50[])(DrawObjFull *o);
void func_00604750(DrawObjFull *o, f32 c, s32 a, f32 d, s32 b);
void func_006F3020(DrawObjFull *o);

/* Picks the actor's target and runs the handler for its current substate. */
void func_006F3020(DrawObjFull *o) {
    func_00604750(o, FIELD(o, f32, 0xbe4), FIELD(o, s32, 0xca8), FIELD(o, f32, 0xbe8), 0xa);
    D_0074EC50[o->act[1]](o);
}
