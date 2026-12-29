/* FILE 2 ONLY | include > plaza_list_f2_decls.h */
#ifndef PLAZA_LIST_F2_DECLS_H
#define PLAZA_LIST_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

extern char f2_D_005EC1E0[]; /* "%4d人" ("%4d people") */
extern NetPlazaInfo f2_D_0062CAE0[10];
extern u8 gLobbyRecords[];
void start_request_timeout(void);
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_PlazaEntry(u16 id, void (*done)());
void create_modal_for_tagged_text(u8, void*);
s32 input_pressed(s32);
extern u8 gLobbyArea[], gLobbyFloor[];

#endif
