/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/main/tarpad01.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/tarpad01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/g_alias.h"
#include "mh1/types.h"
void func_00613330(void);
void func_00620A30(void);
void func_006B5A20(void);
void func_00626CB0(void);
void func_00696610(void);
void func_006B9390(void);
void func_00626CB0(void);
void func_00696610(void);
void func_006B9390(void);

void func_00626B80(void);
void func_006965E0(void);
void func_006C8F70(void);

// src: MH1 0x00194DF0
void func_00626B80(void) {
    func_00626CB0();
    func_00620A30();
}

// src: MH1 0x00194DF0
void func_006965E0(void) {
    func_00696610();
    func_00613330();
}

// src: MH1 0x00194DF0
void func_006C8F70(void) {
    func_006B9390();
    func_006B5A20();
}
