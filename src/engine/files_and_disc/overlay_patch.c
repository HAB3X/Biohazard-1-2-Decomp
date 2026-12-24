/* BOTH GAMES | engine > files and disc > overlay_patch.c */
/* Patches for the overlays: a block of {overlay, address, bytes} records that is written over an
   overlay's code or data right after it loads. The block is checked against this executable's key.
   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "kernel.h"
#include "ps2mem.h"
#include "engine_starting_up_decls.h"
#include "saved_settings_block_decls.h"

typedef struct {
    char key[8];
    s32 count;
} OverlayPatchHeader;

typedef struct {
    char name[8];
    u8 pad8[0x14 - 8];
    s32 loaded;         /* 0x14 */
} PatchSet;

extern u8 gUpdatePatchWork[0x8000];    /* a OverlayPatchHeader, followed by `count` records */
extern char gPatchKey[];        /* the key patches for this executable carry */

/* A record: s32 overlay id, u32 address, s32 size, then size bytes (or, when the size's top bit is
   set, a pointer to them), padded to 4 bytes. */
typedef struct {
    s32 ovl;
    u32 addr;
    s32 size;
} PatchRec;

/* apply_overlay_patch: applies the game's downloaded update to a program part that has just been loaded.

   Capcom could send small fixes to the game through the online service. An update is a list of records, each saying:
   which program part ("overlay"), which address, and the new bytes to write there. In: id, the part just loaded.
   Nothing is done unless an update is loaded and it carries this game's key (so an update for another game or
   version is refused). Each record for this part has its bytes copied into place (a record whose size has its top
   bit set holds the address of the bytes instead of the bytes). Records are padded to 4 bytes. Last, FlushCache
   makes the processor forget its remembered copy of the changed code. The update's name is also kept (D_002F87F0) if
   it is later in order than the one kept.

   Games: Both games.
   Versions: Japanese. */
void apply_overlay_patch(s32 id) {
    u8 *p;
    s32 n;
    u8 *src;
    u8 *dst;
    s32 i;
    s32 j;
    s32 size;
    s32 ovl;
    PatchSet *set = (PatchSet *)gUpdatePatchInfo;
    OverlayPatchHeader *h;

    if (set->loaded == 0) {
        return;
    }
    p = gUpdatePatchWork;
    h = (OverlayPatchHeader *)p;
    n = h->count;
    p += sizeof(OverlayPatchHeader);
    if (strncmp(h->key, gPatchKey, 8) != 0) {
        return;
    }
    if (n != 0) {
        if (strncmp(D_002F87F0, set->name, 8) < 0) {
            strncpy(D_002F87F0, set->name, 8);
        }
    }
    for (i = 0; i < n; i++) {
        ovl = ((PatchRec *)p)->ovl;
        dst = PS2_RAM(((PatchRec *)p)->addr);
        size = ((PatchRec *)p)->size;
        p += sizeof(PatchRec);
        if (id == ovl) {
            if (size & 0x80000000) {
                src = *(u8 **)p;
                p += 4;
                for (j = 0; j < (size & 0x7FFFFFFF); j++) {
                    *dst++ = *src++;
                }
            } else {
                for (j = 0; j < size; j++) {
                    *dst++ = *p++;
                }
            }
        } else if (size & 0x80000000) {
            p += 4;
        } else {
            p += size;
        }
        p = (u8 *)((s32)(p + 3) / 4 * 4);   /* match: to the next 4 bytes; "& ~3" is shorter (tried) */
    }
    FlushCache(0);
}
