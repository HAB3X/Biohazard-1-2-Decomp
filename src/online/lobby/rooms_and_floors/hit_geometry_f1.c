// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > hit_geometry_f1.c */
/* NETWK.BIN, File 1: the touch tests the lobby's avatar scene uses (the 3D figures of the players in the lobby), then
   the hanging bones of Cindy's avatar, which use them. A capsule is the shape a ball makes when swept along a line: two
   end points and a radius; the tests ask whether a ball (a sphere) touches another or touches a capsule. Distances are
   in game units. The tests are in Monster Hunter 2's decomp too (mh2-decomp, CC0, src/sub_main/hit_geometry.c);
   Capcom's names for the first two come from Monster Hunter's symbol table.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "capcom/common_9.h"
#include "capcom/capsule.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "enums/character.h"


/* match: the original was built with the compiler's optimisation level 4 for this file; Capsule_TouchSphere
   needs it to rebuild. */
#pragma optimization_level 4


/* Makes the working copy dst of capsule src for the touch tests: its two ends and radius, the line from one end to the
   other (dir), the middle point, and len, half its length plus the radius (a ball of that size round the middle holds
   the whole capsule). Avatar_UpdateHangingBones uses it each frame.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x003BE140
// src: MH1-SYM 0x0028CD20
void hit_cap_pk(HitCapsule *src, Capsule *dst) {
    flvecCopy(dst->a, src->a);
    flvecCopy(dst->b, src->b);
    dst->radius = src->radius;
    dst->dir[0] = src->b[0] - src->a[0];
    dst->dir[1] = src->b[1] - src->a[1];
    dst->dir[2] = src->b[2] - src->a[2];
    dst->mid[0] = 0.5f * (src->a[0] + src->b[0]);
    dst->mid[1] = 0.5f * (src->a[1] + src->b[1]);
    dst->mid[2] = 0.5f * (src->a[2] + src->b[2]);
    dst->len = flvecCalcDistance(src->a, dst->mid);
    dst->len += src->radius;
}


/* Answers 1 when ball (centerA, radiusA) touches ball (centerB, radiusB): when the distance between the centres is no
   more than the two radii added (compared squared, to save a square root). Capsule_TouchSphere uses it first.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x003BE270
// src: MH1-SYM 0x0028CE50
static u8 hit_sphr_sphr(f32 *centerA, f32 *centerB, f32 radiusA, f32 radiusB) {
    f32 dx = centerA[0] - centerB[0];
    f32 dy = centerA[1] - centerB[1];
    f32 dz = centerA[2] - centerB[2];

    return dx * dx + dy * dy + dz * dz <= (radiusA + radiusB) * (radiusA + radiusB);
}

/* Answers 1 when the ball at center with radius sphereRadius touches capsule cap, and puts in out the point on the
   capsule's surface nearest the ball; 0 when they do not touch. Avatar_UpdateHangingBones uses it to keep a hanging
   bone out of the capsules round her bones. Steps: a quick test against the ball round the whole capsule; the distance
   from the centre to the capsule's line; then the end nearest the ball when it lies past either end, else the side.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x003C0230
s32 Capsule_TouchSphere(f32 *center, Capsule *cap, f32 *out, f32 sphereRadius) {
    f32 dir[3];
    f32 delta[3];
    f32 normal[3];
    f32 perp[3];
    f32 foot[3];
    f32 probe[3];
    f32 axisDist;
    f32 radiusSum;

    /* Too far from the ball round the whole capsule: no touch. */
    if (hit_sphr_sphr(center, cap->mid, sphereRadius, cap->len) == 0) {
        return 0;
    }
    /* How far the centre is from the capsule's line (axisDist), measured at a right angle to the line. */
    flvecCopy(dir, cap->dir);
    delta[0] = cap->a[0] - center[0];
    delta[1] = cap->a[1] - center[1];
    delta[2] = cap->a[2] - center[2];
    flvecOuterProduct(normal, dir, delta);
    flvecOuterProduct(perp, dir, normal);
    flvecNormalize(perp);
    axisDist = flvecInnerProduct(perp, delta);
    /* Further than both radii added: no touch. */
    radiusSum = sphereRadius + cap->radius;
    if (!(flAbs(axisDist) <= radiusSum)) {
        return 0;
    }
    /* foot: the point on the line beside the centre. */
    normal[0] = axisDist * perp[0];
    normal[1] = axisDist * perp[1];
    normal[2] = axisDist * perp[2];
    foot[0] = center[0] + normal[0];
    foot[1] = center[1] + normal[1];
    foot[2] = center[2] + normal[2];
    delta[0] = foot[0] - cap->a[0];
    delta[1] = foot[1] - cap->a[1];
    delta[2] = foot[2] - cap->a[2];
    /* The foot lies before end a: test the ball round end a, and answer the point on it toward the centre. */
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->a, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->a[0];
        delta[1] = center[1] - cap->a[1];
        delta[2] = center[2] - cap->a[2];
        flvecNormalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->a[0] + delta[0];
        out[1] = cap->a[1] + delta[1];
        out[2] = cap->a[2] + delta[2];
        return 1;
    }
    /* The same past end b (dir turned round). */
    delta[0] = foot[0] - cap->b[0];
    delta[1] = foot[1] - cap->b[1];
    delta[2] = foot[2] - cap->b[2];
    dir[0] = -dir[0];
    dir[1] = -dir[1];
    dir[2] = -dir[2];
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->b, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->b[0];
        delta[1] = center[1] - cap->b[1];
        delta[2] = center[2] - cap->b[2];
        flvecNormalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->b[0] + delta[0];
        out[1] = cap->b[1] + delta[1];
        out[2] = cap->b[2] + delta[2];
        return 1;
    }
    /* Beside the side. The centre on the line itself: any direction square to the line will do. */
    if (flAbs(axisDist) < D_00239EB8) {   /* closer than 0.001 game units */
        /* A probe 5 units across from the foot; when that too lies along the line, try again 5 units up. (The retry
           moves foot, not probe, so it gets the same answer, and the answer point ends 5 units higher.) */
        flvecCopy(probe, foot);
        probe[0] += 5.0f;
        delta[0] = probe[0] - cap->b[0];
        delta[1] = probe[1] - cap->b[1];
        delta[2] = probe[2] - cap->b[2];
        flvecOuterProduct(normal, delta, dir);
        if (flvecInnerProduct(normal, normal) < D_00239EB8) {   /* 0.001: no direction found */
            foot[1] += 5.0f;
            delta[0] = probe[0] - cap->b[0];
            delta[1] = probe[1] - cap->b[1];
            delta[2] = probe[2] - cap->b[2];
            flvecOuterProduct(normal, delta, dir);
        }
        flvecOuterProduct(delta, normal, dir);
        flvecNormalize(delta);
    } else {
        /* Else the direction from the line to the centre. */
        delta[0] = center[0] - foot[0];
        delta[1] = center[1] - foot[1];
        delta[2] = center[2] - foot[2];
        flvecNormalize(delta);
    }
    /* The answer: the foot, moved out to the surface. */
    delta[0] *= cap->radius;
    delta[1] *= cap->radius;
    delta[2] *= cap->radius;
    out[0] = foot[0] + delta[0];
    out[1] = foot[1] + delta[1];
    out[2] = foot[2] + delta[2];
    return 1;
}

