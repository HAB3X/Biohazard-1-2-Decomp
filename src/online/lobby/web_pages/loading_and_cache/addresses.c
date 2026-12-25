/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > addresses.c */
/* NETWK.BIN: the web addresses (URLs) of the lobby browser's pages and pictures: splitting, comparing and joining
   them. An address has a kind (http://, file://), a server's name, a path of folders and a file name, and may end with
   '?' or '#' parts. A relative address (a link with only a path) is read against the page's own address or its base
   address. The online lobby shows pages from Capcom's server in its own small browser.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

/* BsUrlSet (Capcom's name) keeps Monster Hunter 2's name here: its callers in browser_steps declare it with other
   argument types (they pass the browser work's urlWork block, not a BrowserWork). */
#define Browser_SetUrl BsUrlSet

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "open_source_newlib_decls.h"
#include "addresses_decls.h"

s32 strncmp(const char *a, const char *b, u32 n);
void Url_ClearBase(void);

/* Code note: the address helpers are private to this file (static), as in the game, so their callers rebuild the
 * original. */
char *Url_ResolveRelative(char *base, char *url, s32 isBase);
static char *bs_url_path();
u32 strlen(const char *s);
static char *bs_url_extension(char *start, char *end);

/* Compares two web addresses (URLs), as strncmp does over an address's longest length (BROWSER_URL_LEN): 0 when they
   are the same. The browser uses it to find a page or picture it already has. Name: from Monster Hunter 1's decomp
   (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730A90
// src: MH1 0x005E8890
s32 BsUrlCompare_SS(const char *url, const char *other) {
    return strncmp(url, other, BROWSER_URL_LEN);
}

/* Copies a web address, cut to BROWSER_URL_LEN - 1 letters and always ended with a 0 byte. Name: from Monster Hunter
   1's decomp (mh1-xbox).
   Called whenever the lobby's web browser keeps an address: a page asked for, a base address, a cached picture.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730AA0
// src: MH1 0x005E88A0
void BsUrlCopy_SS(char *dst, const char *src) {
    strncpy(dst, src, BROWSER_URL_LEN - 1);
    dst[BROWSER_URL_LEN - 1] = 0;
}

/* Points the browser work's address at url (its callers pass gBrowserWork), so the browser loads that page next. Name:
   from Monster Hunter 2's decomp.
   Called when the browser asks for a page's pictures.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730AD0
void Browser_SetUrl(BrowserWork *w, char *url) {
    w->url = url;
}

/* BsUrlBaseSet: Bs stands for lobby web browser.
   Sets the base address that a page's relative links (ones without the server's name) are read against.  The page
   builder sets it from the page's own base address (adding_page_items.c). Name: from Monster Hunter 1's symbols.
   Called when a page sets its base address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void BsUrlBaseSet(char *url) {
    Url_ClearBase();
    BsUrlCopy_SS((char *)gBrowserWork->baseUrl, url);
}

/* Clears the base address (256 bytes), so relative links go against the page's own address again. Name: worked out from
   what it does.
   Called when the browser starts and when it reads a new page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Url_ClearBase(void) {
    memset(gBrowserWork->baseUrl, 0, 0x100);
}

/* Answers the end of an address's path: its '?' (the start of the page's questions to the server), its '#' (a place on
   the page) or its end. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730B40
// src: MH1 0x005E8940
static char *bs_url_end(char *pos) {
    while (*pos != 0 && *pos != '?' && *pos != '#') {
        pos++;
    }
    return pos;
}

/* Answers the last '/' before end, or NULL when there is none from start on: the end of an address's folder. Name:
   worked out from what it does (first given by the PAL server project's labels).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static char *Url_FindLastSlash(char *start, char *end) {
    while (*--end != '/') {
        if (end <= start) {
            return 0;
        }
    }
    return end;
}

/* Answers the first '/' from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730D60
// src: MH1 0x005E8B50
static char *bs_url_slash(char *pos, char *end) {
    for (; pos < end; pos++) {
        if (*pos == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Answers the first "//" from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730DB0
// src: MH1 0x005E8BA0
static char *bs_url_slash_slash(char *pos, char *end) {
    for (; pos + 1 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Answers the first "/./" ("this folder") from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730E10
// src: MH1 0x005E8C00
static char *bs_url_dot_slash(char *pos, char *end) {
    for (; pos + 2 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* bs_url_dot_dot_slash: looks for "/../" in a web address. The online lobby shows pages from Capcom's server with
   a small web browser, and a page's links may say "go up one folder" by writing "/../". Before following a link the
   browser tidies the address (BsUrlParse), and this finds the next "/../" for it to remove. `pos` is where to start
   looking and `end` is where the address stops. Gives the place of the first "/../", or NULL ("nowhere") when there
   is none.
   Called while the browser reads an address.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00730E80
// src: MH1 0x005E8C70
static char *bs_url_dot_dot_slash(char *pos, char *end) {
    for (; pos + 3 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '.' && pos[3] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* BsUrlParse: Bs stands for lobby web browser.
   Tidies a link's address in place before the browser follows it: makes the page's base address (from <BASE HREF>)
   whole against base (or against "http:///", gStrHttpRoot, when base is NULL or empty), then makes the link whole
   against that; then takes out doubled '/' and every "/../" ("up one folder") and "/./" ("this folder"). For other
   kinds of address than http, a "../" at the start of the path is kept. Answers the address, or NULL for a
   "javascript:" link or an address it cannot use. The browser runs it on every page and picture it asks for.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
char *BsUrlParse(char *base, char *url)
{
    char *pos;
    char *end;

    /* A kind of link the browser does not follow (javascript:) gives NULL. */
    if (Url_FindScheme(url) != -1) {
        return NULL;
    }
    if (base == NULL || *base == 0) {
        base = gStrHttpRoot;
    }
    /* Make the base whole, then the link against it. */
    if ((pos = Url_ResolveRelative(base, (char *)gBrowserWork->baseUrl, 1)) == NULL) {
        return NULL;
    }
    url = Url_ResolveRelative(pos, url, 0);
    if (url == NULL) {
        return NULL;
    }
    end = bs_url_end(url);
    /* base is the path from here on */
    base = bs_url_path(url, end);
    if (base == NULL) {
        return NULL;
    }
    /* In the path: "//" becomes "/". */
    while ((pos = bs_url_slash_slash(base, end)) != NULL) {
        memmove(pos, pos + 1, strlen(pos + 1) + 1);
        end = bs_url_end(base);
    }
    switch ((u8)BsUrlSchemeGet(url)) {
    case URL_HTTP:
        /* http: drop any "/../" at the path's start, then let each "/../" take out the folder before it. */
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            if (pos != base) {
                break;
            }
            memmove(pos, pos + 3, strlen(pos + 3) + 1);
            end = bs_url_end(base);
        }
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            end = Url_FindLastSlash(base, pos - 1);
            if (end == NULL) {
                return NULL;
            }
            memmove(end, pos + 3, strlen(pos + 3) + 1);
            end = bs_url_end(base);
        }
        break;
    default:
        /* Other kinds: the same, but a "../" at the start is stepped over and kept. */
        while ((pos = bs_url_dot_dot_slash(base, end)) != NULL) {
            if (pos != base) {
                end = Url_FindLastSlash(base, pos - 1);
                if (end == NULL) {
                    return NULL;
                }
                memmove(end, pos + 3, strlen(pos + 3) + 1);
            } else {
                base += strlen(gStrParentDir);
            }
            end = bs_url_end(base);
        }
        base = bs_url_path(url);
        break;
    }
    /* Last, take out each "/./". */
    while ((end = bs_url_dot_slash(base, end)) != NULL) {
        memmove(end, end + 2, strlen(end + 2) + 1);
        end = bs_url_end(base);
    }
    return url;
}

