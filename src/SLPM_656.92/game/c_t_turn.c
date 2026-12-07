// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;
extern s8 D_0048BF88[];
extern NpcModelScale D_006E2490[];
extern f32 D_00239E8C;
extern f32 D_00239E90;
void Npc_WayWalkTo(DrawObjFull *o);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);
void Char_RunKindStep(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);

/* The collision sphere (0x1AC): keeps last frame's, then moves it towards its target (0xCB8)
   over the frames left in 0xCB2. */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (D_0048BF88[0] && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->unk38[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->unkAA8 * (o->unkB4[1] / (o->unkBB4 ? D_006E2490[o->unkBB4 - 1].scale : D_006E6CB0[o->unkB98][0]));
        break;
    case 2:
        s = o->unkAA8;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}

void Npc_WayWalkTo(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, &o->unkFDC[1], 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, &o->unkFDC[1], 0x600);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 3;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, &o->unkFDC[1]) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 0);
        Char_RunKindStep(o);
        break;
    }
}

void Char_TurnToward(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_346C50(o->unk38, &o->unkFDC[1]);
        break;
    case 1:
        step = 0x400;
        target = func_346C50(o->unk38, &o->unkFDC[1]);
        break;
    case 2:
        step = 0x400;
        target = func_346C50(o->unk38, &o->unkFDC[1]) + 0x7FFF + 1;
        break;
    }
    d = (u32)((s16)((target - o->unk92) & 0xFFFF) *
              plFCVFcurveInterpolateHermite(flAbs((s16)(target - o->unk92)) / 32768.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
                                            0.0f));
    ds = d;
    if (flAbs(ds) < step) {
        o->unk92 += ds;
    } else if (d < 0x8000) {
        o->unk92 += (s16)step;
    } else {
        o->unk92 -= (s16)step;
    }
}
