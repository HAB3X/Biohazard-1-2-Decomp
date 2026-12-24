// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > camera > room_cameras.c */
/* GAME.BIN: the room's cameras (as script ops 0x11-0x16 treat them), set up from the room data.
   Cameras of type 8 chain (prev/next) into paths. */

#include "common.h"
#include "game.h"
#include "room.h"
#include "object.h"
#include "camera.h"
#include "vu0.h"
#include "message.h"
#include "options.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "room_cameras_externs.h"

/* A camera as the room data gives it. */
typedef struct {
    s32 type;           /* 0x000: 1-9 (0: none) */
    s32 unk4;
    s32 endCorners;     /* 0x008: RoomCam.endCorners */
    s32 angles[4];      /* 0x00C: RoomCam.angles */
    f32 fov0;           /* 0x01C */
    f32 fov1;           /* 0x020 */
    s32 zone[8][3];     /* 0x024: the corners of the box it covers */
    s32 pts[4][2][3];   /* 0x084: four pairs of points */
    u8 parts[0x10];     /* 0x0E4: the room parts shown from it */
    s32 light;          /* 0x0F4 */
    s32 unkF8;          /* 0x0F8 */
    s32 prev;           /* 0x0FC */
    s32 next;           /* 0x100 */
    f32 unk104[3];      /* 0x104 */
    f32 unk110[3];      /* 0x110 */
    u8 unk11C[8];       /* 0x11C */
    s32 switches;       /* 0x124 */
    s32 unk128;         /* 0x128 */
    s32 priority;       /* 0x12C */
} RoomCamDef;

typedef struct {
    u8 unk0[4];
    u16 count;          /* 0x4 */
    u8 unk6[2];
    s32 offs[1];        /* 0x8: each camera's, from here */
} RoomCamFile;

typedef struct {
    f32 v[3];
} CamVec;

