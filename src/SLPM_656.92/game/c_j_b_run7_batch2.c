#include "common.h"
#include "ver.h"
#include "thing.h"

void activate_actor_animation_track_banks(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
typedef struct {
    f32 v[4];
} Quad;
extern Quad *D_0023B028;
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);

void initialize_actor_parity_idle_motion64_and_shape_candidate(Thing *t) {
    Quad *p;

    t->act[0]++;
    t->visible = 1;
    FIELD(t, s8, VER(0x553, 0x54F)) = 0;
    t->unkF0 = 1.0f;
    FIELD(t, s8, VER(0xC80, 0xC9C)) = 0;
    p = D_0023B028;
    FIELD(t, Quad, VER(0xC70, 0xC8C)) = *p;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, VER(0xC70, 0xC8C));
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
    t->unk190 = 0x20FFFF;
    FIELD(t, u32, 0x194) = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(t);
}
