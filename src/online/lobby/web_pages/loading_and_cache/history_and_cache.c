/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > history_and_cache.c */
/* NETWK.BIN: the lobby web browser's lists of pages. The browser keeps four lists, each a chain of entries ("nodes")
   where each node holds one web address (URL) and points to the next node:
     - the history: the pages visited, newest first, with the page shown now (BcRoute_cur) somewhere in it. Back moves
       to an older page, forward to a newer one.
     - the request queue: the pages and pictures waiting to be fetched from the server.
     - the page cache and the picture cache: copies of pages and pictures already fetched, so they need not be fetched
       again. The most recently used is at the front; when a cache is full, the one at the back is dropped.
   A node's tag holds a load number (each new page gets the next one) and its marks: posted (the page answered a form
   the player sent, so it is never fetched again by itself), and Shift-JIS (the page's Japanese text came in that form).
   A form is the boxes and buttons on a page the player fills in and sends.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_cache.c. Two functions still listed by
   address keep plain names through the #defines below.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "netwk_ver.h"
#include "capcom/common_9.h"
#include "capcom/nethttp.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_starting_up_decls.h"
#include "web_pages_loading_and_cache_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "open_source_newlib_decls.h"
#include "history_and_cache_decls.h"


void bs_request_queue_free_node(void *list, void *node);
void ImgCache_FreeUsed(BrowserNode *list);

/* Code note: these helpers are private to this file (static), as in the game, so their callers rebuild the
 * original. */
static BrowserNode *bs_route_queue_forward(BrowserNode *list, BrowserNode *node);
static BrowserNode *bs_route_queue_back(BrowserNode *list, BrowserNode *node);
static BrowserNodeFlags *bs_route_current_page_status(void);
static s32 bs_page_status_flag_get(BrowserNodeFlags *tag, s32 flag);
static void bs_page_status_flag_set(BrowserNodeFlags *tag, u8 bit, s32 on);

#define HIST_LIST ((BrowserNode *)gBrowserWork->histList)
#define REQ_LIST ((BrowserNode *)gBrowserWork->reqList)

/* Takes the first free node of a list without moving it, writes the address name into it and marks it taken
   (BNODE_TAKEN). Returns the node, or NULL when every node is in use. The request makers (BrowserReq_Page,
   BrowserReq_Post, BrowserReq_Image, the history moves) use it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722360
// src: MH1 0x005E5F90
BrowserNode *bs_request_queue_add(BrowserNode *list, char *name) {
    BrowserNode *node;

    /* Walk the chain to the first free node; NULL when the chain ends first. */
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
    BsUrlCopy_SS(node->name, name);
    node->status = BNODE_TAKEN;
    return node;
}

/* Takes a finished request off the queue and empties it for the next one.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void reset_browser_request_slot(BrowserReqNode *reqNode) {
    bs_request_queue_free_node(gBrowserWork->reqList, reqNode);
    reqNode->loadKind = 0;
    reqNode->type = 0;
    reqNode->referer = NULL;
    reqNode->cacheNode = 0;
    reqNode->buf = NULL;
    reqNode->len = 0;
    reqNode->errStep = 0;
    reqNode->result = 0;
}

/* Takes the last node of a list (a free one, or else the oldest page), moves it to the front, writes the address name
   into it and marks it taken. Returns the node. bs_route_commit uses it to add a page to the history.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007224B0
// src: MH1 0x005E60D0
BrowserNode *bs_route_queue_add(BrowserNode *list, char *name) {
    BrowserNode *prev = NULL;
    BrowserNode *last = list;
    BrowserNode *nextNode;

    /* Walk to the last node, keeping the one before it. */
    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            break;
        }
        prev = last;
        last = nextNode;
    }
    /* Unhook it from the end and put it at the front. */
    last->next = list->next;
    list->next = last;
    prev->next = NULL;
    BsUrlCopy_SS(last->name, name);
    last->status = BNODE_TAKEN;
    return last;
}

