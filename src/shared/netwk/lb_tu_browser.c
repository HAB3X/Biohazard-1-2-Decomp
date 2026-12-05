/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_tu_browser.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define BcImageBuf D_0023C064
#define BcRoute_cur D_0023C060
#define BsProxyUseFlag D_0023C0B8
#define HttpTaskPull func_00712950

#include "mh1/lobby_f.h"
#include "netwk_browser.h"
extern BSNODE *BcRoute_cur;
extern BSNODE BcImage_head;
void BsUrlCopy_SS();
int BsUrlCompare_SS();
BSNODE *bs_route_queue_add();
BSNODE *bs_route_queue_free_after();
BSNODE *bs_cache_queue_get_last();
void bs_cache_queue_image_free_all();
void bs_request_queue_free_node();
void flReleaseTextureHandle_NOWAITDMA();
void flReleasePaletteHandle_NOWAITDMA();
void bs_cache_queue_free_node();
typedef struct PAIR2 { u8 a, b; } PAIR2;
extern BSNODE BcSource_head;
extern BSNODE BcRoute_head;
extern BSNODE BcRequest_head;
extern u8 BcCurrentPage[0x14];
extern u8 BsCachePost[0x1000];
BSNODE *bs_request_queue_add(BSNODE *head, char *url);
char *BsRouteCurrent();
int BsUrlFileExtensionGet();

void bs_request_queue_free_node(BSNODE *head, BSNODE *node);

void bs_request_cache_clear(BSNODE *arg0);

BSNODE *bs_route_queue_add(BSNODE *arg0, char *arg1);

BSNODE *bs_route_queue_free_reverse();

BSNODE *bs_route_queue_free_after(BSNODE *arg0, BSNODE *arg1);

void bs_route_commit(BSNODE *head, BSNODE *req, void *c);

s32 bs_page_status_flag_get(u8 *arg0, s32 arg1);

BSNODE *bs_cache_queue_check(BSNODE *head, char *url);

void bs_cache_queue_free_node(BSNODE *head, BSNODE *node);

BSNODE *bs_cache_queue_get(BSNODE *head, char *url);

void bs_source_cache_clear(BSNODE *arg0);

void bs_image_cache_clear(BSNODE *n);

typedef struct BCSRC {      /* html source cache node, 0x114 bytes */
    struct BCSRC *next;     /* 0x000 */
    char url[0x100];        /* 0x004 */
    s32 used;               /* 0x104 */
    u8 x108[4];             /* 0x108 page counter, status flags */
    u8 *buf;                /* 0x10C */
    s32 size;               /* 0x110 */
} BCSRC;
typedef struct BCIMG { struct BCIMG *next; u8 _pad04[0x118]; } BCIMG;
typedef struct BCRT { struct BCRT *next; u8 _pad04[0x108]; } BCRT;
extern BCSRC *BcSource;
extern BCIMG *BcImage;
extern BCRT *BcRoute;
extern BSNODE *BcRequest;
extern u8 *BcImageBuf[1];
extern BCSRC BsCacheSource[3];
extern BCIMG BsCacheImage[32];
extern BCRT BsCacheRoute[32];
extern BSNODE BsCacheRequest[20];
extern u8 BsCacheImageBuf[0x4000];
extern u8 BsCacheSourceBuf[0x18000];
void BsUrlBaseClear();
void BsRequestPostClear();
void BsCacheInitialize(void);

void BsCacheCleanup(void);

char *BsRouteForward(void);

int BsRouteForwardCheck(void);

char *BsRouteBack(void);

int BsRouteBackCheck(void);

char *BsRouteReload(void);

s32 BsRouteReloadCheck(void);

// src: MH1 0x005E6D60
char *BsRouteCurrent(void) {
    return BcRoute_cur->url;
}

void BsRequestHtmlGetCached(char **a);

void BsRequestHtmlPost(char **a);

u32 strlen();
char *strncpy();
void KanjiSjis2EucEx();
int BsUrlEncode();
int BsRequestPostAdd(char *name, char *val);

void BsRequestPostClear(void);
int BsRequestImage(char **a);

BSNODE *bs_cache_request_html_core(char *url, int mode, u8 *st);

BSNODE *bs_cache_request_image_core(char *url, int mode, u8 *st);

void bs_cache_queue_image_free_all(BSNODE *arg0);

