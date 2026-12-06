// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "gamedecl.h"

extern s8 D_0048BF88[];
extern u8 func_00343340[];
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void rebuild_actor_horizontal_collision_summary_from_shape_descriptor_candidate(DrawObjFull *o);
void queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(DrawObjFull *o);

void queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    if (o->unk1A8 != 0 && (f32)((s16 *)o->unk1A8)[1] > 0.0f && D_0048BF88[0] == 0) {
        rebuild_actor_horizontal_collision_summary_from_shape_descriptor_candidate(o);
        p[0] = o->unk19C;
        p[2] = o->unk1A0;
        p[1] = 50.0f + o->unk38[1];
        p[1] = Coll_GetFloorHeight(p, &kind, 0xFF);
        if (p[1] < 10.0f + o->unk38[1]) {
            p[1] += 3.0f;
            enqueue_callback_work_by_camera_distance_candidate(func_00343340, o, p);
        }
    }
}
