/* BOTH GAMES | include > lobby_web_pages_reading_html_decls.h */
#ifndef LOBBY_WEB_PAGES_READING_HTML_DECLS_H
#define LOBBY_WEB_PAGES_READING_HTML_DECLS_H

#include "common.h"

extern s16 ParseCk_ret[2];     /* [0]: what the reader last answered (run_html_parser_slice) */

void BsParseInitialize(void);
void BsParseStart(char *page);
s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame);
s16 * run_html_parser_slice(u8 inFrame);

#endif
