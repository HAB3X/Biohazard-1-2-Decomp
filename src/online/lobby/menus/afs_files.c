/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > afs_files.c */
/* NETWK.BIN: the connect task's cleanup callback (it clears the frame callbacks) and the loading of one texture.
   The code of Lobby_ClearFrameCallbacks is the same as Monster Hunter 2's clear_effect_work_callback (mh2-decomp,
   CC0): src/main/afs_files.c; here the function only clears the frame callbacks, so it is named for that. */
#include "common.h"
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
#include "cri/string_2.h"
#include "afs_files_decls.h"

void rescache_alloc_load_variantA(s32 id, u8 *work);

/* Clears the frame callbacks (clear_frame_callbacks); the connect task registers it as its cleanup callback.
   File 1 JP/US only. */
// src: MH2 0x00194820 (the place of MH2's clear_effect_work_callback, a community name)
void Lobby_ClearFrameCallbacks(void) {
    clear_frame_callbacks();
}

/* Loads the picture named at D_005F80F0 as texture 0x4100, unless that one is already there.
   File 1 JP/US + File 2 only. */
void load_single_resource(void) {
    char path[256];
    u8 *buf;

    strcpy(path, D_005F80F0);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) != 0 && rescache_lookup_current(0x4100) == 0) {
        rescache_alloc_load_variantA(0x4100, buf);
    }
}