/* One face (corners a, b, c of camera c's zone) of RoomCam_IsPlayerInside's test. */
#define CAM_FACE(k, a, b, c_)                                                               \
    t[0].x = c->zone[a][0];                                                                \
    t[0].y = c->zone[a][1];                                                                \
    t[0].z = c->zone[a][2];                                                                \
    t[1].x = c->zone[b][0];                                                                \
    t[1].y = c->zone[b][1];                                                                \
    t[1].z = c->zone[b][2];                                                                \
    t[2].x = c->zone[c_][0];                                                               \
    t[2].y = c->zone[c_][1];                                                               \
    t[2].z = c->zone[c_][2];                                                               \
    if (UnitNormalVectorCCW(&t[0].x, &t[1].x, &t[2].x, n[k]) == 0) {                        \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = t[0];                                                                            \
    pt = *(CamVec *)p->pos;                                                               \
    pt.v[1] += 10.0f

/* A message's camera: keys for the eye and for the target (0x38 bytes an entry; the time of the
   one after is 0xFFFF at the end). */

typedef union {
    struct {
        Mat44 view;
        Camera cam;
    } v;
    u128 q[11];
} ViewCam;              /* gViewMatrix and gCamera together (copied by 16 bytes) */


void RoomCam_Load(RoomCamFile *f);
void RoomCam_BuildZoneEdges(RoomCam *c, s32 which);
s16 RoomCam_IsPlayerInside(u16 i, RoomCam *c);
f32 RoomCam_PointRatio(f32 *ends, s32 which, f32 x, f32 z);
void bezier_point_xyz(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);
void RoomCam_SetPath(RoomCam *c);

/* Sets the room's cameras up from f.
   Both games. */
void RoomCam_Load(RoomCamFile *f) {
    u16 n;
    u16 i;
    RoomCams *t = &gRoomCameras;
    s32 *off;
    RoomCamDef *d;
    f32 v[2][3];
    s8 j;
    s8 k;
    u8 at;
    RoomCam *c;
    RoomCam *head;
    RoomCam *p;

    memset(t, 0, sizeof(RoomCams));
    n = f->count;
    gRoomCameras.unk0 = 1;
    gRoomCameras.playerNo = gGame.playerNo;
    gRoomCameras.unk2 = 0;
    gRoomCameras.count = n;
    gRoomCameras.unk3 = 0xFF;
    gRoomCameras.unk28 = 80.0f;
#ifdef VERSION_F2
    gRoomCameras.cur = 0xFF;
#endif
    gRoomCameras.sameFrames = 0;
    gRoomCameras.lastCam = 0;
    gRoomCameras.ratio0 = 0;
    gRoomCameras.ratio0Eased = 0;
    gRoomCameras.ratio1 = 0;
    gRoomCameras.ratio1Eased = 0;
    gRoomCameras.unk6 = 0;
    gRoomCameras.unk25 = 0;
    for (off = f->offs, i = 0; i < n; i++, off++) {
        d = (RoomCamDef *)((u8 *)f + *off);
        switch (d->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            t->cams[i].on = 0;
            t->cams[i].type = d->type;
            t->cams[i].angles[0] = d->angles[0];
            t->cams[i].angles[1] = d->angles[1];
            t->cams[i].angles[2] = d->angles[2];
            t->cams[i].angles[3] = d->angles[3];
            t->cams[i].fov0 = d->fov0;
            t->cams[i].fov1 = d->fov1;
            t->cams[i].endCorners = d->endCorners;
            t->cams[i].light = d->light;
            t->cams[i].priority = d->priority;
            memcpy(t->cams[i].parts, d->parts, 0x10);
            memcpy(t->cams[i].unk188, d->unk11C, 8);
            t->cams[i].switches = d->switches;
            t->cams[i].unk194 = d->unk128;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 3; k++) {
                    t->cams[i].zone[j][k] = d->zone[j][k];
                }
            }
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 3; k++) {
                    t->cams[i].pts[j][0][k] = d->pts[j][0][k];
                    t->cams[i].pts[j][1][k] = d->pts[j][1][k];
                }
            }
            t->cams[i].eye[0] = d->pts[1][0][0];
            t->cams[i].eye[1] = d->pts[1][0][1];
            t->cams[i].eye[2] = d->pts[1][0][2];
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[0][j][0];
                v[j][1] = d->pts[0][j][1];
                v[j][2] = d->pts[0][j][2];
            }
            t->cams[i].len0 = flvecCalcDistance(v[0], v[1]);
            RoomCam_BuildZoneEdges(&t->cams[i], 0);
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[3][j][0];
                v[j][1] = d->pts[3][j][1];
                v[j][2] = d->pts[3][j][2];
            }
            t->cams[i].len3 = flvecCalcDistance(v[0], v[1]);
            RoomCam_BuildZoneEdges(&t->cams[i], 1);
            t->cams[i].unk164 = d->unkF8;
            t->cams[i].prev = d->prev;
            t->cams[i].next = d->next;
            for (j = 0; j < 3; j++) {
                t->cams[i].unk168[j] = d->unk104[j];
                t->cams[i].unk174[j] = d->unk110[j];
            }
            break;
        }
    }
    /* Link the paths: each type 8 camera with no prev starts one. */
    for (i = 0; i < t->count; i++) {
        if (t->cams[i].type != 8 || t->cams[i].prev != 0xFF) {
            continue;
        }
        p = &t->cams[i];
        p->pathPos = 0.0f;
        p->head = p;
        at = i;
        head = p;
        while (p->next != 0xFF) {
            if (t->cams[p->next].type != 8 || t->cams[p->next].prev != at) {
                break;
            }
            c = &t->cams[p->next];
            at = t->cams[c->prev].next;
            t->cams[p->next].head = head;
            c->pathPos = c->unk164;
            p = c;
        }
    }
}

/* Works out end which of c: its four corners (on the ground), and from them the edges.
   Both games. */
