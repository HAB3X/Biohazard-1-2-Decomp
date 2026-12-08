/* GAME.BIN (File 2): motion starts and surface effect spawns. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_005BA250(Obj250L *fx);
void update_effect_with_random_yaw(Obj250L *e);

/* Puts a surface mark effect (0x89) 2 above the level-81 floor found below pos, when there is one. */
void spawn_surface_effect89(f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 300.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81) {
        p.y += 2.0f;
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)&p, 0xFF, 0x89, 0, 0x1A193, update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x80;
            func_005BA250(fx);
        }
    }
}

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_00628840(void *fx);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *fx, f32 a, f32 b, f32 c);
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;

/* Puts a marker effect (0x1E, 3 above the floor) under pos when the thing is at or below the level-81 floor found
   200 above pos, tinted and held for 300. */
void func_005B1E80(DrawObjFull *t, f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 200.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81 && t->unk38[1] <= p.y) {
        p.y += 3.0f;
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)&p, 0xFF, 0x1E, 0, 0x1A193, func_00628840);
        if (fx != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(fx, D_00239CF0, 0.0f, 0.0f);
            FIELD(fx, f32, 0xA8) = D_00239D80;
            fx->unk23E |= 0x100;
            fx->unkC = 0;
            fx->unk12 = 0x12C;
            fx->unkF0 = D_00239CCC;
        }
    }
}
