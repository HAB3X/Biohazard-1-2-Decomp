/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_url.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/lobby_f.h"
u32 strlen();
int strncmp();
char *strncpy();
void *memmove();
extern char BsCacheCurrentBaseUrlstr[];
extern char BsCacheTmpUrlstr[];
extern char *BadHeaderList[2];
extern char UrlSchemeList[];
extern char lit_719_00666248[];
extern char lit_720_00666258[];
extern char lit_928_00666260[];

int BsUrlCompare_SS(char *a, char *b);
char *BsUrlCopy_SS(char *dst, char *src);
void BsUrlSet(char **p, char *url);
void BsUrlBaseSet(char *url);
void BsUrlBaseClear(void);
char *bs_url_end(char *p);
char *bs_url_last_slash(char *base, char *p);
char *bs_url_extension(char *base, char *p);
char *bs_url_path(char *p, char *end);
char *bs_url_slash(char *p, char *end);
char *bs_url_slash_slash(char *p, char *end);
char *bs_url_dot_slash(char *p, char *end);
char *bs_url_dot_dot_slash(char *p, char *end);
char *bs_url_to_absolute_url(char *base, char *url, int dir);
char *BsUrlParse(char *rel, char *url);
void _my_tolower(char *p);
int BsUrlBadHeaderGet(char *url);
int bs_url_cmp_list(char **list, char *s);
int BsUrlSchemeGet(char *url);
int BsUrlFileExtensionGet(char *url);
int BsUrlEncode(char *dst, u8 *src);
int sjis2euc_sub(u32 v);
int euc2sjis_sub(u32 v);
void KanjiSjis2EucEx(u8 *s);
void KanjiEuc2SjisEx(u8 *s);

// src: MH1 0x005E89E0
char *bs_url_extension(char *base, char *p) {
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
char *bs_url_path(char *p, char *end) {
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

// src: MH1 0x005E91C0
void _my_tolower(char *p) {
    while (*p != 0) {
        if (*p >= 'A' && *p <= 'Z') {
            *p += 0x20;
        }
        p++;
    }
}

s32 strncmp(const char *, const char *, u32);

s32 bs_url_cmp_list(char **list, char *url) {
    s32 i;

    for (i = 0; *list != 0; list++, i++) {
        if (strncmp(url, *list, strlen(*list)) == 0) {
            break;
        }
    }
    if (*list != 0) {
        return i;
    }
    return -1;
}

// src: MH1 0x005E9350
int BsUrlSchemeGet(char *url) {
    return (u8)(bs_url_cmp_list((char **)UrlSchemeList, url) + 1);
}

extern s8 D_005F3650[];

s32 func_00575DC0(char *d, u8 *s) {
    s32 n = 0;

    while (*s != 0) {
        d[0] = '%';
        n += 3;
        d[1] = D_005F3650[(*s & 0xF0) >> 4];
        d[2] = D_005F3650[*s & 0xF];
        s++;
        d += 3;
    }
    *d = 0;
    return n;
}

s32 func_00575E30(u32 sjis) {
    u32 hi = (sjis >> 8) & 0xFF;
    u32 lo = sjis & 0xFF;

    hi -= hi < 0xA0 ? 0x71 : 0xB1;
    hi = hi * 2 + 1;
    if (lo >= 0x9E) {
        lo -= 0x7E;
        hi += 1;
    } else if (lo > 0x7F) {
        lo -= 0x20;
    } else {
        lo -= 0x1F;
    }
    return ((hi | 0x80) << 8) | (lo | 0x80);
}
