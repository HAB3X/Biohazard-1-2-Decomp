/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > request_queue.c */
/* NETWK.BIN: the queue of requests of the lobby's web browser (the online lobby shows pages from Capcom's server) for
   pages and pictures. Each request waits in the queue, then runs as an HTTP request (a fetch from the server) into a
   cache node (a kept copy of the page or picture), and its result is taken once it ends. Requests are found by their
   address (url, up to 256 letters).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_tu_browser.c, src/lobby/f/lb_am.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#define BsProxyUseFlag D_0023C0B8

#include "capcom/nethttp.h"
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/lobby_f.h"
#include "web_pages_loading_and_cache_decls.h"
#include "online_secure_web_decls.h"
#include "request_queue_decls.h"


extern s8 BsProxyUseFlag;
extern u8 *BcImageBuf[1];           /* the buffer of each HTTP request, by its number (0x46 in it) */

/* The running request of a queue entry: BrowserReqNode.req with Outbreak's layout. */
#define RUNNING(r) ((NetBsReqHandler *)(r)->req)

/* Takes node off the queue that starts at head, clears it (its address, 256 bytes) and puts it back at the queue's end,
   where it is free again. The browser runs it when a request has ended (reset_browser_request_slot). Name: from Monster
   Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E5FF0
void bs_request_queue_free_node(BSNODE *head, BSNODE *node) {
    BSNODE *before;
    BSNODE *p;
    BSNODE *n;

    p = head;
    before = 0;
    /* Walk to the queue's last node, noting the one before node on the way. */
    for (;;) {
        n = p->next;
        if (n == 0) {
            break;
        }
        if (n == node) {
            before = p;
        }
        p = n;
    }
    /* Found: link round it, put it last and clear it. */
    if (before != 0) {
        n = node->next;
        if (n != 0) {
            before->next = n;
            p->next = node;
            node->next = 0;
        }
        memset(node->url, 0, 0x100);
        node->used = 0;
        /* x108: the node's tag (its load number and marks, BrowserNode.tag at the same place), 2 bytes. */
        memset(&node->x108, 0, 2);
    }
}

/* Answers the address of the page the lobby's browser shows now; new requests resolve their addresses against it. Name:
   from Monster Hunter 1's symbols.
   Called each time the browser asks for a page, a picture or a form's post.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E6D60
char *BsRouteCurrent(void) {
    return BcRoute_cur->name;
}

/* Queues the load of the page at *url: a page request, tagged with the next page number and the current page as its
   referer (the page it came from). The browser runs it when it loads a new page. Name: from Monster Hunter 2's decomp
   (the code does what its BrowserReq_Page does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserReq_Page(char **url) {
    BrowserReqNode *r = (BrowserReqNode *)bs_request_queue_add((BrowserNode *)gBrowserWork->reqList, *url);

    r->node.status = BNODE_QUEUED;
    r->loadKind = BLOAD_PAGE;
    r->type = BREQ_PAGE;
    r->referer = BsRouteCurrent();
    r->node.tag.serial = ++gPageLoadSerial[0];
    r->node.tag.flags = 0;
    BcCurrentPage[0] = BNAV_PAGE;
}

/* Starts a queued page request: resolves its address against the current page, takes the page's cache node and, unless
   the page is cached already, an HTTP request (a fetch from the server) to fill it. A bad address fails with result 2.
   The cache always makes room (PageCache_Get frees the oldest page); it gives no node, and the request fails with
   result 8, only for a posted page (a form's answer), which must not be sent again: a move in the history to one no
   longer cached, or any reload of one. BrowserReq_UpdateAll runs it while an HTTP request is free. Name: worked out
   from what it does (Monster Hunter 2's decomp calls it BrowserReq_StartPage).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 BrowserReq_StartPage
void start_page_request(BrowserReqNode *r) {
    char url[256];
    BrowserPageNode *page;
    HttpReq *req;

    BsUrlCopy_SS(url, r->node.name);
    if (BsUrlParse(BsRouteCurrent(), url) == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 2;
        r->errStep = 0;
        r->cacheNode = 0;
        return;
    }
    /* Take the page's cache node. */
    page = PageCache_Get(url, r->loadKind, &r->node.tag);
    if (page == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 8;
        r->errStep = 0;
        return;
    }
    r->cacheNode = (s32)page;
    /* Cached: done at once. Loading: fetch it into the node's buffer (again from the server for a reload, and as a
       form's send for a post). */
    switch (page->node.status) {
    case BNODE_CACHED:
        r->node.status = BNODE_DONE;
        r->req = NULL;
        break;
    case BNODE_LOADING:
        r->node.status = BNODE_LOADING;
        req = HttpTaskPull();
        r->req = req;
        bs_request_set_task_core(req, page->node.name, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S,
                                 r->loadKind == BLOAD_RELOAD || r->loadKind == BLOAD_REFETCH, page->buf, PAGE_BUF_SIZE,
                                 r->referer, 0, 0, 0, 0, r->loadKind == BLOAD_POST, (s32)gBrowserWork->formData, 1);
        break;
    case BNODE_FAILED:
        break;
    }
}

