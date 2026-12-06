/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_cache.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define BrowserHist_CanForward BsRouteForwardCheck
#define BrowserHist_Commit bs_route_commit
#define BrowserHist_CurFlags bs_route_current_page_status
#define BrowserForm_Add func_0056E070
#define BrowserHist_Forward BsRouteForward
#define BrowserHist_Undo BsRequestCancelHtml
#define BrowserReq_Image func_0056E2A0
#define BrowserReq_Post func_0056DFE0
#define BrowserReq_TakeHttpResult txn_apply_reply_status
#define ImgCache_Free func_0056D8E0
#define ImgCache_Get bs_cache_request_image_core
#define ImgCache_MakeTexture decode_browser_resource_payload_with_cache_eviction_retry
#define PageCache_Free reset_browser_document_cache_node_and_zero_arena
#define PageCache_Get func_0056E340
#define Url_FileType url_ext_to_content_type
#define BrowserReq_Reload func_0056DE70
#define BrowserReq_CanReload BsRouteReloadCheck
#define BrowserTag_SetFlag bs_page_status_flag_set
#define BrowserTag_TestFlag bs_page_status_flag_get
#define HttpReq_Setup bs_request_set_task_core
#define NameCache_Find bs_cache_queue_check
#define NameCache_Oldest bs_cache_queue_get_last
#define NameCache_Take bs_cache_queue_get
#define NameList_DropBefore bs_route_queue_free_after
#define NameList_NextUsed bs_route_queue_back
#define NameList_Prev bs_route_queue_forward
#define NameList_ReuseLast bs_route_queue_add
#define NameList_Take bs_request_queue_add
#define Url_Compare BsUrlCompare_SS
#define Url_Copy BsUrlCopy_SS
#define Url_GetScheme BsUrlSchemeGet

#include "netwk_ver.h"
#include "mh2/common.h"
#include "mh2/net_mode.h"
#include "mh2/item.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/save.h"
#include "mh2/pad.h"
#include "mh2/lobby_vobj.h"
#include "mh2/lobby_state.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"
#include "mh2/render_state.h"

#include "mh2/browser.h"
#include "mh2/window.h"
#include "mh2/text.h"
#include "mh2/texture.h"
#include "mh2/mem_util.h"
#include "mh2/net_sockets.h"
#include "netwk_browser.h"

void *memset(void *dst, s32 c, u32 n);
void Url_Copy(char *dst, char *src);
void *memcpy(void *dst, void *src, u32 n);

/* match: static in this file, as in the game, so that their callers keep values in temporary registers across
 * the calls. */
static BrowserNode *NameList_Prev(BrowserNode *list, BrowserNode *node);
static BrowserNode *NameList_NextUsed(BrowserNode *list, BrowserNode *node);
static BrowserNodeFlags *BrowserHist_CurFlags(void);
static s32 BrowserTag_TestFlag(BrowserNodeFlags *tag, s32 flag);
static void BrowserTag_SetFlag(BrowserNodeFlags *tag, u8 bit, s32 on);

extern BrowserNode *D_0023C060;                 /* the history's current page */
extern u8 BcCurrentPage[];                      /* the last navigation: enum BrowserNav */
extern u8 D_0068AD20[];                         /* the load serial */
#define HIST_LIST ((BrowserNode *)D_0023C08C->unk4F588)
#define REQ_LIST ((BrowserNode *)D_0023C08C->unk4F694)

/*
 * Takes the first free node of a name list without moving it, copies the
 * URL name into it and marks it taken (BNODE_TAKEN). Returns the node, or NULL
 * when every node is in use. The request queue's makers (BrowserReq_Page,
 * BrowserReq_Post, BrowserReq_Image, the history moves) use it.
 */
// src: MH2 0x00722360
// src: MH1 0x005E5F90
BrowserNode *NameList_Take(BrowserNode *list, char *name) {
    BrowserNode *node;

    for (;;) {
        node = list->next;
        if (node == NULL) {
            return NULL;
        }
        list = node;
        if (node->status == BNODE_FREE) {
            break;
        }
    }
    Url_Copy(node->name, name);
    node->status = BNODE_TAKEN;
    return node;
}

