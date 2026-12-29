/* FILE 2 ONLY | include > user_search_f2_decls.h */
#ifndef USER_SEARCH_F2_DECLS_H
#define USER_SEARCH_F2_DECLS_H

#include "common.h"

void UserSearch_CopyPlace();
extern u8 f2_D_005FE688[];
void UserSearch_StepAsk();
void UserSearch_StepKeepPlace();
s32 input_pressed(s32);
void *memcpy(void *, const void *, unsigned int);
extern u8 D_0062EE3F[], D_0062EE40[];
extern char D_006AE3E1[], D_006AE3E9[];
extern u8 ClassInfo_by39[], gLobbyArea[], gLobbyFloor[], f2_D_0062CAE0[], gLobbyRecords[];

#endif
