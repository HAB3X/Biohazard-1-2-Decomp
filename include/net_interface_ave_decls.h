/* BOTH GAMES | include > net_interface_ave_decls.h */
#ifndef NET_INTERFACE_AVE_DECLS_H
#define NET_INTERFACE_AVE_DECLS_H

#include "common.h"

extern char PppAtScript0[256];
extern char PppAtScript1[256];
extern u8 Initialized_flags[NET_STARTED_COUNT];
extern s32 Inet_interface_problem_status;
extern s32 Inet_interface_problem_disable;
extern s32 Inet_interface_status;
extern s32 Inet_device_change_num;
extern u8 Inet_device_change_flag;

#endif