void NameList_Release(BrowserNode *list, BrowserNode *node);

void BrowserReq_Free(BrowserReqNode *reqNode);

/*
 * Takes the last node of a name list (a free one, or else the oldest),
 * moves it to the front, copies the URL name into it and marks it taken.
 * Returns the node. BrowserHist_Commit uses it to add a page to the
 * history.
 */
typedef struct { u8 unk0[0x10C]; u8 unk10C; u8 unk10D; u8 unk10E[2]; s32 unk110; s32 unk114; u8 unk118[4]; s32 unk11C; s32 unk120; u8 unk124; u8 unk125; } NetBsRequest;
void bs_request_queue_free_node(void *, void *);

void reset_browser_request_slot_and_auxiliary_state(NetBsRequest *n) {
    bs_request_queue_free_node(D_0023C08C->unk4F694, n);
    n->unk10C = 0;
    n->unk10D = 0;
    n->unk110 = 0;
    n->unk114 = 0;
    n->unk11C = 0;
    n->unk120 = 0;
    n->unk125 = 0;
    n->unk124 = 0;
}

// src: MH2 0x007224B0
// src: MH1 0x005E60D0
BrowserNode *NameList_ReuseLast(BrowserNode *list, char *name) {
    BrowserNode *prev = NULL;
    BrowserNode *last = list;
    BrowserNode *nextNode;

    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            break;
        }
        prev = last;
        last = nextNode;
    }
    last->next = list->next;
    list->next = last;
    prev->next = NULL;
    Url_Copy(last->name, name);
    last->status = BNODE_TAKEN;
    return last;
}

/*
 * Returns the node before node in the list (in the history: the next
 * newer page), or node itself when it is the first. The node must be in
 * the list: the walk does not stop otherwise.
 */
// src: MH2 0x00722520
// src: MH1 0x005E6140
static BrowserNode *NameList_Prev(BrowserNode *list, BrowserNode *node) {
    if (list->next == node) {
        return node;
    }
    for (;;) {
        if (list->next == node) {
            return list;
        }
        list = list->next;
    }
}

/*
 * Returns the node after node when there is one and it is in use (in the
 * history: the next older page), else node itself.
 */
// src: MH2 0x00722560
// src: MH1 0x005E6180
static BrowserNode *NameList_NextUsed(BrowserNode *list, BrowserNode *node) {
    BrowserNode *nextNode = node->next;

    if (nextNode == NULL) {
        return node;
    }
    return nextNode->status ? nextNode : node;
}

/*
 * Frees the first node of a name list: moves it to the end of the chain
 * and clears its name, status and tag. Returns cur, or the new first node
 * when cur was the one freed. The empty test inside the walk compiles to
 * nothing; it stays because the game's code has it.
 */
// src: MH2 0x00722590
BrowserNode *NameList_DropFirst(BrowserNode *list, BrowserNode *cur) {
    BrowserNode *last = list;
    BrowserNode *nextNode;
    BrowserNode *first;

    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            if (list == NULL || list->next == NULL) {} /* an empty test the game's code also has: it compiles to nothing */
            break;
        }
        last = nextNode;
    }
    first = list->next;
    list->next = first->next;
    last->next = first;
    first->next = NULL;
    memset(first->name, 0, sizeof(first->name));
    first->status = BNODE_FREE;
    memset(&first->tag, 0, 2);
    if (cur == first) {
        cur = list->next;
    }
    return cur;
}

/* History moves and the nodes' tags. */

/*
 * Frees every node in front of cur (in the history: the pages newer than
 * cur, the forward history) with NameList_DropFirst, and returns cur. The
 * goto loop is the form whose code matches the game's.
 */
