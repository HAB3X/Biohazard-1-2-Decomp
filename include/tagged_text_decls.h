/* BOTH GAMES | include > tagged_text_decls.h */
#ifndef TAGGED_TEXT_DECLS_H
#define TAGGED_TEXT_DECLS_H

#include "common.h"

void set_active_font_draw_order(s32 z);
extern u32 gTagColours[]; /* text colours */
extern char gFullWidthDigits[]; /* "０１２...９" */
extern u8 *gMsgPack[]; /* a message pack: {u32, then {offset, count} entries} */
extern s32 gItemUseRejectionTexts[2];   /* two message pointers */
void draw_text_no_shadow(char *s);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 c, s32 d, u8 *s);
extern char gTagInstallSize[], gTagColour2[], gNumberFmt[], gTagColour7[], gTagRetry[];

#endif
