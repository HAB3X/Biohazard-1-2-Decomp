/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > end_of_a_link.c */
/* NETWK.BIN: the end of <A ...>, and </A>, which lays out the link's text.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "end_of_a_link_decls.h"

/* tagAct_170: handles the closing ">" of an <A ...> tag (the start of a link) in a lobby web page (tagAct: web page,
   handle HTML tag). Nothing needs doing. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x00746630
s32 tagAct_170(u8 **cur, u8 *text) {
    return 0;
}

/* end_link_tag: handles </A>, the end of a link in a lobby web page. The link's text collected so far has the spaces
   at its end taken off, is laid out on the page, and the reader notes that no link is open. In: cur, the reader's
   place (not used); s, the link's text. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 end_link_tag(u8 **cur, u8 *s) {
    s32 n = strlen(s);

    if (n != 0) {
        while (s[n - 1] == ' ') {
            s[n - 1] = 0;
            if (--n == 0) {
                break;
            }
        }
    }
    tagoutprintf3(s);
    gHtml->link = 0;
    return 0;
}
