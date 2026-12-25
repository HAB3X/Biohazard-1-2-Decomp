/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > afs_files.c */
/* NETWK.BIN: the connect task's cleanup callback (it clears the frame callbacks) and the loading of one texture.
   The code of Lobby_ClearFrameCallbacks is the same as Monster Hunter 2's clear_effect_work_callback (mh2-decomp,
   CC0): src/main/afs_files.c; here the function only clears the frame callbacks, so it is named for that.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "collection_f2.h"
#include "engine_starting_up_decls.h"
#include "cri/string_2.h"
#include "afs_files_decls.h"

void rescache_alloc_load_variantA(s32 id, u8 *work);

/* Lobby_ClearFrameCallbacks: stops everything the lobby asked to be run every frame. The task that connects to the
   lobby names it as the function to run when the task ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x00194820 (the place of MH2's clear_effect_work_callback, a name another decomp's team gave it)
void Lobby_ClearFrameCallbacks(void) {
    clear_frame_callbacks();
}

/* load_single_resource: loads the on-screen keyboard's picture for the lobby (data\rom\netwk\softkey.tm2,
   kSoftKeyboardPictureFile): the board of letters the player types chat and names with. It keeps it as picture
   number 0x4100, unless a picture with that number is already loaded. The file is read into the memory the options
   menu lends.
   Called when the network screens load their pictures (load_net_pictures, NetScreens_LoadTextures).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void load_single_resource(void) {
    char path[256];
    u8 *buf;

    strcpy(path, kSoftKeyboardPictureFile);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) != 0 && rescache_lookup_current(0x4100) == 0) {
        rescache_alloc_load_variantA(0x4100, buf);
    }
}
