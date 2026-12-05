/* A movable-block allocator. Allocations are handles (index + 1); the blocks are kept in a list sorted by
   address, and when memory runs out the blocks are slid together (their addresses change, the handles
   don't). The game manages a 14 MiB area of its heap with it. */
#include "system.h"

#define NO_BLOCK 0xFFFF

typedef struct {
    u32 addr;    /* 0x0 */
    u32 size;    /* 0x4: 0 when the slot is free */
    s16 align;   /* 0x8 */
    s16 unkA;    /* 0xA */
    u16 prev;    /* 0xC */
    u16 next;    /* 0xE */
} MemBlock;

typedef struct {
    s32 count;         /* 0x00: number of slots */
    u32 size;          /* 0x04 */
    MemBlock *blocks;  /* 0x08 */
    s32 upwards;       /* 0x0C: 1: blocks grow from base up, 0: from base down */
    u32 cur;           /* 0x10: next free address */
    u32 base;          /* 0x14 */
    s32 align;         /* 0x18 */
    u32 used;          /* 0x1C */
    u32 reserved;      /* 0x20 */
    s32 head;          /* 0x24: lowest (upwards) or highest block */
} BlockMem;

void func_001A5030(void *dst, s32 value, u32 size);
void Heap_Move(u32 dst, u32 src, u32 size);
u32 plmemGetFreeSpace(BlockMem *mem);
s32 Heap_NewRecord(BlockMem *mem);
void Heap_Link(BlockMem *mem, s32 i);
void Heap_Unlink(BlockMem *mem, s32 i);
s32 plmemRegister(BlockMem *mem, u32 size);
s32 plmemRegisterAlign(BlockMem *mem, u32 size, s32 align);
u32 Heap_Compact(BlockMem *mem);

// src: MH1 0x0018D940
void plmemInit(BlockMem *mem, MemBlock *blocks, s32 count, u32 base, u32 size, s32 align, s32 upwards) {
    mem->count = count;
    mem->blocks = blocks;
    mem->size = size;
    mem->upwards = upwards;
    mem->align = align;
    if (upwards) {
        mem->base = ~(align - 1) & (base + align - 1);
    } else {
        mem->base = ~(align - 1) & (base + size);
    }
    mem->cur = mem->base;
    mem->used = 0;
    mem->reserved = 0;
    mem->head = NO_BLOCK;
    func_001A5030(blocks, 0, count * 16);
}

// src: MH1 0x0018D9C0
s32 plmemRegister(BlockMem *mem, u32 size) {
    return plmemRegisterAlign(mem, size, mem->align);
}

/* Where a block of `size` would go, compacting first if it doesn't fit; 0 if it can't. */
// src: MH1 0x0018DE50
u32 plmemTemporaryUse(BlockMem *mem, u32 size) {
    u32 need = ~(mem->align - 1) & (size + mem->align - 1);

    if (plmemGetFreeSpace(mem) < need) {
        Heap_Compact(mem);
        need = ~(mem->align - 1) & (need + mem->align - 1);
        if (plmemGetFreeSpace(mem) < need) {
            return 0;
        }
    }
    if (mem->upwards) {
        return mem->base + mem->size - need;
    }
    return mem->base - mem->size;
}

// src: MH1 0x0018DF10
u32 plmemRetrieve(BlockMem *mem, s32 handle) {
    s32 i = handle - 1;
    if (i >= mem->count || handle == 0) {
        return 0;
    }
    return mem->blocks[i].addr;
}

// src: MH1 0x0018DF50
s32 plmemRelease(BlockMem *mem, s32 handle) {
    u32 size;

    if (--handle >= mem->count) {
        return 0;
    }
    size = mem->blocks[handle].size;
    if (size == 0) {
        return 0;
    }
    mem->used -= size;
    mem->blocks[handle].size = 0;
    mem->blocks[handle].addr = 0;
    Heap_Unlink(mem, handle);
    return 1;
}

// src: MH1 0x0018E1B0
u32 plmemGetFreeSpace(BlockMem *mem) {
    if (mem->upwards) {
        return mem->base + mem->size - mem->cur - mem->reserved;
    }
    return mem->cur - (mem->base - mem->size) - mem->reserved;
}

s32 Heap_NewRecord(BlockMem *mem) {
    s32 i;

    for (i = 0; i < mem->count; i++) {
        if (mem->blocks[i].size == 0) {
            func_001A5030(&mem->blocks[i], 0, 16);
            return i;
        }
    }
    return NO_BLOCK;
}

// src: MH1 0x0018E430
void flpad_ram_clear(u32 *dst, s32 size) {
    s32 i;
    s32 rest = size & 3;
    u8 *b;

    for (i = 0; i < size / 4; i++) {
        *dst++ = 0;
    }
    if (rest != 0) {
        b = (u8 *)dst;
        for (i = 0; i < rest; i++) {
            *b++ = 0;
        }
    }
}

/* The game's block memory */
extern BlockMem sysmemmgr;
extern MemBlock D_00282290[0x1000];

void flInitPhaseStarted(void);

/* likely: mflInit (high; automodellista exact; initialises the one block memory) */
void func_001A02C0(u32 base, u32 size, s32 align) {
    plmemInit(&sysmemmgr, D_00282290, 0x1000, base, size, align, 1);
}

/* likely: mflRegisterS (medium; automodellista neighbour; calls Heap_Alloc (first gap)) */
s32 func_001A02F0(u32 size) {
    return Heap_Alloc(&sysmemmgr, size);
}

/* likely: mflRegister (medium; automodellista neighbour; calls plmemRegister) */
s32 func_001A0300(u32 size) {
    return plmemRegister(&sysmemmgr, size);
}

/* likely: mflTemporaryUse (high; calls only plmemTemporaryUse; automodellista neighbour) */
u32 func_001A0310(u32 size) {
    return plmemTemporaryUse(&sysmemmgr, size);
}

/* likely: mflRetrieve (high; calls only plmemRetrieve; automodellista neighbour) */
u32 func_001A0320(s32 handle) {
    return plmemRetrieve(&sysmemmgr, handle);
}

/* likely: mflRelease (high; calls only plmemRelease; automodellista and MH1 neighbour) */
s32 func_001A0330(s32 handle) {
    return plmemRelease(&sysmemmgr, handle);
}

/* likely: mflCompact (high; automodellista exact) */
u32 func_001A0340(void) {
    return Heap_Compact(&sysmemmgr);
}
