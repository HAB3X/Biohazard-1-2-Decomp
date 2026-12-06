/* NETWK.BIN: the browser clears its page before a new one is loaded. */
#define bsSys D_0023C090
#include "mh1/types.h"
#include "mh1/lobby_f.h"
#include "netwk_browser.h"

extern BSSYS *bsSys;
extern char D_005F2F80[];
void *memset(void *dst, s32 c, u32 n);
void func_00561F90(void);
void func_00561E10(void);
int stockTitle(char *s);
void BsSetRenderState(s32 state, u32 value);

/* Clears the keyboard text, the page's objects, textures and draw commands (an empty title first), the page's view
 * (at 0, 0, 0x248 by 0x17C), its kind and the focus, then sets the page's render state. Same steps and order as
 * MH2's Page_New (mh2-decomp src/lobby/portal_steps.c), with the browser's palettes 2 to 15 cleared as well. */
// src: MH2 0x007330C0
void Page_New(void) {
    u16 i;

    memset(D_0023C08C->kbdText, 0, sizeof(D_0023C08C->kbdText));
    memset(D_0023C08C->unk4F97C, 0, 4);
    memset(D_0023C08C->texHandle, 0, sizeof(D_0023C08C->texHandle));
    func_00561F90();
    func_00561E10();
    memset(D_0023C08C->cmdBuf, 0, sizeof(D_0023C08C->cmdBuf));
    D_0023C08C->cmdPtr = D_0023C08C->cmdBuf;
    *D_0023C08C->cmdBuf = 0;
    D_0023C08C->cmdPtr++;
    for (i = 2; i < 0x10; i++) {
        memset(&D_0023C08C->colors[i], 0, sizeof(NetBsColor));
    }
    stockTitle(D_005F2F80);
    bsSys->x38 = 0x1E;
    bsSys->x2D = 0;
    bsSys->x2A = 0;
    bsSys->x2B = 0;
    *(s32 *)((u8 *)bsSys + 4) = 0;
    *(s32 *)((u8 *)bsSys + 8) = 0;
    bsSys->x0C = 0x248;
    bsSys->x10 = 0x17C;
    ((s8 *)bsSys)[0x35] = -1;
    D_0023C08C->focus = 0;
    D_0023C08C->texCount = 0;
    BsSetRenderState(0x60, 0xFF000000);
    BsSetRenderState(0x5F, 5);
    BsSetRenderState(0x5E, 1);
    BsSetRenderState(0x63, 0x10000);
}

void func_00195970(u8, u32);

#ifdef NON_MATCHING   /* 2 instructions differ: the constants and the second branch take other registers */
/* Passes the render states 1 and 0x14 on to the graphics library (as its byte). */
void BsSetRenderState(s32 state, u32 value) {
    switch (state) {
    case 1:
    case 0x14:
        func_00195970((u8)state, value);
        break;
    }
}
#endif