// src: MH2 0x00722640
// src: MH1 0x005E6260
BrowserNode *NameList_DropBefore(BrowserNode *list, BrowserNode *cur) {
loop:
    if (list->next != cur) {
        cur = NameList_DropFirst(list, cur);
        goto loop;
    }
    return cur;
}

void BrowserHist_Commit(BrowserNode *list, BrowserReqNode *reqNode, char *name);

/* Sets bit in a node's tag flags when on is non-zero, else clears it. */
// src: MH2 0x007227F0
// src: MH1 0x005E6380
static void BrowserTag_SetFlag(BrowserNodeFlags *tag, u8 bit, s32 on) {
    if (on) {
        tag->flags |= bit;
    } else {
        tag->flags &= ~bit;
    }
}

/*
 * Returns the tag's flags masked by flag (non-zero when one of those bits
 * is set).
 */
// src: MH2 0x00722830
// src: MH1 0x005E63C0
static s32 BrowserTag_TestFlag(BrowserNodeFlags *tag, s32 flag) {
    return tag->flags & (flag & 0xFFFF) & 0xFF;
}

s32 Url_Compare(char *a, char *b);

/*
 * Looks up a cache list (pages or images) for the node in use whose URL
 * matches name (Url_Compare) and moves it to the front, so that the front
 * is the most recently used. Returns the node, or NULL when none matches.
 */
// src: MH2 0x00722850
// src: MH1 0x005E63E0
BrowserNode *NameCache_Find(BrowserNode *list, char *name) {
    BrowserNode *node;
    BrowserNode *prev;
    BrowserNode *found;
    BrowserNode *foundPrev;
    BrowserNode *nextNode;

    node = list;
    found = NULL;
    foundPrev = NULL;
    for (;;) {
        nextNode = node->next;
        if (nextNode == NULL) {
            break;
        }
        prev = node;
        node = nextNode;
        if (nextNode->status == BNODE_FREE) {
            continue;
        }
        if (Url_Compare(nextNode->name, name) != 0) {
            continue;
        }
        found = nextNode;
        foundPrev = prev;
        break;
    }
    if (found != NULL) {
        if (found != list->next) {
            foundPrev->next = found->next;
            found->next = list->next;
            list->next = found;
        }
        return found;
    }
    return NULL;
}

/*
 * Returns the last node in use of a cache list (the least recently used),
 * or NULL when the list holds nothing. The page and image caches free it
 * to make room.
 */
// src: MH2 0x00722920
// src: MH1 0x005E64B0
BrowserNode *NameCache_Oldest(BrowserNode *list) {
    BrowserNode *oldest = NULL;

    if (list->next->status == BNODE_FREE) {
        return NULL;
    }
    for (;;) {
        list = list->next;
        if (list == NULL) {
            break;
        }
        if (list->status != BNODE_FREE) {
            oldest = list;
        }
    }
    return oldest;
}

/*
 * Frees a node of a cache list: moves it to the end of the chain and
 * clears its name, status and tag, as NameList_Release does for the other
 * lists. Does nothing when the node is not in the list.
 */
// src: MH2 0x00722960
void NameCache_Release(BrowserNode *list, BrowserNode *node) {
    BrowserNode *prev = NULL;
    BrowserNode *nextNode;

    for (;;) {
        nextNode = list->next;
        if (nextNode == NULL) {
            break;
        }
        if (nextNode == node) {
            prev = list;
        }
        list = nextNode;
    }
    if (prev != NULL) {
        if (node->next != NULL) {
            prev->next = node->next;
            list->next = node;
            node->next = NULL;
        }
        memset(node->name, 0, sizeof(node->name));
        node->status = BNODE_FREE;
        memset(&node->tag, 0, 2);
    }
}

/*
 * Takes the first free node of a cache list, moves it to the front, copies
 * the URL name into it and marks it taken (BNODE_TAKEN). Returns the node, or
 * NULL when every node is in use.
 */
