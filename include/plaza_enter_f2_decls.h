/* FILE 2 ONLY | include > plaza_enter_f2_decls.h */
#ifndef PLAZA_ENTER_F2_DECLS_H
#define PLAZA_ENTER_F2_DECLS_H

#include "common.h"
#include "netwk_front.h"

extern NetPlazaInfo f2_D_0062CAE0[];
extern u8 ClassInfo_by39[];
void fade_screen_in(s32, s32);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s8);
void create_modal_for_tagged_text(u8, void*);
void start_request_timeout(void);
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_PlazaEntry(u16 id, void (*done)());

#endif