/* Returns the node in front of node in the list (in the history: the next newer page), or node itself when it is the
   first. The node must be in the list: the walk does not stop otherwise.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722520
// src: MH1 0x005E6140
static BrowserNode *bs_route_queue_forward(BrowserNode *list, BrowserNode *node) {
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

/* Returns the node after node when there is one and it is in use (in the history: the next older page), else node
   itself.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722560
// src: MH1 0x005E6180
static BrowserNode *bs_route_queue_back(BrowserNode *list, BrowserNode *node) {
    BrowserNode *nextNode = node->next;

    if (nextNode == NULL) {
        return node;
    }
    return nextNode->status ? nextNode : node;
}

/* Frees the first node of a list: moves it to the end of the chain and clears its name, its status and its tag. Returns
   cur, or the new first node when cur was the one freed.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722590
BrowserNode *NameList_DropFirst(BrowserNode *list, BrowserNode *cur) {
    BrowserNode *last = list;
    BrowserNode *nextNode;
    BrowserNode *first;

    /* Walk to the last node. */
    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            /* An empty test: what is left of a check, in Capcom's code, that the list has two names (the check's
               message was left out of the released game). Code note: kept so the code rebuilds the original. */
            if (list == NULL || list->next == NULL) {
            }
            break;
        }
        last = nextNode;
    }
    /* Move the first node to the end and empty it. */
    first = list->next;
    list->next = first->next;
    last->next = first;
    first->next = NULL;
    memset(first->name, 0, sizeof(first->name));
    first->status = BNODE_FREE;
    memset(&first->tag, 0, 2);
    /* The node the caller held was freed: give back the new first one. */
    if (cur == first) {
        cur = list->next;
    }
    return cur;
}

/* History moves and the nodes' tags. */

/* Frees every node in front of cur (in the history: the pages newer than cur, the forward history), and returns cur.
   The browser does this when the player opens a new page from an older one.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Code note: the loop is written with a jump back to its start (goto), the form that rebuilds the original.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722640
// src: MH1 0x005E6260
BrowserNode *bs_route_queue_free_after(BrowserNode *list, BrowserNode *cur) {
loop:
    if (list->next != cur) {
        cur = NameList_DropFirst(list, cur);
        goto loop;
    }
    return cur;
}

void bs_route_commit(BrowserNode *list, BrowserReqNode *reqNode, char *name);

/* Turns one yes/no mark (bit: the mark's value, such as BTAG_POSTED or BTAG_SJIS) in a node's tag on when on is not
   0, else off. The tag keeps several such marks in one number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007227F0
// src: MH1 0x005E6380
static void bs_page_status_flag_set(BrowserNodeFlags *tag, u8 bit, s32 on) {
    if (on) {
        tag->flags |= bit;
    } else {
        tag->flags &= ~bit;
    }
}

/* Answers whether one of the marks in flag is on in the tag (not 0 when it is, 0 when none is).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722830
// src: MH1 0x005E63C0
static s32 bs_page_status_flag_get(BrowserNodeFlags *tag, s32 flag) {
    return tag->flags & (flag & 0xFFFF) & 0xFF;
}


/* Looks in a cache (pages or pictures) for the node in use with the address name, and moves it to the front, so the
   front is always the most recently used. Returns the node, or NULL when the cache does not have it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722850
// src: MH1 0x005E63E0
BrowserNode *bs_cache_queue_check(BrowserNode *list, char *name) {
    BrowserNode *node;
    BrowserNode *prev;
    BrowserNode *found;
    BrowserNode *foundPrev;
    BrowserNode *nextNode;

    node = list;
    found = NULL;
    foundPrev = NULL;
    /* Walk the chain, skipping free nodes, until one has the same address. */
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
        if (BsUrlCompare_SS(nextNode->name, name) != 0) {
            continue;
        }
        found = nextNode;
        foundPrev = prev;
        break;
    }
    /* Found: move it to the front (unless it is there already). */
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

