/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dr2.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define KanjiEuc2SjisEx func_00575FC0
#include "mh1/lobby_f.h"
extern u8 *bsw;
extern u8 BFontSizeN[];
extern u8 BFontSizeH[];

void DispFontSize(int a);

extern u8 HttpWork[];
void http_test_proc(u8 *p);
extern void (*http_test_proc_jmp_178[])(u8 *);
extern BSSYS *bsSys;
extern u8 *bsCur;
extern s16 BsTimer1;

void http_test_proc(u8 *p);

u8 *HttpTaskPull(void);

int is_sjis(u8 *obj, u8 *s, int n);

void BtnScrollXY(int dx, int dy, u8 mode);

extern s32 ContentType_encoded;
extern s32 ContentLength_0;
extern s32 CacheControl_nocache;
extern s32 Pragma_nocache;
extern char verisign_root_ca[];
typedef struct CAINFO { char *data; int size; } CAINFO;
void CpInetHttpInitialize();
void BsMemAllocInitialize();
int BsMemAlloc();
int BsMemRealloc();
int BsMemFree();
void sceHTTPSetMallocFunction();
void sceHTTPSetReallocFunction();
void sceHTTPSetFreeFunction();
int sceHTTPInit();
int get_CA_size();
int sceHTTPSInitCertFromMemory();

int HttpTaskInitialize(void);

extern u8 Hn_Size[8];
extern char lit_155_006676E0[];
char *strstr(const char *, const char *);
void font_data_clear();
void tagoutprintf4();
void font_data_set();

int tagAct_042(u8 **pp, char *s);

u8 *pullTableImage(void);

void pushTableImage(u8 *src);

extern int strlen();
void tagoutprintf3();

int tagAct_035(int arg0, u8 *s);

void font_data_clear();
void font_data_set();

int tagAct_602(int arg0, char *s);

void Init_Image(void);

void stockTableOutline(int x, int y, int x2, int y2, int t0, int t1, int t2, int t3, u8 *p);

void Disp_TABLE_Line(u8 *o);

extern u8 pal[];
void BsGameSideFontPalInit();
void flfntSetPalData(int, int, int, int, int);

void BsFixPalInit(void);

extern char *BadHeaderList[2];
extern char BsCacheTmpUrlstr[];
void BsUrlCopy_SS();
void _my_tolower();
int strncmp(const char *, const char *, int);

int BsUrlBadHeaderGet(char *url);

extern BSNODE BcRequest_head;

void BsRequestCancelAll(void);

extern char *bsCsv;
extern char *bsUrl;
extern s8 bsIsOnRequesting;
extern char lit_429_00667370[];
extern char lit_430_00667378[];
int BsRequestPostAdd();
void BsRequestHtmlPost();
int strcmp(const char *, const char *);

int PostLbsInfoGetOrGameEnd(void);

extern u8 BsLbsErrNum;
void To_ReqCancelWait();
void To_QuitMain_Init();

void BsCheckLbsError(void);

extern char lit_444_00667798[];
extern char *special_character_tbl[5];
extern char change_character_tbl[5];
char *strstr(const char *, const char *);

void check_special_character(char *s);

extern u8 INTCTYPE_MAP_006535E0[];

void tagoutprintf2(u8 *arg0);

extern u8 *bsOW[500];

void ResetFormParam(int idx);

u8 *check_upTD_rowspan2(u8 *o);

u8 *check_upTD_rowspan(u8 *o);

void init_td_data();
int SetTableData();
void set_TH_TD_data_1st();
int check_rowspan_sub();

int check_rowspan2(u8 *prev, u8 *o);

int check_rowspan(void);

void set_TH_TD_data_1st(u8 *d, u8 *s);

void set_align_data(u8 *arg0);

extern u8 INTCTYPE_MAP_006535E0[];

u8 *cut_spacer_string(u8 *s);

void *sceHTTPGetResponse();
void KanjiEuc2SjisEx();
void *memcpy(void *, const void *, unsigned int);


