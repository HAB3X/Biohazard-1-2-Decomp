/* BOTH GAMES | include > end_of_netwk_small_decls.h */
#ifndef END_OF_NETWK_SMALL_DECLS_H
#define END_OF_NETWK_SMALL_DECLS_H

#include "common.h"
#include "netwk_front.h"

s32 show_notice_one_second();
s32 FriendList_SaveStep();
extern NetFrontWork gNetFront;
void NetFront_ResetBackground();
void enable_special_black_overlay_pass(void);
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
void start_request_timeout(void);
s32 wait_request_or_leave(void);

#endif