/* Returns the last node in use of a cache (the least recently used), or NULL when the cache holds nothing. The page and
   picture caches free it to make room.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722920
// src: MH1 0x005E64B0
BrowserNode *bs_cache_queue_get_last(BrowserNode *list) {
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

/* Frees a node of a cache: moves it to the end of the chain and clears its name, its status and its tag. Does nothing
   when the node is not in the cache.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00722960
void NameCache_Release(BrowserNode *list, BrowserNode *node) {
    BrowserNode *prev = NULL;
    BrowserNode *nextNode;

    /* Walk to the end, noting the node before the one to free. */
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
    /* Found: move it to the end (when it is not there already) and empty it. */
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

/* Takes the first free node of a cache, moves it to the front, writes the address name into it and marks it taken
   (BNODE_TAKEN). Returns the node, or NULL when every node is in use.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007229F0
// src: MH1 0x005E6580
BrowserNode *bs_cache_queue_get(BrowserNode *list, char *name) {
    BrowserNode *node = list;
    BrowserNode *candidate;
    BrowserNode *prev;

    /* Walk to the first free node; NULL when there is none. */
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
    /* Move it to the front (unless it is there already), then fill it in. */
    if (prev != list) {
        prev->next = candidate->next;
        candidate->next = list->next;
        list->next = candidate;
    }
    BsUrlCopy_SS(candidate->name, name);
    candidate->status = BNODE_TAKEN;
    return candidate;
}

/* Moves the history once a page has loaded (or failed in a way that still counts): forward and back move the page shown
   one step; a reload gives it the request's new tag; any other load drops the forward history and adds name as the new
   page shown, with the request's tag. In: list, the history.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 bs_route_commit
void bs_route_commit(BrowserNode *list, BrowserReqNode *reqNode, char *name) {
    switch (reqNode->loadKind) {
    case BLOAD_FORWARD:
        BcRoute_cur = bs_route_queue_forward(list, BcRoute_cur);
        break;
    case BLOAD_BACK:
        BcRoute_cur = bs_route_queue_back(list, BcRoute_cur);
        break;
    case BLOAD_RELOAD:
        BcRoute_cur->tag = reqNode->node.tag;
        break;
    default:
        BcRoute_cur = bs_route_queue_free_after(list, BcRoute_cur);
        BcRoute_cur = bs_route_queue_add(list, name);
        BcRoute_cur->tag = reqNode->node.tag;
        break;
    }
}

/* BsRouteForward: Bs stands for lobby web browser.
   Queues the load of the next newer page of the history (the browser's forward button), or a reload of the page shown
   when there is none. Returns the address to load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BsRouteForward
char *BsRouteForward(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = bs_route_queue_forward(HIST_LIST, BcRoute_cur);
    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    /* No newer page: reload this one. */
    if (dest == BcRoute_cur) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        /* Else load the newer page, with the page shown as the one the player came from. */
        reqNode->loadKind = BLOAD_FORWARD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_FORWARD;
    }
    return dest->name;
}

/* BsRouteForwardCheck: Bs stands for lobby web browser.
   Answers 1 when the history has a page newer than the one shown (forward can be used), 0 when it does not.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BsRouteForwardCheck
s32 BsRouteForwardCheck(void) {
    BrowserNode *cur = BcRoute_cur;

    return cur != bs_route_queue_forward(HIST_LIST, cur);
}

/* Queues the load of the next older page of the history (the browser's back button), or a reload of the page shown when
   there is none. Returns the address to load. Unlike the forward move, the older page is sent as its own "came from"
   page (the referer the server is told), not the page shown now.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserHist_Back
char *BrowserHist_Back(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = bs_route_queue_back(HIST_LIST, BcRoute_cur);
    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    /* No older page: reload this one. */
    if (dest == BcRoute_cur) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        /* Else load the older page. */
        reqNode->loadKind = BLOAD_BACK;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = dest->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_BACK;
    }
    return dest->name;
}

