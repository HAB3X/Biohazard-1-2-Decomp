// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | engine > not sorted yet > archive_pictures_f2.c */
/* File 2's main executable: loads the item messages' texts (the shared ones and the scenario's) from two packed
   files on the disc into memory given by the caller. The function's name says pictures, an old guess. It sits among
   own4_f2.c's, but only compiler build 3.0.3 gives the game's code for it (that file needs 3.0b52: there the second
   loop is folded into one add), so it has its own file.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "drawlist.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "engine_memory_cards_decls.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "capcom/lobby_a.h"
#include "sdk/libmc2.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "options.h"
#include "item_label_decls.h"

/* The PAL disc loads the file of the chosen language. */
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
#define IN_LANGUAGE(name) localize_file_name(name)
#else
#define IN_LANGUAGE(name) (name)
#endif

/* An entry of a picture bundle's list: where a picture is in the file and how long it is. */
typedef struct F2BundleEntry {
    s32 offset;
    s32 size;
} F2BundleEntry;

/* load_archive_pictures_to_memory: loads two pieces of data from two packed files on the disc into memory the caller
   gives.

   The two files hold the texts of the item messages, not pictures (the name is an old guess): D_002474D0 is
   "data/rom/scene/item_msg/pit_comn.dat", the texts every scenario shares, and D_00247500 is
   "data/rom/scene/item_msg/pit_s%03d.dat", the scenario's own (%03d: its number in three digits).
   A packed file holds several pieces, with a list at its front saying where each starts and how long it is. From the
   shared file it takes the last piece: the item names used by lookup_item_label, kept through gLabelFile. From the
   scenario's file it takes the fourth piece (what it holds is not known yet), placed after the first one, starting
   at a place whose number divides by 64 (the memory system needs that); D_00313868 keeps where. In: where, the
   memory. Out: the two pieces' sizes added together. A file that cannot be read adds nothing. Its caller is
   Game_LoadMapAfterSpeech (in File 2's asm, not in C yet); the item names it loads are the ones you see on items.
   Name: worked out from what it does.

   Code note: the place is taken as a number and copied into dst after the total and the work memory are set, as the
   original does.

   Games: File 2 only.
   Versions: Japanese. */
s32 load_archive_pictures_to_memory(u32 where) {
    char name[256];
    s32 dst;
    s32 total;
    u8 *buf;
    F2BundleEntry *e;
    s32 n;
    s32 i;
    s32 j;

    total = 0;
    buf = (u8 *)gOptions.workMemory;
    dst = where;

    /* The shared file: copy its last piece to the start of the memory. */
    gLabelFile[0] = (u8 *)dst;
    if (gfx_decode_image_dispatch(IN_LANGUAGE(D_002474D0), buf, 1, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < *(s32 *)(buf + 4) - 1; i++) {
            e++;
        }
        n = e->size;
        total += n;
        memcpy((void *)dst, buf + e->offset, n);
        dst = (n + dst + 0x3F) & ~0x3F;
    }
    /* The scenario's file: its fourth piece goes next. */
    D_00313868[0] = dst;
    sprintf(name, D_00247500, gOptionsScenario[0]);
    if (gfx_decode_image_dispatch(IN_LANGUAGE(name), buf, 0x10001, 0) == 0) {
        return total;
    }
    e = (F2BundleEntry *)(buf + 8);
    j = 0;
    do {
        j++;
        e++;
    } while (j < 3);
    n = e->size;
    total += n;
    memcpy((void *)dst, buf + e->offset, n);
    return total;
}