/* http state 6: pick up the response body into the task buffer (converted to Shift-JIS when the page is EUC) */
// src: MH1 0x005DA880
void http_test_06(u8 *arg0) {
    s32 temp_a1;
    s32 temp_v0_2;
    s32 var_s1;
    u8 *temp_v0;
    u8 *temp_v1;

    if (*(s8 *)(arg0 + 0x35) != 0) {
        *(s8 *)(arg0 + 0x3D) = 0x11;
        *(s8 *)(arg0 + 0x3C) = 3;
        *(u8 *)(arg0 + 0x40) = 0xB;
        return;
    }
    temp_v0 = sceHTTPGetResponse(*(s32 *)(arg0 + 0x6C));
    *(u8 **)(arg0 + 0x7C) = temp_v0;
    if (temp_v0 == 0) {
        *(s8 *)(arg0 + 0x3D) = 7;
        *(s8 *)(arg0 + 0x3C) = 3;
        *(u8 *)(arg0 + 0x40) = 0xB;
        return;
    }
    temp_v1 = *(u8 **)(arg0 + 0x7C);
    temp_a1 = *(s32 *)(temp_v1 + 0x18);
    if (temp_a1 != 0) {
        var_s1 = *(s32 *)(temp_v1 + 0x20);
        temp_v0_2 = *(s32 *)(arg0 + 0x14);
        if (temp_v0_2 <= var_s1) {
            var_s1 = temp_v0_2 - 1;
        }
        memcpy(*(char **)(arg0 + 0x10), (void *)temp_a1, var_s1);
        (*(char **)(arg0 + 0x10))[var_s1] = 0;
        *(s32 *)(arg0 + 0x38) = var_s1;
        if (*(s8 *)(arg0 + 0x34) != 0) {
            if (is_sjis(arg0, *(u8 **)(arg0 + 0x10), var_s1) == 0) {
                KanjiEuc2SjisEx(*(char **)(arg0 + 0x10));
            }
            *(s32 *)(arg0 + 0x38) = strlen(*(char **)(arg0 + 0x10));
        }
    } else {
        **(char **)(arg0 + 0x10) = 0;
        *(s32 *)(arg0 + 0x38) = 0;
    }
    *(u8 *)(arg0 + 0x40) = *(u8 *)(arg0 + 0x40) + 1;
}

void CpInetInterfaceProblemEnable();
int sceHTTPParseURI();


/* http state 1: parse the request url (and the optional proxy / referer urls) */
// src: MH1 0x005D9B20
void http_test_01(u8 *arg0) {
    s32 temp_v1;
    u8 temp_a0;

    temp_a0 = arg0[0x41];
    switch (temp_a0) {
    case 0:
        arg0[0x41] = 5;
        CpInetInterfaceProblemEnable(0);
        return;
    case 5:
        if (*(s8 *)(arg0 + 0x35) != 0) {
            *(s8 *)(arg0 + 0x3D) = 0x11;
            *(s8 *)(arg0 + 0x3C) = 0;
            arg0[0x40] = 0xB;
            return;
        }
        *(s32 *)(arg0 + 0x70) = sceHTTPParseURI(*(s32 *)(arg0 + 4), 0x60);
        if (*(s32 *)(arg0 + 0x70) == 0) {
            *(s8 *)(arg0 + 0x3D) = 1;
            *(s8 *)(arg0 + 0x3C) = 0;
            arg0[0x40] = 0xB;
            return;
        }
        temp_v1 = *(s8 *)(arg0 + 1);
        if (temp_v1 != 0) {
            if (((s8)temp_v1) & 1) {
                *(s32 *)(arg0 + 0x74) = sceHTTPParseURI(*(s32 *)(arg0 + 8), 0);
                if (*(s32 *)(arg0 + 0x74) == 0) {
                    *(s8 *)(arg0 + 0x3D) = 1;
                    *(s8 *)(arg0 + 0x3C) = 1;
                    arg0[0x40] = 0xB;
                    return;
                }
            }
            if (*(s8 *)(arg0 + 1) & 2) {
                *(s32 *)(arg0 + 0x78) = sceHTTPParseURI(*(s32 *)(arg0 + 0xC), 0);
                if (*(s32 *)(arg0 + 0x78) == 0) {
                    *(s8 *)(arg0 + 0x3D) = 1;
                    *(s8 *)(arg0 + 0x3C) = 1;
                    arg0[0x40] = 0xB;
                    return;
                }
            }
        }
block_16:
        arg0[0x40] = arg0[0x40] + 1;
        arg0[0x41] = 0;
    }
}

extern s16 ParseCk_ret;
extern s32 ParseArg;
extern u8 ParseReq;
int parsetag();

s16 *BsParseCheck(int arg0);
