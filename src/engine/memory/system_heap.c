/* BOTH GAMES | engine > memory > system_heap.c */
/* The engine's two memory pools. The linear heap (flFMS) hands out memory from its bottom or its top and gets it back
   all at once, to a mark taken earlier (a "frame"). The system heap (sysmemmgr, Capcom's plmem) hands out blocks by
   handle: a number that stands for a block, because a block can move when the heap is tidied up ("compacted", the gaps
   between blocks closed). flPS2GetSystemMemoryHandle gives a handle (compacting first when it must) and
   flPS2GetSystemBuffAdrs turns it into the block's address.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "plmem.h"
#include "engine_models_and_animation_decls.h"
#include "engine_memory_decls.h"
#include "system_heap_decls.h"

s32 mflRegisterS(u32 size);
s32 mflRegister(u32 size);
u32 mflRetrieve(s32 handle);
s32 mflRelease(s32 handle);
u32 mflCompact(void);
void flCompact(void);

s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
extern Heap sysmemmgr;              /* the game's block memory */

/* Takes size bytes from the bottom of the linear heap and answers their address.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F770
u32 flAllocMemory(u32 size) {
    return fmsAllocMemory(&flFMS, size, 0);
}

/* flGetFrame: fl stands for Capcom's low-level library.
   Notes how far the linear heap's bottom has filled (into mark), so flReleaseFrame can give back everything taken
   after.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F790
s32 flGetFrame(u32 *mark) {
    return fmsGetFrame(&flFMS, 0, mark);
}

/* flReleaseFrame: fl stands for Capcom's low-level library.
   Gives back everything taken from the linear heap since mark was noted (flGetFrame).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F7B0
void flReleaseFrame(u32 *mark) {
    fmsReleaseFrame(&flFMS, mark);
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/own1_f2.c. */
/* Takes size bytes from the top of the linear heap and answers their address.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x0016F7C0
u32 flAllocMemoryS(u32 size) {
    return fmsAllocMemory(&flFMS, size, 1);
}

/* flPS2GetSystemMemoryHandle: flPS2 stands for Capcom's PS2 hardware code.
   Takes a block of size bytes from the system heap and answers its handle (0 when there is no room). It first looks for
   a gap between blocks; when none is big enough, it tidies the heap (flCompact, which waits for the graphics chip to
   finish) and takes the block at the end. Runs whenever the engine needs a movable block.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused) {
    s32 handle = mflRegisterS(size);
    if (handle == 0) {
        flCompact();
        handle = mflRegister(size);
    }
    return handle;
}

/* flPS2ReleaseSystemMemory: flPS2 stands for Capcom's PS2 hardware code.
   Gives back the system heap block with this handle.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F850
s32 flPS2ReleaseSystemMemory(s32 handle) {
    return mflRelease(handle);
}

/* Answers the address of the system heap block with this handle. A block can move when the heap is tidied, so its
   address is asked for again after that.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F860
u32 flPS2GetSystemBuffAdrs(s32 handle) {
    return mflRetrieve(handle);
}

/* flCompact: fl stands for Capcom's low-level library.
   Tidies the system heap: waits for the graphics chip's copying (DMA) to end, closes the gaps between blocks, then
   tells the drawing data where its blocks moved (flPS2ClayRetouchMaterialTag).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F870
void flCompact(void) {
    flPS2DmaTerminate();
    mflCompact();
    flPS2ClayRetouchMaterialTag();
}

/* mflInit: mfl stands for engine memory allocator.
   Sets up the system heap over size bytes from base, with room for 4,096 block records, blocks lined up on align bytes.
   Runs when the engine sets up its memory (system_work_init).
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
void mflInit(u32 base, u32 size, s32 align) {
    plmemInit(&sysmemmgr, D_00282290, 4096, base, size, align, 1);
}

/* Takes a block of size bytes from the system heap, in the first gap between blocks that holds it (plmemRegisterS), and
   answers its handle (0 when no gap is big enough).
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRegisterS(u32 size) {
    return plmemRegisterS(&sysmemmgr, size);
}

/* mflRegister: mfl stands for engine memory allocator.
   Takes a block of size bytes from the system heap at the end of the used part (plmemRegister) and answers its handle.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRegister(u32 size) {
    return plmemRegister(&sysmemmgr, size);
}

/* mflTemporaryUse: mfl stands for engine memory allocator.
   Takes size bytes of the system heap for short-term use and answers their address (plmemTemporaryUse).
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflTemporaryUse(u32 size) {
    return plmemTemporaryUse(&sysmemmgr, size);
}

/* mflRetrieve: mfl stands for engine memory allocator.
   Answers the address of the system heap block with this handle.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflRetrieve(s32 handle) {
    return plmemRetrieve(&sysmemmgr, handle);
}

/* mflRelease: mfl stands for engine memory allocator.
   Gives back the system heap block with this handle.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRelease(s32 handle) {
    return plmemRelease(&sysmemmgr, handle);
}

/* mflCompact: mfl stands for engine memory allocator.
   Tidies the system heap (closes the gaps between blocks) and answers where the next block will go.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflCompact(void) {
    return plmemCompact(&sysmemmgr);
}
