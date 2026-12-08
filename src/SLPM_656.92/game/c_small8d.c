/* GAME.BIN (File 2): effect starters that turn the spawn by a random angle. */

#include "common.h"
#include "object.h"
#include "effect.h"

u16 func_001ADEF0(s32 a);
void flmatRotY33(f32 a, f32 *m);
void flmatInit(f32 *m);
f32 turn65536_units_to_radians_single_wrap(u16 a);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void count_down_effect_callback_delay_then_install_and_run_standard_sampler(Obj250L *e);
extern u8 D_0071F5A2[];

/* Starts effect 0x62 at ofs with a random turn about Y, counting down `life` first, scaled by scale unless that is 1. */
void func_005B10D0(f32 *ofs, s16 life, f32 scale) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33(turn65536_units_to_radians_single_wrap(func_001ADEF0(1)), (f32 *)&m);
    fx = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, D_0071F5A2[0], 0x62, 0, 0x1A193,
        count_down_effect_callback_delay_then_install_and_run_standard_sampler);
    if (fx != NULL) {
        fx->unkC = life;
        if (scale != 1.0f) {
            fx->unkB4[2] = scale;
            fx->unkB4[1] = scale;
            fx->unkB4[0] = scale;
            fx->unk23E = 4;
        }
    }
}
