/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lb_at.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_at.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsCur D_0023C094
#define bsSys D_0023C090
#define bs_end_type D_0023C0C4
#include "mh1/lobby_f.h"
extern BSSYS *bsSys;
extern s8 bs_end_type;
void MoveAndTransSet();
void CheckAllImages();
void To_QuitMain_Init();

void func_00562F70(void);
void func_00562FD0(void);

// src: MH1 0x005F3BF0
void func_00562F70(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        bs_end_type = 1;
        To_QuitMain_Init(0);
    }
}

// src: MH1 0x005F3BF0
void func_00562FD0(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        bs_end_type = 2;
        To_QuitMain_Init(0);
    }
}
