/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/hit_geometry.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Sphere_Touch hit_sphr_sphr
#define Capsule_Copy hit_cap_pk
#define Capsule_SphereContact test_sphere_capsule_contact_and_return_surface_point
#define Vec_Copy flvecCopy
#define Vec_Distance flvecCalcDistance
#define Vec_Cross flvecOuterProduct
#define Vec_Dot flvecInnerProduct
#define Vec_Normalize flvecNormalize
#define Math_Absf flAbs

#include "mh2/common.h"
#include "mh2/capsule.h"
#include "mh2/engine_math.h"
#include "object.h"

#pragma optimization_level 4

void Segment_Init(f32 *start, f32 *end, Segment *seg);

typedef struct { u8 unk0[3]; s8 unk3; s8 unk4; s8 unk5; u8 unk6[2]; s8 unk8; u8 unk9[7]; void *unk10; } NetBubble;
void forward_avatar_event(void *, s32);

/* Holds an avatar action for at least 30 frames: a request (unk5) starts it (forward_avatar_event(target, 0)), the
   30-frame timer starts over whenever the request changes, and when it runs out the action ends
   (forward_avatar_event(target, 1)). */
void run_avatar_event_hold_release(NetBubble *b) {
    switch (b->unk4) {
    case 0:
        if (b->unk5 != 0) {
            b->unk3 = b->unk5;
            b->unk5 = 0;
            b->unk4 = 1;
            b->unk8 = 0x1E;
            if (b->unk10 != 0) {
                forward_avatar_event(b->unk10, 0);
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
                forward_avatar_event(b->unk10, 1);
            }
        }
        break;
    }
}

s32 func_00346C50(f32 *from, f32 *to);
extern f32 D_306338[];
extern f32 D_306344[];
extern u16 D_005D61C0[][2];

/* Turns the stick's camera-relative heading into a forward button plus a left or right one in the controls,
   then refreshes the newly pressed and released masks. */
void synthesize_direction_buttons_from_camera_relative_heading(DrawObjFull *o) {
    u32 buttons = 0;
    u16 i;
    u16 d;
    u16 sector;

    if (o->ctrl.rmag != 0) {
        s32 heading = o->ctrl.rangle + (s16)func_00346C50(D_306338, D_306344);
        d = heading - o->unk92;
        o->unkBCE = heading;
        for (i = 0; i < 5; i++) {
            if (d >= D_005D61C0[i][0] || d <= D_005D61C0[i][1]) {
                sector = i;
                break;
            }
        }
        switch (sector) {
        case 0:
            buttons |= 1;
            break;
        case 1:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        case 2:
        case 3:
        case 4:
        default:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        }
        o->ctrl.cur &= 0xFFF0FFF0;
        o->ctrl.cur |= buttons;
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
    }
}

/* Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle,
 * and len = half the length plus the radius (the radius of a sphere holding it all). */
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
static u8 Sphere_Touch(f32 *centerA, f32 *centerB, f32 radiusA, f32 radiusB) {
    f32 dx = centerA[0] - centerB[0];
    f32 dy = centerA[1] - centerB[1];
    f32 dz = centerA[2] - centerB[2];

    return dx * dx + dy * dy + dz * dz <= (radiusA + radiusB) * (radiusA + radiusB);
}

extern f32 D_00239EB8; /* 0.001f, in the game's small data */

