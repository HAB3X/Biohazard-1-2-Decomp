/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/heap.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gDebugMsg plReportMessage
#define LinearHeap_Init fmsInitialize
#define Debug_Sprintf plReport
#define Heap_AllocTop plmemRegisterAlign
#define Heap_AllocTopAligned plmemRegister
#define Heap_FreeSize plmemGetFreeSpace

#include "mh2/common.h"
#include "mh2/heap.h"
#include "mh2/image.h"

#include "mh2/ee_stdarg.h"
extern char gDebugMsg[];

s32 vsprintf(char *buf, const char *fmt, va_list ap);

void Heap_Init(Heap *heap, HeapBlock *blocks, s32 count, u32 start, u32 size, s32 align, s32 upward);

s32 Heap_AllocTopAligned(Heap *heap, u32 size);


/*
 * Allocates size bytes where the next block goes (heap->cur): upward
 * heaps place it at cur and move cur past it, aligned up to align;
 * downward heaps place it below cur, aligned down, and move cur to it.
 * The block is recorded in a new record and linked into the address
 * list. Returns its handle (record index + 1), or 0 when size is 0, when
 * the free space is not more than size + align, or when no record is
 * free.
 * The end of the new block is computed as a pointer, so that the
 * addition has the address first, as in the game.
 */
