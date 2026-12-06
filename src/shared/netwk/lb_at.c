/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_at.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsCur D_0023C094
#define bsSys D_0023C090
#define bs_end_type D_0023C0C4
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
extern BSSYS *bsSys;
extern u8 *bsCur;
extern s8 bsIsOnRequesting;
extern s8 bs_end_type;
extern u8 bsUrl[4];
void MoveAndTransSet();
void CheckAllImages();
void historyBack();
void historyForward();
void To_BodyMain_ReqSrc();
void To_BodyMain_RcvSrc();
void BsUrlSet();
void BsRequestHtmlPost();
void refreshPage();
void To_QuitMain_Init();
int BsRequestCheck();
void To_NetErrorDialog();

// src: MH1 0x005F3A20
void BsBody07_WaitCancel2(void) {
    u8 a0;
    u8 a1;
    BSSYS *b;
    MoveAndTransSet();
    b = bsSys;
    a0 = b->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        a1 = b->x2C;
        switch (a1) {
        case 1:
            historyBack();
            return;
        case 2:
            historyForward(a1, b);
        }
        break;
    }
}
void BsBody08_WaitCancel3(void);
void BsBody09_WaitCancel4(void);
void BsBody10_WaitCancel5(void);

void func_0056C790();
// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls func_0056C790)
void route_browser_dialog_reset_action(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        func_0056C790(a0);
    }
}

void func_00568570();
void CheckAllImages(void);
void BsUrlSet(void *, void *);
void func_0056DFE0(void *);

void route_browser_dialog_url_request_action(void) {
    MoveAndTransSet();
    switch (D_0023C090->x2E) {
    case 8:
        CheckAllImages();
        break;
    case 10:
        BsUrlSet(D_0023C08C->unk4F97C, D_0023C090->meta);
        func_0056DFE0(D_0023C08C->unk4F97C);
        To_BodyMain_RcvSrc();
        break;
    }
}

// src: MH1 0x005F3AB0 (the code of MH1's BsBody08_WaitCancel3; calls func_00568570)
void route_browser_dialog_confirm_to_5940c0(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        func_00568570(a0);
    }
}

// src: MH1 0x005F3BF0
void BsBody11_WaitCancel6(void) {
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

// src: MH1 0x005F3C60
void BsBody12_WaitCancel7(void) {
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
void BsBody13_WaitCancel8(void);

s32 func_0056ED60(void *);
void To_NetErrorDialog(s32);
extern u8 *D_0023C094;

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void func_005630E0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        To_NetErrorDialog(0);
        D_0023C094[2] = 1;
        D_0023C090->x02 = 5;
    }
}

// src: MH1 0x005F3D20
void BsBody14_WaitCancel9(void) {
    u8 a0;
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        To_NetErrorDialog(0);
        bsCur[2] = 1;
        bsSys->x02 = 5;
    }
}
void BsBody15_WaitCancel10(void);