void RoomCam_BuildZoneEdges(RoomCam *c, s32 which) {
    f32 *q;
    f32 n[4];
    f32 p[4][3];

    if (which == 0) {
        p[0][0] = c->zone[D_006D6CD0[c->endCorners & 3][0]][0];
        p[0][2] = c->zone[D_006D6CD0[c->endCorners & 3][0]][2];
        p[1][0] = c->zone[D_006D6CD0[c->endCorners & 3][1] - 4][0];
        p[1][2] = c->zone[D_006D6CD0[c->endCorners & 3][1] - 4][2];
        p[2][0] = c->zone[D_006D6CD0[c->endCorners & 3][2]][0];
        p[2][2] = c->zone[D_006D6CD0[c->endCorners & 3][2]][2];
        p[3][0] = c->zone[D_006D6CD0[c->endCorners & 3][3] - 4][0];
        p[3][2] = c->zone[D_006D6CD0[c->endCorners & 3][3] - 4][2];
    } else {
        p[0][0] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][0]][0];
        p[0][2] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][0]][2];
        p[1][0] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][1] - 4][0];
        p[1][2] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][1] - 4][2];
        p[2][0] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][2]][0];
        p[2][2] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][2]][2];
        p[3][0] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][3] - 4][0];
        p[3][2] = c->zone[D_006D6CE0[(c->endCorners >> 16) & 3][3] - 4][2];
    }
    p[0][1] = 0.0f;
    p[1][1] = 0.0f;
    p[2][1] = 0.0f;
    p[3][1] = 0.0f;
    *(Vec3 *)((u8 *)c->ends + which * 24) = *(Vec3 *)p[0];
    *(Vec3 *)((u8 *)c->ends + which * 24 + 12) = *(Vec3 *)p[3];
    find_nearest_point_on_line_3d(p[0], p[1], p[2], n);
    q = p[2];
    PointToPoint(c->dirs[which * 2], q, n);
    flvecNormalize(c->dirs[which * 2]);
    find_nearest_point_on_line_3d(q, p[3], p[0], n);
    PointToPoint(c->dirs[which * 2 + 1], p[0], n);
    flvecNormalize(c->dirs[which * 2 + 1]);
}

/* The unit normal of triangle b a p (as SUBMAIN's func_00340630).
   Both games. */
// src: MH1-SYM 0x001208D0
s32 UnitNormalVectorCCW(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, b);
    PointToPoint(w, p, b);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* Whether p is in front of the plane through q with normal n.
   File 1 only. */
s32 Plane_IsInFront(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Whether our player (10 up) is inside camera c's zone (eight corners).
   File 1 only. */
/* 44 words differ out of 418: the three address registers of the corner and height pointers (t[1], t[2], pt.v[1]) are
   allocated s2/s1/s0 where the original has s1/s0/s2; every other instruction matches
   File 1 only. */
#ifdef NON_MATCHING
s16 RoomCam_IsPlayerInside(u16 i, RoomCam *c) {
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];
    CamVec pt;
    f32 n[6][3];
    Vec3 q[6];
    Vec3 t[3];

    CAM_FACE(0, 0, 3, 1);
    if (Plane_IsInFront(pt.v, &q[0].x, n[0])) {
        return 0;
    }
    CAM_FACE(1, 0, 1, 4);
    if (Plane_IsInFront(pt.v, &q[1].x, n[1])) {
        return 0;
    }
    CAM_FACE(2, 0, 4, 3);
    if (Plane_IsInFront(pt.v, &q[2].x, n[2])) {
        return 0;
    }
    CAM_FACE(3, 6, 7, 5);
    if (Plane_IsInFront(pt.v, &q[3].x, n[3])) {
        return 0;
    }
    CAM_FACE(4, 6, 2, 7);
    if (Plane_IsInFront(pt.v, &q[4].x, n[4])) {
        return 0;
    }
    CAM_FACE(5, 6, 5, 2);
    return !Plane_IsInFront(pt.v, &q[5].x, n[5]);
}
#endif

/* Sets the camera for a fixed room camera c (type 1): its eye at the second pair's first point, its
   angles, roll and field of view, and what it looks at: straight ahead (the camera's distance along its
   angles), then the third pair's first point.
   Both games. */
