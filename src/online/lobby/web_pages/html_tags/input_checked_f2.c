/* FILE 2 ONLY | online > lobby > web pages > html tags > input_checked_f2.c */
/* NETWK.BIN: <INPUT CHECKED>. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_form_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.
   Games: File 2 only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/browser.h"
#include "capcom/libc.h"

/* read_input_checked_attribute: the lobby's screens are small web pages, read tag by tag. This handles the word
   CHECKED in an <INPUT> tag: the tick box or option being built starts ticked. In: cur and text, the reader's place
   in the page; neither is used. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH2 0x00746280
s32 read_input_checked_attribute(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}
