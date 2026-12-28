// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > task_pool_room_sound_and_camera_control.c */
/* GAME.BIN: the task pool, the room's sound data, the forced room camera and the pools' reset functions. A catch-all
 * file whose subjects are not split yet. A task is a small program that runs every frame until it frees itself.
 *
 * Tasks: Task_ResetPool, Task_Alloc, Task_Free, create_callback_task; the jobs: Job_RunAndCleanAll. Room sound:
 * RoomSound_Load,
 * RoomSound_ClearData, RoomSound_FindAtPoint; sound slots: SoundSlot_Alloc, SoundSlot_ResetPool,
 * Sound_StartFromBank.
 * The forced room camera: Camera_ForceRoomCamera holds a camera for a
 * time, RoomCamera_ReleaseForced ends it, Camera_ToggleOverride and
 * RoomCamera_SetOverride change the override kind. Resets for a new room:
 * Room_ClearWork, Zone_ResetPool, Shot_ResetPool.
 *
 * Games: Both games.
 * Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "collection_f2.h"
#include "dog_f1.h"
#include "game_not_sorted_yet_types.h"
#include "room_sound_and_camera_control_decls.h"
#include "world_state.h"

typedef struct {
    u8 unk0[0x1F0];
} Actor1F0;
typedef struct {
    u8 unk0[0x40];
} Actor40;

/* A sound definition (0x20 bytes): which entry of its bank table, and more. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xC - 0x2];
    u8 unkC;
    u8 unkD;
    u8 bank;            /* 0x0E: its entry in the bank table (8 bytes each) */
    u8 unkF[0x13 - 0xF];
    u8 unk13;           /* 0x13: (table 0) the id it plays as */
    u8 unk14[0x20 - 0x14];
} SndDef;

typedef struct {
    u8 unk0[8];
} SndBank;

/* A playing sound (0x40 bytes, pool D_003B8490). */
typedef struct {
    void *prev;
    void *next;
    void *owner;        /* 0x08 */
    u8 on;              /* 0x0C */
    u8 id;              /* 0x0D */
    u8 unkE;
    u8 unkF;
    SndBank *bank;      /* 0x10 */
    SndDef *def;        /* 0x14 */
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B[0x28 - 0x1B];
    u8 unk28;
    u8 unk29;
    u8 table;           /* 0x2A */
    u8 unk2B;
    void *unk2C;        /* 0x2C: the owner's unk28 */
    u8 unk30[0x40 - 0x30];
} SndSlot;

typedef struct {
    u8 unk0[0x28];
    void *unk28;
} SndOwner;

typedef struct {
    u8 unk0[0xC4];
} ActorC4;

/* A pooled object (D_003B2290) as Zone_FindKind1ById sees it. */
typedef struct ActorC4View {
    u8 unk0[0x28];
    struct ActorC4View *next;     /* 0x28 */
    u8 unk2C[4];
    u8 kind;                    /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;                     /* 0x40 */
} ActorC4View;


typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x1C - 3];
    u8 unk1C;
    u8 unk1D[0x880 - 0x1D];
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 unk88C[0x894 - 0x88C];
    s32 unk894;
    u8 unk898[0x920 - 0x898];
    s32 unk920[0x80];
    Blk40 unkB20[0x80];
    u8 unk2B20[0x2C70 - 0x2B20];
    s32 unk2C70[4];
    s32 unk2C80[0x80];
    u8 unk2E80[0x4730 - 0x2E80];
    u8 unk4730[0x10][0x60];
    Blk40 unk4D30[0x80];
    u8 unk6D30[5];
    u8 unk6D35[8];
    u8 unk6D3D[3];
} Work470090;

typedef struct Actor110 {
    u8 active;
    u8 unk1[2];
    u8 unk3;
    s8 unk4;
    u8 unk5[0x1C - 5];
    void (*fn)(struct Actor110 *p);
    u8 unk20[0x110 - 0x20];
} Actor110;

