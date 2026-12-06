/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

s32 clear_task_busy_flag(u8 *);
s32 func_00542840();
s32 request_modal_close_by_id_or_all_marker(s32);
void SoftKeyboard_exit(void);
s32 func_005CE740();
s32 func_005CFAB0();
s32 memset(u8 *, s32, s32);
s32 strncpy(u8 *, u8 *, s32);

void func_005C6D00(u8 *arg0);
s32 func_005CC7E0(u8 *arg0, u8 *arg1);

void func_005C6D00(u8 *arg0) {
    *(s8 *)((u8 *)arg0 + 0) = 5;
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
    func_00542840();
    *(s8 *)((u8 *)arg0 + 0x443) = 2;
    clear_task_busy_flag(arg0);
    request_modal_close_by_id_or_all_marker(0x4C);
    SoftKeyboard_exit();
    memset(arg0 + 0x1D4C, 0, 0xEA0);
}

s32 func_005CC7E0(u8 *arg0, u8 *arg1) {
    *(s8 *)((u8 *)arg0 + 0x443) = 1;
    if (*(s16 *)((u8 *)arg1 + 0xE) == 0) {
        *(s8 *)((u8 *)arg1 + 0) = 6;
        *(s8 *)((u8 *)arg1 + 1) = 0;
        func_005CE740();
        strncpy(arg0 + 0xFED, arg0 + 0xEB3, 8);
        strncpy(arg0 + 0xFF5, arg0 + 0xEBB, 0x10);
    } else {
        *(s8 *)((u8 *)arg1 + 0) = 5;
        *(s8 *)((u8 *)arg1 + 1) = 0;
        func_005CFAB0();
        strncpy(arg0 + 0xFED, arg0 + 0xEB3, 8);
        strncpy(arg0 + 0xFF5, arg0 + 0xEBB, 0x10);
    }
    memset(arg0 + 0x1009, 0, 0x1D);
    memset(arg0 + 0x1026, 0, 0x1D);
    return -1;
}
