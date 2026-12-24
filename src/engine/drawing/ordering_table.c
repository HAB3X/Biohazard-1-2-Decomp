/* BOTH GAMES | engine > drawing > ordering_table.c */
/* Drawing things in the right order. Far things must be drawn before near things. The game sorts what it draws into
   a row of "buckets" by distance and then draws bucket after bucket. The buckets and the things in them form one
   chain, each link holding the address of the next. A link with its lowest bit set marks "this next one is a thing
   to draw", not an empty bucket.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* plplInit: makes an empty row of buckets, each pointing to the next; the last points to nothing (0). In: count, how
   many; buckets, the memory for them.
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
   bucket.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194990
void plplAdd(u32 *item, u32 *bucket) {
    u32 head = *bucket;

    *bucket = (u32)item | 1;
    *item = head;
}

/* plplNext: steps along the chain to the next thing to draw, passing over empty buckets. In: list, the place reached
   so far, moved on. Out: the next thing's address, or 0 at the end of the chain.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001949B0
u32 plplNext(u32 *list) {
    u32 *item;
    u32 next;

    while (1) {
        item = (u32 *)*list;
        if (item == NULL) {
            return 0;
        }
        next = *item;
        if (next & 1) {
            return *list = next & ~1;
        }
        *list = next;
    }
}