// src: MH2 0x007229F0
// src: MH1 0x005E6580
BrowserNode *NameCache_Take(BrowserNode *list, char *name) {
    BrowserNode *node = list;
    BrowserNode *candidate;
    BrowserNode *prev;

    for (;;) {
        candidate = node->next;
        if (candidate == NULL) {
            return NULL;
        }
        prev = node;
        node = candidate;
        if (candidate->status == BNODE_FREE) {
            break;
        }
    }
    if (prev != list) {
        prev->next = candidate->next;
        candidate->next = list->next;
        list->next = candidate;
    }
    Url_Copy(candidate->name, name);
    candidate->status = BNODE_TAKEN;
    return candidate;
}

void BrowserCache_Init(void);

void BrowserCache_Shutdown(void);

/*
 * Moves the history for a request that has finished (or failed in a way that still counts): forward and back move
 * the current page one step, a reload gives it the request's new tag, and any other load drops the forward history
 * and adds name as the new current page with the request's tag. list is the history list.
 */
// src: MH2 BrowserHist_Commit
void BrowserHist_Commit(BrowserNode *list, BrowserReqNode *reqNode, char *name) {
    switch (reqNode->loadKind) {
    case BLOAD_FORWARD:
        D_0023C060 = NameList_Prev(list, D_0023C060);
        break;
    case BLOAD_BACK:
        D_0023C060 = NameList_NextUsed(list, D_0023C060);
        break;
    case BLOAD_RELOAD:
        D_0023C060->tag = reqNode->node.tag;
        break;
    default:
        D_0023C060 = NameList_DropBefore(list, D_0023C060);
        D_0023C060 = NameList_ReuseLast(list, name);
        D_0023C060->tag = reqNode->node.tag;
        break;
    }
}

/* Queues the load of the next newer page of the history, or a reload of the current one when there is none.
 * Returns the URL to load. */
// src: MH2 BrowserHist_Forward
char *BrowserHist_Forward(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = NameList_Prev(HIST_LIST, D_0023C060);
    reqNode = (BrowserReqNode *)NameList_Take(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    if (dest == D_0023C060) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = D_0023C060->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        reqNode->loadKind = BLOAD_FORWARD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = D_0023C060->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_FORWARD;
    }
    return dest->name;
}

/* 1 when the history has a page newer than the current one. */
// src: MH2 BrowserHist_CanForward
s32 BrowserHist_CanForward(void) {
    BrowserNode *cur = D_0023C060;

    return cur != NameList_Prev(HIST_LIST, cur);
}

/* Queues the load of the next older page of the history, or a reload of the current one when there is none.
 * Returns the URL to load. */
// src: MH2 BrowserHist_Back
char *BrowserHist_Back(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = NameList_NextUsed(HIST_LIST, D_0023C060);
    reqNode = (BrowserReqNode *)NameList_Take(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    if (dest == D_0023C060) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = D_0023C060->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        reqNode->loadKind = BLOAD_BACK;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = dest->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_BACK;
    }
    return dest->name;
}

/* 1 when the history has a page older than the current one. */
// src: MH2 BrowserHist_CanBack
s32 BrowserHist_CanBack(void) {
    BrowserNode *cur = D_0023C060;

    return cur != NameList_NextUsed(HIST_LIST, cur);
}

/* The current history page's tag. */
// src: MH1 0x005E6C60
static BrowserNodeFlags *BrowserHist_CurFlags(void) {
    return &D_0023C060->tag;
}

/* Queues a reload of the current history page with a new load serial and the page's flags. Returns its URL. */
// src: MH2 BrowserReq_Reload
char *BrowserReq_Reload(void) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)NameList_Take(REQ_LIST, D_0023C060->name);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_RELOAD;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = D_0023C060->name;
    reqNode->node.tag.serial = ++D_0068AD20[0];
    reqNode->node.tag.flags = BrowserHist_CurFlags()->flags;
    BcCurrentPage[0] = BNAV_RELOAD;
    return D_0023C060->name;
}

/*
 * Returns 0 when the current page came from a form post (BTAG_POSTED), as
 * a post is not sent again; else 1. It also tests tag flag 2 and drops the
 * answer, as the game's code does.
 */
