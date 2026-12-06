/* NETWK.BIN: replaces the HTML entities in a text ("&lt;", "&gt;", "&quot;", "&amp;", "&nbsp;") by the one character
   each stands for. File 1's lobby pages call it; File 2 does not have the function. */
#include "common.h"

u8 *strstr(const u8 *s, const char *w);
u32 strlen(const void *s);
s32 strncmp(const char *, const char *, s32);

extern char D_005F42F0[];       /* "&" */
extern char *D_005E4230[5];     /* "lt;", "gt;", "quot;", "amp;", "nbsp;" */
extern char D_0023B608[5];      /* the character for each entry above */

void check_special_character(char *s) {
    char *p;
    char *e;
    char *q;
    int i;

    while ((p = (char *)strstr((u8 *)s, D_005F42F0)) != 0) {
        s = p + 1;
        for (i = 0; i < 5; i++) {
            e = D_005E4230[i];
            if (strncmp(p + 1, e, strlen(e)) == 0) {
                *p = D_0023B608[i];
                q = p + strlen(e);
                do {
                    q++;
                    p++;
                    *p = *q;
                } while (*q != 0);
                break;
            }
        }
    }
}
