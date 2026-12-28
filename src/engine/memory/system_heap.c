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

/* Takes size bytes from the bottom of the linear heap (the pool that is used up in order and given back all at once)
   and answers their address.
   The game uses it for the front menus' memory (alloc_front_arena_bytes).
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
   Runs before the game loads a model's parts (load_model_parts) and when a front menu takes its memory
   (push_front_arena_checkpoint).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F790
s32 flGetFrame(u32 *mark) {
    return fmsGetFrame(&flFMS, 0, mark);
}

/* flReleaseFrame: fl stands for Capcom's low-level library.
   Gives back everything taken from the linear heap since mark was noted (flGetFrame).
   Runs when a model's parts are done with (load_model_parts) and when a front menu gives its memory back
   (pop_front_arena_checkpoint).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F7B0
void flReleaseFrame(u32 *mark) {
    fmsReleaseFrame(&flFMS, mark);
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/own1_f2.c. */
/* Takes size bytes from the top of the linear heap and answers their address.
   Runs once at start-up, when the engine sets up its working memory (system_work_init).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x0016F7C0
u32 flAllocMemoryS(u32 size) {
    return fmsAllocMemory(&flFMS, size, 1);
}

/* flPS2GetSystemMemoryHandle: flPS2 stands for Capcom's PS2 hardware code.
   Takes a block of size bytes from the system heap and answers its handle (0 when there is no room). A handle is a
   number that stands for the block; the block itself can be moved when the heap is tidied, and the handle still finds
   it. It first looks for a gap between blocks; when none is big enough, it tidies the heap (flCompact) and takes the
   block at the end. Runs whenever the engine needs such a block: a texture, a font, a model's drawing data, the
   COLLECTION screens.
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
   Gives back the system heap block with this handle (the number flPS2GetSystemMemoryHandle gave for it).
   Runs when a texture, palette or model's drawing data is let go, and when the COLLECTION closes.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F850
s32 flPS2ReleaseSystemMemory(s32 handle) {
    return mflRelease(handle);
}

/* Answers the address of the system heap block with this handle. A block can move when the heap is tidied, so its
   address is asked for again after that.
   The game asks it each time it reads a block it holds by handle, such as a character's motions (anim.c).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F860
u32 flPS2GetSystemBuffAdrs(s32 handle) {
    return mflRetrieve(handle);
}

#ifdef VERSION_F2_PAL
extern s32 D_0024AC1C;       /* frames to wait before the next swap (dmaq.c, frame.c) */
#endif

/* flCompact: fl stands for Capcom's low-level library.
   Tidies the system heap. It first waits until the PlayStation 2 has finished sending drawing data from memory to the
   graphics chip (DMA, a copy the hardware makes on its own), so nothing is moved while it is being read. Then it closes
   the gaps between blocks, and last it updates the models' drawing lists, which hold the blocks' old addresses
   (flPS2ClayRetouchMaterialTag).
   Runs when memory runs short (flPS2GetSystemMemoryHandle) and after the game lets go of many things at once, such as
   at the end of a message scene or when a room's enemies change.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0016F870
void flCompact(void) {
#ifdef VERSION_F2_PAL
    D_0024AC1C = 2;
#endif
    flPS2DmaTerminate();
    mflCompact();
    flPS2ClayRetouchMaterialTag();
}

/* mflInit: mfl stands for Capcom's engine memory manager.
   Sets up the system heap over size bytes from base, with room for 4,096 block records (kept
   in D_00282290), every block starting on a multiple of align bytes.
   Runs once at start-up, when the engine sets up its memory (system_work_init).
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
void mflInit(u32 base, u32 size, s32 align) {
    plmemInit(&sysmemmgr, D_00282290, 4096, base, size, align, 1);
}

/* Takes a block of size bytes from the system heap, in the first gap between blocks that holds it (plmemRegisterS), and
   answers its handle (0 when no gap is big enough).
   Called by flPS2GetSystemMemoryHandle, the first place it looks.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRegisterS(u32 size) {
    return plmemRegisterS(&sysmemmgr, size);
}

/* mflRegister: mfl stands for Capcom's engine memory manager.
   Takes a block of size bytes from the system heap at the end of the used part (plmemRegister) and answers its handle.
   Called by flPS2GetSystemMemoryHandle after it has tidied the heap.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRegister(u32 size) {
    return plmemRegister(&sysmemmgr, size);
}

/* mflTemporaryUse: mfl stands for Capcom's engine memory manager.
   Takes size bytes of the system heap for short-term use and answers their address (plmemTemporaryUse).
   The game uses it while it turns a picture file into a texture (flCreateTextureFromBMP_mem and
   flPS2ConvertTextureFromContext).
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflTemporaryUse(u32 size) {
    return plmemTemporaryUse(&sysmemmgr, size);
}

/* mflRetrieve: mfl stands for Capcom's engine memory manager.
   Answers the address of the system heap block with this handle.
   Called by flPS2GetSystemBuffAdrs, and by the motion code when it clears a model's bone parts.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflRetrieve(s32 handle) {
    return plmemRetrieve(&sysmemmgr, handle);
}

/* mflRelease: mfl stands for Capcom's engine memory manager.
   Gives back the system heap block with this handle.
   Called by flPS2ReleaseSystemMemory.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
s32 mflRelease(s32 handle) {
    return plmemRelease(&sysmemmgr, handle);
}

/* mflCompact: mfl stands for Capcom's engine memory manager.
   Tidies the system heap (closes the gaps between blocks) and answers where the next block will go.
   Called by flCompact.
   Name: from Street Fighter III 3rd Strike's decomp (memfound.c).
   Games: Both games.
   Versions: Japanese. */
u32 mflCompact(void) {
    return plmemCompact(&sysmemmgr);
}
