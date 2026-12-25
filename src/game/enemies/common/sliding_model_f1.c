/* FILE 1 ONLY | game > enemies > common > sliding_model_f1.c */
/* The sliding model, File 1: a big piece of a room (one of the room's own models) that slides back and forth along a
   track. The game runs it as an enemy, with a shape that players bump into. Which room has it, and what it looks
   like, is not known yet. This file has its shape, its table of actions, its frame and its set-up.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "sliding_model.h"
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

/* Runs the sliding model for one frame: it cannot be hit, then its current action runs (gSlidingModelActions).

   When the game runs it: once a frame while the sliding model is in the room.
   In: t, the sliding model. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_Run(Thing *t) {
    /* movement flags for this frame: walls do not stop it (1), it keeps its floor (2), and 0x10 (not known yet) */
    t->moveFlags = 0x13;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->noHitTimer = 0xFF; /* nothing can hit it: 0xFF is "never", the value written NO_HIT_FOREVER elsewhere */
    gSlidingModelActions[t->act[0]](t); /* run the current action */
}

/* Action 0: sets the sliding model up, over two frames.

   When the game runs it: on the sliding model's first two frames.
   In: s, the sliding model. Out: nothing; after the second frame it is in action 1 (start sliding).
        frame 1: put it at its start place, a quarter turn round, not drawn itself, with its shape for hits
        frame 2: take over the first model the room's script lists (the room piece that will slide): copy where that
        piece stands and tie the piece to this object, so that the piece moves when it moves. Then find the room
        object with id 0x1A, which moves with it too (kept as "link"); what that object is is not known yet

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_Init(SlidingModel *s) {
    SlidingLink *p;
    s32 addr;

    if (s->act[1] == 0) {
        /* Its turn as a matrix (sixteen numbers that place and turn a model), from its angles. */
        flmatInit(&s->matrix);
        Mtx_SetAngles(s->rot[0], s->rot[1], s->rot[2], &s->matrix);
        s->act[1] = 1;
        s->visible = 0; /* not drawn: the room piece it moves is what players see */
        s->layerCount = 1; /* one animation at a time */
        /* enemy flags: players' aim (1) and partners (0x200) skip it; 4, 0x100 and 0x1000 are not known yet */
        s->enemyFlags |= 0x1305;
        s->shadowDef = NULL; /* no shadow */
        s->hitShape = gSlidingModelShape;
        s->enemyFlags |= 2; /* not known yet */
        /* Room for the piece's place and turn inside its own work bytes. The address must be a multiple of 16 bytes,
           because the code that turns and moves the piece (the game's matrix maths) reads its numbers 16 bytes at a
           time from such addresses; so it is moved on to the next multiple of 16 (always by 1 to 16 bytes). */
        addr = (s32)s->work;
        addr = (addr + 16) & ~15;
        s->bound = (SlidingPose *)addr;
        s->pos = gSlidingModelHome;
        s->rot[0] = 0;
        s->rot[1] = -0x4000; /* a quarter turn */
        s->rot[2] = 0;
        s->home = s->pos; /* where its slides are measured from */
        s->event = 0;
        s->step = 0;
    } else {
        s->act[0] = 1; /* next: start sliding */
        s->act[1] = 0;
        s->index = ((RoomModelScript *)gOptions.script)->models[0]; /* the room piece it moves */
        flmatCopy(&s->bound->matrix, &D_00470090.partMtx[s->index]);
        s->bound->origin = *(Vec3 *)D_00470090.partMtx[s->index].m[3];
        bind_model_slot_to_pose(s->index, &s->bound->matrix);
        for (p = gRoomModelList; p != NULL; p = p->next) { /* look through the room's objects for id 0x1A */
            if (p->id == 0x1A) {
                break;
            }
        }
        s->bound->link = p;
    }
}
