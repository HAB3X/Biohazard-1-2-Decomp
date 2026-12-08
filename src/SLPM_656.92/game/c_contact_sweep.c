// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2's copy of the contact point sweep (File 2 checks flag 0x40 for the actor grid, flag 0x20 for the scene grid and a per-room table). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x50 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;
typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;
typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;
static inline s32 IdS32(s32 v) { return v; }
static inline f32 IdF32(f32 v) { return v; }
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 func_0054A860(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit, f32 *nrm, u32 mask, s32 b, u32 *flags);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(ContactRec *rec, f32 *a, f32 *b, f32 *c, s32 kind);
extern u8 D_004747C1[];
extern s16 D_004776E0[][32];

/* Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now:
   against the actor grid (kind 1, twice with different masks) and then the scene grid (kind 2); a hit sets rec->hit and *hit, an
   actor of type 9 is told the hit position and normal, and the scene hit kind 0x81 marks it. Returns 1 or 2 for the grid a-contact kinds that
   the caller reacts to, 0 otherwise. File 2 also marks the actor when the hit surface is flagged in the room's table.
   match: IdF32 around the first addend and IdS32 around the bone offset are identity inlines (load order, address sum order);
   found is tested with `& 0xFF`; the vector copies are struct assignments through casts. */
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == 2 && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)((u8 *)a + 0x50));
        cur.x += IdF32(a->unk38[0]);
        cur.y += a->unk38[1];
        cur.z += a->unk38[2];
    } else {
        m = *(f32 **)((s32)a->model + IdS32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += IdF32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (func_0054A860((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x50) {
            found = 0;
            if (!(rec->info[0x16] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, (u16)(rec->flags & 0x40 ? 0x4000 : 0x4002) + 0x20000, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (flags & 0x4000) {
                            if (D_004776E0[D_00306590.unk1C][*out] != 0) {
                                FIELD(a, u8, 0x11B) |= 1;
                            }
                        }
                    }
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0 && (rec->flags & 0x20)) {
            if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        FIELD(a, u8, 0x188) = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[0x16] & (1 << rec->hit))) {
                dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}
