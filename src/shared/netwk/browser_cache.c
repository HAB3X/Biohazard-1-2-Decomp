/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_cache.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define BrowserHist_CurFlags bs_route_current_page_status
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

void func_0056D330(NetBsRequest *n) {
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
BrowserNode *NameList_Prev(BrowserNode *list, BrowserNode *node) {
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
BrowserNode *NameList_NextUsed(BrowserNode *list, BrowserNode *node) {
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
void BrowserTag_SetFlag(BrowserNodeFlags *tag, u8 bit, s32 on) {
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
s32 BrowserTag_TestFlag(BrowserNodeFlags *tag, s32 flag) {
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

void PageCache_Free(BrowserPageNode *page);

void ImgCache_Free(BrowserImgNode *img);

void BrowserCache_Init(void);

void BrowserCache_Shutdown(void);

char *BrowserHist_Forward(void);

s32 BrowserHist_CanForward(void);

char *BrowserHist_Back(void);

s32 BrowserHist_CanBack(void);

BrowserNodeFlags *BrowserHist_CurFlags(void);

char *BrowserReq_Reload(void);

/*
 * Returns 0 when the current page came from a form post (BTAG_POSTED), as
 * a post is not sent again; else 1. It also tests tag flag 2 and drops the
 * answer, as the game's code does.
 */
void func_0056E5B0(BrowserNode *);

typedef struct { BrowserNode node; s32 unk10C; s32 unk110; u32 unk114; s16 unk118; s16 unk11A; } NetImageNode;
void resource_release_low_high_handles(u32);

void *memset(void *, int, unsigned int);

void func_0056D890(u8 *n) {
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
    func_0056E5B0((BrowserNode *)D_0023C08C->unk4F47C);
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

void func_0056E5B0(BrowserNode *list) {
    BrowserNode *n = NameCache_Oldest(list);

    while (n != NULL) {
        func_0056D8E0(n);
        n = NameCache_Oldest(list);
    }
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
