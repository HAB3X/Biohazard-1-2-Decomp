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

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/lobby_globals.h"
#include "mh2/nethttp.h"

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

char *Url_FindPath(char *pos, char *end);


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

char *Url_Resolve(char *base, char *url);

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
