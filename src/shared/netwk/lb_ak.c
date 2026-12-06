/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ak.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
extern BSSYS *bsSys;
extern s8 BsBgImgReq;
extern char lit_270_00665FB0[];
extern char lit_288_00665FB8[];
extern char lit_289_00665FC0[];
extern char lit_548_00665FC8[];
extern u8 *D_0023C090;
u32 strlen();
int strcmp();
char *strcpy();
int sprintf(char *, const char *, ...);
int skipShadowImage();
void setUpDnLtRtBlank();
void UpdateEndpoint(int x, int y);
int AppendWork(int, int, int, int, int, int, int, int, int, int, void *, void *, void *);

// src: MH1 0x005E2A20
void stockDrawEndpoint(int x, int y) {
    UpdateEndpoint(x & 0xFFFF, y & 0xFFFF);
}
/* Keeps the page's login id at 0x55D of the account entry work (Html_Csv's page sets it). */
void func_00570E90(u8 *id) {
    strcpy(D_0023C090 + 0x55D, id);
    /* match: the byte read stays only with a return after the test. */
    if (id != 0 && id[0] == 0) {
        return;
    }
}

int stockTitle(char *s, int b, int c);
int stockPlainText(int x, int y, int a2, int a3, int x2, int y2, char *text, int t3);
int stockLinkText(int x, int y, int c1, int c2, int x2, int y2, char *s6, char *s7, u8 a8);
int stockSendButton(int x, int y, int x2, int y2, char *s);
int stockResetButton(int x, int y, int x2, int y2, char *s);
void stockButtonImage(u16 x, u16 y, u16 x2, u16 y2, void *t0, void *t1, void *t2);
int stockSpButton(int x, int y, int x2, int y2, char *s);
int stockTextField(int x, int y, int x2, int y2, void *t0, char *str, u16 len, int kind);
int stockPassField(int x, int y, int x2, int y2, void *t0, char *str, u16 len, int kind);
int stockStartPulldown(void *a);
int stockMiddlePulldown(void *a, void *b, int c);
int stockEndPulldown(int x, int y, int x2, int y2);
int stockHorizon(int x, int y, int x2, int y2);
int stockRadioButton(int x, int y, int a2, int a3, void *t0, int t1);
int stockCheckBox(int x, int y, int a2, int a3, void *t0, int t1);
int stockBgImage(u8 *p);
void stockImage(int x, int y, int x2, int y2, void *t0, void *t1);
void stockLinkImage(int x, int y, int x2, int y2, void *t0, void *t1, void *t2, int t3);
int stockAnchorName(int x, int y, char *name);
void stockTableOutline(int x, int y, int x2, int y2, int t0, int t1, int t2, int t3, u8 *p);
void stockTableInline(int x, int y, int x2, int y2, int t0, int t1, int t2, u8 *p);
int stockStrike(int x, int y, int c1, int c2, int x2, int y2, void *t2, char *t3, u8 a8);
int stockUnderText(int x, int y, int c1, int c2, int x2, int y2, void *t2, char *t3, u8 a8);
int stockActionURL(void *a, int b);
int stockHiddenField(void *a, void *b);
void stockShadowPageNum(int n);
void stockSystemStyle(int a, char *s, int c);

extern u8 *D_0023C094;

void func_00570ED0(u8 a, u8 b) {
    D_0023C08C->unk68E85 = a;
    D_0023C08C->unk68E86 = 2;
    D_0023C094[2] = b;
    D_0023C094[1] = 3;
}

extern BSSYS *bsSys;
extern u8 *D_0023C090;
int strcmp();
void func_00570ED0(u8, u8);

/* A key on the account entry page: moves the field focus (0x33) and opens the confirm window func_00570ED0 asks for
   (4 password mismatch, 5 and 6 entries). */
void func_00570F10(s8 key) {
    D_0023C090[0x35] = key;
    switch (key) {
    case 0:
        D_0023C090[0x33] = 1;
        break;
    case 1:
        D_0023C090[0x31] = 1;
        if (D_0023C090[0x33] != 0) {
            if (strcmp(D_0023C090 + 0x57F, D_0023C090 + 0x55D) != 0) {
                func_00570ED0(4, 1);
                break;
            }
            D_0023C090[0x33] = 0;
        }
        break;
    case 6:
        if (D_0023C090[0x57F] != 0) {
            u8 *typed = &D_0023C090[0x33];

            if (*typed != 0) {
                *typed = 0;
            func_00570ED0(5, 2);
            }
        }
        break;
    case 3:
        D_0023C090[0x31] = 1;
        func_00570ED0(4, 1);
        D_0023C090[0x33] = 0;
        break;
    case 4:
        D_0023C090[0x33] = 1;
        break;
    case 5:
        func_00570ED0(4, 1);
        D_0023C090[0x33] = 0;
        break;
    case 8:
        func_00570ED0(6, 1);
        break;
    case 2:
    case 7:
    case 9:
        break;
    }
}
