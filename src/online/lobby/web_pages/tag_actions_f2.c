/* FILE 2 ONLY | online > lobby > web pages > tag_actions_f2.c */
/* NETWK.BIN, File 2: the page reader's handlers for the ALT and COLOR attributes and for two tags it ignores.
   File 1's copies of the three attribute handlers are in html_tags/attribute_readers_f1.c.

   Every function here is the handler of one tag or attribute in the reader's tag tables: the reader calls it with the
   tag it is reading.

   Functions of this file, by the thing they read:
     ignore_tag             a tag the reader skips
     ignore_tag_end         a closing tag the reader skips
     read_image_alt_attribute  <IMG ALT=...>
     tagAct_714   <AREA ALT=...>
     tagAct_191 <FONT COLOR=...>
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "netwk_f2.h"
#include "online_lobby_web_pages_f2_decls.h"

/* ignore_tag: handles a tag of a lobby web page that the reader does nothing with. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 ignore_tag(void) {
    return 0;
}

/* read_image_alt_attribute: handles ALT="..." in an <IMG> (picture) tag: the text to show in place of the picture is
   kept, with codes such as &amp; turned into the characters they stand for. Out: always 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 read_image_alt_attribute(void *tag) {
    get_tag_in_parameter(tag, gHtml->imgAlt, sizeof(gHtml->imgAlt));
    text_token_expand((u8 *)gHtml->imgAlt);
    return 0;
}

/* tagAct_714: handles ALT="..." in an <AREA> tag (a part of a picture that can be chosen): its text is kept (tagAct:
   web page, handle HTML tag; 714 is Capcom's own number for the handler, how it was given is not known). Out: always 0.
   Runs when the browser reads an <AREA ALT> setting.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 tagAct_714(void *tag) {
    get_tag_in_parameter(tag, gHtml->area.alt, sizeof(gHtml->area.alt));
    return 0;
}

/* ignore_tag_end: handles a closing tag the reader does nothing with. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 ignore_tag_end(void) {
    return 0;
}

/* tagAct_191: handles COLOR="..." in a <FONT> tag: the colour's name or number is kept as text for the layout to read
   (tagAct: web page, handle HTML tag; 191 is Capcom's own number for the handler, how it was given is not known). Out:
   always 0. Runs when the browser reads a <FONT COLOR> setting.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 tagAct_191(void *tag) {
    get_tag_in_parameter(tag, gHtml->fontAttr.color, sizeof(gHtml->fontAttr.color));
    return 0;
}