typedef struct BCIMGN {
    struct BCIMGN *next;    /* 0x000 */
    char url[0x100];        /* 0x004 */
    s32 used;               /* 0x104 */
    u8 page;                /* 0x108 page counter of the page that loaded it */
    u8 _pad109[3];
    u8 *data;               /* 0x10C file data */
    s32 size;               /* 0x110 */
    s32 tex;                /* 0x114 texture | palette handle << 16 */
    u16 w, h;               /* 0x118 */
} BCIMGN;
int flCreateTextureFromPNG_mem_err();
int flCreateTextureFromBMP_mem_err();
int bs_cache_request_create_texture(BCIMGN *n);

typedef struct BSTASK {
    u8 x00;         /* 0x00 1 = set */
    u8 x01;
    u8 x02;
    u8 _pad03;
    char *x04;      /* 0x04 url */
    char *x08;      /* 0x08 proxy */
    char *x0C;      /* 0x0C proxy (https) */
    u8 *x10;        /* 0x10 receive buffer */
    s32 x14;
    char *url;      /* 0x18 only for http / https urls (scheme 2, 3) */
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 x2C;         /* 0x2C 2 = post */
    u8 _pad2D[3];
    u8 *x30;        /* 0x30 post data */
    s8 x34;
    s8 x35;
    u8 _pad36[2];
    s32 size;       /* 0x38 bytes received */
    s8 result;      /* 0x3C */
    s8 err;         /* 0x3D error kind (0 = done) */
    s8 x3E;
    s8 x3F;
    u8 _pad40[6];
    s8 buf;         /* 0x46 image buffer index */
    u8 _pad47[0x1D];
    void (*proc)(struct BSTASK *);  /* 0x64 */
    s8 state;       /* 0x68 2 = finished */
} BSTASK;
extern s8 BsProxyUseFlag;
extern char BsProxyUrlstr[];
extern char BsProxyUrlstr_S[];
BSTASK *HttpTaskPull(void);

typedef struct BSREQ {
    struct BSREQ *next;     /* 0x000 */
    char url[0x100];        /* 0x004 */
    s32 used;               /* 0x104 */
    u8 x108[4];             /* 0x108 page counter, status flags */
    s8 x10C;                /* 0x10C request kind */
    s8 x10D;                /* 0x10D 1 = html, 2 = image */
    u8 _pad10E[2];
    char *x110;             /* 0x110 */
    u32 cache;              /* 0x114 cache node */
    BSTASK *task;           /* 0x118 */
    u8 *data;               /* 0x11C */
    s32 size;               /* 0x120 */
    s8 x124, x125;          /* 0x124 error kind, result */
} BSREQ;
void bs_request_check_task_http(BSREQ *r);

void bs_request_set_task_core(BSTASK *t, char *a, s8 b, char *c, char *d, s8 e, u8 *f, s32 g, char *url, s32 h, s32 i,
                              s32 j, s32 k, s8 post, u8 *l, s8 m);

void bs_request_set_task_html(BSNODE *r);

BSNODE *bs_request_queue_add(BSNODE *, char *);
extern u8 D_0068AD20[];
extern u8 BcCurrentPage[];

void func_0056DF60(void **req) {
    u8 *n = (u8 *)bs_request_queue_add((BSNODE *)((u8 *)D_0023C08C + 0x4F694), req[0]);

    *(s32 *)(n + 0x104) = 4;
    n[0x10C] = 1;
    n[0x10D] = 1;
    *(char **)(n + 0x110) = BsRouteCurrent();
    n[0x108] = ++D_0068AD20[0];
    n[0x109] = 0;
    BcCurrentPage[0] = 1;
}

BSNODE *func_0056E340(char *, s32, u8 *);

/* Starts a queued page request: resolves its URL against the current page, takes the page cache node and, unless
 * it is cached already, an HTTP request to fill it. */
// src: MH2 BrowserReq_StartPage
void func_0056E9D0(BSREQ *r) {
    char url[0x100];
    BSNODE *c;
    BSTASK *t;

    BsUrlCopy_SS(url, r->url);
    if (BsUrlParse(BsRouteCurrent(), url) == 0) {
        r->used = 6;
        r->x124 = 2;
        r->x125 = 0;
        r->cache = 0;
        return;
    }
    c = func_0056E340(url, r->x10C, r->x108);
    if (c == 0) {
        r->used = 6;
        r->x124 = 8;
        r->x125 = 0;
        return;
    }
    r->cache = (u32)c;
    switch (c->used) {
    case 2:
        r->used = 5;
        r->task = 0;
        break;
    case 3:
        r->used = 3;
        t = HttpTaskPull();
        r->task = t;
        bs_request_set_task_core(t, c->url, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S, r->x10C == 6 || r->x10C == 2,
                                 *(u8 **)((u8 *)c + 0x10C), 0x8000, r->x110, 0, 0, 0, 0, r->x10C == 3, (u8 *)D_0023C08C + 0x4BF5C, 1);
        break;
    case 6:
        break;
    }
}

