/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/hit_geometry.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Sphere_Touch hit_sphr_sphr
#define Capsule_Copy hit_cap_pk
#define Vec_Copy flvecCopy
#define Vec_Distance flvecCalcDistance

#include "mh2/common.h"
#include "mh2/capsule.h"
#include "mh2/engine_math.h"

#pragma optimization_level 4

void Segment_Init(f32 *start, f32 *end, Segment *seg);

/* Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle,
 * and len = half the length plus the radius (the radius of a sphere holding it all). */
typedef struct { u8 unk0[3]; s8 unk3; s8 unk4; s8 unk5; u8 unk6[2]; s8 unk8; u8 unk9[7]; void *unk10; } NetBubble;
void forward_avatar_event_unless_mode_one_or_three(void *, s32);

void run_thirty_update_avatar_event_hold_and_release(NetBubble *b) {
    switch (b->unk4) {
    case 0:
        if (b->unk5 != 0) {
            b->unk3 = b->unk5;
            b->unk5 = 0;
            b->unk4 = 1;
            b->unk8 = 0x1E;
            if (b->unk10 != 0) {
                forward_avatar_event_unless_mode_one_or_three(b->unk10, 0);
            }
        }
        break;
    case 1:
        if (b->unk3 != b->unk5) {
            b->unk8 = 0x1E;
        }
        if (--b->unk8 < 0) {
            b->unk4 = 0;
            b->unk5 = 0;
            if (b->unk10 != 0) {
                forward_avatar_event_unless_mode_one_or_three(b->unk10, 1);
            }
        }
        break;
    }
}

// src: MH2 0x003BE140
// src: MH1-SYM 0x0028CD20
void Capsule_Copy(HitCapsule *src, Capsule *dst) {
    Vec_Copy(dst->a, src->a);
    Vec_Copy(dst->b, src->b);
    dst->radius = src->radius;
    dst->dir[0] = src->b[0] - src->a[0];
    dst->dir[1] = src->b[1] - src->a[1];
    dst->dir[2] = src->b[2] - src->a[2];
    dst->mid[0] = 0.5f * (src->a[0] + src->b[0]);
    dst->mid[1] = 0.5f * (src->a[1] + src->b[1]);
    dst->mid[2] = 0.5f * (src->a[2] + src->b[2]);
    dst->len = Vec_Distance(src->a, dst->mid);
    dst->len += src->radius;
}

u8 Vec_WithinDist(f32 reach, f32 *center, f32 *point);

/* 1 if spheres (a, ra) and (b, rb) touch. */
// src: MH2 0x003BE270
// src: MH1-SYM 0x0028CE50
u8 Sphere_Touch(f32 *centerA, f32 *centerB, f32 radiusA, f32 radiusB) {
    f32 dx = centerA[0] - centerB[0];
    f32 dy = centerA[1] - centerB[1];
    f32 dz = centerA[2] - centerB[2];

    return dx * dx + dy * dy + dz * dz <= (radiusA + radiusB) * (radiusA + radiusB);
}

s32 Spheres_Touch(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *out);

s32 Sphere_PushOut(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *out);

u8 Capsule_ContactCapsule(Capsule *capA, Capsule *capB, f32 *out);

void Vec_PointAlong(f32 *from, f32 *dir, f32 *out, f32 len, f32 dist);

f32 Seg_NearestPointDist(f32 *out, f32 *start, f32 *end, f32 *point);

f32 Seg_SegDistance(f32 *startA, f32 *endA, f32 *startB, f32 *endB);

s32 Capsule_SphereContact(f32 *center, Capsule *cap, f32 *out, f32 sphereRadius);

s32 Capsule_PushSphere(Capsule *cap, f32 *center, f32 *out, f32 sphereRadius);

s32 Capsule_SphereContactOnSphere(Capsule *cap, f32 *center, f32 *out, f32 sphereRadius);

u8 Vec_WithinDist(f32 r, f32 *a, f32 *b);

s32 Capsule_PushCapsule(Capsule *capA, Capsule *capB, f32 *out);

void Vec_PushOut(f32 *dir, f32 reach, f32 dist, f32 *out);

s32 Vec_ProjectOnDir(f32 *from, f32 *to, f32 *dir, f32 *out, f32 reach);

u8 Capsule_Classify(Segment *seg, f32 *point, f32 radius);

f32 Seg_PointDistance(f32 *start, f32 *end, f32 *dir, f32 *point, f32 len);

void Seg_NearestPoint(f32 *start, f32 *end, f32 *dir, f32 *point, f32 *out, f32 len);

s32 Cyl_Contains(f32 *point, f32 *center, f32 radius, f32 top, f32 bottom);

u8 Slab_Contains(f32 *pos, f32 *start, f32 *end, f32 height, f32 radius);

u8 Capsule_HitsRect(Capsule *cap, f32 *center, u16 ang, f32 halfHeight, f32 halfWidth);

s32 Seg_ClipPlane(f32 *cap, f32 *planePoint, f32 *nrm, f32 *out);

s32 Seg_ClipYRange(void *cap, f32 top, f32 bottom, void *planePoint, f32 *nrm, void *out);