void RoomCam_SetFixed(RoomCam *c) {
    f32 m[16];
    f32 v[3];

    Camera_SetDefaults();
    gCamera.pos.x = c->pts[1][0][0];
    gCamera.pos.y = c->pts[1][0][1];
    gCamera.pos.z = c->pts[1][0][2];
    gCamera.angX = c->angles[0];
    gCamera.angY = c->angles[1];
    gCamera.roll = c->angles[2];
    gCamera.fov = c->fov0;
    flmatInit(m);
    Mtx_RotAngles(gCamera.angX, gCamera.angY, 0, m);
    v[0] = v[1] = 0.0f;
    v[2] = -gCamera.aimDist;
    flvecApplyMat33((f32 *)&gCamera.target, v, m);
    gCamera.target.x = c->pts[2][0][0];
    gCamera.target.y = c->pts[2][0][1];
    gCamera.target.z = c->pts[2][0][2];
}

/* How far our player is from camera c's end which (0 or 1) toward the other side: 0-1.
   Both games. */
f32 RoomCam_PlayerRatio(RoomCam *c, s32 which) {
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];

    return RoomCam_PointRatio(c->ends[0][0], which, p->pos[0], p->pos[2]);
}

/* For point (x, z): its distance in from end which's first edge over the sum of that and its
   distance in from the second (each along its edge direction).
   Both games. */
f32 RoomCam_PointRatio(f32 *ends, s32 which, f32 x, f32 z) {
    f32 *e = ends + which * 6;
    f32 dx0 = x - e[0];
    f32 dz0 = z - e[2];
    f32 dx1 = x - e[3];
    f32 dz1 = z - e[5];
    f32 a = dx0 * e[12] + dz0 * e[14];
    f32 b = dx1 * e[15] + dz1 * e[17];

    return a / (a + b);
}

/* The point at t:u between camera c's points pair (out).
   Both games. */
void RoomCam_BlendPoint(u8 pair, f32 *out, f32 t, RoomCam *c, f32 u) {
    f32 sum = t + u;

    out[0] = (u * c->pts[pair][0][0] + t * c->pts[pair][1][0]) / sum;
    out[1] = (u * c->pts[pair][0][1] + t * c->pts[pair][1][1]) / sum;
    out[2] = (u * c->pts[pair][0][2] + t * c->pts[pair][1][2]) / sum;
}

/* Sets the camera for room camera c (types 2-9): its eye along its first pair of points (or
   fixed), its roll and field of view blended the same way, and what it looks at by its type.
   Both games. */
