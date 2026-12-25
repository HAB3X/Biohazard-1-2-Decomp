/* FILE 1 JP/US ONLY | online > lobby > web pages > html tags > attribute_readers_f1.c */
/* NETWK.BIN: three attribute readers that only File 1 has as functions of their own: the ALT text of <IMG>, the ALT
   text of <AREA> and the COLOR of <FONT>. File 2 reads the image's ALT text in tag_actions_f2.c; the others are
   not separate functions there.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z69.c, src/lobby/f/lb_z79.c, src/lobby/f/lb_z123.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.
   Games: File 1 JP/US only.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"


/* read_image_alt_attribute: the lobby's screens are small web pages, read tag by tag. This handles ALT="..." in an
   <IMG> (picture) tag: the text to show in place of the picture is kept, with codes such as &amp; turned into the
   characters they stand for. Out: always 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005FE6B0
s32 read_image_alt_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->imgAlt, sizeof(gHtml->imgAlt));
    check_special_character(gHtml->imgAlt);
    return 0;
}

/* tagAct_714: handles ALT="..." in an <AREA> tag (a part of a picture that can be chosen): its text is kept (tagAct:
   web page, handle HTML tag). Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005FEA60
s32 tagAct_714(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->area.alt, sizeof(gHtml->area.alt));
    return 0;
}

/* tagAct_191: handles COLOR="..." in a <FONT> tag: the colour's name or number is kept as text for the layout to read
   (tagAct: web page, handle HTML tag). Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 0x005FF580
s32 tagAct_191(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->fontAttr.color, sizeof(gHtml->fontAttr.color));
    return 0;
}
