/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_29_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "thing.h"
#include "ver.h"
#include "effect.h"
#include "vu0.h"
#include "model_slot_curve.h"
#include "scenario_room_tasks.h"

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

extern u8 D_00470090[];

/* The room-counter burst task: its job (a counter falls from above 0x50 to 0; bursts and sounds mark the way). */
typedef struct {
    s32 args[5];        /* [0] the event flag, [1] the counter last seen, [3] row, [4] column */
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstTail;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstTail t;
} BurstJob;


/* Counts a room counter down to zero: a burst of effects at each drop and an event flag at 0x50 and at 0. */
typedef struct {
    s32 flag;           /* the event flag */
    s32 seen;           /* the counter last seen */
    s32 unk8;
    s32 row;
    s32 col;
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstArgs;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstArgs a;        /* 0x60 */
} BurstJob_11F0;


/* A collision proxy of class zero: what it does to the actor that touched it (a pending interaction, or a timed task). */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                /* 0x2 */
    u8 player;              /* 0x3 */
    u8 pad4[0x92 - 0x4];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB9 - 0x94];
    s8 unkAB9;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    u8 padACC[0xB99 - 0xACC];
    u8 unkB99;              /* 0xB99 */
} ProxyActor;

typedef struct {
    u8 pad0[0x34 - 0x0];
    void * actor;           /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

extern void (*D_006D67AC[])(Job *j);
extern void (*D_006D67B0[])(Job *j);

#define POSE_MATRIX(i) ((f32 *)(D_00470090 + ((i) << 6) + 0xB20))
#ifdef NON_MATCHING /* draft, same behaviour: the flag blocks and compare chain match with -O3,p, which pads case
   labels the original does not pad; the unpadded 3.0.1b103 gets the labels but copies `forward` another way */
/* match: a macro, not a function: the original writes the flag block out in each case */
/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2). */
#define APPLY_PROXY_FLAG(mode, id)                                                                                  \
    do {                                                                                                            \
        switch (mode) {                                                                                             \
        case 1:                                                                                                     \
            EvFlag_PutAsOurs(id, 1);                                                                                \
            break;                                                                                                  \
        case 2:                                                                                                     \
            if (is_session_offline() == 1) { \
                PlayerFlag_Put(id, 1, a->player);                                                                   \
            } else {                                                                                                \
                PlayerFlag_Put(id, 1, 0);                                                                           \
            }                                                                                                       \
            break;                                                                                                  \
        }                                                                                                           \
    } while (0)
#endif

/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */
typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x38 - 0x0];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB8 - 0x94];
    s8 placed;              /* 0xAB8 */
    u8 action;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    f32 unkACC;             /* 0xACC */
    u8 padAD0[0xB99 - 0xAD0];
    u8 unkB99;              /* 0xB99 */
} PlacedActor;



extern ListedModel *D_0023BDDC;

/* The puzzle lift job: raises or lowers the room's models (up when args[2] is set) by `offset`. */
typedef struct {
    u8 pad0[3];
    u8 type;                /* 0x03 */
    s8 step;                /* 0x04: 0 start, 1 move, 2 finish, 0x63 resume */
    s8 savedStep;           /* 0x05 */
    u8 pad6[0xC - 6];
    s16 offset;             /* 0x0C: how far the models are lifted */
    s16 timer;              /* 0x0E */
    u8 pad10[0x60 - 0x10];
    s32 args[3];            /* 0x60: its time, its event flag and the direction */
} LiftJob;

/* A model of the room's list as the lift moves it: its base height and its height now. */
typedef struct LiftedModel {
    s8 active;              /* 0x00 */
    s8 visible;             /* 0x01 */
    u8 pad2[3];
    u8 kind;                /* 0x05 */
    u8 pad6[0x1C - 6];
    struct LiftedModel *next;   /* 0x1C */
    u8 pad20[0x3C - 0x20];
    f32 y;                  /* 0x3C */
    u8 pad40[0xC4 - 0x40];
    f32 baseY;              /* 0xC4 */
} LiftedModel;

/* Moves every visible model of the room's list (except kind 0x1A) to its base height plus the lift's offset. */
#define LIFT_LIST_MODELS(job) \
    do { \
        LiftedModel *m_; \
        m_ = (LiftedModel *)D_0023BDDC; \
        while (m_ != NULL) { \
            if (m_->kind == 0x1A) { \
                m_ = m_->next; \
                continue; \
            } \
            if (m_->active != 0 && m_->visible != 0) { \
                m_->y = m_->baseY + (job)->offset; \
            } \
            m_ = m_->next; \
        } \
    } while (0)

/* The counter job's own data. */
typedef struct {
    s32 flag;               /* 0x00: the event flag it sets at the end */
    s32 last;               /* 0x04: the counter's value when it last looked */
    s32 firstResource;      /* 0x08: the resource of the first child */
    s32 row;                /* 0x0C: the counter's room */
    s32 col;                /* 0x10: and its slot */
    u8 pad14[4];
    void *child[2];         /* 0x18 */
    u8 pad20[8];
    u8 children;            /* 0x28: how many it started */
    u8 started;             /* 0x29 */
} CounterData;

/* A job that follows a counter of the room table gRoomCounters with two child tasks. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04: 0 start, 1 follow the counter, 2 wait for the children */
    u8 pad5;
    s8 busy;                /* 0x06 */
    u8 pad7[0x60 - 7];
    CounterData d;          /* 0x60 */
} CounterJob;

/* A child task of the counter job. */
typedef struct {
    u8 pad0[4];
    u8 kind;                /* 0x04 */
    u8 pad5;
    u8 resource;            /* 0x06 */
    u8 pad7[0x10 - 7];
    s16 wake;               /* 0x10 */
} CounterChild;

typedef struct { u8 v[2]; } ChildKinds;

/* The part of the scene tables (D_00470090) that holds the counters' target values. */
typedef struct {
    u8 pad0[0x2F00];
    s16 target[0x80][0x18];     /* 0x2F00: per room and counter, the value the room's file expects */
} CounterTargets;


typedef struct {
    f32 m[16];
} PoseMat;

/* The model slots' external poses (D_470090). */
typedef struct {
    u8 pad0[0xB20];
    PoseMat pose[1];
} PoseTab;

/* One key of a curve: the value at a frame. */
typedef struct {
    f32 value;
    s32 frame;
} CurveKey;

/* A task that moves a model slot along a curve. */
typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5;
    u8 slot; /* 0x06 */
    u8 pad7;
    u8 state; /* 0x08 */
    u8 pad9[3];
    s16 frame; /* 0x0C */
    s16 key;   /* 0x0E */
    u8 pad10[0x30 - 0x10];
    PoseMat pose; /* 0x30 */
} CurveTask;


/* File 1 only. */
static inline PoseMat *PoseAt(PoseTab *tab, u8 slot) {
    return &tab->pose[slot];
}

typedef struct {
    s32 id;
    s32 flag;
} CategorySixWork;


#pragma push
#pragma opt_loop_invariants off
/* A task that slides one room model along its x axis by a fixed curve (as many steps a frame as the half-rate
   option asks for), then gives its pose back.
   File 1 only. */
#pragma pop
