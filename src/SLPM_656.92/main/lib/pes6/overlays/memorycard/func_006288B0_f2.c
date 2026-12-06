// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/memorycard/func_006288B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_00628DF0 release_all_motion_cache_tokens_candidate
#define func_006309D0 release_cached_model_pointers_and_reset_pools_candidate
#define func_00630BF0 func_001B1DF0
#define func_00654440 func_001CFC50
#include "pes6/m2c.h"

extern void func_00628DF0(void);
M2C_UNK func_006309D0();
M2C_UNK func_00630BF0();
M2C_UNK func_00654440();


/* extern */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_scene_model_motion_caches_and_mode3_service_candidate(void) {
    func_00654440();
    func_006309D0();
    func_00630BF0();
    func_00628DF0();
}
