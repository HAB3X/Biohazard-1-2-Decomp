/* FILE 2 ONLY | online > lobby > menus > message_tags_f2.c */
/* NETWK.BIN, File 2: cleaning the formatting tags out of a message's text.

   A message's text can hold tags in angle brackets, such as <br>. Message_StripTags copies the text and drops the tags
   that only format it; Message_ReadTag reads one tag.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "libc/string_3.h"
#include "capcom/types_4.h"
#include "online_lobby_menus_f2_decls.h"
#include "message_tags_f2_decls.h"

#define MESSAGE_TAG_COUNT 11        /* the tags in D_005EBE50 */
#define MESSAGE_TAG_END 8           /* the tag that ends the text */

char *Message_ReadTag(char *src);

/* Message_StripTags: copies a lobby message, leaving out the tags that only change how it looks.

   A message's text can hold tags in angle brackets, such as <br> for a new line. There are 11 known tags (the list
   D_005EBE50). Tags 0, 1, 5, 6 and 7 are left out; tag 8 ends the message; every other tag, known or not, is copied.
   In: src, the message; dst, where the copy goes. No end mark is written, so dst must be all zeros beforehand.

   Games: File 2 only.
   Versions: Japanese. */
void Message_StripTags(char *src, char *dst) {
    s32 i;
    s8 done = 0;

    while (!done) {
        if (*src == '<') {
            memset(gMessageTag, 0, sizeof(gMessageTag));
            src = Message_ReadTag(src);
            for (i = 0; i < MESSAGE_TAG_COUNT; i++) {
                if (strstr(gMessageTag, D_005EBE50[i]) != NULL) {
                    break;
                }
            }
            switch (i) {
            case 0:
            case 1:
            case 5:
            case 6:
            case 7:
                break;
            case MESSAGE_TAG_END:
                done = 1;
                break;
            default:
                strcat(dst, gMessageTag);
                dst += strlen(gMessageTag);
                break;
            }
        } else {
            *dst = *src;
            src++;
            dst++;
        }
    }
}

/* Message_ReadTag: copies one tag, from its "<" up to and including its ">", into the tag store (gMessageTag). In:
   src, the place of the "<". Out: the place just after the ">".

   @bug: the length is not checked. A tag longer than 31 characters writes past the end of the 32-byte store, and a
   "<" with no ">" after it makes the copy run on through memory. The game's own messages have neither, so the player
   sees no fault.

   Games: File 2 only.
   Versions: Japanese. */
char *Message_ReadTag(char *src) {
    char *p = gMessageTag;
    s8 done = 0;

    do {
        if (*src == '>') {
            done = 1;
        }
        *p = *src;
        src++;
        p++;
    } while (!done);
    return src;
}
