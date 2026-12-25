/* BOTH GAMES | engine > memory > block_heap.c */
/* Capcom's heap of blocks found by handle (plmem: Capcom's "memory" code). A heap is one range of memory that blocks
   are handed out from; each block has a record (its address, size and links) and its handle is its record's number plus
   1. Because callers keep handles, not addresses, plmemCompact can slide the blocks together to close the gaps freed
   blocks leave. The heap grows up from its start or down from its end (direction); the blocks are linked in address
   order. The engine's system memory (system_heap.c) is one such heap, with 4,096 records: models, textures and the rest
   come from it. Start with plmemInit and plmemRegisterS. Sizes are in bytes.
   Games: Both games.
   Versions: Japanese. */
#include "plmem.h"
#include "capcom/heap.h"

void plMemset(void *dst, u8 value, s32 size);
s32 plmemPullHandle(Heap *heap);
void plmemAppendBlockList(Heap *heap, s32 slot);
void plmemDeleteBlockList(Heap *heap, s32 slot);

/* plmemInit: plmem stands for memory allocator.
   Sets up heap mem over size bytes from base, with count block records, every block aligned to align bytes (its address
   a multiple of it), growing up from base (upward 1) or down from its end (0). No block is in use yet. The game runs it
   once at start-up for the system memory. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018D940
void plmemInit(Heap *mem, HeapBlock *blocks, s32 count, u32 base, u32 size, s32 align, s32 upward) {
    mem->cnt = count;
    mem->block = blocks;
    mem->memsize = size;
    mem->direction = upward;
    mem->memalign = align;
    if (upward) {
        mem->memptr = ~(align - 1) & (base + align - 1);
    } else {
        mem->memptr = ~(align - 1) & (base + size);
    }
    mem->memnow = mem->memptr;
    mem->used_size = 0;
    mem->tmemsize = 0;
    mem->blocklist = HEAP_NONE;
    plMemset(blocks, 0, count * sizeof(HeapBlock));
}

/* plmemRegister: plmem stands for memory allocator.
   Reserves a block of size bytes where the next block goes, at the heap's own alignment, and answers its handle (0 when
   it does not fit). Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game uses it each time it sets memory aside, for example for a loaded file.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018D9C0
s32 plmemRegister(Heap *mem, u32 size) {
    return plmemRegisterAlign(mem, size, mem->memalign);
}

/* plmemRegisterAlign: plmem stands for memory allocator.
   Reserves size bytes where the next block goes (heap->memnow): an upward heap puts it there and moves memnow past it,
   aligned up to align; a downward heap puts it below memnow, aligned down, and moves memnow to it. The block gets a new
   record, linked into the address list. Answers its handle (record number + 1), or 0 when size is 0, when the free
   space is not more than size + align, or when no record is free. Name: from Monster Hunter 1's decomp (mh1-xbox).

   Called by plmemRegister.
   Code note: the new block's end is worked out as an address plus a size, in that order, as the original does.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00182760
// src: MH1 0x0018D9D0
s32 plmemRegisterAlign(Heap *heap, u32 size, s32 align) {
    s32 slot;

    if (plmemGetFreeSpace(heap) <= size + align) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    slot = plmemPullHandle(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    heap->block[slot].flags = 0;
    heap->block[slot].size = size;
    heap->block[slot].align = heap->memalign;
    if (heap->direction) {
        heap->block[slot].addr = heap->memnow;
        heap->memnow = HEAP_ALIGN((u32)((u8 *)heap->block[slot].addr + size), align);
    } else {
        heap->block[slot].addr = ~(align - 1) & (heap->memnow - size);
        heap->memnow = heap->block[slot].addr;
    }
    heap->used_size += size;
    plmemAppendBlockList(heap, slot);
    return slot + 1;
}

/* Reserves size bytes in the first gap between blocks that holds it (an upward heap looks from its lowest address, a
   downward one from its highest), else where the next block goes (plmemRegister); answers its handle, or 0 when no
   record is free. The engine's memory requests use it, so freed gaps are used again. Name: from Monster Hunter 2's
   decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x001828C0
s32 plmemRegisterS(Heap *heap, u32 size) {
    s32 slot;
    u32 need;
    HeapBlock *block;
    HeapBlock *blocks;
    HeapBlock *next;
    u32 addr;

    need = HEAP_ALIGN(size, heap->memalign);
    slot = plmemPullHandle(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    /* No blocks yet: reserve at the start. */
    if (heap->blocklist == HEAP_NONE) {
        return plmemRegister(heap, size);
    }
    blocks = heap->block;
    block = &blocks[heap->blocklist];
    /* Upward: try each gap after a block, then the space between the last block and memnow. */
    if (heap->direction) {
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            addr = HEAP_ALIGN(block->addr + block->size, heap->memalign);
            if (need <= next->addr - addr) {
                heap->block[slot].flags = 0;
                heap->block[slot].size = size;
                heap->block[slot].align = heap->memalign;
                heap->block[slot].addr = addr;
                heap->used_size += size;
                plmemAppendBlockList(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        addr = HEAP_ALIGN(block->addr + block->size, heap->memalign);
        if (need <= heap->memnow - addr) {
            heap->block[slot].flags = 0;
            heap->block[slot].size = size;
            heap->block[slot].align = heap->memalign;
            heap->block[slot].addr = addr;
            heap->used_size += size;
            plmemAppendBlockList(heap, slot);
            return slot + 1;
        }
    } else {
        /* Downward: the same, going down. */
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            if (need <= block->addr - HEAP_ALIGN(next->addr + next->size, heap->memalign)) {
                heap->block[slot].flags = 0;
                heap->block[slot].size = size;
                heap->block[slot].align = heap->memalign;
                heap->block[slot].addr = block->addr - need;
                heap->used_size += size;
                plmemAppendBlockList(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        if (need <= block->addr - heap->memnow) {
            heap->block[slot].flags = 0;
            heap->block[slot].size = size;
            heap->block[slot].align = heap->memalign;
            heap->block[slot].addr = block->addr - need;
            heap->used_size += size;
            plmemAppendBlockList(heap, slot);
            return slot + 1;
        }
    }
    return plmemRegister(heap, size);
}

/* Answers a scratch address for size bytes at the far end of the heap's free space, without making a block, for memory
   needed only for a moment. It compacts first when the free space is too small, and answers 0 when it still is. Name:
   from Monster Hunter 1's decomp (mh1-xbox).
   Called when the game needs memory for a moment (mflTemporaryUse).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018DE50
u32 plmemTemporaryUse(Heap *mem, u32 size) {
    u32 need = ~(mem->memalign - 1) & (size + mem->memalign - 1);

    if (plmemGetFreeSpace(mem) < need) {
        plmemCompact(mem);
        need = ~(mem->memalign - 1) & (need + mem->memalign - 1);
        if (plmemGetFreeSpace(mem) < need) {
            return 0;
        }
    }
    if (mem->direction) {
        return mem->memptr + mem->memsize - need;
    }
    return mem->memptr - mem->memsize;
}

/* plmemRetrieve: plmem stands for memory allocator.
   Answers the address of the block with this handle, or 0 when the handle is 0 or too big. Callers ask it each time,
   because plmemCompact can move a block. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called each time the game uses a block it set aside.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018DF10
u32 plmemRetrieve(Heap *mem, s32 handle) {
    s32 i = handle - 1;
    if (i >= mem->cnt || handle == 0) {
        return 0;
    }
    return mem->block[i].addr;
}

/* plmemRelease: plmem stands for memory allocator.
   Frees the block with this handle: its record becomes free and it leaves the address list. Answers 1, or 0 when the
   handle is too big or the block is not in use. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when the game frees a block it set aside (mflRelease).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018DF50
s32 plmemRelease(Heap *mem, s32 handle) {
    u32 size;

    if (--handle >= mem->cnt) {
        return 0;
    }
    size = mem->block[handle].size;
    if (size == 0) {
        return 0;
    }
    mem->used_size -= size;
    mem->block[handle].size = 0;
    mem->block[handle].addr = 0;
    plmemDeleteBlockList(mem, handle);
    return 1;
}

/* plmemCompact: plmem stands for memory allocator.
   Slides the blocks together, in address order, to the heap's start (upward) or end (downward), closing the gaps
   between them; answers where the next block now goes. The engine runs it when memory runs short (flCompact). Name:
   from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00182D70
u32 plmemCompact(Heap *heap) {
    HeapBlock *block;
    HeapBlock *following;
    u32 addr;

    /* No blocks: the next one goes at the start. */
    if (heap->blocklist == HEAP_NONE) {
        heap->memnow = heap->memptr;
        return heap->memnow;
    }
    block = heap->block + heap->blocklist;
    /* Upward: move the first block to the start, then each next one to just after the one before it. */
    if (heap->direction) {
        addr = HEAP_ALIGN(heap->memptr, heap->memalign);
        if (addr != block->addr) {
            plMemmove((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->block + block->next;
            addr = HEAP_ALIGN(block->addr + block->size, heap->memalign);
            if (addr != following->addr) {
                plMemmove((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->memnow = HEAP_ALIGN(block->addr + block->size, heap->memalign);
    } else {
        /* Downward: the same from the end, going down. */
        addr = ~(heap->memalign - 1) & (heap->memptr - block->size);
        if (addr != block->addr) {
            plMemmove((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->block + block->next;
            addr = ~(heap->memalign - 1) & (block->addr - following->size);
            if (addr != following->addr) {
                plMemmove((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->memnow = block->addr;
    }
    return heap->memnow;
}

/* plmemGetFreeSpace: plmem stands for memory allocator.
   Answers the bytes still free between where the next block goes and the heap's far end, less the space kept for
   scratch use (tmemsize). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called before a block is set aside, and when the heap is compacted.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E1B0
u32 plmemGetFreeSpace(Heap *mem) {
    if (mem->direction) {
        return mem->memptr + mem->memsize - mem->memnow - mem->tmemsize;
    }
    return mem->memnow - (mem->memptr - mem->memsize) - mem->tmemsize;
}

/* plmemPullHandle: plmem stands for memory allocator.
   Answers the number of the first free block record (size 0), cleared, or HEAP_NONE when every record is in use; the
   callers hand out that number plus 1 as the handle. Name: from Monster Hunter 2's decomp, though it answers a record
   number, not a handle.
   Called each time a block is set aside.
   Games: Both games.
   Versions: Japanese. */
s32 plmemPullHandle(Heap *mem) {
    s32 i;

    for (i = 0; i < mem->cnt; i++) {
        if (mem->block[i].size == 0) {
            plMemset(&mem->block[i], 0, sizeof(HeapBlock));
            return i;
        }
    }
    return HEAP_NONE;
}

/* plmemAppendBlockList: plmem stands for memory allocator.
   Links block record slot into the address list in its place (not at the end, whatever its name says): in front of the
   first block above it (upward heaps) or below it (downward heaps). Name: from Monster Hunter 2's decomp.

   Called each time a block is set aside.
   Code note: the two tests that do nothing are kept because the original makes its first comparison before the loop
   and they rebuild that.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00183010
void plmemAppendBlockList(Heap *heap, s32 slot) {
    s32 next;
    HeapBlock *block;
    HeapBlock *neighbor;
    s32 prev;

    block = &heap->block[slot];
    next = heap->blocklist;
    prev = HEAP_NONE;

    /* An empty list: the block is the whole list. */
    if (next == HEAP_NONE) {
        heap->blocklist = slot;
        block->prev = HEAP_NONE;
        block->next = HEAP_NONE;
        return;
    }
    neighbor = &heap->block[next];
    /* Find the first block past it, going the heap's way. */
    if (heap->direction) {
        if (neighbor->addr > block->addr) {
        } else {
            while (neighbor->addr < block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->block[next];
            }
        }
    } else {
        if (block->addr > neighbor->addr) {
        } else {
            while (neighbor->addr > block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->block[next];
            }
        }
    }
    /* Link it between the block before and the one after. */
    block->prev = prev;
    block->next = next;
    if (prev != HEAP_NONE) {
        neighbor = heap->block + prev;
        neighbor->next = slot;
    }
    if (next != HEAP_NONE) {
        neighbor = heap->block + next;
        neighbor->prev = slot;
    }
}

/* Answers the heap's table of block records. Name: worked out from what it does.
   Called by plmemDeleteBlockList.
   Games: Both games.
   Versions: Japanese. */
static inline HeapBlock *Heap_Blocks(Heap *heap) {
    return heap->block;
}

/* Answers the block after block in the address list. Name: worked out from what it does.
   Called by plmemDeleteBlockList.
   Games: Both games.
   Versions: Japanese. */
static inline HeapBlock *Heap_NextOf(HeapBlock *blocks, HeapBlock *block) {
    return blocks + block->next;
}

/* plmemDeleteBlockList: plmem stands for memory allocator.
   Takes block record slot out of the address list; when the list becomes empty, the next block goes at the heap's start
   again. Name: from Monster Hunter 2's decomp.

   Called each time a block is freed.
   Code note: it reads the heap's records through the two small helpers above (Heap_Blocks, Heap_NextOf); written out
   by hand the rebuilt code differs.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00183140
void plmemDeleteBlockList(Heap *heap, s32 slot) {
    HeapBlock *blocks = Heap_Blocks(heap);
    HeapBlock *block = blocks + slot;
    HeapBlock *neighbor;

    if (block->prev != HEAP_NONE) {
        neighbor = blocks + block->prev;
        neighbor->next = block->next;
    } else {
        heap->blocklist = block->next;
        if (heap->blocklist == HEAP_NONE) {
            heap->memnow = heap->memptr;
        }
    }
    if (block->next != HEAP_NONE) {
        blocks = heap->block;
        Heap_NextOf(blocks, block)->prev = block->prev;
    }
}
