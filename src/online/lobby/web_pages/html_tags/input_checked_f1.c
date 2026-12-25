/* FILE 1 JP/US ONLY | online > lobby > web pages > html tags > input_checked_f1.c */
/* NETWK.BIN: <INPUT CHECKED> and the end of <INPUT ...>. File 1's own; those that both games share are in
   src/.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_form_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.
   Games: File 1 JP/US only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/browser.h"

/* read_input_checked_attribute: the lobby's screens are small web pages, read tag by tag. This handles the word
   CHECKED in an <INPUT> tag: the tick box or option being built starts ticked. In: cur and text, the reader's place
   in the page; neither is used. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x00746280
s32 read_input_checked_attribute(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}

/* tagAct_140: handles the closing ">" of an <INPUT ...> tag in a lobby web page: the input box is complete, so it is
   added to the page's layout (tagAct: web page, handle HTML tag). Out: always 0. (140 is the tag's number in the
   reader's table.)
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x007462A0
s32 tagAct_140(u8 **cur, u8 *text) {
    Layout_InputEnd();
    return 0;
}
