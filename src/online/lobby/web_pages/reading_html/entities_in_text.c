/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > reading html > entities_in_text.c */
/* NETWK.BIN: replaces the HTML entities in a text by the one character each stands for. File 1 has five of them
   ("&lt;", "&gt;", "&quot;", "&amp;", "&nbsp;"); File 2 adds the numeric forms of the two quotes ("&#034;", "&#34;",
   "&#039;", "&#39;"). File 2 calls it text_token_expand.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/libc.h"
#include "capcom/lobby_net.h"
#include "entities_in_text_decls.h"
#ifdef VERSION_F2
#define check_special_character text_token_expand
#define ENTITY_COUNT 9
#elif defined(VERSION_F1_US)
#define ENTITY_COUNT 9     /* US File 1 has File 2's nine */
#else
#define ENTITY_COUNT 5
#endif


char *gEntityNames[ENTITY_COUNT] = {
    "lt;", "gt;", "quot;", "amp;", "nbsp;",
#if defined(VERSION_F2) || defined(VERSION_F1_US)  /* US File 1: the loop runs nine; its table is not checked yet */
    "#034;", "#34;", "#039;", "#39;",
#endif
};
#ifdef VERSION_F2
/* Games: File 2 only.
   Versions: Japanese. */
char gEntityChars[9] = { 0x3C, 0x3E, 0x22, 0x26, 0x20, 0x22, 0x22, 0x27, 0x27 };
#else
#endif

/* check_special_character: turns the codes a web page uses for special characters back into the characters.

   A page cannot write "<" plainly (it starts a tag), so it writes "&lt;"; likewise "&gt;" for ">", "&quot;" for a
   quote mark, "&amp;" for "&" and "&nbsp;" for a space. In: s, a text, changed in place: each code found is replaced
   by its one character and the rest of the text is moved up to close the gap. File 2 also knows the number forms
   of the two quote marks ("&#034;", "&#34;", "&#039;", "&#39;") and calls this function text_token_expand.
   Runs when the browser reads a picture's or a form box's text setting (<IMG ALT>, <INPUT ALT>, <INPUT VALUE>), so the
   player sees "<" and not "&lt;".
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void check_special_character(char *s) {
    char *p;
    char *e;
    char *q;
    int i;

    while ((p = (char *)strstr((u8 *)s, gStrAmpersand)) != 0) {
        s = p + 1;
        for (i = 0; i < ENTITY_COUNT; i++) {
            e = gEntityNames[i];
            if (strncmp(p + 1, e, strlen(e)) == 0) {
                *p = gEntityChars[i];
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