typedef struct {
    s32 unk0;
    Actor110 *unk4;
    s32 unk8;
} Unk387650;

/* The tasks: 0x20 objects of 0xC0 bytes (D_003E6A30) with a free stack, in a list from
   gTaskFirst (run by func_005437C0) to D_0023BDE4. */
typedef struct Task {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[3];
    u8 index;           /* 0x06: in D_003E6A30 */
    u8 unk7[0x14 - 7];
    void (*update)(struct Task *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    struct Task *next;  /* 0x1C */
    struct Task *prev;  /* 0x20 */
    u8 unk24[4];
    void *owner;        /* 0x28 */
    u8 unk2C[0xC0 - 0x2C];
} Task;

typedef Task ObjC0;

/* The room's sound sources and ambient sounds (from the room data) and its reverb. */
typedef struct {
    u8 unk0;            /* 0x00 */
    u8 used;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    s32 data[8][3];     /* 0x04: the eight corners of its box (x, y, z in whole game units) */
    u8 unk64[4];
} SoundSrc;             /* 0x68 */

typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[8];
} RoomAmbient;          /* 0x1C */

typedef struct {
    SoundSrc src[32];       /* 0x000 */
    RoomAmbient amb[4];     /* 0xD00 */
    s16 unkD70;             /* 0xD70 */
    s8 unkD72;              /* 0xD72 */
    u8 reverbDelay;         /* 0xD73 */
    s32 unkD74;             /* 0xD74: reverb depth (or-ed in) */
    u8 reverbFeedback;      /* 0xD78 */
    u8 unkD79[0xD80 - 0xD79];
} Work3941A0;

typedef struct {
    f32 v[3];
} AreaVec;

/* One face (corners a, b, c of area z's box) of SoundSource_BoxContainsPoint's test: the face's three corners as
   floats, the way the face points (n[k]; a flat face with no direction ends the test with 0), a corner to measure
   from (q[k]), and the point raised 10 game units. */
#define AREA_FACE(k, a, b, c)                                                               \
    t[0].v[0] = z->data[a][0];                                                              \
    *t0y = z->data[a][1];                                                                   \
    t[0].v[2] = z->data[a][2];                                                              \
    t[1].v[0] = z->data[b][0];                                                              \
    t[1].v[1] = z->data[b][1];                                                              \
    t[1].v[2] = z->data[b][2];                                                              \
    t[2].v[0] = z->data[c][0];                                                              \
    t[2].v[1] = z->data[c][1];                                                              \
    t[2].v[2] = z->data[c][2];                                                              \
    if (VER_LABEL(func_00340630, func_343630)(t[0].v, t[1].v, t[2].v, n[k]) == 0) {       \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = t[0];                                                                            \
    pt = *(AreaVec *)p;                                                                     \
    *py += 10.0f

typedef struct {
    s32 unk0;
    u8 data[0x60];      /* 0x04 */
    s32 unk64;          /* 0x64 */
} SoundSrcDef;

typedef struct {
    s32 used;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    f32 pos[3];         /* 0x08 */
    s32 unk14;          /* 0x14 */
    s32 unk18;          /* 0x18 */
} RoomAmbientDef;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 reverbDepth;    /* 0x08 */
    s32 reverbDelay;    /* 0x0C */
    s32 reverbFeedback; /* 0x10 */
} RoomReverbDef;

