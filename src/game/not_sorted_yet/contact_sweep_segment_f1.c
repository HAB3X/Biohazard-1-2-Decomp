/* FILE 1 ONLY | game > not sorted yet > contact_sweep_segment_f1.c */
/* File 1's test of an attack's hit line against the room and the characters: it ends the line at the first hit and
   records the hit.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "game_not_sorted_yet_types.h"
#include "batch_gameplay_step.h"
#include "prompt_wait_step.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "char_motion_and_held_item_f1_decls.h"
#include "contact_sweep_types.h"
#include "hit_sweep_f1.h"

typedef struct {
    s32 kind;           /* 0x00 */
    SegDef *seg;        /* 0x04 */
} SegHitDefHolder;
typedef struct {
    Vec3 v0;
    Vec3 v1;
    u32 color[2];
} SegLine;
s32 Grid_FirstTriangleHit(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
s32 Grid_ShortenSegment(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Tests one hit line of an attack (the line a swing or blow reaches along) against the room and the characters, ends it
   at the first thing it hits and records that hit. The line is len game units long, from a point on the owner or on
   one of its bones (a moving part of its model). It answers 1 for a door that is not open, 2 for another room part,
   else 0, as Contact_SweepTrackedPoint does. When a test switch (number 0x3D, read by disabled_feature_query_zero,
   which always answers 0 in the released game) is on, it would also draw the line in red on the screen.
   Attacks_UpdateInProgress calls it every frame for each hit line of an attack in progress.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Contact_SweepSegment(SegHit *h, SegOwner *o,
        SegHitDefHolder *d, s32 *k, s32 *done) {
    SegDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
    f32 mat[16];
    SegLine line;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&to.x, s->dir, (f32 *)o->mat);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&to.x, s->dir, (f32 *)m);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    }
    pull_point_into_positive_xz(&from.x, &to.x);
    if (h->flags & 0x10) {
        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if ((kind & 0x4002) && !(h->def->blockMask & 8)) {
                *k = (((u32)(kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_4747C1[*k * 0x60] == 0) {
                        r = 1;
                    }
                } else {
                    r = 2;
                    *k += 0x10;
                }
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if (Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (Hit_SweepLine(0.0f, (HitSweep *)h, &from, &to, &stop) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor((ContactBasisHit *)h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (disabled_feature_query_zero(0x3D) != 0) {
        flmatInit(mat);
        flSetRenderState(0x1A, (u32)mat);
        line.color[1] = 0xFFFF0000;
        line.color[0] = 0xFFFF0000;
        line.v0 = from;
        line.v1 = to;
        project_and_emit_gouraud_line((WorldLine *)&line);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
