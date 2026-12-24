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
/* Frees the loaded character models and the stored animation data, by calling each part's own clean-up in turn.
   likely: run when a scenario ends. File 2 frees its animation lists through one routine of its own, where File 1
   calls two.
   Games: Both games. The two games' code differs inside this function, at the #if lines.
   Versions: Japanese. */
// src: PES6 src/game/filesystem/unit_0017E110/func_0017E600.c func_0017E600
void release_models_and_motion_caches(void) {
    TexCache_FreeAll();
    release_cached_models();
#ifdef VERSION_F2
    release_all_motion_resources();    /* File 2's own roster teardown, and nothing after release_all_motion_cache_tokens */
    release_all_motion_cache_tokens();
#else
    release_global_character_additional_and_scene_motion_stores_candidate();
    release_all_motion_cache_tokens();
    func_00548CD0();
#endif
}
