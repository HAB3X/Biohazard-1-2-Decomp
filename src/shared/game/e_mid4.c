/* GAME.BIN: support-surface snap and child-rotation effect shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

/* The actor's support direction, which object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 dir[3];
} SupportView;



void adjust_child_position_relative_to_camera_candidate(Obj250L *e, f32 s, void *part);
s32 func_00620530(Obj250L *p);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
u8 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Traces a segment from 50 units along the actor's support direction to 100 units against it and, when it hits a floor contact, snaps the actor to the hit and copies that position to its previous position. */
void snap_actor_to_surface(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];
    SupportView *v = (SupportView *)o;

    from[0] = o->unk38[0] + 50.0f * v->dir[0];
    from[1] = o->unk38[1] + v->dir[1];
    from[2] = o->unk38[2] + 50.0f * v->dir[2];
    to[0] = o->unk38[0] - 100.0f * v->dir[0];
    to[1] = o->unk38[1] - v->dir[1];
    to[2] = o->unk38[2] - 100.0f * v->dir[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_3404F0(o->unk38, hit, v->dir);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    }
}

/* Waits hidden until its delay ends, then every frame samples each child part's transform and, for the parts that changed, corrects their position relative to the camera; ends once its lifetime runs out. */
void tick_child_rotation_effect(Obj250L *e) {
    u8 *base;
    u8 changed;
    void *part;
    s32 frames;
    s32 i;

    if (e->unk8[0] == 0) {
        frames = e->unkC - 1;
        e->unkC = frames;
        if ((s16)frames > 0) {
            e->unk1 = 0;
            return;
        }
        e->unk8[0]++;
        e->unk1 = 1;
    }
    e->unkE -= 2;
    base = (u8 *)e->partIds;
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    for (i = 0; i < e->nparts; i++) {
        part = *(void **)(base + i * 4 + 0x20);
        changed = sample_child_transform_into_matrix_work_candidate(e, part, *(s16 *)(base + i * 2));
        e->unkF4[i] = changed;
        if (changed & 0xFF) {
            adjust_child_position_relative_to_camera_candidate(e, e->unkF0, part);
        }
    }
    e->unk10 += 2;
}