/* original bytes: build/raw/bs_request_set_task_image.inc (config/c_rawfuncs.txt) */
// src: MH1 0x005E7940
void bs_request_set_task_image(BSNODE *r) {
    char url[0x100];
    BSNODE *c;
    BSTASK *t;

    BsUrlCopy_SS(url, r->url);
    if (BsUrlParse(BsRouteCurrent(), url) == 0) {
        r->used = 6;
        r->x124 = 2;
        r->x125 = 0;
        r->tex = 0;
        return;
    }
    c = bs_cache_request_image_core(url, r->x10C, &r->x108);
    if (c == 0) {
        return;
    }
    r->tex = (u32)c;
    switch (c->used) {
    case 2:
        r->used = 5;
        *(BSTASK **)&r->x118 = 0;
        break;
    case 3:
        r->used = 3;
        t = HttpTaskPull();
        *(BSTASK **)&r->x118 = t;
        bs_request_set_task_core(t, c->url, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S, BcCurrentPage[0] == 5,
                                 BcImageBuf[t->buf], 0x4000, r->x110, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 6:
        break;
    }
}

int HttpTaskPullCheck(void);
void BsRequestTask(void);

typedef struct BCPAGE {
    u8 x00;
    u8 _pad01[3];
    void *data;             /* 0x04 html source, image texture handle or error text */
    s8 err;                 /* 0x08 */
    s8 result;              /* 0x09 */
    s16 w;                  /* 0x0A */
    s16 h;                  /* 0x0C */
} BCPAGE;
#define CURPAGE ((BCPAGE *)BcCurrentPage)
extern char BsCacheSourceError[0x200];
extern char BsCacheTmpUrlstr[];
void HttpTaskPush(BSTASK *t);
char *BsStrtblGet(int kind, int idx);
void CpInetHttpResolvCacheInitialize(void);
void **BsRequestCheck(char **purl);

void BsRequestCancelHtml(void);

void BsRequestCancelAll(void);

extern char *bs_strtbl_html[];
extern char *bs_strtbl_toolmenu[];
extern char *bs_strtbl_titlebar[2];
extern char *bs_strtbl_mmbb_dialog[];
extern char *bs_strtbl_mmbb_ng_msg[];
extern char *bs_strtbl_cap_dialog[];
extern char *bs_strtbl_err_dialog[2];

void txn_apply_reply_status();
s32 func_007129E0(void);
void func_0056E9D0();
void bs_request_set_task_image(BSNODE *r);

/* Steps the browser's request queue until its head. */
void func_0056EC80(void) {
    NetBsReq *r = (NetBsReq *)((u8 *)D_0023C08C + 0x4F694);

    for (;;) {
        r = r->next;
        if (r == 0 || r->state == 0) {
            break;
        }
        switch (r->state) {
        case 3:
            r->unk118->unk64(r->unk118);
            txn_apply_reply_status(r);
            if (r->state != 3) {
                return;
            }
            break;
        case 4:
            if (func_007129E0() != 0) {
                switch (r->unk10D) {
                case 1:
                    func_0056E9D0(r);
                    break;
                case 2:
                    bs_request_set_task_image((BSNODE *)r);
                    break;
                }
            }
            break;
        }
    }
}

/* Cancels what is waiting in the request queue: requests in state 3 are told to stop, those in 4 or 5 are dropped. */
void BsRequestCancelAll(void) {
    NetBsReq *r = (NetBsReq *)((u8 *)D_0023C08C + 0x4F694);

    for (;;) {
        r = r->next;
        if (r == 0 || r->state == 0) {
            break;
        }
        switch (r->state) {
        case 6:
            break;
        case 5:
        case 4:
            r->state = 6;
            r->unk124 = 7;
            r->unk125 = 0;
            break;
        case 3:
            r->unk118->unk35 = 1;
            break;
        }
    }
}
