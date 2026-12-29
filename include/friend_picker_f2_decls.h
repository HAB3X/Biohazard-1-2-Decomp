/* FILE 2 ONLY | include > friend_picker_f2_decls.h */
#ifndef FRIEND_PICKER_F2_DECLS_H
#define FRIEND_PICKER_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"

extern u8 *D_005DC3A4[];
extern s16 D_005EBAE0[];
void draw_text_item();
extern NetF2Friend tmp_friend_data[];
void draw_text_items();
void *strncpy(void *dst, const void *src, u32 n);
extern char D_005FD050[], D_005FD058[], D_005FD068[], f2_D_005FD060[];
extern char **D_005DCD9C[], **D_005DCDA0[];
extern char *D_005DCF50[], *f2_D_005DCF40[];
typedef struct { u8 unk0[NETF2_ID_LEN]; s8 on; s8 unk9; s16 frames; } F2Mark;
extern F2Mark gFriendTimers[];

#endif
