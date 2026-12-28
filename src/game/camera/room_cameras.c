// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > camera > room_cameras.c */
/* The room's cameras: which camera shows the player, and where it looks.

   Every room comes with a list of cameras. Each camera covers a box-shaped zone of the room (eight corners). When our
   player's character stands in a camera's zone, that camera is used; where zones overlap, the camera with the higher
   priority wins. A camera is one of nine types:
        1     fixed: it stands still and looks at one point
        2 to 7, 9   on a rail: the eye slides between two points as the player moves from one end of the zone to the
              other. What it looks at depends on the type (see RoomCam_SetRail)
        8     a path: several cameras chained end to end; eye and target follow curves along the whole chain
   The last two functions drive the camera during a "message" scene (a short scripted scene), from key frames.

   Games: Both games.
   Versions: Japanese. */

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

/* A camera as the room's file gives it (numbers on the right are where each value sits in the file's record). */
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

/* The start of the room's camera file: how many cameras, then where each one's record starts. */
typedef struct {
    u8 unk0[4];
    u16 count;          /* 0x4 */
    u8 unk6[2];
    s32 offs[1];        /* 0x8: each camera's, from here */
} RoomCamFile;

/* Three numbers: a place or a direction. */
typedef struct {
    f32 v[3];
} CamVec;

/* One face of a camera's zone, for RoomCam_IsPlayerInside. It takes three of the box's corners, works out which way
   that face points and keeps one point on it (face number k), then copies the player's place, raised by 10 game
   units, ready for the test. The last two arguments say where the first corner's height and the raised height go. */
#define CAM_FACE(k, a, b, c_, ydst, pyexpr)                                                 \
    t[0].x = c->zone[a][0];                                                                \
    (ydst) = c->zone[a][1];                                                                \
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
    pt = *(CamVec *)p->pos;                                                                 \
    (pyexpr) += 10.0f

/* The game's view matrix and camera settings together, so both can be copied at once (16 bytes at a time). */

typedef union {
    struct {
        Mat44 view;
        Camera cam;
    } v;
    u128 q[11];
} ViewCam;              /* gViewMatrix and gCamera together (copied by 16 bytes) */


void RoomCam_Load(RoomCamFile *f);
void RoomCam_BuildZoneEdges(RoomCam *c, s32 which);
s8 RoomCam_IsPlayerInside(u16 i, RoomCam *c);
f32 RoomCam_PointRatio(f32 *ends, s32 which, f32 x, f32 z);
void bezier_point_xyz(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);
void RoomCam_SetFixed(RoomCam *c);
void RoomCam_SetRail(RoomCam *c);
void RoomCam_SetPath(RoomCam *c);

/* Sets up the room's cameras from the room's camera file.

   When the game runs it: when a room is loaded.
   In: f, the camera file. Out: nothing; gRoomCameras holds every camera, none of them switched on yet.

   How the games differ: File 2 also starts with "no camera chosen" (cur 0xFF).

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

    /* Start clean: no camera chosen yet, and the player this machine plays is the one the cameras follow. */
    memset(t, 0, sizeof(RoomCams));
    n = f->count;
    /* Switch camera choosing on (RoomCam_ChooseAndUpdate does nothing while the first value is 0). The number of the
       camera in use last frame starts as 0xFF, none. The third value starts at 0, and a number is set to 80.0; nothing
       in this file reads either, and what does is not known yet. */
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
    /* Copy each camera of a known type (1 to 9) out of the file: its angles, zoom, zone corners, its four pairs of
       points, the room parts it shows, its light and its priority. */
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
            /* The eye starts at the second pair's first point. Then the two ends of its zone are worked out (the first
               and the fourth pair of points give their lengths). */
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
    /* Join the path cameras (type 8) into chains: each one with no camera before it starts a chain; every camera in the
       chain remembers the chain's first camera and how far along the chain it is. */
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

