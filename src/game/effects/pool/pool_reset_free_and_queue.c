// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > effects > pool > pool_reset_free_and_queue.c */
/* The pool of effects: emptying it, putting an effect back, and queueing its two lists for drawing.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "game_effects_pool_decls.h"

extern Obj250L *D_0023BDC8;     /* the free list: its first */
extern Obj250L *D_0023BDC4;     /* its last */
extern Obj250L *gRenderWorkTail[2];  /* each list's last */
extern Obj250L *gRenderWorkHead[2];  /* each list's first */

void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
s32 Camera_IsPointOnScreen(Vec3 *pos);
void Effect_QueuePictureDraw(Obj250L *o);

/* Empties the effect pool so no effect is left on screen: links all 168 effects into the free list, clears both
   lists and frees the effect parts. Runs when a game is set up, a room is left and a message's (cutscene's) data is
   freed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_ResetPool(void) {
    s32 i;
    Obj250L *p;
    u8 *q;

    D_0023BDC8 = D_003CE5B0;
    D_0023BDC4 = &D_003E67E0;
    for (i = 0; i < 168; i++) {
        p = &D_003CE5B0[i];
        memset(p, 0, sizeof(Obj250L));
        if (i + 1 != 168) {
            p->prev = &D_003CE5B0[i + 1];
        }
    }
    for (i = 1; i >= 0; i--) {
        gRenderWorkHead[i] = NULL;
        gRenderWorkTail[i] = NULL;
        D_0023BDCC[i] = 0;
    }
    D_0023BDC0 = 168;
    Effect_FreeAllInList(0);
    Effect_FreeAllInList(1);
#ifdef VERSION_F2
    q = FIELD(&gOptions, u8 *, 0x90);
#else
    q = gOptions.unk84;
#endif
    D_0023BDBC = 256;
    /* @bug: 256 parts are counted as free, but the loop clears only as many as there are effects. */
    for (i = 0; i < 168; i++) {
        *q = 0;
        q += 0x70;
    }
}

/* Takes effect p out of its list and puts it last in the free list, hidden and stopped, so it leaves the screen.
   Every effect update calls it when its effect ends. Always returns 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Effect_Free(Obj250L *p) {
    Obj250L *prev;
    Obj250L *next;

    p->visible = 0; /* not drawn */
    p->active = 0;
    prev = p->prev;
    if (prev == NULL) {
        next = p->next;
        gRenderWorkHead[p->list] = next;
        if (next == NULL) {
            gRenderWorkTail[p->list] = NULL;
        } else {
            next->prev = NULL;
        }
    } else if (p->next == NULL) {
        gRenderWorkTail[p->list] = prev;
        prev->next = NULL;
    } else {
        prev->next = p->next;
        p->next->prev = p->prev;
    }
    D_0023BDCC[p->list]--;
    if (D_0023BDC4 != NULL) {
        D_0023BDC4->prev = p;
    } else {
        D_0023BDC8 = p;
    }
    p->prev = NULL;
    D_0023BDC4 = p;
    D_0023BDC0++;
    return 1;
}

/* Frees every effect of list (0 or 1) and empties it. Effect_ResetPool calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_FreeAllInList(u8 list) {
    Obj250L *p;

    for (p = gRenderWorkHead[list]; p != NULL; p = p->next) {
        Effect_Free(p);
    }
    gRenderWorkHead[list] = NULL;
    gRenderWorkTail[list] = NULL;
    D_0023BDCC[list] = 0;
}

#pragma push
#pragma optimize_for_size off

/* Queues the visible effects of list 0 for drawing, once a frame (Effect_QueueBothLists), sorted by their distance
   from the camera. Two switches of the effect decide how: with switch 0x8000 on it is drawn in the 3D world, and then
   with switch 0x2000 also on each of its parts is queued on its own (Eff_QueueParts), else the whole effect is.
   Without switch 0x8000 it is drawn as a flat picture, and only when it is on screen. Effects whose owner is not
   drawn are left out.
   Code note: built with the compiler set to favour speed over size (the #pragma lines), as the original was, so it
   rebuilds exactly. match: optimize_for_size off.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_QueueList0(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = gRenderWorkHead[0]; o != NULL; o = o->next) {
        if ((o->owner != NULL && (u8)o->owner->drawn == 0) || o->active == 0 || o->visible == 0) {
            continue;
        }
        if (o->flags & 0x8000) {
            if (o->flags & 0x2000) {
                Eff_QueueParts(o);
            } else {
                if (o->mtx != NULL) {
                    flmatCopy(&m, o->mtx);
                    add_matrix_translation_xyz(&m, o->pos.x, o->pos.y, o->pos.z);
                    v[0] = m.m[3][0];
                    v[1] = m.m[3][1];
                    v[2] = m.m[3][2];
                } else {
                    v[0] = o->pos.x;
                    v[1] = o->pos.y;
                    v[2] = o->pos.z;
                }
                v[3] = 1.0f;
                DrawCb_AddByCameraDistance(D_00343330, o, v);
            }
        } else if (Camera_IsPointOnScreen(&o->pos) == 1) {
            Effect_QueuePictureDraw(o);
        }
    }
}

#pragma pop

#pragma push
#pragma optimize_for_size off


/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_f2.c. */
/* Queues the visible effects of list 1 for drawing, once a frame: sorted by their distance from the camera, or, when
   the effect's switch 0x10000 is on, by its depth value instead (DrawCb_AddByDepth). Effect_QueueBothLists calls it.
   File 2 has its own copy, which its Effect_QueueBothListsF2 calls.
   Code note: built to favour speed, as Effect_QueueList0 is. match: optimize_for_size off.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_QueueList1(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = gRenderWorkHead[1]; o != NULL; o = o->next) {
        if (o->active == 0 || o->visible == 0) {
            continue;
        }
        if (o->mtx != NULL) {
            flmatCopy(&m, o->mtx);
            add_matrix_translation_xyz(&m, o->pos.x, o->pos.y, o->pos.z);
            v[0] = m.m[3][0];
            v[1] = m.m[3][1];
            v[2] = m.m[3][2];
        } else {
            v[0] = o->pos.x;
            v[1] = o->pos.y;
            v[2] = o->pos.z;
        }
        v[3] = 1.0f;
        if (o->flags & 0x10000) {
            DrawCb_AddByDepth(D_00343330, o, NULL);
        } else {
            DrawCb_AddByCameraDistance(D_00343330, o, v);
        }
    }
}

#pragma pop

/* Queues both lists of effects for drawing, once a frame as the game draws its picture (Ingame_RenderFrame).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_QueueBothLists(void) {
    Effect_QueueList0();
    Effect_QueueList1();
}
