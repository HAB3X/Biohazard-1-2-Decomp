// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): contact traces against the room's two collision grids. */

#include "common.h"

s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5, u8 *kind);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flmatMakeLookAt(f32 *m, const f32 *eye, const f32 *at, const f32 *up);

/* Traces the segment from..to against grid A and then grid B. Returns 1 (grid A) or 2 (grid B) when the end was cut short, with
   the hit point in hit, and builds the basis matrix of the surface it hit (grid A hits with the flag 2 set get none). */
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, f32 *basis) {
    u8 kindB;
    s32 kindA;
    Vec3 normalA;
    Vec3 normalB;
    Vec3 end;
    Vec3 dir;
    Vec3 up;
    u8 result = 0;

    end = *(Vec3 *)to;
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(from, &end.x, hit, &normalA.x, 0x2FFFF, 0, &kindA) == 1) {
        result = 1;
        end = *(Vec3 *)hit;
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(from, &end.x, hit, &normalB.x, 0, 0, &kindB) == 1) {
        result = 2;
        end = *(Vec3 *)hit;
    }
    switch (result) {
    case 1:
        if (!(kindA & 2)) {
            func_003404F0(&dir.x, hit, &normalA.x);
            up.x = 0;
            up.y = 1.0f;
            up.z = 0;
            flmatMakeLookAt(basis, &dir.x, hit, &up.x);
            basis[14] = 0;
            basis[13] = 0;
            basis[12] = 0;
        }
        break;
    case 2:
        func_003404F0(&dir.x, hit, &normalB.x);
        up.x = 0;
        up.y = 0;
        up.z = 1.0f;
        flmatMakeLookAt(basis, &dir.x, hit, &up.x);
        basis[14] = 0;
        basis[13] = 0;
        basis[12] = 0;
        break;
    }
    return result;
}