/* Answers 1 when the history has a page older than the one shown (back can be used), 0 when it does not.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserHist_CanBack
s32 BrowserHist_CanBack(void) {
    BrowserNode *cur = BcRoute_cur;

    return cur != bs_route_queue_back(HIST_LIST, cur);
}

/* Returns the tag of the page shown.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E6C60
static BrowserNodeFlags *bs_route_current_page_status(void) {
    return &BcRoute_cur->tag;
}

/* BrowserReq_Reload: Req stands for request.
   Queues a reload of the page shown, with the next load number and the page's marks. Returns its address.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserReq_Reload
char *BrowserReq_Reload(void) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, BcRoute_cur->name);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_RELOAD;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = BcRoute_cur->name;
    reqNode->node.tag.serial = ++gPageLoadSerial[0];
    reqNode->node.tag.flags = bs_route_current_page_status()->flags;
    BcCurrentPage[0] = BNAV_RELOAD;
    return BcRoute_cur->name;
}

/* Frees a node of the page cache and clears its page (32,768 bytes, 32 KB).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageCache_Free(BrowserPageNode *page) {
    NameCache_Release((BrowserNode *)gBrowserWork->pageList, &page->node);
    memset(page->buf, 0, 0x8000);
    page->size = 0;
}

/* Frees a node of the picture cache and the picture made from it (its texture: the picture as the graphics chip draws
   it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ImgCache_Free(BrowserNode *node) {
    BrowserImgNode *img = (BrowserImgNode *)node;

    NameCache_Release((BrowserNode *)gBrowserWork->imgList, node);
    if (img->handles != 0) {
        resource_release_low_high_handles(img->handles);
    }
    img->handles = 0;
    img->data = NULL;
    img->size = 0;
    img->w = 0;
    img->h = 0;
}

/* Frees every picture of the cache.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ImgCache_Clear(void) {
    ImgCache_FreeUsed((BrowserNode *)gBrowserWork->imgList);
}

/* BsRouteReloadCheck: Bs stands for lobby web browser.
   Answers 0 when the page shown came from a form the player sent (posted), since a form is not sent again; else 1. It
   also tests mark 2 and drops the answer, as the game's code does.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00723830
// src: MH1 0x005E6D00
s32 BsRouteReloadCheck(void) {
    if (bs_page_status_flag_get(bs_route_current_page_status(), 1) != 0) {
        return 0;
    }
    bs_page_status_flag_get(bs_route_current_page_status(), 2);
    return 1;
}


s32 BrowserForm_Add(char *name, char *value);


BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag);

BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag);

s32 ImgCache_MakeTexture(BrowserImgNode *img);


/* Empties the form's text to send (its name=value list).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void clear_form_query(void) {
    memset(gBrowserWork->formData, 0, sizeof(gBrowserWork->formData));
}

/* Frees every picture in a picture cache, the least recently used first. File 2 then packs the free memory together.
   Name: worked out from what it does.

   How the games differ: only File 2 packs the free memory together afterwards (flCompact).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void ImgCache_FreeUsed(BrowserNode *list) {
    BrowserNode *n = bs_cache_queue_get_last(list);

    while (n != NULL) {
        ImgCache_Free(n);
        n = bs_cache_queue_get_last(list);
    }
#ifdef VERSION_F2
    flCompact();
#endif
}

/* Fills in the request the HTTP code sends to the server for a page or a picture (HTTP is how web pages are fetched):
   the address, the proxy settings and the two proxy addresses (a proxy is a server that fetches pages for the PS2),
   no-cache, where the answer goes and its size, the names and passwords, whether it sends a form (POST) or only asks
   (GET), and whether to turn the answer's text into Shift-JIS. The page the player came from (referer) is passed only
   when it is an http:// or https:// address. start_page_request (a page) and bs_request_set_task_image call it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00724310
// src: MH1 0x005E76A0
void bs_request_set_task_core(HttpReq *http, char *targetUrl, s8 proxyMode, char *httpProxy, char *httpsProxy,
                              s8 bypassCache, u8 *replyBuf, s32 replySize, char *refererUrl, s32 userName,
                              s32 password, s32 proxyUserName, s32 proxyPassword, s8 isPost, s32 postBody,
                              s8 convertToSjis) {
    http->secure = 1;
    http->url = targetUrl;
    http->proxyFlags = proxyMode;
    http->proxyUrl = httpProxy;
    http->sslProxyUrl = httpsProxy;
    http->noCache = bypassCache;
    http->buf = (char *) replyBuf;
    http->bufSize = replySize;
    /* Pass the page the player came from only for web addresses. */
    if (refererUrl == NULL) {
        http->referer = NULL;
    } else {
        switch ((u8)BsUrlSchemeGet(refererUrl)) {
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
    /* The names and passwords for the site and the proxy. */
    http->user = (char *) userName;
    http->pass = (char *) password;
    http->proxyUser = (char *) proxyUserName;
    http->proxyPass = (char *) proxyPassword;
    /* Sending a form (method 2, with its text) or only asking (method 1). */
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



/* BsRequestCancelHtml: Bs stands for lobby web browser.
   Puts the history back where it was before a page that failed to load.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BsRequestCancelHtml
void BsRequestCancelHtml(void) {
    switch (BcCurrentPage[0]) {
    case BNAV_NONE:
    case BNAV_RELOAD:
        break;
    /* A new page or a form was added: step back and drop it. */
    case BNAV_PAGE:
    case BNAV_POST:
        BcRoute_cur = bs_route_queue_back(HIST_LIST, BcRoute_cur);
        BcRoute_cur = bs_route_queue_free_after(HIST_LIST, BcRoute_cur);
        break;
    case BNAV_FORWARD:
        /* Forward or back: step the other way. */
        BcRoute_cur = bs_route_queue_back(HIST_LIST, BcRoute_cur);
        break;
    case BNAV_BACK:
        BcRoute_cur = bs_route_queue_forward(HIST_LIST, BcRoute_cur);
        break;
    }
}

