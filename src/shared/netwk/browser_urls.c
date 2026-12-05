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
#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"
#include "netwk_browser.h"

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

void func_00575190(void);

void BsUrlBaseSet(char *url) {
    func_00575190();
    BsUrlCopy_SS((char *)D_0023C08C->unk4CF5C, url);
}

void func_00575190(void) {
    memset(D_0023C08C->unk4CF5C, 0, 0x100);
}

/* Returns the end of a URL's path: its '?', its '#' or its end. */
// src: MH2 0x00730B40
// src: MH1 0x005E8940
char *Url_PathEnd(char *pos) {
    while (*pos != 0 && *pos != '?' && *pos != '#') {
        pos++;
    }
    return pos;
}

char *Url_LastSlash(char *start, char *end);

char *Url_LastDot(char *start, char *end);

char *Url_FindPath();

char *url_find_last_slash(char *start, char *end) {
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
char *Url_FindSlash(char *pos, char *end) {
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
char *Url_FindDoubleSlash(char *pos, char *end) {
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
char *Url_FindCurrentDir(char *pos, char *end) {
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
char *Url_FindParentDir(char *pos, char *end) {
    for (; pos + 3 < end; pos++) {
        if (pos[0] == '/' && pos[1] == '.' && pos[2] == '.' && pos[3] == '/') {
            return pos;
        }
    }
    return NULL;
}

char *Url_Combine(char *base, char *url, s32 isBase);

void Str_ToLower(char *str);

s32 Url_SpecialScheme(const char *url);

s32 Url_GetScheme(const char *url);

s32 Url_FileType(char *url);

s32 Url_Escape(char *dst, u8 *src);

u32 Sjis_ToEuc(u32 code);

/* Converts one double-byte character from EUC-JP to Shift-JIS. */
// src: MH2 0x00731940
// src: MH1 0x005E9760
u32 Euc_ToSjis(u32 code) {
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

void Str_SjisToEuc(u8 *str);

void Str_EucToSjis(u8 *str);

/* Strings the browser's work objects into the free list. */
void func_00576080(void) {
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
static NetBsWork *func_005760E0(void) {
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
    NetBsWork *w = func_005760E0();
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

void func_005765A0(s32 mode) {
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
