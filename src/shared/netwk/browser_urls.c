/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_SetUrl BsUrlSet
#define Euc_ToSjis euc2sjis_sub
#define Url_Compare BsUrlCompare_SS
#define Url_Copy BsUrlCopy_SS
#define Url_FindCurrentDir bs_url_dot_slash
#define Url_FindDoubleSlash bs_url_slash_slash
#define Url_FindParentDir bs_url_dot_dot_slash
#define Url_FindSlash bs_url_slash
#define Url_PathEnd bs_url_end

#define Url_SpecialScheme func_00575980
#define Url_Combine url_resolve_relative
#define Url_FindPath bs_url_path
#define Url_GetScheme BsUrlSchemeGet
#define Url_LastSlash url_find_last_slash
#define Url_LastDot bs_url_extension
#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"
#include "netwk_browser.h"

/* match: the URL helpers are static in this file, as in the game, so that their callers keep values in temporary
 * registers across the calls. */
char *url_resolve_relative(char *base, char *url, s32 isBase);
static char *Url_PathEnd(char *pos);
static char *url_find_last_slash(char *start, char *end);
static char *Url_LastDot(char *start, char *end);
static char *Url_FindPath();
static char *Url_FindSlash(char *pos, char *end);
static char *Url_FindDoubleSlash(char *pos, char *end);
static char *Url_FindCurrentDir(char *pos, char *end);
static char *Url_FindParentDir(char *pos, char *end);

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *dst, const char *src, u32 n);
void *memmove(void *dst, const void *src, u32 n);

void Url_Copy(char *dst, const char *src);

#pragma rodata on
extern char gScriptSchemes_0[12];
#pragma rodata off

/* Compares two URLs, as strncmp over a URL's length. */
// src: MH2 0x00730A90
// src: MH1 0x005E8890
s32 Url_Compare(const char *url, const char *other) {
    return strncmp(url, other, BROWSER_URL_LEN);
}

/* Copies a URL, cut to BROWSER_URL_LEN - 1 characters and always
 * terminated. */
// src: MH2 0x00730AA0
// src: MH1 0x005E88A0
void Url_Copy(char *dst, const char *src) {
    strncpy(dst, src, BROWSER_URL_LEN - 1);
    dst[BROWSER_URL_LEN - 1] = 0;
}

/* Points work's URL at url (its callers pass gBrowserWork). */
// src: MH2 0x00730AD0
// src: MH1-SYM lobby 0x005E88D0
void Browser_SetUrl(BrowserWork *w, char *url) {
    w->url = url;
}

void Url_SetBase(char *url);

void Url_ClearBase(void);

void clear_browser_base_url_scratch_buffer(void);

void BsUrlBaseSet(char *url) {
    clear_browser_base_url_scratch_buffer();
    BsUrlCopy_SS((char *)D_0023C08C->unk4CF5C, url);
}

void clear_browser_base_url_scratch_buffer(void) {
    memset(D_0023C08C->unk4CF5C, 0, 0x100);
}

/* Returns the end of a URL's path: its '?', its '#' or its end. */
// src: MH2 0x00730B40
// src: MH1 0x005E8940
static char *Url_PathEnd(char *pos) {
    while (*pos != 0 && *pos != '?' && *pos != '#') {
        pos++;
    }
    return pos;
}

static char *url_find_last_slash(char *start, char *end) {
    while (*--end != '/') {
        if (end <= start) {
            return 0;
        }
    }
    return end;
}

