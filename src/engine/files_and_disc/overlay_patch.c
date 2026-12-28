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
   version is refused). Each record for this part has its bytes copied into place. A record whose size has its
   highest bit on (0x80000000 added) holds, in place of the bytes, where in memory to copy them from. Each record
   then runs on to the next multiple of 4 bytes, so the next one starts there. Last, FlushCache makes the processor
   forget its remembered copy of the changed code. When the update has any records, its name is also kept as the
   game's version stamp (gVersionStamp: a date and time, set at start-up and sent to the lobby server) if it sorts
   after the stamp kept (names are dates, so a later name is a newer update).
   Name: worked out from what it does.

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

    /* No update loaded: nothing to do. */
    if (set->loaded == 0) {
        return;
    }
    p = gUpdatePatchWork;
    h = (OverlayPatchHeader *)p;
    n = h->count;
    p += sizeof(OverlayPatchHeader);
    /* Not this game's update: refuse it. */
    if (strncmp(h->key, gPatchKey, 8) != 0) {
        return;
    }
    /* Keep its name as the version stamp, if newer. */
    if (n != 0) {
        if (strncmp(gVersionStamp, set->name, 8) < 0) {
            strncpy(gVersionStamp, set->name, 8);
        }
    }
    /* Each record: which part, where, how many bytes. */
    for (i = 0; i < n; i++) {
#ifdef VERSION_F2_PAL
        ovl = *((s32 *)p)++;
        dst = PS2_RAM(*((u32 *)p)++);
        size = *((s32 *)p)++;
#else
        ovl = ((PatchRec *)p)->ovl;
        dst = PS2_RAM(((PatchRec *)p)->addr);
        size = ((PatchRec *)p)->size;
        p += sizeof(PatchRec);
#endif
        /* For this part: copy the bytes into place, from elsewhere in memory or from the record itself. */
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
        /* For another part: step over the record's bytes (or its 4-byte place). */
        } else if (size & 0x80000000) {
            p += 4;
        } else {
            p += size;
        }
        /* On to the next multiple of 4 bytes.
           match: written as a divide and multiply by 4; "& ~3" is shorter (tried). */
        p = (u8 *)((s32)(p + 3) / 4 * 4);
    }
    /* Make the processor see the changed code. */
    FlushCache(0);
}