/* Works out one end of a camera's zone: two of its corners on the floor, and the direction of each of the two edges
   there.

   In: c, the camera; which, end 0 or end 1. Out: nothing; c->ends and c->dirs are filled in. RoomCam_PointRatio uses
   them to tell how far the player is between the two ends.
   RoomCam_Load calls it twice for each camera (end 0, then end 1) when the room loads.

   Which corners: two small tables in the game's data each hold four rows of four corner numbers (corners 0-3 are the
   box's top four, 4-7 the four below them). The camera's endCorners word picks the row: its lowest two bits for end 0
   (first table), the two bits at bit 16 for end 1 (second table). The second and fourth number of a row are stored as
   4-7, so 4 is taken off to reach the matching top corner. Only each corner's across (x) and depth (z) are used: the
   height is set to 0, so all four points lie on the floor.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Chooses the room camera for this frame and points the game's camera with it.

   When the game runs it: once a frame during play.
   What the player sees: the view changes as the character walks from one camera's zone into another's.

   How it chooses: a camera the room's script holds wins (room jobs set and clear a hold word for it). Otherwise, of
   the cameras that are switched on and whose
   zone the player is in, the one with the highest priority; among equals the present camera is kept. With no camera
   found, the present one stays (or camera 0 at the very start). A change to a camera of lower priority waits up to 8
   frames, so the view does not flicker at a zone's edge. On a change the new camera's light is set, the room parts it
   shows are switched on and the others off. Every frame, change or not, the chosen camera's four switches are copied
   for the room's script to read.
   RoomCamera_UpdateOverride and RoomCamera_ReleaseForced call it.

   Name: worked out from what it does.
   match: it stands before RoomCam_IsPlayerInside, and idx is a wide copy of the counter: the original does not cut the
   counter down again at each use.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef VERSION_F1
void RoomCam_ChooseAndUpdate(void) {
    u16 i;
    RoomCams *t = &gRoomCameras;
    u16 k;
    u8 sel;
    u8 best;
    Room *r;
    s32 idx;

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
            if (t->cams[t->unk3].priority > t->cams[sel].priority && t->sameFrames < 8) {
                t->sameFrames++;
                Camera_SendToRenderer();
                return;
            }
            t->unk4 = 1;
        }
        t->unk3 = sel;
        t->sameFrames = 0;
        RoomLight_SetCurrent(t->cams[sel].light);
        r = &D_00470090;
        for (k = 0; k < r->nParts; k++) {
            idx = k;
            r->partFlags[idx] &= ~1;
            if (t->cams[sel].parts[(u32)idx >> 5] & (1 << (k % 32))) {
                r->partFlags[idx] |= 1;
            }
        }
        memcpy(gRoomCameras.unk1C, t->cams[sel].unk188, 8);
    }
    for (k = 0; k < 4; k++) {
        idx = k;
        if (t->cams[sel].switches & (1 << idx)) {
            gWorldState.cameraSwitch[idx] = 1;
        } else {
            gWorldState.cameraSwitch[idx] = 0;
        }
    }
    switch (t->cams[sel].type) {
    case 1:
        gRoomCameras.lastCam = &t->cams[sel];
        RoomCam_SetFixed(&t->cams[sel]);
        break;
    case 8:
        RoomCam_SetPath(&t->cams[sel]);
        break;
    default:
        RoomCam_SetRail(&t->cams[sel]);
        break;
    }
    Camera_SendToRenderer();
}
#endif

/* Works out which way a triangle faces: a direction of length 1 at right angles to it.

   In: a, b, p, the three corners. Out: out, the direction; returns 0 when the three points lie in a line (no
   direction), 1 otherwise. RoomCam_IsPlayerInside calls it six times, once for each face of a camera's zone.

   Name: from Monster Hunter 1's symbol list (the "src: MH1-SYM" tag below gives its address there).
   Games: Both games.
   Versions: Japanese. */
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

/* Returns 1 when point p is on the front side of the flat surface through q that faces direction n; 0 when not.
   RoomCam_IsPlayerInside uses it to test the player against each face of a camera's zone, every frame.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Plane_IsInFront(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Tells whether our player's character stands inside a camera's zone.

   In: i, the camera's number (not used); c, the camera. Out: 1 when inside; 0 when outside.
   RoomCam_ChooseAndUpdate calls it every frame for each camera that is switched on.
   How it works: the zone is a box with six faces. The character's place, raised by 10 game units, must be behind all
   six.

   Name: worked out from what it does.
   match: t0y and py hold the addresses of two heights, so those two are worked out ahead of the corners'.
   Games: File 1 only.
   Versions: Japanese. */
