// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 1 ONLY | libraries > unidentified > func_0017E600_1_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/game/filesystem/unit_0017E110/func_0017E600.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "http/m2c.h"
M2C_UNK release_char_motion_stores();
M2C_UNK release_extra_motion_stores();
M2C_UNK release_global_motion_stores();
M2C_UNK release_motion_store_pairs();
M2C_UNK release_scene_motion_resources();

/* Frees the stored animation data of every kind (shared, for each character, extra, the paired stores, for the
   scene) by calling each store's own clean-up in turn. The name ends in "_candidate" because it is our guess; the
   game's own name is not known.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/game/filesystem/unit_0017E110/func_0017E600.c func_0017E600
void release_global_character_additional_and_scene_motion_stores_candidate(void) {
    release_global_motion_stores();
    release_char_motion_stores();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}
