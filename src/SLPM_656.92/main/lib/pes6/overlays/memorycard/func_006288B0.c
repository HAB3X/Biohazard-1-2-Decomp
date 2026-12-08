// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/memorycard/func_006288B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_00628DF0 release_scene_motion_resources
#define func_006309D0 release_extra_motion_stores
#define func_00630BF0 release_motion_store_pairs
#define func_00654440 func_001B1A60
#include "pes6/m2c.h"

extern void func_00628DF0(void);
M2C_UNK func_006309D0();
M2C_UNK func_00630BF0();
M2C_UNK func_00654440();

/* extern */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_all_motion_resources(void) {
    func_00654440();
    func_006309D0();
    func_00630BF0();
    func_00628DF0();
}
