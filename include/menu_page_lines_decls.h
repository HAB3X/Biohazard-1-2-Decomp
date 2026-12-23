/* BOTH GAMES | include > menu_page_lines_decls.h */
#ifndef MENU_PAGE_LINES_DECLS_H
#define MENU_PAGE_LINES_DECLS_H

#include "common.h"

extern s32 D_005E6740[]; /* per page: how many lines */
extern u32 D_005E6AA0[]; /* the text colours */
extern s8 D_0035EEEE[];
extern char **D_005E67F0[]; /* per page: the lines' text */
extern s8 gDefaultLoginId[];
typedef struct {
s16 x;
s16 y;
s16 size;
s16 color;
} NetPageRow;
extern NetPageRow *D_005E6700[]; /* per page: the lines' places */

#endif
