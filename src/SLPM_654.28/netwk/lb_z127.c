/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z127.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern s32 bsw;


// src: MH1 0x00601460
s32 tagAct_3401(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xF1C, 0x100);
    return 0;
}

#include "mh2/html.h"
#define gHtml ((HtmlState *)bsw)
#define gCharClass D_005E46F0
extern u8 gCharClass[256];
#define Layout_Flush tagoutprintf3
#define Layout_TextFull tagoutprintf2
void Layout_Flush(u8 *text);

#pragma optimization_level 3
#ifdef NON_MATCHING   /* 6 instructions: the length, the last index and the loop's copy of i take other registers */
/* Lays out the pending text when text[] is full, keeping a Shift-JIS lead byte left at its end for the next text. */
void Layout_TextFull(u8 *text) {
    u8 i = 0;
    u8 ch = 0;
    s32 n;
    s32 last;
    u8 next;
    u8 *src;

    n = gHtml->textLen;
    last = n - 1;
    for (i = 0; i < last; i++) {
        if (gCharClass[text[i]] & HTML_CHAR_SJIS_LEAD) {
            i++;
        }
    }
    if (i == last) {
        src = (u8 *)(n + (s32)text);
        next = src[-1];
        if (gCharClass[next] & HTML_CHAR_SJIS_LEAD) {
            src[-1] = 0;
            ch = next;
        }
    }
    Layout_Flush(text);
    if (ch == 0) {
        gHtml->textLen = 0;
        text[0] = 0;
    } else {
        gHtml->textLen = 1;
        text[0] = ch;
        text[1] = 0;
    }
}
#endif
#pragma optimization_level reset
