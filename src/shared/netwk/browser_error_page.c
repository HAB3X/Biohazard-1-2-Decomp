/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_error_page.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_BuildErrorPage BsMakeErrorHtml
#define Str_Append BsHtmlMemcpy2

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"

u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
s32 strcmp(const char *a, const char *b);
s32 sprintf(char *dst, const char *fmt, ...);
void *memcpy(void *dst, const void *src, u32 n);

extern char gBrowserUrl[];
extern MmbbData gAccountData;

extern char gErrorPageHead[];
extern char gErrorPageEnd[];
extern char gErrorPageEndBack[];
extern char gErrorPageCodeLabel[];

#define RESULT_CODE_MIN_LEN 8

s8 Browser_GameStartError(void);

s32 Browser_GoStart(void);

s32 Browser_Retry(void);


/* Copies n bytes to *cursor and moves *cursor to the copy's last byte (a
 * string's terminator, which the next piece overwrites). Returns memcpy's
 * result. */
// src: MH2 0x007417E0
// src: MH1 0x005FDA50
void *Str_Append(char **cursor, const void *src, s32 n) {
    void *copy = memcpy(*cursor, src, n);

    *cursor += n - 1;
    return copy;
}


/* Builds the error page in buf: the head, the message, the code's label,
 * the error code, and the end, with a link back to the portal's menu when
 * `back` is set. Each piece's length counts its terminator. */
// src: MH2 0x00741830
// src: MH1 0x005FDAA0
void Browser_BuildErrorPage(char *buf, char *msg, char *code, s32 back) {
    char *out = buf;

    Str_Append(&out, gErrorPageHead, 332);
    Str_Append(&out, msg, strlen(msg) + 1);
    Str_Append(&out, gErrorPageCodeLabel, 24);
    Str_Append(&out, code, strlen(code) + 1);
    if (back != 0) {
        Str_Append(&out, gErrorPageEndBack, 105);
        return;
    }
    Str_Append(&out, gErrorPageEnd, 50);
}

extern char gErrorPageHead[336];
extern char gErrorPageEnd[64];
extern char gErrorPageEndBack[112];
extern char gErrorPageCodeLabel[32];
