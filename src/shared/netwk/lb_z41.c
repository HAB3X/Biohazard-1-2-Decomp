/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z41.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define ParseArg D_0023C080
#define ParseReq D_0023C088
#define ParseRet D_0023C07C
#define ParseCk_ret D_0023C084
#include "mh1/lobby_f.h"
extern s32 ParseArg;
extern s32 ParseRet;
extern u8 ParseReq;
extern s16 ParseCk_ret;
int func_0057E370(s32 page, s32 maxTags, s32 inFrame);


// src: MH1 0x005D93C0
void BsParseStart(s32 arg0) {
    if (ParseReq == 0) {
        parsetag_ready();
        ParseArg = arg0;
        ParseReq = 1U;
        ParseRet = 0;
    }
}

/* Runs the HTML parser on the page being loaded for up to 0x40 ticks of EE timer 0 (0x10000000, the timer's count),
   then reports the load's state: 0 or 1 while it goes on, 2 when done, 3 when it failed; 0 when no page is being parsed.
   MH1's BsParseCheck is the same code. */
// src: MH1 0x005D9410
s16 *func_00574890(s32 inFrame) {
    s32 result;
    u32 start;

    switch (ParseReq) {
    case 1:
        start = *(volatile u32 *)0x10000000;
        do {
            result = func_0057E370(ParseArg, 1, inFrame) & 0xFFFF;
        } while ((result == 0 || result == 1) && *(volatile u32 *)0x10000000 >= start
                 /* match: <= 0x40 rather than < 0x41 keeps the compare in $at */
                 && *(volatile u32 *)0x10000000 - start <= 0x40);
        switch (result) {
        case 0:
            ParseCk_ret = 0;
            return &ParseCk_ret;
        case 1:
            ParseCk_ret = 1;
            return &ParseCk_ret;
        case 2:
            ParseCk_ret = 2;
            ParseReq = 0;
            return &ParseCk_ret;
        case 3:
            ParseCk_ret = 3;
            ParseReq = 0;
            return &ParseCk_ret;
        }
        break;
    case 0:
    default:
        break;
    }
    return 0;
}
