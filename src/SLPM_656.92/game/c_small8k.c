/* GAME.BIN (File 2): effect starters driven by a small request record. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "game.h"

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void update_effect_with_random_yaw(Obj250L *e);
void count_down_effect_callback_delay(Obj250L *e);
void func_005B2C80(f32 *pos, s16 life, s32 a, s32 b, f32 scale);
extern u8 D_0071F5C1[];
extern u8 D_0071F602[];
extern u8 D_0071F581[];

/* A request to start an effect: its kind, where, and how long. */
typedef struct {
    s32 kind;           /* 0x00: 0, 1 or 2 */
    s32 pos[3];         /* 0x04 */
    s16 life;           /* 0x10 */
} EffectRequest;

/* Starts the effect group a request names: kind 0 the one func_005B2C80 makes, kind 1 effects 0x81 and 0xC2 (the second
   held for 3), kind 2 effect 0x41 counting down 0x1A. */
void func_005B3A50(EffectRequest *req) {
    f32 at[3];
    Obj250L *fx;
    s32 kind = req->kind;
    s16 life;

    at[0] = req->pos[0];
    at[1] = req->pos[1];
    at[2] = req->pos[2];
    life = req->life;
    switch (kind) {
    case 0:
        func_005B2C80(at, life, 1, 1, 1.0f);
        break;
    case 1:
        create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F5C1[0], 0x81, 0, 0x1A193,
            update_effect_with_random_yaw);
        fx = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, at, D_0071F602[0], 0xC2, 0, 0x1A193);
        if (fx != NULL) {
            fx->unkC = 3;
        }
        break;
    case 2:
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F581[0], 0x41, 0, 0x1A193,
            count_down_effect_callback_delay);
        if (fx != NULL) {
            fx->unkC = 0x1A;
        }
        break;
    }
}

u16 func_001ADEF0(s32 a);
void flvecApplyMat33_2(f32 *v, const f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
extern f32 D_00306338[];
extern u8 D_0071F5A2[];

/* Starts effect 0x62 at a random point near the matrix: 42 plus 0 to 15 across and 109 plus 0 to 31 up, turned by the
   matrix and moved by its translation, then moved 30 along the direction func_00340410 finds from D_00306338. */
void func_005B3BF0(Mat44 *m) {
    f32 at[3];
    f32 dir[3];
    u16 r;

    r = func_001ADEF0(1);
    at[0] = 42.0f + (r & 0xF);
    at[1] = 109.0f + ((r >> 8) & 0x1F);
    at[2] = 0.0f;
    flvecApplyMat33_2(at, (f32 *)m);
    at[0] += ((f32 *)m)[12];
    at[1] += ((f32 *)m)[13];
    at[2] += ((f32 *)m)[14];
    func_00340410(dir, D_00306338, at);
    func_00340FC0(30.0f, dir, at, at);
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, at, D_0071F5A2[0], 0x62, 0, 0x1A193);
}

void flmatInit(f32 *m);
void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* Starts three ground effects (0x28 with a random spin, 0x29, 0x2A) 1 above the floor under the thing's point moved by
   ofs, all turned a quarter about X and Y. */
void func_005B3F50(DrawObjFull *o, f32 *ofs) {
    Mat44 m;
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    func_00340210(0x4000, 0x4000, 0, &m);
    func_003404F0(at, o->unk38, ofs);
    at[1] += 100.0f;
    at[1] = 1.0f + Coll_GetFloorHeight(at, &kind, 0xFF);
    fx = create_child_render_work_and_optional_parent_matrix_candidate(&m, at, -1, 0x28, 0, 0x1A193, update_effect_with_random_yaw);
    if (fx != NULL) {
        FIELD(fx, s16, 0x94) = func_001ADEF0(1);
        fx->unk23E = 2;
    }
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, -1, 0x29, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x2A, 0, 0x1A193);
}