void drain_used_browser_decoded_resource_cache_list(BrowserNode *);

typedef struct { BrowserNode node; s32 unk10C; s32 unk110; u32 unk114; s16 unk118; s16 unk11A; } NetImageNode;
void resource_release_low_high_handles(u32);

void *memset(void *, int, unsigned int);

void reset_browser_document_cache_node_and_zero_arena(u8 *n) {
    NameCache_Release((BrowserNode *)D_0023C08C->unk4F370, (BrowserNode *)n);
    memset(*(void **)(n + 0x10C), 0, 0x8000);
    *(s32 *)(n + 0x110) = 0;
}

void func_0056D8E0(BrowserNode *node) {
    NetImageNode *n = (NetImageNode *)node;

    NameCache_Release((BrowserNode *)D_0023C08C->unk4F47C, node);
    if (n->unk114 != 0) {
        resource_release_low_high_handles(n->unk114);
    }
    n->unk114 = 0;
    n->unk10C = 0;
    n->unk110 = 0;
    n->unk118 = 0;
    n->unk11A = 0;
}

void b_camera_reset__Fv(void) {
    drain_used_browser_decoded_resource_cache_list((BrowserNode *)D_0023C08C->unk4F47C);
}

// src: MH2 0x00723830
// src: MH1 0x005E6D00
s32 BrowserReq_CanReload(void) {
    if (BrowserTag_TestFlag(BrowserHist_CurFlags(), 1) != 0) {
        return 0;
    }
    BrowserTag_TestFlag(BrowserHist_CurFlags(), 2);
    return 1;
}

char *BrowserHist_CurUrl(void);

void BrowserReq_Page(char **url);

void BrowserReq_Post(char **url);

s32 strlen(const char *s);
char *strncpy(char *dst, const char *src, u32 n);

s32 BrowserForm_Add(char *name, char *value);

void BrowserForm_Clear(void);

void BrowserReq_Image(char **url);

BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag);

BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag);

void ImgCache_FreeAll(BrowserNode *list);

s32 Png_CreateTexture(u8 *data, s32 size, s32 mode, u16 *w, u16 *h);
s32 Bmp_CreateTexture(u8 *bmp, s32 mode, u16 *w, u16 *h);

s32 ImgCache_MakeTexture(BrowserImgNode *img);

void BrowserReq_TakeHttpResult(BrowserReqNode *reqNode);

/*
 * Fills an HttpReq for a request: the URL, the proxy mode and the two
 * proxy URLs, no-cache, the reply buffer and its size, the user names and
 * passwords, POST with the post data or GET, and whether to convert the
 * reply to Shift-JIS. The referer is kept only when it is an http:// or
 * https:// URL. The BrowserReq_Start* functions call it.
 */
void func_0056E280(void) {
    memset(D_0023C08C->unk4BF5C, 0, 0x1000);
}

void func_0056D8E0(BrowserNode *);

#ifdef VERSION_F2
void flCompact();
#endif
void drain_used_browser_decoded_resource_cache_list(BrowserNode *list) {
    BrowserNode *n = NameCache_Oldest(list);

    while (n != NULL) {
        func_0056D8E0(n);
        n = NameCache_Oldest(list);
    }
#ifdef VERSION_F2
    flCompact();
#endif
}

