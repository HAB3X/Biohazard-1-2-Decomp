/* BOTH GAMES | include > netdev_search_module_decls.h */
#ifndef NETDEV_SEARCH_MODULE_DECLS_H
#define NETDEV_SEARCH_MODULE_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

extern NetDevice Modem_device_list[]; /* the USB modems the game knows, ended by a zero entry */
extern NetDevice Ether_device_list[]; /* the USB Ethernet adaptors, ended by a zero entry */
extern u8 Search_sif[0x28];
extern u8 SifRpcWork_buf[0x40];

#endif
