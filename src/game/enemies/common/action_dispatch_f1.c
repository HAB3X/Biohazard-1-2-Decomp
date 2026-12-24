/* FILE 1 ONLY | game > enemies > common > action_dispatch_f1.c */
/* The sliding model, File 1: a big room object (handled as an enemy) that slides along a track. This file has its
   shape, its table of actions, its frame and its set-up.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "sliding_model_f1.h"
#include "options.h"
#include "room.h"
#include "room_model_turn.h"
#include "vu0.h"

/* One ball of the shape that hits are tested against: centre, radius, flags. */
typedef struct {
    Vec3 center;
    f32 radius;
    u32 flags;
} SlidingSphere;

/* The sliding model's shape: five balls of radius 150 along its length; the row with radius -1 ends the list. */
SlidingSphere gSlidingModelShape[] = {
    { { 0.0f, 150.0f, -350.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f, -175.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,    0.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,  175.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,  350.0f }, 150.0f, 0 },
    { { 0.0f,   0.0f,    0.0f },  -1.0f, 0 },
};

/* Where the sliding model starts. */
Vec3 gSlidingModelHome = { 3550.0f, 0.0f, 800.0f };

/* Its actions, by the number in act[0]: 0 set up, 1 start sliding, 2 slide, 3 finish one run. */
SlidingAction gSlidingModelActions[4] = {
    (SlidingAction)SlidingModel_Init,
    (SlidingAction)start_sliding,
    SlidingModel_Update,
    (SlidingAction)SlidingModel_FinishCycle,
};

/* Runs the sliding model for one frame.

   When the game runs it: once a frame while the sliding model is in the room.
   In: t, the sliding model. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_Run(Thing *t) {
    t->moveFlags = 0x13; /* walls do not stop it (movement flags 0x13) */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->noHitTimer = 0xFF; /* nothing can hit it */
    gSlidingModelActions[t->act[0]](t); /* run the current action */
}

/* Action 0: sets the sliding model up, over two frames.

   In: s, the sliding model. Out: nothing; after the second frame it is in action 1.
        frame 1: put it at its start place, a quarter turn round, not drawn, with its shape for hits
        frame 2: take over the first model the room's script lists: copy that model's place, tie the model to this
        object so that it moves with it, and find the room object with id 0x1A (kept as "link")

   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_Init(SlidingModel *s) {
    SlidingLink *p;
    s32 addr;

    if (s->act[1] == 0) {
        flmatInit(&s->matrix);
        Mtx_SetAngles(s->rot[0], s->rot[1], s->rot[2], &s->matrix);
        s->act[1] = 1;
        s->visible = 0; /* not drawn */
        s->layerCount = 1;
        s->enemyFlags |= 0x1305;
        s->shadowDef = NULL;
        s->hitShape = gSlidingModelShape;
        s->enemyFlags |= 2;
        /* A place in its own work area, rounded up to 16 bytes, for the model's pose. */
        addr = (s32)s->work;
        addr = (addr + 16) & ~15;
        s->bound = (SlidingPose *)addr;
        s->pos = gSlidingModelHome;
        s->rot[0] = 0;
        s->rot[1] = -0x4000;
        s->rot[2] = 0;
        s->home = s->pos;
        s->event = 0;
        s->step = 0;
    } else {
        s->act[0] = 1;
        s->act[1] = 0;
        s->index = ((RoomModelScript *)gOptions.script)->models[0];
        flmatCopy(&s->bound->matrix, &D_00470090.partMtx[s->index]);
        s->bound->origin = *(Vec3 *)D_00470090.partMtx[s->index].m[3];
        bind_model_slot_to_pose(s->index, &s->bound->matrix);
        for (p = gRoomModelList; p != NULL; p = p->next) {
            if (p->id == 0x1A) {
                break;
            }
        }
        s->bound->link = p;
    }
}