// src: MH2 0x00724310
// src: MH1 0x005E76A0
void HttpReq_Setup(HttpReq *http, char *targetUrl, s8 proxyMode, char *httpProxy, char *httpsProxy, s8 bypassCache, u8 *replyBuf, s32 replySize,
                   char *refererUrl, s32 userName, s32 password, s32 proxyUserName, s32 proxyPassword, s8 isPost, s32 postBody, s8 convertToSjis) {
    http->secure = 1;
    http->url = targetUrl;
    http->proxyFlags = proxyMode;
    http->proxyUrl = httpProxy;
    http->sslProxyUrl = httpsProxy;
    http->noCache = bypassCache;
    http->buf = (char *) replyBuf;
    http->bufSize = replySize;
    if (refererUrl == NULL) {
        http->referer = NULL;
    } else {
        switch ((u8)Url_GetScheme(refererUrl)) {
        case URL_HTTP:
        case URL_HTTPS:
            http->referer = refererUrl;
            break;
        case URL_FILE:
        case URL_MEMORY:
        case URL_LBS:
        default:
            http->referer = NULL;
            break;
        }
    }
    http->user = (char *) userName;
    http->pass = (char *) password;
    http->proxyUser = (char *) proxyUserName;
    http->proxyPass = (char *) proxyPassword;
    if (isPost != 0) {
        http->method = 2;
        http->postData = (char *) postBody;
    } else {
        http->method = 1;
        http->postData = NULL;
    }
    http->toSjis = convertToSjis;
    http->cancel = 0;
}

extern char gHttpProxy[];
extern char gHttpsProxy[];

void BrowserReq_StartPage(BrowserReqNode *reqNode);

void BrowserReq_StartImage(BrowserReqNode *reqNode);

void BrowserReq_StartDownload(BrowserReqNode *reqNode);

void BrowserReq_UpdateAll(void);

BrowserResult *BrowserReq_Poll(char **url);

void BrowserHist_Undo(void);

void BrowserReq_CancelAll(void);

void convert_shift_jis_style_string_to_euc_pairs_in_place(u8 *);
s32 percent_encode_every_nonzero_source_byte(char *, u8 *);
char *BsRouteCurrent(void);
s32 url_ext_to_content_type(char *);
#ifdef VERSION_F2
/* File 2's lists name these two */
#define func_005C5AD0 load_png_texture
#define func_005C6420 load_bmp_texture
#endif
s32 func_005C5AD0(s32, s32, s32, s16 *, s16 *);
s32 func_005C6420(s32, s32, s16 *, s16 *);

/* The history moves back to where it was before a page that failed to load. */
// src: MH2 BrowserHist_Undo
void BrowserHist_Undo(void) {
    switch (BcCurrentPage[0]) {
    case BNAV_NONE:
    case BNAV_RELOAD:
        break;
    case BNAV_PAGE:
    case BNAV_POST:
        D_0023C060 = NameList_NextUsed(HIST_LIST, D_0023C060);
        D_0023C060 = NameList_DropBefore(HIST_LIST, D_0023C060);
        break;
    case BNAV_FORWARD:
        D_0023C060 = NameList_NextUsed(HIST_LIST, D_0023C060);
        break;
    case BNAV_BACK:
        D_0023C060 = NameList_Prev(HIST_LIST, D_0023C060);
        break;
    }
}

/* Adds name=value to the form's query, converted to EUC unless the page came in Shift-JIS. Returns the query's
 * new length, or -1 when it does not fit. */
// src: MH2 BrowserForm_Add
s32 BrowserForm_Add(char *name, char *value) {
    char converted[256];
    s32 queryLen = strlen((char *)D_0023C08C->unk4BF5C);
    s32 nameLen = strlen(name);
    s32 valueLen = strlen(value);

    if (queryLen + nameLen + valueLen + 2 > 0xFFF) {
        return -1;
    }
    if ((u32)valueLen > 255 || (u32)nameLen >= 256) {
        return -1;
    }
    if (queryLen != 0) {
        D_0023C08C->unk4BF5C[queryLen] = '&';
        queryLen++;
    }
    if (BrowserTag_TestFlag(BrowserHist_CurFlags(), BTAG_SJIS) == 0) {
        memset(converted, 0, sizeof(converted));
        strncpy(converted, name, sizeof(converted));
        convert_shift_jis_style_string_to_euc_pairs_in_place((u8 *)converted);
        nameLen = strlen(converted);
        memcpy(D_0023C08C->unk4BF5C + queryLen, converted, nameLen);
        queryLen += nameLen;
        D_0023C08C->unk4BF5C[queryLen] = '=';
        queryLen++;
        memset(converted, 0, sizeof(converted));
        strncpy(converted, value, sizeof(converted));
        convert_shift_jis_style_string_to_euc_pairs_in_place((u8 *)converted);
        queryLen += percent_encode_every_nonzero_source_byte((char *)&D_0023C08C->unk4BF5C[queryLen], (u8 *)converted);
    } else {
        memcpy(D_0023C08C->unk4BF5C + queryLen, name, nameLen);
        queryLen += nameLen;
        D_0023C08C->unk4BF5C[queryLen] = '=';
        queryLen++;
        queryLen += percent_encode_every_nonzero_source_byte((char *)&D_0023C08C->unk4BF5C[queryLen], (u8 *)value);
    }
    return queryLen;
}

