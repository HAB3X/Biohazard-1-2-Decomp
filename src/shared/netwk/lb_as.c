/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_as.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#define bs_init_jmp_503 D_0023B5B0
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
extern BSSYS *bsSys;
extern u8 *bsCur;
extern s8 bsMainRetVal;
extern u8 BS_MODE_R_NO;
extern void (*main_browser_jmp_378[3])();
extern void (*normal_browser_jmp_383[4])();
extern void (*poster_browser_jmp_388[4])();
extern void (*bs_poster_jmp_397[7])();
extern void (*bs_init_jmp_503[2])();
extern void (*bs_body_jmp_560[16])();
extern void (*bs_quit_jmp_2477[4])();
extern void (*cs_main_jmp_2535[3])();
extern void (*bsCur_body_jmp_2544[9])();
void BsKeySet();
void BsRequestTask();
void BsCheckInetProblem();
void TransReset();
void BsCsMain();
void BsSetRenderState();
void BsPosterMode(void);
void BsPosterMain(void);

// src: MH1 0x005F2C70
void BsInitMain(void) {
    bs_init_jmp_503[bsSys->x02]();
}
void BsBodyMain(void);
void BsCsMain(void);
void BsCsMove(void);
s8 MainBrowser(void);

// src: MH1 0x005F27A0
void BsNormalMode(void) {
    TransReset();
    normal_browser_jmp_383[bsSys->x01]();
    BsCsMain();
}
void BsQuitMain(void);

void func_00576240(s32);

void func_00561F90(void) {
    u16 i;

    for (i = 0; i < 0x1F4; i++) {
        s32 p = D_0023C08C->unk5FFC0[i];

        if (p == 0) {
            break;
        }
        func_00576240(p);
        D_0023C08C->unk5FFC0[i] = 0;
    }
}
