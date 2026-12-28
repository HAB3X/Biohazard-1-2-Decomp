/* BOTH GAMES | engine > drawing > pool.c */
/* The draw list the game rebuilds every frame, so that things are drawn back to front (far ones first, so near ones
   cover them). Each entry is a draw callback: a function to run later, with what it draws (DrawCb: the function, its
   argument, its depth). The 256 entries come from a pool, a fixed block reused every frame; a stack of their numbers
   (gCallbackIdTop, gCallbackIdCount) says which are free. Entries are sorted into 0xA0 (160) buckets by depth, threaded
   into one list (gDrawCallbackBuckets, Capcom's plpl lists), which is walked far to near. Distances are in game units;
   anything over 50,000 from the camera is not queued.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "drawcb.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_starting_up_decls.h"
#include "engine_drawing_decls.h"

extern void (*gFrameCallbacks[])(void);
DrawCb *DrawCb_Take(void);
void DrawCb_Return(void);
void DrawCb_InsertByDistance(DrawCb *e, u32 *head);

typedef struct {
    f32 v[4];
} F4;
#define gCallbackIdsEnd ((u16 *)gDrawCallbackPool)

/* DrawCb_Init: Cb stands for callback. Empties the draw list (the frame's list of things to draw, each a function to
   call with its value). It sets up the 0xA0 (160) buckets, the slots that set the drawing order (plplInit), and puts
   all 256 entry numbers back on the free stack (the pile of unused entries, taken from the top: 255 on the bottom, 0 on
   top). DrawCb_ResetAndRun runs it at the start of every frame; the start-up and game set-up code also use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_Init(void) {
    s32 id;
    s32 i;

    plplInit(0xA0, gDrawCallbackBuckets);
    D_0023BB7C = 1; /* a byte no C code reads (use not known yet) */
    gCallbackIdTop = gCallbackIdsEnd;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--gCallbackIdTop = id;
    }
    gCallbackIdCount = 0x100;
}

/* Runs every frame (30 a second) from run_frame_tasks: empties the draw list (DrawCb_Init), then runs every function on
   the frame callback list (gFrameCallbacks, gFrameCallbackCount of them), which queue this frame's drawing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_ResetAndRun(void) {
    void (**cb)(void);
    s32 n;

    DrawCb_Init();
    n = gFrameCallbackCount;
    cb = gFrameCallbacks;
    while (n != 0) {
        (*cb)();
        n--;
        cb++;
    }
}

/* DrawCb_Reset: Cb stands for callback.
   Puts all 256 entry numbers back on the free stack, as DrawCb_Init does, and is meant to clear the entries. The
   start-up, game set-up and COLLECTION code use it.
   @bug: it clears the first entry 256 times and leaves the other 255 as they were.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_Reset(void) {
    s32 i;
    u16 id;

    for (i = 0; i < 256; i++) {
        memset(gDrawCallbackPool, 0, sizeof(DrawCb));
    }
    gCallbackIdTop = gCallbackIdsEnd;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--gCallbackIdTop = id;
    }
    D_0023BB74 = 0; /* a count no C code reads (use not known yet) */
    gCallbackIdCount = 0x100;
}

/* DrawCb_AddByDepth: Cb stands for callback. Queues a drawing: the function fn will be called with arg when the frame's
   list is drawn, at depth depth (0 to 0x9F; a bigger depth is drawn earlier, further back), in bucket 0x9F minus depth.
   Answers the depth, or -1 when the pool is empty or depth is 0x100 or more (the entry then goes back). The effects
   code uses it.
   @bug: depths 0xA0 to 0xFF pass the check and land before the buckets, in the words in front of them.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 DrawCb_AddByDepth(void *fn, void *arg, s32 depth) {
    DrawCb *e;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    if (depth >= 0x100) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->depth = depth;
    e->pos[2] = kOneTenth; /* its sorting distance: a tenth (entries queued by depth are not sorted by it) */
    plplAdd((u32 *)e, &gDrawCallbackBuckets[0x9F - depth]);
    return depth;
}

