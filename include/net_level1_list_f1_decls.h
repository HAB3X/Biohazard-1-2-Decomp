/* BOTH GAMES | include > net_level1_list_f1_decls.h */
#ifndef NET_LEVEL1_LIST_F1_DECLS_H
#define NET_LEVEL1_LIST_F1_DECLS_H

#include "common.h"

extern u8 gBrowserKeepAccount;
extern char *gBrowserAccount;
s32 BrowserForm_Add(char *, char *);
void clear_form_query(void);
extern char gUserIdField[], gConnectionIdField[];

#endif