/* Starts a queued picture request, as start_page_request does a page's. The picture cache makes room by freeing its
   oldest picture (ImgCache_Get); it gives no node only while another request is loading the same picture, or when a
   reload finds a copy from an older load (that copy is freed to be fetched again). Then the request stays queued for
   a later frame. BrowserReq_UpdateAll runs it while an HTTP request is free. Name: from Monster Hunter 1's decomp
   (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E7940
void bs_request_set_task_image(BrowserReqNode *r) {
    char url[256];
    BrowserImgNode *img;
    HttpReq *req;

    BsUrlCopy_SS(url, r->node.name);
    if (BsUrlParse(BsRouteCurrent(), url) == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 2;
        r->errStep = 0;
        r->cacheNode = 0;
        return;
    }
    img = (BrowserImgNode *)ImgCache_Get(url, r->loadKind, &r->node.tag);
    if (img == NULL) {
        return;
    }
    r->cacheNode = (s32)img;
    switch (img->node.status) {
    case BNODE_CACHED:
        r->node.status = BNODE_DONE;
        r->req = NULL;
        break;
    case BNODE_LOADING:
        r->node.status = BNODE_LOADING;
        req = HttpTaskPull();
        r->req = req;
        bs_request_set_task_core(req, img->node.name, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S,
                                 BcCurrentPage[0] == BNAV_RELOAD, BcImageBuf[((s8 *)req)[0x46]], CONN_BUF_SIZE,
                                 r->referer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case BNODE_FAILED:
        break;
    }
}

/* Runs the request queue for a frame: steps each running request and takes what came of it, and starts the queued ones
   while an HTTP request is free. Once a running one has ended, the rest wait for the next frame. Runs every frame while
   the lobby's browser is open. Name: from Monster Hunter 2's decomp (the code does what its BrowserReq_UpdateAll does).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BrowserReq_UpdateAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)gBrowserWork->reqList;

    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        switch (r->node.status) {
        case BNODE_LOADING:
            /* Running: step it and take its result; when it ended, stop for this frame. */
            RUNNING(r)->run(RUNNING(r));
            BrowserReq_TakeHttpResult(r);
            if (r->node.status != BNODE_LOADING) {
                return;
            }
            break;
        case BNODE_QUEUED:
            /* Queued: start it when an HTTP request is free. */
            if (HttpTaskPullCheck() != 0) {
                switch (r->type) {
                case BREQ_PAGE:
                    start_page_request(r);
                    break;
                case BREQ_IMAGE:
                    bs_request_set_task_image(r);
                    break;
                }
            }
            break;
        }
    }
}

