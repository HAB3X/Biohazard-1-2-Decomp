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

void func_00347830(DrawObjFull *o);
void queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(DrawObjFull *o);
void choose_actor_auxiliary_geometry_or_ground_effect_by_four_packed_policies_candidate(DrawObjFull *o);

void choose_actor_auxiliary_geometry_or_ground_effect_by_four_packed_policies_candidate(DrawObjFull *o) {
    s32 m;

    switch (o->type) {
    case 0:
        if (o->unkBB4 != 0) {
            m = D_00305FA0.shadows & 3;
            if (m == 0 || m == 2) {
                queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
            }
        } else if (o->kind == D_0048BF60.unk1D) {
            m = D_00305FA0.shadows & 3;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    func_00347830(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
            }
        } else {
            m = (D_00305FA0.shadows & 0xC) >> 2;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    func_00347830(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
            }
        }
        break;
    case 1:
        if (((Slot1468 *)o->model)->unk1460 != NULL) {
            m = (D_00305FA0.shadows & 0x30) >> 4;
            if (m == 0) {
                func_00347830(o);
            } else if (m == 2) {
                queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
            }
        }
        break;
    case 2:
        m = (D_00305FA0.shadows & 0xC0) >> 6;
        if (m == 0) {
            if (D_00357500[o->kind].defs[FIELD(o, u16, 0xBD2)].hasData == 0 || ((Slot1468 *)o->model)->unk1460 == NULL) {
                queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
            } else {
                func_00347830(o);
            }
        } else if (m == 2) {
            queue_ground_projected_effect_from_positive_collision_shape_and_nearby_floor_candidate(o);
        }
        break;
    }
}