void RoomCam_SetRail(RoomCam *c) {
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];
    f32 v[3];
    f32 a;
    f32 b;
    f32 a2;
    f32 b2;

    Camera_SetDefaults();
    gRoomCameras.ratio0 = RoomCam_PlayerRatio(c, 0);
    if (c->type == 6 || c->type == 7) {
        gRoomCameras.ratio1 = RoomCam_PlayerRatio(c, 1);
    }
    if (gRoomCameras.lastCam != c) {
        gRoomCameras.lastCam = c;
        gRoomCameras.ratio0Eased = gRoomCameras.ratio0;
        gRoomCameras.ratio1Eased = gRoomCameras.ratio1;
    } else {
        gRoomCameras.ratio0Eased += (gRoomCameras.ratio0 - gRoomCameras.ratio0Eased) / 6.0f;
        gRoomCameras.ratio1Eased += (gRoomCameras.ratio1 - gRoomCameras.ratio1Eased) / 6.0f;
    }
    a = (f32)100000 * gRoomCameras.ratio0Eased;
    b = (f32)100000 - a;
    if (c->type == 6 || c->type == 7) {
        a2 = (f32)100000 * gRoomCameras.ratio1Eased;
        b2 = (f32)100000 - a2;
    }
    switch (c->type) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        RoomCam_BlendPoint(1, v, a, c, b);
        gCamera.pos.x = c->eye[0] = v[0];
        gCamera.pos.y = c->eye[1] = v[1];
        gCamera.pos.z = c->eye[2] = v[2];
        if (c->angles[2] != c->angles[3]) {
            gCamera.roll = c->angles[2] + (s32)(a * (c->angles[3] - c->angles[2]) / (f32)100000);
        } else {
            gCamera.roll = c->angles[2];
        }
        if (c->fov0 != c->fov1) {
            gCamera.fov = (b * c->fov0 + a * c->fov1) / (a + b);
        } else {
            gCamera.fov = c->fov0;
        }
        break;
    case 3:
        gCamera.pos.x = c->pts[1][0][0];
        gCamera.pos.y = c->pts[1][0][1];
        gCamera.pos.z = c->pts[1][0][2];
        gCamera.roll = c->angles[2];
        gCamera.fov = c->fov0;
        break;
    }
    switch (c->type) {
    case 2:
    case 3:
    case 4:
        RoomCam_BlendPoint(2, v, a, c, b);
        if (c->type == 4) {
            gCamera.target.x = p->pos[0];
            gCamera.target.z = p->pos[2];
        } else {
            gCamera.target.x = v[0];
            gCamera.target.z = v[2];
        }
        gCamera.target.y = v[1];
        break;
    case 9:
        gCamera.target.x = p->pos[0];
        gCamera.target.z = p->pos[2];
        gCamera.target.y = 100.0f + p->pos[1];
        break;
    case 6:
    case 7:
        RoomCam_BlendPoint(2, v, a2, c, b2);
        gCamera.target.x = v[0];
        gCamera.target.y = v[1];
        gCamera.target.z = v[2];
        if (c->type == 7) {
            c->eye[0] += v[0] - c->pts[2][0][0];
            c->eye[1] += v[1] - c->pts[2][0][1];
            c->eye[2] += v[2] - c->pts[2][0][2];
            gCamera.pos.x = c->eye[0];
            gCamera.pos.y = c->eye[1];
            gCamera.pos.z = c->eye[2];
        }
        break;
    case 5:
        gCamera.target.x = c->pts[2][0][0];
        gCamera.target.y = c->pts[2][0][1];
        gCamera.target.z = c->pts[2][0][2];
        break;
    }
}

/* Camera c's path (cameras chained by next) n steps on.
   Both games. */
RoomCam *RoomCam_PathStep(RoomCam *c, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        c = &gRoomCameras.cams[c->next];
    }
    return c;
}

/* Sets the camera for a path camera c (type 8): our player's place along the path (eased by a sixth a
   frame while the path stays the same) picks the camera along it and how far between its ends; the eye
   and what it looks at follow curves through the second and third pairs of points, with the roll and
   field of view blended as RoomCam_SetRail does.
   Both games. */
void RoomCam_SetPath(RoomCam *c) {
    f32 out[3];
    f32 p[3][3];
    f32 a;
    f32 b;
    f32 t;

    Camera_SetDefaults();
    gRoomCameras.ratio0 = c->pathPos + RoomCam_PlayerRatio(c, 0);
    if (gRoomCameras.lastCam == c->head) {
        gRoomCameras.ratio0Eased += (gRoomCameras.ratio0 - gRoomCameras.ratio0Eased) / 6.0f;
        c = RoomCam_PathStep(gRoomCameras.lastCam, gRoomCameras.ratio0Eased);
    } else {
        gRoomCameras.lastCam = c->head;
        gRoomCameras.ratio0Eased = gRoomCameras.ratio0;
    }
    a = (f32)100000 * flFraction(gRoomCameras.ratio0Eased);
    t = a / (f32)100000;
    b = (f32)100000 - a;
    p[0][0] = c->pts[1][0][0];
    p[0][1] = c->pts[1][0][1];
    p[0][2] = c->pts[1][0][2];
    p[1][0] = c->unk168[0];
    p[1][1] = c->unk168[1];
    p[1][2] = c->unk168[2];
    p[2][0] = c->pts[1][1][0];
    p[2][1] = c->pts[1][1][1];
    p[2][2] = c->pts[1][1][2];
    bezier_point_xyz((Vec3 *)p[0], p[1], (Vec3 *)p[2], (Vec3 *)out, t);
    gCamera.pos.x = c->eye[0] = out[0];
    gCamera.pos.y = c->eye[1] = out[1];
    gCamera.pos.z = c->eye[2] = out[2];
    if (c->angles[2] != c->angles[3]) {
        gCamera.roll = c->angles[2] + (s32)(a * (c->angles[3] - c->angles[2]) / (f32)100000);
    } else {
        gCamera.roll = c->angles[2];
    }
    if (c->fov0 != c->fov1) {
        gCamera.fov = (b * c->fov0 + a * c->fov1) / (a + b);
    } else {
        gCamera.fov = c->fov0;
    }
    p[0][0] = c->pts[2][0][0];
    p[0][1] = c->pts[2][0][1];
    p[0][2] = c->pts[2][0][2];
    p[1][0] = c->unk174[0];
    p[1][1] = c->unk174[1];
    p[1][2] = c->unk174[2];
    p[2][0] = c->pts[2][1][0];
    p[2][1] = c->pts[2][1][1];
    p[2][2] = c->pts[2][1][2];
    bezier_point_xyz((Vec3 *)p[0], p[1], (Vec3 *)p[2], (Vec3 *)out, t);
    gCamera.target.x = out[0];
    gCamera.target.z = out[2];
    gCamera.target.y = out[1];
}

/* Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose
   zone our player is in, keeping the current one among equals); a new camera waits up to 8
   frames when it ranks below the old one, then gets its lights, the room parts it shows and its
   switches, and starts by its type.
   Both games. */
/* 226 against 228 instructions: after the part-flag loop the original keeps the camera address (selected index times
   0x198) in two registers and hoists the address of the switch-bit word out of the bit loop, and its flag-word loop
   uses other temporaries; the rest matches in order
   Both games. */
#ifdef NON_MATCHING
void RoomCam_ChooseAndUpdate(void) {
    RoomCam *c;
    u16 i;
    RoomCams *t = &gRoomCameras;
    u16 k;
    u8 sel;
    u8 best;

    gRoomCameras.unk4 = 0;
    if (gRoomCameras.unk0 == 0) {
        return;
    }
    sel = 0xFF;
    if (gRoomCameras.unk6 != 0) {
        sel = gRoomCameras.cur;
    } else {
        for (i = 0, best = sel; i < t->count; i++) {
            if (t->cams[i].on == 0 || RoomCam_IsPlayerInside(i, &t->cams[i]) != 1) {
                continue;
            }
            if (best == 0xFF) {
                best = t->cams[i].priority;
                sel = i;
            } else if (best == t->cams[i].priority) {
                if (t->unk3 == i) {
                    sel = i;
                }
            } else if (best < t->cams[i].priority) {
                best = t->cams[i].priority;
                sel = i;
            }
        }
    }
    if (sel == 0xFF) {
        if (t->unk3 == 0xFF) {
            sel = 0;
        } else {
            Camera_SendToRenderer();
            return;
        }
    }
    if (t->unk3 == sel) {
        if (t->sameFrames < 0xFF) {
            t->sameFrames++;
        }
    } else {
        if (t->unk3 != 0xFF) {
            if (t->cams[sel].priority < t->cams[t->unk3].priority && t->sameFrames < 8) {
                t->sameFrames++;
                Camera_SendToRenderer();
                return;
            }
            t->unk4 = 1;
        }
        t->unk3 = sel;
        t->sameFrames = 0;
        RoomLight_SetCurrent(t->cams[sel].light);
        for (k = 0; k < D_00470090.nParts; k++) {
            D_00470090.partFlags[k] &= ~1;
            if (((s32 *)t->cams[sel].parts)[(u32)k >> 5] & (1 << (k % 32))) {
                D_00470090.partFlags[k] |= 1;
            }
        }
        memcpy(t->unk1C, t->cams[sel].unk188, 8);
    }
    c = &t->cams[sel];
    for (k = 0; k < 4; k++) {
        if (c->switches & (1 << k)) {
            gWorldState.cameraSwitch[k] = 1;
        } else {
            gWorldState.cameraSwitch[k] = 0;
        }
    }
    switch (c->type) {
    case 1:
        t->lastCam = c;
        RoomCam_SetFixed(c);
        break;
    case 8:
        RoomCam_SetPath(c);
        break;
    default:
        RoomCam_SetRail(c);
        break;
    }
    Camera_SendToRenderer();
}
#endif