/* Queues the load of an image of the current page; it fails at once when the URL is of no known file type. */
// src: MH2 BrowserReq_Image
void BrowserReq_Image(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)NameList_Take(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_PAGE;
    reqNode->type = BREQ_IMAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag = *BrowserHist_CurFlags();
    if ((u8)Url_FileType(*url) == 0) {
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 2;
        reqNode->errStep = 0;
        return;
    }
}

/* Finds or makes the page cache node for url; NULL when a posted page is no longer cached on a history move or
 * a reload. */
// src: MH2 PageCache_Get
BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag) {
    BrowserPageNode *page;

    switch ((u8)Url_GetScheme(url)) {
    case 4:
        if (loadKind == BLOAD_PAGE) {
            loadKind = BLOAD_REFETCH;
        }
        break;
    }
    page = (BrowserPageNode *)NameCache_Find((BrowserNode *)D_0023C08C->unk4F370, url);
    switch (loadKind) {
    case BLOAD_FORWARD:
    case BLOAD_BACK:
        if (page == NULL && BrowserTag_TestFlag(reqTag, BTAG_POSTED)) {
            return NULL;
        }
    case BLOAD_PAGE:
        if (page != NULL) {
            page->node.status = BNODE_CACHED;
            return page;
        }
        goto make;
    case BLOAD_RELOAD:
        if (BrowserTag_TestFlag(reqTag, BTAG_POSTED)) {
            return NULL;
        }
    case 0:
    case BLOAD_REFETCH:
    case BLOAD_POST:
    default:
    make:
        if (page == NULL) {
            page = (BrowserPageNode *)NameCache_Take((BrowserNode *)D_0023C08C->unk4F370, url);
            if (page == NULL) {
                PageCache_Free((u8 *)NameCache_Oldest((BrowserNode *)D_0023C08C->unk4F370));
                page = (BrowserPageNode *)NameCache_Take((BrowserNode *)D_0023C08C->unk4F370, url);
            }
        }
        page->node.status = BNODE_LOADING;
        return page;
    }
}

/* Makes the texture of a loaded image, freeing older images while texture memory runs out. */
// src: MH2 ImgCache_MakeTexture
s32 ImgCache_MakeTexture(BrowserImgNode *img) {
    s32 texResult;
    BrowserNode *oldest;

retry:
    texResult = -3;
    switch ((u8)Url_FileType(img->node.name)) {
    case 2:
        texResult = func_005C5AD0((s32)img->data, img->size, BY_GAME(3, 4), (s16 *)&img->w, (s16 *)&img->h);
        break;
    case 3:
        texResult = func_005C6420((s32)img->data, BY_GAME(3, 4), (s16 *)&img->w, (s16 *)&img->h);
        break;
    }
    switch (texResult) {
    case -1:
        oldest = NameCache_Oldest((BrowserNode *)D_0023C08C->unk4F47C);
        if (oldest == NULL) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        if (oldest->tag.serial == BrowserHist_CurFlags()->serial) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        ImgCache_Free(oldest);
        goto retry;
    case -2:
    case -3:
        img->node.status = BNODE_FAILED;
        img->handles = 0;
        return 6;
    default:
        img->handles = texResult;
        return 0;
    }
}

