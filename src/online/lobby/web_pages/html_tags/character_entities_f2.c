/* FILE 2 ONLY | online > lobby > web pages > html tags > character_entities_f2.c */
/* NETWK.BIN: the characters a page writes by name: &lt; &gt; &quot; &amp; &nbsp; and &#039;. File 2's own copies:
   the same C as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.
   Games: File 2 only.
   Versions: Japanese. */

#include "capcom/html.h"


/* Adds character c to the waiting text, which is laid out first when it is full. */
#define ADD_ENTITY(c)                       \
    if (gHtml->textLen > HTML_TEXT_FULL) {  \
        tagoutprintf2(gHtml->text);         \
    }                                       \
    text[gHtml->textLen++] = (c);           \
    text[gHtml->textLen] = 0;               \
    return 0

/* add_less_than_entity: the page reader found "&lt;" in a lobby web page: adds the character "<" to the text being
   collected. (All six functions here work the same way: if the collected text is full, it is laid out first; then
   the one character is added.) Out: always 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_less_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('<');
}

/* add_greater_than_entity: the same for "&gt;": adds ">".
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_greater_than_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('>');
}

/* add_quote_entity: the same for "&quot;": adds a double quote mark.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_quote_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('"');
}

/* add_ampersand_entity: the same for "&amp;": adds "&".
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_ampersand_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('&');
}

/* add_nbsp_entity: the same for "&nbsp;": adds a space that a line may not be broken at.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_nbsp_entity(u8 **cur, u8 *text) {
    ADD_ENTITY(HTML_CHAR_NBSP);
}

/* add_apostrophe_entity: the same for "&#039;": adds an apostrophe. File 1 has no such function.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 add_apostrophe_entity(u8 **cur, u8 *text) {
    ADD_ENTITY('\'');
}
