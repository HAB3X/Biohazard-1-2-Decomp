/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > text_before_a_tag.c */
/* NETWK.BIN: the browser's tag parser handing on its buffered text.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "text_before_a_tag_decls.h"


/* tagoutprintf2: passes on the plain text read so far when the web page reader comes to a tag.

   The reader collects a page's text in a small store and hands it to the layout (tagoutprintf3) each time a tag
   begins. Japanese letters take two bytes. If the store ends half-way through one, the first half is held back and
   becomes the start of the next store, so no letter is cut in two. In: text, the store (gHtml->textLen bytes).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void tagoutprintf2(u8 *text) {
    u8 lead = 0;
    u8 i;
    s32 last = gHtml->textLen - 1;

    for (i = 0; i < last; i++) {
        if (gAttrCharClass[text[i]] & 1) {
            i++;
        }
    }
    if (i == last) {
        /* match: added as integers; as pointer arithmetic the operands of the add swap */
        u8 *end = (u8 *)(gHtml->textLen + (s32)text);

        if (gAttrCharClass[end[-1]] & 1) {
            lead = end[-1];
            end[-1] = 0;
        }
    }
    tagoutprintf3(text);
    if (lead == 0) {
        gHtml->textLen = 0;
        text[0] = 0;
    } else {
        gHtml->textLen = 1;
        text[0] = lead;
        text[1] = 0;
    }
}
