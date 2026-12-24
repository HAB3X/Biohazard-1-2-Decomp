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
extern u32 D_00306650[];    /* (Options) the event list */
extern u32 gMessageTable[];
/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */

/* Effect_MakeFileNameF2: builds the name of a picture or model file on the disc from its number. In: n, the number;
   kind, 0 for a picture (it gets the picture ending added) or 1 for a model. Out: the name, in a shared piece of
   memory that the next call overwrites.
   Games: File 2 only.
   Versions: Japanese. */
char *Effect_MakeFileNameF2(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_002472C0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Effect_MakeDefFileNameF2: the same, with File 2's second pattern for the name (D_002472D0).
   Games: File 2 only.
   Versions: Japanese. */
char *Effect_MakeDefFileNameF2(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_002472D0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* load_event_list_to_addr: loads the file named at D_00247470 from the disc and remembers where it was put (in
   D_00306650, noted as the options' event list). In: addr, where to load it. Out: the loader's answer; 0 is a
   failure.
   Games: File 2 only.
   Versions: Japanese. */
s32 load_event_list_to_addr(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00247470, (void *)addr, 1, 0);
}

/* load_event_list: loads the file named at D_002474A0 and remembers where it was put as the message table
   (gMessageTable). In: addr, where to load it. Out: the loader's answer; 0 is a failure. (The name says "event
   list"; by what it stores, it is the messages.)
   Games: File 2 only.
   Versions: Japanese. */
s32 load_event_list(u32 addr) {
    gMessageTable[0] = addr;
    return gfx_decode_image_dispatch(D_002474A0, (void *)addr, 1, 0);
}