/* A record of 0x198 bytes in gRoomCameraUse (its first byte: in use). */
typedef struct {
    u8 used;
    u8 unk1[0x198 - 0x1];
} Rec198;
extern Actor1F0 gShots[0x40];
extern Actor1F0 *gFreeShotStack[0x40];
extern s32 gShotLast;
extern s32 gShotFirst;
extern Actor40 D_003B8490[0x40];
extern Actor40 *D_00386750[0x40];
extern s16 D_0023BD98;
extern s32 D_0023BD9C;
extern s32 D_0023BDA0;
extern SndDef gSoundDefsMain[];
extern SndBank D_006EBFA0[];
extern SndDef gSoundDefsSecond[];
extern SndBank D_006E2090[];
extern SndDef gSoundDefsThird[];
extern SndBank D_006D6120[];
extern ActorC4 D_003B2290[0x80];
extern ActorC4 *D_00386410[0x80];
extern s32 D_0023BD8C;
extern s32 gZoneList;
extern Work470090 D_00470090;
extern Unk387650 gJobHooks[2];
extern Actor110 gJobs[3][10];
extern ObjC0 D_003E6A30[0x20];
extern ObjC0 *D_00386A50[0x20];
extern Task *D_0023BDE4;        /* the list's last */
extern Task *gTaskFirst;        /* its first */
extern u8 D_003939E0[0x7C0];
extern Work3941A0 D_003941A0;
extern s16 gForcedCameraTime[];
extern s8 D_003AEF75[];
extern u8 gRoomCamerasCurrent[];
extern Rec198 gRoomCameraUse[];
extern u8 D_003AEF52[];

SndSlot *SoundSlot_Alloc(s32 last);
void Camera_ClearForcedCamera(void);
void draw_choice_cursor(void);
void Timer_Draw(void);
s32 SoundSource_BoxContainsPoint(f32 *p, SoundSrc *z);
void Enemy_HideAndSetResetCode(Thing *t);
void Job_UnregisterDrawFunctions(void);

