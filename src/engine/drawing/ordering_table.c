/* BOTH GAMES | engine > drawing > ordering_table.c */
/* Drawing things in the right order. Far things must be drawn before near things. The game sorts what it draws into
   a row of "buckets" by distance and then draws bucket after bucket. The buckets and the things in them form one
   chain, each link holding where in memory the next one is (its address). A link with its lowest bit set (1 added)
   marks "this next one is a thing to draw", not an empty bucket. Things and buckets sit at even places in memory, so
   that bit is free for the mark.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* plplInit: makes an empty row of buckets, each pointing to the next; the last points to nothing (0). The buckets set
   the order things are drawn in: bucket 0 is drawn first. In: count, how many; buckets, the memory for them. The game's
   list of things to draw each frame (pool.c's draw list) is built on these buckets; DrawCb_Init runs it at the start of
   every frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194890
void plplInit(s32 count, u32 *buckets) {
    s32 i;

    for (i = 0; i < count - 1; i++) {
        buckets[i] = (u32)&buckets[i + 1];
    }
    buckets[i] = 0;
}

/* plplAdd: puts a thing to draw into a bucket, in front of what is already there. In: item, the thing; bucket, the
   bucket. Runs each time something is queued to draw by its depth (DrawCb_AddByDepth), many times a frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194990
void plplAdd(u32 *item, u32 *bucket) {
    u32 head = *bucket;

    /* The bucket now leads to the thing, with the mark (| 1: "a thing to draw", which plplNext looks for); the thing
       leads on to whatever the bucket led to before. */
    *bucket = (u32)item | 1;
    *item = head;
}

/* plplNext: steps along the chain to the next thing to draw, passing over empty buckets. In: list, the place in the
   chain reached so far; it is moved on to the thing found. Out: where the next thing is in memory (its address), or 0
   at the end of the chain. Runs once for each thing as the frame's draw list is drawn (DrawCb_RunFrame).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001949B0
u32 plplNext(u32 *list) {
    u32 *item;
    u32 next;

    while (1) {
        /* The next link; nothing: the end of the chain. */
        item = (u32 *)*list;
        if (item == NULL) {
            return 0;
        }
        /* Marked (lowest bit 1): it leads to a thing to draw. Take the mark off and stop there. */
        next = *item;
        if (next & 1) {
            return *list = next & ~1;
        }
        /* Not marked: an empty bucket; step over it. */
        *list = next;
    }
}
