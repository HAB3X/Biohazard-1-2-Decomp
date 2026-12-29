/* FILE 2 ONLY | include > account_page_f2_decls.h */
#ifndef ACCOUNT_PAGE_F2_DECLS_H
#define ACCOUNT_PAGE_F2_DECLS_H

#include "common.h"

extern char gAccountTexts[];
extern char gAccountList[];
void draw_lobby_text(s32, s32, s8, void *);
extern char **D_005DCE80[], **D_005DCE84[], **D_005DCD7C[];
extern char f2_D_005F9290[], f2_D_005F9298[];
typedef struct { u8 unk0[0x18]; s32 unk18; } NetLobbySel2;
extern NetLobbySel2 gLobbySelection[];

#endif
