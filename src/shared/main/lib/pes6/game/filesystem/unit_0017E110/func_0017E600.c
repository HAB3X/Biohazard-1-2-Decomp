// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/game/filesystem/unit_0017E110/func_0017E600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0017EE70 func_001B0990
#define func_0017FD90 func_001B1180
#define func_00180580 func_001CFC50
#define func_00180C50 func_001B0A10
#define func_00180FA0 func_00548CD0
#include "pes6/m2c.h"
M2C_UNK func_0017EE70();
M2C_UNK func_0017FD90();
M2C_UNK func_00180580();
M2C_UNK func_00180C50();
M2C_UNK func_00180FA0();


/* extern */
#ifdef VERSION_F2
void func_001B1DF0(void);
#endif
// src: PES6 src/game/filesystem/unit_0017E110/func_0017E600.c func_0017E600
void func_001AE5C0(void) {
    func_00180580();
    func_0017EE70();
#ifdef VERSION_F2
    func_001B1DF0();    /* File 2's own roster teardown, and nothing after func_00180C50 */
    func_00180C50();
#else
    func_0017FD90();
    func_00180C50();
    func_00180FA0();
#endif
}
