/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dr2.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define Hn_Size D_0023B610
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;
extern u8 BFontSizeN[];
extern u8 BFontSizeH[];


/* normal / halftone font size of the current page line for size class `a` (x180, x181 of the browser work) */
// src: MH1 0x00601860
void DispFontSize(int a) {
    u8 *w;
    w = bsw;
    w[0x180] = BFontSizeN[(a & 0xFF) * 8 + w[*(s16 *)(w + 0x124) + 0x168]];
    w = bsw;
    w[0x181] = BFontSizeH[(a & 0xFF) * 8 + w[*(s16 *)(w + 0x124) + 0x168]];
}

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


/* tag handler: remember the heading size digit before the cursor, skip to the end of the tag */
// src: MH1 0x005FE140
int tagAct_042(u8 **pp, char *s) {
    font_data_clear();
    bsw[0x2D3] = Hn_Size[(u8)((*pp)[-1] - 0x30)] + 0x30;
    bsw[0x2D4] = 0;
    *pp = (u8 *)strstr((char *)*pp, lit_155_006676E0) + 1;
    tagoutprintf4(s);
    font_data_set();
    return 0;
}


/* table image stack (page style images, 0x100 bytes each, depth counter at +0xE96A) */
// src: MH1 0x00605260
u8 *pullTableImage(void) {
    u8 *p;
    p = bsw + 0xE96A;
    if (*p != 0) {
        *p = *p - 1;
    }
    p = bsw;
    return p + (p[0xE96A] << 8) + 0xD96A;
}


// src: MH1 0x006051F0
void pushTableImage(u8 *src) {
    u8 *w;
    u8 *p;
    w = bsw;
    if (*(s8 *)(w + 0x186) == 0) {
        memcpy(w + (w[0xE96A] << 8) + 0xD96A, src, 0x100);
        p = bsw + 0xE96A;
        if (*p < 0xF) {
            *p = *p + 1;
        }
    }
}

extern int strlen();
void tagoutprintf3();

int tagAct_035(int arg0, u8 *s);

void font_data_clear();
void font_data_set();


// src: MH1 0x005FFCB0
int tagAct_602(int arg0, char *s) {
    u8 *w;
    int v;
    font_data_clear();
    tagoutprintf3(s);
    w = bsw;
    v = w[*(s16 *)(w + 0x124) + 0x168];
    if (v > 1) {
        v = (v - 1) & 0xFF;
    }
    w[0x2D3] = (v & 0xFF) + 0x30;
    bsw[0x2D4] = 0;
    font_data_set();
    return 0;
}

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


/* table cell above (row span search): in a page table walk the cells of the parent row, otherwise take the cell record at +0x36 */
// src: MH1 0x00605F10
u8 *check_upTD_rowspan(u8 *o) {
    u8 *w;
    u8 *a;
    u8 *v;
    u8 c;
    u16 t;
    w = bsw;
    if (*(s8 *)(w + 0x186) == -0xA) {
        a = *(u8 **)o;
        if (a == 0) {
            return 0;
        }
        if (a[0x4D] == 0) {
            return 0;
        }
        a = *(u8 **)(a + 4);
        if (a == 0) {
            return 0;
        }
        v = *(u8 **)(a + 0xC);
        if (v == 0) {
            return 0;
        }
        c = o[0x4C];
        do {
            if (v[0x4C] == c) {
                return (v[0x48] > 1) ? v : 0;
            }
            v = *(u8 **)(v + 8);
        } while (v != 0);
        goto ret0;
    }
    t = *(u16 *)(o + 0x36);
    if (t != 0) {
        return w + (t & 0xFFFF) * 0x5C + 0x24E0;
    }
ret0:
    return 0;
}

void init_td_data();
int SetTableData();
void set_TH_TD_data_1st();
int check_rowspan_sub();

int check_rowspan2(u8 *prev, u8 *o);

int check_rowspan(void);


/* copy the cell settings of a table cell record (TH/TD) to the new cell and count the use of the source */
// src: MH1 0x00605810
void set_TH_TD_data_1st(u8 *d, u8 *s) {
    u8 v;
    u8 v2;
    if (*(s8 *)(bsw + 0x186) == -0xA) {
        d[0x4C] = s[0x4C];
        d[0x4D] = s[0x4D];
        d[0x45] = s[0x45];
        *(u16 *)(d + 0x32) = *(u16 *)(s + 0x32);
        *(u16 *)(d + 0x30) = *(u16 *)(s + 0x30);
        d[0x50] = d[0x50] | bsw[0x18A];
        *(s32 *)(d + 0x54) = *(s32 *)(bsw + 0xF18);
        v = bsw[0xF16];
        if (v != 0) {
            d[0x4A] = v;
        } else {
            d[0x4A] = s[0x4A];
        }
        v2 = bsw[0xF17];
        if (v2 != 0) {
            d[0x4B] = v2;
        } else {
            d[0x4B] = s[0x4B];
        }
        d[0x44] = 0;
        *(u16 *)(d + 0x20) = *(u16 *)(bsw + 0xF10);
    }
    s[0x4C] = s[0x4C] + 1;
}

void set_align_data(u8 *arg0);

extern u8 INTCTYPE_MAP_006535E0[];

u8 *cut_spacer_string(u8 *s);

void *sceHTTPGetResponse();
void KanjiEuc2SjisEx();
void *memcpy(void *, const void *, unsigned int);

void http_test_06(u8 *arg0);

void CpInetInterfaceProblemEnable();
int sceHTTPParseURI();

void http_test_01(u8 *arg0);

extern s16 ParseCk_ret;
extern s32 ParseArg;
extern u8 ParseReq;
int parsetag();

s16 *BsParseCheck(int arg0);