/* Empties the list of 32 tasks (small programs that run every frame, such as a moving part of a room or a timed text)
   and marks every place in it free to use. Called when the game starts, when a room is left and between messages
   (Game_ClearAllSubsystems, Room_ClearForLeaving, Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Task_ResetPool(void) {
    u8 i;

    memset(D_003E6A30, 0, sizeof(D_003E6A30));
    D_0023BDE4 = 0;
    D_0023BDE0 = 0x20;
    gTaskFirst = 0;
    for (i = 0; i < 32; i++) {
        D_00386A50[i] = &D_003E6A30[i];
    }
}

/* Takes a free task from the 32, clears it and adds it to the tasks that run each frame: first in the running order
   when last is 0, else last. Out: the task, or nothing (NULL) when all 32 are in use. create_callback_task and the room
   script command that makes linked tasks call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Task *Task_Alloc(s32 last) {
    Task *t;

    if (D_0023BDE0 == 0) {
        return NULL;
    }
    D_0023BDE0--;
    t = D_00386A50[D_0023BDE0];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)D_003E6A30) / sizeof(Task);
    if (gTaskFirst == NULL) {
        D_0023BDE4 = t;
        gTaskFirst = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = gTaskFirst;
        t->prev = NULL;
        gTaskFirst->prev = t;
        gTaskFirst = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDE4;
        D_0023BDE4->next = t;
        D_0023BDE4 = t;
    }
    return t;
}

/* Ends a task: marks it unused, puts it back among the free ones and takes it out of the running order, so it stops
   running. Out: 1, or 0 when no task was in use. Each task calls it on itself when it finishes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Task_Free(void *p) {
    Task *t = p;

    if (D_0023BDE0 == 0x20) {
        return 0;
    }
    t->active = 0;
    D_00386A50[D_0023BDE0] = t;
    D_0023BDE0++;
    if (gTaskFirst == t) {
        if (t->next == NULL) {
            D_0023BDE4 = NULL;
            gTaskFirst = NULL;
        } else {
            t->next->prev = NULL;
            gTaskFirst = t->next;
        }
        return 1;
    }
    if (D_0023BDE4 == t) {
        if (t->prev == NULL) {
            D_0023BDE4 = NULL;
            gTaskFirst = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BDE4 = t->prev;
        }
        return 1;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    return 1;
}

/* Starts a task (kind 5) that runs the step fn every frame for owner (an enemy, a room job or a room script command
   that wants something moved or timed). Out: the task, or nothing (NULL) when all 32 are in use. Used all over the game
   for moving room parts, effects and timers.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void *create_callback_task(void *owner, void *fn) {
    Task *t = Task_Alloc(1);

    if (t == NULL) {
        return NULL;
    }
    t->active = 1;
    t->kind = 5;
    t->update = fn;
    t->unk18 = 0;
    t->owner = owner;
    return t;
}

/* Clears a block of 1,984 bytes the room jobs use (D_003939E0; what it holds is not known yet), so nothing from the
   last room is left in it. Called when the game starts, when a room is left and between messages
   (Game_ClearAllSubsystems, Room_ClearForLeaving, Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_ClearLargeRecords(void) {
    memset(D_003939E0, 0, sizeof(D_003939E0));
}

/* Clears the room's sound data (its sound areas, its sounds from set places, and its echo) and sets the echo's depth to
   its starting mark (0x80000000, which RoomSound_Load then adds the room's own depth to). Called when the game starts,
   when a room is left and by RoomSound_Load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomSound_ClearData(void) {
    memset(&D_003941A0, 0, sizeof(D_003941A0));
    D_0023BE4C = 0;
    D_003941A0.unkD74 = 0x80000000;
    D_0023BE48 = 0;
}

/* Reads the room's sound data f when a room is loaded: its sound areas (up to 32, each a box in the room with a sound
   number and a rank, the higher rank winning where two meet), its sounds from set places (up to 4, each at a place),
   the room's own sound number for anywhere outside the areas, and its echo (depth, delay and how much of it comes
   back). The room loading code calls it (still in assembly; nothing in our C does).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomSound_Load(s32 *f) {
    s8 i;
    SoundSrc *e;
    s32 *off;
    s32 n1;
    s32 n2;
    RoomAmbient *a;
    u8 *d;
    RoomReverbDef *r;

    /* Start from empty. */
    RoomSound_ClearData();
    /* The file starts with the number of sound areas and of placed sounds, then where each one's record is. */
    n1 = f[0];
    n2 = f[1];
    off = f + 2;
    if (n1 != 0 || n2 != 0) {
        D_0023BE4C = n1;
        D_0023BE48 = n2;
        /* Copy each sound area: its rank, its sound number and its box. */
        for (e = D_003941A0.src, i = 0; i < D_0023BE4C; i++, off++, e++) {
            d = (u8 *)f + *off;
            e->unk0 = ((SoundSrcDef *)d)->unk0;
            e->used = 1;
            e->unk2 = ((SoundSrcDef *)d)->unk64;
            memcpy(e->data, ((SoundSrcDef *)d)->data, sizeof(e->data));
        }
        /* Copy each placed sound: whether it is on, its sound and settings, and its place. */
        for (i = 0, a = D_003941A0.amb; i < D_0023BE48; i++, a++) {
            d = (u8 *)f + *off++;
            a->used = ((RoomAmbientDef *)d)->used;
            a->unk1 = ((RoomAmbientDef *)d)->unk14;
            a->unk2 = ((RoomAmbientDef *)d)->unk4;
            a->unk4 = ((RoomAmbientDef *)d)->unk18;
            *(Vec3 *)a->pos = *(Vec3 *)((RoomAmbientDef *)d)->pos;
        }
        /* After those come the room's own sound number and its echo settings. */
        r = (RoomReverbDef *)((u8 *)off + n1 * sizeof(SoundSrc) + n2 * sizeof(RoomAmbient));
        D_003941A0.unkD70 = r->unk0;
        D_003941A0.unkD72 = r->unk4;
        D_003941A0.unkD74 |= r->reverbDepth;
        D_003941A0.reverbDelay = r->reverbDelay;
        D_003941A0.reverbFeedback = r->reverbFeedback;
    }
}

