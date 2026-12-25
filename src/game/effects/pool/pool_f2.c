/* FILE 2 ONLY | game > effects > pool > pool_f2.c */
/* The pool of effects (File 2): queueing the effects of both lists for drawing, and pushing a part toward the
   camera.
   Games: File 2 only.
   Versions: Japanese. */

/* File 2's own functions (no File 1 twin) in GAME.BIN that compile from the C of the engine's tarpad01.c: two calls
   each.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "vu0.h"
#include "effect_pool.h"
#include "dog_f1.h"
#include "engine_maths_decls.h"
#include "game_effects_pool_decls.h"

extern RenderWork *gRenderWorkHead;
extern u8 Effect_DrawCallback[];
void Effect_QueuePictureDraw();
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
typedef struct {
    u8 pad[0x24];
    Vec3 v;
} ChildV;

// src: MH1 0x00194DF0
/* Queues both lists of effects for drawing, once a frame as File 2 draws its picture (Ingame_RenderFrameF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_QueueBothListsF2(void) {
    Effect_QueueList0F2();
    Effect_QueueList1();
}

/* Queues for drawing each part of effect rw that changed this frame (rw->unkF4), by its distance from the camera, at
   its place moved by the record the effect follows. Effect_QueueList0F2 calls it for an effect with flags 0x8000 and
   0x2000.
   Name: worked out from what it does.
   How the games differ: File 1 does this job in Eff_QueueParts (pool_f1.c).
   Games: File 2 only.
   Versions: Japanese. */
void Effect_QueueParts(RenderWork *rw) {
    f32 pos[4];
    RenderChild *child;
    RenderChild **list = rw->list;
    s32 i;
    f32 *py = &pos[1];
    f32 *pz = &pos[2];
    f32 *pw = &pos[3];

    for (i = 0; i < rw->count; i++) {
        if (rw->unkF4[i] != 0) {
            child = list[i + 8];
            pos[0] = child->pos[0];
            *py = child->pos[1];
            *pz = child->pos[2];
            *pw = 1.0f;
            if (rw->unk1F0 != NULL) {
                pos[0] += rw->unk1F0->pos[0];
                *py += rw->unk1F0->pos[1];
                *pz += rw->unk1F0->pos[2];
            }
            DrawCb_AddByCameraDistance(rw->unk18, child, pos);
        }
    }
}

/* Queues the visible effects of list 0 for drawing, once a frame, when their owner (if any) is drawn: with flags
   0x8000 and 0x2000 their parts, with 0x8000 alone the effect itself by its distance from the camera, and without
   0x8000 as a picture when its place is on screen.
   Name: worked out from what it does.
   How the games differ: File 1 does this job in Effect_QueueList0.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_QueueList0F2(void) {
    RenderWork *rw;
    ActorD *owner;

    rw = gRenderWorkHead;
    if (rw != NULL) {
        f32 pos[4];
        f32 *py = &pos[1];
        f32 *pz = &pos[2];
        f32 *pw = &pos[3];

        do {
            owner = rw->owner;
            if ((owner == NULL || owner->drawn != 0) && rw->active != 0 && rw->visible != 0) {
                if (rw->flags & 0x8000) {
                    if (rw->flags & 0x2000) {
                        Effect_QueueParts(rw);
                    } else {
                        pos[0] = rw->pos[0];
                        *py = rw->pos[1];
                        *pz = rw->pos[2];
                        *pw = 1.0f;
                        if (rw->unk1F0 != NULL) {
                            pos[0] += rw->unk1F0->pos[0];
                            *py += rw->unk1F0->pos[1];
                            *pz += rw->unk1F0->pos[2];
                        }
                        DrawCb_AddByCameraDistance(Effect_DrawCallback, rw, pos);
                    }
                } else if (Camera_IsPointOnScreen(rw->pos) == 1) {
                    Effect_QueuePictureDraw(rw);
                }
            }
            rw = rw->next;
        } while (rw != NULL);
    }
}

/* Queues the visible effects of list 1 for drawing, once a frame: by depth when flag 0x10000 is set, else by their
   distance from the camera at their place (moved by their parent's matrix when they have one).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_QueueList1(void) {
    RenderWork *rw;
    f32 pos[4];
    Mat44 mat;

    rw = D_24AF94;
    if (rw != NULL) {
        f32 *mx = &mat.m[3][0];
        f32 *my = &mat.m[3][1];
        f32 *py = &pos[1];
        f32 *mz = &mat.m[3][2];
        f32 *pz = &pos[2];
        f32 *pw = &pos[3];

        do {
            if (rw->active != 0 && rw->visible != 0) {
                if (rw->unk1F0 != NULL) {
                    flmatCopy(&mat, (Mat44 *)rw->unk1F0);
                    add_matrix_translation_xyz(&mat, rw->pos[0], rw->pos[1], rw->pos[2]);
                    pos[0] = *mx;
                    *py = *my;
                    *pz = *mz;
                } else {
                    pos[0] = rw->pos[0];
                    *py = rw->pos[1];
                    *pz = rw->pos[2];
                }
                *pw = 1.0f;
                if (rw->flags & 0x10000) {
                    DrawCb_AddByDepth(Effect_DrawCallback, rw, 0);
                } else {
                    DrawCb_AddByCameraDistance(Effect_DrawCallback, rw, pos);
                }
            }
            rw = rw->next;
        } while (rw != NULL);
    }
}

/* Moves part e of effect o by s game units along the line from the camera, and keeps that as where the effect is
   drawn. The delayed-effect updates call it once a frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_PushPartTowardCamera(Obj250L *o, ChildV *e, f32 s) {
    f32 dir[4];

    PointToPoint(dir, gCameraPos, (f32 *)&e->v);
    Vec3_AddScaledDirection(s, dir, (f32 *)&e->v, o->unk1E4);
    e->v = *(Vec3 *)o->unk1E4;
}