/* The fields of Outbreak's HTTP request that the browser reads. */
typedef struct NetHttpReply {
    u8 unk0[0x10];
    char *buf;                  /* 0x10: the reply */
    u8 unk14[0x34 - 0x14];
    s8 toSjis;                  /* 0x34 */
    s8 cancel;                  /* 0x35 */
    u8 unk36[2];
    s32 len;                    /* 0x38 */
    s8 errStep;                 /* 0x3C */
    s8 err;                     /* 0x3D */
    s8 httpErr;                 /* 0x3E */
    s8 sjis;                    /* 0x3F */
    u8 unk40[0x68 - 0x40];
    s8 used;                    /* 0x68: 2 = finished */
} NetHttpReply;

/* Queues a form post with a new load serial and BTAG_POSTED, so that the page is not fetched again from the
 * history. */
// src: MH2 BrowserReq_Post
void BrowserReq_Post(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)NameList_Take(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_POST;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag.serial = D_0068AD20[0] += 1;
    reqNode->node.tag.flags = 0;
    BrowserTag_SetFlag(&reqNode->node.tag, BTAG_POSTED, 1);
    BcCurrentPage[0] = BNAV_POST;
}

/* Takes the outcome of a request's HTTP request once it has finished. */
// src: MH2 BrowserReq_TakeHttpResult
void BrowserReq_TakeHttpResult(BrowserReqNode *reqNode) {
    NetHttpReply *http = (NetHttpReply *)reqNode->req;

    if (http->used != 2) {
        return;
    }
    switch (http->err) {
    case 0:
        reqNode->node.status = BNODE_DONE;
        reqNode->buf = http->buf;
        reqNode->len = http->len;
        reqNode->result = 0;
        reqNode->errStep = http->errStep;
        if (http->toSjis != 0) {
            if (http->sjis != 0) {
                BrowserTag_SetFlag(&reqNode->node.tag, BTAG_SJIS, 1);
            } else {
                BrowserTag_SetFlag(&reqNode->node.tag, BTAG_SJIS, 0);
            }
        }
        if (http->httpErr != 0) {
            reqNode->errStep = 9;
        }
        break;
    case 4:
    case 5:
    case 6:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 4;
        reqNode->errStep = http->errStep;
        break;
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 16:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 2;
        reqNode->errStep = http->errStep;
        break;
    case 15:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 1;
        reqNode->errStep = http->errStep;
        break;
    case 17:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 7;
        reqNode->errStep = http->errStep;
        break;
    case 18:
        reqNode->node.status = BNODE_FAILED;
        reqNode->buf = http->buf;
        reqNode->result = 9;
        reqNode->errStep = http->errStep;
        break;
    case 19:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 10;
        reqNode->errStep = http->errStep;
        break;
    case 20:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 11;
        reqNode->errStep = http->errStep;
        break;
    }
}

/* Finds or makes the image cache node for name: a loaded image, or NULL while another request is loading it or
 * when a reload finds it from an older load. */
// src: MH2 ImgCache_Get
BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag) {
    BrowserNode *img;

    img = NameCache_Find((BrowserNode *)D_0023C08C->unk4F47C, name);
    if (img != NULL) {
        if (img->status == BNODE_DONE) {
            if (BcCurrentPage[0] == BNAV_RELOAD && img->tag.serial != reqTag->serial) {
                ImgCache_Free(img);
                return NULL;
            }
            img->status = BNODE_CACHED;
            return img;
        }
        return NULL;
    }
    if (img == NULL) {
        img = NameCache_Take((BrowserNode *)D_0023C08C->unk4F47C, name);
        if (img == NULL) {
            ImgCache_Free(NameCache_Oldest((BrowserNode *)D_0023C08C->unk4F47C));
            img = NameCache_Take((BrowserNode *)D_0023C08C->unk4F47C, name);
        }
    }
    img->status = BNODE_LOADING;
    return img;
}
