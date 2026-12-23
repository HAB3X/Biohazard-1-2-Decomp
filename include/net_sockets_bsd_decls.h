/* BOTH GAMES | include > net_sockets_bsd_decls.h */
#ifndef NET_SOCKETS_BSD_DECLS_H
#define NET_SOCKETS_BSD_DECLS_H

#include "common.h"

extern s32 Err_no[4], Err_hno[4]; /* the socket layer's errno and h_errno */
extern s32 Fd_tbl[3], Cancel_id[3];
typedef struct HostEnt {
s8 *h_name;
s8 **h_aliases;
s32 h_addrtype;
s32 h_length;
s8 **h_addr_list;
} HostEnt;
typedef struct HostSlot {
s8 name[256];
s32 addr;
u8 pad104[12];
s8 *addrList[4];
HostEnt ent;
} HostSlot;
extern HostSlot gHostCache[8];

#endif