/* Each frame of a message: the camera between its keys.
   Both games. */
void MsgCam_UpdateKeys(void) {
    ViewCam c;
    CamKey *e;
    f32 t;
    s32 d;

    if (D_0023BD48 == NULL || D_0023BD4C == NULL) {
        return;
    }
    c = *(ViewCam *)&gViewMatrix;
    e = D_0023BD48;
    if (e[1].time == 0xFFFF) {
        c.v.cam.pos = e->pos;
        c.v.cam.fov = e->fov;
        c.v.cam.roll = e->roll;
    } else {
        d = e[1].time - e->time;
        t = d == 0 ? 1.0f : (f32)(gMsgWork.frames - e->time) / (f32)d;
        bezier_point_xyz(&e->pos, e->tan, &e[1].pos, &c.v.cam.pos, t);
        if (e->roll != e[1].roll) {
            if (e->rollEase != 0.0f) {
                c.v.cam.roll = (s32)Math_EaseBetween(e->roll, e[1].roll, t, e->rollEase) & 0xFFFF;
            } else {
                c.v.cam.roll = e->roll + (s32)(t * (e[1].roll - e->roll));
            }
        } else {
            c.v.cam.roll = e->roll;
        }
        if (e->fov != e[1].fov) {
            if (e->fovEase != 0.0f) {
                c.v.cam.fov = Math_EaseBetween(e->fov, e[1].fov, t, e->fovEase);
            } else {
                c.v.cam.fov = e->fov + t * (e[1].fov - e->fov);
            }
        } else {
            c.v.cam.fov = e->fov;
        }
    }
    e = D_0023BD4C;
    if (e[1].time == 0xFFFF) {
        c.v.cam.target = e->pos;
    } else {
        d = e[1].time - e->time;
        t = d == 0 ? 1.0f : (f32)(gMsgWork.frames - e->time) / (f32)d;
        bezier_point_xyz(&e->pos, e->tan, &e[1].pos, &c.v.cam.target, t);
    }
    if (disabled_feature_query_zero(0x2B) == 0) {
        *(ViewCam *)&gViewMatrix = c;
        Camera_SendToRenderer();
    }
}

/* Each frame of a message: the cut's channels at their time, then the camera from them.
   Both games. */
void MsgCam_UpdateCut(void) {
    CutKey *k;
    f32 step;
    s32 i;

    if (gMsgCut.on == 0) {
        return;
    }
    if (gOptions.halfRate != 0) {
        step = 1.0f;
    } else {
        step = 0.5f;
    }
    if (gMsgCut.time <= gMsgCut.end) {
        for (i = 0; i < 12; i++) {
            k = gMsgCut.keys[i];
            if (k == NULL) {
                continue;
            }
            if (i == 8) {
                gMsgCut.val[i] = k->val;
            } else {
                gMsgCut.val[i] = plFCVFcurveInterpolateHermite(gMsgCut.time, k[0].val, k[0].time, k[0].out,
                                                                  k[1].val, k[1].time, k[1].in);
            }
            if (!(gMsgCut.time + step < k[1].time)) {
                gMsgCut.keys[i]++;
            }
        }
        gMsgCut.time += step;
    }
    if (disabled_feature_query_zero(0x2B) == 0) {
        gCamera.pos.x = gMsgCut.val[1];
        gCamera.pos.y = gMsgCut.val[2];
        gCamera.pos.z = gMsgCut.val[3];
        gCamera.target.x = gMsgCut.val[5];
        gCamera.target.y = gMsgCut.val[6];
        gCamera.target.z = gMsgCut.val[7];
        gCamera.roll = (u32)(65536.0f * gMsgCut.val[0] / kTwoPi + 0.5f) & 0xFFFF;
        gCamera.fov = Camera_FovFromZoom(gMsgCut.val[4]) / D_00239EAC;
        Camera_SendToRenderer();
    }
}