/* DrawCb_AddByDistance: Cb stands for callback. Queues a drawing (the function fn, called with arg) at distance dist
   from the camera (0 to 50,000 game units; below 0 counts as 0), sorted among the entries of its bucket. Its depth is
   its share of 128 of the range (0 near, 128 at 50,000), and it goes in bucket 127 minus depth, so far things are drawn
   first and near things over them. Answers the depth, or -1 when the pool is empty or dist is over 50,000. The in-game
   drawing uses it for pictures and effects.
   @bug: a distance of exactly 50,000 gives depth 128, so its bucket (127 - depth) is -1, the word before the buckets.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 DrawCb_AddByDistance(void *fn, void *arg, f32 dist) {
    DrawCb *e;
    s32 far = 50000;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    if (!(dist <= (f32)far)) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->pos[2] = dist;
    e->depth = 128.0f * (dist / (f32)far);
    DrawCb_InsertByDistance(e, &gDrawCallbackBuckets[127 - e->depth]);
    return e->depth;
}

/* DrawCb_RunFrame: Cb stands for callback.
   Draws the frame: walks the draw list from the far end to the near and runs each entry's function. The in-game frame
   (Ingame_RenderFrame) runs it once a frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_RunFrame(void) {
    u32 p = (u32)gDrawCallbackBuckets;

    for (;;) {
        p = plplNext(&p);
        if (p == 0) {
            break;
        }
        ((DrawCb *)p)->fn((DrawCb *)p);
    }
}

/* DrawCb_Take: Cb stands for callback.
   Takes a free entry from the pool (its number off the top of the free stack), cleared; NULL when none is left. The
   DrawCb_AddByDepth, DrawCb_AddByDistance and DrawCb_AddByCameraDistance use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
DrawCb *DrawCb_Take(void) {
    DrawCb *e;
    u16 id;

    if (gCallbackIdCount == 0) {
        return NULL;
    }
    id = *gCallbackIdTop++;
    gCallbackIdCount--;
    e = &gDrawCallbackPool[id];
    memset(e, 0, sizeof(DrawCb));
    return e;
}

/* DrawCb_Return: Cb stands for callback.
   Gives back the entry just taken, by stepping the free stack back one (only the latest take can be returned). The
   DrawCb_AddByDepth, DrawCb_AddByDistance and DrawCb_AddByCameraDistance use it when they refuse an entry.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_Return(void) {
    if (gCallbackIdCount < 0x100) {
        gCallbackIdTop--;
        gCallbackIdCount++;
    }
}

/* DrawCb_InsertByDistance: Cb stands for callback. Links entry e into the list at head, in front of the first entry
   that is as near as it or nearer, so the list stays far to near. A link to an entry has 1 added to it (its lowest
   on-off digit set); a link without it leads to the next bucket, where the search stops. Runs each time something is
   queued by distance (DrawCb_AddByDistance, DrawCb_AddByCameraDistance).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void DrawCb_InsertByDistance(DrawCb *e, u32 *head) {
    u32 t;
    DrawCb *n;

    for (;;) {
        t = *head;
        if (t == 0 || !(t & 1)) {
            *head = (u32)e | 1;
            e->next = t;
            return;
        }
        n = (DrawCb *)(t & ~1);
        if (n->pos[2] <= e->pos[2]) {
            *head = (u32)e | 1;
            e->next = t;
            return;
        }
        head = &n->next;
    }
}

/* DrawCb_AddByCameraDistance: Cb stands for callback. Queues a drawing (the function fn, called with arg) by how far
   pos is from the camera (gCamera.pos), as DrawCb_AddByDistance does with that distance. Answers the depth (0 to 128),
   or -1 when the pool is empty or pos is over 50,000 game units away. The in-game drawing uses it for held items and
   effect parts.
   @bug: a distance of exactly 50,000 gives depth 128 and a bucket of -1, as DrawCb_AddByDistance does.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos) {
    F4 d;
    f32 c[3];
    f32 p[3];
    DrawCb *e;
    s32 far = 50000;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    c[0] = gCamera.pos.x;
    c[1] = gCamera.pos.y;
    c[2] = gCamera.pos.z;
    p[0] = pos[0];
    p[1] = pos[1];
    p[2] = pos[2];
    d.v[2] = flvecCalcDistance(c, p);
    if (d.v[2] < 0.0f) {
        d.v[2] = 0.0f;
    }
    if (!(d.v[2] <= (f32)far)) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    *(F4 *)e->pos = d;
    e->depth = 128.0f * (d.v[2] / (f32)far);
    DrawCb_InsertByDistance(e, &gDrawCallbackBuckets[127 - e->depth]);
    return e->depth;
}