/* Answers 1 when point p is on the front side of a flat surface (a "plane"): the one through point q that faces the way
   n points; else 0. SoundSource_BoxContainsPoint tests each side of a sound area's box with it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Plane_IsPointInFront(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Answers 1 when point p, raised 10 game units, is inside sound area z's box (eight corners), testing it against
   each of the box's six faces in turn; 0 at the first face it is in front of (or when a face is flat, or either
   argument is missing).
   When it runs: RoomSound_FindAtPoint calls it for each sound area when the game needs the area a point is in; the
   player hears the sound of the area they stand in.
   Code note (match): the first face is written out (the later five use AREA_FACE), and the heights of the first
   corner and of the point are reached through pointers; that gives the original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 SoundSource_BoxContainsPoint(f32 *p, SoundSrc *z) {
    f32 *t0y;
    f32 *py;
    AreaVec pt;
    f32 n[6][3];
    AreaVec q[6];
    AreaVec t[3];

    if (p == NULL || z == NULL) {
        return 0;
    }
    /* Face 0 (corners 0, 3, 1), written out; the point is raised by 10 units once its copy is made. */
    t[0].v[0] = z->data[0][0];
    t0y = &t[0].v[1];
    *t0y = z->data[0][1];
    t[0].v[2] = z->data[0][2];
    t[1].v[0] = z->data[3][0];
    t[1].v[1] = z->data[3][1];
    t[1].v[2] = z->data[3][2];
    t[2].v[0] = z->data[1][0];
    t[2].v[1] = z->data[1][1];
    t[2].v[2] = z->data[1][2];
    if (VER_LABEL(func_00340630, func_343630)(t[0].v, t[1].v, t[2].v, n[0]) == 0) {
        return 0;
    }
    q[0] = t[0];
    pt = *(AreaVec *)p;
    py = &pt.v[1];
    *py += 10.0f;
    if (Plane_IsPointInFront(pt.v, q[0].v, n[0])) {
        return 0;
    }
    /* The other five faces. */
    AREA_FACE(1, 0, 1, 4);
    if (Plane_IsPointInFront(pt.v, q[1].v, n[1])) {
        return 0;
    }
    AREA_FACE(2, 0, 4, 3);
    if (Plane_IsPointInFront(pt.v, q[2].v, n[2])) {
        return 0;
    }
    AREA_FACE(3, 6, 7, 5);
    if (Plane_IsPointInFront(pt.v, q[3].v, n[3])) {
        return 0;
    }
    AREA_FACE(4, 6, 2, 7);
    if (Plane_IsPointInFront(pt.v, q[4].v, n[4])) {
        return 0;
    }
    AREA_FACE(5, 6, 5, 2);
    return Plane_IsPointInFront(pt.v, q[5].v, n[5]) ? 0 : 1;
}

