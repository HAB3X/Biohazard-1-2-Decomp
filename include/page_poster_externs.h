/* BOTH GAMES | include > page_poster_externs.h */
#ifndef PAGE_POSTER_EXTERNS_H
#define PAGE_POSTER_EXTERNS_H

#include "common.h"

void BsParseInitialize(void);
void BsParseStart(char *);
s32 BrowserForm_Add(char *name, char *value);
void clear_form_query(void);
/* The page poster's steps: bsSys[1] is the stage, bsSys[2] the step within it. Each dispatcher calls through its
* own table, which holds the step that follows it in the code. */
extern char gUserIdField[], gConnectionIdField[]; /* the post's two field names */
#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

#endif
