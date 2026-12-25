// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_0017E600.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/game/filesystem/unit_0017E110/func_0017E600.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"
M2C_UNK release_cached_models();
M2C_UNK release_global_character_additional_and_scene_motion_stores_candidate();
M2C_UNK TexCache_FreeAll();
M2C_UNK release_all_motion_cache_tokens();
M2C_UNK func_00548CD0();


/* extern */
#ifdef VERSION_F2
void release_all_motion_resources(void);
#endif
/* Frees the loaded textures (the pictures painted on models), the loaded character models and the stored animation
   data, by calling each part's own clean-up in turn. The online lobby's screens call it when the player leaves them
   (for example FrontEnd_LeaveToScreen5 and the lobby server connection code), so the lobby's characters do not stay
   in memory.
   How the games differ: after the models, File 2 calls two clean-ups (release_all_motion_resources, then
   release_all_motion_cache_tokens); File 1 calls three (its own motion-store clean-up,
   release_all_motion_cache_tokens, then func_00548CD0). func_00548CD0 is LobbyAvatars_ReleaseMotions in the netwk
   overlay (a part of the program loaded only for online play); this file is in the main program, which reaches it
   by its address, so the name stays the address name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/game/filesystem/unit_0017E110/func_0017E600.c func_0017E600
void release_models_and_motion_caches(void) {
    TexCache_FreeAll();
    release_cached_models();
#ifdef VERSION_F2
    /* File 2's own clean-up of the character, extra, paired and scene animation stores. */
    release_all_motion_resources();
    release_all_motion_cache_tokens();
#else
    release_global_character_additional_and_scene_motion_stores_candidate();
    release_all_motion_cache_tokens();
    func_00548CD0();
#endif
}