/* Adds name=value to the form's text to send, with an & between entries. The text is turned into EUC (the Japanese text
   form servers use) unless the page came in Shift-JIS, and the value is written the way addresses need it (percent
   encoding: "%" and a number for each other letter). Returns the text's new length, or -1 when it does not fit (4,095
   letters in all, 255 for the name or the value).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserForm_Add
s32 BrowserForm_Add(char *name, char *value) {
    char converted[256];
    s32 queryLen = strlen((char *)gBrowserWork->formData);
    s32 nameLen = strlen(name);
    s32 valueLen = strlen(value);

    /* Too long: refuse. */
    if (queryLen + nameLen + valueLen + 2 > 0xFFF) {
        return -1;
    }
    if ((u32)valueLen > 255 || (u32)nameLen >= 256) {
        return -1;
    }
    /* An & before every entry but the first. */
    if (queryLen != 0) {
        gBrowserWork->formData[queryLen] = '&';
        queryLen++;
    }
    /* The page is not in Shift-JIS: turn the name and the value into EUC first. */
    if (bs_page_status_flag_get(bs_route_current_page_status(), BTAG_SJIS) == 0) {
        memset(converted, 0, sizeof(converted));
        strncpy(converted, name, sizeof(converted));
        sjis_string_to_euc_in_place((u8 *)converted);
        nameLen = strlen(converted);
        memcpy(gBrowserWork->formData + queryLen, converted, nameLen);
        queryLen += nameLen;
        gBrowserWork->formData[queryLen] = '=';
        queryLen++;
        memset(converted, 0, sizeof(converted));
        strncpy(converted, value, sizeof(converted));
        sjis_string_to_euc_in_place((u8 *)converted);
        queryLen += percent_encode_text((char *)&gBrowserWork->formData[queryLen], (u8 *)converted);
    } else {
        /* Shift-JIS page: add them as they are. */
        memcpy(gBrowserWork->formData + queryLen, name, nameLen);
        queryLen += nameLen;
        gBrowserWork->formData[queryLen] = '=';
        queryLen++;
        queryLen += percent_encode_text((char *)&gBrowserWork->formData[queryLen], (u8 *)value);
    }
    return queryLen;
}