s8 RoomCam_IsPlayerInside(u16 i, RoomCam *c) {
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];
    CamVec pt;
    f32 n[6][3];
    Vec3 q[6];
    Vec3 t[3];
    f32 *t0y;
    f32 *py;

    CAM_FACE(0, 0, 3, 1, *(t0y = &t[0].y), *(py = &pt.v[1]));
    if (Plane_IsInFront(pt.v, &q[0].x, n[0])) {
        return 0;
    }
    CAM_FACE(1, 0, 1, 4, *t0y, *py);
    if (Plane_IsInFront(pt.v, &q[1].x, n[1])) {
        return 0;
    }
    CAM_FACE(2, 0, 4, 3, *t0y, *py);
    if (Plane_IsInFront(pt.v, &q[2].x, n[2])) {
        return 0;
    }
    CAM_FACE(3, 6, 7, 5, *t0y, *py);
    if (Plane_IsInFront(pt.v, &q[3].x, n[3])) {
        return 0;
    }
    CAM_FACE(4, 6, 2, 7, *t0y, *py);
    if (Plane_IsInFront(pt.v, &q[4].x, n[4])) {
        return 0;
    }
    CAM_FACE(5, 6, 5, 2, *t0y, *py);
    return !Plane_IsInFront(pt.v, &q[5].x, n[5]);
}

/* Points the game's camera for a fixed room camera (type 1).

   What the player sees: the view from a camera that does not move.
   In: c, the room camera. Out: nothing; gCamera gets the eye (the second pair's first point), the angles, the roll, the
   zoom, and the point it looks at (the third pair's first point).
   RoomCam_ChooseAndUpdate calls it every frame while a fixed camera is in use.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
    /* Work out a look-at point from the two angles. The original then throws it away: the three lines after it
       overwrite it with the third pair's first point. */
    flmatInit(m);
    Mtx_RotAngles(gCamera.angX, gCamera.angY, 0, m);
    v[0] = v[1] = 0.0f;
    v[2] = -gCamera.aimDist;
    flvecApplyMat33((f32 *)&gCamera.target, v, m);
    gCamera.target.x = c->pts[2][0][0];
    gCamera.target.y = c->pts[2][0][1];
    gCamera.target.z = c->pts[2][0][2];
}

/* Returns how far our player is from one end of a camera's zone to the other: 0 at that end, 1 at the far side.
   The rail and path cameras (RoomCam_SetRail, RoomCam_SetPath) call it every frame to place the camera.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 RoomCam_PlayerRatio(RoomCam *c, s32 which) {
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];

    return RoomCam_PointRatio(c->ends[0][0], which, p->pos[0], p->pos[2]);
}

/* Returns how far a point on the floor is across one end of a camera's zone: its distance in from the first edge,
   divided by the sum of that and its distance in from the second edge. 0 on the first edge, 1 on the second.
   RoomCam_PlayerRatio calls it every frame a rail or path camera is in use, with the player's place.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Finds the point between a camera's two points of one pair. The bigger t is beside u, the nearer the point is to the
   pair's second point: t alone gives the second point, u alone the first. RoomCam_SetRail calls it every frame to
   slide the eye and the look-at point.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomCam_BlendPoint(u8 pair, f32 *out, f32 t, RoomCam *c, f32 u) {
    f32 sum = t + u;

    out[0] = (u * c->pts[pair][0][0] + t * c->pts[pair][1][0]) / sum;
    out[1] = (u * c->pts[pair][0][1] + t * c->pts[pair][1][1]) / sum;
    out[2] = (u * c->pts[pair][0][2] + t * c->pts[pair][1][2]) / sum;
}

/* Points the game's camera for a rail camera (types 2 to 7 and 9).

   What the player sees: as the character walks through the zone, the camera glides along its rail; the picture never
   jumps, because the camera follows a sixth of the way each frame.
   In: c, the room camera. Out: nothing; gCamera is set. RoomCam_ChooseAndUpdate calls it every frame while a rail
   camera is in use.

   The eye: types 2, 4, 5, 6, 7 and 9 slide it between the second pair of points by how far the player is through the
   zone; roll and zoom are mixed the same way when the two ends differ. Type 3 keeps the eye fixed. What it looks at:
        2, 3  a point sliding between the third pair of points
        4     the player, at the height of that sliding point
        9     the player, 100 units up
        5     the third pair's first point, fixed
        6, 7  a point sliding between the third pair, by the player's place across the zone's other end; type 7
              also carries the eye along with it

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
    /* A new camera starts exactly at the player's place; the same camera as last frame moves a sixth of the way there.
       */
    if (gRoomCameras.lastCam != c) {
        gRoomCameras.lastCam = c;
        gRoomCameras.ratio0Eased = gRoomCameras.ratio0;
        gRoomCameras.ratio1Eased = gRoomCameras.ratio1;
    } else {
        gRoomCameras.ratio0Eased += (gRoomCameras.ratio0 - gRoomCameras.ratio0Eased) / 6.0f;
        gRoomCameras.ratio1Eased += (gRoomCameras.ratio1 - gRoomCameras.ratio1Eased) / 6.0f;
    }
    /* Turn the eased ratio into two weights for RoomCam_BlendPoint: how far along (a) and what is left (b). 100000 is
       only a scale: the blend divides by a + b, so any scale gives the same point. */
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

