/* FILE 2 ONLY | online > lobby > menus > netwk_textures_f2.c */
/* NETWK.BIN, File 2: loads the online screens' pictures from netwk.tex. start_net_screens (network_settings/
   network_screens_f2.c) calls it.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "netwk_lobby_screens.h"
#include "netwk_textures_f2_decls.h"

#define NETWK_TEXTURE_FIRST_ID 0x4000   /* the pictures are the rescache entries from here on */
#define NETWK_TEXTURE_COUNT 9           /* how many pictures the file holds */
#define NETWK_TEXTURES_FOR_A 7          /* the first 7 go to the caller's first list, the rest to its second */
#define NETWK_TEXTURE_OFFSET 1048576    /* a picture is unpacked 1 MiB into the work memory */
#define NETWK_TEXTURE_FLAGS 0x10001     /* what the image loader gets: the flags of a file read into the buffer */

typedef struct {
    s32 offset;                     /* 0x0: from the file's start */
    s32 unk4;                       /* 0x4: probably the picture's size */
} F2PackEntry; /* 8 */

/* NetScreens_LoadTextures: loads the pictures the online screens are drawn from.

   They are packed together in one file on the disc (netwk.tex): nine pictures. Each is unpacked and kept as picture
   number 0x4000 and up; one already loaded is used as it is. In: a, a list that gets the numbers of the first seven;
   b, a list for the last two. If the file cannot be read, nothing is loaded. The scenario number is set to 0xFFFF
   while loading (it is put back only if the file is missing). Last, it loads one more picture
   (load_single_resource).

   Games: File 2 only.
   Versions: Japanese. */
void NetScreens_LoadTextures(s32 *a, s32 *b) {
    u8 *buf;
    F2PackEntry *entry;
    u8 *out;
    char path[256];
    s32 i;
    s32 id;
    s32 h;

    buf = (u8 *)gOptions.workMemory;
    id = NETWK_TEXTURE_FIRST_ID;
    /* match: the offset is added as a number; `buf + OFFSET` builds the constant next to the add */
    out = (u8 *)((u32)buf + NETWK_TEXTURE_OFFSET);
    i = gOptions.scenario;            /* the scenario, put back if the file is missing */
    gOptions.scenario = 0xFFFF;
    strcpy(path, D_005F6C50);
    if (gfx_decode_image_dispatch(path, buf, NETWK_TEXTURE_FLAGS, 0) == 0) {
        gOptions.scenario = i;
        return;
    }
    entry = (F2PackEntry *)(buf + 8);
    for (i = 0; i < NETWK_TEXTURES_FOR_A; i++, id++) {
        lz_decompress_halfwords((u16 *)(buf + (entry++)->offset), (u16 *)out);
        h = rescache_lookup_current(id);
        if (h != 0) {
            *a++ = h;
        } else {
            rescache_alloc_load_variantA(id, (u32)out);
            *a++ = rescache_lookup_current(id);
        }
    }
    for (; i < NETWK_TEXTURE_COUNT; id++, i++) {
        lz_decompress_halfwords((u16 *)(buf + (entry++)->offset), (u16 *)out);
        h = rescache_lookup_current(id);
        if (h != 0) {
            *b++ = h;
        } else {
            rescache_alloc_load_variantA(id, (u32)out);
            *b++ = rescache_lookup_current(id);
        }
    }
    load_single_resource();
}
