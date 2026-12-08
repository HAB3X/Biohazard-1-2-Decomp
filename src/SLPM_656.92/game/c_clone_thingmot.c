#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;
void func_0065A050(Thing *t, f32 h, f32 v);

/* Sets the actor's step speed and the number of frames to reach a target height from a speed and a height. */
void func_0065A050(Thing *t, f32 h, f32 v) {
    f32 step = D_0023BF7C;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v;
    t->unkD0 = step;
    t->unkE = (v + func_00341860(v * v + 2.0f * step * h)) / step;
}