/* Answers the last '.' of the address's last part (the file name's extension, as in ".png"), looking back from p, or
   NULL when the last part has none. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address, to tell what kind of file it names.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E89E0
static char *bs_url_extension(char *base, char *p) {
    while (*--p != '/') {
        if (p <= base) {
            return 0;
        }
        if (*p == '.') {
            return p;
        }
    }
    return 0;
}

/* Answers where the path of address p starts: after "file://" for a file address, else at the first '/' after the "//"
   (past the server's name); NULL when there is none. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the browser reads an address.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E8A50
static char *bs_url_path(char *p, char *end) {
    int st = 0;

    switch ((u8)BsUrlSchemeGet(p)) {
    case 0:
        break;
    case 1:
        return p + 6;
    default:
        /* Find the "//", then the next '/'. */
        for (;;) {
            switch (st) {
            case 0:
                if (p + 1 >= end) {
                    return 0;
                }
                if (p[0] == '/' && p[1] == '/') {
                    st++;
                    p++;
                }
                break;
            case 1:
                if (p >= end) {
                    return 0;
                }
                if (*p == '/') {
                    return p;
                }
                break;
            }
            p++;
        }
    }
    return 0;
}

/* Answers what kind of file url names, by its extension, upper or lower case: URL_TYPE_HTML (".htm", ".html", a page),
   _PNG, _BMP (pictures), _MMBBIN, or URL_TYPE_NONE. The browser uses it to pick how to load what it asks for. Name:
   worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Url_ExtToContentType(char *url)
{
    char *end = bs_url_end(url);
    char *dot = bs_url_extension(url, end);

    if (dot == NULL) {
        return URL_TYPE_NONE;
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot + 4 == end) {
        if ((dot[1] == 'P' || dot[1] == 'p') && (dot[2] == 'N' || dot[2] == 'n') && (dot[3] == 'G' || dot[3] == 'g')) {
            return URL_TYPE_PNG;
        }
        if ((dot[1] == 'B' || dot[1] == 'b') && (dot[2] == 'M' || dot[2] == 'm') && (dot[3] == 'P' || dot[3] == 'p')) {
            return URL_TYPE_BMP;
        }
        if ((dot[1] == 'H' || dot[1] == 'h') && (dot[2] == 'T' || dot[2] == 't') && (dot[3] == 'M' || dot[3] == 'm')) {
            return URL_TYPE_HTML;
        }
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot[4] != 0 && dot + 5 == end) {
        if ((dot[1] == 'H' || dot[1] == 'h') && (dot[2] == 'T' || dot[2] == 't') && (dot[3] == 'M' || dot[3] == 'm') &&
            (dot[4] == 'L' || dot[4] == 'l')) {
            return URL_TYPE_HTML;
        }
    }
    if (dot[1] != 0 && dot[2] != 0 && dot[3] != 0 && dot[4] != 0 && dot[5] != 0 && dot[6] != 0 && dot + 7 == end) {
        if ((dot[1] == 'M' || dot[1] == 'm') && (dot[2] == 'M' || dot[2] == 'm') && (dot[3] == 'B' || dot[3] == 'b') &&
            (dot[4] == 'B' || dot[4] == 'b') && (dot[5] == 'I' || dot[5] == 'i') && (dot[6] == 'N' || dot[6] == 'n')) {
            return URL_TYPE_MMBBIN;
        }
    }
    return URL_TYPE_NONE;
}

/* Makes url whole in place: a relative url gets base's folder (or base's server, for a url starting with '/') in front;
   a folder (isBase, no file name) and a bare server name get a closing '/'. Answers url, or NULL when base cannot be
   used or the address would pass 255 letters. BsUrlParse uses it. Name: worked out from what it does (first given by
   the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
char *Url_ResolveRelative(char *base, char *url, s32 isBase)
{
    s32 scheme = BsUrlSchemeGet(url);
    char *end;
    s32 len;

    /* A relative url: put base's folder or server in front. */
    if ((u8)scheme == 0) {
        if (*base != 0) {
            char *pathEnd = bs_url_end(base);
            s32 n;

            if (*url == '/') {
                pathEnd = bs_url_path(base, pathEnd);
            } else {
                pathEnd = Url_FindLastSlash(base, pathEnd);
            }
            if (pathEnd == NULL) {
                return NULL;
            }
            n = pathEnd - base + 1;
            memmove(url + n, url, strlen(url) + 1);
            memcpy(url, base, n);
            scheme = BsUrlSchemeGet(url);
        } else {
            return NULL;
        }
    }
    len = strlen(url);
    end = bs_url_end(url);
    /* A base with no file name ends with '/'. */
    if (bs_url_extension(url, end) == NULL && *end == 0 && isBase) {
        if (len >= 255) {
            return NULL;
        }
        if (end[-1] != '/') {
            end[0] = '/';
            end[1] = 0;
        }
    }
    /* So does a bare server name. */
    if ((u8)scheme != URL_FILE) {
        len = strlen(url);
        end = bs_url_end(url);
        if (bs_url_slash(bs_url_slash_slash(url, end) + 2, end) == NULL) {
            if (len >= 255) {
                return NULL;
            }
            if (end[-1] != '/') {
                end[0] = '/';
                end[1] = 0;
            }
        }
    }
    return url;
}
