/* FILE 2 ONLY | include > room_page_f2_decls.h */
#ifndef ROOM_PAGE_F2_DECLS_H
#define ROOM_PAGE_F2_DECLS_H

#include "common.h"

void Room_RequestAnnexEntry();
void func_005B3B30();
void Room_FillOwnRecord();
void NetFront_ResetBackground();
void ConnEnded_Open(s32);
s32 FrontEnd_HandleRequests();
s32 Cnet_GetAnnexMember();
extern s32 gScreenWorkMem[];
extern s16 D_0024AA10[2][2], D_0024AA18;
extern s8 gMemberLineCount[], D_0062EBAE[];

#endif
