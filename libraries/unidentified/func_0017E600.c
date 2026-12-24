// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_0017E600.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/game/filesystem/unit_0017E110/func_0017E600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0017EE70 release_cached_models
#define func_0017FD90 release_global_character_additional_and_scene_motion_stores_candidate
#define func_00180580 TexCache_FreeAll
#define func_00180C50 release_all_motion_cache_tokens
#define func_00180FA0 func_00548CD0
#include "http/m2c.h"
M2C_UNK func_0017EE70();
M2C_UNK func_0017FD90();
M2C_UNK func_00180580();
M2C_UNK func_00180C50();
M2C_UNK func_00180FA0();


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
    func_00180580();
    func_0017EE70();
#ifdef VERSION_F2
    release_all_motion_resources();    /* File 2's own roster teardown, and nothing after func_00180C50 */
    func_00180C50();
#else
    func_0017FD90();
    func_00180C50();
    func_00180FA0();
#endif
}