/* BrowserReq_Image: Req stands for request.
   Queues the load of a picture of the page shown. The request fails at once when the address does not end in a file
   type the browser knows (any known type passes, a page's ".htm" too, not only picture types).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserReq_Image
void BrowserReq_Image(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_PAGE;
    reqNode->type = BREQ_IMAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag = *bs_route_current_page_status();
    if ((u8)Url_ExtToContentType(*url) == 0) {
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 2;
        reqNode->errStep = 0;
        return;
    }
}

/* Finds or makes the page cache node for url. Returns NULL when a posted page is no longer cached and the player moved
   through the history or reloaded (a form is not sent again).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 PageCache_Get
BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag) {
    BrowserPageNode *page;

    /* A memory:// page (one held in memory) is always made again, never taken from the cache. */
    switch ((u8)BsUrlSchemeGet(url)) {
    case 4:
        if (loadKind == BLOAD_PAGE) {
            loadKind = BLOAD_REFETCH;
        }
        break;
    }
    page = (BrowserPageNode *)bs_cache_queue_check((BrowserNode *)gBrowserWork->pageList, url);
    /* Back or forward: use the cached page; a posted page no longer cached stops here. */
    switch (loadKind) {
    case BLOAD_FORWARD:
    case BLOAD_BACK:
        if (page == NULL && bs_page_status_flag_get(reqTag, BTAG_POSTED)) {
            return NULL;
        }
        /* falls through: a page that is cached is used as it is */
    case BLOAD_PAGE:
        /* A new page: use the cached copy when there is one. */
        if (page != NULL) {
            page->node.status = BNODE_CACHED;
            return page;
        }
        goto make;
    case BLOAD_RELOAD:
        /* A reload of a posted page stops here. */
        if (bs_page_status_flag_get(reqTag, BTAG_POSTED)) {
            return NULL;
        }
        /* falls through: a page that is not posted is fetched again like the cases below */
    case 0:
    case BLOAD_REFETCH:
    case BLOAD_POST:
    default:
    /* Fetch it: take a free node, or drop the oldest page to make room. */
    make:
        if (page == NULL) {
            page = (BrowserPageNode *)bs_cache_queue_get((BrowserNode *)gBrowserWork->pageList, url);
            if (page == NULL) {
                PageCache_Free((BrowserPageNode *)bs_cache_queue_get_last((BrowserNode *)gBrowserWork->pageList));
                page = (BrowserPageNode *)bs_cache_queue_get((BrowserNode *)gBrowserWork->pageList, url);
            }
        }
        page->node.status = BNODE_LOADING;
        return page;
    }
}

/* Makes the texture of a picture just loaded (PNG or BMP). While the graphics memory is full, it frees the oldest
   picture and tries again, but never one the page shown uses. Returns 0 when it is made, 6 when it fails.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 ImgCache_MakeTexture
s32 ImgCache_MakeTexture(BrowserImgNode *img) {
    s32 texResult;
    BrowserNode *oldest;

    /* Make the texture from the picture's file type (-3: a type the browser cannot read). */