/* Sphere (p, r) against capsule cap: 1 and the nearest point of the capsule's surface in out if they touch. */
// src: MH2 0x003C0230
s32 Capsule_SphereContact(f32 *center, Capsule *cap, f32 *out, f32 sphereRadius) {
    f32 dir[3];
    f32 delta[3];
    f32 normal[3];
    f32 perp[3];
    f32 foot[3];
    f32 probe[3];
    f32 axisDist;
    f32 radiusSum;

    if (Sphere_Touch(center, cap->mid, sphereRadius, cap->len) == 0) {
        return 0;
    }
    Vec_Copy(dir, cap->dir);
    delta[0] = cap->a[0] - center[0];
    delta[1] = cap->a[1] - center[1];
    delta[2] = cap->a[2] - center[2];
    Vec_Cross(normal, dir, delta);
    Vec_Cross(perp, dir, normal);
    Vec_Normalize(perp);
    axisDist = Vec_Dot(perp, delta);
    radiusSum = sphereRadius + cap->radius;
    if (!(Math_Absf(axisDist) <= radiusSum)) {
        return 0;
    }
    normal[0] = axisDist * perp[0];
    normal[1] = axisDist * perp[1];
    normal[2] = axisDist * perp[2];
    foot[0] = center[0] + normal[0];
    foot[1] = center[1] + normal[1];
    foot[2] = center[2] + normal[2];
    delta[0] = foot[0] - cap->a[0];
    delta[1] = foot[1] - cap->a[1];
    delta[2] = foot[2] - cap->a[2];
    if (Vec_Dot(delta, dir) < 0.0f) {
        if (!(Vec_Distance(cap->a, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->a[0];
        delta[1] = center[1] - cap->a[1];
        delta[2] = center[2] - cap->a[2];
        Vec_Normalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->a[0] + delta[0];
        out[1] = cap->a[1] + delta[1];
        out[2] = cap->a[2] + delta[2];
        return 1;
    }
    delta[0] = foot[0] - cap->b[0];
    delta[1] = foot[1] - cap->b[1];
    delta[2] = foot[2] - cap->b[2];
    dir[0] = -dir[0];
    dir[1] = -dir[1];
    dir[2] = -dir[2];
    if (Vec_Dot(delta, dir) < 0.0f) {
        if (!(Vec_Distance(cap->b, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->b[0];
        delta[1] = center[1] - cap->b[1];
        delta[2] = center[2] - cap->b[2];
        Vec_Normalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->b[0] + delta[0];
        out[1] = cap->b[1] + delta[1];
        out[2] = cap->b[2] + delta[2];
        return 1;
    }
    if (Math_Absf(axisDist) < D_00239EB8) {
        /* p on the axis: any direction perpendicular to it */
        Vec_Copy(probe, foot);
        probe[0] += 5.0f;
        delta[0] = probe[0] - cap->b[0];
        delta[1] = probe[1] - cap->b[1];
        delta[2] = probe[2] - cap->b[2];
        Vec_Cross(normal, delta, dir);
        if (Vec_Dot(normal, normal) < D_00239EB8) {
            foot[1] += 5.0f;
            delta[0] = probe[0] - cap->b[0];
            delta[1] = probe[1] - cap->b[1];
            delta[2] = probe[2] - cap->b[2];
            Vec_Cross(normal, delta, dir);
        }
        Vec_Cross(delta, normal, dir);
        Vec_Normalize(delta);
    } else {
        delta[0] = center[0] - foot[0];
        delta[1] = center[1] - foot[1];
        delta[2] = center[2] - foot[2];
        Vec_Normalize(delta);
    }
    delta[0] *= cap->radius;
    delta[1] *= cap->radius;
    delta[2] *= cap->radius;
    out[0] = foot[0] + delta[0];
    out[1] = foot[1] + delta[1];
    out[2] = foot[2] + delta[2];
    return 1;
}

s32 Spheres_Touch(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *out);

s32 Sphere_PushOut(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *out);

u8 Capsule_ContactCapsule(Capsule *capA, Capsule *capB, f32 *out);

void Vec_PointAlong(f32 *from, f32 *dir, f32 *out, f32 len, f32 dist);

f32 Seg_NearestPointDist(f32 *out, f32 *start, f32 *end, f32 *point);

f32 Seg_SegDistance(f32 *startA, f32 *endA, f32 *startB, f32 *endB);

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

typedef struct { char *text; s16 frames; s16 last; } LobbyTextLine;
typedef struct { u8 pad0[0xC]; s32 unkC; LobbyTextLine **unk10; } LobbyTextSet;
typedef struct {
    u8 pad0[0xA]; u8 unkA; s16 unkC; u8 pad1[0x28 - 0xE]; s32 unk28; LobbyTextLine *unk2C;
    u8 pad2[0xB98 - 0x30]; u8 unkB98; u8 padB99[2]; s8 unkB9B; u8 padB9C[0xBB4 - 0xB9C]; u16 unkBB4;
    u8 padBB6[0xF78 - 0xBB6]; s32 unkF78;
} LobbyAvatar;
extern LobbyTextSet *D_0062EAF8[];
void latch_anim_target_frame_cross(f32, void *, s32, void *);
void change_avatar_anim_default(void *, s32);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s32, void *);
void set_avatar_action(s32);

/* Plays a lobby avatar's text lines one after another: each is drawn centred near the bottom of the screen until
   its frame count runs out (button 0x20 skips it); after the last line the avatar's action is cleared. */
void run_lobby_avatar_interaction_text_sequence(LobbyAvatar *a);
#ifdef NON_MATCHING   /* 105 vs 104 words: case 0 computes the text-set pointer and table index in different registers and reloads the index; the dispatch loads the state byte before moving the argument */
void run_lobby_avatar_interaction_text_sequence(LobbyAvatar *a) {
    LobbyTextLine *line;
    LobbyTextSet *set;
    s32 n;
    s32 idx;
    u8 state = a->unkA;

    switch (state) {
    case 0:
        set = D_0062EAF8[0];
        idx = a->unkB98;
        line = set->unk10[idx] + a->unkBB4;
        a->unk28 = set->unkC;
        a->unk2C = line;
        a->unkC = line->frames;
        a->unkA++;
        latch_anim_target_frame_cross(30.0f, line, idx * 4, set);
        change_avatar_anim_default(a, 0x64);
        break;
    case 1:
        if (a->unkF78 & 0x20) {
            a->unkC = 0;
        }
        line = a->unk2C;
        if (--a->unkC < 0) {
            if (line->last == 0) {
                a->unkA++;
                a->unkB9B = 0;
            } else {
                a->unk2C = line + 1;
                a->unkC = line[1].frames;
            }
        } else {
            ui_draw_set_color(0);
            for (n = 0; line->text[n] != 0 && line->text[n] != 0xA; n++) {
            }
            ui_draw_set_size(0x14);
            func_00542BF0(0x140 - n * 10 / 2, 0x15E, 2, line->text);
        }
        break;
    case 2:
        a->unkB9B = 0;
        set_avatar_action(0);
        break;
    }
}
#endif