/* Answers the sound number of the room at a place: that of the highest-ranked sound area whose box holds the place,
   else the room's own number (also when no place is given). What each number sounds like is in the room's sound files,
   not here. Character and effect code asks it as things move (Char_SettleAfterMove, Effect_UpdateOnCharacterJoint,
   Effect_SpawnInZone, Net_ReportHit).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u16 RoomSound_FindAtPoint(f32 *p) {
    s8 i;
    s8 sel = -1;
    s32 best = 0;
    SoundSrc *z;

    if (p == NULL) {
        return D_003941A0.unkD70;
    }
    for (i = 0, z = D_003941A0.src; i < 32; i++, z++) {
        if (z->unk0 != 0 && (z->used & 1) && SoundSource_BoxContainsPoint(p, z) == 1 && best < z->unk0) {
            best = z->unk0;
            sel = i;
        }
    }
    if (sel < 0) {
        return D_003941A0.unkD70;
    }
    return D_003941A0.src[sel].unk2;
}

/* Finds the room's doorway zone (a zone of kind 1: an area of the room that leads somewhere else) with number id. Out:
   the zone, or nothing (NULL) when there is none. The jobs that walk a player out of a room or back from a zone use it
   (Job_WalkPlayerOutOfRoom, Job_ReturnPlayerFromZone).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
struct ActorC4View *Zone_FindKind1ById(u8 id) {
    ActorC4View *p;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    p = (ActorC4View *)gZoneList;
    while (p != NULL) {
        if (p->kind == 1) {
            if (p->id == id) {
                return p;
            }
            p = p->next;
        } else {
            p = p->next;
        }
    }
    return NULL;
}

/* Empties the list of 64 shots (bullets, thrown things and other moving hits) and marks every place in it free to use.
   Called when the game starts, when a room is left and between messages (Game_ClearAllSubsystems, Room_ClearForLeaving,
   Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Shot_ResetPool(void) {
    u8 i;

    memset(gShots, 0, sizeof(gShots));
    gShotLast = 0;
    gFreeShotCount = 0x40;
    gShotFirst = 0;
    for (i = 0; i < 64; i++) {
        gFreeShotStack[i] = &gShots[i];
    }
}

/* Hides an enemy (not drawn) when it is placed, and sets its byte 0xC2B by its type (what the numbers do is not known
   yet; GiantBee_Init calls the same byte the enemy's sub-kind): 0x11 for a zombie (type 1); 1 for an alpha hunter
   (0x16), a leechman (0x1B) and type 0x2D; 6 for type 0x20; 2 for types 0x21 and 0x29; 4 for Thanatos (0x2B). Types
   0x20, 0x21, 0x29 and 0x2D are not named for File 1 yet. The room's enemy placement and the enemy set changes call it
   (Placement_CreateRoomEnemies, EnemySet_ApplyToEnemy).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_HideAndSetResetCode(Thing *t) {
    if (t == NULL) {
        return;
    }
    t->visible = 0; /* not drawn */
    switch (t->kind) {
    case 1:
        t->unkC2B = 0x11;
        break;
    case 0x16:
        t->unkC2B = 1;
        break;
    case 0x1B:
        t->unkC2B = 1;
        break;
    case 0x20:
        t->unkC2B = 6;
        break;
    case 0x21:
        t->unkC2B = 2;
        break;
    case 0x29:
        t->unkC2B = 2;
        break;
    case 0x2B:
        t->unkC2B = 4;
        break;
    case 0x2D:
        t->unkC2B = 1;
        break;
    }
}

/* Gives every room job its leaving step when a room is left or the game starts (Room_ClearForLeaving,
   Game_ClearAllSubsystems). There are 10 jobs for each of 3 players. Each job names the step it runs when it is cut off
   (its byte 3; 0: none), such as giving a claim back or a camera. During a message scene (game phase 4) it lets go of
   the two job hooks whose job has ended (the screen drawing a job asked for), frees the jobs with no leaving step, and
   runs every other job once at its leaving step (it swaps that step with the job's current one first). Otherwise it
   runs the second and third players' jobs once at their leaving step, takes the jobs' drawing off the screen and clears
   every job.
   Name: worked out from what it does.

   How the games differ: File 2, offline, sets gGame.playerNo to each player's number while their jobs run, then puts it
   back.

   Games: Both games.
   Versions: Japanese. */