/* Moves the four hanging bones of Cindy's avatar when she wears her first costume (other avatars are left alone). A
   bone is one piece of a model's skeleton; these four hang between two other bones and swing with them, so that part
   of her model moves as she walks (which part it is has not been checked). They work in two pairs: each bone hangs
   from a point on bone 0 (or bone 2) toward the matching point on bone 2 (or 0), a set distance out (one distance
   for the first bone of a pair, another for the second), and is pushed out of the capsules round bones 0 to 1 and
   2 to 3 (radius 10.5 game units), so it does not sink into her body. The game's own copy of this code is
   Char_UpdateHangingBones. update_lobby_avatars runs it every frame for each avatar in the lobby.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void Avatar_UpdateHangingBones(DrawObjFull *avatar) {
    f32 dir[3];
    f32 pos[3];
    FlBone *from[4];
    FlBone *hung[4];
    f32 points[4][3];
    HitCapsule cap;
    Capsule first;
    Capsule second;
    s32 i;
    s32 j;
    s8 *bones;

    if (avatar->character == CHARACTER_CINDY && avatar->costume == 0) {
        /* Which bones: two tables of eight bone numbers (the first four hang from, the last four hang); the second
           table is for her zombie form (form 1). */
        bones = D_0023B408;
        if (avatar->form == 1) {
            bones = D_0023B410;
        }
        for (i = 0; i < 4; i++) {
            /* Code note: the table is read as bytes to rebuild the original's order of adds. */
            from[i] = *(FlBone **)&((Slot1468 *)avatar->model)->blockTable[bones[i] * 4];
            hung[i] = *(FlBone **)&((Slot1468 *)avatar->model)->blockTable[bones[i + 4] * 4];
        }
        /* The two points on bones 0 and 2: two fixed offsets, turned the way each bone faces, then moved to it. */
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(points[j + i * 2], D_005D61E0[j], from[i * 2]->world[0]);
                points[j + i * 2][0] += from[i * 2]->world[3][0];
                points[j + i * 2][1] += from[i * 2]->world[3][1];
                points[j + i * 2][2] += from[i * 2]->world[3][2];
            }
        }
        /* The two capsules, round bones 0 to 1 and 2 to 3. */
        pos[0] = 0.0f;
        cap.radius = 10.5f;
        pos[1] = -100.0f;
        pos[2] = 0.0f;
        flvecCopy(cap.a, from[0]->world[3]);
        flvecCopy(cap.b, from[1]->world[3]);
        hit_cap_pk(&cap, &first);
        flvecCopy(cap.a, from[2]->world[3]);
        flvecCopy(cap.b, from[3]->world[3]);
        hit_cap_pk(&cap, &second);
        /* Each pair: point the bone from one point toward the other, and push it out of the capsule. */
        for (i = 0; i < 2; i++) {
            dir[0] = points[i + 2][0] - points[i][0];
            dir[1] = points[i + 2][1] - points[i][1];
            dir[2] = points[i + 2][2] - points[i][2];
            flvecNormalize(dir);
            pos[0] = D_00239E98 * dir[0];
            pos[1] = D_00239E98 * dir[1];
            pos[2] = D_00239E98 * dir[2];
            flmatCopy(hung[i]->world[0], from[0]->world[0]);
            hung[i]->world[3][0] = pos[0] + points[i][0];
            hung[i]->world[3][1] = pos[1] + points[i][1];
            hung[i]->world[3][2] = pos[2] + points[i][2];
            if (Capsule_TouchSphere(hung[i]->world[3], &first, pos, 1.0f) != 0) {
                hung[i]->world[3][0] = pos[0];
                hung[i]->world[3][1] = pos[1];
                hung[i]->world[3][2] = pos[2];
            }
            /* The second bone of the pair, from bone 2, kept out of the second capsule. */
            pos[0] = D_00239E9C * dir[0];
            pos[1] = D_00239E9C * dir[1];
            pos[2] = D_00239E9C * dir[2];
            flmatCopy(hung[i + 2]->world[0], from[2]->world[0]);
            hung[i + 2]->world[3][0] = pos[0] + points[i + 2][0];
            hung[i + 2]->world[3][1] = pos[1] + points[i + 2][1];
            hung[i + 2]->world[3][2] = pos[2] + points[i + 2][2];
            if (Capsule_TouchSphere(hung[i + 2]->world[3], &second, pos, 1.0f) != 0) {
                hung[i + 2]->world[3][0] = pos[0];
                hung[i + 2]->world[3][1] = pos[1];
                hung[i + 2]->world[3][2] = pos[2];
            }
        }
    }
}
