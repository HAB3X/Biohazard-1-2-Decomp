/* BOTH GAMES | include > watching_the_connection_decls.h */
#ifndef WATCHING_THE_CONNECTION_DECLS_H
#define WATCHING_THE_CONNECTION_DECLS_H

#include "common.h"

extern char D_005F2F60[];
void BsRequestCancelAll(void);
extern u8 D_0023C0BC, gBrowserTopMode;
extern u8 f2_D_0024B324, f2_D_0024B328; /* File 2 only: its retry flags (File 1 has none, and never reads them) */

#endif