void Job_RunAndCleanAll(void) {
    Actor110 *p;
    Unk387650 *q;
    s32 i;
    s32 j;
    u8 t;
#ifdef VERSION_F2
    u8 savedPlayer = gGame.playerNo;
#endif

    p = gJobs[0];
    if (gGame.state == 4) {
        q = gJobHooks;
        for (i = 0; i < 2; i++) {
            if (q->unk4 != NULL && q->unk8 != 0) {
                if (q->unk4->active == 0 || q->unk4->unk3 == 0) {
                    Job_Unhook(i);
                }
            } else {
                Job_Unhook(i);
            }
        }
        for (i = 0; i < 3; i++) {
#ifdef VERSION_F2
            if (is_session_offline() == 1) {
                gGame.playerNo = i;
            }
#endif
            for (j = 0; j < 10; j++, p++) {
                if (p->active == 0 || p->unk3 == 0) {
                    memset(p, 0, sizeof(Actor110));
                } else {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
    } else {
        p = gJobs[1];
        for (i = 1; i < 3; i++) {
#ifdef VERSION_F2
            if (is_session_offline() == 1) {
                gGame.playerNo = i;
            }
#endif
            for (j = 0; j < 10; j++, p++) {
                if (p->active != 0 && p->fn != NULL && p->unk3 != 0) {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
        Job_UnregisterDrawFunctions();
        memset(gJobs, 0, sizeof(gJobs));
    }
#ifdef VERSION_F2
    gGame.playerNo = savedPlayer;
#endif
}

/* Takes the room jobs' two pieces of screen drawing off the screen (the choice cursor and the timer digits) and clears
   the job hooks (the record of which job asked for each). Called when play ends (GamePhase_LeavePlay) and by
   Job_RunAndCleanAll.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_UnregisterDrawFunctions(void) {
    unregister_render_callback(draw_choice_cursor);
    unregister_render_callback(Timer_Draw);
    memset(gJobHooks, 0, sizeof(gJobHooks));
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Ends any forced room camera when a room's work is cleared (Room_ClearWork): clears its time and the camera's override
   kind (D_003AEF75: which special way the camera is being run; 0 is the normal choice of room cameras).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Camera_ClearForcedCamera(void) {
    gForcedCameraTime[0] = 0;
    D_003AEF75[0] = 0;
}

/* Switches the camera's override kind (which special way the camera is run; 0 is the normal choice of room cameras):
   kind 1 goes back to 0 (normal), any other kind goes to 3. What kinds 1 and 3 show on screen is not known yet. The
   struggle steps call it when a character struggles free of a grab (Player_StepStruggle, Struggle_RunStepF2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Camera_ToggleOverride(void) {
    if ((u8)D_003AEF75[0] == 1) {
        D_003AEF75[0] = 0;
    } else {
        D_003AEF75[0] = 3;
    }
}

/* Shows the room from camera n and holds it there for v frames (30 a second; 0xFFFF holds it until it is let go): it
   marks the camera in use and sets the camera's override kind to 4 (a forced room camera). The code locks and the room
   jobs use it to show what the player is working on.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Camera_ForceRoomCamera(u8 n, u16 v) {
    gForcedCameraTime[0] = v;
    gRoomCamerasCurrent[0] = n;
    D_003AEF75[0] = 4;
    gRoomCameraUse[n].used = 1;
}

/* Lets go of the forced room camera: sets the override kind back to 0 (normal), clears the camera's in-use mark and its
   time, and lets the game pick the room camera again (RoomCam_ChooseAndUpdate). It does nothing when no camera is held
   (0xFF). The code locks and room jobs call it when they end.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomCamera_ReleaseForced(void) {
    u8 n = gRoomCamerasCurrent[0];

    if (n != 0xFF) {
        D_003AEF75[0] = 0;
        gRoomCameraUse[n].used = 0;
        gRoomCamerasCurrent[0] = 0xFF;
        gForcedCameraTime[0] = 0;
        RoomCam_ChooseAndUpdate();
    }
}

/* Sets the camera's override kind (which special way the camera is run; 0 normal, 4 a forced room camera) to s, and
   starts the camera's own step again from 0 (D_003AEF52). The door zones (Zone_OnDoorTouched, Zone_StepDoor) and the
   door walk call it when a character goes through a door.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomCamera_SetOverride(s8 s) {
    D_003AEF75[0] = s;
    D_003AEF52[0] = 0;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Empties the list of 128 zones (the areas of a room where something happens when a character steps in) and marks every
   place in it free to use. Called when the game starts, when a room is left and between messages
   (Game_ClearAllSubsystems, Room_ClearForLeaving, Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_ResetPool(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    gFreeZoneCount = 0x80;
    gZoneList = 0;
    for (i = 0; i < 128; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/room_clear_work_f2.c. */
/* File 1's reset of the room work area (D_00470090) when the player goes into a room or a message scene starts, so
   nothing from the last room stays: the bindings of room models to moving poses and their looks (-1: none), the model
   records (copied back from the room's saved starting set), the 16 interaction records, the effect tints and flags, the
   timed-text mark (gGame.unk3A) and any forced camera. It also sets three bytes at the start of the area to 1, 1 and 4
   (their use is not known yet).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Room_ClearWork(void) {
    Work470090 *w;
    s32 i;

    D_00470090.unk1C = 0;
    D_00470090.unk0 = 1;
    D_00470090.unk1 = 1;
    w = &D_00470090;
    D_00470090.unk2 = 4;
    for (i = 0; i < 8; i++) {
        w->unk6D35[i] = 0;
    }
    w->unk894 = -1;
    w->unk888 = 0;
    w->unk884 = 0;
    w->unk880 = 0;
    for (i = 0; i < 4; i++) {
        w->unk2C70[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        w->unk2C80[i] = 0;
        w->unkB20[i] = w->unk4D30[i];
        w->unk920[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        memset(D_00470090.unk4730[i], 0, 0x60);
    }
    gWorldState.effectTint[0] = 0;
    gWorldState.effectTint[1] = 0;
    gWorldState.effectTint[2] = 0;
    gWorldState.effectTint[3] = 0;
    gWorldState.effectFlags = 0;
    gGame.unk3A = 0;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    gGame.unkBD = 0;
#endif
    Camera_ClearForcedCamera();
}

/* Empties the list of 64 sound places (one for each sound playing from a thing in the room) and marks every place free
   to use. Called when the game starts, when a room is left and between messages (Game_ClearAllSubsystems,
   Room_ClearForLeaving, Msg_ReleaseForNext).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void SoundSlot_ResetPool(void) {
    u8 i;

    memset(D_003B8490, 0, sizeof(D_003B8490));
    D_0023BD9C = 0;
    D_0023BD98 = 0x40;
    D_0023BDA0 = 0;
    for (i = 0; i < 64; i++) {
        D_00386750[i] = &D_003B8490[i];
    }
    D_0023BE08 = 0;
}

/* Plays sound number id from one of the game's three sound lists (table 0, 1 or 2: gSoundDefsMain, gSoundDefsSecond,
   gSoundDefsThird; which sounds each holds is not sorted out yet) from a character, enemy, shot or effect (owner), in a
   free sound place, so the sound moves with it. It does nothing when no place is free. Enemies and weapons call it all
   over the game (their attack and hurt sounds, shots).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Sound_StartFromBank(SndOwner *owner, s32 id, u8 table) {
    SndSlot *s;
    SndDef *d;

    if ((s = SoundSlot_Alloc(1)) != NULL) {
        if (owner->unk28 != NULL) {
            s->unk2C = owner->unk28;
        } else {
            s->unk2C = NULL;
        }
        s->owner = owner;
        switch (table) {
        case 0:
            d = &gSoundDefsMain[id];
            s->bank = &D_006EBFA0[d->bank];
            s->id = d->unk13;
            break;
        case 1:
            d = &gSoundDefsSecond[id];
            s->bank = &D_006E2090[d->bank];
            s->id = id;
            break;
        case 2:
            d = &gSoundDefsThird[id];
            s->bank = &D_006D6120[d->bank];
            s->id = id;
            break;
        }
        s->on = 1;
        s->def = d;
        s->unkE = d->unk0;
        s->unkF = d->unk1;
        s->unk19 = d->unkC;
        s->unk1A = d->unkD;
        s->table = table;
        s->unk2B = 0;
        s->unk28 = 0;
        s->unk29 = 0;
    }
}
