/* BOTH GAMES | engine > pictures and textures > vram_slots.c */
/* The graphics chip's memory (GS memory, 4 MB: 0x4000 units of 256 bytes) as a list of slots, one per texture (picture)
   held there, kept in address order; and choosing which textures to throw out ("evict") to make room for a new one.
   vram.c and vr01.c hold the rest of this.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/vram_slots.c. The defines below give the donor's names to
   symbols the game's lists name otherwise.

   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define VramSlot_Insert flPS2ChainVramWork
#define gTexRecs flTexture
#define gVramSlotHead flVramList

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/mem_util.h"
#define VRAM_END 0x4000     /* GS memory, 256-byte blocks */

/* VramSlot_Insert: Vram stands for graphics memory.
   Links slot into the slot list just after pos, or at the front when pos is 0. Runs when a texture takes its place in
   GS memory (vr01.c).
   Name: from Monster Hunter 2's decomp (the game's symbol is flPS2ChainVramWork).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017EAA0
// src: MH1 0x0018B550
void VramSlot_Insert(VramSlot *pos, VramSlot *slot) {
    VramSlot *next = NULL;

    if (pos != NULL) {
        next = pos->next;
        pos->next = slot;
    } else if (gVramSlotHead == NULL) {
        gVramSlotHead = slot;
    } else {
        next = gVramSlotHead;
        gVramSlotHead = slot;
    }
    slot->prev = pos;
    slot->next = next;
    if (next != NULL) {
        next->prev = slot;
    }
}

/* Finds where texture texRec can go by throwing out the textures already there. Runs when a texture must be loaded into
   GS memory (flPS2ReloadTexture, flRetrieveTextureInfo). Answers the first slot to throw out from, or one of three
   numbers that are not slots: 1 when texRec fits after the last slot with nothing thrown out; -1 when nothing can be
   thrown out; 0 when GS memory holds no textures.

   A slot can be thrown out only when it holds none of the handleCount textures in handles (the ones needed now) and,
   on the first pass, only when its texture is sent only when drawn (modes 1 and 4, TEX_MODE_DEFERRED and
   TEX_MODE_ON_DEMAND); the second pass takes any texture. A handle names a texture record in its low half
   (TEX_HANDLE_TEX) and a palette record in its high half (TEX_HANDLE_PAL). The run of slots must start at an address
   lined up for texRec and be long enough for it. A slot that fails a check skips straight to the next slot ("goto
   next").
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0017F040
VramSlot *VramSlot_FindVictim(TexRec *texRec, u32 *handles, s32 handleCount) {
    VramSlot *runSlot;
    VramSlot *first;
    s32 pass = 0;
    s32 i;
    VramSlot *slot;
    VramSlot *last;
    u32 alignedAddr;
    u32 handle;

    for (;;) {
        slot = gVramSlotHead;
        if (slot == NULL) {
            return NULL;
        }
        /* Try a run of slots starting at each slot in turn. */
        do {
            if (pass == 0 && slot->mode != TEX_MODE_DEFERRED && slot->mode != TEX_MODE_ON_DEMAND) {
                goto next;
            }
            for (i = 0; i < handleCount; i++) {
                handle = handles[i];
                if (TEX_HANDLE_TEX(handle) != 0 && &gTexRecs[TEX_HANDLE_TEX(handle) - 1] == slot->tex) {
                    goto next;
                }
                if (TEX_HANDLE_PAL(handle) != 0 && &gPalRecs[TEX_HANDLE_PAL(handle) - 1] == slot->tex) {
                    goto next;
                }
            }
            /* The run must start on an address lined up for the new texture. */
            alignedAddr = ~(texRec->align - 1) & (slot->addr + (texRec->align - 1));
            if (slot->addr != alignedAddr) {
                goto next;
            }
            /* Take the following slots until the run is long enough (or GS memory ends); each must be one that may go.
               */
            runSlot = slot->next;
            if (runSlot == NULL) {
                if (VRAM_END - alignedAddr < texRec->blocks) {
                    goto next;
                }
                return slot;
            }
            first = slot;
            while (runSlot->addr - alignedAddr < texRec->blocks) {
                slot = runSlot;
                if (pass == 0 && runSlot->mode != TEX_MODE_DEFERRED && runSlot->mode != TEX_MODE_ON_DEMAND) {
                    goto next;
                }
                for (i = 0; i < handleCount; i++) {
                    handle = handles[i];
                    if (TEX_HANDLE_TEX(handle) != 0 && &gTexRecs[TEX_HANDLE_TEX(handle) - 1] == runSlot->tex) {
                        goto next;
                    }
                    if (TEX_HANDLE_PAL(handle) != 0 && &gPalRecs[TEX_HANDLE_PAL(handle) - 1] == runSlot->tex) {
                        goto next;
                    }
                }
                runSlot = runSlot->next;
                if (runSlot == NULL) {
                    if (VRAM_END - alignedAddr < texRec->blocks) {
                        goto next;
                    }
                    return first;
                }
            }
            return first;
        /* This slot cannot start the run: try the next one. */
        next:
            last = slot;
            slot = slot->next;
        } while (slot != NULL);
        /* No run found: does it fit after the last slot? */
        if (VRAM_END - (last->addr + last->blocks) >= texRec->blocks) {
            return (VramSlot *)1;
        }
        /* Second pass done: nothing can go. */
        if (pass != 0) {
            break;
        }
        pass++;
    }
    return (VramSlot *)-1;
}
