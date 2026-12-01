/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_au.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern BSSYS *bsSys;
extern u8 *bsCsv;
extern u8 *lpSKey;
extern BSWK *bsOW[0x1F4];
extern u8 BsPsw[0x18];
extern u8 bsUrl[4];
extern s8 bsIsOnRequesting;
extern s8 bsMainRetVal;
extern u8 bsGoHidePage;
extern u8 bsRetryCtr;
extern u8 MMBB_LOGIN;
extern s8 BsBgImgReq, BsCursorReq, BsDialogReq, BsHScrlBarReq, BsPageObjReq, BsSoftKbdReq, BsToolMenuReq, BsTtlBarReq, BsVScrlBarReq;
extern s8 wpushCtr;
extern u8 FirstURL[];
extern u8 bssbuf[];
extern u8 *sbfptr;
extern u16 BsOuterTexHdl[0x28];
extern u16 BsOuterTexWidth[0x14];
extern u16 BsOuterTexHeight[0x14];
extern char lit_429_00667370[];
extern char lit_430_00667378[];
void drawBlank();
void BsWorkPush();
BSWK *BsWorkPull();
void BsDummyTask();
void MoveAndTransSet();
void PostLbsInfoGetOrGameEnd();
void To_BodyMain_RcvSrc();
void BsRequestHtmlGetCached();
void BsRequestCancelAll();
int BsUrlSet();
int BsRequestCheck();
int BsRequestPostAdd();
void BsRequestHtmlPost();
void BsCloseCapDlg();
void flfntInit();
int strcmp();
char *strcpy();
void BsQuit00_Init(void);
void BsQuit02_Push2(void);
void BsPoster06_RetError(void);
void BsPushPageWork(void);
void BsBody00_ReqSrc(void);

// src: MH1 0x005FD2C0
void To_ReqCancelWait(int a, int b, int c) {
    int s;
    s = (s8)a;
    switch (s) {
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
        goto go;
    default:
        if (bsSys->x38 == 0) {
go:
            BsRequestCancelAll(s, b);
            bsSys->x02 = a;
        }
    }
}
int SetNextURL(char *url, int b, int c);
void BsCsMove06_CapWarn(void);
BSWK *BsPullPageWork(void);
void BsInit00_BootInit(void);
void BsPoster00_PostData0(void);
void BsPoster05_RcvData(void);
