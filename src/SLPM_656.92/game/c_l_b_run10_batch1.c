#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"

typedef struct {
    u8 pad[0xD18];
    f32 dir[3];
} DirView;
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_0062B880(Thing *t);

void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_0062B880(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    DirView *v = (DirView *)t;

    to[0] = t->pos[0] - 100.0f * v->dir[0];
    to[1] = t->pos[1] - v->dir[1];
    to[2] = t->pos[2] - 100.0f * v->dir[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, v->dir);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}