/* BsRequestCheck: Bs stands for lobby web browser.
   Takes the result of the request for *url once it has ended. A finished page goes into the history and its text is the
   result; a finished picture gets its texture (when that fails the request fails and nothing is answered yet). A failed
   page gets the error message for the step that failed, or the address it was sent on to. The request is then freed.
   Answers NULL while the request is still running. The browser runs it every frame for each request it waits on. Name:
   from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 BsRequestCheck (mh1-xbox lb_tu_browser.c)
BrowserResult *BsRequestCheck(char **url) {
    BrowserReqNode *r;
    BrowserPageNode *page;
    BrowserImgNode *img;

    r = (BrowserReqNode *)gBrowserWork->reqList;
    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        /* Find the request for this address (up to 256 letters). */
        if (strncmp(r->node.name, *url, 0x100) != 0) {
            continue;
        }
        switch (r->node.status) {
        case BNODE_DONE:
            /* Ended well. */
            switch (r->type) {
            case BREQ_PAGE:
                /* A page: give the HTTP request back, add the page to the history, and answer its text. */
                page = (BrowserPageNode *)r->cacheNode;
                if (page->node.status == BNODE_LOADING) {
                    page->size = r->len;
                    page->node.tag = r->node.tag;
                    HttpTaskPush(r->req);
                    r->req = NULL;
                }
                bs_route_commit((BrowserNode *)gBrowserWork->histList, r, page->node.name);
                page->node.status = BNODE_DONE;
                BcCurrentPageResult.data = page->buf;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                BcCurrentPageResult.w = 0;
                BcCurrentPageResult.h = 0;
                break;
            case BREQ_IMAGE:
                /* A picture: the first time, make its texture and answer nothing yet; the next time, answer its texture
                   and size. */
                img = (BrowserImgNode *)r->cacheNode;
                if (img->node.status == BNODE_LOADING) {
                    img->data = r->buf;
                    img->size = r->len;
                    img->node.tag = r->node.tag;
                    r->result = ImgCache_MakeTexture(img);
                    if (r->result != 0) {
                        r->node.status = BNODE_FAILED;
                        r->errStep = 0;
                        return NULL;
                    }
                    HttpTaskPush(r->req);
                    r->req = NULL;
                    img->node.status = BNODE_CACHED;
                    return NULL;
                }
                img->node.tag = r->node.tag;
                img->node.status = BNODE_DONE;
                BcCurrentPageResult.data = &img->handles;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                BcCurrentPageResult.w = img->w;
                BcCurrentPageResult.h = img->h;
                break;
            }
            reset_browser_request_slot(r);
            return &BcCurrentPageResult;
        case BNODE_FAILED:
            /* Failed. */
            switch (r->type) {
            case BREQ_PAGE:
                page = (BrowserPageNode *)r->cacheNode;
                /* By the result: 4 (the fetch failed) answers error text 1 to 8 of table 2 by the step that failed
                   (step 4 also clears the saved name lookups); 9 answers the address the page was sent on to; 8 (no
                   cache node) answers error text 0; any other answers nothing. */
                switch (r->result) {
                case 4:
                    bs_route_commit((BrowserNode *)gBrowserWork->histList, r, page->node.name);
                    switch (r->errStep) {
                    case 0:
                    case 1:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 1), 0x200);
                        break;
                    case 2:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 2), 0x200);
                        break;
                    case 3:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 3), 0x200);
                        break;
                    case 4:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 4), 0x200);
                        CpInetHttpResolvCacheInitialize();
                        break;
                    case 5:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 5), 0x200);
                        break;
                    case 6:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 6), 0x200);
                        break;
                    case 7:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 7), 0x200);
                        break;
                    case 8:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 8), 0x200);
                        break;
                    }
                    BcCurrentPageResult.data = gBrowserWork->errorText;
                    break;
                case 9:
                    BsUrlCopy_SS((char *)gBrowserWork->urlLower, (char *)page->buf);
                    BcCurrentPageResult.data = gBrowserWork->urlLower;
                    break;
                case 8:
                    bs_route_commit((BrowserNode *)gBrowserWork->histList, r, NULL);
                    strncpy(gBrowserWork->errorText, BsStrtblGet(2, 0), 0x200);
                    BcCurrentPageResult.data = gBrowserWork->errorText;
                    break;
                case 2:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 1:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 5:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 7:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 10:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 11:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 0:
                case 3:
                case 6:
                default:
                    BcCurrentPageResult.data = NULL;
                    break;
                }
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                if (page != NULL) {
                    PageCache_Free(page);
                }
                break;
            case BREQ_IMAGE:
                img = (BrowserImgNode *)r->cacheNode;
                BcCurrentPageResult.data = NULL;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                if (img != NULL) {
                    if (r->result != 7) {
                        ImgCache_Free((BrowserNode *)img);
                    } else if (img->handles != 0) {
                        img->node.status = BNODE_DONE;
                    } else {
                        ImgCache_Free((BrowserNode *)img);
                    }
                }
                break;
            }
            /* Give back the HTTP request and free the queue entry. */
            if (r->req != NULL) {
                HttpTaskPush(r->req);
                r->req = NULL;
            }
            reset_browser_request_slot(r);
            return &BcCurrentPageResult;
        }
    }
    return NULL;
}

/* BsRequestCancelAll: Bs stands for lobby web browser.
   Cancels every request: running ones are told to stop; queued and finished ones fail with result 7. The browser runs
   it when it leaves, or when the player cancels a wait. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsRequestCancelAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)gBrowserWork->reqList;

    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        switch (r->node.status) {
        case BNODE_FAILED:
            break;
        case BNODE_DONE:
        case BNODE_QUEUED:
            r->node.status = BNODE_FAILED;
            r->result = 7;
            r->errStep = 0;
            break;
        case BNODE_LOADING:
            RUNNING(r)->cancel = 1;
            break;
        }
    }
}
