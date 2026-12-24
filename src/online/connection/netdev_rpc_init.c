/* BOTH GAMES | online > connection > netdev_rpc_init.c */
/* Network devices: initialises the CpInet RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev09.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "online_connection_decls.h"
#include "net_devices_decls.h"

/* DeviceUpdateStatus: looks again at which USB network devices are plugged in, in case the player has plugged one in
   or pulled one out.

   It does nothing once a device has been chosen. It asks the device searcher how many USB devices there are; if the
   number has changed, it asks about each of the 32 USB places in turn and files what is there (set_device_no), then
   adds the built-in kinds (places 32 to 34) that are present to get the total. Out: 1 when the list changed; 0 when
   not.

   Games: Both games.
   Versions: Japanese. */
s32 DeviceUpdateStatus(void) {
    s32 count;
    s32 i;
    u32 *status;
    u32 *unused;
    u32 *productId;

    if (CurDevice != 0) {
        return 0;
    }
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    if (count != UsbDeviceNum) {
        i = 0;
        status = &SifRpcWork_buf[3];
        unused = &SifRpcWork_buf[2];
        productId = &SifRpcWork_buf[1];
        for (; i < 32; i++) {
            SifRpcWork_buf[0] = i;
            search_sif_call_rpc(1);
            if (SifRpcWork_buf[0] == -1) {
                memset(&DeviceWork[i], 0xFF, sizeof(NetDevice));
            } else {
                set_device_no(&DeviceWork[i], SifRpcWork_buf[0], *productId, *unused, *status);
            }
        }
        UsbDeviceNum = count;
        TotalDeviceNum = count;
        for (i = 32; i < 35; i++) {
            if (DeviceWork[i].type != -1) {
                TotalDeviceNum++;
            }
        }
        return 1;
    }
    return 0;
}

/* bind_rpc_blocking: links the game to a helper program on the console's second processor, trying again and again
   until that program is there. In: client, the link's notes; id, the helper's number.

   match: the original stores 0x10000 in a volatile on the stack, reads it back and stores 0: what is left of a wait
   between tries.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233940
void bind_rpc_blocking(SifClientData *client, int id) {
    volatile int i;

    for (;;) {
        if (sceSifBindRpc(client, id, 0) >= 0 && client->serve != 0) {
            break;
        }
        i = 0x10000;
        i *= 0;
    }
}

/* rpc_initialize: remote call (RPC) initialize.
   Gets the network layer ready (CpInetInitialize). Out: always 0.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002339E0
int rpc_initialize(void) {
    CpInetInitialize();
    return 0;
}