/* Returns the first '/' from p up to end, or NULL. */
// src: MH2 0x00730D60
// src: MH1 0x005E8B50
static char *Url_FindSlash(char *pos, char *end) {
    for (; pos < end; pos++) {
        if (*pos == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "//" in url up to end, or NULL. */
// src: MH2 0x00730DB0
// src: MH1 0x005E8BA0
static char *Url_FindDoubleSlash(char *pos, char *end) {
    for (; pos + 1 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "/./" in url up to end, or NULL. */
// src: MH2 0x00730E10
// src: MH1 0x005E8C00
static char *Url_FindCurrentDir(char *pos, char *end) {
    for (; pos + 2 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '/') {
            return pos;
        }
    }
    return NULL;
}

/* Returns the first "/../" in url up to end, or NULL. */
// src: MH2 0x00730E80
// src: MH1 0x005E8C70
static char *Url_FindParentDir(char *pos, char *end) {
    for (; pos + 3 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '.' && pos[3] == '/') {
            return pos;
        }
    }
    return NULL;
}

void Str_ToLower(char *str);

s32 Url_SpecialScheme(const char *url);

s32 Url_GetScheme(const char *url);

s32 Url_Escape(char *dst, u8 *src);

u32 Sjis_ToEuc(u32 code);
static u32 Euc_ToSjis(u32 code);

/* Converts one double-byte character from EUC-JP to Shift-JIS. */
// src: MH2 0x00731940
// src: MH1 0x005E9760
static u32 Euc_ToSjis(u32 code) {
    u32 highByte;
    u32 lowByte;

    lowByte = code & 0xFFFF7F7F;
    highByte = (lowByte >> 8) & 0xFF;
    lowByte &= 0xFF;
    lowByte += (highByte & 1) ? 31 : 125;
    if (lowByte >= 127) {
        lowByte++;
    }
    highByte = ((highByte - 33) >> 1) + 129;
    if (highByte > 159) {
        highByte += 64;
    }
    return (highByte << 8) | lowByte;
}

/* Rewrites an EUC string as Shift-JIS in place; codes 0x8EA1 to 0x8EFE (half-width kana) lose the 0x8E.
   match: Euc_ToSjis is static here, so mwcc keeps len, i and j in registers it leaves alone. */
void convert_euc_jp_style_string_to_shift_jis_in_place(u8 *s) {
    s32 len = strlen((char *)s);
    s32 i;
    s32 j;
    s32 c;

    for (i = 0, j = 0; i < len; i++) {
        c = s[i];
        if (c < 0x80) {
            s[j++] = c;
        } else {
            c <<= 8;
            c |= s[i + 1];
            i++;
            if (c > 0x8EA0 && c < 0x8EFF) {
                s[j++] = c;
            } else {
                c = Euc_ToSjis(c);
                s[j] = c >> 8;
                s[j + 1] = c;
                j += 2;
            }
        }
    }
    s[j] = 0;
}

void Str_SjisToEuc(u8 *str);

void Str_EucToSjis(u8 *str);

/* Strings the browser's work objects into the free list. */
void link_browser_fixed_128_byte_free_node_pool(void) {
    NetBsWork *w;
    s32 i;

    D_0023C08C->freeWorks = D_0023C08C->works;
    w = D_0023C08C->works;
    for (i = 0; i < 0x1FF; i++, w++) {
        w->next = w + 1;
    }
}

/* Takes the first work object off the browser's free list and returns it. */
/* match: static, so that func_00576160 keeps its arguments in a1 and a2 across the call. */
static NetBsWork *pop_browser_fixed_node_pool_head(void) {
    NetBsWork **head = &D_0023C08C->freeWorks;
    NetBsWork *w = *head;

    if (w != 0) {
        *head = w->next;
    }
    return w;
}

void *memset(void *, int, unsigned int);

/* Clears work object w and puts it back on the browser's free list. */
void func_00576110(NetBsWork *w) {
    memset(w, 0, sizeof(NetBsWork));
    w->next = D_0023C08C->freeWorks;
    D_0023C08C->freeWorks = w;
}

void func_00576110(NetBsWork *);

/* Takes a free work object and puts it on layer's list, at the front or (back != 0) at the end. */
NetBsWork *func_00576160(s32 layer, s32 back) {
    NetBsWork *w = pop_browser_fixed_node_pool_head();
    NetBsWork *old;

    if (w == 0) {
        return 0;
    }
    w->layer = layer;
    if (back == 0) {
        old = D_0023C08C->layers[layer];
        w->next = old;
        D_0023C08C->layers[layer] = w;
        w->prev = 0;
        if (old == 0) {
            D_0023C08C->tails[layer] = w;
        } else {
            old->prev = w;
        }
    } else {
        old = D_0023C08C->tails[layer];
        w->prev = old;
        D_0023C08C->tails[layer] = w;
        w->next = 0;
        if (old == 0) {
            D_0023C08C->layers[layer] = w;
        } else {
            old->next = w;
        }
    }
    return w;
}

/* Takes work object w off its layer's list and gives it back to the free list. */
void func_00576240(NetBsWork *w) {
    NetBsWork *prev = w->prev;

    if (prev == 0) {
        NetBsWork *next = w->next;

        D_0023C08C->layers[w->layer] = next;
        if (next == 0) {
            D_0023C08C->tails[w->layer] = 0;
        } else {
            next->prev = 0;
        }
    } else if (w->next == 0) {
        D_0023C08C->tails[w->layer] = prev;
        prev->next = 0;
    } else {
        prev->next = w->next;
        w->next->prev = w->prev;
    }
    func_00576110(w);
}

void BsWorkMove(s32 layer) {
    NetBsWork *w = D_0023C08C->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->active != 0) {
            w->task(w);
        }
        w = next;
    }
}

void PageObj_DrawLayer(s32 layer) {
    NetBsWork *w = D_0023C08C->layers[layer];

    while (w != 0) {
        NetBsWork *next = w->next;

        if (w->drawn != 0) {
            w->trans(w);
        }
        w = next;
    }
}

u32 PageTex_Get(s8 i) {
    if (i < 0 || D_0023C08C->pageTexCount <= i) {
        return -1;
    }
    return D_0023C08C->pageTex[i];
}

extern s32 D_0023C0A4;
extern s32 D_0023C0A0;
extern s32 D_0068AD30[];

void func_00576480(char *, s32);
extern char D_005F3670[], D_005F36A0[], D_005F36D0[], D_005F3700[], D_005F3730[];

extern s32 D_003065DC[];
s32 gfx_decode_image_dispatch(char *name, s32 work, s32 format, s32 d);
void rescache_alloc_load_variantA(s32 id, s32 work);
void rescache_alloc_load_variantB(s32 id, s32 work);
u32 rescache_lookup_current(s32 id);

/* Decodes the picture name into the work buffer and files it as the next page texture (up to 0x80), kind 0 or 1. */
void func_00576480(char *name, s32 kind) {
    s32 work;
    u32 tex;

    if (D_0023C08C->pageTexCount != 0x80) {
        work = D_003065DC[0];
        gfx_decode_image_dispatch(name, work, 0x10001, 0);
        switch (kind) {
        case 0:
            rescache_alloc_load_variantA(D_0023C08C->pageTexCount + 0x5000, work);
            break;
        case 1:
            rescache_alloc_load_variantB(D_0023C08C->pageTexCount + 0x5000, work);
            break;
        }
        tex = rescache_lookup_current(D_0023C08C->pageTexCount + 0x5000);
        D_0023C08C->pageTex[D_0023C08C->pageTexCount] = tex;
        D_0023C08C->pageTexCount++;
    }
}

void load_browser_static_graphics_for_requested_ui_group(s32 mode) {
    switch (mode) {
    case 1:
        func_00576480(D_005F3670, 1);
        func_00576480(D_005F36A0, 1);
        break;
    case 2:
        func_00576480(D_005F3670, 1);
        func_00576480(D_005F36A0, 1);
        break;
    case 3:
        func_00576480(D_005F36D0, 0);
        break;
    case 4:
        func_00576480(D_005F3700, 0);
        func_00576480(D_005F3730, 0);
        break;
    }
}

void TransReset(void) {
    s32 i;

    D_0023C0A4 = 0;
    D_0023C0A0 = 0;
    for (i = 0x7F; i >= 0; i--) {
        D_0068AD30[i] = 0;
    }
}

void TransSet(s32 *v) {
    s32 i;

    for (i = 0; i < D_0023C0A4; i++) {
        if ((s32 *)D_0068AD30[i] == v) {
            return;
        }
    }
    if (D_0023C0A4 != 0x80) {
        D_0068AD30[D_0023C0A4] = (s32)v;
        D_0023C0A4++;
    }
}

extern char D_005F3638[];
extern char D_005F3648[];
/* Resolves url in place against base, or against the page's
 * base URL when base is NULL or empty: made absolute, "//" collapsed,
 * "/../" and "/./" removed (for other schemes than http, leading D_005F3648
 * are kept). NULL for "javascript:" links and bad URLs. */
char *BsUrlParse(char *base, char *url)
{
    char *pos;
    char *end;

    if (Url_SpecialScheme(url) != -1) {
        return NULL;
    }
    if (base == NULL || *base == 0) {
        base = D_005F3638;
    }
    if ((pos = Url_Combine(base, (char *)D_0023C08C->unk4CF5C, 1)) == NULL) {
        return NULL;
    }
    url = Url_Combine(pos, url, 0);
    if (url == NULL) {
        return NULL;
    }
    end = Url_PathEnd(url);
    /* base is the path from here on */
    base = Url_FindPath(url, end);
    if (base == NULL) {
        return NULL;
    }
    while ((pos = Url_FindDoubleSlash(base, end)) != NULL) {
        memmove(pos, pos + 1, strlen(pos + 1) + 1);
        end = Url_PathEnd(base);
    }
    switch ((u8)Url_GetScheme(url)) {
    case URL_HTTP:
        while ((pos = Url_FindParentDir(base, end)) != NULL) {
            if (pos != base) {
                break;
            }
            memmove(pos, pos + 3, strlen(pos + 3) + 1);
            end = Url_PathEnd(base);
        }
        while ((pos = Url_FindParentDir(base, end)) != NULL) {
            end = Url_LastSlash(base, pos - 1);
            if (end == NULL) {
                return NULL;
            }
            memmove(end, pos + 3, strlen(pos + 3) + 1);
            end = Url_PathEnd(base);
        }
        break;
    default:
        while ((pos = Url_FindParentDir(base, end)) != NULL) {
            if (pos != base) {
                end = Url_LastSlash(base, pos - 1);
                if (end == NULL) {
                    return NULL;
                }
                memmove(end, pos + 3, strlen(pos + 3) + 1);
            } else {
                base += strlen(D_005F3648);
            }
            end = Url_PathEnd(base);
        }
        base = Url_FindPath(url);
        break;
    }
    while ((end = Url_FindCurrentDir(base, end)) != NULL) {
        memmove(end, end + 2, strlen(end + 2) + 1);
        end = Url_PathEnd(base);
    }
    return url;
}

/* The last '.' of the path's last segment, or NULL. */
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

// src: MH1 0x005E8A50
static char *bs_url_path(char *p, char *end) {
    int st = 0;

    switch ((u8)BsUrlSchemeGet(p)) {
    case 0:
        break;
    case 1:
        return p + 6;
    default:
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

/* Returns url's file type by its extension, case ignored: URL_TYPE_HTML
 * (".htm", ".html"), _PNG, _BMP, _MMBBIN, or URL_TYPE_NONE. */
s32 url_ext_to_content_type(char *url)
{
    char *end = Url_PathEnd(url);
    char *dot = Url_LastDot(url, end);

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

/* Makes url absolute in place: a relative url gets base's
 * directory (or base's host, for a url starting with '/') in front; a
 * directory (isBase, no file name) and a bare host get a closing '/'.
 * NULL when base can't be used or the URL grows too long. */
char *url_resolve_relative(char *base, char *url, s32 isBase)
{
    s32 scheme = Url_GetScheme(url);
    char *end;
    s32 len;

    if ((u8)scheme == 0) {
        if (*base != 0) {
            char *pathEnd = Url_PathEnd(base);
            s32 n;

            if (*url == '/') {
                pathEnd = Url_FindPath(base, pathEnd);
            } else {
                pathEnd = Url_LastSlash(base, pathEnd);
            }
            if (pathEnd == NULL) {
                return NULL;
            }
            n = pathEnd - base + 1;
            memmove(url + n, url, strlen(url) + 1);
            memcpy(url, base, n);
            scheme = Url_GetScheme(url);
        } else {
            return NULL;
        }
    }
    len = strlen(url);
    end = Url_PathEnd(url);
    if (Url_LastDot(url, end) == NULL && *end == 0 && isBase) {
        if (len >= 255) {
            return NULL;
        }
        if (end[-1] != '/') {
            end[0] = '/';
            end[1] = 0;
        }
    }
    if ((u8)scheme != URL_FILE) {
        len = strlen(url);
        end = Url_PathEnd(url);
        if (Url_FindSlash(Url_FindDoubleSlash(url, end) + 2, end) == NULL) {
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