// src: MH2 0x00182760
// src: MH1 0x0018D9D0
s32 Heap_AllocTop(Heap *heap, u32 size, s32 align) {
    s32 slot;

    if (Heap_FreeSize(heap) <= size + align) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    slot = Heap_NewRecord(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    heap->blocks[slot].flags = 0;
    heap->blocks[slot].size = size;
    heap->blocks[slot].align = heap->align;
    if (heap->upward) {
        heap->blocks[slot].addr = heap->cur;
        heap->cur = HEAP_ALIGN((u32)((u8 *)heap->blocks[slot].addr + size), align);
    } else {
        heap->blocks[slot].addr = ~(align - 1) & (heap->cur - size);
        heap->cur = heap->blocks[slot].addr;
    }
    heap->used += size;
    Heap_Link(heap, slot);
    return slot + 1;
}


/* A block of size bytes in the first gap between blocks that holds it
 * (upward heaps from the lowest address, downward ones from the highest),
 * else after the last block (Heap_AllocTopAligned); returns its handle. */
// src: MH2 0x001828C0
s32 Heap_Alloc(Heap *heap, u32 size) {
    s32 slot;
    u32 need;
    HeapBlock *block;
    HeapBlock *blocks;
    HeapBlock *next;
    u32 addr;

    need = HEAP_ALIGN(size, heap->align);
    slot = Heap_NewRecord(heap);
    if (slot == HEAP_NONE) {
        return 0;
    }
    if (heap->first == HEAP_NONE) {
        return Heap_AllocTopAligned(heap, size);
    }
    blocks = heap->blocks;
    block = &blocks[heap->first];
    if (heap->upward) {
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            addr = HEAP_ALIGN(block->addr + block->size, heap->align);
            if (need <= next->addr - addr) {
                heap->blocks[slot].flags = 0;
                heap->blocks[slot].size = size;
                heap->blocks[slot].align = heap->align;
                heap->blocks[slot].addr = addr;
                heap->used += size;
                Heap_Link(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        addr = HEAP_ALIGN(block->addr + block->size, heap->align);
        if (need <= heap->cur - addr) {
            heap->blocks[slot].flags = 0;
            heap->blocks[slot].size = size;
            heap->blocks[slot].align = heap->align;
            heap->blocks[slot].addr = addr;
            heap->used += size;
            Heap_Link(heap, slot);
            return slot + 1;
        }
    } else {
        while (block->next != HEAP_NONE) {
            next = &blocks[block->next];
            if (need <= block->addr - HEAP_ALIGN(next->addr + next->size, heap->align)) {
                heap->blocks[slot].flags = 0;
                heap->blocks[slot].size = size;
                heap->blocks[slot].align = heap->align;
                heap->blocks[slot].addr = block->addr - need;
                heap->used += size;
                Heap_Link(heap, slot);
                return slot + 1;
            }
            block = next;
        }
        if (need <= block->addr - heap->cur) {
            heap->blocks[slot].flags = 0;
            heap->blocks[slot].size = size;
            heap->blocks[slot].align = heap->align;
            heap->blocks[slot].addr = block->addr - need;
            heap->used += size;
            Heap_Link(heap, slot);
            return slot + 1;
        }
    }
    return Heap_AllocTopAligned(heap, size);
}

u32 Heap_MaxAlloc(Heap *heap, u32 size);

u32 Heap_GetAddr(Heap *heap, s32 handle);

s32 Heap_Free(Heap *heap, s32 handle);


/* Moves the blocks together (towards the start or the end of the heap), in
 * address order; returns where the next block goes. */
// src: MH2 0x00182D70
u32 Heap_Compact(Heap *heap) {
    HeapBlock *block;
    HeapBlock *following;
    u32 addr;

    if (heap->first == HEAP_NONE) {
        heap->cur = heap->base;
        return heap->cur;
    }
    block = heap->blocks + heap->first;
    if (heap->upward) {
        addr = HEAP_ALIGN(heap->base, heap->align);
        if (addr != block->addr) {
            Heap_Move((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->blocks + block->next;
            addr = HEAP_ALIGN(block->addr + block->size, heap->align);
            if (addr != following->addr) {
                Heap_Move((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->cur = HEAP_ALIGN(block->addr + block->size, heap->align);
    } else {
        addr = ~(heap->align - 1) & (heap->base - block->size);
        if (addr != block->addr) {
            Heap_Move((u8 *)addr, (u8 *)block->addr, block->size);
            block->addr = addr;
        }
        while (block->next != HEAP_NONE) {
            following = heap->blocks + block->next;
            addr = ~(heap->align - 1) & (block->addr - following->size);
            if (addr != following->addr) {
                Heap_Move((u8 *)addr, (u8 *)following->addr, following->size);
                following->addr = addr;
            }
            block = following;
        }
        heap->cur = block->addr;
    }
    return heap->cur;
}

u32 Heap_FreeSize(Heap *heap);

s32 Heap_NewRecord(Heap *heap);

static inline HeapBlock *Heap_Blocks(Heap *heap) {
    return heap->blocks;
}

static inline HeapBlock *Heap_NextOf(HeapBlock *blocks, HeapBlock *block) {
    return blocks + block->next;
}


/*
 * Links block slot into the address-ordered list: in front of the first
 * block above it (upward heaps) or below it (downward heaps).
 */
// src: MH2 0x00183010
void Heap_Link(Heap *heap, s32 slot) {
    s32 next;
    HeapBlock *block;
    HeapBlock *neighbor;
    s32 prev;

    block = &heap->blocks[slot];
    next = heap->first;
    prev = HEAP_NONE;

    if (next == HEAP_NONE) {
        heap->first = slot;
        block->prev = HEAP_NONE;
        block->next = HEAP_NONE;
        return;
    }
    neighbor = &heap->blocks[next];
    if (heap->upward) {
        if (neighbor->addr > block->addr) { /* compiled-out check */
        } else {
            while (neighbor->addr < block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->blocks[next];
            }
        }
    } else {
        if (block->addr > neighbor->addr) { /* compiled-out check */
        } else {
            while (neighbor->addr > block->addr) {
                prev = next;
                next = neighbor->next;
                if (next == HEAP_NONE) {
                    break;
                }
                neighbor = &heap->blocks[next];
            }
        }
    }
    block->prev = prev;
    block->next = next;
    if (prev != HEAP_NONE) {
        neighbor = heap->blocks + prev;
        neighbor->next = slot;
    }
    if (next != HEAP_NONE) {
        neighbor = heap->blocks + next;
        neighbor->prev = slot;
    }
}


/*
 * Unlinks block slot from the address list; when the list becomes empty,
 * heap->cur goes back to base. The two static inline accessors above
 * (the blocks of a heap, the next block of a block) are what give the
 * game's registers and operand order.
 */
// src: MH2 0x00183140
void Heap_Unlink(Heap *heap, s32 slot) {
    HeapBlock *blocks = Heap_Blocks(heap);
    HeapBlock *block = blocks + slot;
    HeapBlock *neighbor;

    if (block->prev != HEAP_NONE) {
        neighbor = blocks + block->prev;
        neighbor->next = block->next;
    } else {
        heap->first = block->next;
        if (heap->first == HEAP_NONE) {
            heap->cur = heap->base;
        }
    }
    if (block->next != HEAP_NONE) {
        blocks = heap->blocks;
        Heap_NextOf(blocks, block)->prev = block->prev;
    }
}


/*
 * Sets up heap over size bytes (rounded up to align) from start, both
 * ends aligned to align, with nothing allocated. Returns 1.
 */
// src: MH2 0x001831C0
// src: MH1-SYM 0x0016ABB0
s32 LinearHeap_Init(LinearHeap *heap, void *start, u32 size, s32 align) {
    heap->start = (s32) start;
    heap->align = align;
    size = HEAP_ALIGN(size, align);
    heap->lo = HEAP_ALIGN((u32)heap->start, heap->align); /* the no-op cast orders the loads */
    heap->hi = HEAP_ALIGN(heap->start + size, heap->align);
    heap->pos[0] = heap->lo;
    heap->pos[1] = heap->hi;
    return 1;
}

void *LinearHeap_Alloc(LinearHeap *heap, u32 size, s32 fromTop);

s32 LinearHeap_GetMark(LinearHeap *heap, s32 side, LinearMark *mark);

void LinearHeap_Release(LinearHeap *heap, LinearMark *mark);


/*
 * Formats a message into gDebugMsg (vsprintf). Returns 1. Seen: the
 * lobby's image loaders' error messages.
 */
// src: MH2 0x001832E0
// src: MH1 0x00193EF0
s32 Debug_Sprintf(const char *fmt, ...) {
    va_list args;

    va_start(args, fmt);
    vsprintf(gDebugMsg, fmt, args);
    return 1;
}

void Heap_Fill(void *dst, u8 value, s32 size);


/*
 * Copies size bytes from src to dst, safely when they overlap (the
 * heap's own memmove): backwards when dst lies inside the source.
 * Kept for the match: the empty if on each byte read keeps the source
 * pointer's old value in a register of its own before every step, as in
 * the game; the test of the byte compiles to nothing.
 */
// src: MH2 0x001833E0
void Heap_Move(void *dst, void *src, s32 size) {
    s32 i;
    s8 *dstByte = dst;
    s8 *srcByte = src;
    s8 byte;

    if (srcByte < dstByte && dstByte < srcByte + size) {
        dstByte += size - 1;
        srcByte += size - 1;
        for (i = 0; i < size; i++) {
            if (byte = *srcByte--) {
            }
            *dstByte-- = byte;
        }
    } else {
        for (i = 0; i < size; i++) {
            if (byte = *srcByte++) {
            }
            *dstByte++ = byte;
        }
    }
}
