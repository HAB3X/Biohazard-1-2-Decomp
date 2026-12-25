/* FILE 2 ONLY | engine > starting up > bootinit_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/bootinit.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
extern u32 D_00306650[];    /* where the event list (evelist.dat) was loaded */
extern u32 gMessageTable[];
/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */

/* Effect_MakeFileNameF2: builds the disc name of an effect file (a picture or model in an EFFECT folder) from
   its number: the folder for the kind, then "EFFECT\ef" and the number in two digits (kEffectFileNamePattern).
   In: n, the number; kind, 0 for a picture (it gets the picture ending added) or 1 for a model. Out: the name, in
   a shared piece of memory that the next call overwrites. Runs from build_texture_file_name (File 2 calls it by
   that name, Effect_MakeFileName) as a scenario's effect pictures load.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *Effect_MakeFileNameF2(s32 n, s32 kind) {
    sprintf(gAssetFileName, kEffectFileNamePattern, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Effect_MakeDefFileNameF2: the same as Effect_MakeFileNameF2, but the file's name starts "def" in place of "ef"
   ("EFFECT\def" and the number: kEffectDefFileNamePattern). What the def files hold that the ef files do not is
   not known yet. Runs from build_texture_file_name (as Effect_MakeDefFileName).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char *Effect_MakeDefFileNameF2(s32 n, s32 kind) {
    sprintf(gAssetFileName, kEffectDefFileNamePattern, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* load_event_list_to_addr: loads the event list (data\rom\scene\item_msg\evelist.dat: the texts of the events
   the player can find, kEventListFileName) from the disc, and remembers where it was put (D_00306650, the event
   list's place; the text code reads it from there). In: addr, where to load it. Out: the loader's answer; 0 is a
   failure. Runs on the title's menus.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 load_event_list_to_addr(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(kEventListFileName, (void *)addr, 1, 0);
}

/* load_event_list: despite its name, loads the special items' messages (data\rom\scene\item_msg\spitem2.dat,
   kSpecialItemMessagesFileName) and remembers where they were put as the message table (gMessageTable). In: addr,
   where to load it. Out: the loader's answer; 0 is a failure. Runs when a menu's lists set up and on the title's
   menus.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 load_event_list(u32 addr) {
    gMessageTable[0] = addr;
    return gfx_decode_image_dispatch(kSpecialItemMessagesFileName, (void *)addr, 1, 0);
}
