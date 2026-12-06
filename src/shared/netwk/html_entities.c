/* NETWK.BIN: replaces the HTML entities in a text by the one character each stands for. File 1 has five of them
   ("&lt;", "&gt;", "&quot;", "&amp;", "&nbsp;"); File 2 adds the numeric forms of the two quotes ("&#034;", "&#34;",
   "&#039;", "&#39;"). File 2 calls it text_token_expand. */
#include "common.h"

#ifdef VERSION_F2
#define check_special_character text_token_expand
#define D_005F42F0 D_005F3230
#define D_005E4230 D_005E2CF0
#define D_0023B608 D_005E2D18
#define ENTITY_COUNT 9
#else
#define ENTITY_COUNT 5
#endif

u8 *strstr(const u8 *s, const char *w);
u32 strlen(const void *s);
s32 strncmp(const char *, const char *, s32);

extern char D_005F42F0[];                   /* "&" */
extern char *D_005E4230[ENTITY_COUNT];      /* the text after each "&" */
#ifdef VERSION_F2
extern char D_0023B608[];                   /* the character for each entry above */
#else
extern char D_0023B608[5];
#endif

void check_special_character(char *s) {
    char *p;
    char *e;
    char *q;
    int i;

    while ((p = (char *)strstr((u8 *)s, D_005F42F0)) != 0) {
        s = p + 1;
        for (i = 0; i < ENTITY_COUNT; i++) {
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
