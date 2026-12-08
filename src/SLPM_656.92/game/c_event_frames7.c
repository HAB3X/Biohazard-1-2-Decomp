// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): animation-event effects. This caller passes no speed to the crossing test. */

#include "common.h"
#include "thing.h"

s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame);
void func_005B27F0(void *owner, s32 a, f32 *pos, s32 b, f32 speed);

/* When the animation event at `frame` is crossed, starts the effect at a copy of pos for the owner. */
void func_0056B5B0(s32 frame, Thing *t, void *owner, f32 *pos, s32 arg, f32 speed) {
    Vec3 p;

    p = *(Vec3 *)pos;
    if (animation_event_crosses_frame_candidate_00543460(t, 1, (f32)frame) != 0) {
        func_005B27F0(owner, 0, &p.x, arg, speed);
    }
}