/* Returns the camera n places further along a path. RoomCam_SetPath calls it every frame a path camera is in use.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
RoomCam *RoomCam_PathStep(RoomCam *c, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        c = &gRoomCameras.cams[c->next];
    }
    return c;
}

/* Points the game's camera for a path camera (type 8).

   What the player sees: one long gliding shot through several zones.
   In: c, the path camera whose zone the player is in. Out: nothing; gCamera is set.
   How it works: the player's place along the whole chain is a number: the camera's place in the chain plus how far the
   player is through its zone. That number is followed a sixth of the way each frame. Its whole part picks the camera in
   the chain, and its fraction says how far between that camera's two ends. The eye and the point it looks at each
   follow a curve through that camera's points; roll and zoom are mixed as in RoomCam_SetRail. Each curve runs from a
   pair's first point to its second, bent toward a middle point the room's file gives (unk168 for the eye, unk174 for
   the look-at point). RoomCam_ChooseAndUpdate calls it every frame while a path camera is in use.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Moves the camera through a message scene, from key frames.

   What the player sees: the camera glides from one set position to the next during a short scripted scene.
   When the game runs it: once a frame while such a scene plays.
   How it works: two lists of key frames, one for the eye (with roll and zoom) and one for the point it looks at. Each
   key has a time (in frames, 30 a second); between two keys the place follows a curve, and roll and zoom go straight
   or with an ease. A next key whose time is 0xFFFF is not a time but an end marker: the camera stays on the last key.
   The game keeps where it is in each list in two words: the eye's key now (D_0023BD48) and the look-at point's key now
   (D_0023BD4C). Msg_Play calls it every frame of the scene.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
    /* Use the result. disabled_feature_query_zero is a left-over debug switch: on the disc it always answers 0, so this
       always runs. */
    if (disabled_feature_query_zero(0x2B) == 0) {
        *(ViewCam *)&gViewMatrix = c;
        Camera_SendToRenderer();
    }
}

/* Moves the camera through a "cut": a camera move stored as twelve curves.

   When the game runs it: once a frame while a cut plays.
   How it works: each curve is a list of key frames; the value at the present time is read off the curve (curve 8 is
   taken as it is). Time goes on by half a frame a call at 60 frames a second and a whole one at 30. Then the camera is
   set from the values: 1 to 3 the eye, 5 to 7 the point it looks at, 0 the roll, 4 the zoom. The roll is stored in
   radians (a full turn is two pi, about 6.28) and is turned into the game's angle units (65536 a full turn). The zoom
   is divided by 4/3 (the word D_00239EAC holds 1.333). Msg_Play calls it every frame of the scene.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
    /* Always runs: the debug switch always answers 0 on the disc (see MsgCam_UpdateKeys). */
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
