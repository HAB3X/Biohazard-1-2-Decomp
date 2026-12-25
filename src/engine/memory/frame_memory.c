/* BOTH GAMES | engine > memory > frame_memory.c */
/* A simple way of handing out memory, used for things that are all thrown away together (a level's data, a menu's
   pictures). One block is used up from its bottom and from its top. Nothing is given back piece by piece: a "frame"
   notes how far the block was used at some moment, and going back to the frame frees everything taken since. ("fms"
   is Capcom's prefix for it.)
   Games: Both games.
   Versions: Japanese. */
#include "system.h"

#define ALIGN_UP(x, a) (~((a) - 1) & ((x) + (a) - 1))

/* fmsInitialize: sets up an empty block to hand memory out of (fms: frame memory allocator). In: heap, the block's
   notes; mem and size, where the block is and how big; align, a power of two every address handed out must divide by.
   Out: always 1.
   Runs at start-up, when the engine sets up its working memory (system_work_init), and when a motion set is built
   from a file (plCreateMotionSetFromAAN).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x001831C0
// src: MH1-SYM 0x0016ABB0
s32 fmsInitialize(LinearHeap *heap, u32 mem, u32 size, s32 align) {
    heap->mem = mem;
    heap->align = align;
    size = ALIGN_UP(size, align);
    heap->start = ALIGN_UP((u32)heap->mem, heap->align); /* Code note: the extra (u32) keeps the original's order */
    heap->end = ALIGN_UP(heap->mem + size, heap->align);
    heap->lo = heap->start;
    heap->hi = heap->end;
    return 1;
}

/* fmsAllocMemory: hands out a piece of the block. In: heap, the block's notes; size, how many bytes (rounded up to
   the block's alignment); fromTop, 0 to take it from the bottom, not 0 from the top. Out: the piece's address; 0
   when the block has no room.
   The game uses it when it builds a character's motions from a file (the plCreateFcurveDataAAN loaders) and through
   flAllocMemory for the front menus' memory.
   Name: from Auto Modellista's symbols.
   Games: Both games.
   Versions: Japanese. */
u32 fmsAllocMemory(LinearHeap *heap, u32 size, s32 fromTop) {
    u32 p;

    size = ALIGN_UP(size, heap->align);
    p = heap->lo;
    if (heap->hi < p + size) {
        return 0;
    }
    if (fromTop) {
        heap->hi -= size;
        return heap->hi;
    }
    heap->lo = p + size;
    return p;
}

/* fmsGetFrame: notes how far the block is used right now, to come back to later (fms: frame memory allocator). In:
   heap, the block's notes; slot, 0 for the bottom end or 1 for the top; mark, where to keep the note. Out: always 1.
   Runs through flGetFrame, before the game loads a model's parts or opens a front menu, so it can throw them away
   later in one go.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016AC90
s32 fmsGetFrame(LinearHeap *heap, s32 slot, u32 *mark) {
    /* Note the end in use (the bottom one for slot 0, the top for 1) and which end it is.
       Code note: the bottom and top ends are read as a pair by number, as in the original; choosing between them by
       name rebuilds longer code (tried). */
    mark[0] = (&heap->lo)[slot];
    mark[1] = slot;
    return 1;
}

/* fmsReleaseFrame: goes back to a note made by fmsGetFrame, freeing everything taken from that end since (fms: frame
   memory allocator). In: heap, the block's notes; mark, the note.
   Runs through flReleaseFrame, when a model's parts or a front menu's memory is thrown away.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016ACB0
void fmsReleaseFrame(LinearHeap *heap, u32 *mark) {
    (&heap->lo)[mark[1]] = mark[0];     /* Code note: read as a pair by number, as in fmsGetFrame */
}
