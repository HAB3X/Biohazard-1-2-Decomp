#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCEC - 0x4F0];
    f32 start;          /* 0xCEC */
} StepView;

void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->unkB98 != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (D_00306590.unkC != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}
