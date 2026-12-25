/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > address_schemes.c */
/* NETWK.BIN: the scheme an address starts with (http, file and so on).

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_url.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "netwk_browser.h"
#include "netwk_lobby_screens.h"
#include "address_schemes_decls.h"

/* _my_tolower: changes the capital letters A to Z in a text to small letters. In: p, the text, changed in place.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E91C0
void _my_tolower(char *p) {
    while (*p != 0) {
        if (*p >= 'A' && *p <= 'Z') {
            *p += 0x20;
        }
        p++;
    }
}

/* Url_FindScheme: tells whether a web address starts with a kind the browser refuses, in capitals or not. The list
   (gUrlSchemeList) holds only "javascript:" (a link that runs a script, which this browser cannot do). In: url, the
   address. Out: its place in the list, counted from 0; -1 when it starts with none of them (the address can be used).
   BsUrlParse calls it on every address the browser is to follow, and refuses any it finds. (The list of the kinds the
   browser does use, "http:" and the rest, is another one: UrlSchemeList, read by BsUrlSchemeGet.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Url_FindScheme(char *url) {
    s32 i = 0;
    char **p = gUrlSchemeList;

    BsUrlCopy_SS((char *)gBrowserWork->urlLower, url);
    _my_tolower((char *)gBrowserWork->urlLower);
    while (*p != 0) {
        if (strncmp((char *)gBrowserWork->urlLower, *p, strlen(*p)) == 0) {
            break;
        }
        p++;
        i++;
    }
    if (*p != 0) {
        return i;
    }
    return -1;
}

/* bs_url_cmp_list: finds which text in a list a web address starts with. In: list, the texts (an empty entry ends
   the list); url, the address. Out: the text's place in the list, counted from 0; -1 for none.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* BsUrlSchemeGet: says which kind of address a web address is (Bs: lobby web browser). Out: 1 to 6, its place in
   UrlSchemeList; 0 for an address with no kind at its start (one that is relative to the current page).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005E9350
s32 BsUrlSchemeGet(char *url) {
    return (u8)(bs_url_cmp_list(UrlSchemeList, url) + 1);
}