retry:
    texResult = -3;
    switch ((u8)Url_ExtToContentType(img->node.name)) {
    case 2:
        texResult = load_png_texture((u8 *)img->data, img->size, BY_GAME(3, 4), &img->w, &img->h);
        break;
    case 3:
        texResult = load_bmp_texture((u8 *)img->data, BY_GAME(3, 4), (u16 *)&img->w, (u16 *)&img->h);
        break;
    }
    switch (texResult) {
    case -1:
        /* Out of graphics memory: free the oldest picture and try again; give up when none is left or it is the page's
           own. */
        oldest = bs_cache_queue_get_last((BrowserNode *)gBrowserWork->imgList);
        if (oldest == NULL) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        if (oldest->tag.serial == bs_route_current_page_status()->serial) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        ImgCache_Free(oldest);
        goto retry;
    /* Any other failure: give up. */
    case -2:
    case -3:
        img->node.status = BNODE_FAILED;
        img->handles = 0;
        return 6;
    default:
        /* Made: keep it. */
        img->handles = texResult;
        return 0;
    }
}

/* The fields of Outbreak's HTTP request that the browser reads (the unk parts are bytes the browser does not read). */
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

/* BrowserReq_Post: Req stands for request.
   Queues the sending of a form, with the next load number and the posted mark, so the answer page is never fetched
   again from the history.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserReq_Post
void BrowserReq_Post(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_POST;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag.serial = gPageLoadSerial[0] += 1;
    reqNode->node.tag.flags = 0;
    bs_page_status_flag_set(&reqNode->node.tag, BTAG_POSTED, 1);
    BcCurrentPage[0] = BNAV_POST;
}

/* Takes the answer to a request once the HTTP code has finished with it (used is 2), and turns the HTTP code's error
   number (HTTP_ERR_* in capcom/nethttp.h) into the browser's own result:
     0  fine (the answer is kept; an error page from the server still loads, with step 9)
     1  the network is down (15)
     2  the address, the connection's set-up or its sign-in failed, or the reply could not be read (1 to 3, 7 to 14, 16)
     4  the connection, the sending or its time limit failed (4 to 6)
     7  cancelled (17)
     9  sent on to another address (18; the reply is kept)
     10, 11  the server, or the network's proxy, asks for a user name (19, 20)
   The page's steps read the result to choose what the player sees (the page, or an error box).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserReq_TakeHttpResult
void BrowserReq_TakeHttpResult(BrowserReqNode *reqNode) {
    NetHttpReply *http = (NetHttpReply *)reqNode->req;

    if (http->used != 2) {
        return;
    }
    switch (http->err) {
    case 0:
        /* Fine: keep the answer and whether it came in Shift-JIS; an HTTP error page still loads (step 9). */
        reqNode->node.status = BNODE_DONE;
        reqNode->buf = http->buf;
        reqNode->len = http->len;
        reqNode->result = 0;
        reqNode->errStep = http->errStep;
        if (http->toSjis != 0) {
            if (http->sjis != 0) {
                bs_page_status_flag_set(&reqNode->node.tag, BTAG_SJIS, 1);
            } else {
                bs_page_status_flag_set(&reqNode->node.tag, BTAG_SJIS, 0);
            }
        }
        if (http->httpErr != 0) {
            reqNode->errStep = 9;
        }
        break;
    /* Each kind of failure: mark the request failed and keep the browser's own number for it. */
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

/* Finds or makes the picture cache node for name. Returns the loaded picture, or NULL while another request is still
   loading it or when a reload finds it from an older load (it is freed to be fetched again).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 ImgCache_Get
BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag) {
    BrowserNode *img;

    img = bs_cache_queue_check((BrowserNode *)gBrowserWork->imgList, name);
    /* Cached: use it, unless this is a reload and it came from an older load. */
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
    /* Not cached: take a free node, or drop the oldest picture to make room. */
    if (img == NULL) {
        img = bs_cache_queue_get((BrowserNode *)gBrowserWork->imgList, name);
        if (img == NULL) {
            ImgCache_Free(bs_cache_queue_get_last((BrowserNode *)gBrowserWork->imgList));
            img = bs_cache_queue_get((BrowserNode *)gBrowserWork->imgList, name);
        }
    }
    img->status = BNODE_LOADING;
    return img;
}
