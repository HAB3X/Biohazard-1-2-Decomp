// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_get_step_to_f2.c */
/* How far File 2 moves a character in a frame. */

#include "common.h"
#include "char_get_step_to_f2.h"

/* Works out the step of each frame to reach a place in so many frames. One that is too far away is put there at once.
   File 2 only. */
void Char_GetStepTo(SteppingPerson *o, f32 *to, f32 *step, u32 frames) {
    Vec3 d;

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    ((f32 *)&d)[0] = to[0] - o->pos[0];
    ((f32 *)&d)[1] = to[1] - o->pos[1];
    ((f32 *)&d)[2] = to[2] - o->pos[2];
    if (!(Math_SafeSqrt(((f32 *)&d)[0] * ((f32 *)&d)[0] + d.y * d.y + d.z * d.z) <= 500.0f)) {
        o->pos[0] = to[0];
        o->pos[1] = to[1];
        o->pos[2] = to[2];
        ((f32 *)&d)[0] = 0.0f;
        ((f32 *)&d)[1] = 0.0f;
        ((f32 *)&d)[2] = 0.0f;
    }
    ((f32 *)&d)[0] /= (f32)frames;
    ((f32 *)&d)[1] /= (f32)frames;
    ((f32 *)&d)[2] /= (f32)frames;
    *(Vec3 *)step = d;
}
