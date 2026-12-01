/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ak.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern BSSYS *bsSys;
extern s8 BsBgImgReq;
extern char lit_270_00665FB0[];
extern char lit_288_00665FB8[];
extern char lit_289_00665FC0[];
extern char lit_548_00665FC8[];
u32 strlen();
int strcmp();
char *strcpy();
int sprintf(char *, const char *, ...);
int skipShadowImage();
void setUpDnLtRtBlank();
void UpdateEndpoint(int x, int y);
int AppendWork(int, int, int, int, int, int, int, int, int, int, void *, void *, void *);

// src: MH1 0x005E2C00
void UpdateEndpoint(int x, int y) {
    if (bsSys->x10 < y) {
        bsSys->x10 = y;
        bsSys->x22 = 0x20490 / bsSys->x10;
        if (bsSys->x10 > 0x17C) {
            bsSys->x2A = 1;
        }
    }
    if (x >= bsSys->x0C) {
        bsSys->x0C = x;
        bsSys->x26 = 0x4EB40 / bsSys->x0C;
        if (bsSys->x0C > 0x248) {
            bsSys->x2B = 1;
        }
    }
}
void stockDrawEndpoint(int x, int y);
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
